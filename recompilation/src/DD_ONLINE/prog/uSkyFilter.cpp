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

extern const uSkyGodRaysFilter::stSkyGodRayFilterParam elf_paramF_25b9f00[15] __asm__("_ZL6paramF") __attribute__((visibility("hidden")));

static const uSkyGodRaysFilter::stSkyGodRayFilterParam paramF[15] = {
    {0, MtVector4(1.0f, 0.76f, 0.5f, 1.0f), 1.0f, 1.5f, 4.5f},
    {16200, MtVector4(1.0f, 0.76f, 0.5f, 1.0f), 1.0f, 1.5f, 4.5f},
    {18000, MtVector4(0.9246f, 0.74f, 1.0f, 1.0f), 1.0f, 2.0f, 6.0f},
    {21600, MtVector4(1.0f, 0.6f, 0.66f, 1.0f), 1.0f, 2.0f, 6.0f},
    {25200, MtVector4(1.0f, 0.74f, 0.74f, 1.0f), 1.0f, 2.0f, 6.0f},
    {32400, MtVector4(1.0f, 0.628f, 0.38f, 1.0f), 1.0f, 1.5f, 4.5f},
    {43200, MtVector4(1.0f, 0.568f, 0.28f, 1.0f), 1.0f, 1.2f, 3.6f},
    {54000, MtVector4(1.0f, 0.688f, 0.48f, 1.0f), 1.0f, 1.5f, 4.5f},
    {61200, MtVector4(1.0f, 0.685f, 0.3f, 1.0f), 1.0f, 1.5f, 4.5f},
    {64800, MtVector4(0.4144f, 0.18592f, 0.1456f, 1.0f), 1.0f, 3.0f, 9.0f},
    {68400, MtVector4(1.0f, 0.5408f, 0.44f, 1.0f), 1.5f, 1.5f, 4.5f},
    {70200, MtVector4(1.0f, 0.44f, 0.6864f, 1.0f), 1.5f, 1.4f, 4.2f},
    {73200, MtVector4(1.0f, 0.28f, 0.4384f, 1.0f), 1.5f, 1.5f, 4.5f},
    {74400, MtVector4(1.0f, 0.18f, 0.18f, 1.0f), 1.0f, 1.6f, 4.8f},
    {86400, MtVector4(1.0f, 0.18f, 0.18f, 1.0f), 1.0f, 1.6f, 4.8f},
};

MtObject* uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::MyDTI::newInstance() const {
    return new (16u) uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl;
}

uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::~cZoneListenerEffectGodRaysControl() {
}

void uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::notified(const nZone::cLayoutElement& e) {
}

MtObject* uSkyGodRaysFilter::MyDTI::newInstance() const {
    return new (16u) uSkyGodRaysFilter;
}

uSkyGodRaysFilter::~uSkyGodRaysFilter() {
}

void uSkyGodRaysFilter::createProperty(MtPropertyList& s) {
    this->uGodRaysFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mInsideFlag", &mInsideFlag, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInsideRate", &mInsideRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneUpdateTime", &mZoneUpdateTime, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneTimer", &mZoneTimer, 1u, 0u);
}

void uSkyGodRaysFilter::move() {
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    mZoneTimer += sMain::getInstance()->getDeltaTime();
    if (mZoneTimer > mZoneUpdateTime) {
        checkZone();
        mZoneTimer = 0.0f;
    }
    if (mInsideFlag) {
        mInsideRate += sMain::getInstance()->getDeltaTime() * 0.1f;
        if (mInsideRate > 1.0f) {
            mInsideRate = 1.0f;
        }
    } else {
        mInsideRate -= sMain::getInstance()->getDeltaTime() * 0.1f;
        if (mInsideRate < 0.0f) {
            mInsideRate = 0.0f;
        }
    }
    const MtVector3 sun_dir = sWeatherManager::getInstance()->getFollowSunDirection();
    setDirection(-sun_dir);
    u32 time = sWeatherManager::getInstance()->getWeatherTime();
    stSkyGodRayFilterParam new_fil_param;
    calcGodRayFilterParam(&new_fil_param, time);
    MtVector2 n_gamma(new_fil_param.gammaO, new_fil_param.gammaI);
    f32 gammaO = n_gamma.x;
    f32 gammaI = n_gamma.y;
    setColor(new_fil_param.color);
    setGamma(nDDOMath::lerp(gammaO, gammaI, mInsideRate));
    f32 scale = mParam.mScale;
    if (sun_dir.y < 0.1f) {
        if (scale > 0.0f) {
            scale += sMain::getInstance()->getDeltaTime() * -0.1f;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
        }
    } else {
        if (scale < 1.0f) {
            scale += sMain::getInstance()->getDeltaTime() * 0.1f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
        }
    }
    setScale(scale);
}

void uSkyGodRaysFilter::checkZone() {
    mInsideFlag = false;
    if (sEffect::getInstance() != nullptr) {
        MtVector3 ckPos;
        if (static_cast<sEffectExt*>(sEffect::getInstance())->getZoneCheckPos(ckPos)) {
            cZoneListenerEffectGodRaysControl result;
            cZoneMultiListener listener;
            listener.setMyPos(ckPos);
            listener.setCallbackFunc(&result, &cZoneListenerEffectGodRaysControl::notified);
            listener.moveMultiListener(static_cast<sEffectExt*>(sEffect::getInstance())->getEfcZoneStack(sEffectExt::ZONE_TYPE_WIND_CONTROL));
            if (result.mbHited && result.mbInside) {
                mInsideFlag = true;
            }
        }
    }
}

void uSkyGodRaysFilter::calcGodRayFilterParam(uSkyGodRaysFilter::stSkyGodRayFilterParam* pDst, u32 weatherTime) {
    if (pDst == nullptr) {
        return;
    }
    pDst->time = 0;
    pDst->color = MtVector4::Zero;
    pDst->intensity = 0.0f;
    pDst->gammaO = 1.0f;
    pDst->gammaI = 1.0f;
    u32 tbl_num = sizeof(::elf_paramF_25b9f00) / sizeof(::elf_paramF_25b9f00[0]);
    u32 time = weatherTime / 1000;
    u32 idx;
    for (idx = 0; idx < tbl_num; idx++) {
        if (::elf_paramF_25b9f00[idx].time < time) {
            break;
        }
    }
    if (idx >= tbl_num) {
        const stSkyGodRayFilterParam& fill_param = ::elf_paramF_25b9f00[tbl_num - 1];
        pDst->color = fill_param.color * fill_param.intensity;
        pDst->gammaO = fill_param.gammaO;
        pDst->gammaI = fill_param.gammaI;
    } else if (idx == 0) {
        const stSkyGodRayFilterParam& fill_param = ::elf_paramF_25b9f00[idx];
        pDst->color = fill_param.color * fill_param.intensity;
        pDst->gammaO = fill_param.gammaO;
        pDst->gammaI = fill_param.gammaI;
    } else {
        const stSkyGodRayFilterParam& fill_param0 = ::elf_paramF_25b9f00[idx - 1];
        const stSkyGodRayFilterParam& fill_param1 = ::elf_paramF_25b9f00[idx];
        f32 rate = static_cast<f32>(time - fill_param0.time) / static_cast<f32>(fill_param1.time - fill_param0.time);
        pDst->color = MtVector4::lerp(fill_param0.color * fill_param0.intensity, fill_param1.color * fill_param1.intensity, rate);
        pDst->gammaO = nDDOMath::lerp(fill_param0.gammaO, fill_param1.gammaO, rate);
        pDst->gammaI = nDDOMath::lerp(fill_param0.gammaI, fill_param1.gammaI, rate);
    }
}

MtObject* uTimeCtrlGodRaysFilter::MyDTI::newInstance() const {
    return new (16u) uTimeCtrlGodRaysFilter;
}

void uTimeCtrlGodRaysFilter::move() {
    mParam.mScale = 1.0f - sWeatherManager::getInstance()->mDayNightBlendRate;
}

const MtDTI& uTimeCtrlGodRaysFilter::getDTI() const {
    return uTimeCtrlGodRaysFilter::DTI;
}

const MtDTI& uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::getDTI() const {
    return uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::DTI;
}

MtVector3 uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::myPos() {
    return mCheckPos;
}

const MtDTI& uSkyGodRaysFilter::getDTI() const {
    return uSkyGodRaysFilter::DTI;
}

inline uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::MyDTI uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::DTI("uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl", &::cZoneListener::DTI, 80ul, 0u, 0u);

inline uSkyGodRaysFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyGodRaysFilter::MyDTI uSkyGodRaysFilter::DTI("uSkyGodRaysFilter", &::uGodRaysFilter::DTI, 336ul, 0u, 0u);

inline uTimeCtrlGodRaysFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uTimeCtrlGodRaysFilter::MyDTI uTimeCtrlGodRaysFilter::DTI("uTimeCtrlGodRaysFilter", &::uGodRaysFilter::DTI, 336ul, 0u, 0u);

