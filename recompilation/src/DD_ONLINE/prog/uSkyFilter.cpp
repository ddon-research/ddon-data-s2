// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSkyFilter.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneListenerMulti.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "sWeatherManager.h"
#include "../../XFramework/uFilter.h"
#include "../../XFramework/uSky.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uSkyGodRaysFilter::getDTI() const {
    return uSkyGodRaysFilter::DTI;
}

uSkyGodRaysFilter::~uSkyGodRaysFilter() {
}

__attribute__((weak)) void uSkyGodRaysFilter::move() {
    DDON_STUB("uSkyGodRaysFilter::move")
    /* stub */
}

__attribute__((weak)) void uSkyGodRaysFilter::checkZone() {
    DDON_STUB("uSkyGodRaysFilter::checkZone")
    /* stub */
}

__attribute__((weak)) void uSkyGodRaysFilter::calcGodRayFilterParam(uSkyGodRaysFilter::stSkyGodRayFilterParam* pDst, u32 weatherTime) {
    DDON_STUB("uSkyGodRaysFilter::calcGodRayFilterParam")
    /* stub */
}

void uSkyGodRaysFilter::createProperty(MtPropertyList& s) {
    this->uGodRaysFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mInsideFlag", &mInsideFlag, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInsideRate", &mInsideRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneUpdateTime", &mZoneUpdateTime, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneTimer", &mZoneTimer, 1u, 0u);
}

MtObject* uSkyGodRaysFilter::MyDTI::newInstance() const {
    return new (16u) uSkyGodRaysFilter;
}

const MtDTI& uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::getDTI() const {
    return uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::DTI;
}

uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::~cZoneListenerEffectGodRaysControl() {
}

void uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::notified(const nZone::cLayoutElement& e) {
}

MtVector3 uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::myPos() {
    return mCheckPos;
}

MtObject* uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::MyDTI::newInstance() const {
    return new (16u) uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl;
}

const MtDTI& uTimeCtrlGodRaysFilter::getDTI() const {
    return uTimeCtrlGodRaysFilter::DTI;
}

void uTimeCtrlGodRaysFilter::move() {
    mParam.mScale = 1.0f - sWeatherManager::getInstance()->mDayNightBlendRate;
}

MtObject* uTimeCtrlGodRaysFilter::MyDTI::newInstance() const {
    return new (16u) uTimeCtrlGodRaysFilter;
}

inline uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::MyDTI uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::DTI("uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl", &::cZoneListener::DTI, 80ul, 0u, 0u);

inline uSkyGodRaysFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyGodRaysFilter::MyDTI uSkyGodRaysFilter::DTI("uSkyGodRaysFilter", &::uGodRaysFilter::DTI, 336ul, 0u, 0u);

inline uTimeCtrlGodRaysFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uTimeCtrlGodRaysFilter::MyDTI uTimeCtrlGodRaysFilter::DTI("uTimeCtrlGodRaysFilter", &::uGodRaysFilter::DTI, 336ul, 0u, 0u);

