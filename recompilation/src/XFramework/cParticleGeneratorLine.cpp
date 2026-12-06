// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorLine.h"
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
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "sPrimitive.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorLine::getDTI() const {
    return cParticleGeneratorLine::DTI;
}

void* cParticleGeneratorLine::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLine::DTI)->memAlloc(sz, align, cParticleGeneratorLine::DTI.mID);
}

cParticleGeneratorLine::cParticleGeneratorLine() {
}

cParticleGeneratorLine::~cParticleGeneratorLine() {
}

bool cParticleGeneratorLine::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(160u, getLineParticlePosSize(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 80)) >> 8) & 255u, static_cast<unsigned char>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 80)), (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 80)) >> 28));
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorLine::initParam() {
    DDON_STUB("cParticleGeneratorLine::initParam")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorLine::allocMemory() {
    DDON_STUB("cParticleGeneratorLine::allocMemory")
    return {};
}

void cParticleGeneratorLine::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleLineWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorLine::updateConst() {
    DDON_STUB("cParticleGeneratorLine::updateConst")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::update() {
    DDON_STUB("cParticleGeneratorLine::update")
    /* stub */
}

void cParticleGeneratorLine::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    switch (mDrawType) {
        case 4:
        {
            drawParticleLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 17:
        {
            drawParticleClothLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 22:
        {
            drawParticleGpuLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 29:
        {
            drawParticleCullingLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 41:
        {
            drawParticleCullingClothLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 46:
        {
            drawParticleCullingGpuLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorLine::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorLine::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLine::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorLine::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLine::moveParticleLine(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorLine::moveParticleLine")
    return {};
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleClothLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleClothLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleGpuLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleGpuLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleCullingLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleCullingLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleCullingClothLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleCullingClothLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleCullingGpuLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleCullingGpuLineLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorLine::setLineVertexParam(cLine* pLine, nPrim::Vertex* pVertex, s32 Transparency) {
    DDON_STUB("cParticleGeneratorLine::setLineVertexParam")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLine::setLineVertexParamExt(cLine* pLine, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorLine::setLineVertexParamExt")
    return {};
}

inline cParticleGeneratorLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLine::MyDTI cParticleGeneratorLine::DTI("cParticleGeneratorLine", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLine::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLine;
}

