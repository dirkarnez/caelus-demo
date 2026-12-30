// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vsar_ctrl.h for the primary calling header

#ifndef VERILATED_VSAR_CTRL___024ROOT_H_
#define VERILATED_VSAR_CTRL___024ROOT_H_  // guard

#include "verilated.h"


class Vsar_ctrl__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vsar_ctrl___024root final {
  public:

    // TOP LEVEL PORTS
    union {
        struct {
            VL_IN8(clk,0,0);
            VL_IN8(reset_n,0,0);
            VL_IN8(start,0,0);
            VL_IN8(analog_comparison_output,0,0);
            VL_OUT8(result,3,0);
            VL_OUT8(is_running,0,0);
            VL_OUT8(should_sample,0,0);
            VL_OUT8(eoc,0,0);
        } __VprimaryPorts;
    };

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::CData/*3:0*/ sar_ctrl__DOT__shift_register;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__reset_n__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__start__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__analog_comparison_output__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__clk__1;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__reset_n__1;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 2> __VicoTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vsar_ctrl__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vsar_ctrl___024root(Vsar_ctrl__Syms* symsp, const char* namep);
    ~Vsar_ctrl___024root();
    VL_UNCOPYABLE(Vsar_ctrl___024root);
    VL_UNMOVABLE(Vsar_ctrl___024root);

    // INTERNAL METHODS
};


#endif  // guard
