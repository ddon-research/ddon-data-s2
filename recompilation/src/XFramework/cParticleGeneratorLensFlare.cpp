// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorLensFlare.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sEffect.h"
#include "sPrimitive.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorLensFlare::getDTI() const {
    return cParticleGeneratorLensFlare::DTI;
}

void* cParticleGeneratorLensFlare::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLensFlare::DTI)->memAlloc(sz, align, cParticleGeneratorLensFlare::DTI.mID);
}

cParticleGeneratorLensFlare::cParticleGeneratorLensFlare() {
}

cParticleGeneratorLensFlare::~cParticleGeneratorLensFlare() {
}

bool cParticleGeneratorLensFlare::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpParticleParam) + 64)) != 0) {
            return constructParticleMapping(224u, static_cast<u32>((((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpParticleParam) + 64)) * 8) + 15) & 0xFF0));
        }
    }
    return false;
}

__attribute__((weak)) void cParticleGeneratorLensFlare::initParam() {
    DDON_STUB("cParticleGeneratorLensFlare::initParam")
    /* stub */
}

void cParticleGeneratorLensFlare::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorLensFlare::draw(cDraw* pDraw, s32 Transparency, u8*) {
    DDON_STUB("cParticleGeneratorLensFlare::draw")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorLensFlare::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorLensFlare::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLensFlare::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorLensFlare::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLensFlare::moveParticleLensFlare(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorLensFlare::moveParticleLensFlare")
    return {};
}

inline cParticleGeneratorLensFlare::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLensFlare::MyDTI cParticleGeneratorLensFlare::DTI("cParticleGeneratorLensFlare", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLensFlare::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLensFlare;
}

