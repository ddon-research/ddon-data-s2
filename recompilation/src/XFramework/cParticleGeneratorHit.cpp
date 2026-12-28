// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorHit.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "rEffectList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cParticleGeneratorHit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorHit::MyDTI cParticleGeneratorHit::DTI("cParticleGeneratorHit", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorHit::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorHit;
}

void* cParticleGeneratorHit::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorHit::DTI)->memAlloc(sz, align, cParticleGeneratorHit::DTI.mID);
}

cParticleGeneratorHit::cParticleGeneratorHit() {
}

cParticleGeneratorHit::~cParticleGeneratorHit() {
}

bool cParticleGeneratorHit::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(160u, 0u);
    } else {
        return false;
    }
}

void cParticleGeneratorHit::initParam() {
    this->cParticleGenerator::initParam();
    mDrawType = 54;
}

void cParticleGeneratorHit::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorHit::draw(cDraw* pDraw, s32, u8*) {
}

bool cParticleGeneratorHit::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (this->cParticleGenerator::initParticle(pParticle, Param)) {
        rEffectList::EFL_PARAM_COLL* t0 = mpCollParam;
        if (t0 != nullptr) {
            f32 t1 = t0->CollRadiusAdd;
            f32 t2 = t0->CollRadius.s;
            f32 t3 = t0->CollRadius.r;
            cHitParticle* pHit = static_cast<cHitParticle*>(pParticle);
            pHit->mSrcHitRadius = t2;
            pHit->mSrcHitRadiusAdd = t1;
            pHit->mSrcHitRadiusMax = t2 + t3;
            if (pHit->mSrcHitRadiusAdd != 0.0f) {
                pParticle->mStatus = pParticle->mStatus | 1u;
            }
            pHit->mHitRadius[1] = t2 * mParticleScale;
            pHit->mHitRadius[0] = pHit->mHitRadius[1];
            return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pParticle) + 23)) & 4) >> 2);
        } else {
            rEffectList::EFL_PARTICLE_HIT* pHitParam = static_cast<rEffectList::EFL_PARTICLE_HIT*>(mpParticleParam);
            f32 t4 = pHitParam->HitRadius.s;
            f32 t5 = pHitParam->HitRadiusAdd;
            f32 t6 = pHitParam->HitRadius.r;
            cHitParticle* pHit = static_cast<cHitParticle*>(pParticle);
            pHit->mSrcHitRadius = t4;
            pHit->mSrcHitRadiusAdd = t5;
            pHit->mSrcHitRadiusMax = t4 + t6;
            if (pHit->mSrcHitRadiusAdd != 0.0f) {
                pParticle->mStatus = pParticle->mStatus | 1u;
            }
            pHit->mHitRadius[1] = t4 * mParticleScale;
            pHit->mHitRadius[0] = pHit->mHitRadius[1];
            return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pParticle) + 23)) & 4) >> 2);
        }
    } else {
        return false;
    }
}

bool cParticleGeneratorHit::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        cParticle* t0 = pParticle->mpNext;
        if (t0 != nullptr) {
            __builtin_prefetch(t0);
        }
        cHitParticle* t1 = static_cast<cHitParticle*>(pParticle);
        const f32 t4 = mParticleScale;
        f32 t2 = t1->mSrcHitRadius;
        bool t3 = false;
        if ((t1->mStatus & 1) != 0) {
            t2 += t1->mSrcHitRadiusAdd;
            if (t2 < 0.0f) {
                pParticle = closeParticle(pParticle);
                t3 = true;
            } else {
                if (t2 > t1->mSrcHitRadiusMax) {
                    t1->mStatus &= ~1u;
                    t2 = t1->mSrcHitRadiusMax;
                }
                t1->mSrcHitRadius = t2;
            }
        }
        if (!t3) {
            t1->mHitRadius[t1->mCurDataIndex] = t4 * t2;
            pParticle = pParticle->mpNext;
        }
        mParticleMoveNum++;
    }
    return true;
}

const MtDTI& cParticleGeneratorHit::getDTI() const {
    return cParticleGeneratorHit::DTI;
}

