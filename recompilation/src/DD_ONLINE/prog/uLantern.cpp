// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uLantern.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cEfcHandle.h"
#include "../../XFramework/cUnit.h"
#include "cpEquip.h"
#include "rEffectProvider.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sFlag.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uLight.h"
#include "uLightExt.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "../../XFramework/uShadow.h"
#include "uShadowExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cLanternParam::getDTI() const {
    return cLanternParam::DTI;
}

cLanternParam::~cLanternParam() {
}

inline cLanternParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLanternParam::MyDTI cLanternParam::DTI("cLanternParam", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* cLanternParam::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cLanternParam;
}

const MtDTI& uLantern::getDTI() const {
    return uLantern::DTI;
}

void* uLantern::operator new(size_t sz, u32 align) {
    return uLantern::getAllocator()->memAlloc(sz, align, uLantern::DTI.getID());
}

uLantern::uLantern(uDDOModel* owner) {
    mpEfcParent = nullptr;
    mpEfcHandle = nullptr;
    mpShadow = nullptr;
    mpLight = nullptr;
    mpOwner = owner;
}

uLantern::~uLantern() {
}

void uLantern::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
}

void uLantern::setup() {
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner == sPlayerManager::getInstance()->mpMyPlayer) {
        setPointLight();
    }
    setEffect();
}

void uLantern::move() {
    this->uModel::move();
    updateParameter();
    updateEffect();
}

void uLantern::kill() {
    // Approximate from the ELF
    if (mpLight != nullptr) {
        mpLight->kill();
        mpLight = nullptr;
    }
    if (mpShadow != nullptr) {
        mpShadow->kill();
        mpShadow = nullptr;
    }
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
        mpEfcHandle = nullptr;
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uLantern::updatePtr() {
    if (mpOwner != nullptr) {
        if (!mpOwner->isEnable()) {
            mpOwner = nullptr;
        }
    }
    if (mpLight != nullptr) {
        if (!mpLight->isEnable()) {
            mpLight = nullptr;
        }
    }
    if (mpShadow != nullptr) {
        if (!mpShadow->isEnable()) {
            mpShadow = nullptr;
        }
    }
    if (mpEfcHandle != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandle)) {
            mpEfcHandle->mpOwner = nullptr;
            mpEfcHandle = nullptr;
        }
    }
}

__attribute__((weak)) void uLantern::setEnablePointShadow(bool f) {
}

__attribute__((weak)) void uLantern::setPointLight() {
    DDON_STUB("uLantern::setPointLight")
    /* stub */
}

__attribute__((weak)) void uLantern::setEffect() {
    DDON_STUB("uLantern::setEffect")
    /* stub */
}

__attribute__((weak)) void uLantern::updateEffect() {
    DDON_STUB("uLantern::updateEffect")
    /* stub */
}

__attribute__((weak)) void uLantern::updateParameter() {
    DDON_STUB("uLantern::updateParameter")
    /* stub */
}

inline uLantern::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLantern::MyDTI uLantern::DTI("uLantern", &::uModel::DTI, 8080ul, 0u, 0u);

__attribute__((weak)) MtObject* uLantern::MyDTI::newInstance() const {
    DDON_STUB("uLantern::MyDTI::newInstance")
    return nullptr;
}

