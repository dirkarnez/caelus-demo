import createDigitalBackend from "./sar-adc-digital-emscripten-prebuilt/sim_main.js";

globalThis.verilog = await createDigitalBackend();

export function init() {

}

// export function simulationOnVerilog(onLog) {
//     console.log(`Verilog init`);
// }


export function start() {

}

export function shouldSample() {
    return true;
}

export function getADCCode() {
    return 0b11111;
}

export function getDACCode() {
    return 0b11111; 
}

export function setLessThan() {

}

export function setMoreThan() {

}

export function isDone() {
    return true
}

