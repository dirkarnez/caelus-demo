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
                                                            (((((::IData)(vlSelfRef.__VprimaryPorts.comp_out) 
                                                                != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__comp_out__0)) 
                                                               << 3U) 
                                                              | (((::IData)(vlSelfRef.__VprimaryPorts.start) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__start__0)) 
                                                                 << 2U)) 
                                                             | ((((::IData)(vlSelfRef.__VprimaryPorts.rst_n) 
                                                                  != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0)) 
                                                                 << 1U) 
                                                                | ((::IData)(vlSelfRef.__VprimaryPorts.clk) 
                                                                   != (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__clk__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__clk__0 = vlSelfRef.__VprimaryPorts.clk;
        vlSelfRef.__Vtrigprevexpr___TOP__rst_n__0 = vlSelfRef.__VprimaryPorts.rst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__start__0 = vlSelfRef.__VprimaryPorts.start;
        vlSelfRef.__Vtrigprevexpr___TOP__comp_out__0 
            = vlSelfRef.__VprimaryPorts.comp_out;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsar_ctrl___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

bool Vsar_ctrl___024root___eval_act(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_act\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vsar_ctrl___024root___eval_inact(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_inact\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vsar_ctrl___024root___eval_nba(Vsar_ctrl___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsar_ctrl___024root___eval_nba\n"); );
    Vsar_ctrl__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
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
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.rst_n 
                      & 0xfeU)))) {
        Verilated::overWidthError("rst_n");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.start 
                      & 0xfeU)))) {
        Verilated::overWidthError("start");
    }
    if (VL_UNLIKELY(((vlSelfRef.__VprimaryPorts.comp_out 
                      & 0xfeU)))) {
        Verilated::overWidthError("comp_out");
    }
}
#endif  // VL_DEBUG
