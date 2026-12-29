// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsar_ctrl.h for the primary calling header

#include "Vsar_ctrl__pch.h"

void Vsar_ctrl___024root___ctor_var_reset(Vsar_ctrl___024root* vlSelf);

void Vsar_ctrl___024root__ctor(Vsar_ctrl___024root* vlSelf, Vsar_ctrl__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    // Reset structure values
    Vsar_ctrl___024root___ctor_var_reset(vlSelf);
}

Vsar_ctrl___024root::Vsar_ctrl___024root(Vsar_ctrl__Syms* symsp, const char* namep) {
    Vsar_ctrl___024root__ctor(this, symsp, namep);
}

void Vsar_ctrl___024root__dtor(Vsar_ctrl___024root* vlSelf) {
    // Destroy members
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vsar_ctrl___024root::~Vsar_ctrl___024root() {
    Vsar_ctrl___024root__dtor(this);
}
