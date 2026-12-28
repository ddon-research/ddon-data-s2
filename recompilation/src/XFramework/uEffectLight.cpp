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
#include "uLightShaft.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uSynchroPointLight::MyDTI::newInstance() const {
    return new (16u) uSynchroPointLight;
}

void* uSynchroPointLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroPointLight::DTI)->memAlloc(sz, align, uSynchroPointLight::DTI.mID);
}

uSynchroPointLight::uSynchroPointLight(cUnit* pParent) {
    mSynchronization.init(pParent);
    mIsRevisionEffectColor = false;
}

void uSynchroPointLight::move() {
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
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 1160) = (DrawView * 0x10000u) | static_cast<unsigned short>(DrawMode);
}

MtObject* uSynchroSpotLight::MyDTI::newInstance() const {
    return new (16u) uSynchroSpotLight;
}

void* uSynchroSpotLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroSpotLight::DTI)->memAlloc(sz, align, uSynchroSpotLight::DTI.mID);
}

uSynchroSpotLight::uSynchroSpotLight(cUnit* pParent) {
    mSynchronization.init(pParent);
}

void uSynchroSpotLight::move() {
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
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 1224) = (DrawView * 0x10000u) | static_cast<unsigned short>(DrawMode);
}

MtObject* uSynchroLightShaft::MyDTI::newInstance() const {
    return new (16u) uSynchroLightShaft;
}

void* uSynchroLightShaft::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroLightShaft::DTI)->memAlloc(sz, align, uSynchroLightShaft::DTI.mID);
}

uSynchroLightShaft::uSynchroLightShaft(cUnit* pParent) {
    mSynchronization.init(pParent);
}

void uSynchroLightShaft::move() {
}

void uSynchroLightShaft::sync() {
}

void uSynchroLightShaft::moveAfter() {
    if (mSynchronization.isRelation()) {
        mSynchronization.updateDraw(static_cast<cUnit*>(this));
    } else {
        kill();
    }
}

void uSynchroLightShaft::update(u32 DrawMode, u32 DrawView) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232) = (DrawView * 0x10000u) | static_cast<unsigned short>(DrawMode);
}

const MtDTI& uSynchroPointLight::getDTI() const {
    return uSynchroPointLight::DTI;
}

const MtDTI& uSynchroSpotLight::getDTI() const {
    return uSynchroSpotLight::DTI;
}

const MtDTI& uSynchroLightShaft::getDTI() const {
    return uSynchroLightShaft::DTI;
}

inline uSynchroPointLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroPointLight::MyDTI uSynchroPointLight::DTI("uSynchroPointLight", &::uPointLight::DTI, 1280ul, 0u, 2u);

inline uSynchroSpotLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroSpotLight::MyDTI uSynchroSpotLight::DTI("uSynchroSpotLight", &::uSpotLight::DTI, 1328ul, 0u, 2u);

inline uSynchroLightShaft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroLightShaft::MyDTI uSynchroLightShaft::DTI("uSynchroLightShaft", &::uLightShaft::DTI, 336ul, 0u, 2u);

inline uSynchroLightShaft::uSynchroLightShaft() {
    // unproven
}

inline uSynchroPointLight::uSynchroPointLight() {
    mIsRevisionEffectColor = false;
}

inline uSynchroSpotLight::uSynchroSpotLight() {
    // unproven
}

