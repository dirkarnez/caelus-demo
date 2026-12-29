import createDigitalBackend from "./sar-adc-digital-emscripten-prebuilt/sim_main.js";

let verilog = null;

export async function simulationOnVerilog(onLog) {
    if (!ngspice) {
        verilog = await createDigitalBackend();
    }

    console.log(`Verilog init`);
}