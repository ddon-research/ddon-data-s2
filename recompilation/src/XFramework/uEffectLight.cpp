// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uEffectLight.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cEffect.h"
#include "cUnit.h"
#include "uLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uSynchroPointLight::getDTI() const {
    return uSynchroPointLight::DTI;
}

void* uSynchroPointLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroPointLight::DTI)->memAlloc(sz, align, uSynchroPointLight::DTI.mID);
}

uSynchroPointLight::uSynchroPointLight(cUnit* pParent) {
    DDON_STUB("uSynchroPointLight::uSynchroPointLight")
    /* stub */
}

__attribute__((weak)) void uSynchroPointLight::move() {
}

void uSynchroPointLight::moveAfter() {
    if (mSynchronization.isRelation()) {
        mSynchronization.updateDraw(static_cast<cUnit*>(this));
        this->uLight::move();
        this->uPointLight::moveAfter();
    } else {
        kill();
    }
}

void uSynchroPointLight::update(u32 DrawMode, u32 DrawView) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 1160) = static_cast<unsigned int>(static_cast<unsigned long>(DrawView * 0x10000u) | static_cast<unsigned long>(static_cast<unsigned short>(DrawMode)));
}

inline uSynchroPointLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroPointLight::MyDTI uSynchroPointLight::DTI("uSynchroPointLight", &::uPointLight::DTI, 1280ul, 0u, 2u);

__attribute__((weak)) MtObject* uSynchroPointLight::MyDTI::newInstance() const {
    DDON_STUB("uSynchroPointLight::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uSynchroSpotLight::getDTI() const {
    return uSynchroSpotLight::DTI;
}

void* uSynchroSpotLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroSpotLight::DTI)->memAlloc(sz, align, uSynchroSpotLight::DTI.mID);
}

uSynchroSpotLight::uSynchroSpotLight(cUnit* pParent) {
    DDON_STUB("uSynchroSpotLight::uSynchroSpotLight")
    /* stub */
}

__attribute__((weak)) void uSynchroSpotLight::move() {
}

void uSynchroSpotLight::moveAfter() {
    if (mSynchronization.isRelation()) {
        mSynchronization.updateDraw(static_cast<cUnit*>(this));
        this->uLight::move();
        this->uSpotLight::moveAfter();
    } else {
        kill();
    }
}

void uSynchroSpotLight::update(u32 DrawMode, u32 DrawView) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 1224) = static_cast<unsigned int>(static_cast<unsigned long>(DrawView * 0x10000u) | static_cast<unsigned long>(static_cast<unsigned short>(DrawMode)));
}

inline uSynchroSpotLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroSpotLight::MyDTI uSynchroSpotLight::DTI("uSynchroSpotLight", &::uSpotLight::DTI, 1328ul, 0u, 2u);

__attribute__((weak)) MtObject* uSynchroSpotLight::MyDTI::newInstance() const {
    DDON_STUB("uSynchroSpotLight::MyDTI::newInstance")
    return nullptr;
}

