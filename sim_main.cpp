#include <emscripten.h>
#include "Vsar_ctrl.h"
#include "verilated.h"

static VerilatedContext* context_ptr = nullptr;
static Vsar_ctrl* dut = nullptr;

extern "C" {

EMSCRIPTEN_KEEPALIVE
void sim_init() {
    if (!context_ptr) {
        context_ptr = new VerilatedContext;
    }

    if (!dut) {
        dut = new Vsar_ctrl{context_ptr}; // Link model to contextp
    }

    dut->clk = 0;
    dut->start = 0;
    dut->reset_n = 1;
    dut->eval();

    dut->reset_n = 0; 
    dut->eval();
    
    dut->reset_n = 1;
    dut->eval();
}

EMSCRIPTEN_KEEPALIVE
void sim_start() {
    if (dut) dut->start = 1;
}

EMSCRIPTEN_KEEPALIVE
void sim_tick() {
    if (dut) {
        // Rising edge (0 -> 1)
        dut->clk = 1;
        dut->eval();
        context_ptr->timeInc(1);

        // Falling edge (1 -> 0)
        dut->clk = 0;
        dut->eval();
        context_ptr->timeInc(1);
    }
}


EMSCRIPTEN_KEEPALIVE
uint32_t sim_get_is_running() {
    return dut ? dut->is_running : 0;
}

EMSCRIPTEN_KEEPALIVE
uint32_t sim_get_should_sample() {
    return dut ? dut->should_sample : 0;
}

EMSCRIPTEN_KEEPALIVE
uint32_t sim_get_eoc() {
    return dut ? dut->eoc : 0;
}

EMSCRIPTEN_KEEPALIVE
uint32_t sim_get_result() {
    return dut ? dut->result : 0;
}

EMSCRIPTEN_KEEPALIVE
void sim_set_analog_comparison_output(uint32_t val) {
    if (dut) dut->analog_comparison_output = val;
}


EMSCRIPTEN_KEEPALIVE
void sim_free() {
    if (dut) {
        dut->final();
        delete dut;
        dut = nullptr;
    }
    
    if (context_ptr) {
        delete context_ptr;
        context_ptr = nullptr;
    }
}

} // extern "C"