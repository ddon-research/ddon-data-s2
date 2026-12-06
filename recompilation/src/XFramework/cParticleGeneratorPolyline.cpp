// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorPolyline.h"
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
#include "sGpuParticle.h"
#include "sPrimitive.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorLitePolyline::getDTI() const {
    return cParticleGeneratorLitePolyline::DTI;
}

void* cParticleGeneratorLitePolyline::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLitePolyline::DTI)->memAlloc(sz, align, cParticleGeneratorLitePolyline::DTI.mID);
}

cParticleGeneratorLitePolyline::cParticleGeneratorLitePolyline() {
    DDON_STUB("cParticleGeneratorLitePolyline::cParticleGeneratorLitePolyline")
    /* stub */
}

bool cParticleGeneratorLitePolyline::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(224u, getLineParticlePosSize((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 8) & 255u, static_cast<unsigned char>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)), static_cast<u32>(((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 40) & 15ul)));
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorLitePolyline::initParam() {
    DDON_STUB("cParticleGeneratorLitePolyline::initParam")
    /* stub */
}

bool cParticleGeneratorLitePolyline::allocMemory() {
    // Approximate from the ELF
    if (mpOwner->updateDrawBuffSize(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 2) & 0x3FC0u)) {
        return initParticleMoveParam(0u);
    } else {
        return false;
    }
}

void cParticleGeneratorLitePolyline::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 12) {
        drawParticleRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
    } else {
        if (mDrawType == 1) {
            drawParticlePolylineLoop(pDraw, Transparency, pDrawBuff);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorLitePolyline::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorLitePolyline::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLitePolyline::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorLitePolyline::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLitePolyline::moveParticleLitePolyline(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorLitePolyline::moveParticleLitePolyline")
    return {};
}

inline cParticleGeneratorLitePolyline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLitePolyline::MyDTI cParticleGeneratorLitePolyline::DTI("cParticleGeneratorLitePolyline", &::cParticleGeneratorPolyline::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleGeneratorLitePolyline::MyDTI::newInstance() const {
    DDON_STUB("cParticleGeneratorLitePolyline::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cParticleGeneratorPolyline::getDTI() const {
    return cParticleGeneratorPolyline::DTI;
}

void* cParticleGeneratorPolyline::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPolyline::DTI)->memAlloc(sz, align, cParticleGeneratorPolyline::DTI.mID);
}

cParticleGeneratorPolyline::cParticleGeneratorPolyline() {
}

cParticleGeneratorPolyline::~cParticleGeneratorPolyline() {
}

bool cParticleGeneratorPolyline::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_COMMON* t0 = mpParticleParam;
        u32 size = getLineParticlePosSize((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 368)) >> 8) & 255u, static_cast<unsigned char>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 368)), static_cast<u32>(((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 368)) >> 40) & 15ul));
        if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(t0) + 430)) != 0) {
            return constructParticleMapping(224u, size + 32u);
        } else {
            return constructParticleMapping(224u, size);
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorPolyline::initParam() {
    DDON_STUB("cParticleGeneratorPolyline::initParam")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorPolyline::allocMemory() {
    DDON_STUB("cParticleGeneratorPolyline::allocMemory")
    return {};
}

void cParticleGeneratorPolyline::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleLineWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorPolyline::updateConst() {
    DDON_STUB("cParticleGeneratorPolyline::updateConst")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::update() {
    DDON_STUB("cParticleGeneratorPolyline::update")
    /* stub */
}

void cParticleGeneratorPolyline::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    switch (mDrawType) {
        case 1:
        {
            drawParticlePolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 12:
        {
            drawParticleRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 15:
        {
            drawParticleClothPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 19:
        {
            drawParticleClothRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 24:
        {
            drawParticleGpuPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 26:
        {
            drawParticleCullingPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 36:
        {
            drawParticleCullingRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 39:
        {
            drawParticleCullingClothPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 43:
        {
            drawParticleCullingClothRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 48:
        {
            drawParticleCullingGpuPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorPolyline::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPolyline::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorPolyline::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::moveParticlePolyline(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorPolyline::moveParticlePolyline")
    return {};
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticlePolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticlePolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleRepeatPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleClothPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleClothPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleClothRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleClothRepeatPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleGpuPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleGpuPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingRepeatPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingClothPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingClothPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingClothRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingClothRepeatPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingGpuPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingGpuPolylineLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParam(cPolyline* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParam")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParamExt(cPolyline* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParam(cPolyline* pPolyline, sGpuParticle::Particle* pVertex, nPrim::Rect& Rect, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParam")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParamExt(cPolyline* pPolyline, sGpuParticle::Particle* pVertex, nPrim::Rect& Rect, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParamRepeat(cPolyline* pPolyline, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParamRepeat")
    return {};
}

inline cParticleGeneratorPolyline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPolyline::MyDTI cParticleGeneratorPolyline::DTI("cParticleGeneratorPolyline", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorPolyline::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPolyline;
}

cParticleGeneratorLitePolyline::~cParticleGeneratorLitePolyline() {
    // Approximate from the ELF
}

