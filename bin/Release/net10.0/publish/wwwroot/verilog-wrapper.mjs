import createDigitalBackend from "./sar-adc-digital-emscripten-prebuilt/sim_main.js";

globalThis.verilog = await createDigitalBackend();

export function simulationOnVerilog(onLog) {
    console.log(`Verilog init`);
}