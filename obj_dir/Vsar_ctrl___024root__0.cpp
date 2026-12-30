// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsar_ctrl.h for the primary calling header

#include "Vsar_ctrl__pch.h"

void Vsar_ctrl___024root___eval_sample(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_sample\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsar_ctrl___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

bool Vsar_ctrl___024root___eval_ico(Vsar_ctrl___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_ico\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[1U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[1U]) 
                                     | (::IData)((::IData)(firstIteration)));
    {
        // Inlined CFunc: _eval_triggers_vec__ico
        vlSelfRef.__VicoTriggered[0U] = (::QData)((::IData)(
                                                            (((((::IData)(vlSelfRef.__VprimaryPorts.analog_comparison_input) 
                                                                != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__analog_comparison_input__0)) 
                                                               << 3U) 
                                                              | (((::IData)(vlSelfRef.__VprimaryPorts.start) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__start__0)) 
                                                                 << 2U)) 
                                                             | ((((::IData)(vlSelfRef.__VprimaryPorts.reset_n) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__reset_n__0)) 
                                                                 << 1U) 
                                                                | ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                                   != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
        vlSelfRef.__Vtrigprevexpr___TOP__reset_n__0 
            = vlSelfRef.__VprimaryPorts.reset_n;
        vlSelfRef.__Vtrigprevexpr___TOP__start__0 = vlSelfRef.__VprimaryPorts.start;
        vlSelfRef.__Vtrigprevexpr___TOP__analog_comparison_input__0 
            = vlSelfRef.__VprimaryPorts.analog_comparison_input;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsar_ctrl___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsar_ctrl___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
void Vsar_ctrl___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);

bool Vsar_ctrl___024root___eval_act(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_act\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (::QData)((::IData)(
                                                            ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                             & (~ (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__1)))));
        vlSelfRef.__Vtrigprevexpr___TOP__clk__1 = vlSelfRef.__VprimaryPorts.clk;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsar_ctrl___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vsar_ctrl___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

bool Vsar_ctrl___024root___eval_inact(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_inact\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vsar_ctrl___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
extern const ::VlUnpacked<::CData/*4:0*/, 16> Vsar_ctrl__ConstPool__CONSARRAY_0;
extern const ::VlUnpacked<::CData/*0:0*/, 16> Vsar_ctrl__ConstPool__CONSARRAY_1;
extern const ::VlUnpacked<::CData/*3:0*/, 16> Vsar_ctrl__ConstPool__CONSARRAY_2;
extern const ::VlUnpacked<::CData/*0:0*/, 16> Vsar_ctrl__ConstPool__CONSARRAY_3;
void Vsar_ctrl___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vsar_ctrl___024root___eval_nba(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_nba\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vsar_ctrl___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((((1ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    ::CData/*3:0*/ __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0 = 0;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0 
                        = ((((::IData)(vlSelfRef.__VprimaryPorts.should_sample) 
                             << 3U) | ((::IData)(vlSelfRef.__VprimaryPorts.is_running) 
                                       << 2U)) | (((::IData)(vlSelfRef.__VprimaryPorts.start) 
                                                   << 1U) 
                                                  | (::IData)(vlSelfRef.__VprimaryPorts.reset_n)));
                    if ((0U != (1U & Vsar_ctrl__ConstPool__CONSARRAY_0
                                [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0]))) {
                        vlSelfRef.__VprimaryPorts.is_running 
                            = Vsar_ctrl__ConstPool__CONSARRAY_1
                            [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0];
                    }
                    if ((0U != (2U & Vsar_ctrl__ConstPool__CONSARRAY_0
                                [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0]))) {
                        vlSelfRef.__VprimaryPorts.should_sample 
                            = Vsar_ctrl__ConstPool__CONSARRAY_1
                            [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0];
                    }
                    if ((0U != (4U & Vsar_ctrl__ConstPool__CONSARRAY_0
                                [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0]))) {
                        vlSelfRef.__VprimaryPorts.dac_out 
                            = Vsar_ctrl__ConstPool__CONSARRAY_2
                            [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0];
                    }
                    if ((0U != (8U & Vsar_ctrl__ConstPool__CONSARRAY_0
                                [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0]))) {
                        vlSelfRef.__VprimaryPorts.result 
                            = Vsar_ctrl__ConstPool__CONSARRAY_2
                            [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0];
                    }
                    if ((0U != (0x10U & Vsar_ctrl__ConstPool__CONSARRAY_0
                                [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0]))) {
                        vlSelfRef.__VprimaryPorts.eoc 
                            = Vsar_ctrl__ConstPool__CONSARRAY_3
                            [__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vtableidx_0];
                    }
                }
            }
        }
        Vsar_ctrl___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vsar_ctrl___024root___eval_obs(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_obs\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vsar_ctrl___024root___eval_react(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_react\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vsar_ctrl___024root___eval_postponed(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_postponed\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vsar_ctrl___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___trigger_anySet__ico\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((2U > n));
    return (0U);
}

bool Vsar_ctrl___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___trigger_anySet__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

void Vsar_ctrl___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vsar_ctrl___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___trigger_clear__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((::IData)(1U) + n);
    } while ((1U > n));
}

#ifdef VL_DEBUG
void Vsar_ctrl___024root___eval_debug_assertions(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_debug_assertions\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.clk 
                      & 0xfeU)))) {
        Verilated::overWidthError("clk");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.reset_n 
                      & 0xfeU)))) {
        Verilated::overWidthError("reset_n");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.start 
                      & 0xfeU)))) {
        Verilated::overWidthError("start");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.analog_comparison_input 
                      & 0xfeU)))) {
        Verilated::overWidthError("analog_comparison_input");
    }
}
#endif  // VL_DEBUG
