// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorLight.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "nEffect.h"
#include "rEffectList.h"
#include "sEffect.h"
#include "sUnit.h"
#include "uEffect.h"
#include "uEffectLight.h"
#include "uLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorLight::getDTI() const {
    return cParticleGeneratorLight::DTI;
}

void* cParticleGeneratorLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLight::DTI)->memAlloc(sz, align, cParticleGeneratorLight::DTI.mID);
}

cParticleGeneratorLight::cParticleGeneratorLight() {
}

cParticleGeneratorLight::~cParticleGeneratorLight() {
}

__attribute__((weak)) bool cParticleGeneratorLight::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    DDON_STUB("cParticleGeneratorLight::constructParam")
    return {};
}

__attribute__((weak)) void cParticleGeneratorLight::initParam() {
    DDON_STUB("cParticleGeneratorLight::initParam")
    /* stub */
}

void cParticleGeneratorLight::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorLight::updateConst() {
    DDON_STUB("cParticleGeneratorLight::updateConst")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLight::update() {
    DDON_STUB("cParticleGeneratorLight::update")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLight::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
}

__attribute__((weak)) bool cParticleGeneratorLight::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorLight::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLight::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorLight::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLight::moveParticleLight(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorLight::moveParticleLight")
    return {};
}

__attribute__((weak)) uLight* cParticleGeneratorLight::getSynchroLight(cLightParticle* pLight) {
    DDON_STUB("cParticleGeneratorLight::getSynchroLight")
    return nullptr;
}

inline cParticleGeneratorLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLight::MyDTI cParticleGeneratorLight::DTI("cParticleGeneratorLight", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLight::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLight;
}

