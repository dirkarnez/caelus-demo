```
using System.Runtime.InteropServices.JavaScript;
using System.Runtime.Versioning;
using Aprillz.MewUI;
using Aprillz.MewUI.Controls;
using Aprillz.MewUI.MewCharts.Views;

[assembly: SupportedOSPlatform("browser")]

BrowserPlatform.Register();
MewVGBrowserBackend.Register();

var adcSimulator = new SarAdcSimulator();

// Import the wrapper and run the simulation
await JSHost.ImportAsync("NgspiceInterop", "./ngspice-wrapper.mjs");
_ = adcSimulator.RunAsync(); // Run asynchronously alongside the UI

await Application.Create()
    .BuildMainWindow(() => new Window()
        .Title("MewUI SAR ADC")
        .Padding(16)
        .Content(
            new StackPanel()
                .Spacing(8)
                .Children(
                    new Label()
                        .Text("Closed-Loop 4-Bit SAR ADC")
                        .FontSize(18)
                        .Bold(),
                    new CartesianChart
                    {
                        Series =
                        [
                            new LineSeries<double>(2, 1, 3, 5, 3, 4, 6),
                        ],
                    }.Height(300))))
    .RunAsync();

// --- SAR ADC State Machine in C# ---
public class SarAdcSimulator
{
    private const double VRef = 3.3;
    private const int NBits = 4;

    private double _prevClk = 0;
    private double _prevSmp = 0;

    private int _bitIndex = NBits - 1;
    private int _sarRegister = 0;
    private int _trialCode = 1 << (NBits - 1);
    private double _currentDacVoltage = ((1 << (NBits - 1)) / (double)(1 << NBits)) * VRef;
    private bool _converting = false;

    public async Task RunAsync()
    {
        await NgspiceInterop.InitNgspice(
            onLog: msg => Console.WriteLine(msg),
            onGetDacVoltage: time => _currentDacVoltage,
            onTimestep: ProcessTimestep
        );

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

        if (NgspiceInterop.LoadCircuit(netlist) != 0)
        {
            Console.Error.WriteLine("ERROR: failed to send testbench netlist");
            return;
        }

        NgspiceInterop.SendCommand("run");

        // Non-blocking poll loop replacing setInterval
        while (NgspiceInterop.IsRunning())
        {
            await Task.Delay(10);
        }

        Console.WriteLine("!!!!!!!Simulation finished.");
    }

    private void ProcessTimestep(double time, double smp, double clk, double compOut, double shActual)
    {
        // Falling edge of Sample clock -> Start conversion
        if (_prevSmp >= 1.65 && smp < 1.65)
        {
            _converting = true;
            _bitIndex = NBits - 1;
            _sarRegister = 0;
            _trialCode = 1 << _bitIndex;
            _currentDacVoltage = (_trialCode / (double)(1 << NBits)) * VRef;
        }

        // Rising edge of SAR clock -> Latch comparator & step binary search
        if (_converting && _prevClk < 1.65 && clk >= 1.65)
        {
            if (compOut >= 1.65)
            {
                _sarRegister |= (1 << _bitIndex);
            }

            _bitIndex--;

            if (_bitIndex >= 0)
            {
                _trialCode = _sarRegister | (1 << _bitIndex);
                _currentDacVoltage = (_trialCode / (double)(1 << NBits)) * VRef;
            }
            else
            {
                _converting = false;
                double quantizedV = (_sarRegister / (double)(1 << NBits)) * VRef;
                string binaryStr = Convert.ToString(_sarRegister, 2).PadLeft(NBits, '0');

                Console.WriteLine(
                    $"[t={time * 1e6:F2}us] Actual S&H: {shActual:F3}V | " +
                    $"SAR Code: 0b{binaryStr} ({_sarRegister}) | " +
                    $"Quantized: {quantizedV:F3}V"
                );
            }
        }

        _prevSmp = smp;
        _prevClk = clk;
    }
}

// --- JS Interop Bindings ---
partial class NgspiceInterop
{
    [SupportedOSPlatform("browser")]
    [JSImport("initNgspice", "NgspiceInterop")]
    public static partial Task InitNgspice(
        [JSMarshalAs<JSType.Function<JSType.String>>] Action<string> onLog,
        [JSMarshalAs<JSType.Function<JSType.Number, JSType.Number>>] Func<double, double> onGetDacVoltage,
        [JSMarshalAs<JSType.Function<JSType.Number, JSType.Number, JSType.Number, JSType.Number, JSType.Number>>] Action<double, double, double, double, double> onTimestep
    );

    [SupportedOSPlatform("browser")]
    [JSImport("loadCircuit", "NgspiceInterop")]
    public static partial int LoadCircuit(string netlist);

    [SupportedOSPlatform("browser")]
    [JSImport("sendCommand", "NgspiceInterop")]
    public static partial void SendCommand(string cmd);

    [SupportedOSPlatform("browser")]
    [JSImport("isRunning", "NgspiceInterop")]
    public static partial bool IsRunning();
}

```
```
import createNgspice from "./libngspice-emscripten-prebuilt-c5314f2386530dcdff888e28e62dd18fd4892a9c0/ngspice.mjs";

let ngspice = null;
let vecMap = {};

export async function initNgspice(onLog, onGetDacVoltage, onTimestep) {
    ngspice = await createNgspice();

    // 1. Setup Virtual FS
    try {
        ngspice.FS.mkdirTree('/usr/local/share/ngspice/scripts');
        ngspice.FS.writeFile('/usr/local/share/ngspice/scripts/spinit', '* empty spinit\n');
        ngspice.FS.mkdirTree('/share/ngspice/scripts');
        ngspice.FS.writeFile('/share/ngspice/scripts/spinit', '* empty spinit\n');
        ngspice.FS.mkdirTree('/proc');
        ngspice.FS.writeFile(
            '/proc/meminfo',
            'MemTotal:       2097152 kB\nMemFree:        1048576 kB\nMemAvailable:   1048576 kB\n'
        );
    } catch (e) { /* Ignore if FS is not exposed */ }

    // 2. Callbacks bridging Emscripten C pointers -> C# delegates
    const sendChar = ngspice.addFunction((strPtr, id, userData) => {
        onLog(ngspice.UTF8ToString(strPtr));
        return 0;
    }, 'iiii');

    const sendInitData = ngspice.addFunction((vecInfoAllPtr, id, userData) => {
        const vecCount = ngspice.HEAP32[(vecInfoAllPtr + 16) >> 2];
        const vecsArrayPtr = ngspice.HEAP32[(vecInfoAllPtr + 20) >> 2];

        vecMap = {};
        for (let i = 0; i < vecCount; i++) {
            const vecInfoPtr = ngspice.HEAP32[(vecsArrayPtr >> 2) + i];
            const namePtr = ngspice.HEAP32[(vecInfoPtr + 4) >> 2];
            const rawName = ngspice.UTF8ToString(namePtr).toLowerCase();
            vecMap[rawName] = i;
            if (rawName.startsWith('v(') && rawName.endsWith(')')) {
                vecMap[rawName.slice(2, -1)] = i;
            }
        }
        return 0;
    }, 'iiii');

    const getVSRCData = ngspice.addFunction((voltPtr, time, nodeNamePtr, id, userData) => {
        const nodeName = ngspice.UTF8ToString(nodeNamePtr).toLowerCase();
        if (nodeName === 'vdac') {
            ngspice.HEAPF64[voltPtr >> 3] = onGetDacVoltage(time);
        }
        return 0;
    }, 'iidiii');

    const sendData = ngspice.addFunction((vecValuesAllPtr, count, id, userData) => {
        const vecsaPtr = ngspice.HEAP32[(vecValuesAllPtr + 8) >> 2];
        const getVal = (name) => {
            const idx = vecMap[name];
            if (idx === undefined) return 0;
            const vecValPtr = ngspice.HEAP32[(vecsaPtr >> 2) + idx];
            return ngspice.HEAPF64[(vecValPtr + 8) >> 3];
        };

        // Pass extracted node voltages directly to C# SAR logic
        onTimestep(
            getVal('time'),
            getVal('smp'),
            getVal('clk'),
            getVal('comp'),
            getVal('sh')
        );
        return 0;
    }, 'iiiii');

    // 3. Initialize Ngspice
    ngspice._ngSpice_Init(
        sendChar,
        ngspice.addFunction(() => 0, 'iiii'),
        ngspice.addFunction(() => 0, 'iiiiii'),
        sendData,
        sendInitData,
        ngspice.addFunction(() => 0, 'iiii'),
        0
    );

    ngspice._ngSpice_Init_Sync(
        getVSRCData,
        ngspice.addFunction(() => 0, 'iidiii'),
        ngspice.addFunction(() => 0, 'ididiiii'),
        0,
        0
    );
}

export function loadCircuit(netlist) {
    const lines = netlist.split('\n');
    const ptrArray = ngspice._malloc((lines.length + 1) * 4);

    const linePtrs = lines.map((line, i) => {
        const p = ngspice.stringToNewUTF8(line);
        ngspice.HEAP32[(ptrArray >> 2) + i] = p;
        return p;
    });
    ngspice.HEAP32[(ptrArray >> 2) + lines.length] = 0;

    const status = ngspice._ngSpice_Circ(ptrArray);

    linePtrs.forEach((p) => ngspice._free(p));
    ngspice._free(ptrArray);
    return status;
}

export function sendCommand(cmd) {
    const ptr = ngspice.stringToNewUTF8(cmd);
    ngspice._ngSpice_Command(ptr);
    ngspice._free(ptr);
}

export function isRunning() {
    return ngspice._ngSpice_running() !== 0;
}

```