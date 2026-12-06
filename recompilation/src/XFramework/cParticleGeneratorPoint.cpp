// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorPoint.h"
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
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorPoint::getDTI() const {
    return cParticleGeneratorPoint::DTI;
}

void* cParticleGeneratorPoint::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPoint::DTI)->memAlloc(sz, align, cParticleGeneratorPoint::DTI.mID);
}

cParticleGeneratorPoint::cParticleGeneratorPoint() {
}

cParticleGeneratorPoint::~cParticleGeneratorPoint() {
}

bool cParticleGeneratorPoint::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(144u, 0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorPoint::initParam() {
    DDON_STUB("cParticleGeneratorPoint::initParam")
    /* stub */
}

bool cParticleGeneratorPoint::allocMemory() {
    if ((mpContext = (sGpuParticle::mpInstance)->sGpuParticle::createContextPoint(mParticleNum)) != nullptr) {
        return initParticleMoveParam(0u);
    } else {
        mpOwner->mStatus = mpOwner->mStatus | 0x8000000u;
        return false;
    }
}

void cParticleGeneratorPoint::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorPoint::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 45) {
        drawParticleCullingPointLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 21) {
            drawParticlePointLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorPoint::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPoint::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPoint::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorPoint::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPoint::moveParticlePoint(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorPoint::moveParticlePoint")
    return {};
}

__attribute__((weak)) void cParticleGeneratorPoint::drawParticlePointLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPoint::drawParticlePointLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPoint::drawParticleCullingPointLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPoint::drawParticleCullingPointLoop")
    /* stub */
}

inline cParticleGeneratorPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPoint::MyDTI cParticleGeneratorPoint::DTI("cParticleGeneratorPoint", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorPoint::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPoint;
}

