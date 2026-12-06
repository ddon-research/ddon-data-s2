// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorPolygonStrip.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtSpline.h"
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

const MtDTI& cParticleGeneratorPolygonStrip::getDTI() const {
    return cParticleGeneratorPolygonStrip::DTI;
}

void* cParticleGeneratorPolygonStrip::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPolygonStrip::DTI)->memAlloc(sz, align, cParticleGeneratorPolygonStrip::DTI.mID);
}

cParticleGeneratorPolygonStrip::cParticleGeneratorPolygonStrip() {
}

cParticleGeneratorPolygonStrip::~cParticleGeneratorPolygonStrip() {
}

bool cParticleGeneratorPolygonStrip::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(320u, ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) * 32u) & 0x1FE0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::initParam() {
    DDON_STUB("cParticleGeneratorPolygonStrip::initParam")
    /* stub */
}

bool cParticleGeneratorPolygonStrip::allocMemory() {
    // Approximate from the ELF
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 12) & 15u) != 0) {
        if (mpOwner->updateDrawBuffSize((((((((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 19) & 0x1FE0u) + 32u) & 0x3FE0u) + (static_cast<unsigned char>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) * 40)) + 15u) & 0xFFFFFFF0u) + ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 12) & 15u) * 128u)) + 512u)) {
            return initParticleMoveParam(0u);
        }
    } else {
        if (mpOwner->updateDrawBuffSize((((((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 19) & 0x1FE0u) + 32u) & 0x3FE0u) + (static_cast<unsigned char>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) * 40)) + 15u) & 0xFFFFFFF0u)) {
            return initParticleMoveParam(0u);
        }
    }
    return false;
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::applyWorldOffset(const MtVector3& Offset) {
    DDON_STUB("cParticleGeneratorPolygonStrip::applyWorldOffset")
    /* stub */
}

void cParticleGeneratorPolygonStrip::updateConst() {
    // Approximate from the ELF
    updateWorldMatrix();
    if (mpPath != nullptr) {
        movePath(true);
    }
    if (mpMoveTopParticle != nullptr) {
        if ((mStatus & 4u) != 0) {
            for (cParticle* v0_3 = mpMoveTopParticle;;) {
                if ((v0_3->mStatus & 1u) == 0) {
                    updateConstParticleMove(v0_3);
                    calcPolygonStripOldPos(static_cast<cPolygonStrip*>(v0_3));
                    calcPolygonStripCurPos(static_cast<cPolygonStrip*>(v0_3));
                }
                if (v0_3->mpNext != nullptr) {
                    v0_3 = v0_3->mpNext;
                } else {
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::update() {
    DDON_STUB("cParticleGeneratorPolygonStrip::update")
    /* stub */
}

void cParticleGeneratorPolygonStrip::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 32) {
        drawParticleCullingPolygonStripLoop(pDraw, Transparency, pDrawBuff);
    } else {
        if (mDrawType == 8) {
            drawParticlePolygonStripLoop(pDraw, Transparency, pDrawBuff);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorPolygonStrip::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPolygonStrip::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolygonStrip::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorPolygonStrip::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolygonStrip::moveParticlePolygonStrip(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorPolygonStrip::moveParticlePolygonStrip")
    return {};
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::initPolygonStripPos(cPolygonStrip* pPolygonStrip) {
    DDON_STUB("cParticleGeneratorPolygonStrip::initPolygonStripPos")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::movePolygonStripPos(cPolygonStrip* pPolygonStrip) {
    DDON_STUB("cParticleGeneratorPolygonStrip::movePolygonStripPos")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::calcPolygonStripOldPos(cPolygonStrip* pPolygonStrip) {
    DDON_STUB("cParticleGeneratorPolygonStrip::calcPolygonStripOldPos")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::calcPolygonStripCurPos(cPolygonStrip* pPolygonStrip) {
    DDON_STUB("cParticleGeneratorPolygonStrip::calcPolygonStripCurPos")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawParticlePolygonStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawParticlePolygonStripLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawParticleCullingPolygonStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawParticleCullingPolygonStripLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawPolygonStrip(cPrim* pPrim, cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawPolygonStrip")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawDividePolygonStrip(cPrim* pPrim, cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawDividePolygonStrip")
    /* stub */
}

__attribute__((weak)) u32 cParticleGeneratorPolygonStrip::calcPolygonStripPos(cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPolygonStrip::calcPolygonStripPos")
    return {};
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawDividePolygonStripPrim(cPrim* pPrim, nPrim::Vertex* pVertexBuff, const nPrim::Material& Material, s32 Zofs, s32 Depth, s32 Volume, bool NormalFlag, u32 LayerDivideNum) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawDividePolygonStripPrim")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorPolygonStrip::setPolygonStripVertexPattern(cPolygonStrip* pPolygonStrip, nPrim::TexCoord* pCoord) {
    DDON_STUB("cParticleGeneratorPolygonStrip::setPolygonStripVertexPattern")
    return {};
}

inline cParticleGeneratorPolygonStrip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPolygonStrip::MyDTI cParticleGeneratorPolygonStrip::DTI("cParticleGeneratorPolygonStrip", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorPolygonStrip::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPolygonStrip;
}

