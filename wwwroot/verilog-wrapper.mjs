import createDigitalBackend from "./sar-adc-digital-emscripten-prebuilt/sim_main.js";

globalThis.verilogBackend = await createDigitalBackend();

export function init() {
    globalThis.verilogBackend._sim_init();
}

export function start() {
    
}

export function tick() {
    globalThis.verilogBackend.sim_tick();
}

export function isRunning() {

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

export function free() {
    globalThis.verilogBackend._sim_free();
}

