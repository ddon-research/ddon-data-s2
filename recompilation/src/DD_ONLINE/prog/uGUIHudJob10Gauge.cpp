// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGUIHudJob10Gauge.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../generated/shared/nGUIHudJob10.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static bool IsEndObjectAnimation(cGUIObject* object) {
    DDON_STUB("IsEndObjectAnimation")
    return {};
}

const MtDTI& uGUIHudJob10Gauge::getDTI() const {
    return uGUIHudJob10Gauge::DTI;
}

void* uGUIHudJob10Gauge::operator new(size_t sz, u32 align) {
    return uGUIHudJob10Gauge::getAllocator()->memAlloc(sz, align, uGUIHudJob10Gauge::DTI.getID());
}

uGUIHudJob10Gauge::uGUIHudJob10Gauge() {
    DDON_STUB("uGUIHudJob10Gauge::uGUIHudJob10Gauge")
    /* stub */
}

uGUIHudJob10Gauge::~uGUIHudJob10Gauge() {
}

void uGUIHudJob10Gauge::updateState(nGUIHudJob10::GAUGE_MODE gaugeMode, f32 gaugeValue, f32 gaugeValueMax) {
    mNextState.mGaugeMode = gaugeMode;
    if (gaugeValueMax > 0.0f) {
        mNextState.mGaugeValue = !((!(0.0f > gaugeValue) ? gaugeValue : 0.0f) > gaugeValueMax) ? (!(0.0f > gaugeValue) ? gaugeValue : 0.0f) : gaugeValueMax;
        mNextState.mGaugeValueMax = gaugeValueMax;
    }
    if (!isShow()) {
        show();
    }
}

__attribute__((weak)) MT_CTSTR uGUIHudJob10Gauge::getLoadArcTagName(u32 arcIndex) const {
    DDON_STUB("uGUIHudJob10Gauge::getLoadArcTagName")
    return {};
}

__attribute__((weak)) const nGUIBaseExt::ResInfo* uGUIHudJob10Gauge::getGuiResInfo() const {
    DDON_STUB("uGUIHudJob10Gauge::getGuiResInfo")
    return nullptr;
}

t64 uGUIHudJob10Gauge::getGuiResUpdateTime() const {
    return 1474355302;
}

void uGUIHudJob10Gauge::onSetupAfterLoad() {
    setFlowAndInit(13u, false);
    setupObjects();
}

__attribute__((weak)) void uGUIHudJob10Gauge::onShow() {
    DDON_STUB("uGUIHudJob10Gauge::onShow")
    /* stub */
}

__attribute__((weak)) void uGUIHudJob10Gauge::onUpdateShow() {
    DDON_STUB("uGUIHudJob10Gauge::onUpdateShow")
    /* stub */
}

__attribute__((weak)) void uGUIHudJob10Gauge::setupObjects() {
    DDON_STUB("uGUIHudJob10Gauge::setupObjects")
    /* stub */
}

inline uGUIHudJob10Gauge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIHudJob10Gauge::MyDTI uGUIHudJob10Gauge::DTI("uGUIHudJob10Gauge", &::uGUIBaseExtHud::DTI, 2400ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIHudJob10Gauge::MyDTI::newInstance() const {
    DDON_STUB("uGUIHudJob10Gauge::MyDTI::newInstance")
    return nullptr;
}

