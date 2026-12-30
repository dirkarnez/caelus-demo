import createDigitalBackend from "./sar-adc-digital-emscripten-prebuilt/sim_main.js";

try {
    globalThis.verilogBackend = await createDigitalBackend();
} catch (e) {
    console.error(`cannot import verilogBackend`)
}

export function init() {
    console.log(`[verilog-wrapper] init`);
    globalThis.verilogBackend._sim_init();
}

export function start() {
    console.log(`[verilog-wrapper] start`);
    globalThis.verilogBackend._sim_start();
}

export function tick() {
    console.log(`[verilog-wrapper] tick`);
    return globalThis.verilogBackend._sim_tick();
}

export function isRunning() {
    console.log(`[verilog-wrapper] isRunning`);
    return globalThis.verilogBackend._sim_get_is_running() == 1;
}

export function shouldSample() {
    console.log(`[verilog-wrapper] shouldSample`);
    return globalThis.verilogBackend._sim_get_should_sample() == 1;
}

export function getADCCode() {
    console.log(`[verilog-wrapper] getADCCode`);
    return isDone() ? globalThis.verilogBackend._sim_get_result() : 0;
}

export function getDACCode() {
    console.log(`[verilog-wrapper] getDACCode`);
    return globalThis.verilogBackend._sim_get_result();
}

export function setLessThan() {
    globalThis.verilogBackend._sim_set_analog_comparison_output(0);
}

export function setMoreThan() {
    globalThis.verilogBackend._sim_set_analog_comparison_output(1);
}

export function isDone() {
    console.log(`[verilog-wrapper] isDone`);
    return globalThis.verilogBackend._sim_get_eoc() == 1;
}

export function free() {
    console.log(`[verilog-wrapper] free`);
    globalThis.verilogBackend._sim_free();
}

