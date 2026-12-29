import createNgspice from "./libngspice-emscripten-prebuilt-c5314f2386530dcdff888e28e62dd18fd4892a9c0/ngspice.mjs";



let ngspice = null;

// let vecMap = {};

// export async function initNgspice() {
// /*onLog, onGetDacVoltage, onTimestep*/
//     ngspice = await createNgspice();

//     // 1. Setup Virtual FS
//     try {
//         ngspice.FS.mkdirTree('/usr/local/share/ngspice/scripts');
//         ngspice.FS.writeFile('/usr/local/share/ngspice/scripts/spinit', '* empty spinit\n');
//         ngspice.FS.mkdirTree('/share/ngspice/scripts');
//         ngspice.FS.writeFile('/share/ngspice/scripts/spinit', '* empty spinit\n');
//         ngspice.FS.mkdirTree('/proc');
//         ngspice.FS.writeFile(
//             '/proc/meminfo',
//             'MemTotal:       2097152 kB\nMemFree:        1048576 kB\nMemAvailable:   1048576 kB\n'
//         );
//     } catch (e) { /* Ignore if FS is not exposed */ }

//     // 2. Callbacks bridging Emscripten C pointers -> C# delegates
//     const sendChar = ngspice.addFunction((strPtr, id, userData) => {
//         onLog(ngspice.UTF8ToString(strPtr));
//         return 0;
//     }, 'iiii');

//     const sendInitData = ngspice.addFunction((vecInfoAllPtr, id, userData) => {
//         const vecCount = ngspice.HEAP32[(vecInfoAllPtr + 16) >> 2];
//         const vecsArrayPtr = ngspice.HEAP32[(vecInfoAllPtr + 20) >> 2];

//         vecMap = {};
//         for (let i = 0; i < vecCount; i++) {
//             const vecInfoPtr = ngspice.HEAP32[(vecsArrayPtr >> 2) + i];
//             const namePtr = ngspice.HEAP32[(vecInfoPtr + 4) >> 2];
//             const rawName = ngspice.UTF8ToString(namePtr).toLowerCase();
//             vecMap[rawName] = i;
//             if (rawName.startsWith('v(') && rawName.endsWith(')')) {
//                 vecMap[rawName.slice(2, -1)] = i;
//             }
//         }
//         return 0;
//     }, 'iiii');

//     const getVSRCData = ngspice.addFunction((voltPtr, time, nodeNamePtr, id, userData) => {
//         const nodeName = ngspice.UTF8ToString(nodeNamePtr).toLowerCase();
//         if (nodeName === 'vdac') {
//             ngspice.HEAPF64[voltPtr >> 3] = onGetDacVoltage(time);
//         }
//         return 0;
//     }, 'iidiii');

//     const sendData = ngspice.addFunction((vecValuesAllPtr, count, id, userData) => {
//         const vecsaPtr = ngspice.HEAP32[(vecValuesAllPtr + 8) >> 2];
//         const getVal = (name) => {
//             const idx = vecMap[name];
//             if (idx === undefined) return 0;
//             const vecValPtr = ngspice.HEAP32[(vecsaPtr >> 2) + idx];
//             return ngspice.HEAPF64[(vecValPtr + 8) >> 3];
//         };

//         // Pass extracted node voltages directly to C# SAR logic
//         onTimestep(
//             getVal('time'),
//             getVal('smp'),
//             getVal('clk'),
//             getVal('comp'),
//             getVal('sh')
//         );
//         return 0;
//     }, 'iiiii');

//     // 3. Initialize Ngspice
//     ngspice._ngSpice_Init(
//         sendChar,
//         ngspice.addFunction(() => 0, 'iiii'),
//         ngspice.addFunction(() => 0, 'iiiiii'),
//         sendData,
//         sendInitData,
//         ngspice.addFunction(() => 0, 'iiii'),
//         0
//     );

//     ngspice._ngSpice_Init_Sync(
//         getVSRCData,
//         ngspice.addFunction(() => 0, 'iidiii'),
//         ngspice.addFunction(() => 0, 'ididiiii'),
//         0,
//         0
//     );
// }

// export function loadCircuit(netlist) {
//     const lines = netlist.split('\n');
//     const ptrArray = ngspice._malloc((lines.length + 1) * 4);

//     const linePtrs = lines.map((line, i) => {
//         const p = ngspice.stringToNewUTF8(line);
//         ngspice.HEAP32[(ptrArray >> 2) + i] = p;
//         return p;
//     });
//     ngspice.HEAP32[(ptrArray >> 2) + lines.length] = 0;

//     const status = ngspice._ngSpice_Circ(ptrArray);

//     linePtrs.forEach((p) => ngspice._free(p));
//     ngspice._free(ptrArray);
//     return status;
// }

// export function sendCommand(cmd) {
//     const ptr = ngspice.stringToNewUTF8(cmd);
//     ngspice._ngSpice_Command(ptr);
//     ngspice._free(ptr);
// }

// export function isRunning() {
//     return ngspice._ngSpice_running() !== 0;
// }

let currentDacVoltage = 0.0;
let currentSampleVoltage = 0.0;

// Exported setters so C# (or Verilator JS) can update them anytime
export function setDacVoltage(voltage) {
    currentDacVoltage = voltage;
}

export function setSampleVoltage(voltage) {
    currentSampleVoltage = voltage;
}

function sendSpiceCommand(ngspice, cmd) {
    if (!ngspice) {
        return;
    }

    const ptr = ngspice.stringToNewUTF8(cmd);
    ngspice._ngSpice_Command(ptr);
    ngspice._free(ptr);
}

export async function simulationOnNgspice(onLog, onConversionComplete) {
    if (!ngspice) {
        // Create the default search paths in Emscripten's virtual FS before _ngSpice_Init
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
        } catch (e) {
            // Ignore if FS is not exposed
        }
        ngspice = await createNgspice();
    } else {
        sendSpiceCommand(ngspice, 'destroy all');

        // 2. Unload the current circuit before passing a new one via ngSpice_Circ
        sendSpiceCommand(ngspice, 'remcirc');
    }

    // --- SAR ADC State Machine (Runs in JS) ---
    const VREF = 3.3;
    const N_BITS = 4;

    let vecMap = {};
    let prevClk = 0;
    let prevSmp = 0;

    let bitIndex = N_BITS - 1;     // MSB first (3 down to 0)
    let sarRegister = 0;           // Confirmed bits
    let trialCode = 1 << (N_BITS - 1); // Start trial at mid-scale (0b1000 = 8)
    let currentDacVoltage = (trialCode / (1 << N_BITS)) * VREF;
    let converting = false;

    // 1. SendChar: Forward SPICE errors
    const sendChar = ngspice.addFunction((strPtr, id, userData) => {
        // console.log(ngspice.UTF8ToString(strPtr));
        onLog(ngspice.UTF8ToString(strPtr));
        return 0;
    }, 'iiii');

    // // 2. SendInitData: Map node names to array indices
    // const sendInitData = ngspice.addFunction((vecInfoAllPtr, id, userData) => {
    //     const vecCount = ngspice.HEAP32[(vecInfoAllPtr + 16) >> 2];
    //     const vecsArrayPtr = ngspice.HEAP32[(vecInfoAllPtr + 20) >> 2];

    //     vecMap = {};
    //     for (let i = 0; i < vecCount; i++) {
    //         const vecInfoPtr = ngspice.HEAP32[(vecsArrayPtr >> 2) + i];
    //         const namePtr = ngspice.HEAP32[(vecInfoPtr + 4) >> 2];
    //         vecMap[ngspice.UTF8ToString(namePtr).toLowerCase()] = i;
    //     }
    //     return 0;
    // }, 'iiii');

    // 5. int SendInitData(pvecinfoall data, int id, void* userData)
    // Map vector names -> indices before simulation starts
    const sendInitData = ngspice.addFunction((vecInfoAllPtr, id, userData) => {
        const vecCount = ngspice.HEAP32[(vecInfoAllPtr + 16) >> 2];
        const vecsArrayPtr = ngspice.HEAP32[(vecInfoAllPtr + 20) >> 2];

        vecMap = {};
        for (let i = 0; i < vecCount; i++) {
            const vecInfoPtr = ngspice.HEAP32[(vecsArrayPtr >> 2) + i];
            const namePtr = ngspice.HEAP32[(vecInfoPtr + 4) >> 2];
            const rawName = ngspice.UTF8ToString(namePtr).toLowerCase();
            vecMap[rawName] = i;
            // Also store stripped name (e.g. 'v(clk)' -> 'clk') for compatibility
            if (rawName.startsWith('v(') && rawName.endsWith(')')) {
                vecMap[rawName.slice(2, -1)] = i;
            }
        }
        return 0;
    }, 'iiii');



    // 3. GetVSRCData: SPICE pulls the DAC voltage from JS on every timestep
    // Voltage Source
    // Signature: int GetVSRCData(double* voltage, double time, char* nodeName, int id, void* userData)
    const getVSRCData = ngspice.addFunction((voltPtr, time, nodeNamePtr, id, userData) => {
        const nodeName = ngspice.UTF8ToString(nodeNamePtr).toLowerCase();
        if (nodeName === 'vdac') {
            // Write double (64-bit float) directly to the pointer SPICE provided
            ngspice.HEAPF64[voltPtr >> 3] = currentDacVoltage;
        }
        return 0;
    }, 'iidiii');

    // Stream timesteps from SPICE -> JS SAR logic
    const sendData = ngspice.addFunction((vecValuesAllPtr, count, id, userData) => {
        const vecsaPtr = ngspice.HEAP32[(vecValuesAllPtr + 8) >> 2];

        const getVal = (name) => {
            const idx = vecMap[name];
            if (idx === undefined) return 0;
            const vecValPtr = ngspice.HEAP32[(vecsaPtr >> 2) + idx];
            return ngspice.HEAPF64[(vecValPtr + 8) >> 3];
        };

        const time = getVal('time');
        const smp = getVal('smp');
        const clk = getVal('clk');
        const compOut = getVal('comp');
        const shActual = getVal('sh');

        // onConversionComplete();

        // Falling edge of Sample clock -> Start conversion
        if (prevSmp >= 1.65 && smp < 1.65) {
            converting = true;
            bitIndex = N_BITS - 1;
            sarRegister = 0;
            trialCode = 1 << bitIndex;
            currentDacVoltage = (trialCode / (1 << N_BITS)) * VREF;
        }

        // Rising edge of SAR clock -> Latch comparator & step binary search
        if (converting && prevClk < 1.65 && clk >= 1.65) {
            if (compOut >= 1.65) {
                sarRegister |= (1 << bitIndex);
            }

            bitIndex--;

            if (bitIndex >= 0) {
                trialCode = sarRegister | (1 << bitIndex);
                currentDacVoltage = (trialCode / (1 << N_BITS)) * VREF;
            } else {
                converting = false;
                const quantizedV = (sarRegister / (1 << N_BITS)) * VREF;
                console.log(
                    `[t=${(time * 1e6).toFixed(2)}us] Actual S&H: ${shActual.toFixed(3)}V | ` +
                    `SAR Code: 0b${sarRegister.toString(2).padStart(N_BITS, '0')} (${sarRegister}) | ` +
                    `Quantized: ${quantizedV.toFixed(3)}V`
                );
            }
        }

        prevSmp = smp;
        prevClk = clk;
        return 0;
    }, 'iiiii');

    // 5. Initialize Ngspice with Sync callbacks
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
        0, // ident
        0  // userData
    );

    /*
    20MHz = 50ns per period
    y = sin(2*pi*20*10^6 * x) + 1

    100MHz = 10ns per sample

    sin(2*pi*20*10^6 * (2*10^-8)) + 1 = Math.sin(2 * Math.PI * 20e6 * (2e-8)) + 1 = 1.5877852522924734
    sin(2*pi*20*10^6 * (1*10^-8)) + 1 = Math.sin(2 * Math.PI * 20e6 * (1e-8)) + 1 = 1.9510565162951536
    sin(2*pi*20*10^6 * (3*10^-8)) + 1 = Math.sin(2 * Math.PI * 20e6 * (3e-8)) + 1 = 0.412214747707527
    sin(2*pi*20*10^6 * (4*10^-8)) + 1 = Math.sin(2 * Math.PI * 20e6 * (4e-8)) + 1 = 0.04894348370484636
    sin(2*pi*20*10^6 * (5*10^-8)) + 1 = Math.sin(2 * Math.PI * 20e6 * (5e-8)) + 1 = 0.9999999999999998
    */


    // 6. Pure SPICE Netlist (NO leading newline, NO leading indentation)
    const netlist = [
        '* Closed-Loop 4-Bit SAR ADC (Pure Analog SPICE + JS Feedback)',
        '.param VREF=2',
        'Vin ain 0 SIN(1 1 25MEG)', /*  defines a 25 MHz sine wave voltage source that oscillates between 0 V and 2 V. */
        
        'S1 ain sample_and_hold sample 0 SW_MOD',
        'Chold sample_and_hold 0 10p',
        
        '.model SW_MOD SW(Vt=1.65 Ron=10 Roff=1G)',
        'Vdac vdac 0 EXTERNAL',
        'Bcomparator comparator 0 V = 1.65 * (1 + tanh(1000 * (V(sample_and_hold) - V(vdac))))',
        
        '.save v(sample) v(clk) v(comparator) v(sample_and_hold) v(vdac)',
        '.tran 25n 25u',
        '.end'
    ].join('\n');


    /*

const netlist = [
    '* Mixed-Signal Co-Sim: Verilog-Driven SAR ADC Analog Frontend',
    '.param VREF=2',
    'Vin ain 0 SIN({VREF/2} {VREF/2} 25MEG)',
    'Vsmp smp 0 EXTERNAL',
    'Vdac vdac 0 EXTERNAL',
    'S1 ain sample_and_hold smp 0 SW_MOD',
    'Chold sample_and_hold 0 10p',
    '.model SW_MOD SW(Vt={VREF/2} Ron=10 Roff=1G)',
    'Bcomp comp 0 V = {VREF/2} * (1 + tanh(1000 * (V(sample_and_hold) - V(vdac))))',
    '.save v(smp) v(comp) v(sample_and_hold) v(vdac)',
    '.end'
];
    */

    // Load circuit directly into memory via _ngSpice_Circ (bypasses FS & 'source' completely)
    const lines = netlist.split('\n');
    const ptrArray = ngspice._malloc((lines.length + 1) * 4);

    const linePtrs = lines.map((line, i) => {
        const p = ngspice.stringToNewUTF8(line);
        ngspice.HEAP32[(ptrArray >> 2) + i] = p;
        return p;
    });

    ngspice.HEAP32[(ptrArray >> 2) + lines.length] = 0; // NULL terminator


    if (ngspice._ngSpice_Circ(ptrArray) !== 0) {
        console.error("ERROR: failed to send testbench netlist");
    }

    linePtrs.forEach((p) => ngspice._free(p));
    ngspice._free(ptrArray);

    // Non-blocking poll loop (replaces std::this_thread::sleep_for)
    const pollInterval = setInterval(() => {
        if (!ngspice._ngSpice_running()) {
            clearInterval(pollInterval);
            console.log("!!!!!!!Simulation finished.");
        }
    }, 10);


    sendSpiceCommand(ngspice, 'run');
}
