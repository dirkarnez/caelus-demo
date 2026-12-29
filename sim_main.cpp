// // DESCRIPTION: Verilator: Verilog example module
// //
// // This file ONLY is placed under the Creative Commons Public Domain, for
// // any use, without warranty, 2017 by Wilson Snyder.
// // SPDX-License-Identifier: CC0-1.0
// //======================================================================

// // Include common routines
// #include <verilated.h>
// // Include model header, generated from Verilating "top.v"
// #include "Vtop.h"

// int main(int argc, char** argv) {
//     // See a similar example walkthrough in the verilator manpage.

//     // This is intended to be a minimal example.  Before copying this to start a
//     // real project, it is better to start with a more complete example,
//     // e.g. examples/c_tracing.

//     // Construct a VerilatedContext to hold simulation time, etc.
//     VerilatedContext* const contextp = new VerilatedContext;

//     // Pass arguments so Verilated code can see them, e.g. $value$plusargs
//     // This needs to be called before you create any model
//     contextp->commandArgs(argc, argv);

//     // Construct the Verilated model, from Vtop.h generated from Verilating "top.v"
//     Vtop* const top = new Vtop{contextp};

//     // Simulate until $finish
//     while (!contextp->gotFinish()) {

//         // Evaluate model
//         top->eval();
//     }

//     // Final model cleanup
//     top->final();

//     // Destroy model
//     delete top;

//     // Return good completion status
//     return 0;
// }



#include <emscripten.h>
#include "Vadder.h"
#include "verilated.h"

static VerilatedContext* contextp = nullptr;
static Vadder* dut = nullptr;

extern "C" {

EMSCRIPTEN_KEEPALIVE
void sim_init() {
    if (!contextp) {
        contextp = new VerilatedContext;
        dut = new Vadder{contextp};
    }
}

EMSCRIPTEN_KEEPALIVE
void sim_eval() {
    if (dut) {
        dut->eval();
        contextp->timeInc(1);
    }
}

EMSCRIPTEN_KEEPALIVE
void sim_set_a(uint32_t val) {
    if (dut) dut->a = val;
}

EMSCRIPTEN_KEEPALIVE
void sim_set_b(uint32_t val) {
    if (dut) dut->b = val;
}

EMSCRIPTEN_KEEPALIVE
uint32_t sim_get_sum() {
    return dut ? dut->sum : 0;
}

EMSCRIPTEN_KEEPALIVE
uint32_t sim_get_carry_out() {
    return dut ? dut->carry_out : 0;
}

EMSCRIPTEN_KEEPALIVE
void sim_free() {
    if (dut) {
        dut->final();
        delete dut;
        dut = nullptr;
    }
    
    if (contextp) {
        delete contextp;
        contextp = nullptr;
    }
}

} // extern "C"