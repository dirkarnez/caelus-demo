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

double inputFreqMHz = 20;
double samplingFreqMHz = 1000;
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
            VerilogInterop.InitVerilog(msg => Console.WriteLine($"c#: {msg}"));

            if (!isRunning.Value) {
                return;
            }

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
                double targetVoltageLevel = 1;

                if (index.Value > 50)
                {
                    isRunning.Value = false;
                }
                else
                {
                    double x = Math.Sin(2 * Math.PI * inputFreqMHz * 1e6 * (index.Value * 1e-9)) + 1;

                    NgspiceInterop.Run(@$"* Voltage comparison
Vin ain 0 {x}
Bcomparator node_comparator 0 v = (v(ain) > {targetVoltageLevel}) ? 1 : 0
.print v(ain) v({node})
.op
.end
", node, debugMessage => Console.WriteLine($"ngspice: {debugMessage}"), digitalVoltage => Console.WriteLine($"ngspice: digitalVoltage: {digitalVoltage}"));

                    inputSignalValues.Add(x);
                    // adcValues.Add(x);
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
                        .Content(new TextBlock().BindText(isRunning, running => running ? "Stop and reset" : "Start the ADC until t = 50ns"))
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
    [JSImport("simulationOnVerilog", "VerilogInterop")]
    public static partial void InitVerilog(
        [JSMarshalAs<JSType.Function<JSType.String>>] Action<string> onLog
    );
}
