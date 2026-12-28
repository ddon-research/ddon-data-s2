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

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

MtObject* cParticleGeneratorBillboard::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorBillboard;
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

void cParticleGeneratorBillboard::initParam() {
    cParticleGenerator::initParam();
    if (initCullingParam()) {
        mDrawType = mpParticleParam->GpuParticleType ? DRAW_TYPE_CULLING_GPU_BILLBOARD : DRAW_TYPE_CULLING_BILLBOARD;
    } else {
        mDrawType = mpParticleParam->GpuParticleType ? DRAW_TYPE_GPU_BILLBOARD : DRAW_TYPE_BILLBOARD;
    }
    if (mpParticleParam->ShadeLightType) {
        initShadeLight();
    }
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
}

void cParticleGeneratorBillboard::initShadeLight() {
    rEffectList::EFL_PARAM_SHADE_LIGHT* pShadeLightParam;
    switch (mParticleType) {
        case rEffectList::PARTICLE_TYPE_BILLBOARD:
        case rEffectList::PARTICLE_TYPE_BILLBOARD_STRIP:
            pShadeLightParam = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD*>(mpParticleParam)->getShadeLightParam();
            break;
        case rEffectList::PARTICLE_TYPE_SIZE_BILLBOARD:
            pShadeLightParam = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->getShadeLightParam();
            break;
        default:
            return;
    }
    if (pShadeLightParam != nullptr) {
        mPrimAttribute |= nPrim::Material::ATTR_SHADING;
        if (pShadeLightParam->KeyframeOfsParamOffset != 0) {
            mStatus |= MAN_STATUS_KEYFRAME_SHADE_LIGHT_OFS;
            if (mpShadeLight != nullptr) {
                f32 x = getRandF();
                f32 y = getRandF();
                f32 z = getRandF();
                mpShadeLight->mOfsKeyframeRate = MtFloat3(x, y, z);
            }
        } else {
            if (mpShadeLight != nullptr) {
                mpShadeLight->mOfs = MtVector3(pShadeLightParam->Ofs);
            }
        }
        if (pShadeLightParam->KeyframeColorParamOffset != 0) {
            mStatus |= MAN_STATUS_KEYFRAME_SHADE_LIGHT_COLOR;
            if (mpShadeLight != nullptr) {
                mpShadeLight->mColorKeyframeRate = getRandFix8();
            }
        } else {
            if (mpShadeLight != nullptr) {
                mpShadeLight->mColor = pShadeLightParam->Color;
            }
        }
        if (pShadeLightParam->KeyframeRangeParamOffset != 0) {
            mStatus |= MAN_STATUS_KEYFRAME_SHADE_LIGHT_RANGE;
            if (mpShadeLight != nullptr) {
                mpShadeLight->mRangeKeyframeRate = getRandF();
            }
        } else {
            if (mpShadeLight != nullptr) {
                mpShadeLight->mRange = pShadeLightParam->Range;
            }
        }
        if (mpShadeLight != nullptr) {
            mpShadeLight->mAttenuation = pShadeLightParam->Attenuation;
        }
    }
}

bool cParticleGeneratorBillboard::allocMemory() {
    // workaround
    u32 originalBuffSize = (mPrimAttribute & nPrim::Material::ATTR_SHADING) != 0 ? 0x30 : 0;
    if (mpParticleParam->GpuParticleType != 0) {
        mpContext = sGpuParticle::getInstance()->createContextParticle(mParticleNum);
        if (mpContext == nullptr) {
            mpOwner->mStatus |= uBaseEffect::STATUS_GPU_MALLOC_ERROR;
            return false;
        }
    }
    if (!initParticleMoveParam(originalBuffSize)) {
        return false;
    }
    if (originalBuffSize != 0) {
        mpShadeLight = reinterpret_cast<cEffectShadeLight*>(&mpExtendedBuff[mAllocBuffSize - originalBuffSize]);
        initShadeLight();
    } else {
        mpShadeLight = nullptr;
    }
    return true;
}

void cParticleGeneratorBillboard::updateWorldMatrix() {
    this->cParticleGenerator::updateWorldMatrix();
    if (mpShadeLight == nullptr) {
        return;
    }
    updateShadeLight();
}

void cParticleGeneratorBillboard::updateShadeLight() {
    rEffectList::EFL_PARAM_SHADE_LIGHT* pShadeLightParam;
    switch (mParticleType) {
        case rEffectList::PARTICLE_TYPE_BILLBOARD:
        case rEffectList::PARTICLE_TYPE_BILLBOARD_STRIP:
            pShadeLightParam = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD*>(mpParticleParam)->getShadeLightParam();
            break;
        case rEffectList::PARTICLE_TYPE_SIZE_BILLBOARD:
            pShadeLightParam = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->getShadeLightParam();
            break;
        default:
            return;
    }
    if (pShadeLightParam != nullptr) {
        if (pShadeLightParam->KeyframeOfsParamOffset != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pShadeLightParam->KeyframeOfsParamOffset);
            mpShadeLight->mOfs = calcGeneratorKeyframeVector(pIndex, mpShadeLight->mOfsKeyframeRate);
        }
        if (pShadeLightParam->KeyframeColorParamOffset != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pShadeLightParam->KeyframeColorParamOffset);
            mpShadeLight->mColor = calcGeneratorKeyframeColor(pIndex, mpShadeLight->mColorKeyframeRate);
        }
        if (pShadeLightParam->KeyframeRangeParamOffset != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pShadeLightParam->KeyframeRangeParamOffset);
            mpShadeLight->mRange = calcGeneratorKeyframeF32(pIndex, mpShadeLight->mRangeKeyframeRate);
        }
    }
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

bool cParticleGeneratorBillboard::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_BILLBOARD* pBillboardParam = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD*>(mpParticleParam);
    cBillboard* pBillboard = static_cast<cBillboard*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    cParticleAnimParam animParam;
    initParticleAnimParam(pParticle, animParam);
    pBillboard->initAnim(mpResourceInfo->getAnim(), animParam);
    pParticle->initMaterial(pBillboardParam->BlendState, animParam.mAnimFlag, mPrimAttribute);
    initParticleIntensity(pParticle);
    pIndex = pBillboardParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pBillboard->initSrcColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pBillboard->initSrcColor(color);
    pBillboard->initColor(calcLifeColor(color, Param.mLifeRate));
    f32 scale = initParticleScale(pParticle, 0.0f);
    pBillboard->initSize(mParticleScale * scale);
    f32 angle;
    f32 angleAdd;
    pIndex = pBillboardParam->getKeyframeAngleParam();
    if (pIndex != nullptr) {
        angleAdd = getParticleRandF();
        angle = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), angleAdd);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_ANGLE);
        } else {
            angleAdd = pBillboardParam->AngleAdd.calcRange(getParticleRandF());
            if (angleAdd != 0.0f) {
                pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_ANGLE);
                if (pBillboardParam->AngleAddRandomReverse != 0 && (getParticleRand() & 1) != 0) {
                    angleAdd = -angleAdd;
                }
            }
        }
    } else {
        angle = pBillboardParam->Angle.calcRange(getParticleRandF());
        angleAdd = pBillboardParam->AngleAdd.calcRange(getParticleRandF());
        if (angleAdd != 0.0f) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_ANGLE);
            if (pBillboardParam->AngleAddRandomReverse != 0 && (getParticleRand() & 1) != 0) {
                angleAdd = -angleAdd;
            }
        }
    }
    pBillboard->initAngle(angle, angleAdd);
    f32 aspectRatio = pBillboardParam->AspectRatio.calcRange(getParticleRandF());
    f32 aspectRatioAdd = pBillboardParam->AspectRatioAdd.calcRange(getParticleRandF());
    if (aspectRatioAdd != 0.0f) {
        pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_A_RATIO);
    }
    pBillboard->initAspectRatio(aspectRatio, aspectRatioAdd);
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pParticle)->init(pBillboardParam->getCullingParam(), getWorldMatrix());
    }
    if (getColorCorrectType() != 0) {
        MtColor color = pBillboard->getCurColor();
        u32 intensity = pParticle->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, &color, 1u, &intensity);
        pBillboard->initColor(color);
        pParticle->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pParticle);
    return pParticle->isEnable();
}

bool cParticleGeneratorBillboard::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        if (moveParticleBillboard(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cBillboard* pBillboard = static_cast<cBillboard*>(mpMoveTopParticle); pBillboard != nullptr; pBillboard = static_cast<cBillboard*>(pBillboard->getNext())) {
            mpOwner->correctColorIntensity(this, pBillboard->getCurColorPtr(), 1, pBillboard->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

__attribute__((weak)) bool cParticleGeneratorBillboard::moveParticleBillboard(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorBillboard::moveParticleBillboard")
    return {};
}

MtObject* cParticleGeneratorBillboardStrip::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorBillboardStrip;
}

void* cParticleGeneratorBillboardStrip::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorBillboardStrip::DTI)->memAlloc(sz, align, cParticleGeneratorBillboardStrip::DTI.mID);
}

cParticleGeneratorBillboardStrip::cParticleGeneratorBillboardStrip() {
}

cParticleGeneratorBillboardStrip::~cParticleGeneratorBillboardStrip() {
}

bool cParticleGeneratorBillboardStrip::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_BILLBOARD_STRIP* pBillboardStripParam = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD_STRIP*>(mpParticleParam);
        return constructParticleMapping(224u, getLineParticlePosSize(pBillboardStripParam->LineOfsNum, pBillboardStripParam->LineType, 4u));
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorBillboardStrip::initParam() {
    DDON_STUB("cParticleGeneratorBillboardStrip::initParam")
    /* stub */
}

bool cParticleGeneratorBillboardStrip::allocMemory() {
    rEffectList::EFL_PARTICLE_BILLBOARD_STRIP* pBillboardStripParam = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD_STRIP*>(mpParticleParam);
    u32 lineOfsNum = pBillboardStripParam->LineOfsNum;
    // workaround
        u32 originalBuffSize = 0;
    u32 drawBuffSize = 0;
    u32 vertexNum = lineOfsNum;
    if ((mPrimAttribute & nPrim::Material::ATTR_SHADING) != 0) {
        originalBuffSize += 0x30;
    }
    drawBuffSize += vertexNum * 64;
    if (!mpOwner->updateDrawBuffSize(drawBuffSize)) {
        return false;
    }
    if (!initParticleMoveParam(originalBuffSize)) {
        return false;
    }
    if (originalBuffSize != 0) {
        mpShadeLight = reinterpret_cast<cEffectShadeLight*>(&mpExtendedBuff[mAllocBuffSize - originalBuffSize]);
        initShadeLight();
    } else {
        mpShadeLight = nullptr;
    }
    return true;
}

void cParticleGeneratorBillboardStrip::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleLineWorldOffsetLoop(Offset);
}

void cParticleGeneratorBillboardStrip::updateConst() {
    cParticleGenerator::updateConst();
    updateConstParticleLinePosLoop(static_cast<rEffectList::EFL_PARTICLE_BILLBOARD_STRIP*>(mpParticleParam) + 1);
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

void cParticleGeneratorBillboardStrip::drawParticleBillboardStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    MtVector3* pPos = reinterpret_cast<MtVector3*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    cBillboardStrip* pBillboardStrip = static_cast<cBillboardStrip*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    cPrimDrawParam drawParam(otDepth, mpParticleParam->Zofs);
    if ((mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_EXT_LINE_POS) != 0) {
        while (pBillboardStrip != nullptr) {
            pNext = pBillboardStrip->prefetchNext4(skipMask);
            if (pBillboardStrip->interpolateDrawParam(drawParam, inpRate, intInpRate, Transparency)) {
                u32 vertexNum = setVertexPosExt(pBillboardStrip, pPos, pBillboardStrip->getLineOfsNum());
                if (vertexNum != 0) {
                    pBillboardStrip->draw(pPrim, pPos, vertexNum, pBillboardStrip->getSeqPatRect(pAnim, inpRate), drawParam);
                }
            }
            pBillboardStrip = static_cast<cBillboardStrip*>(pNext);
        }
    } else {
        while (pBillboardStrip != nullptr) {
            pNext = pBillboardStrip->prefetchNext4(skipMask);
            if (pBillboardStrip->interpolateDrawParam(drawParam, inpRate, intInpRate, Transparency)) {
                setVertexPos(pBillboardStrip, pPos, pBillboardStrip->getLineOfsNum());
                pBillboardStrip->draw(pPrim, pPos, pBillboardStrip->getLineOfsNum(), pBillboardStrip->getSeqPatRect(pAnim, inpRate), drawParam);
            }
            pBillboardStrip = static_cast<cBillboardStrip*>(pNext);
        }
    }
}

__attribute__((weak)) void cParticleGeneratorBillboardStrip::drawParticleCullingBillboardStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorBillboardStrip::drawParticleCullingBillboardStripLoop")
    /* stub */
}

bool cParticleGeneratorBillboardStrip::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_BILLBOARD_STRIP* pBillboardStripParam = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD_STRIP*>(mpParticleParam);
    cBillboardStrip* pBillboardStrip = static_cast<cBillboardStrip*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    pBillboardStrip->initBillboardStrip(pBillboardStripParam);
    cParticleAnimParam animParam;
    initParticleAnimParam(pParticle, animParam);
    pBillboardStrip->initAnim(mpResourceInfo->getAnim(), animParam);
    pParticle->initMaterial(pBillboardStripParam->BlendState, animParam.mAnimFlag, mPrimAttribute);
    initParticleIntensity(pParticle);
    pIndex = pBillboardStripParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pBillboardStrip->initSrcHeadColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pBillboardStrip->initSrcHeadColor(color);
    pBillboardStrip->initHeadColor(calcLifeColor(color, Param.mLifeRate));
    if (pBillboardStrip->isColorPlace()) {
        pIndex = pBillboardStripParam->getKeyframePlaceColorParam();
        if (pIndex != nullptr) {
            u32 keyframeRate = getParticleRandFix8();
            color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
            if (pIndex->InitOnlyFlag == 0) {
                pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR);
            }
            pBillboardStrip->initSrcPlaceColorKeyframeRate(keyframeRate);
        } else {
            color = calcSrcPlaceColor();
        }
        pBillboardStrip->initSrcPlaceColor(color);
        pBillboardStrip->initPlaceColor(calcLifeColor(color, Param.mLifeRate));
    } else {
        pBillboardStrip->initSrcPlaceColor(color);
        pBillboardStrip->initPlaceColor(pBillboardStrip->getCurHeadColor());
    }
    f32 scale = initParticleScale(pParticle, 0.0f);
    pBillboardStrip->initSize(mParticleScale * scale);
    f32 angleAdd;
    f32 angle;
    pIndex = pBillboardStripParam->getKeyframeAngleParam();
    if (pIndex != nullptr) {
        angleAdd = getParticleRandF();
        angle = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), angleAdd);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_ANGLE);
        } else {
            angleAdd = pBillboardStripParam->AngleAdd.calcRange(getParticleRandF());
            if (angleAdd != 0.0f) {
                pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_ANGLE);
                if (pBillboardStripParam->AngleAddRandomReverse != 0 && (getParticleRand() & 1) != 0) {
                    angleAdd = -angleAdd;
                }
            }
        }
    } else {
        angle = pBillboardStripParam->Angle.calcRange(getParticleRandF());
        angleAdd = pBillboardStripParam->AngleAdd.calcRange(getParticleRandF());
        if (angleAdd != 0.0f) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_ANGLE);
            if (pBillboardStripParam->AngleAddRandomReverse != 0 && (getParticleRand() & 1) != 0) {
                angleAdd = -angleAdd;
            }
        }
    }
    pBillboardStrip->initAngle(angle, angleAdd);
    f32 aspectRatio = pBillboardStripParam->AspectRatio.calcRange(getParticleRandF());
    f32 aspectRatioAdd = pBillboardStripParam->AspectRatioAdd.calcRange(getParticleRandF());
    if (aspectRatioAdd != 0.0f) {
        pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_A_RATIO);
    }
    pBillboardStrip->initAspectRatio(aspectRatio, aspectRatioAdd);
    initParticleLineOfs(pBillboardStrip, pBillboardStripParam->getParam(), Param);
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pParticle)->init(pBillboardStripParam->getCullingParam(), getWorldMatrix());
    }
    if (getColorCorrectType() != 0) {
        MtColor lcolor[2];
        lcolor[0] = pBillboardStrip->getCurHeadColor();
        lcolor[1] = pBillboardStrip->getCurPlaceColor();
        u32 intensity = pParticle->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, lcolor, 2, &intensity);
        pBillboardStrip->initHeadColor(lcolor[0]);
        pBillboardStrip->initPlaceColor(lcolor[1]);
        pParticle->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pParticle);
    return pParticle->isEnable();
}

bool cParticleGeneratorBillboardStrip::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticleBillboardStrip(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cBillboardStrip* pBillboardStrip = static_cast<cBillboardStrip*>(mpMoveTopParticle); pBillboardStrip != nullptr; pBillboardStrip = static_cast<cBillboardStrip*>(pBillboardStrip->getNext())) {
            mpOwner->correctColorIntensity(this, pBillboardStrip->getCurColorPtr(), 2, pBillboardStrip->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorBillboardStrip::moveParticleBillboardStrip(cParticle* pParticle) {
    cBillboardStrip* pBillboardStrip = static_cast<cBillboardStrip*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pBillboardStrip->getAnim(), pBillboardStrip->getPatNoKeyframeRate())) {
            return false;
        }
        pBillboardStrip->updatePatNoRate();
    }
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pBillboardStrip->setSrcHeadColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pBillboardStrip->getSrcHeadColorKeyframeRate()));
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD_STRIP*>(mpParticleParam)->getKeyframePlaceColorParam();
        pBillboardStrip->setSrcPlaceColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pBillboardStrip->getSrcPlaceColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        f32 lifeRate = getParticleLifeCommon(pParticle)->mLifeRate;
        pBillboardStrip->setCurHeadColor(calcLifeColor(pBillboardStrip->getSrcHeadColor(), lifeRate));
        if (pBillboardStrip->isColorPlace()) {
            pBillboardStrip->setCurPlaceColor(calcLifeColor(pBillboardStrip->getSrcPlaceColor(), lifeRate));
        } else {
            pBillboardStrip->setCurPlaceColor(pBillboardStrip->getCurHeadColor());
        }
    } else {
        pBillboardStrip->updateCurHeadColor();
        pBillboardStrip->updateCurPlaceColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    pBillboardStrip->setCurSize(pParticle->getCurScale() * mParticleScale);
    if ((particleFlag & cParticle::PTCL_FLAG_STOP_ROT) != 0) {
        pParticle->disableStatus(cParticle::PTCL_STATUS_CALC_ANGLE | cParticle::PTCL_STATUS_KEYFRAME_ANGLE);
        pBillboardStrip->setCurAngle(pBillboardStrip->getOldAngle());
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_ANGLE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD_STRIP*>(mpParticleParam)->getKeyframeAngleParam();
        f32 angle = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pBillboardStrip->getAngleAdd());
        if ((mParticleStatus & cParticle::PTCL_STATUS_SYMMETRY) != 0) {
            angle = -angle;
        }
        pBillboardStrip->setCurAngle(angle);
    } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_ANGLE) != 0) {
        f32 angleAdd = pBillboardStrip->getAngleAdd();
        pBillboardStrip->setCurAngle(pBillboardStrip->getOldAngle() + angleAdd);
        angleAdd *= static_cast<rEffectList::EFL_PARTICLE_BILLBOARD_STRIP*>(mpParticleParam)->AngleAddCoef;
        if ((particleFlag & cParticle::PTCL_FLAG_ATTENUATE_ROT) != 0) {
            angleAdd *= getParticleMoveCommon(pParticle)->mBounceRate;
        }
        pBillboardStrip->setAngleAdd(angleAdd);
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_A_RATIO) != 0) {
        f32 aspectRatio = pBillboardStrip->getOldAspectRatio() + pBillboardStrip->getAspectRatioAdd();
        if (aspectRatio < 0.0f) {
            return false;
        }
        if (aspectRatio > 15.9375f) {
            aspectRatio = 15.9375f;
        }
        pBillboardStrip->setCurAspectRatio(aspectRatio);
    }
    return moveParticleLineOfs(pBillboardStrip, static_cast<rEffectList::EFL_PARTICLE_BILLBOARD_STRIP*>(mpParticleParam)->getParam());
}

MtObject* cParticleGeneratorSizeBillboard::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorSizeBillboard;
}

void* cParticleGeneratorSizeBillboard::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorSizeBillboard::DTI)->memAlloc(sz, align, cParticleGeneratorSizeBillboard::DTI.mID);
}

cParticleGeneratorSizeBillboard::cParticleGeneratorSizeBillboard() {
}

cParticleGeneratorSizeBillboard::~cParticleGeneratorSizeBillboard() {
}

bool cParticleGeneratorSizeBillboard::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        if (constructParticleMapping(208u, 0u)) {
            return constructParticleMapping(224u, 0u);
        }
    }
    return false;
}

void cParticleGeneratorSizeBillboard::initParam() {
    cParticleGenerator::initParam();
    mDrawType = initCullingParam() ? 34 : 10;
    rEffectList::EFL_PARTICLE_SIZE_BILLBOARD* t0 = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam);
    if (t0->ShadeLightType != 0) {
        initShadeLight();
    }
    t0 = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam);
    mColorFlag = t0->ColorFlag;
    mColor[0].rgba = t0->Color[0].rgba;
    mColor[1].rgba = t0->Color[1].rgba;
    mpOrgColor = t0->Color;
}

bool cParticleGeneratorSizeBillboard::allocMemory() {
    // workaround
    u32 originalBuffSize = (mPrimAttribute & nPrim::Material::ATTR_SHADING) != 0 ? 0x30 : 0;
    if (!initParticleMoveParam(originalBuffSize)) {
        return false;
    }
    if (originalBuffSize != 0) {
        mpShadeLight = reinterpret_cast<cEffectShadeLight*>(&mpExtendedBuff[mAllocBuffSize - originalBuffSize]);
        initShadeLight();
    } else {
        mpShadeLight = nullptr;
    }
    return true;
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

__attribute__((weak)) void cParticleGeneratorSizeBillboard::drawParticleSizeBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorSizeBillboard::drawParticleSizeBillboardLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorSizeBillboard::drawParticleCullingSizeBillboardLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorSizeBillboard::drawParticleCullingSizeBillboardLoop")
    /* stub */
}

bool cParticleGeneratorSizeBillboard::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_SIZE_BILLBOARD* pSizeBillboardParam = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam);
    cSizeBillboard* pSizeBillboard = static_cast<cSizeBillboard*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    cParticleAnimParam animParam;
    initParticleAnimParam(pSizeBillboard, animParam);
    pSizeBillboard->initAnim(mpResourceInfo->getAnim(), animParam);
    pSizeBillboard->initMaterial(pSizeBillboardParam->BlendState, animParam.mAnimFlag, mPrimAttribute);
    initParticleIntensity(pSizeBillboard);
    pIndex = pSizeBillboardParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pSizeBillboard), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pSizeBillboard->initSrcColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pSizeBillboard->initSrcColor(color);
    pSizeBillboard->initColor(calcLifeColor(color, Param.mLifeRate));
    initParticleScale(pSizeBillboard, 0.0f);
    pIndex = pSizeBillboardParam->getKeyframeAngleParam();
    f32 angle, angleAdd;
    if (pIndex != nullptr) {
        angleAdd = getParticleRandF();
        angle = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pSizeBillboard), angleAdd);
        if (pIndex->InitOnlyFlag == 0) {
            pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_ANGLE);
        } else {
            angleAdd = pSizeBillboardParam->AngleAdd.calcRange(getParticleRandF());
            if (angleAdd != 0.0f) {
                pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_CALC_ANGLE);
                if (pSizeBillboardParam->AngleAddRandomReverse) {
                    if (getParticleRand() & 1) {
                        angleAdd = -angleAdd;
                    }
                }
            }
        }
    } else {
        angle = pSizeBillboardParam->Angle.calcRange(getParticleRandF());
        angleAdd = pSizeBillboardParam->AngleAdd.calcRange(getParticleRandF());
        if (angleAdd != 0.0f) {
            pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_CALC_ANGLE);
            if (pSizeBillboardParam->AngleAddRandomReverse) {
                if (getParticleRand() & 1) {
                    angleAdd = -angleAdd;
                }
            }
        }
    }
    pSizeBillboard->initAngle(angle, angleAdd);
    f32 size, sizeAdd;
    pIndex = pSizeBillboardParam->getKeyframeWidthParam();
    if (pIndex != nullptr) {
        sizeAdd = getParticleRandF();
        size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pSizeBillboard), sizeAdd);
        if (size < 0.0f) {
            size = 0.0f;
        }
        if (pIndex->InitOnlyFlag == 0) {
            pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_WIDTH);
        } else {
            sizeAdd = pSizeBillboardParam->WidthAdd.calcRange(getParticleRandF());
            if (sizeAdd != 0.0f) {
                pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_CALC_WIDTH);
            }
        }
    } else {
        size = pSizeBillboardParam->Width.calcRange(getParticleRandF());
        sizeAdd = pSizeBillboardParam->WidthAdd.calcRange(getParticleRandF());
        if (sizeAdd != 0.0f) {
            pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_CALC_WIDTH);
        }
    }
    pSizeBillboard->initWidth(size, sizeAdd, pSizeBillboardParam->PatCenterCoef.x);
    pIndex = pSizeBillboardParam->getKeyframeHeightParam();
    if (pIndex != nullptr) {
        sizeAdd = getParticleRandF();
        size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pSizeBillboard), sizeAdd);
        if (size < 0.0f) {
            size = 0.0f;
        }
        if (pIndex->InitOnlyFlag == 0) {
            pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_HEIGHT);
        } else {
            sizeAdd = pSizeBillboardParam->HeightAdd.calcRange(getParticleRandF());
            if (sizeAdd != 0.0f) {
                pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_CALC_HEIGHT);
            }
        }
    } else {
        size = pSizeBillboardParam->Height.calcRange(getParticleRandF());
        sizeAdd = pSizeBillboardParam->HeightAdd.calcRange(getParticleRandF());
        if (sizeAdd != 0.0f) {
            pSizeBillboard->enableStatus(cParticle::PTCL_STATUS_CALC_HEIGHT);
        }
    }
    pSizeBillboard->initHeight(size, sizeAdd, pSizeBillboardParam->PatCenterCoef.y);
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pSizeBillboard)->init(pSizeBillboardParam->getCullingParam(), mpJoint->getWorldMatrix());
    }
    if (mColorCorrectType != 0) {
        MtColor color = pSizeBillboard->getCurColor();
        u32 intensity = pSizeBillboard->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, &color, 1, &intensity);
        pSizeBillboard->initColor(color);
        pSizeBillboard->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pSizeBillboard);
    return pSizeBillboard->isEnable();
}

bool cParticleGeneratorSizeBillboard::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        if (moveParticleSizeBillboard(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cSizeBillboard* pSizeBillboard = static_cast<cSizeBillboard*>(mpMoveTopParticle); pSizeBillboard != nullptr; pSizeBillboard = static_cast<cSizeBillboard*>(pSizeBillboard->getNext())) {
            mpOwner->correctColorIntensity(this, pSizeBillboard->getCurColorPtr(), 1, pSizeBillboard->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorSizeBillboard::moveParticleSizeBillboard(cParticle* pParticle) {
    cSizeBillboard* pSizeBillboard = static_cast<cSizeBillboard*>(pParticle);
    u32 particleFlag = pSizeBillboard->getFlag();
    if (!moveParticleAnim(pSizeBillboard, pSizeBillboard->getAnim(), pSizeBillboard->getPatNoKeyframeRate())) {
        return false;
    }
    pSizeBillboard->updatePatNoRate();
    moveParticleIntensity(pSizeBillboard);
    if ((pSizeBillboard->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->getKeyframeColorParam();
        pSizeBillboard->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pSizeBillboard), pSizeBillboard->getSrcColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pSizeBillboard->setCurColor(calcLifeColor(pSizeBillboard->getSrcColor(), getParticleLifeCommon(pSizeBillboard)->mLifeRate));
    } else {
        pSizeBillboard->updateCurColor();
    }
    if ((pSizeBillboard->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pSizeBillboard, 0.0f)) {
            return false;
        }
    }
    if ((particleFlag & cParticle::PTCL_FLAG_STOP_ROT) != 0) {
        pSizeBillboard->disableStatus(cParticle::PTCL_STATUS_KEYFRAME_ANGLE | cParticle::PTCL_STATUS_CALC_ANGLE);
        pSizeBillboard->setCurAngle(pSizeBillboard->getOldAngle());
    }
    if ((pSizeBillboard->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_ANGLE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->getKeyframeAngleParam();
        f32 angle = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pSizeBillboard), pSizeBillboard->getAngleAdd());
        if ((mParticleStatus & cParticle::PTCL_STATUS_SYMMETRY) != 0) {
            angle = -angle;
        }
        pSizeBillboard->setCurAngle(angle);
    } else if ((pSizeBillboard->getStatus() & cParticle::PTCL_STATUS_CALC_ANGLE) != 0) {
        f32 angleAdd = pSizeBillboard->getAngleAdd();
        pSizeBillboard->setCurAngle(pSizeBillboard->getOldAngle() + angleAdd);
        angleAdd *= static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->AngleAddCoef;
        if ((particleFlag & cParticle::PTCL_FLAG_ATTENUATE_ROT) != 0) {
            angleAdd *= getParticleMoveCommon(pSizeBillboard)->mBounceRate;
        }
        pSizeBillboard->setAngleAdd(angleAdd);
    }
    if ((pSizeBillboard->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_WIDTH) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->getKeyframeWidthParam();
        f32 size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pSizeBillboard), pSizeBillboard->getWidthAdd());
        if (0.0f > size) {
            size = 0.0f;
        }
        pSizeBillboard->setCurWidth(size, static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->PatCenterCoef.x);
    } else if ((pSizeBillboard->getStatus() & cParticle::PTCL_STATUS_CALC_WIDTH) != 0) {
        f32 size = pSizeBillboard->getNextWidth();
        if (size <= 0.0f) {
            return false;
        }
        pSizeBillboard->setCurWidth(size, static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->PatCenterCoef.x);
    }
    if ((pSizeBillboard->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_HEIGHT) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->getKeyframeHeightParam();
        f32 size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pSizeBillboard), pSizeBillboard->getHeightAdd());
        if (0.0f > size) {
            size = 0.0f;
        }
        pSizeBillboard->setCurHeight(size, static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->PatCenterCoef.y);
    } else if ((pSizeBillboard->getStatus() & cParticle::PTCL_STATUS_CALC_HEIGHT) != 0) {
        f32 size = pSizeBillboard->getNextHeight();
        if (size <= 0.0f) {
            return false;
        }
        pSizeBillboard->setCurHeight(size, static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam)->PatCenterCoef.y);
    }
    return true;
}

MtObject* cParticleGeneratorLiteBillboard::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLiteBillboard;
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

void cParticleGeneratorLiteBillboard::initParam() {
    cParticleGenerator::initParam();
    mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_SIZE_BILLBOARD : DRAW_TYPE_SIZE_BILLBOARD;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
    mLiteParticleFlag = 1;
}

void cParticleGeneratorLiteBillboard::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

__attribute__((weak)) void cParticleGeneratorLiteBillboard::draw(cDraw* pDraw, s32 Transparency, u8*) {
    DDON_STUB("cParticleGeneratorLiteBillboard::draw")
    /* stub */
}

bool cParticleGeneratorLiteBillboard::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_BILLBOARD* pBillboardParam = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD*>(mpParticleParam);
    cBillboard* pBillboard = static_cast<cBillboard*>(pParticle);
    cParticleAnimParam animParam;
    initParticleAnimParam(pBillboard, animParam);
    pBillboard->initAnim(mpResourceInfo->getAnim(), animParam);
    pBillboard->initMaterial(pBillboardParam->BlendState, animParam.mAnimFlag, mPrimAttribute);
    initParticleIntensity(pBillboard);
    MtColor color = calcSrcColor();
    pBillboard->initSrcColor(color);
    pBillboard->initColor(calcLifeColor(color, Param.mLifeRate));
    f32 scale = initParticleScale(pBillboard, 0.0f);
    pBillboard->initSize(mParticleScale * scale);
    f32 angle = pBillboardParam->Angle.calcRange(getParticleRandF());
    f32 angleAdd = pBillboardParam->AngleAdd.calcRange(getParticleRandF());
    if (angleAdd != 0.0f) {
        pBillboard->enableStatus(cParticle::PTCL_STATUS_CALC_ANGLE);
        if (pBillboardParam->AngleAddRandomReverse != 0 && (getParticleRand() & 1) != 0) {
            angleAdd = -angleAdd;
        }
    }
    pBillboard->initAngle(angle, angleAdd);
    pBillboard->initAspectRatio(1.0f, 0.0f);
    if (mColorCorrectType != 0) {
        MtColor color = pBillboard->getCurColor();
        u32 intensity = pBillboard->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, &color, 1, &intensity);
        pBillboard->initColor(color);
        pBillboard->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pBillboard);
    return pBillboard->isEnable();
}

bool cParticleGeneratorLiteBillboard::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        if (moveParticleLiteBillboard(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cBillboard* pBillboard = static_cast<cBillboard*>(mpMoveTopParticle); pBillboard != nullptr; pBillboard = static_cast<cBillboard*>(pBillboard->getNext())) {
            mpOwner->correctColorIntensity(this, pBillboard->getCurColorPtr(), 1, pBillboard->getCurIntIntensityPtr());
        }
    }
    return true;
}

bool cParticleGeneratorLiteBillboard::moveParticleLiteBillboard(cParticle* pParticle) {
    cBillboard* pBillboard = static_cast<cBillboard*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (!moveParticleAnim(pParticle, pBillboard->getAnim(), pBillboard->getPatNoKeyframeRate())) {
        return false;
    }
    pBillboard->updatePatNoRate();
    moveParticleIntensity(pParticle);
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pBillboard->setCurColor(calcLifeColor(pBillboard->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pBillboard->updateCurColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    pBillboard->setCurSize(pParticle->getCurScale() * mParticleScale);
    if ((particleFlag & cParticle::PTCL_FLAG_STOP_ROT) != 0) {
        pParticle->disableStatus(cParticle::PTCL_STATUS_CALC_ANGLE | cParticle::PTCL_STATUS_KEYFRAME_ANGLE);
        pBillboard->setCurAngle(pBillboard->getOldAngle());
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_ANGLE) != 0) {
        f32 angleAdd = pBillboard->getAngleAdd();
        pBillboard->setCurAngle(pBillboard->getOldAngle() + angleAdd);
        angleAdd *= static_cast<rEffectList::EFL_PARTICLE_BILLBOARD*>(mpParticleParam)->AngleAddCoef;
        if ((particleFlag & cParticle::PTCL_FLAG_ATTENUATE_ROT) != 0) {
            angleAdd *= getParticleMoveCommon(pParticle)->mBounceRate;
        }
        pBillboard->setAngleAdd(angleAdd);
    }
    return true;
}

const MtDTI& cParticleGeneratorBillboard::getDTI() const {
    return cParticleGeneratorBillboard::DTI;
}

const MtDTI& cParticleGeneratorBillboardStrip::getDTI() const {
    return cParticleGeneratorBillboardStrip::DTI;
}

const MtDTI& cParticleGeneratorSizeBillboard::getDTI() const {
    return cParticleGeneratorSizeBillboard::DTI;
}

const MtDTI& cParticleGeneratorLiteBillboard::getDTI() const {
    return cParticleGeneratorLiteBillboard::DTI;
}

inline cParticleGeneratorBillboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorBillboard::MyDTI cParticleGeneratorBillboard::DTI("cParticleGeneratorBillboard", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

inline cParticleGeneratorBillboardStrip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorBillboardStrip::MyDTI cParticleGeneratorBillboardStrip::DTI("cParticleGeneratorBillboardStrip", &::cParticleGeneratorBillboard::DTI, 560ul, 0u, 0u);

inline cParticleGeneratorSizeBillboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorSizeBillboard::MyDTI cParticleGeneratorSizeBillboard::DTI("cParticleGeneratorSizeBillboard", &::cParticleGeneratorBillboard::DTI, 560ul, 0u, 0u);

inline cParticleGeneratorLiteBillboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLiteBillboard::MyDTI cParticleGeneratorLiteBillboard::DTI("cParticleGeneratorLiteBillboard", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

