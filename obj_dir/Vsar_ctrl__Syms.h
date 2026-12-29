// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VSAR_CTRL__SYMS_H_
#define VERILATED_VSAR_CTRL__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vsar_ctrl.h"

// INCLUDE MODULE CLASSES
#include "Vsar_ctrl___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vsar_ctrl__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vsar_ctrl* const __Vm_modelp;
    const bool __Vm_isRoot;
    std::string __Vm_topNames[2];
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    union {
        struct {
            Vsar_ctrl___024root            TOP;
        } vlInst;
    };

    // CONSTRUCTORS
    Vsar_ctrl__Syms(VerilatedContext* contextp, Vsar_ctrl* modelp, const char* namep, bool isRoot);
    ~Vsar_ctrl__Syms();

    // METHODS
    const char* name() const { return vlInst.TOP.vlNamep; }
};

#endif  // guard
