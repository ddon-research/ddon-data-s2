// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorCustom.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "rEffectList.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorCustom::getDTI() const {
    return cParticleGeneratorCustom::DTI;
}

void* cParticleGeneratorCustom::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorCustom::DTI)->memAlloc(sz, align, cParticleGeneratorCustom::DTI.mID);
}

cParticleGeneratorCustom::cParticleGeneratorCustom() {
}

cParticleGeneratorCustom::~cParticleGeneratorCustom() {
}

bool cParticleGeneratorCustom::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(176u, (mpOwner->getParticleCustomPosSize(static_cast<rEffectList::EFL_PARTICLE_CUSTOM*>(mpParticleParam)) + 15u) & 0xFFFFFFF0u);
    } else {
        return false;
    }
}

void cParticleGeneratorCustom::initParam() {
    cParticleGenerator::initParam();
    mDrawType = 49;
    rEffectList::EFL_PARTICLE_CUSTOM* t0 = static_cast<rEffectList::EFL_PARTICLE_CUSTOM*>(mpParticleParam);
    mColorFlag = t0->ColorFlag;
    mColor[0].rgba = t0->Color[0].rgba;
    mColor[1].rgba = t0->Color[1].rgba;
    mpOrgColor = t0->Color;
}

bool cParticleGeneratorCustom::allocMemory() {
    uEffect* t0 = mpOwner;
    if (t0->updateDrawBuffSize(t0->getParticleCustomDrawBuffSize(static_cast<rEffectList::EFL_PARTICLE_CUSTOM*>(mpParticleParam)))) {
        return initParticleMoveParam(0u);
    } else {
        return false;
    }
}

void cParticleGeneratorCustom::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorCustom::update() {
    mpOwner->updateParticleCustomLoop(static_cast<cParticleGenerator*>(this));
}

void cParticleGeneratorCustom::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    mpOwner->drawParticleCustomLoop(static_cast<cParticleGenerator*>(this), pDraw, Transparency, pDrawBuff);
}

bool cParticleGeneratorCustom::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (this->cParticleGenerator::initParticle(pParticle, Param)) {
        mpOwner->initParticleCustom(static_cast<cParticleGenerator*>(this), pParticle, Param.mLifeRate);
        setVolumeBlendRate(pParticle);
        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pParticle) + 23)) & 4) >> 2);
    } else {
        return false;
    }
}

bool cParticleGeneratorCustom::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (mpOwner->moveParticleCustom(this, pParticle)) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (mColorCorrectType != 0) {
        for (cCustomParticle* pCustom = static_cast<cCustomParticle*>(mpMoveTopParticle); pCustom != nullptr; pCustom = static_cast<cCustomParticle*>(pCustom->mpNext)) {
            mpOwner->correctColorIntensity(this, &pCustom->mColor[pCustom->mCurDataIndex], 1, &pCustom->mIntensity[pCustom->mCurDataIndex]);
        }
    }
    return true;
}

inline cParticleGeneratorCustom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorCustom::MyDTI cParticleGeneratorCustom::DTI("cParticleGeneratorCustom", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorCustom::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorCustom;
}

