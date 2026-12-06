// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorBillboard.h"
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
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "sPrimitive.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorBillboard::getDTI() const {
    return cParticleGeneratorBillboard::DTI;
}

void* cParticleGeneratorBillboard::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorBillboard::DTI)->memAlloc(sz, align, cParticleGeneratorBillboard::DTI.mID);
}

cParticleGeneratorBillboard::cParticleGeneratorBillboard() {
}

cParticleGeneratorBillboard::~cParticleGeneratorBillboard() {
}

bool cParticleGeneratorBillboard::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(208u, 0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorBillboard::initParam() {
    DDON_STUB("cParticleGeneratorBillboard::initParam")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorBillboard::allocMemory() {
    DDON_STUB("cParticleGeneratorBillboard::allocMemory")
    return {};
}

void cParticleGeneratorBillboard::updateWorldMatrix() {
    this->cParticleGenerator::updateWorldMatrix();
    if (mpShadeLight == nullptr) {
        return;
    }
    updateShadeLight();
}

void cParticleGeneratorBillboard::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorBillboard::draw(cDraw* pDraw, s32 Transparency, u8*) {
    switch (mDrawType) {
        case 0:
        {
            drawParticleBillboardLoop(pDraw, Transparency);
            break;
        }
        case 23:
        {
            drawParticleGpuBillboardLoop(pDraw, Transparency);
            break;
        }
        case 25:
        {
            drawParticleCullingBillboardLoop(pDraw, Transparency);
            break;
        }
        case 47:
        {
            drawParticleCullingGpuBillboardLoop(pDraw, Transparency);
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorBillboard::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorBillboard::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorBillboard::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorBillboard::moveParticleLoop")
    return {};
}

__attribute__((weak)) void cParticleGeneratorBillboard::initShadeLight() {
    DDON_STUB("cParticleGeneratorBillboard::initShadeLight")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorBillboard::updateShadeLight() {
    DDON_STUB("cParticleGeneratorBillboard::updateShadeLight")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorBillboard::moveParticleBillboard(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorBillboard::moveParticleBillboard")
    return {};
}

__attribute__((weak)) void cParticleGeneratorBillboard::drawParticleBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorBillboard::drawParticleBillboardLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorBillboard::drawParticleGpuBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorBillboard::drawParticleGpuBillboardLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorBillboard::drawParticleCullingBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorBillboard::drawParticleCullingBillboardLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorBillboard::drawParticleCullingGpuBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorBillboard::drawParticleCullingGpuBillboardLoop")
    /* stub */
}

inline cParticleGeneratorBillboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorBillboard::MyDTI cParticleGeneratorBillboard::DTI("cParticleGeneratorBillboard", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorBillboard::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorBillboard;
}

const MtDTI& cParticleGeneratorBillboardStrip::getDTI() const {
    return cParticleGeneratorBillboardStrip::DTI;
}

void* cParticleGeneratorBillboardStrip::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorBillboardStrip::DTI)->memAlloc(sz, align, cParticleGeneratorBillboardStrip::DTI.mID);
}

cParticleGeneratorBillboardStrip::cParticleGeneratorBillboardStrip() {
    DDON_STUB("cParticleGeneratorBillboardStrip::cParticleGeneratorBillboardStrip")
    /* stub */
}

cParticleGeneratorBillboardStrip::~cParticleGeneratorBillboardStrip() {
    // Approximate from the ELF
}

bool cParticleGeneratorBillboardStrip::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(224u, getLineParticlePosSize(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)) >> 8) & 255u, static_cast<unsigned char>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)), 4u));
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorBillboardStrip::initParam() {
    DDON_STUB("cParticleGeneratorBillboardStrip::initParam")
    /* stub */
}

bool cParticleGeneratorBillboardStrip::allocMemory() {
    // Approximate from the ELF
    u32 t0 = mPrimAttribute;
    if (mpOwner->updateDrawBuffSize(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)) >> 2) & 0x3FC0u)) {
        if (initParticleMoveParam(static_cast<u32>((static_cast<int>(t0 * 256u) >> 31) & 48))) {
            if ((mPrimAttribute & 0x800000u) != 0) {
                mpShadeLight = reinterpret_cast<cEffectShadeLight*>(&mpExtendedBuff[mAllocBuffSize - ((static_cast<int>(t0 * 256u) >> 31) & 48)]);
                initShadeLight();
            } else {
                mpShadeLight = nullptr;
            }
            return true;
        }
    }
    return false;
}

void cParticleGeneratorBillboardStrip::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleLineWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorBillboardStrip::updateConst() {
    DDON_STUB("cParticleGeneratorBillboardStrip::updateConst")
    /* stub */
}

void cParticleGeneratorBillboardStrip::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 33) {
        drawParticleCullingBillboardStripLoop(pDraw, Transparency, pDrawBuff);
    } else {
        if (mDrawType == 9) {
            drawParticleBillboardStripLoop(pDraw, Transparency, pDrawBuff);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorBillboardStrip::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorBillboardStrip::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorBillboardStrip::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorBillboardStrip::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorBillboardStrip::moveParticleBillboardStrip(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorBillboardStrip::moveParticleBillboardStrip")
    return {};
}

__attribute__((weak)) void cParticleGeneratorBillboardStrip::drawParticleBillboardStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorBillboardStrip::drawParticleBillboardStripLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorBillboardStrip::drawParticleCullingBillboardStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorBillboardStrip::drawParticleCullingBillboardStripLoop")
    /* stub */
}

inline cParticleGeneratorBillboardStrip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorBillboardStrip::MyDTI cParticleGeneratorBillboardStrip::DTI("cParticleGeneratorBillboardStrip", &::cParticleGeneratorBillboard::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleGeneratorBillboardStrip::MyDTI::newInstance() const {
    DDON_STUB("cParticleGeneratorBillboardStrip::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cParticleGeneratorLiteBillboard::getDTI() const {
    return cParticleGeneratorLiteBillboard::DTI;
}

void* cParticleGeneratorLiteBillboard::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLiteBillboard::DTI)->memAlloc(sz, align, cParticleGeneratorLiteBillboard::DTI.mID);
}

cParticleGeneratorLiteBillboard::cParticleGeneratorLiteBillboard() {
}

cParticleGeneratorLiteBillboard::~cParticleGeneratorLiteBillboard() {
}

bool cParticleGeneratorLiteBillboard::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(208u, 0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorLiteBillboard::initParam() {
    DDON_STUB("cParticleGeneratorLiteBillboard::initParam")
    /* stub */
}

void cParticleGeneratorLiteBillboard::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorLiteBillboard::draw(cDraw* pDraw, s32 Transparency, u8*) {
    DDON_STUB("cParticleGeneratorLiteBillboard::draw")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorLiteBillboard::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorLiteBillboard::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLiteBillboard::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorLiteBillboard::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLiteBillboard::moveParticleLiteBillboard(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorLiteBillboard::moveParticleLiteBillboard")
    return {};
}

inline cParticleGeneratorLiteBillboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLiteBillboard::MyDTI cParticleGeneratorLiteBillboard::DTI("cParticleGeneratorLiteBillboard", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLiteBillboard::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLiteBillboard;
}

const MtDTI& cParticleGeneratorSizeBillboard::getDTI() const {
    return cParticleGeneratorSizeBillboard::DTI;
}

void* cParticleGeneratorSizeBillboard::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorSizeBillboard::DTI)->memAlloc(sz, align, cParticleGeneratorSizeBillboard::DTI.mID);
}

cParticleGeneratorSizeBillboard::cParticleGeneratorSizeBillboard() {
    DDON_STUB("cParticleGeneratorSizeBillboard::cParticleGeneratorSizeBillboard")
    /* stub */
}

cParticleGeneratorSizeBillboard::~cParticleGeneratorSizeBillboard() {
    // Approximate from the ELF
}

bool cParticleGeneratorSizeBillboard::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        if (constructParticleMapping(208u, 0u)) {
            return constructParticleMapping(224u, 0u);
        }
    }
    return false;
}

__attribute__((weak)) void cParticleGeneratorSizeBillboard::initParam() {
    DDON_STUB("cParticleGeneratorSizeBillboard::initParam")
    /* stub */
}

bool cParticleGeneratorSizeBillboard::allocMemory() {
    // Approximate from the ELF
    u32 t0 = mPrimAttribute;
    if (initParticleMoveParam(((mPrimAttribute & 0x800000u) == 0) ? (t0 & 0x800000u) : 48u)) {
        if ((mPrimAttribute & 0x800000u) != 0) {
            mpShadeLight = reinterpret_cast<cEffectShadeLight*>(&mpExtendedBuff[mAllocBuffSize - (((mPrimAttribute & 0x800000u) == 0) ? (t0 & 0x800000u) : 48u)]);
            initShadeLight();
        } else {
            mpShadeLight = nullptr;
        }
        return true;
    } else {
        return false;
    }
}

void cParticleGeneratorSizeBillboard::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 34) {
        drawParticleCullingSizeBillboardLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 10) {
            drawParticleSizeBillboardLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorSizeBillboard::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorSizeBillboard::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorSizeBillboard::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorSizeBillboard::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorSizeBillboard::moveParticleSizeBillboard(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorSizeBillboard::moveParticleSizeBillboard")
    return {};
}

__attribute__((weak)) void cParticleGeneratorSizeBillboard::drawParticleSizeBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorSizeBillboard::drawParticleSizeBillboardLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorSizeBillboard::drawParticleCullingSizeBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorSizeBillboard::drawParticleCullingSizeBillboardLoop")
    /* stub */
}

inline cParticleGeneratorSizeBillboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorSizeBillboard::MyDTI cParticleGeneratorSizeBillboard::DTI("cParticleGeneratorSizeBillboard", &::cParticleGeneratorBillboard::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleGeneratorSizeBillboard::MyDTI::newInstance() const {
    DDON_STUB("cParticleGeneratorSizeBillboard::MyDTI::newInstance")
    return nullptr;
}

