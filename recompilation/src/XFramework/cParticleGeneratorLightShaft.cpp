// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorLightShaft.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "cResource.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sEffect.h"
#include "sPrimitive.h"
#include "sUnit.h"
#include "uEffect.h"
#include "uEffectLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

inline cParticleGeneratorLightShaft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLightShaft::MyDTI cParticleGeneratorLightShaft::DTI("cParticleGeneratorLightShaft", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLightShaft::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLightShaft;
}

void* cParticleGeneratorLightShaft::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLightShaft::DTI)->memAlloc(sz, align, cParticleGeneratorLightShaft::DTI.mID);
}

cParticleGeneratorLightShaft::cParticleGeneratorLightShaft() {
}

cParticleGeneratorLightShaft::~cParticleGeneratorLightShaft() {
}

bool cParticleGeneratorLightShaft::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(256u, 0u);
    } else {
        return false;
    }
}

void cParticleGeneratorLightShaft::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_LIGHT_SHAFT* pLightShaftParam = static_cast<rEffectList::EFL_PARTICLE_LIGHT_SHAFT*>(mpParticleParam);
    mParticleRotOrder = pLightShaftParam->RotOrder;
    mParticleRotAxisType = pLightShaftParam->RotAxisType;
    mParticleDirAxisType = pLightShaftParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    if (mSynchroUnitFlag) {
        mDrawType = DRAW_TYPE_NONE;
    } else if (initCullingParam()) {
        mDrawType = DRAW_TYPE_CULLING_LIGHT_SHAFT;
    } else {
        mDrawType = DRAW_TYPE_LIGHT_SHAFT;
    }
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
}

void cParticleGeneratorLightShaft::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorLightShaft::updateConst() {
    this->cParticleGenerator::updateConst();
    updateConstParticleMatrixLoop();
}

__attribute__((weak)) void cParticleGeneratorLightShaft::update() {
    DDON_STUB("cParticleGeneratorLightShaft::update")
    /* stub */
}

uSynchroLightShaft* cParticleGeneratorLightShaft::getSynchroLightShaft(cLightShaft* pLightShaft) {
    if (pLightShaft->updateSynchroEnable()) {
        return static_cast<uSynchroLightShaft*>(pLightShaft->getSynchroUnit());
    }
    uSynchroLightShaft* pSynchroLightShaft = new (16u) uSynchroLightShaft(mpOwner);
    if (pSynchroLightShaft != nullptr) {
        if ((mpOwner->getStatus() & uBaseEffect::STATUS_EVENT) != 0) {
            sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectLightEventMoveLine(), pSynchroLightShaft, mpOwner);
        } else {
            sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectLightMoveLine(), pSynchroLightShaft, mpOwner);
        }
        pSynchroLightShaft->setTexture(mpResourceInfo->getTexture(0));
        pLightShaft->setSynchroUnit(pSynchroLightShaft);
        return pSynchroLightShaft;
    }
    return nullptr;
}

void cParticleGeneratorLightShaft::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 38) {
        drawParticleCullingLightShaftLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 14) {
            drawParticleLightShaftLoop(pDraw, Transparency);
        }
    }
}

void cParticleGeneratorLightShaft::drawParticleLightShaftLoop(cDraw* pDraw, s32 Transparency) {
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    cLightShaft* pLightShaft = static_cast<cLightShaft*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    cPrimDrawParam drawParam(otDepth, mpParticleParam->Zofs);
    MtMatrix mat;
    while (pLightShaft != nullptr) {
        pNext = pLightShaft->prefetchNext2(skipMask);
        if (pLightShaft->interpolateDrawParam(drawParam, inpRate, intInpRate, Transparency)) {
            mat = calcParticleMatrix(pLightShaft->getFlag(), pLightShaft->interpolateRot(inpRate), pLightShaft->interpolateDir(inpRate), pLightShaft->interpolateScale(inpRate));
            mat.m[3] = MtVector4(pLightShaft->interpolatePos(inpRate), 1.0f);
            drawLightShaft(pPrim, pLightShaft, mat, pLightShaft->getSeqPatRect(pAnim, inpRate), drawParam);
        }
        pLightShaft = static_cast<cLightShaft*>(pNext);
    }
}

__attribute__((weak)) void cParticleGeneratorLightShaft::drawParticleCullingLightShaftLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorLightShaft::drawParticleCullingLightShaftLoop")
    /* stub */
}

bool cParticleGeneratorLightShaft::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_LIGHT_SHAFT* pLightShaftParam = static_cast<rEffectList::EFL_PARTICLE_LIGHT_SHAFT*>(mpParticleParam);
    cLightShaft* pLightShaft = static_cast<cLightShaft*>(pParticle);
    cParticleAnimParam animParam;
    initParticleAnimParam(pLightShaft, animParam);
    pLightShaft->initAnim(mpResourceInfo->getAnim(), animParam);
    pLightShaft->initMaterial(pLightShaftParam->BlendState, animParam.mAnimFlag, mPrimAttribute);
    initParticleIntensity(pLightShaft);
    nEffect::KEYFRAME_INDEX* pIndex = pLightShaftParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pLightShaft), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pLightShaft->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pLightShaft->initSrcColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pLightShaft->initSrcColor(color);
    pLightShaft->initColor(calcLifeColor(color, Param.mLifeRate));
    initParticleScale(pLightShaft, 0.0f);
    initParticleRot(pLightShaft, pLightShaftParam->Rot, pLightShaftParam->RotAdd, pLightShaftParam->KeyframeRotParamOffset);
    pLightShaft->initDir(getParticleMoveCommon(pLightShaft)->mCurDir.normalize());
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pLightShaft)->init(pLightShaftParam->getCullingParam(), calcParticleMatrix(pLightShaft->getFlag(), pLightShaft->getCurRot(), pLightShaft->getCurDir(), pLightShaft->getCurScale()));
    }
    if (getColorCorrectType() != 0) {
        MtColor color = pLightShaft->getCurColor();
        u32 intensity = pLightShaft->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, &color, 1u, &intensity);
        pLightShaft->initColor(color);
        pLightShaft->initIntIntensity(intensity);
    }
    if (mDrawType != DRAW_TYPE_NONE) {
        setVolumeBlendRate(pLightShaft);
    }
    return pLightShaft->isEnable();
}

bool cParticleGeneratorLightShaft::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        if (moveParticleLightShaft(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cLightShaft* pLightShaft = static_cast<cLightShaft*>(mpMoveTopParticle); pLightShaft != nullptr; pLightShaft = static_cast<cLightShaft*>(pLightShaft->getNext())) {
            mpOwner->correctColorIntensity(this, pLightShaft->getCurColorPtr(), 1, pLightShaft->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleLightShaftCullingLoop();
    }
    return true;
}

bool cParticleGeneratorLightShaft::moveParticleLightShaft(cParticle* pParticle) {
    cLightShaft* pLightShaft = static_cast<cLightShaft*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (!moveParticleAnim(pParticle, pLightShaft->getAnim(), pLightShaft->getPatNoKeyframeRate())) {
        return false;
    }
    pLightShaft->updatePatNoRate();
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pLightShaft->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pLightShaft->getSrcColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pLightShaft->setCurColor(calcLifeColor(pLightShaft->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pLightShaft->updateCurColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
        moveParticleRot(pLightShaft, static_cast<rEffectList::EFL_PARTICLE_LIGHT_SHAFT*>(mpParticleParam)->KeyframeRotParamOffset, static_cast<rEffectList::EFL_PARTICLE_LIGHT_SHAFT*>(mpParticleParam)->RotAddCoef);
    }
    pLightShaft->setCurDir(getParticleMoveCommon(pParticle)->mCurDir.normalize());
    if (isConstUpdate()) {
        pLightShaft->setOldDir(pLightShaft->getCurDir());
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    return true;
}

void cParticleGeneratorLightShaft::moveParticleLightShaftCullingLoop() {
    cLightShaft* pLightShaft = static_cast<cLightShaft*>(mpMoveTopParticle);
    while (pLightShaft != nullptr) {
        pLightShaft->prefetch3();
        MtMatrix wmat = calcParticleMatrix(pLightShaft->getFlag(), pLightShaft->getCurRot(), pLightShaft->getCurDir(), pLightShaft->getCurScale());
        getParticleCulling(pLightShaft)->move(pLightShaft->getCurDataIndex(), wmat);
        pLightShaft = static_cast<cLightShaft*>(pLightShaft->getNext());
    }
}

__attribute__((weak)) void cParticleGeneratorLightShaft::drawLightShaft(cPrim* pPrim, cLightShaft* pLightShaft, const MtMatrix& Wmat, const nPrim::Rect& Rect, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorLightShaft::drawLightShaft")
    /* stub */
}

const MtDTI& cParticleGeneratorLightShaft::getDTI() const {
    return cParticleGeneratorLightShaft::DTI;
}

