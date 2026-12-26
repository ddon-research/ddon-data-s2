// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleGeneratorFilter.h"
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
#include "rEffectList.h"
#include "rTexture.h"
#include "sEffect.h"
#include "sUnit.h"
#include "uEffect.h"
#include "uEffectFilter.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

const MtDTI& cParticleGeneratorFilter::getDTI() const {
    return cParticleGeneratorFilter::DTI;
}

void* cParticleGeneratorFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorFilter::DTI)->memAlloc(sz, align, cParticleGeneratorFilter::DTI.mID);
}

cParticleGeneratorFilter::cParticleGeneratorFilter() {
}

cParticleGeneratorFilter::~cParticleGeneratorFilter() {
}

bool cParticleGeneratorFilter::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(208u, 0u);
    } else {
        return false;
    }
}

void cParticleGeneratorFilter::initParam() {
    this->cParticleGenerator::initParam();
    mDrawType = 52;
}

void cParticleGeneratorFilter::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorFilter::update() {
    if (((mpOwner->mBeFlag & 7u) == 2) && ((mpOwner->mUnitAttr & 18u) == 18)) {
        if (((sUnit::mpInstance)->mMoveLine[mpOwner->mMoveLine].mDraw & 1u) != 0) {
            if ((mStatus & 2u) != 0) {
                switch (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpParticleParam) + 64)) {
                    case 0:
                    {
                        updateParticleRadialBlurFilterLoop();
                        break;
                    }
                    case 1:
                    {
                        updateParticleColorCorrectFilterLoop();
                        break;
                    }
                    case 2:
                    {
                        updateParticleGodRaysFilterLoop();
                        break;
                    }
                    case 3:
                    {
                        updateParticleBloomFilterLoop();
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            }
        }
    }
}

void cParticleGeneratorFilter::draw(cDraw* pDraw, s32, u8*) {
}

bool cParticleGeneratorFilter::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_FILTER* pFilterParam = static_cast<rEffectList::EFL_PARTICLE_FILTER*>(mpParticleParam);
    cFilterParticle* pFilter = static_cast<cFilterParticle*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    initParticleIntensity(pParticle);
    pIndex = pFilterParam->getKeyframeColorParam();
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        pFilter->initSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate));
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pFilter->initSrcColorKeyframeRate(keyframeRate);
    }
    initParticleScale(pParticle, 0.01f);
    switch (pFilterParam->FilterType) {
    case 0:
        pFilter->initRadialBlurFilter(static_cast<rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER*>(pFilterParam), Param.mLifeRate);
        break;
    case 1:
        pFilter->initColorCorrectFilter(static_cast<rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER*>(pFilterParam), Param.mLifeRate);
        break;
    case 2:
        pFilter->initGodRaysFilter(static_cast<rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER*>(pFilterParam), Param.mLifeRate);
        break;
    case 3:
        pFilter->initBloomFilter(static_cast<rEffectList::EFL_PARTICLE_BLOOM_FILTER*>(pFilterParam), Param.mLifeRate);
        break;
    }
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pParticle)->init(pFilterParam->getCullingParam(), getWorldMatrix());
    }
    return pParticle->isEnable();
}

bool cParticleGeneratorFilter::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch1();
        if (moveParticleFilter(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorFilter::moveParticleFilter(cParticle* pParticle) {
    cFilterParticle* pFilter = static_cast<cFilterParticle*>(pParticle);
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_FILTER*>(mpParticleParam)->getKeyframeColorParam();
        pFilter->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pFilter->getSrcColorKeyframeRate()));
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.01f)) {
            return false;
        }
    }
    rEffectList::EFL_PARTICLE_FILTER* pFilterParam = static_cast<rEffectList::EFL_PARTICLE_FILTER*>(mpParticleParam);
    switch (pFilterParam->FilterType) {
    case 0:
        pFilter->moveRadialBlurFilter(static_cast<rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER*>(pFilterParam), getParticleLifeCommon(pParticle)->mLifeRate);
        break;
    case 1:
        pFilter->moveColorCorrectFilter(static_cast<rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER*>(pFilterParam), getParticleLifeCommon(pParticle)->mLifeRate);
        break;
    case 2:
        pFilter->moveGodRaysFilter(static_cast<rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER*>(pFilterParam), getParticleLifeCommon(pParticle)->mLifeRate);
        break;
    case 3:
        pFilter->moveBloomFilter(static_cast<rEffectList::EFL_PARTICLE_BLOOM_FILTER*>(pFilterParam), getParticleLifeCommon(pParticle)->mLifeRate);
        break;
    }
    return true;
}

void cParticleGeneratorFilter::updateParticleRadialBlurFilterLoop() {
    nEffect::MultiBlurFilterParam filterParam;
    memset(&filterParam, 0, sizeof(filterParam));
    uRadialBlurFilter::RadialBlurParam* pParam = &filterParam.mParam;
    rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam = static_cast<rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER*>(mpParticleParam);
    filterParam.mDrawView = mpOwner->getSynchroFilterDrawView();
    filterParam.mPriority = pRadialBlurFilterParam->LocalPriority;
    filterParam.mTransparencyParam.copyParam(mpOwner->getTransparencyParam());
    filterParam.mSubPriority[0] = mpOwner->getUnitNo();
    filterParam.mSubPriority[1] = mManagerNo;
    pParam->mMode = pRadialBlurFilterParam->FilterMode;
    pParam->mCullingEnable = false;
    bool mode2D = pParam->mMode == uRadialBlurFilter::MODE_2D || pParam->mMode == uRadialBlurFilter::MODE_2D_NORMAL;
    if (mode2D) {
        pParam->mCenter = MtVector4(pRadialBlurFilterParam->FilterCenter.x, pRadialBlurFilterParam->FilterCenter.y, 0.0f, 0.0f);
        pParam->mStartW = pRadialBlurFilterParam->StartW;
        pParam->mEndW = pRadialBlurFilterParam->EndW;
        pParam->mStartH = pRadialBlurFilterParam->StartH;
        pParam->mEndH = pRadialBlurFilterParam->EndH;
    } else {
        pParam->mPos = MtVector4::Zero;
        pParam->mStartZ = pRadialBlurFilterParam->StartZ;
        pParam->mEndZ = pRadialBlurFilterParam->EndZ;
        if (mParticleCullingOffset != 0) {
            rEffectList::EFL_PARAM_CULLING* pCullingParam = pRadialBlurFilterParam->getCullingParam();
            if (pCullingParam != nullptr) {
            pParam->mCullingAngleStart = pCullingParam->CullingAngleStart;
            pParam->mCullingAngleEnd = pCullingParam->CullingAngleEnd;
            pParam->mCullingRate = pCullingParam->CullingRate;
            pParam->mCullingEnable = true;
            pParam->mCullingBothDir = (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_BOTH_DIR) != 0;
            pParam->mCullingOverlap = (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_ANGLE_OVERLAP) != 0;
            }
        }
    }
    u32 filterSamples = pRadialBlurFilterParam->Samples;
    if (mpOwner->getFilterVolume() != 2) {
        filterSamples >>= mpOwner->getFilterVolume() == 0 ? 2 : 1;
        if (filterSamples < 2) {
            filterSamples = 2;
        }
    }
    pParam->mSamples = filterSamples;
    pParam->mBlendStateType = pRadialBlurFilterParam->BlendStateType;
    pParam->mBrightThreshold = pRadialBlurFilterParam->BrightThreshold;
    pParam->mBlurStart = pRadialBlurFilterParam->BlurStart;
    if (pRadialBlurFilterParam->ScreenAttenuateFlag) {
        pParam->mScreenAttenuateFlag = true;
        pParam->mScreenAttenuateDist = pRadialBlurFilterParam->ScreenAttenuateDist;
        pParam->mScreenAttenuateRate = pRadialBlurFilterParam->ScreenAttenuateRate;
    } else {
        pParam->mScreenAttenuateFlag = false;
    }
    if (pRadialBlurFilterParam->OcclusionEnable) {
        pParam->mOcclusionAlphaEnable = true;
        pParam->mOcclusionSphereRadius = pRadialBlurFilterParam->OcclusionRadius;
        if (pRadialBlurFilterParam->OcclusionWidthEnable) {
            pParam->mOcclusionBlurWidthEnable = true;
            pParam->mOcclusionBlurWidthOffset = pRadialBlurFilterParam->OcclusionOffset;
            pParam->mOcclusionBlurWidthScale = pRadialBlurFilterParam->OcclusionScale;
        } else {
            pParam->mOcclusionBlurWidthEnable = false;
            pParam->mOcclusionBlurWidthOffset = 0.0f;
            pParam->mOcclusionBlurWidthScale = 1.0f;
        }
    } else {
        pParam->mOcclusionAlphaEnable = false;
        pParam->mOcclusionBlurWidthEnable = false;
    }
    rTexture* pAlphaMap = mpResourceInfo->getTexture(0);
    f32 inpRate = mTimeInterpolationRate;
    cFilterParticle* pFilter = static_cast<cFilterParticle*>(mpMoveTopParticle);
    while (pFilter != nullptr) {
        pFilter->prefetch2();
        MtVector4 param = pFilter->interpolateParam(inpRate);
        MtVector3 pos = pFilter->interpolatePos(inpRate);
        filterParam.mRemainderFrame = getRemainderLifeFrame(getParticleLifeCommon(pFilter));
        filterParam.mSubPriority[2] = pFilter->getParticleNo();
        if (!mode2D) {
                        pParam->mPos = MtVector4(pos.x, pos.y, pos.z, 0.0f);
            pParam->mStartZ = param.x;
            pParam->mEndZ = param.y;
        }
        pParam->mBlurWidth = param.z;
        pParam->mColor = mpOwner->correctFilterColor(this, pos, pFilter->interpolateColor(inpRate));
        pParam->mMaskScale = pFilter->interpolateScale(inpRate);
        if (pParam->mCullingEnable) {
            pParam->mCullingDir = getParticleCulling(pFilter)->interpolateDir(pFilter->getCurDataIndex(), inpRate);
        }
        sEffect::getInstance()->setMultiBlurFilter(&filterParam, pAlphaMap);
        pFilter = static_cast<cFilterParticle*>(pFilter->getNext());
    }
}

void cParticleGeneratorFilter::updateParticleColorCorrectFilterLoop() {
    nEffect::MultiColorCorrectFilterParam filterParam;
    memset(&filterParam, 0, sizeof(filterParam));
    uColorCorrectFilter::ColorCorrectParam* pParam = &filterParam.mParam;
    pParam->init();
    rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam = static_cast<rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER*>(mpParticleParam);
    filterParam.mDrawView = mpOwner->getSynchroFilterDrawView();
    filterParam.mPriority = pColorCorrectFilterParam->LocalPriority;
    filterParam.mTransparencyParam.copyParam(mpOwner->getTransparencyParam());
    filterParam.mSubPriority[0] = mpOwner->getUnitNo();
    filterParam.mSubPriority[1] = getManagerNo();
    if (mParticleCullingOffset != 0) {
        rEffectList::EFL_PARAM_CULLING* pCullingParam = pColorCorrectFilterParam->getCullingParam();
        if (pCullingParam != nullptr) {
            pParam->mCullingAngleStart = pCullingParam->CullingAngleStart;
            pParam->mCullingAngleEnd = pCullingParam->CullingAngleEnd;
            pParam->mCullingRate = pCullingParam->CullingRate;
            pParam->mCullingEnable = true;
            pParam->mCullingBothDir = (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_BOTH_DIR) != 0;
            pParam->mCullingOverlap = (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_ANGLE_OVERLAP) != 0;
        }
    }
    if (pColorCorrectFilterParam->ScreenAttenuateFlag) {
        pParam->mScreenAttenuateFlag = true;
        pParam->mScreenAttenuateDist = pColorCorrectFilterParam->ScreenAttenuateDist;
        pParam->mScreenAttenuateRate = pColorCorrectFilterParam->ScreenAttenuateRate;
    } else {
        pParam->mScreenAttenuateFlag = false;
    }
    f32 inpRate = mTimeInterpolationRate;
    for (cFilterParticle* pFilter = static_cast<cFilterParticle*>(getMoveTopParticle()); pFilter != nullptr; pFilter = static_cast<cFilterParticle*>(pFilter->getNext())) {
        pFilter->prefetch2();
        MtVector4 color = mpOwner->correctFilterColor(this, pFilter->interpolatePos(inpRate), pFilter->interpolateColor(inpRate));
        uColorCorrectFilter::Params* pCorrectorParams = pParam->getCorrectorParams(0);
        if (pColorCorrectFilterParam->CCFColorCorrectScaleAlpha != 0) {
            f32 alpha = static_cast<u32>(pColorCorrectFilterParam->CCFColorCorrectScaleAlpha) / 255.0f * pFilter->interpolateLifeRate(inpRate);
            pCorrectorParams->setType(uColorCorrectFilter::Corrector::TYPE_SCALE);
            pCorrectorParams->setFactor(MtVector3(1.0f - alpha));
            pCorrectorParams = pParam->getCorrectorParams(1);
            pCorrectorParams->setType(pColorCorrectFilterParam->CCFColorCorrectType);
            pCorrectorParams->setFactor(color * alpha);
        } else {
            pCorrectorParams->setType(pColorCorrectFilterParam->CCFColorCorrectType);
            pCorrectorParams->setFactor(color);
        }
        MtVector4 param = pFilter->interpolateParam(inpRate);
        pParam->setAttenuation(param.x, param.y);
        filterParam.mRemainderFrame = getRemainderLifeFrame(getParticleLifeCommon(pFilter));
        filterParam.mSubPriority[2] = pFilter->getParticleNo();
        MtVector3 pos = pFilter->interpolatePos(inpRate);
        pParam->setPosition(pos);
        pParam->setGamma(pFilter->calcFilterGamma(pColorCorrectFilterParam->Gamma, pFilter->interpolateLifeRate(inpRate)));
        if (pParam->mCullingEnable) {
            pParam->mCullingDir = getParticleCulling(pFilter)->interpolateDir(pFilter->getCurDataIndex(), inpRate);
        }
        sEffect::getInstance()->setMultiColorCorrectFilter(&filterParam);
    }
}

void cParticleGeneratorFilter::updateParticleGodRaysFilterLoop() {
    nEffect::MultiGodRaysFilterParam filterParam;
    memset(&filterParam, 0, sizeof(filterParam));
    uGodRaysFilter::GodRaysParam* pParam = &filterParam.mParam;
    rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam = static_cast<rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER*>(mpParticleParam);
    filterParam.mDrawView = mpOwner->getSynchroFilterDrawView();
    filterParam.mPriority = pGodRaysFilterParam->LocalPriority;
    filterParam.mTransparencyParam.copyParam(mpOwner->getTransparencyParam());
    filterParam.mSubPriority[0] = mpOwner->getUnitNo();
    filterParam.mSubPriority[1] = getManagerNo();
    pParam->mMode = uGodRaysFilter::MODE_POLAR;
    switch (pGodRaysFilterParam->GRFilterMode) {
    case 0:
        pParam->mMode = uGodRaysFilter::MODE_ORTHONORMAL_FAST;
        break;
    case 1:
        pParam->mMode = uGodRaysFilter::MODE_ORTHONORMAL;
        break;
    default:
        pParam->mMode = uGodRaysFilter::MODE_POLAR;
        break;
    }
    switch (pGodRaysFilterParam->GRFilterQuality) {
    case 0:
        pParam->mQuality = uGodRaysFilter::QUALITY_HIGH;
        break;
    case 1:
        pParam->mQuality = uGodRaysFilter::QUALITY_NORMAL;
        break;
    default:
        pParam->mQuality = uGodRaysFilter::QUALITY_FAST;
        break;
    }
    u32 optionFlag = pGodRaysFilterParam->GRFilterOptionFlag;
    pParam->mUsePoint = (optionFlag & rEffectList::GR_FILTER_OPTION_FLAG_POS) != 0;
    pParam->mUseLDR = (optionFlag & rEffectList::GR_FILTER_OPTION_FLAG_AFTER_GAMMA) != 0;
    pParam->mCutoff = (optionFlag & rEffectList::GR_FILTER_OPTION_FLAG_CUTOFF) != 0;
    pParam->mShadow = (optionFlag & rEffectList::GR_FILTER_OPTION_FLAG_SHADOW) != 0;
    pParam->mGray = (optionFlag & rEffectList::GR_FILTER_OPTION_FLAG_GRAY) != 0;
    pParam->mIterativeNum = pGodRaysFilterParam->GRFilterIterativeNum;
    pParam->mMaskWeight = pGodRaysFilterParam->MaskWeight;
    pParam->mMaskRadius = pGodRaysFilterParam->MaskRadius;
    pParam->mThreshold = pGodRaysFilterParam->Threshold;
    pParam->mGamma = pGodRaysFilterParam->Gammma;
    if (!pParam->mUsePoint) {
        pParam->mDirectionLength = pGodRaysFilterParam->DirectionLength;
        pParam->mDirection = pGodRaysFilterParam->Direction;
    } else if (mParticleCullingOffset != 0) {
        rEffectList::EFL_PARAM_CULLING* pCullingParam = pGodRaysFilterParam->getCullingParam();
        if (pCullingParam != nullptr) {
            pParam->mCullingAngleStart = pCullingParam->CullingAngleStart;
            pParam->mCullingAngleEnd = pCullingParam->CullingAngleEnd;
            pParam->mCullingRate = pCullingParam->CullingRate;
            pParam->mCullingEnable = true;
            pParam->mCullingBothDir = (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_BOTH_DIR) != 0;
            pParam->mCullingOverlap = (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_ANGLE_OVERLAP) != 0;
        }
    }
    pParam->mShadowFactor = pGodRaysFilterParam->ShadowFactor;
    pParam->mShadowThreshold = pGodRaysFilterParam->ShadowThreshold;
    if (pGodRaysFilterParam->ScreenAttenuateFlag) {
        pParam->mScreenAttenuateFlag = true;
        pParam->mScreenAttenuateDist = pGodRaysFilterParam->ScreenAttenuateDist;
        pParam->mScreenAttenuateRate = pGodRaysFilterParam->ScreenAttenuateRate;
    } else {
        pParam->mScreenAttenuateFlag = false;
    }
    if (pGodRaysFilterParam->OcclusionEnable) {
        pParam->mOcclusionAlphaEnable = true;
        pParam->mOcclusionSphereRadius = pGodRaysFilterParam->OcclusionRadius;
        if (pGodRaysFilterParam->OcclusionWidthEnable) {
            pParam->mOcclusionBlurWidthEnable = true;
            pParam->mOcclusionBlurWidthOffset = pGodRaysFilterParam->OcclusionOffset;
            pParam->mOcclusionBlurWidthScale = pGodRaysFilterParam->OcclusionScale;
        } else {
            pParam->mOcclusionBlurWidthEnable = false;
            pParam->mOcclusionBlurWidthOffset = 0.0f;
            pParam->mOcclusionBlurWidthScale = 1.0f;
        }
    } else {
        pParam->mOcclusionAlphaEnable = false;
        pParam->mOcclusionBlurWidthEnable = false;
    }
    bool rateDecay = (optionFlag & rEffectList::GR_FILTER_OPTION_FLAG_RATE_DECAY) != 0;
    f32 inpRate = mTimeInterpolationRate;
    for (cFilterParticle* pFilter = static_cast<cFilterParticle*>(getMoveTopParticle()); pFilter != nullptr; pFilter = static_cast<cFilterParticle*>(pFilter->getNext())) {
        pFilter->prefetch2();
        MtVector3 pos = pFilter->interpolatePos(inpRate);
        f32 lifeRate = pFilter->interpolateLifeRate(inpRate);
        filterParam.mSubPriority[2] = pFilter->getParticleNo();
        filterParam.mRemainderFrame = getRemainderLifeFrame(getParticleLifeCommon(pFilter));
        if (pParam->mUsePoint) {
            pParam->mPoint = pos;
        }
        pParam->mColor = mpOwner->correctFilterColor(this, pos, pFilter->interpolateColor(inpRate));
        if (rateDecay) {
            pParam->mDecay = pGodRaysFilterParam->Decay * lifeRate;
        } else {
            pParam->mDecay = pGodRaysFilterParam->Decay;
        }
        if (pParam->mUsePoint) {
            MtVector4 param = pFilter->interpolateParam(inpRate);
            pParam->mStartZ = param.x;
            pParam->mEndZ = param.y;
            if (pParam->mCullingEnable) {
                    pParam->mCullingDir = getParticleCulling(pFilter)->interpolateDir(pFilter->getCurDataIndex(), inpRate);
            }
        }
        pParam->mScale = pFilter->interpolateScale(inpRate);
        if (pParam->mScale < 0.0f) {
            pParam->mScale = 0.0f;
        } else if (pParam->mScale > 1.0f) {
            pParam->mScale = 1.0f;
        }
        pParam->mShadowFactor = pGodRaysFilterParam->ShadowFactor * lifeRate;
        sEffect::getInstance()->setMultiGodRaysFilter(&filterParam);
    }
}

void cParticleGeneratorFilter::updateParticleBloomFilterLoop() {
    nEffect::MultiBloomFilterParam filterParam;
    memset(&filterParam, 0, sizeof(filterParam));
    uBloomFilter::BloomParam* pParam = &filterParam.mParam;
    pParam->init();
    rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam = static_cast<rEffectList::EFL_PARTICLE_BLOOM_FILTER*>(mpParticleParam);
    filterParam.mDrawView = mpOwner->getSynchroFilterDrawView();
    filterParam.mPriority = pBloomFilterParam->LocalPriority;
    filterParam.mTransparencyParam.copyParam(mpOwner->getTransparencyParam());
    filterParam.mSubPriority[0] = mpOwner->getUnitNo();
    filterParam.mSubPriority[1] = getManagerNo();
    if (mParticleCullingOffset != 0) {
        rEffectList::EFL_PARAM_CULLING* pCullingParam = pBloomFilterParam->getCullingParam();
        if (pCullingParam != nullptr) {
            pParam->mCullingAngleStart = pCullingParam->CullingAngleStart;
            pParam->mCullingAngleEnd = pCullingParam->CullingAngleEnd;
            pParam->mCullingRate = pCullingParam->CullingRate;
            pParam->mCullingEnable = true;
            pParam->mCullingBothDir = (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_BOTH_DIR) != 0;
            pParam->mCullingOverlap = (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_ANGLE_OVERLAP) != 0;
        }
    }
    if (pBloomFilterParam->ScreenAttenuateFlag) {
        pParam->mScreenAttenuateFlag = true;
        pParam->mScreenAttenuateDist = pBloomFilterParam->ScreenAttenuateDist;
        pParam->mScreenAttenuateRate = pBloomFilterParam->ScreenAttenuateRate;
    } else {
        pParam->mScreenAttenuateFlag = false;
    }
    pParam->mBloomDispersion = pBloomFilterParam->BloomDispersion;
    pParam->mBloomThreshold = pBloomFilterParam->BloomThreshold;
    pParam->mConeFilter = pBloomFilterParam->BloomConeFilter;
    f32 inpRate = mTimeInterpolationRate;
    for (cFilterParticle* pFilter = static_cast<cFilterParticle*>(getMoveTopParticle()); pFilter != nullptr; pFilter = static_cast<cFilterParticle*>(pFilter->getNext())) {
        pFilter->prefetch2();
        MtVector4 param = pFilter->interpolateParam(inpRate);
        pParam->setAttenuation(param.x, param.y);
        filterParam.mRemainderFrame = getRemainderLifeFrame(getParticleLifeCommon(pFilter));
        filterParam.mSubPriority[2] = pFilter->getParticleNo();
        pParam->mPos = pFilter->interpolatePos(inpRate);
        MtVector4 color = mpOwner->correctFilterColor(this, pParam->mPos, pFilter->interpolateColor(inpRate));
        pParam->mBloomColor = MtVector3(color) * color.w;
        if (pParam->mCullingEnable) {
            pParam->mCullingDir = getParticleCulling(pFilter)->interpolateDir(pFilter->getCurDataIndex(), inpRate);
        }
        sEffect::getInstance()->setMultiBloomFilter(&filterParam);
    }
}

inline cParticleGeneratorFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorFilter::MyDTI cParticleGeneratorFilter::DTI("cParticleGeneratorFilter", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorFilter::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorFilter;
}

