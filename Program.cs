using System.Linq;
using System.Runtime.Versioning;
using System.Runtime.InteropServices.JavaScript;
using System.Collections.ObjectModel;

using Aprillz.MewUI;
using Aprillz.MewUI.Controls;
using Aprillz.MewUI.MewCharts.Views; // chart controls + series (CartesianChart, LineSeries<T>, ...)

using LiveChartsCore.Measure;

[assembly: SupportedOSPlatform("browser")]

BrowserPlatform.Register();
MewVGBrowserBackend.Register();

DispatcherTimer? simTimer = null;

double inputFreqMHz = 20;
double samplingFreqMHz = 100;
// double dt = 1e-9; // 1 ns step (1 GSa/s)

string node = "node_comparator";
int SAR_ADC_RESOLUTION = 4;

var inputSignalValues = new ObservableCollection<double>();
var inputSignalValuesSeries = new LineSeries<double> { Name = "Input signal", Values = inputSignalValues };

var adcValues = new ObservableCollection<double>();
var adcValuesSeries = new LineSeries<double> { Name = "SAR ADC output", Values = adcValues };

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
            double targetVoltageLevel = 1;


            await VerilogInterop.InitVerilog(msg => Console.WriteLine($"c#: {msg}"));

            if (!isRunning.Value) {
                return;
            }

            simTimer = new DispatcherTimer().IntervalMs(100);
            simTimer.OnTick(() =>
            {
                Console.WriteLine($"index.Value = {index.Value}, x = {Math.Sin(2 * Math.PI * inputFreqMHz * 1e6 * (index.Value * 1e-9)) + 1}");

                Task.Run(async () => {
                    if (index.Value > 51)
                    {
                        isRunning.Value = false;
                    }
                    else
                    {
                        double x = Math.Sin(2 * Math.PI * inputFreqMHz * 1e6 * (index.Value * 1e-9)) + 1;

                        await NgspiceInterop.InitNgspice(@$"* ==========================================================
    * Minimal Bcomparator
    * ==========================================================
    * 1. DC Input Voltage
    Vin ain 0 {x}

    * 2. Comparator checking if Vin > 1.25V
    Bcomparator node_comparator 0 v = (v(ain) > {targetVoltageLevel}) ? 1 : 0

    * 3. Save only the nodes you want, then run .op
    .print v(ain) v({node})
    .op

    .end
    ", node, debugMessage => Console.WriteLine($"ngspice: {debugMessage}"), digitalVoltage => Console.WriteLine($"ngspice: digitalVoltage: {digitalVoltage}"));

                        inputSignalValues.Add(x);
                        // adcValues.Add(x);
                    }

                    index.Value++;
                });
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
// _ = adcSimulator.RunAsync(); // Run asynchronously alongside the UI

// RunAsync returns once the window is shown; the page's frame loop drives it from there.
await Application.Create()
    .BuildMainWindow(() => new Window()
        .Padding(16)
        .Content(
            new StackPanel()
                .Spacing(8)
                .Children(
                    new Label()
                        .Text($"Caelus Demo\n(Naive {SAR_ADC_RESOLUTION}-bit SAR DAC simulation, x-axis: nanoseconds, y-axis: voltage, Sampling Frequency: {samplingFreqMHz}MHz, input: {inputFreqMHz}MHz unit sine wave with unit DC-bias)")
                        .FontSize(18)
                        .Bold(),
                    new CartesianChart
                    {
                        Series = [ inputSignalValuesSeries, adcValuesSeries ],
                        LegendPosition = LegendPosition.Right
                    }.Height(300),
                    new ToggleButton()
                        .BindIsChecked(isRunning)
                        .Content(new TextBlock().BindText(isRunning, running => running ? "Stop the ADC" : "Start the ADC until t = 50ns"))
                )
        ))
    .RunAsync();

/*
                    new Button()
                        .Content("Start")
                        .OnClick(() => {



                            
                            string netlist = string.Join('\n',
                            [
                                "* Closed-Loop 4-Bit SAR ADC (Pure Analog SPICE + C# Feedback)",
                                ".param VREF=3.3",
                                "Vin ain 0 SIN(1.65 1.5 25k)",
                                "Vsmp smp 0 PULSE(0 3.3 0 10n 10n 400n 5u)",
                                "Vclk clk 0 PULSE(0 3.3 800n 10n 10n 490n 1u)",
                                "S1 ain sh smp 0 SW_MOD",
                                "Chold sh 0 10p",
                                ".model SW_MOD SW(Vt=1.65 Ron=10 Roff=1G)",
                                "Vdac vdac 0 EXTERNAL",
                                "Bcomp comp 0 V = 1.65 * (1 + tanh(1000 * (V(sh) - V(vdac))))",
                                ".save v(smp) v(clk) v(comp) v(sh) v(vdac)",
                                ".tran 25n 25u",
                                ".end"
                            ]);

                            Task.Run(async () =>
                            {
                                try
                                {
                                    await NgspiceInterop.InitNgspice(msg => Console.WriteLine($"c#: {msg}"));

                                    var startTimer = new DispatcherTimer().IntervalMs(1000);
                                    startTimer.OnTick(() =>
                                    {
                                        Console.WriteLine($"C# ticking");
                                        clk.Value++;
                                        values.Add(30.2f); // 新增點
                                    });
                                    startTimer.Start();
                                    startTimer.Stop();
                                    startTimer = null;
                                }
                                catch (Exception ex)
                                {
                                    // Always log or handle exceptions here!
                                    Console.WriteLine($"Background task failed: {ex.Message}");
                                }
                            });
                            // .GetAwaiter().GetResult();
                        })
                        
*/


partial class NgspiceInterop
{
    [SupportedOSPlatform("browser")]
    [JSImport("simulationOnNgspice", "NgspiceInterop")]
    public static partial Task InitNgspice(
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
    public static partial Task InitVerilog(
        [JSMarshalAs<JSType.Function<JSType.String>>] Action<string> onLog
    );
}


    // [SupportedOSPlatform("browser")]
    // [JSImport("initNgspice", "NgspiceInterop")]
    // public static partial Task InitNgspice(
    //     [JSMarshalAs<JSType.Function<JSType.String>>] Action<string> onLog,
    //     [JSMarshalAs<JSType.Function<JSType.Number, JSType.Number>>] Func<double, double> onGetDacVoltage,
    //     [JSMarshalAs<JSType.Function<JSType.Number, JSType.Number, JSType.Number, JSType.Number, JSType.Number>>] Action<double, double, double, double, double> onTimestep
    // );

    // [SupportedOSPlatform("browser")]
    // [JSImport("loadCircuit", "NgspiceInterop")]
    // public static partial int LoadCircuit(string netlist);

//     [SupportedOSPlatform("browser")]
//     [JSImport("sendCommand", "NgspiceInterop")]
//     public static partial void SendCommand(string cmd);
