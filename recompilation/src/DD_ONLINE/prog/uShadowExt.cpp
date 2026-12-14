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

const MtDTI& uPointShadowExt::getDTI() const {
    return uPointShadowExt::DTI;
}

void* uPointShadowExt::operator new(size_t sz, u32 align) {
    return uPointShadowExt::getAllocator()->memAlloc(sz, align, uPointShadowExt::DTI.getID());
}

uPointShadowExt::uPointShadowExt() {
    // Approximate from the ELF
    mDisableZone = false;
    mLightOffset = MtVector3::Zero;
}

uPointShadowExt::~uPointShadowExt() {
}

void uPointShadowExt::move() {
    // Approximate from the ELF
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

__attribute__((weak)) void uPointShadowExt::sync() {
}

void uPointShadowExt::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uShadow::draw(pDraw);
}

void uPointShadowExt::createProperty(MtPropertyList& s) {
    this->uPointShadow::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableZone", &mDisableZone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightOffset", &mLightOffset, 0u, 0u);
}

__attribute__((weak)) MtVector3 uPointShadowExt::getLightPos(uPointLight* pLight) {
    DDON_STUB("uPointShadowExt::getLightPos")
    __builtin_unreachable();
}

inline uPointShadowExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPointShadowExt::MyDTI uPointShadowExt::DTI("uPointShadowExt", &::uPointShadow::DTI, 784ul, 0u, 0u);

MtObject* uPointShadowExt::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uPointShadowExt;
}

