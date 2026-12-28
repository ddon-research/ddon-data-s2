// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uShadowExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uLight.h"
#include "uLightExt.h"
#include "../../XFramework/uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uLightSpaceShadowExt::MyDTI::newInstance() const {
    return new (16u) uLightSpaceShadowExt;
}

uLightSpaceShadowExt::~uLightSpaceShadowExt() {
}

void uLightSpaceShadowExt::setup() {
    this->uShadow::setup();
}

void uLightSpaceShadowExt::move() {
}

void uLightSpaceShadowExt::moveAfter() {
    this->uLightSpaceShadow::moveAfter();
}

void uLightSpaceShadowExt::sync() {
}

void uLightSpaceShadowExt::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uShadow::draw(pDraw);
}

MtObject* uStableShadowExt::MyDTI::newInstance() const {
    return new (16u) uStableShadowExt;
}

uStableShadowExt::~uStableShadowExt() {
}

void uStableShadowExt::setup() {
    this->uShadow::setup();
}

void uStableShadowExt::move() {
}

void uStableShadowExt::moveAfter() {
    this->uStableShadow::moveAfter();
}

void uStableShadowExt::sync() {
}

void uStableShadowExt::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uShadow::draw(pDraw);
}

MtObject* uSpotShadowExt::MyDTI::newInstance() const {
    return new (16u) uSpotShadowExt;
}

uSpotShadowExt::~uSpotShadowExt() {
}

void uSpotShadowExt::setup() {
    this->uShadow::setup();
}

void uSpotShadowExt::move() {
}

void uSpotShadowExt::moveAfter() {
    this->uSpotShadow::moveAfter();
}

void uSpotShadowExt::sync() {
}

void uSpotShadowExt::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uShadow::draw(pDraw);
}

MtObject* uPointShadowExt::MyDTI::newInstance() const {
    return new (16u) uPointShadowExt;
}

void* uPointShadowExt::operator new(size_t sz, u32 align) {
    return uPointShadowExt::getAllocator()->memAlloc(sz, align, uPointShadowExt::DTI.getID());
}

uPointShadowExt::uPointShadowExt() {
    mDisableZone = false;
    mLightOffset = MtVector3::Zero;
}

uPointShadowExt::~uPointShadowExt() {
}

void uPointShadowExt::createProperty(MtPropertyList& s) {
    this->uPointShadow::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableZone", &mDisableZone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightOffset", &mLightOffset, 0u, 0u);
}

void uPointShadowExt::move() {
    if (mDisableZone) {
        return;
    }
    if (mTargetLightEnable) {
        if (mpTargetLight != nullptr) {
            if (((mpTargetLight->mBeFlag & 7u) == 2) && ((mpTargetLight->mUnitAttr & 18u) == 18)) {
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                if ((t0 & 18439u) == 18434) {
                    if (((t0 | 2048u) & 18439u) != 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                }
            } else {
                unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
                if ((t1 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        } else {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 2048u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
        if ((t0 & 18439u) == 18434) {
            if (((t0 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
    }
}

void uPointShadowExt::setup() {
    this->uShadow::setup();
}

void uPointShadowExt::moveAfter() {
    this->uPointShadow::moveAfter();
}

void uPointShadowExt::sync() {
}

void uPointShadowExt::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uShadow::draw(pDraw);
}

MtVector3 uPointShadowExt::getLightPos(uPointLight* pLight) {
    MtVector3 lightPos = pLight->mWPos + mLightOffset;
    uLanternLight* pLL = static_cast<uLanternLight*>(pLight->cast(uLanternLight::DTI));
    if (pLL != nullptr) {
        uCoord* pParent = pLL->getParent();
        if (pParent != nullptr) {
            lightPos = pLight->mPos + mLightOffset;
            lightPos = lightPos.transform(pParent->getWorldMatrix(pLL->getParentNo()));
        }
    }
    return lightPos;
}

const MtDTI& uLightSpaceShadowExt::getDTI() const {
    return uLightSpaceShadowExt::DTI;
}

const MtDTI& uStableShadowExt::getDTI() const {
    return uStableShadowExt::DTI;
}

const MtDTI& uSpotShadowExt::getDTI() const {
    return uSpotShadowExt::DTI;
}

const MtDTI& uPointShadowExt::getDTI() const {
    return uPointShadowExt::DTI;
}

inline uLightSpaceShadowExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLightSpaceShadowExt::MyDTI uLightSpaceShadowExt::DTI("uLightSpaceShadowExt", &::uLightSpaceShadow::DTI, 480ul, 0u, 0u);

inline uStableShadowExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStableShadowExt::MyDTI uStableShadowExt::DTI("uStableShadowExt", &::uStableShadow::DTI, 480ul, 0u, 0u);

inline uSpotShadowExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSpotShadowExt::MyDTI uSpotShadowExt::DTI("uSpotShadowExt", &::uSpotShadow::DTI, 896ul, 0u, 0u);

inline uPointShadowExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPointShadowExt::MyDTI uPointShadowExt::DTI("uPointShadowExt", &::uPointShadow::DTI, 784ul, 0u, 0u);

