import createDigitalBackend from "./sar-adc-digital-emscripten-prebuilt/sim_main.js";

globalThis.verilog = await createDigitalBackend();

export function init() {
    
}

// export function simulationOnVerilog(onLog) {
//     console.log(`Verilog init`);
// }


export function start() {

}

export function clk() {

}

export function getDACCode() {

}

export function isEndOfConversion() {

}

