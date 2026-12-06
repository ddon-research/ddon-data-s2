// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cEffectUnitGenerator.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "rEffectList.h"
#include "sUnit.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEffectUnitGenerator::getDTI() const {
    return cEffectUnitGenerator::DTI;
}

void* cEffectUnitGenerator::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cEffectUnitGenerator::DTI)->memAlloc(sz, align, cEffectUnitGenerator::DTI.mID);
}

cEffectUnitGenerator::cEffectUnitGenerator() {
}

cEffectUnitGenerator::~cEffectUnitGenerator() {
}

__attribute__((weak)) bool cEffectUnitGenerator::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    DDON_STUB("cEffectUnitGenerator::constructParam")
    return {};
}

bool cEffectUnitGenerator::setParticleBuff(u8* pBuff) {
    return true;
}

__attribute__((weak)) void cEffectUnitGenerator::finish(bool Mode) {
    DDON_STUB("cEffectUnitGenerator::finish")
    /* stub */
}

u32 cEffectUnitGenerator::getParticleNum() const {
    return 0;
}

__attribute__((weak)) bool cEffectUnitGenerator::move() {
    DDON_STUB("cEffectUnitGenerator::move")
    return {};
}

__attribute__((weak)) void cEffectUnitGenerator::initChildUnitParticle(cParticle* pParticle, cParticleMoveCommon* pParticleMove, f32 SetRate, uEffect* pChild) {
    DDON_STUB("cEffectUnitGenerator::initChildUnitParticle")
    /* stub */
}

void cEffectUnitGenerator::moveChildUnitParticle(cParticle* pParticle, cParticleMoveCommon* pParticleMove) {
    if (moveParticleMove(pParticle, pParticleMove, false)) {
        return;
    }
    pParticle->mFlag = pParticle->mFlag | 1u;
}

inline cEffectUnitGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEffectUnitGenerator::MyDTI cEffectUnitGenerator::DTI("cEffectUnitGenerator", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cEffectUnitGenerator::MyDTI::newInstance() const {
    return new (16u) cEffectUnitGenerator;
}

