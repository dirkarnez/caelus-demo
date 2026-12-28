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

var isRunning = new ObservableValue<bool>(false)
    .OnChanged(async running =>
    {
        if (!running)
        {
            simTimer?.Stop();
            simTimer = null;
            return;
        }

        try
        {
            await NgspiceInterop.InitNgspice(msg => Console.WriteLine($"c#: {msg}"));
            if (!isRunning.Value) return;

            simTimer = new DispatcherTimer().IntervalMs(1000);
            simTimer.OnTick(() =>
            {
                Console.WriteLine("C# ticking");
                clk.Value++;
                values.Add(30.2f);
            });
            simTimer.Start();
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Background task failed: {ex.Message}");
            isRunning.Value = false;
        }
    });


var buttonText = new ObservableValue<string>("Start");

var clk = new ObservableValue<int>(0);

// await JSHost.ImportAsync("MyInterop", "../createNgspicengspice-wrapper.mjs");
// Task<JSObject> a = JsInterop.CreateNgspice();

// var adcSimulator = new SarAdcSimulator();
await JSHost.ImportAsync("NgspiceInterop", "../ngspice-wrapper.mjs");
// _ = adcSimulator.RunAsync(); // Run asynchronously alongside the UI

double freq = 20e6;
double dt = 1e-9; // 1 ns step (1 GSa/s)

var values = new ObservableCollection<double>
{
    10.5f,
    22.0f,
    15.8f
};

// 2. 綁定至 MewCharts 的 LineSeries<T>
var series = new LineSeries<double> 
{ 
    Name = "SAR ADC output",
    Values = values 
};

// RunAsync returns once the window is shown; the page's frame loop drives it from there.
await Application.Create()
    .BuildMainWindow(() => new Window()
        .Title("Naive SAR DAC")
        .Padding(16)
        .Content(
            new StackPanel()
                .Spacing(8)
                .Children(
                    new Label()
                        .Text("Caelus Demo")
                        .FontSize(18)
                        .Bold(),
                    // new Label()
                    //     .BindText(clicks, count => $"Clicked {count} times!"),
                    new CartesianChart
                    {
                        Series =
                        [
                            new LineSeries<double>
                            {
                                Name = "Input signal",
                                Values = new double[] { 2, 1, 3, 5, 3, 4, 6 }
                            },
                            series
                        ],
                        LegendPosition = LegendPosition.Right
                    }.Height(300),
                    new Button()
                        .BindText(isRunning, running => running ? "Stop the ADC" : "Start the ADC")
                        .OnClick(() => isRunning.Value = !isRunning.Value)
                    )))
    .RunAsync();

/*



                    new Button()
                        .Content("Start")
                        .OnClick(() => {


                            // double x = i * 1e-9; // 1 ns step
                            // values.Add(System.Math.Sin(2 * System.Math.PI * 20e6 * x) + 1);
                            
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
