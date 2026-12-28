// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorMassBillboard.h"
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
#include "nEffect.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

inline cParticleGeneratorMassBillboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorMassBillboard::MyDTI cParticleGeneratorMassBillboard::DTI("cParticleGeneratorMassBillboard", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorMassBillboard::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorMassBillboard;
}

void* cParticleGeneratorMassBillboard::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorMassBillboard::DTI)->memAlloc(sz, align, cParticleGeneratorMassBillboard::DTI.mID);
}

cParticleGeneratorMassBillboard::cParticleGeneratorMassBillboard() {
}

cParticleGeneratorMassBillboard::~cParticleGeneratorMassBillboard() {
}

bool cParticleGeneratorMassBillboard::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(176u, 0u);
    } else {
        return false;
    }
}

void cParticleGeneratorMassBillboard::initParam() {
    cParticleGenerator::initParam();
    mDrawType = initCullingParam() ? 44 : 20;
    rEffectList::EFL_PARTICLE_MASS_BILLBOARD* t0 = static_cast<rEffectList::EFL_PARTICLE_MASS_BILLBOARD*>(mpParticleParam);
    mColorFlag = t0->ColorFlag;
    mColor[0].rgba = t0->Color[0].rgba;
    mColor[1].rgba = t0->Color[1].rgba;
    mpOrgColor = t0->Color;
}

bool cParticleGeneratorMassBillboard::allocMemory() {
    if ((mpContext = (sGpuParticle::mpInstance)->sGpuParticle::createContextParticle(mParticleNum)) != nullptr) {
        return initParticleMoveParam(0u);
    } else {
        mpOwner->mStatus = mpOwner->mStatus | 0x8000000u;
        return false;
    }
}

void cParticleGeneratorMassBillboard::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorMassBillboard::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 44) {
        drawParticleCullingMassBillboardLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 20) {
            drawParticleMassBillboardLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) void cParticleGeneratorMassBillboard::drawParticleMassBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorMassBillboard::drawParticleMassBillboardLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorMassBillboard::drawParticleCullingMassBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorMassBillboard::drawParticleCullingMassBillboardLoop")
    /* stub */
}

bool cParticleGeneratorMassBillboard::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_MASS_BILLBOARD* pMassBillboardParam = static_cast<rEffectList::EFL_PARTICLE_MASS_BILLBOARD*>(mpParticleParam);
    cMassBillboard* pMassBillboard = static_cast<cMassBillboard*>(pParticle);
    cParticleAnimParam animParam;
    initParticleAnimParam(pParticle, animParam);
    pMassBillboard->initAnim(mpResourceInfo->getAnim(), animParam);
    initParticleIntensity(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex = pMassBillboardParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (!pIndex->InitOnlyFlag) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pMassBillboard->initSrcColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pMassBillboard->initSrcColor(color);
    pMassBillboard->initColor(calcLifeColor(pMassBillboard->getSrcColor(), Param.mLifeRate));
    f32 scale = initParticleScale(pParticle, 0.0f);
    pMassBillboard->initSize(scale * mParticleScale);
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pParticle)->init(pMassBillboardParam->getCullingParam(), mpJoint->getWorldMatrix());
    }
    if (getColorCorrectType() != 0) {
        MtColor color = pMassBillboard->getCurColor();
        u32 intensity = pParticle->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, &color, 1, &intensity);
        pMassBillboard->initColor(color);
        pParticle->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pParticle);
    return pParticle->isEnable();
}

bool cParticleGeneratorMassBillboard::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch2();
        if (moveParticleMassBillboard(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cMassBillboard* pMassBillboard = static_cast<cMassBillboard*>(mpMoveTopParticle); pMassBillboard != nullptr; pMassBillboard = static_cast<cMassBillboard*>(pMassBillboard->getNext())) {
            mpOwner->correctColorIntensity(this, pMassBillboard->getCurColorPtr(), 1, pMassBillboard->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorMassBillboard::moveParticleMassBillboard(cParticle* pParticle) {
    cMassBillboard* pMassBillboard = static_cast<cMassBillboard*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (!moveParticleAnim(pParticle, pMassBillboard->getAnim(), pMassBillboard->getPatNoKeyframeRate())) {
        return false;
    }
    pMassBillboard->updatePatNoRate();
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pMassBillboard->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pMassBillboard->getSrcColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pMassBillboard->setCurColor(calcLifeColor(pMassBillboard->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pMassBillboard->updateCurColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    pMassBillboard->setCurSize(pParticle->getCurScale() * mParticleScale);
    return true;
}

const MtDTI& cParticleGeneratorMassBillboard::getDTI() const {
    return cParticleGeneratorMassBillboard::DTI;
}

