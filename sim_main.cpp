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
    dut->reset_n = 1; // Apply reset initially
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


// EMSCRIPTEN_KEEPALIVE
// void sim_set_a(uint32_t val) {
//     if (dut) dut->a = val;
// }

// EMSCRIPTEN_KEEPALIVE
// void sim_set_b(uint32_t val) {
//     if (dut) dut->b = val;
// }

// EMSCRIPTEN_KEEPALIVE
// uint32_t sim_get_sum() {
//     return dut ? dut->sum : 0;
// }

// EMSCRIPTEN_KEEPALIVE
// uint32_t sim_get_carry_out() {
//     return dut ? dut->carry_out : 0;
// }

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