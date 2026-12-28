// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cZoneListenerEffect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cZoneCategoryEffectExt.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneListener.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cZoneListenerEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneListenerEffect::MyDTI cZoneListenerEffect::DTI("cZoneListenerEffect", &::cZoneListener::DTI, 64ul, 0u, 0u);

inline cZoneListenerEffectColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneListenerEffectColor::MyDTI cZoneListenerEffectColor::DTI("cZoneListenerEffectColor", &::cZoneListenerEffect::DTI, 112ul, 0u, 0u);

inline cZoneListenerEffectEFL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneListenerEffectEFL::MyDTI cZoneListenerEffectEFL::DTI("cZoneListenerEffectEFL", &::cZoneListener::DTI, 336ul, 0u, 0u);

MtObject* cZoneListenerEffect::MyDTI::newInstance() const {
    return new (16u) cZoneListenerEffect;
}

MtObject* cZoneListenerEffectColor::MyDTI::newInstance() const {
    return new (16u) cZoneListenerEffectColor;
}

cZoneListenerEffectColor::cZoneListenerEffectColor() {
    mColor = MtColor::White;
    mColorBlend = 0.0f;
    mIntensity = 1.0f;
    mIntensityBlend = 0.0f;
    mShadowColor = MtColor::Black;
    mShadowColorBlend = 0.0f;
    mShadowIntensity = 1.0f;
    mShadowIntensityBlend = 0.0f;
    mCorrectType = 0;
    mEnvMapPowerScale = 1.0f;
    mUseSkyColor = false;
    mUseShadowColor = false;
    mUseMixColor = false;
    mUsePointLightSupplement = true;
}

void cZoneListenerEffectColor::notified(const nZone::cLayoutElement& e) {
    cZCEffectColorControl* pContents = nullptr;
    for (u32 i = 0; i < e.getContentsSize(); i++) {
        switch (mCorrectType) {
        case 1:
            pContents = e.getContentsOf<cZCEffectColorControlBase>(i);
            break;
        case 2:
            pContents = e.getContentsOf<cZCEffectColorControlWater>(i);
            break;
        case 3:
            pContents = e.getContentsOf<cZCEffectColorControlDayOff>(i);
            break;
        case 4:
            pContents = e.getContentsOf<cZCEffectColorControlNightOff>(i);
            break;
        case 5:
            pContents = e.getContentsOf<cZCEffectColorControlDisregard>(i);
            break;
        case 6:
            pContents = e.getContentsOf<cZCEffectColorControlColorOff>(i);
            break;
        }
        if (pContents && mCorrectType == pContents->getCorrectType()) {
            mbHited = true;
            mColor = pContents->getColor();
            mColorBlend = pContents->getColorBlend();
            mIntensity = pContents->getIntensity();
            mIntensityBlend = pContents->getIntensityBlend();
            mShadowColor = pContents->getShadowColor();
            mShadowColorBlend = pContents->getShadowColorBlend();
            mShadowIntensity = pContents->getShadowIntensity();
            mShadowIntensityBlend = pContents->getShadowIntensityBlend();
            mEnvMapPowerScale = pContents->getEnvMapPowerScale();
            mUseSkyColor = pContents->getUseSkyColor();
            mUseShadowColor = pContents->getUseShadowColor();
            mUseMixColor = pContents->getUseMixColor();
            mUsePointLightSupplement = pContents->getUsePointLightSupplement();
            break;
        }
    }
}

const MtColor& cZoneListenerEffectColor::getColor() const {
    return mColor;
}

f32 cZoneListenerEffectColor::getColorBlend() const {
    return mColorBlend;
}

f32 cZoneListenerEffectColor::getIntensity() const {
    return mIntensity;
}

f32 cZoneListenerEffectColor::getIntensityBlend() const {
    return mIntensityBlend;
}

const MtColor& cZoneListenerEffectColor::getShadowColor() const {
    return mShadowColor;
}

f32 cZoneListenerEffectColor::getShadowColorBlend() const {
    return mShadowColorBlend;
}

f32 cZoneListenerEffectColor::getShadowIntensity() const {
    return mShadowIntensity;
}

f32 cZoneListenerEffectColor::getShadowIntensityBlend() const {
    return mShadowIntensityBlend;
}

f32 cZoneListenerEffectColor::getEnvMapPowerScale() const {
    return mEnvMapPowerScale;
}

MtObject* cZoneListenerEffectEFL::MyDTI::newInstance() const {
    return new (16u) cZoneListenerEffectEFL;
}

cZoneListenerEffectEFL::cZoneListenerEffectEFL() {
    mpElement = nullptr;
    mCheckPos = MtVector3::Zero;
    for (u32 i = 0; i < 32; ++i) {
        mpResourceSet[i] = nullptr;
    }
}

cZoneListenerEffectEFL::~cZoneListenerEffectEFL() {
    for (u32 i = 0; i != 32; i = i + 1u) {
        if (mpResourceSet[i] != nullptr) {
            delete mpResourceSet[i];
            mpResourceSet[i] = nullptr;
        }
    }
}

void cZoneListenerEffectEFL::notified(const nZone::cLayoutElement& e) {
    cZCEFLControl* pContents = nullptr;
    for (u32 i = 0; i < e.getContentsNum(); i++) {
        pContents = nullptr;
        if (i < e.getContentsNum()) {
            const nZone::cContentsPool::cContentsList* pArray = e.getContentsList();
            if (pArray != nullptr) {
                cZoneContents* t0 = static_cast<cZoneContents*>(pArray->mZoneContentsArray.MtArray::operator[](i));
                if (t0 != nullptr && t0->getDTI().getID() == cZCEFLControl::DTI.getID()) {
                    pContents = static_cast<cZCEFLControl*>(t0);
                }
            }
        }
        if (pContents != nullptr) {
            break;
        }
    }
    if (pContents == nullptr) {
        return;
    }
    mpElement = &e;
    u32 listNum = pContents->getResourceSetNum();
    for (u32 j = 0; j < listNum; j++) {
        if (mpResourceSet[j] != nullptr) {
            delete mpResourceSet[j];
            mpResourceSet[j] = nullptr;
        }
        cZCEFLControl::cResourceSet* p_res_set = static_cast<cZCEFLControl::cResourceSet*>(pContents->mSetList.MtArray::operator[](j));
        if (p_res_set != nullptr) {
            cZCEFLControl::cResourceSet* pResourceSet = new (16) cZCEFLControl::cResourceSet();
            if (pResourceSet != nullptr) {
                pResourceSet->mResourceType = p_res_set->mResourceType;
                pResourceSet->mIndexNo = p_res_set->mIndexNo;
                pResourceSet->mElementNo = p_res_set->mElementNo;
            }
            mpResourceSet[j] = pResourceSet;
        }
    }
}

void cZoneListenerEffectEFL::resetParam() {
    mpElement = nullptr;
    mCheckPos.x = MtVector3::Zero.x;
    mCheckPos.y = MtVector3::Zero.y;
    mCheckPos.z = MtVector3::Zero.z;
    mCheckPos.pad_ = 0.0f;
    for (u32 i = 0; i != 32; i = i + 1u) {
        if (mpResourceSet[i] != nullptr) {
            delete mpResourceSet[i];
            mpResourceSet[i] = nullptr;
        }
    }
}

s32 cZoneListenerEffectEFL::getLayoutIndex() const {
    if (mpElement != nullptr) {
        return static_cast<s32>(mpElement->getIndex());
    } else {
        return -1;
    }
}

const nZone::cLayoutElement* cZoneListenerEffectEFL::getLayoutElement() const {
    return mpElement;
}

const MtDTI& cZoneListenerEffectColor::getDTI() const {
    return cZoneListenerEffectColor::DTI;
}

MtVector3 cZoneListenerEffect::myPos() {
    return mCheckPos;
}

const MtDTI& cZoneListenerEffectEFL::getDTI() const {
    return cZoneListenerEffectEFL::DTI;
}

MtVector3 cZoneListenerEffectEFL::myPos() {
    return mCheckPos;
}

const MtDTI& cZoneListenerEffect::getDTI() const {
    return cZoneListenerEffect::DTI;
}

