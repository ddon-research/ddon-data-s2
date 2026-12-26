// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSkyGrass.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uGrass.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uSkyGrass::getDTI() const {
    return uSkyGrass::DTI;
}

uSkyGrass::~uSkyGrass() {
}

void uSkyGrass::createProperty(MtPropertyList& s) {
    this->uGrass::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableZone", &mDisableZone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRnoSG", &mRnoSG, 1u, 0u);
}

MtUI* uSkyGrass::createUI(MtProperty& prop) {
    return this->uGrass::createUI(prop);
}

void uSkyGrass::setup() {
    this->uGrass::setup();
    sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), sUnitExt::GPT_SCR);
    if (sWorldOffset::getInstance() == nullptr) {
        return;
    }
    if (!sWorldOffset::getInstance()->isWorldOffset()) {
        return;
    }
    if (sWorldOffset::getInstance()->mStatus != 2) {
        return;
    }
    MtVector3 frame56;
    frame56.x = sWorldOffset::getInstance()->mWorldAbsoluteOffset.x;
    frame56.y = sWorldOffset::getInstance()->mWorldAbsoluteOffset.y;
    frame56.z = sWorldOffset::getInstance()->mWorldAbsoluteOffset.z;
    frame56.pad_ = 0.0f;
    applyWorldOffset(MtVector3::Zero, frame56);
}

void uSkyGrass::move() {
    this->uGrass::move();
    if (mDisableZone) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
        if ((t0 & 18439u) == 18434) {
            if (((t0 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
        this->uGrass::move();
    }
    sWeatherManager* t1 = sWeatherManager::getInstance();
    if (t1 != nullptr) {
        mAmbientOcclusionFactor = t1->mGrassAmbientOcclusion;
        if (t1->isGrassReqFadeDistance()) {
            setFadeBeginDistance(t1->getGrassFadeBeginDistance());
            setFadeEndDistance(sWeatherManager::getInstance()->getGrassFadeEndDistance());
        }
    }
}

u32 uSkyGrass::getHitLightToModel() {
    return 3;
}

void uSkyGrass::setFadeBeginDistance(f32 NewFadeBeginDistance) {
    this->uGrass::setFadeBeginDistance(NewFadeBeginDistance);
}

void uSkyGrass::setFadeEndDistance(f32 NewFadeEndDistance) {
    this->uGrass::setFadeEndDistance(NewFadeEndDistance);
}

inline uSkyGrass::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyGrass::MyDTI uSkyGrass::DTI("uSkyGrass", &::uGrass::DTI, 416ul, 0u, 0u);

__attribute__((weak)) MtObject* uSkyGrass::MyDTI::newInstance() const {
    DDON_STUB("uSkyGrass::MyDTI::newInstance")
    return nullptr;
}

