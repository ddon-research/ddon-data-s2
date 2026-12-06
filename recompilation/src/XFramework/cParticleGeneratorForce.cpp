// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorForce.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cUnit.h"
#include "rEffectList.h"
#include "sEffect.h"
#include "sUnit.h"
#include "uGrassEffect.h"
#include "uGrassWind.h"
#include "uSynchroEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorForce::getDTI() const {
    return cParticleGeneratorForce::DTI;
}

void* cParticleGeneratorForce::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorForce::DTI)->memAlloc(sz, align, cParticleGeneratorForce::DTI.mID);
}

cParticleGeneratorForce::cParticleGeneratorForce() {
}

cParticleGeneratorForce::~cParticleGeneratorForce() {
}

bool cParticleGeneratorForce::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        if (static_cast<unsigned char>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 128)) == 2) {
            return constructParticleMapping(144u, (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 128)) >> 8) & 255u) * 48u);
        } else {
            if (static_cast<unsigned char>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 128)) == 1) {
                return constructParticleMapping(144u, 80u);
            } else {
                return constructParticleMapping(144u, 0u);
            }
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorForce::initParam() {
    DDON_STUB("cParticleGeneratorForce::initParam")
    /* stub */
}

void cParticleGeneratorForce::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorForce::updateConst() {
    DDON_STUB("cParticleGeneratorForce::updateConst")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorForce::update() {
    DDON_STUB("cParticleGeneratorForce::update")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorForce::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorForce::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorForce::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorForce::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorForce::moveParticleForce(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorForce::moveParticleForce")
    return {};
}

inline cParticleGeneratorForce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorForce::MyDTI cParticleGeneratorForce::DTI("cParticleGeneratorForce", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorForce::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorForce;
}

