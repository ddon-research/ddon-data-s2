// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorHit.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "rEffectList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorHit::getDTI() const {
    return cParticleGeneratorHit::DTI;
}

void* cParticleGeneratorHit::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorHit::DTI)->memAlloc(sz, align, cParticleGeneratorHit::DTI.mID);
}

cParticleGeneratorHit::cParticleGeneratorHit() {
}

cParticleGeneratorHit::~cParticleGeneratorHit() {
}

bool cParticleGeneratorHit::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(160u, 0u);
    } else {
        return false;
    }
}

void cParticleGeneratorHit::initParam() {
    this->cParticleGenerator::initParam();
    mDrawType = 54;
}

void cParticleGeneratorHit::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorHit::draw(cDraw* pDraw, s32, u8*) {
}

__attribute__((weak)) bool cParticleGeneratorHit::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorHit::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorHit::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorHit::moveParticleLoop")
    return {};
}

inline cParticleGeneratorHit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorHit::MyDTI cParticleGeneratorHit::DTI("cParticleGeneratorHit", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorHit::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorHit;
}

