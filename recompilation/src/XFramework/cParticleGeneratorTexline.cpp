// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorTexline.h"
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
#include "cPrim.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sPrimitive.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorTexline::getDTI() const {
    return cParticleGeneratorTexline::DTI;
}

void* cParticleGeneratorTexline::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorTexline::DTI)->memAlloc(sz, align, cParticleGeneratorTexline::DTI.mID);
}

cParticleGeneratorTexline::cParticleGeneratorTexline() {
}

cParticleGeneratorTexline::~cParticleGeneratorTexline() {
}

bool cParticleGeneratorTexline::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(192u, getLineParticlePosSize(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 8) & 255u, static_cast<unsigned char>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)), (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 28));
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorTexline::initParam() {
    DDON_STUB("cParticleGeneratorTexline::initParam")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorTexline::allocMemory() {
    DDON_STUB("cParticleGeneratorTexline::allocMemory")
    return {};
}

void cParticleGeneratorTexline::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleLineWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorTexline::updateConst() {
    DDON_STUB("cParticleGeneratorTexline::updateConst")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorTexline::update() {
    DDON_STUB("cParticleGeneratorTexline::update")
    /* stub */
}

void cParticleGeneratorTexline::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    switch (mDrawType) {
        case 3:
        {
            drawParticleTexlineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 16:
        {
            drawParticleClothTexlineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 28:
        {
            drawParticleCullingTexlineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 40:
        {
            drawParticleCullingClothTexlineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorTexline::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorTexline::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorTexline::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorTexline::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorTexline::moveParticleTexline(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorTexline::moveParticleTexline")
    return {};
}

__attribute__((weak)) void cParticleGeneratorTexline::drawParticleTexlineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorTexline::drawParticleTexlineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorTexline::drawParticleClothTexlineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorTexline::drawParticleClothTexlineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorTexline::drawParticleCullingTexlineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorTexline::drawParticleCullingTexlineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorTexline::drawParticleCullingClothTexlineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorTexline::drawParticleCullingClothTexlineLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorTexline::setTexlineVertexParam(cTexline* pTexline, nPrim::Vertex* pVertex, s32 Transparency) {
    DDON_STUB("cParticleGeneratorTexline::setTexlineVertexParam")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorTexline::setTexlineVertexParamExt(cTexline* pTexline, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorTexline::setTexlineVertexParamExt")
    return {};
}

__attribute__((weak)) void cParticleGeneratorTexline::setTexlineVertexPattern(cTexline* pTexline, nPrim::Vertex* pVertex, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorTexline::setTexlineVertexPattern")
    /* stub */
}

inline cParticleGeneratorTexline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorTexline::MyDTI cParticleGeneratorTexline::DTI("cParticleGeneratorTexline", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorTexline::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorTexline;
}

