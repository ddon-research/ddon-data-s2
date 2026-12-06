// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorMassBillboard.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "nEffect.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorMassBillboard::getDTI() const {
    return cParticleGeneratorMassBillboard::DTI;
}

void* cParticleGeneratorMassBillboard::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorMassBillboard::DTI)->memAlloc(sz, align, cParticleGeneratorMassBillboard::DTI.mID);
}

cParticleGeneratorMassBillboard::cParticleGeneratorMassBillboard() {
}

cParticleGeneratorMassBillboard::~cParticleGeneratorMassBillboard() {
}

bool cParticleGeneratorMassBillboard::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(176u, 0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorMassBillboard::initParam() {
    DDON_STUB("cParticleGeneratorMassBillboard::initParam")
    /* stub */
}

bool cParticleGeneratorMassBillboard::allocMemory() {
    if ((mpContext = (sGpuParticle::mpInstance)->sGpuParticle::createContextParticle(mParticleNum)) != nullptr) {
        return initParticleMoveParam(0u);
    } else {
        mpOwner->mStatus = mpOwner->mStatus | 0x8000000u;
        return false;
    }
}

void cParticleGeneratorMassBillboard::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorMassBillboard::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 44) {
        drawParticleCullingMassBillboardLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 20) {
            drawParticleMassBillboardLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorMassBillboard::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorMassBillboard::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorMassBillboard::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorMassBillboard::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorMassBillboard::moveParticleMassBillboard(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorMassBillboard::moveParticleMassBillboard")
    return {};
}

__attribute__((weak)) void cParticleGeneratorMassBillboard::drawParticleMassBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorMassBillboard::drawParticleMassBillboardLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorMassBillboard::drawParticleCullingMassBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorMassBillboard::drawParticleCullingMassBillboardLoop")
    /* stub */
}

inline cParticleGeneratorMassBillboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorMassBillboard::MyDTI cParticleGeneratorMassBillboard::DTI("cParticleGeneratorMassBillboard", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorMassBillboard::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorMassBillboard;
}

