// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIHudJob10Gauge.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIHudJob10.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static bool IsEndObjectAnimation(cGUIObject* object);

inline uGUIHudJob10Gauge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIHudJob10Gauge::MyDTI uGUIHudJob10Gauge::DTI("uGUIHudJob10Gauge", &::uGUIBaseExtHud::DTI, 2400ul, 0u, 0u);

MtObject* uGUIHudJob10Gauge::MyDTI::newInstance() const {
    return new (16u) uGUIHudJob10Gauge;
}

void* uGUIHudJob10Gauge::operator new(size_t sz, u32 align) {
    return uGUIHudJob10Gauge::getAllocator()->memAlloc(sz, align, uGUIHudJob10Gauge::DTI.getID());
}

uGUIHudJob10Gauge::uGUIHudJob10Gauge() : mMode(static_cast<uGUIHudJob10Gauge::MODE>(-1)), mpINST_fix_job10(nullptr), mpOBJ_fix_job10_fix_icon01(nullptr), mpOBJ_fix_job10_fix_icon02(nullptr), mpOBJ_fix_job10_fix_gauge00(nullptr), mpOBJ_fix_gauge00_Null_root(nullptr), mpOBJ_fix_gauge00_Null_gauge(nullptr), mpOBJ_fix_gauge00_gauge_light(nullptr) {
    mEndType = 0u;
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

void uGUIHudJob10Gauge::setupObjects() {
    mpINST_fix_job10 = static_cast<cGUIInstAnimation*>(getInstance(0xd2, false));
    mpOBJ_fix_job10_fix_icon01 = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(0xd2, 0x3f));
    mpOBJ_fix_job10_fix_icon02 = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(0xd2, 0x40));
    mpOBJ_fix_job10_fix_gauge00 = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(0xd2, 0x1f));
    if (mpOBJ_fix_job10_fix_gauge00 != nullptr) {
        mpOBJ_fix_gauge00_Null_root = static_cast<cGUIObjNull*>(mpOBJ_fix_job10_fix_gauge00 != nullptr ? mpOBJ_fix_job10_fix_gauge00->getChildAnimationObjectFromId(0x21) : nullptr);
        mpOBJ_fix_gauge00_Null_gauge = static_cast<cGUIObjNull*>(mpOBJ_fix_job10_fix_gauge00 != nullptr ? mpOBJ_fix_job10_fix_gauge00->getChildAnimationObjectFromId(2) : nullptr);
        cGUIObjChildAnimationRoot*& pDest = mpOBJ_fix_gauge00_gauge_light;
        pDest = static_cast<cGUIObjChildAnimationRoot*>(mpOBJ_fix_job10_fix_gauge00 != nullptr ? mpOBJ_fix_job10_fix_gauge00->getChildAnimationObjectFromId(0x22) : nullptr);
    }
}

__attribute__((weak)) void uGUIHudJob10Gauge::onShow() {
    DDON_STUB("uGUIHudJob10Gauge::onShow")
    /* stub */
}

__attribute__((weak)) void uGUIHudJob10Gauge::onUpdateShow() {
    DDON_STUB("uGUIHudJob10Gauge::onUpdateShow")
    /* stub */
}

const MtDTI& uGUIHudJob10Gauge::getDTI() const {
    return uGUIHudJob10Gauge::DTI;
}

static __attribute__((used)) bool IsEndObjectAnimation(cGUIObject* object) {
    bool is_end = true;
    if (object != nullptr && object->isVisible()) {
        if (object->isAnimate() && !object->isFixFrame()) {
            const f32 frame_count = object->getFrameCount();
            if (frame_count > 0.0f && object->getCurrentFrame() < frame_count) {
                is_end = false;
            }
        }
        if (is_end) {
            for (cGUIObject* child = object->getChild(); child != nullptr; child = child->getNext()) {
                if (!IsEndObjectAnimation(child)) {
                    is_end = false;
                    break;
                }
            }
        }
    }
    return is_end;
}

