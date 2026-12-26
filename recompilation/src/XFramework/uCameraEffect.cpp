// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uCameraEffect.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "rEffectList.h"
#include "sCamera.h"
#include "uCamera.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uCameraEffect::usage() {
}

const MtDTI& uCameraEffect::getDTI() const {
    return uCameraEffect::DTI;
}

uCameraEffect::~uCameraEffect() {
}

void uCameraEffect::moveAfter() {
    this->uEffect::moveAfter();
    if (!mRepeatFlag) {
        return;
    }
    if ((mStatus & 0x80000u) == 0) {
        repeatParticlePos();
    }
}

void uCameraEffect::draw(cDraw* pDraw) {
    this->uEffect::draw(pDraw);
}

void uCameraEffect::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRepeatFlag", &mRepeatFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mYAngleFlag", &mYAngleFlag, 0u, 0u);
    this->uEffect::createProperty(s);
}

__attribute__((weak)) void uCameraEffect::updateWorldMatrix() {
    DDON_STUB("uCameraEffect::updateWorldMatrix")
    /* stub */
}

__attribute__((weak)) void uCameraEffect::repeatParticlePos() {
    DDON_STUB("uCameraEffect::repeatParticlePos")
    /* stub */
}

inline uCameraEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCameraEffect::MyDTI uCameraEffect::DTI("uCameraEffect", &::uEffect::DTI, 608ul, 0u, 0u);

__attribute__((weak)) MtObject* uCameraEffect::MyDTI::newInstance() const {
    DDON_STUB("uCameraEffect::MyDTI::newInstance")
    return nullptr;
}

