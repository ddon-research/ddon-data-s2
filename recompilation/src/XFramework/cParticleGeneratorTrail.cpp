// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleGeneratorTrail.h"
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
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectList.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorTrail::getDTI() const {
    return cParticleGeneratorTrail::DTI;
}

void* cParticleGeneratorTrail::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorTrail::DTI)->memAlloc(sz, align, cParticleGeneratorTrail::DTI.mID);
}

cParticleGeneratorTrail::cParticleGeneratorTrail() {
}

cParticleGeneratorTrail::~cParticleGeneratorTrail() {
}

bool cParticleGeneratorTrail::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(240u, (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 48) == 0) ? static_cast<unsigned int>((((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) * 16ul) & 0xFFFF0ul) * 3ul) : static_cast<unsigned int>(((((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) * 16ul) & 0xFFFF0ul) * 3ul) + 32ul));
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorTrail::initParam() {
    DDON_STUB("cParticleGeneratorTrail::initParam")
    /* stub */
}

bool cParticleGeneratorTrail::allocMemory() {
    // Approximate from the ELF
    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 16) & 15u) != 0) {
        if (mpOwner->updateDrawBuffSize(((((static_cast<unsigned short>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) - 1) * ((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 16) & 15u)) * 64u) + (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 20) & 15u) * 64u)) + (static_cast<unsigned short>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) * 80))) {
            return initParticleMoveParam(0u);
        }
    } else {
        if (mpOwner->updateDrawBuffSize((((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 20) & 15u) * 64u) + (static_cast<unsigned short>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParticleParam) + 368)) * 64))) {
            return initParticleMoveParam(0u);
        }
    }
    return false;
}

__attribute__((weak)) void cParticleGeneratorTrail::applyWorldOffset(const MtVector3& Offset) {
    DDON_STUB("cParticleGeneratorTrail::applyWorldOffset")
    /* stub */
}

void cParticleGeneratorTrail::updateConst() {
    // Approximate from the ELF
    updateWorldMatrix();
    if (mpPath != nullptr) {
        movePath(true);
    }
    if (mpMoveTopParticle != nullptr) {
        if ((mStatus & 4u) != 0) {
            for (cParticle* v0_3 = mpMoveTopParticle;;) {
                updateConstParticleMove(v0_3);
                calcParticleTrailOfs(static_cast<cTrail*>(v0_3), true);
                if (v0_3->mpNext != nullptr) {
                    v0_3 = v0_3->mpNext;
                } else {
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) void cParticleGeneratorTrail::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorTrail::draw")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorTrail::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorTrail::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorTrail::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorTrail::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorTrail::moveParticleTrail(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorTrail::moveParticleTrail")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorTrail::moveParticleTrailPos(cTrail* pTrail) {
    DDON_STUB("cParticleGeneratorTrail::moveParticleTrailPos")
    return {};
}

__attribute__((weak)) void cParticleGeneratorTrail::calcParticleTrailOfs(cTrail* pTrail, bool UpdateOldFlag) {
    DDON_STUB("cParticleGeneratorTrail::calcParticleTrailOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorTrail::setTrailVertexColor(cTrail* pTrail, nPrim::Vertex* pVertex, const MtColor& Color, const MtRangeU16& FrameRange, u32 VertexNum, u32 DivNum) {
    DDON_STUB("cParticleGeneratorTrail::setTrailVertexColor")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorTrail::setTrailVertexSize(cTrail* pTrail, nPrim::Vertex* pVertex, const MtRangeU16& FrameRange, u32 VertexNum, u32 DivNum) {
    DDON_STUB("cParticleGeneratorTrail::setTrailVertexSize")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorTrail::setTrailVertexTexCoord(cTrail* pTrail, nPrim::Vertex* pVertex, const MtRectF& TexRect, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorTrail::setTrailVertexTexCoord")
    /* stub */
}

__attribute__((weak)) u32 cParticleGeneratorTrail::extendTrailVertexTexCoordRepeat(nPrim::Vertex* pVertex, u32 VertexNum, u32 ExtNum) {
    DDON_STUB("cParticleGeneratorTrail::extendTrailVertexTexCoordRepeat")
    return {};
}

__attribute__((weak)) MtVector3* cParticleGeneratorTrail::getTrailVertexBasePosition(cTrail* pTrail, nPrim::Vertex* pVertex, u32 DivNum) {
    DDON_STUB("cParticleGeneratorTrail::getTrailVertexBasePosition")
    return nullptr;
}

inline cParticleGeneratorTrail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorTrail::MyDTI cParticleGeneratorTrail::DTI("cParticleGeneratorTrail", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorTrail::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorTrail;
}

