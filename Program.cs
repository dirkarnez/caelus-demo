using System.Linq;
using System.Runtime.Versioning;
using System.Runtime.InteropServices.JavaScript;
using System.Collections.ObjectModel;

using Aprillz.MewUI;
using Aprillz.MewUI.Controls;
using Aprillz.MewUI.MewCharts.Views; // chart controls + series (CartesianChart, LineSeries<T>, ...)

using LiveChartsCore.Measure;
using Aprillz.MewUI.MewCharts;

[assembly: SupportedOSPlatform("browser")]

BrowserPlatform.Register();
MewVGBrowserBackend.Register();

DispatcherTimer? simTimer = null;

const double inputFreqMHz = 20;
const double samplingFreqMHz = 1000;
// double dt = 1e-9; // 1 ns step (1 GSa/s)

string node = "node_comparator";
int SAR_ADC_RESOLUTION = 4;

var inputSignalValues = new ObservableCollection<double>();
var inputSignalValuesSeries = new LineSeries<double> { 
    Name = "Input signal", 
    Values = inputSignalValues,
        // Displays the X value on the tooltip header/line
    XToolTipLabelFormatter = point => $"X: {point.Coordinate.SecondaryValue}",
    // Displays the Y value
    YToolTipLabelFormatter = point => $"Y: {point.Coordinate.PrimaryValue}"
};

var adcValues = new ObservableCollection<double>();
var adcValuesSeries = new LineSeries<double> { 
    Name = "naive 4-bit SAR ADC output", 
    Values = adcValues,
    // Displays the X value on the tooltip header/line
    XToolTipLabelFormatter = point => $"X: {point.Coordinate.SecondaryValue}",
    // Displays the Y value
    YToolTipLabelFormatter = point => $"Y: {point.Coordinate.PrimaryValue}"
};

var buttonText = new ObservableValue<string>("Start");

var index = new ObservableValue<int>(0);

double x = 0;
double cacheXByFakeSampleAndHold = 0;
double targetVoltageLevel = 0;

var logs = new ObservableCollection<string>();


Func<int, double> calculateAnalogOutput = (bitPattern) => 2 * (bitPattern / Math.Pow(2, SAR_ADC_RESOLUTION));

var isRunning = new ObservableValue<bool>(false);
isRunning.Changed += async () =>
{
    if (!isRunning.Value)
    {
        simTimer?.Stop();
        simTimer = null;

        // inputSignalValues.Clear();
        // adcValues.Clear();

        // index.Value = 0;
        return;
    }
    else
    {
        try
        {
            if (!isRunning.Value) {
                return;
            }

            VerilogInterop.Init();
            // VerilogInterop.Run(msg => Console.WriteLine($"c#: {msg}"));

            index.Value = 0;
            VerilogInterop.Start();

            logs.Add($"[{isRunning.Value}] Initialization done");

            simTimer = new DispatcherTimer().IntervalMs(50);
            simTimer.OnTick(() =>
            {
                /*
                1. clk
                2. get dac code
                3. c# calculate voltage level
                4. ngspice gives true or false
                5. 
                */
                if (index.Value > 50)
                {
                    isRunning.Value = false;
                }
                else
                {
                    x = Math.Sin(2 * Math.PI * inputFreqMHz * 1e6 * (index.Value * 1e-9)) + 1;
                    inputSignalValues.Add(x);

                    if  (VerilogInterop.IsDone())
                    {
                        adcValues.Add(calculateAnalogOutput(VerilogInterop.GetADCCode()));
                        cacheXByFakeSampleAndHold = 0;
                    }
                    else
                    {
                        if (VerilogInterop.ShouldSample())
                        {
                            // put x to variable
                            cacheXByFakeSampleAndHold = x;
                        }
                        else
                        {
                            // receive bit pattern
                            targetVoltageLevel = calculateAnalogOutput(VerilogInterop.GetDACCode());

                            NgspiceInterop.Run(@$"* Voltage comparison
Vin ain 0 {cacheXByFakeSampleAndHold}
Bcomparator node_comparator 0 v = (v(ain) > {targetVoltageLevel}) ? 1 : 0
.print v(ain) v({node})
.op
.end
", node, debugMessage => Console.WriteLine($"ngspice: {debugMessage}"), digitalVoltageAsBoolean =>
                            {
                                if (digitalVoltageAsBoolean == 0)
                                {
                                    VerilogInterop.SetLessThan();
                                }
                                else if (digitalVoltageAsBoolean == 1)
                                {
                                    VerilogInterop.SetMoreThan();
                                }
                            });
                        }
                        adcValues.Add(0);
                    }
                }

                index.Value++;
            });
            simTimer.Start();
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Background task failed: {ex.Message}");
            isRunning.Value = false;
        }
    }
};


await JSHost.ImportAsync("NgspiceInterop", "../ngspice-wrapper.mjs");

await JSHost.ImportAsync("VerilogInterop", "../verilog-wrapper.mjs");

await Application.Create()
    .BuildMainWindow(() => new Window()
        .Padding(16)
        .Content(
            new ScrollViewer()
            .VerticalScroll(ScrollMode.Auto)
            .Content(
                new StackPanel()
                .Spacing(8)
                .Children(
                    new Label()
                        .Text($"Caelus Demo\nNaive {SAR_ADC_RESOLUTION}-bit SAR DAC simulation\n(x-axis: nanoseconds, y-axis: voltage, Sampling Frequency: {samplingFreqMHz}MHz, clk={(1/1000e6)/1e-9}ns, input: {inputFreqMHz}MHz unit sine wave with unit DC-bias)")
                        .FontSize(18)
                        .Bold(),
                    new CartesianChart
                    {
                        Series = [ inputSignalValuesSeries, adcValuesSeries ],
                        YAxes = [
                            new Axis
                            {
                                MinLimit = -0.2f,
                                MaxLimit = 2.2f
                            }
                        ],
                        LegendPosition = LegendPosition.Right
                    }.Height(500),
                    new ToggleButton()
                        .BindIsChecked(isRunning)
                        .Content(new TextBlock().BindText(isRunning, running => running ? "Stop the timer" : "Start the ADC until t = 50ns")),
                    new ItemsControl()
                        .Items(logs) // Automatically observes ObservableCollection<string>
                        .ItemTemplate(
                            build: _ => new TextBlock().Margin(0, 3),
                            bind: (TextBlock view, string item) => view.Text = item
                        )
        // Replaces Spacing(6)
                    // new ScrollViewer()
                    // .VerticalScroll(ScrollMode.Auto)
                    // .Content(
                    //     new StackPanel()
                    //         .Vertical()
                    //         .Spacing(6)
                    //         .Children(Enumerable.Range(1, 15).Select(i => new TextBlock().Text($"Line {i} - The quick brown fox jumps over the lazy dog.")).ToArray())
                    // )
                )
            )
        ))
    .RunAsync();

partial class NgspiceInterop
{
    [SupportedOSPlatform("browser")]
    [JSImport("simulationOnNgspice", "NgspiceInterop")]
    public static partial void Run(
        string netlist,
        string targetNode,
        [JSMarshalAs<JSType.Function<JSType.String>>] Action<string> onLog,
        [JSMarshalAs<JSType.Function<JSType.Number>>] Action<double> onConversionComplete
    );
}

partial class VerilogInterop
{
    [SupportedOSPlatform("browser")]
    [JSImport("init", "VerilogInterop")]
    public static partial void Init();

    [SupportedOSPlatform("browser")]
    [JSImport("start", "VerilogInterop")]
    public static partial void Start();

    [SupportedOSPlatform("browser")]
    [JSImport("shouldSample", "VerilogInterop")]
    public static partial bool ShouldSample();

    [SupportedOSPlatform("browser")]
    [JSImport("getADCCode", "VerilogInterop")]
    public static partial int GetADCCode();

    [SupportedOSPlatform("browser")]
    [JSImport("getDACCode", "VerilogInterop")]
    public static partial int GetDACCode();

    [SupportedOSPlatform("browser")]
    [JSImport("setLessThan", "VerilogInterop")]
    public static partial void SetLessThan();

    [SupportedOSPlatform("browser")]
    [JSImport("setMoreThan", "VerilogInterop")]
    public static partial void SetMoreThan();

    [SupportedOSPlatform("browser")]
    [JSImport("isDone", "VerilogInterop")]
    public static partial bool IsDone();
}
