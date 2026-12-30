// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vsar_ctrl__pch.h"

//============================================================
// Constructors

Vsar_ctrl::Vsar_ctrl(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vsar_ctrl{_vcontextp__, _vcname__, true} {}

Vsar_ctrl::Vsar_ctrl(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vsar_ctrl__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clk{vlSymsp->vlInst.TOP.__VprimaryPorts.clk}
    , reset_n{vlSymsp->vlInst.TOP.__VprimaryPorts.reset_n}
    , start{vlSymsp->vlInst.TOP.__VprimaryPorts.start}
    , analog_comparison_input{vlSymsp->vlInst.TOP.__VprimaryPorts.analog_comparison_input}
    , dac_out{vlSymsp->vlInst.TOP.__VprimaryPorts.dac_out}
    , result{vlSymsp->vlInst.TOP.__VprimaryPorts.result}
    , is_running{vlSymsp->vlInst.TOP.__VprimaryPorts.is_running}
    , should_sample{vlSymsp->vlInst.TOP.__VprimaryPorts.should_sample}
    , eoc{vlSymsp->vlInst.TOP.__VprimaryPorts.eoc}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vsar_ctrl::Vsar_ctrl(const char* _vcname__)
    : Vsar_ctrl(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vsar_ctrl::~Vsar_ctrl() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vsar_ctrl___024root___eval_debug_assertions(Vsar_ctrl___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vsar_ctrl___024root___eval_static(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD void Vsar_ctrl___024root___eval_initial(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD bool Vsar_ctrl___024root___eval_stl(Vsar_ctrl___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vsar_ctrl___024root___eval_sample(Vsar_ctrl___024root* vlSelf);
bool Vsar_ctrl___024root___eval_ico(Vsar_ctrl___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vsar_ctrl___024root___eval_act(Vsar_ctrl___024root* vlSelf);
bool Vsar_ctrl___024root___eval_inact(Vsar_ctrl___024root* vlSelf);
bool Vsar_ctrl___024root___eval_nba(Vsar_ctrl___024root* vlSelf);
bool Vsar_ctrl___024root___eval_obs(Vsar_ctrl___024root* vlSelf);
bool Vsar_ctrl___024root___eval_react(Vsar_ctrl___024root* vlSelf);
void Vsar_ctrl___024root___eval_postponed(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD void Vsar_ctrl___024root___eval_final(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD void Vsar_ctrl___024root___eval_dump_triggers__stl(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD void Vsar_ctrl___024root___eval_dump_triggers__ico(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD void Vsar_ctrl___024root___eval_dump_triggers__act(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD void Vsar_ctrl___024root___eval_dump_triggers__nba(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD void Vsar_ctrl___024root___eval_dump_triggers__obs(Vsar_ctrl___024root* vlSelf);
VL_ATTR_COLD void Vsar_ctrl___024root___eval_dump_triggers__react(Vsar_ctrl___024root* vlSelf);

void Vsar_ctrl::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vsar_ctrl::eval_step\n"); );
    m_evalLoop.eval();
}

void Vsar_ctrl::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vsar_ctrl___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vsar_ctrl::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vsar_ctrl::evalStatic() {
    Vsar_ctrl___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vsar_ctrl::evalInitial() {
    Vsar_ctrl___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vsar_ctrl::evalStl(bool firstIteration) {
    return Vsar_ctrl___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vsar_ctrl::evalSample() {
    Vsar_ctrl___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vsar_ctrl::evalIco(bool firstIteration) {
    return Vsar_ctrl___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vsar_ctrl::evalAct() {
    return Vsar_ctrl___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vsar_ctrl::evalInact() {
    return Vsar_ctrl___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vsar_ctrl::evalNba() {
    return Vsar_ctrl___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vsar_ctrl::evalObs() {
    return Vsar_ctrl___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vsar_ctrl::evalReact() {
    return Vsar_ctrl___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vsar_ctrl::evalPostponed() {
    Vsar_ctrl___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vsar_ctrl::evalFinal() {
    Vsar_ctrl___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vsar_ctrl::dumpTriggersStl() {
    Vsar_ctrl___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vsar_ctrl::dumpTriggersIco() {
    Vsar_ctrl___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vsar_ctrl::dumpTriggersAct() {
    Vsar_ctrl___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vsar_ctrl::dumpTriggersNba() {
    Vsar_ctrl___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vsar_ctrl::dumpTriggersObs() {
    Vsar_ctrl___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vsar_ctrl::dumpTriggersReact() {
    Vsar_ctrl___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vsar_ctrl::eventsPending() { return false; }

uint64_t Vsar_ctrl::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vsar_ctrl::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vsar_ctrl::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vsar_ctrl::hierName() const { return vlSymsp->name(); }
const char* Vsar_ctrl::modelName() const { return "Vsar_ctrl"; }
unsigned Vsar_ctrl::threads() const { return 1; }
void Vsar_ctrl::prepareClone() const { contextp()->prepareClone(); }
void Vsar_ctrl::atClone() const {
    contextp()->threadPoolpOnClone();
}
