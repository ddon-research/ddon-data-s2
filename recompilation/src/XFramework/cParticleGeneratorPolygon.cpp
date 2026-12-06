// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleGeneratorPolygon.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rCollisionHeightField.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "rTexture.h"
#include "sCollision.h"
#include "sEffect.h"
#include "sMain.h"
#include "sPrimitive.h"
#include "sUnit.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorAdhesion::getDTI() const {
    return cParticleGeneratorAdhesion::DTI;
}

void* cParticleGeneratorAdhesion::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorAdhesion::DTI)->memAlloc(sz, align, cParticleGeneratorAdhesion::DTI.mID);
}

cParticleGeneratorAdhesion::cParticleGeneratorAdhesion() {
    DDON_STUB("cParticleGeneratorAdhesion::cParticleGeneratorAdhesion")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorAdhesion::initParam() {
    DDON_STUB("cParticleGeneratorAdhesion::initParam")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorAdhesion::update() {
    DDON_STUB("cParticleGeneratorAdhesion::update")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorAdhesion::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
}

__attribute__((weak)) bool cParticleGeneratorAdhesion::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorAdhesion::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorAdhesion::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorAdhesion::moveParticleLoop")
    return {};
}

__attribute__((weak)) uSynchroAdhesion* cParticleGeneratorAdhesion::getSynchroAdhesion(cPolygon* pPolygon) {
    DDON_STUB("cParticleGeneratorAdhesion::getSynchroAdhesion")
    return nullptr;
}

inline cParticleGeneratorAdhesion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorAdhesion::MyDTI cParticleGeneratorAdhesion::DTI("cParticleGeneratorAdhesion", &::cParticleGeneratorPolygon::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleGeneratorAdhesion::MyDTI::newInstance() const {
    DDON_STUB("cParticleGeneratorAdhesion::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cParticleGeneratorAxisPolygon::getDTI() const {
    return cParticleGeneratorAxisPolygon::DTI;
}

void* cParticleGeneratorAxisPolygon::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorAxisPolygon::DTI)->memAlloc(sz, align, cParticleGeneratorAxisPolygon::DTI.mID);
}

cParticleGeneratorAxisPolygon::cParticleGeneratorAxisPolygon() {
    DDON_STUB("cParticleGeneratorAxisPolygon::cParticleGeneratorAxisPolygon")
    /* stub */
}

bool cParticleGeneratorAxisPolygon::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 424)) != 0) {
            return constructParticleMapping(336u, 32u);
        } else {
            return constructParticleMapping(336u, 0u);
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorAxisPolygon::initParam() {
    DDON_STUB("cParticleGeneratorAxisPolygon::initParam")
    /* stub */
}

void cParticleGeneratorAxisPolygon::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 35) {
        drawParticleCullingAxisPolygonLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 11) {
            drawParticleAxisPolygonLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorAxisPolygon::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorAxisPolygon::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorAxisPolygon::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorAxisPolygon::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorAxisPolygon::moveParticleAxisPolygon(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorAxisPolygon::moveParticleAxisPolygon")
    return {};
}

__attribute__((weak)) void cParticleGeneratorAxisPolygon::drawParticleAxisPolygonLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorAxisPolygon::drawParticleAxisPolygonLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorAxisPolygon::drawParticleCullingAxisPolygonLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorAxisPolygon::drawParticleCullingAxisPolygonLoop")
    /* stub */
}

inline cParticleGeneratorAxisPolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorAxisPolygon::MyDTI cParticleGeneratorAxisPolygon::DTI("cParticleGeneratorAxisPolygon", &::cParticleGeneratorPolygon::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleGeneratorAxisPolygon::MyDTI::newInstance() const {
    DDON_STUB("cParticleGeneratorAxisPolygon::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cParticleGeneratorClothPolygon::getDTI() const {
    return cParticleGeneratorClothPolygon::DTI;
}

void* cParticleGeneratorClothPolygon::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorClothPolygon::DTI)->memAlloc(sz, align, cParticleGeneratorClothPolygon::DTI.mID);
}

cParticleGeneratorClothPolygon::cParticleGeneratorClothPolygon() {
    DDON_STUB("cParticleGeneratorClothPolygon::cParticleGeneratorClothPolygon")
    /* stub */
}

bool cParticleGeneratorClothPolygon::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(288u, (((((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)) >> 16) & 255u) * ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)) >> 24) * 64u) | 16u)) + ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)) >> 16) & 255u) * 4u)) + (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)) >> 24) * 4u)) + 239u) & 0xFFFFFFF0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorClothPolygon::initParam() {
    DDON_STUB("cParticleGeneratorClothPolygon::initParam")
    /* stub */
}

bool cParticleGeneratorClothPolygon::allocMemory() {
    // Approximate from the ELF
    if (mpOwner->updateDrawBuffSize((((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)) >> 15) & 0x1FEu) - 1u) * ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 416)) >> 24)) * 32u)) {
        return initParticleMoveParam(0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorClothPolygon::applyWorldOffset(const MtVector3& Offset) {
    DDON_STUB("cParticleGeneratorClothPolygon::applyWorldOffset")
    /* stub */
}

void cParticleGeneratorClothPolygon::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 42) {
        drawParticleCullingClothPolygonLoop(pDraw, Transparency, pDrawBuff);
    } else {
        if (mDrawType == 18) {
            drawParticleClothPolygonLoop(pDraw, Transparency, pDrawBuff);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorClothPolygon::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorClothPolygon::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorClothPolygon::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorClothPolygon::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorClothPolygon::moveParticleClothPolygon(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorClothPolygon::moveParticleClothPolygon")
    return {};
}

__attribute__((weak)) void cParticleGeneratorClothPolygon::calcClothPolygonVec(MtVector3* pVecArray, const MtMatrix& Wmat, f32 Width, f32 FoldDist) {
    DDON_STUB("cParticleGeneratorClothPolygon::calcClothPolygonVec")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorClothPolygon::drawParticleClothPolygonLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorClothPolygon::drawParticleClothPolygonLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorClothPolygon::drawParticleCullingClothPolygonLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorClothPolygon::drawParticleCullingClothPolygonLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorClothPolygon::setClothPolygonVertex(cPolygon* pPolygon, MtVector3* pPosBuff, const MtMatrix& Wmat) {
    DDON_STUB("cParticleGeneratorClothPolygon::setClothPolygonVertex")
    /* stub */
}

inline cParticleGeneratorClothPolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorClothPolygon::MyDTI cParticleGeneratorClothPolygon::DTI("cParticleGeneratorClothPolygon", &::cParticleGeneratorPolygon::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleGeneratorClothPolygon::MyDTI::newInstance() const {
    DDON_STUB("cParticleGeneratorClothPolygon::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cParticleGeneratorLitePolygon::getDTI() const {
    return cParticleGeneratorLitePolygon::DTI;
}

void* cParticleGeneratorLitePolygon::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLitePolygon::DTI)->memAlloc(sz, align, cParticleGeneratorLitePolygon::DTI.mID);
}

cParticleGeneratorLitePolygon::cParticleGeneratorLitePolygon() {
    DDON_STUB("cParticleGeneratorLitePolygon::cParticleGeneratorLitePolygon")
    /* stub */
}

bool cParticleGeneratorLitePolygon::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(288u, 0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorLitePolygon::initParam() {
    DDON_STUB("cParticleGeneratorLitePolygon::initParam")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLitePolygon::draw(cDraw* pDraw, s32 Transparency, u8*) {
    DDON_STUB("cParticleGeneratorLitePolygon::draw")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorLitePolygon::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorLitePolygon::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLitePolygon::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorLitePolygon::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLitePolygon::moveParticleLitePolygon(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorLitePolygon::moveParticleLitePolygon")
    return {};
}

inline cParticleGeneratorLitePolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLitePolygon::MyDTI cParticleGeneratorLitePolygon::DTI("cParticleGeneratorLitePolygon", &::cParticleGeneratorPolygon::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cParticleGeneratorLitePolygon::MyDTI::newInstance() const {
    DDON_STUB("cParticleGeneratorLitePolygon::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cParticleGeneratorPolygon::getDTI() const {
    return cParticleGeneratorPolygon::DTI;
}

void* cParticleGeneratorPolygon::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPolygon::DTI)->memAlloc(sz, align, cParticleGeneratorPolygon::DTI.mID);
}

cParticleGeneratorPolygon::cParticleGeneratorPolygon() {
}

cParticleGeneratorPolygon::~cParticleGeneratorPolygon() {
}

bool cParticleGeneratorPolygon::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 424)) != 0) {
            return constructParticleMapping(288u, 32u);
        } else {
            return constructParticleMapping(288u, 0u);
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorPolygon::initParam() {
    DDON_STUB("cParticleGeneratorPolygon::initParam")
    /* stub */
}

void cParticleGeneratorPolygon::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorPolygon::updateConst() {
    this->cParticleGenerator::updateConst();
    updateConstParticleMatrixLoop();
}

void cParticleGeneratorPolygon::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 27) {
        drawParticleCullingPolygonLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 2) {
            drawParticlePolygonLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorPolygon::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPolygon::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolygon::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorPolygon::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolygon::moveParticlePolygon(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorPolygon::moveParticlePolygon")
    return {};
}

__attribute__((weak)) void cParticleGeneratorPolygon::moveParticlePolygonCullingLoop() {
    DDON_STUB("cParticleGeneratorPolygon::moveParticlePolygonCullingLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygon::drawParticlePolygonLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPolygon::drawParticlePolygonLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygon::drawParticleCullingPolygonLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPolygon::drawParticleCullingPolygonLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygon::setPolygonVertex(cPolygon* pPolygon, nPrim::Vertex* pVertex, const MtMatrix& Wmat, const cPolygonDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPolygon::setPolygonVertex")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygon::drawDividePolygon(cPrim* pPrim, cPolygon* pPolygon, nPrim::Vertex* pVertex, s32 Zofs, s32 OtDepth, u32 DivideNum) {
    DDON_STUB("cParticleGeneratorPolygon::drawDividePolygon")
    /* stub */
}

inline cParticleGeneratorPolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPolygon::MyDTI cParticleGeneratorPolygon::DTI("cParticleGeneratorPolygon", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorPolygon::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPolygon;
}

cParticleGeneratorAdhesion::~cParticleGeneratorAdhesion() {
    // Approximate from the ELF
}

cParticleGeneratorAxisPolygon::~cParticleGeneratorAxisPolygon() {
    // Approximate from the ELF
}

cParticleGeneratorClothPolygon::~cParticleGeneratorClothPolygon() {
    // Approximate from the ELF
}

cParticleGeneratorLitePolygon::~cParticleGeneratorLitePolygon() {
    // Approximate from the ELF
}

