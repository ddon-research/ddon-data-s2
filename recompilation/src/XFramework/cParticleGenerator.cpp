// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleGenerator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSpline.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "cPrimTexHandle.h"
#include "cUnit.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "rEffectStrip.h"
#include "sCollision.h"
#include "sEffect.h"
#include "sGpuParticle.h"
#include "sMain.h"
#include "sUnit.h"
#include "uBaseEffect.h"
#include "uCoord.h"
#include "uEffect.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat3& Rate, u32* pStatus); }

const MtDTI& cParticleGenerator::getDTI() const {
    return cParticleGenerator::DTI;
}

cParticleGenerator::cParticleGenerator() {
    mpMoveTopParticle = mpMoveBotParticle = nullptr;
    mpStockTopParticle = mpStockBotParticle = nullptr;
    mParticleStatus = 0;
    mParticleLifeOffset = mParticleMoveOffset = mParticleCullingOffset = 0;
    mParticleNum = mParticleMoveNum = 0;
    mParticleSize = mParticlePosSize = mParticleLifeSize = mParticleMoveSize = mParticleCullingSize = 0;
    mParticleFlagBase = 0;
    mCurDataIndex = 0;
    mOldDataIndex = 1;
    mAllocBuffSize = 0;
    mpExtendedBuff = nullptr;
    mpCulling = nullptr;
    mpPath = nullptr;
    mpShadeLight = nullptr;
    mpClothVertex = nullptr;
    mpCollParam = nullptr;
    mPrimAttribute = 0;
    mTimer = 0;
    mForceVec = MtVector3::Zero;
    mRangeScale = MtVector3::One;
    mStencilTest = false;
}

cParticleGenerator::~cParticleGenerator() {
    if (mpMoveTopParticle != nullptr && mSynchroUnitFlag) {
        cParticle* pParticle = mpMoveTopParticle;
        do {
            pParticle = closeParticle(pParticle);
        } while (pParticle != nullptr);
    }
    if (mpExtendedBuff != nullptr) {
        MtMemoryAllocator::getAllocator(cParticleGenerator::DTI)->memFree(mpExtendedBuff);
        mAllocBuffSize = 0;
        mpExtendedBuff = nullptr;
        mpCulling = nullptr;
        mpPath = nullptr;
        mpShadeLight = nullptr;
        mpClothVertex = nullptr;
    }
}

bool cParticleGenerator::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (!cParticleManager::constructParam(pOwner, ListNo, ManagerNo)) {
        return false;
    }
    rEffectList* pEffectList = mpOwner->getEffectList();
    rEffectList::EFL_INDEX* pIndex = pEffectList->getEFLIndex(ListNo);
    mpParticleParam = pEffectList->getParticleParam(pIndex);
    mpLifeParam = pEffectList->getLifeParam(pIndex);
    mpMoveParam = pEffectList->getMoveParam(pIndex);
    mParticleType = pIndex->ParticleType;
    mLifeType = pIndex->LifeType;
    mMoveType = mWorkMoveType = pIndex->MoveType;
    mParticleNum = mpGeneratorParam->ParticleNum;
    if ((mpGeneratorParam->GeneratorOptionFlag & rEffectList::GENERATOR_OPTION_FLAG_VOLUME_FIX) == 0) {
        switch (mParticleVolume) {
        case 0:
            if (mpGeneratorParam->SetNum.s + mpGeneratorParam->SetNum.r >= 4u) {
                mParticleNum = cParticleGenerator::getParticleNum() * 5 / 16;
            }
            break;
        case 1:
            if (mpGeneratorParam->SetNum.s + mpGeneratorParam->SetNum.r >= 2u) {
                mParticleNum = cParticleGenerator::getParticleNum() * 9 / 16;
            }
            break;
        }
    }
    return true;
}

bool cParticleGenerator::setParticleBuff(u8* pBuff) {
    mpParticleBuff = pBuff;
    if (mpParticleBuff != nullptr) {
        u32 particleMax = mParticleNum - 1;
        cParticle* pParticle = getParticle(0);
        mpMoveTopParticle = mpMoveBotParticle = nullptr;
        mpStockTopParticle = pParticle;
        pParticle->constructParam(nullptr, getParticle(1), 0);
        mpStockBotParticle = pParticle = getParticle(particleMax);
        pParticle->constructParam(getParticle(particleMax - 1), nullptr, particleMax);
        for (u32 ctr = 1; ctr < particleMax; ctr++) {
            pParticle = getParticle(ctr);
            pParticle->constructParam(getParticle(ctr - 1), getParticle(ctr + 1), ctr);
        }
    } else {
        mpMoveTopParticle = mpMoveBotParticle = mpStockTopParticle = mpStockBotParticle = nullptr;
    }
    return true;
}

void cParticleGenerator::initParam() {
    cParticleManager::initParam();
    mParticleScaleBase = mpGeneratorParam->ParticleScale.calcRange(getRandF());
    mRangeScale.x = mpGeneratorParam->RangeScaleX.calcRange(getRandF());
    mRangeScale.y = mpGeneratorParam->RangeScaleY.calcRange(getRandF());
    mRangeScale.z = mpGeneratorParam->RangeScaleZ.calcRange(getRandF());
    mParticleStatus = 0;
    if (mpJoint->isSymmetryEnable()) {
        mParticleStatus |= cParticle::PTCL_STATUS_SYMMETRY;
    }
    mRangeDivideNum = mpGeneratorParam->RangeDivideNum;
    mRangeType = mpGeneratorParam->RangeType;
    mRangeDirType = mpGeneratorParam->RangeDirType;
    mRangeDisperseType = mpGeneratorParam->RangeDisperseType;
    mAxisType = mpGeneratorParam->AxisType;
    mLODType = mpGeneratorParam->LODType;
    mCurDataIndex = 0;
    mOldDataIndex = 1;
    mParticleScale = 1.0f;
    mSynchroUnitFlag = mSynchroUnitLimitFlag = 0;
    mRotInitFlag = mRotLocalFlag = mModelScaleAfterFlag = mPathInitFlag = mPatRotFlag = mVolumeBlendRate = mVolumeBlendRateRange = 0;
    mPrimAttribute = 0;
    if (mpResourceInfo->mpRangeStrip != nullptr || mpResourceInfo->mpPathStrip != nullptr) {
        s32 parentNo = mpJoint->getParentNo();
        if (parentNo < 0) {
            parentNo = mpOwner->mParentNo;
            if (parentNo < 0) {
                parentNo = 0;
            }
        }
        mStripParentNo = parentNo;
    } else {
        mStripParentNo = 0;
    }
    if (mpGeneratorParam->KeyframeRangeParamOffset != 0) {
        mStatus |= MAN_STATUS_KEYFRAME_RANGE;
    }
    mColor[0] = mColor[1] = mPlaceColor[0] = mPlaceColor[1] = MtColor::White;
    mpOrgColor = mpOrgPlaceColor = nullptr;
    mSubPosDistCoef = 0.01f;
    mColorFlag = 0;
    mClothChainFlag = mLiteParticleFlag = 0;
    mIntensity = MtRangeF(1.0f, 0.0f);
    mpOrgIntensity = nullptr;
    if (mpParticleParam != nullptr) {
        mSynchroUnitFlag = mpParticleParam->SynchroUnitFlag;
        mSynchroUnitLimitFlag = mpParticleParam->SynchroUnitLimitFlag;
        if (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_MDLSCL_AFTER) {
            mModelScaleAfterFlag = 1;
        }
        if (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_ROT_LOCAL) {
            mRotLocalFlag = 1;
        }
        if (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_ROT_INIT) {
            mRotLocalFlag = 1;
            mRotInitFlag = 1;
        }
        if (mLightGroupFlag != 0) {
            mPrimAttribute |= nPrim::Material::ATTR_LIGHTING;
        }
        if (!(mpOwner->mStatus & uBaseEffect::STATUS_TEX_OMIT) && mpResourceInfo->mpTexture[2] != nullptr) {
            mPrimAttribute |= nPrim::Material::ATTR_FRESNEL;
        }
        mPrimAttribute |= mpOwner->getPrimAttribute(mpParticleParam);
        mIntensity = mpParticleParam->Intensity;
        mpOrgIntensity = &mpParticleParam->Intensity;
        mParticleRotOrder = 4;
        mParticleRotAxisType = 6;
        mParticleDirAxisType = 6;
    }
    mMoveRotOrder = mpMoveParam->RotOrder;
    mMoveRotAxisType = mpMoveParam->RotAxisType;
    if (mpMoveParam->MoveOptionFlag & rEffectList::MOVE_OPTION_FLAG_ROT_LOCAL) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_MOVE_ROT_LOCAL;
    }
    if (mpPath != nullptr) {
        rEffectList::EFL_MOVE_PATH_COMMON* pPathParam = static_cast<rEffectList::EFL_MOVE_PATH_COMMON*>(mpMoveParam);
        mpPath->m3DScale.x = pPathParam->Path3DScaleX.calcRange(getRandF());
        mpPath->m3DScale.y = pPathParam->Path3DScaleY.calcRange(getRandF());
        mpPath->m3DScale.z = pPathParam->Path3DScaleZ.calcRange(getRandF());
        mpPath->mLengthScale = pPathParam->PathLengthScale.calcRange(getRandF());
        mpPath->mScale = MtVector3(mpPath->m3DScale.x, mpPath->m3DScale.y, mpPath->m3DScale.z) * mpPath->mLengthScale;
    }
    if (mpGeneratorParam->KeyframeSetNumParamOffset != 0) {
        mStatus |= MAN_STATUS_KEYFRAME_SET_NUM;
        mSetNumKeyframeRandom = getRand();
    }
    mSetNumCorrectFlag = mpGeneratorParam->SetNumCorrectCoef != 0.0f;
    mEachFrameMode = mpGeneratorParam->RangeOptionFlag & rEffectList::RANGE_OPTION_FLAG_EACH_FRAME;
}

void cParticleGenerator::resetParam() {
    this->cParticleManager::resetParam();
    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 104)) >> 12) & 15u) <= 6u) {
        if (((102ul >> static_cast<unsigned long>((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 104)) >> 12) & 15u)) & 1ul) != 0) {
            mKeepHoldFlag = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpLifeParam) + 12);
        } else {
            mKeepHoldFlag = 1;
        }
    } else {
        mKeepHoldFlag = 1;
    }
    mPathInitFlag = 0;
    if (0.0f > mpGeneratorParam->SetFrameDist) {
        mSetFrameOfs = static_cast<float>(mpGeneratorParam->SetFrame.r);
    } else {
        mSetFrameOfs = 0.0f;
    }
    if (0.0f > mpGeneratorParam->IntervalFrameDist) {
        mIntervalFrameOfs = static_cast<float>(mpGeneratorParam->IntervalFrame.r);
    } else {
        mIntervalFrameOfs = 0.0f;
    }
}

void cParticleGenerator::restart() {
    cParticleManager::restart();
    resetGeneratorParam();
    closeParticleAll();
}

void cParticleGenerator::finish(bool Mode) {
    cParticleManager::finish(Mode);
    if ((mGeneratorOptionFlag & rEffectList::GENERATOR_OPTION_FLAG_SYNCHRO_VANISH) != 0) {
        mStatus |= MAN_STATUS_VANISH;
    }
    if ((mGeneratorOptionFlag & rEffectList::GENERATOR_OPTION_FLAG_REVIVAL) != 0 && !Mode) {
        mRno = MAN_RNO_REVIVAL;
    } else {
        mStatus |= MAN_STATUS_FINISH | MAN_STATUS_PARTICLE_MOVE;
        mRno = MAN_RNO_FINISH;
    }
}

void cParticleGenerator::setup() {
    cParticleManager::setup();
    mForceVec = sEffect::getInstance()->getForceVec();
    if (mDrawType < DRAW_TYPE_NO_VOLUME_BLEND && mpParticleParam != nullptr && (mpOwner->getStatus() & uBaseEffect::STATUS_VB_INVALID) == 0) {
        mVolumeBlendRate = mpParticleParam->VolumeBlendRate;
        mVolumeBlendRateRange = mpParticleParam->VolumeBlendRateRange;
    } else {
        mVolumeBlendRate = 0;
        mVolumeBlendRateRange = 0;
    }
    mpOwner->setupGenerator(this);
    mStatus |= MAN_STATUS_SETUP;
}

u32 cParticleGenerator::getParticleNum() const {
    return mParticleNum;
}

u32 cParticleGenerator::getParticleMoveNum() const {
    return mParticleMoveNum;
}

bool cParticleGenerator::allocMemory() {
    return initParticleMoveParam(0u);
}

__attribute__((weak)) void cParticleGenerator::updateWorldMatrix() {
    DDON_STUB("cParticleGenerator::updateWorldMatrix")
    /* stub */
}

void cParticleGenerator::applyWorldOffset(const MtVector3& Offset) {
    mParticleScaleWmat.m[3] += MtVector4(Offset, 0.0f);
    if (mMoveType == rEffectList::MOVE_TYPE_PATH_CHAIN) {
        if (mpPath != nullptr) {
            reinterpret_cast<cEffectChain*>(mpPath + 1)->applyWorldOffset(Offset);
        }
    } else if (mMoveType == rEffectList::MOVE_TYPE_SPIN) {
        applyParticleMoveSpinWorldOffsetLoop(Offset);
    }
}

__attribute__((weak)) bool cParticleGenerator::move() {
    DDON_STUB("cParticleGenerator::move")
    return {};
}

void cParticleGenerator::updateConst() {
    updateWorldMatrix();
    if (mpPath != nullptr) {
        if ((mPathInitFlag & 1u) != 0) {
            if ((mMoveType & 15u) == 3) {
                calcPathStripLength(false);
            }
        } else {
            if ((mMoveType & 15u) == 4) {
                initPathChain();
            } else {
                if ((mMoveType & 15u) == 3) {
                    calcPathStripLength(true);
                }
            }
            mPathInitFlag = 1;
        }
    }
    if (mpMoveTopParticle != nullptr) {
        if ((mStatus & 4u) != 0) {
            for (cParticle* v0_3 = mpMoveTopParticle;;) {
                updateConstParticleMove(v0_3);
                if (v0_3->mpNext != nullptr) {
                    v0_3 = v0_3->mpNext;
                } else {
                    break;
                }
            }
        }
    }
}

bool cParticleGenerator::isDraw(cDraw* pDraw) const {
    if (this->cParticleManager::isDraw(pDraw)) {
        return mpMoveTopParticle != nullptr;
    } else {
        return false;
    }
}

cParticle* cParticleGenerator::closeParticle(cParticle* pParticle) {
    pParticle->kill();
    if (pParticle->getPrev() != nullptr) {
        pParticle->getPrev()->setNext(pParticle->getNext());
        if (pParticle->getNext() != nullptr) {
            pParticle->getNext()->setPrev(pParticle->getPrev());
        } else {
            mpMoveBotParticle = pParticle->getPrev();
        }
    } else {
        mpMoveTopParticle = pParticle->getNext();
        if (mpMoveTopParticle != nullptr) {
            mpMoveTopParticle->setPrev(nullptr);
        } else {
            mpMoveBotParticle = nullptr;
        }
    }
    if (mpStockTopParticle != nullptr) {
        pParticle->setPrev(mpStockBotParticle);
        mpStockBotParticle->setNext(pParticle);
        mpStockBotParticle = pParticle;
    } else {
        pParticle->setPrev(nullptr);
        mpStockTopParticle = mpStockBotParticle = pParticle;
    }
    cParticle* pNext = pParticle->getNext();
    pParticle->setNext(nullptr);
    return pNext;
}

u32 cParticleGenerator::getParticleMoveSize(u32 MoveType) {
    switch (MoveType) {
        case 0:
        {
            return 64;
        }
        case 1:
        {
            return 112;
        }
        case 2:
        {
            return 96;
        }
        case 3:
        {
            return 144;
        }
        case 4:
        {
            return 112;
        }
        case 5:
        {
            return 144;
        }
        case 6:
        {
            return 128;
        }
        case 7:
        {
            return 64;
        }
        case 8:
        {
            return 160;
        }
        default:
        {
            return 0;
        }
    }
}

u32 cParticleGenerator::getLineParticlePosSize(u32 LineOfsNum, u32 LineType, u32 ClothType) {
    if (LineOfsNum != 0) {
        switch (LineType - 1u) {
            case 0:
            {
                return ((LineOfsNum * 32u) + 111u) & 0xFFFFFFE0u;
            }
            case 1:
            {
                return ((LineOfsNum * 48u) + 63u) & 0xFFFFFFF0u;
            }
            case 2:
            {
                return ((LineOfsNum * 64u) + 159u) & 0xFFFFFFD0u;
            }
            case 3:
            {
                return ((LineOfsNum * 32u) + 79u) & 0xFFFFFFE0u;
            }
            case 4:
            {
                switch (ClothType) {
                    case 0:
                    {
                        return 192;
                    }
                    case 1:
                    {
                        return 96;
                    }
                    case 2:
                    {
                        return 176;
                    }
                    case 3:
                    {
                        return 16;
                    }
                    default:
                    {
                        return 0;
                    }
                }
                break;
            }
            case 5:
            {
                return ((LineOfsNum * 48u) + 159u) & 0xFFFFFFF0u;
            }
            default:
            {
                return LineOfsNum * 48u;
            }
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) bool cParticleGenerator::constructParticleMapping(u32 ParticleSize, u32 ParticlePosSize) {
    DDON_STUB("cParticleGenerator::constructParticleMapping")
    return {};
}

bool cParticleGenerator::initCullingParam() {
    if (!(mpParticleParam->CullingFlag & rEffectList::CULLING_FLAG_ON)) {
        return false;
    }
    
    if ((mpParticleParam->CullingFlag & rEffectList::CULLING_FLAG_GENERATOR) && mpCulling) {
        const u32 t1 = mpParticleParam->CullingParamOffset;
        // workaround
        mpCulling->init(t1 ? reinterpret_cast<rEffectList::EFL_PARAM_CULLING*>(reinterpret_cast<u8*>(mpParticleParam) + t1) : nullptr,
                        *reinterpret_cast<const MtMatrix*>(mpJoint));
    }
    
    return true;
}

__attribute__((weak)) bool cParticleGenerator::initParticleMoveParam(u32 OriginalBuffSize) {
    DDON_STUB("cParticleGenerator::initParticleMoveParam")
    return {};
}

void cParticleGenerator::setClothVertexBuff(u32 ClothType, u32 LineOfsNum, u32 BuffSize, u32 BuffOffset) {
    if (BuffSize != 0) {
        u8* pBuff = mpExtendedBuff + BuffOffset;
        mpClothVertex = reinterpret_cast<cClothVertex*>(pBuff);
        u32 clothVertexParamBuffSize = cClothVertex::getParamBuffSize(ClothType, LineOfsNum);
        u8* pClothVertexParamBuff = pBuff + sizeof(cClothVertex) * mParticleNum;
        u32 ctr;
        for (ctr = 0; ctr < mParticleNum; ++ctr) {
            mpClothVertex[ctr].init(pClothVertexParamBuff, ClothType, LineOfsNum);
            pClothVertexParamBuff += clothVertexParamBuffSize;
        }
    } else {
        mpClothVertex = nullptr;
    }
}

void cParticleGenerator::movePath(bool ConstUpdateMode) {
    if ((mPathInitFlag & 1u) != 0) {
        if ((mMoveType & 15u) == 4) {
            if (!ConstUpdateMode) {
                movePathChain();
            }
        } else {
            if ((mMoveType & 15u) == 3) {
                calcPathStripLength(false);
            }
        }
    } else {
        if ((mMoveType & 15u) == 4) {
            initPathChain();
        } else {
            if ((mMoveType & 15u) == 3) {
                calcPathStripLength(true);
            }
        }
        mPathInitFlag = 1;
    }
}

__attribute__((weak)) u32 cParticleGenerator::updateSingleGenerator() {
    DDON_STUB("cParticleGenerator::updateSingleGenerator")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::updateLoopGenerator() {
    DDON_STUB("cParticleGenerator::updateLoopGenerator")
    return {};
}

bool cParticleGenerator::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    cParticleMoveCommon* pParticleMove = getParticleMoveCommon(pParticle);
    if (!initParticlePos(pParticle, pParticleMove, Param)) {
        return false;
    }
    initParticleMove(pParticle, pParticleMove, Param);
    switch (mLifeType) {
    case rEffectList::LIFE_TYPE_FRAME_ALPHA:
    case rEffectList::LIFE_TYPE_FRAME_COLOR:
        initParticleLifeFrame(pParticle, static_cast<cParticleLifeFrame*>(getParticleLifeCommon(pParticle)));
        break;
    case rEffectList::LIFE_TYPE_KEYFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_KEYFRAME_COLOR:
        initParticleLifeKeyframe(pParticle, reinterpret_cast<cParticleLifeKeyframe*>(getParticleLifeCommon(pParticle)));
        break;
    case rEffectList::LIFE_TYPE_HIDEFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_HIDEFRAME_COLOR:
        initParticleLifeHideframe(pParticle, static_cast<cParticleLifeFrame*>(getParticleLifeCommon(pParticle)));
        break;
    case rEffectList::LIFE_TYPE_CURVEFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_CURVEFRAME_COLOR:
        initParticleLifeCurveframe(pParticle, static_cast<cParticleLifeCurveframe*>(getParticleLifeCommon(pParticle)));
        break;
    default:
        getParticleLifeCommon(pParticle)->mLifeRate = 1.0f;
        break;
    }
    if (mLifeRateCurveFlag) {
        getParticleLifeCommon(pParticle)->curveLifeRate();
    }
    Param.mLifeRate = getParticleLifeCommon(pParticle)->mLifeRate;
    return true;
}

__attribute__((weak)) bool cParticleGenerator::initParticlePos(cParticle* pParticle, cParticleMoveCommon* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticlePos")
    return {};
}

void cParticleGenerator::initParticleMove(cParticle* pParticle, cParticleMoveCommon* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    initParticleMoveCommon(pParticleMove, Param);
    switch (mWorkMoveType) {
    case rEffectList::MOVE_TYPE_NONE:
        initParticleMoveNone(pParticle, static_cast<cParticleMoveNone*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_ADD:
        initParticleMoveAdd(pParticle, static_cast<cParticleMoveAdd*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_MUL:
        initParticleMoveMul(pParticle, static_cast<cParticleMoveMul*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_PATH_STRIP:
        initParticleMovePathStrip(pParticle, static_cast<cParticleMovePathStrip*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_PATH_CHAIN:
        initParticleMovePathChain(pParticle, static_cast<cParticleMovePathChain*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_PATH_KEYFRAME:
        initParticleMovePathKeyframe(pParticle, static_cast<cParticleMovePathKeyframe*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_PATH_LINE:
        initParticleMovePathLine(pParticle, static_cast<cParticleMovePathLine*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_ADD_FAST:
        initParticleMoveAddFast(pParticle, static_cast<cParticleMoveAdd*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_MUL_FAST:
        initParticleMoveMulFast(pParticle, static_cast<cParticleMoveMul*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_CUSTOM:
        initParticleMoveCustom(pParticle, reinterpret_cast<cParticleMoveCustom*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_SPIN:
        initParticleMoveSpin(pParticle, static_cast<cParticleMoveSpin*>(pParticleMove), Param);
        break;
    case rEffectList::MOVE_TYPE_SPIN_FAST:
        initParticleMoveSpinFast(pParticle, static_cast<cParticleMoveSpin*>(pParticleMove), Param);
        break;
    }
}

bool cParticleGenerator::moveParticleLoop() {
    mParticleMoveNum = 0;
    if ((mStatus & 4u) != 0) {
        if (mpMoveTopParticle == nullptr) {
            return false;
        } else {
            switch (mWorkMoveType) {
                case 0:
                {
                    moveParticleMoveNoneLoop();
                    break;
                }
                case 1:
                {
                    moveParticleMoveAddLoop();
                    break;
                }
                case 2:
                {
                    moveParticleMoveMulLoop();
                    break;
                }
                case 3:
                {
                    moveParticleMovePathStripLoop();
                    break;
                }
                case 4:
                {
                    moveParticleMovePathChainLoop();
                    break;
                }
                case 5:
                {
                    moveParticleMovePathKeyframeLoop();
                    break;
                }
                case 6:
                {
                    moveParticleMovePathLineLoop();
                    break;
                }
                case 7:
                {
                    moveParticleMoveCustomLoop();
                    break;
                }
                case 8:
                {
                    moveParticleMoveSpinLoop();
                    break;
                }
                case 9:
                {
                    moveParticleMoveAddFastLoop();
                    break;
                }
                case 10:
                {
                    moveParticleMoveMulFastLoop();
                    break;
                }
                case 11:
                {
                    moveParticleMoveSpinFastLoop();
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    } else {
        return false;
    }
    if (mpMoveTopParticle == nullptr) {
        return false;
    } else {
        switch (mLifeType - 1u) {
            case 0:
            {
                moveParticleLifeFrameLoop();
                break;
            }
            case 1:
            {
                moveParticleLifeFrameLoop();
                break;
            }
            case 2:
            {
                moveParticleLifeKeyframeLoop();
                break;
            }
            case 3:
            {
                moveParticleLifeKeyframeLoop();
                break;
            }
            case 4:
            {
                moveParticleLifeHideframeLoop();
                break;
            }
            case 5:
            {
                moveParticleLifeHideframeLoop();
                break;
            }
            case 6:
            {
                moveParticleLifeCurveframeLoop();
                break;
            }
            case 7:
            {
                moveParticleLifeCurveframeLoop();
                break;
            }
            default:
            {
                break;
            }
        }
    }
    return mpMoveTopParticle != nullptr;
}

void cParticleGenerator::moveParticleCullingLoop() {
    const MtMatrix& wmat = mpJoint->getWorldMatrix();
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch2();
        getParticleCulling(pParticle)->move(pParticle->getCurDataIndex(), wmat);
        pParticle = pParticle->getNext();
    }
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMove(cParticle* pParticle, cParticleMoveCommon* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMove")
    return {};
}

bool cParticleGenerator::isSynchroBoundary(cSynchronization::BoundaryParam& Param) const {
    if (mpOwner->mBoundaryFlag) {
        rEffectList* pEffectList = mpOwner->getEffectList();
        if (pEffectList == nullptr) {
            return false;
        }
        rEffectList::EFL_UNIT* pUnitParam = pEffectList->getUnitParam();
        if (pUnitParam == nullptr) {
            return false;
        }
        rEffectList::EFL_PARAM_BOUNDARY* pBoundaryParam = pUnitParam->getBoundaryParam();
        if (pBoundaryParam == nullptr || pUnitParam->BoundaryFlag == 0) {
            return false;
        }
        if ((pUnitParam->BoundaryFlag & rEffectList::BOUNDARY_SPHERE) != 0) {
            Param.mPos = mpOwner->getPos();
            Param.mRadius = pBoundaryParam->BoundingRadius;
            Param.mRadiusEnable = true;
        }
        if ((pUnitParam->BoundaryFlag & rEffectList::BOUNDARY_AABB) != 0) {
            MtAABB aabb = pBoundaryParam->BoundingBox;
            aabb += mpOwner->getPos();
            Param.mBox = aabb;
            Param.mBoxEnable = true;
        }
        if ((pUnitParam->BoundaryFlag & rEffectList::BOUNDARY_DIST) != 0) {
            Param.mPos = mpOwner->getPos();
            Param.mDistanceSQ = pBoundaryParam->BoundingDistanceSQ;
            Param.mDistanceEnable = true;
        }
        Param.mType = mpOwner->mBoundaryType;
        return true;
    } else {
        if (mBoundaryFlag == 0) {
            return false;
        }
        if ((mBoundaryFlag & rEffectList::BOUNDARY_SPHERE) != 0) {
            Param.mPos = mpJoint->getWorldPos();
            Param.mRadius = mBoundingRadius * mpJoint->getLargestScale();
            Param.mRadiusEnable = true;
        }
        if ((mBoundaryFlag & rEffectList::BOUNDARY_AABB) != 0) {
            MtAABB aabb(mBoundingBox.minpos * mpJoint->getLargestScale(), mBoundingBox.maxpos * mpJoint->getLargestScale());
            aabb += mpJoint->getWorldPos();
            Param.mBox = aabb;
            Param.mBoxEnable = true;
        }
        if ((mBoundaryFlag & rEffectList::BOUNDARY_DIST) != 0) {
            Param.mPos = mpJoint->getWorldPos();
            Param.mDistanceSQ = mBoundingDistanceSQ;
            Param.mDistanceEnable = true;
        }
        Param.mType = mpOwner->mBoundaryType;
        return true;
    }
}

void cParticleGenerator::applyParticleWorldOffsetLoop(const MtVector3& Offset) {
    for (cParticle* pParticle = mpMoveTopParticle;;) {
        if (pParticle == nullptr) {
            break;
        } else {
            pParticle->mPos[0].x = Offset.x + pParticle->mPos[0].x;
            pParticle->mPos[0].y = Offset.y + pParticle->mPos[0].y;
            pParticle->mPos[0].z = Offset.z + pParticle->mPos[0].z;
            pParticle->mPos[1].x = Offset.x + pParticle->mPos[1].x;
            pParticle->mPos[1].y = Offset.y + pParticle->mPos[1].y;
            pParticle->mPos[1].z = Offset.z + pParticle->mPos[1].z;
            pParticle = pParticle->mpNext;
        }
    }
}

__attribute__((weak)) void cParticleGenerator::applyParticleLineWorldOffsetLoop(const MtVector3& Offset) {
    DDON_STUB("cParticleGenerator::applyParticleLineWorldOffsetLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateConstParticleLinePosLoop(void* pParam) {
    DDON_STUB("cParticleGenerator::updateConstParticleLinePosLoop")
    /* stub */
}

void cParticleGenerator::updateConstParticleMatrixLoop() {
    if (mpMoveTopParticle != nullptr && (mStatus & MAN_STATUS_PARTICLE_MOVE)) {
        cMatrixParticle* pMatrixParticle = static_cast<cMatrixParticle*>(mpMoveTopParticle);
        while (pMatrixParticle != nullptr) {
            pMatrixParticle->initDir(getParticleMoveCommon(pMatrixParticle)->mCurDir.normalize());
            pMatrixParticle = static_cast<cMatrixParticle*>(pMatrixParticle->getNext());
        }
    }
}

__attribute__((weak)) void cParticleGenerator::updateConstParticleMove(cParticle* pParticle) {
    DDON_STUB("cParticleGenerator::updateConstParticleMove")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateParticleLineClothChainLoop(rEffectList::EFL_PARAM_CLOTH_CHAIN* pClothChainParam) {
    DDON_STUB("cParticleGenerator::updateParticleLineClothChainLoop")
    /* stub */
}

void cParticleGenerator::updateParticleLineClothCurveLoop(rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam) {
    f32 inpRate = mTimeInterpolationRate;
    cLineParticle* pLineParticle = static_cast<cLineParticle*>(mpMoveTopParticle);
    cClothCurve* pClothCurve;
    while (pLineParticle != nullptr) {
        pLineParticle->prefetch4();
        pClothCurve = reinterpret_cast<cClothCurve*>(getParticlePosBuff(pLineParticle));
        mpClothVertex[pLineParticle->getParticleNo()].updateClothCurveVertex(pClothCurveParam, pClothCurve, pLineParticle->interpolatePos(inpRate), pClothCurve->getSubPos(mpJoint->getSubWorldMatrix()), mParticleScale, pLineParticle->getCurDataIndex(), inpRate);
        pLineParticle = static_cast<cLineParticle*>(pLineParticle->getNext());
    }
}

void cParticleGenerator::updateParticleLineClothZigzagLoop(rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam) {
    f32 inpRate = mTimeInterpolationRate;
    cLineParticle* pLineParticle = static_cast<cLineParticle*>(mpMoveTopParticle);
    cClothZigzag* pClothZigzag;
    while (pLineParticle != nullptr) {
        pLineParticle->prefetch4();
        pClothZigzag = reinterpret_cast<cClothZigzag*>(getParticlePosBuff(pLineParticle));
        // workaround
        mpClothVertex[pLineParticle->getParticleNo()].updateClothZigzagVertex(pClothZigzagParam, pClothZigzag, pLineParticle->interpolatePos(inpRate), reinterpret_cast<cClothStraight*>(pClothZigzag)->getSubPos(mpJoint->getSubWorldMatrix()), mParticleScale, pLineParticle->getCurDataIndex(), inpRate);
        pLineParticle = static_cast<cLineParticle*>(pLineParticle->getNext());
    }
}

void cParticleGenerator::updateParticleLineClothStraightLoop() {
    f32 inpRate = mTimeInterpolationRate;
    cLineParticle* pLineParticle = static_cast<cLineParticle*>(mpMoveTopParticle);
    cClothStraight* pClothStraight;
    while (pLineParticle != nullptr) {
        pLineParticle->prefetch4();
        pClothStraight = reinterpret_cast<cClothStraight*>(getParticlePosBuff(pLineParticle));
        mpClothVertex[pLineParticle->getParticleNo()].updateClothStraightVertex(pClothStraight, pLineParticle->interpolatePos(inpRate), pClothStraight->getSubPos(mpJoint->getSubWorldMatrix()), mParticleScale, pLineParticle->getCurDataIndex(), inpRate);
        pLineParticle = static_cast<cLineParticle*>(pLineParticle->getNext());
    }
}

__attribute__((weak)) void cParticleGenerator::initParticleAnimParam(cParticle* pParticle, cParticleAnimParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleAnimParam")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::moveParticleAnim(cParticle* pParticle, cEffectAnim* pAnim, f32 KeyframeRate) {
    DDON_STUB("cParticleGenerator::moveParticleAnim")
    return {};
}

void cParticleGenerator::initParticleIntensity(cParticle* pParticle) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeIntensityParam();
    if (pIndex != nullptr && mLiteParticleFlag == 0) {
        f32 keyframeRate = getParticleRandF();
        f32 intensity = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (intensity < 0.0f) {
            intensity = 0.0f;
        } else if (intensity > 127.0f) {
            intensity = 127.0f;
        }
        pParticle->initIntensity(intensity);
        pParticle->initIntensityKeyframeRate(keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_INTENSITY);
        }
    } else {
        pParticle->initIntensity(mIntensity.calcRange(getParticleRandF()));
    }
}

void cParticleGenerator::moveParticleIntensity(cParticle* pParticle) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_INTENSITY) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeIntensityParam();
        f32 intensity = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticle->getIntensityKeyframeRate());
        if (intensity < 0.0f) {
            intensity = 0.0f;
        } else if (intensity > 127.0f) {
            intensity = 127.0f;
        }
        pParticle->setIntensity(intensity);
    }
    pParticle->updateIntensity();
}

f32 cParticleGenerator::initParticleScale(cParticle* pParticle, f32 ScaleMin) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeScaleParam();
    f32 scale;
    f32 scaleAdd;
    if (pIndex != nullptr && mLiteParticleFlag == 0) {
        scaleAdd = getParticleRandF();
        scale = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), scaleAdd);
        if (scale < ScaleMin) {
            scale = ScaleMin;
        }
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_SCALE);
        } else {
            scaleAdd = mpParticleParam->ScaleAdd.calcRange(getParticleRandF());
            if (scaleAdd != 0.0f) {
                pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_SCALE);
            }
        }
    } else {
        scale = mpParticleParam->Scale.calcRange(getParticleRandF());
        if (scale < ScaleMin) {
            scale = ScaleMin;
        }
        scaleAdd = mpParticleParam->ScaleAdd.calcRange(getParticleRandF());
        if (scaleAdd != 0.0f) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_SCALE);
        }
    }
    pParticle->initScale(scale, scaleAdd);
    return scale;
}

bool cParticleGenerator::moveParticleScale(cParticle* pParticle, f32 ScaleMin) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    bool result = true;
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_SCALE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeScaleParam();
        f32 scale = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticle->getScaleAdd());
        if (scale < ScaleMin) {
            scale = ScaleMin;
        }
        pParticle->setCurScale(scale);
    } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_SCALE) != 0) {
        f32 scaleAdd = pParticle->getScaleAdd();
        f32 scale = pParticle->getOldScale() + scaleAdd;
        if (scale < ScaleMin) {
            scale = ScaleMin;
            result = false;
        }
        pParticle->setScaleAdd(scaleAdd * mpParticleParam->ScaleAddCoef);
        pParticle->setCurScale(scale);
    }
    return result;
}

__attribute__((weak)) void cParticleGenerator::initParticleRot(cParticle* pParticle, MtVector3& Rot, MtVector3& RotAdd, MtRangeF* pRotRange, MtRangeF* pRotAddRange, u32 KeyframeRotParamOffset) {
    DDON_STUB("cParticleGenerator::initParticleRot")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleRot(cMatrixParticle* pMatrixParticle, MtRangeF* pRotRange, MtRangeF* pRotAddRange, u32 KeyframeRotParamOffset) {
    DDON_STUB("cParticleGenerator::initParticleRot")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleRot(cParticle* pParticle, MtVector3& CurRot, const MtVector3& OldRot, MtVector3& RotAdd, u32 KeyframeRotParamOffset, f32 RotAddCoef) {
    DDON_STUB("cParticleGenerator::moveParticleRot")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleRot(cMatrixParticle* pMatrixParticle, u32 KeyframeRotParamOffset, f32 RotAddCoef) {
    DDON_STUB("cParticleGenerator::moveParticleRot")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleModelScale(cParticle* pParticle, MtVector3& ModelScale, MtVector3& ModelScaleAdd, MtRangeF* pModelScaleRange, MtRangeF* pModelScaleAddRange, u32 KeyframeModelScaleParamOffset) {
    DDON_STUB("cParticleGenerator::initParticleModelScale")
    /* stub */
}

bool cParticleGenerator::initParticleTexScroll(cParticle* pParticle, rEffectList::EFL_PARAM_TEX_SCROLL* pTexScrollParam, u32 WorkOffset) {
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    cTextureScroll* pTexScroll = reinterpret_cast<cTextureScroll*>(reinterpret_cast<u8*>(pParticle) + WorkOffset);
    bool constantKeyframe = false;
    pTexScroll->mOffset[0] = pTexScroll->mOffset[1] = MtFloat2::Zero;
    pTexScroll->mSpeedU = pTexScroll->mSpeedV = 0.0f;
    pTexScroll->mSpeedCoef = 1.0f;
    if (pTexScrollParam->KeyframeTexScrollUParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pTexScrollParam->KeyframeTexScrollUParamOffset);
        f32 rate = getParticleRandF();
        f32 param = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), rate);
        if (pIndex->InitOnlyFlag == 0) {
            pTexScroll->mSpeedU = rate;
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_TEX_SCRL_U);
            if (pTexScrollParam->KeyframeTexScrollSpeedUParamFlag != 0) {
                pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = pTexScrollParam->TexScrollOffsetU.calcRange(getParticleRandF());
            } else {
                pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = param;
            }
            if (pIndex->InpType == 3) {
                constantKeyframe = true;
            }
        } else {
            if (pTexScrollParam->KeyframeTexScrollSpeedUParamFlag != 0) {
                pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = pTexScrollParam->TexScrollOffsetU.calcRange(getParticleRandF());
                pTexScroll->mSpeedU = param;
            } else {
                pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = param;
                pTexScroll->mSpeedU = pTexScrollParam->TexScrollSpeedU.calcRange(getParticleRandF());
            }
            if (pTexScroll->mSpeedU != 0.0f) {
                pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_TEX_SCRL_U);
            }
        }
    } else {
        pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = pTexScrollParam->TexScrollOffsetU.calcRange(getParticleRandF());
        pTexScroll->mSpeedU = pTexScrollParam->TexScrollSpeedU.calcRange(getParticleRandF());
        if (pTexScroll->mSpeedU != 0.0f) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_TEX_SCRL_U);
        }
    }
    if (pTexScrollParam->KeyframeTexScrollVParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pTexScrollParam->KeyframeTexScrollVParamOffset);
        f32 rate = getParticleRandF();
        f32 param = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), rate);
        if (pIndex->InitOnlyFlag == 0) {
            pTexScroll->mSpeedV = rate;
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_TEX_SCRL_V);
            if (pTexScrollParam->KeyframeTexScrollSpeedVParamFlag != 0) {
                pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = pTexScrollParam->TexScrollOffsetV.calcRange(getParticleRandF());
            } else {
                pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = param;
            }
            if (pIndex->InpType == 3) {
                constantKeyframe = true;
            }
        } else {
            if (pTexScrollParam->KeyframeTexScrollSpeedVParamFlag != 0) {
                pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = pTexScrollParam->TexScrollOffsetV.calcRange(getParticleRandF());
                pTexScroll->mSpeedV = param;
            } else {
                pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = param;
                pTexScroll->mSpeedV = pTexScrollParam->TexScrollSpeedV.calcRange(getParticleRandF());
            }
            if (pTexScroll->mSpeedV != 0.0f) {
                pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_TEX_SCRL_V);
            }
        }
    } else {
        pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = pTexScrollParam->TexScrollOffsetV.calcRange(getParticleRandF());
        pTexScroll->mSpeedV = pTexScrollParam->TexScrollSpeedV.calcRange(getParticleRandF());
        if (pTexScroll->mSpeedV != 0.0f) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_TEX_SCRL_V);
        }
    }
    pTexScroll->mSpeedCoef = pTexScrollParam->TexScrollSpeedCoef;
    return constantKeyframe;
}

void cParticleGenerator::moveParticleTexScroll(cParticle* pParticle, rEffectList::EFL_PARAM_TEX_SCROLL* pTexScrollParam, u32 WorkOffset) {
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    cTextureScroll* pTexScroll = reinterpret_cast<cTextureScroll*>(reinterpret_cast<u8*>(pParticle) + WorkOffset);
    u32 curDataIndex = pParticle->getCurDataIndex();
    u32 oldDataIndex = pParticle->getOldDataIndex();
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_TEX_SCRL_U) != 0) {
        bool correctFlag = false;
        if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_TEX_SCRL_U) != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pTexScrollParam->KeyframeTexScrollUParamOffset);
            f32 param = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pTexScroll->mSpeedU);
            if (pTexScrollParam->KeyframeTexScrollSpeedUParamFlag != 0) {
                pTexScroll->mOffset[curDataIndex].x = pTexScroll->mOffset[oldDataIndex].x + param;
                correctFlag = true;
            } else {
                pTexScroll->mOffset[curDataIndex].x = param;
            }
        } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_TEX_SCRL_U) != 0) {
            pTexScroll->mOffset[curDataIndex].x = pTexScroll->mOffset[oldDataIndex].x + pTexScroll->mSpeedU;
            pTexScroll->mSpeedU *= pTexScroll->mSpeedCoef;
            correctFlag = true;
        }
        if (correctFlag) {
            if (pTexScroll->mOffset[0].x > 2.0f && pTexScroll->mOffset[1].x > 2.0f) {
                pTexScroll->mOffset[0].x -= 2.0f;
                pTexScroll->mOffset[1].x -= 2.0f;
            } else if (pTexScroll->mOffset[0].x < -2.0f && pTexScroll->mOffset[1].x < -2.0f) {
                pTexScroll->mOffset[0].x += 2.0f;
                pTexScroll->mOffset[1].x += 2.0f;
            }
        }
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_TEX_SCRL_V) != 0) {
        bool correctFlag = false;
        if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_TEX_SCRL_V) != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pTexScrollParam->KeyframeTexScrollVParamOffset);
            f32 param = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pTexScroll->mSpeedV);
            if (pTexScrollParam->KeyframeTexScrollSpeedVParamFlag != 0) {
                pTexScroll->mOffset[curDataIndex].y = pTexScroll->mOffset[oldDataIndex].y + param;
                correctFlag = true;
            } else {
                pTexScroll->mOffset[curDataIndex].y = param;
            }
        } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_TEX_SCRL_V) != 0) {
            pTexScroll->mOffset[curDataIndex].y = pTexScroll->mOffset[oldDataIndex].y + pTexScroll->mSpeedV;
            pTexScroll->mSpeedV *= pTexScroll->mSpeedCoef;
            correctFlag = true;
        }
        if (correctFlag) {
            if (pTexScroll->mOffset[0].y > 2.0f && pTexScroll->mOffset[1].y > 2.0f) {
                pTexScroll->mOffset[0].y -= 2.0f;
                pTexScroll->mOffset[1].y -= 2.0f;
            } else if (pTexScroll->mOffset[0].y < -2.0f && pTexScroll->mOffset[1].y < -2.0f) {
                pTexScroll->mOffset[0].y += 2.0f;
                pTexScroll->mOffset[1].y += 2.0f;
            }
        }
    }
}

MtColor cParticleGenerator::calcSrcColor() {
    if ((mColorFlag & 0xf) != 0) {
        if ((mColorFlag & 0x10) != 0) {
            return MtColor::lerp(mColor[0], mColor[1], MtVector4(getParticleRandF(), getParticleRandF(), getParticleRandF(), getParticleRandF()));
        }
        return MtColor::lerp(mColor[0], mColor[1], getParticleRandF());
    }
    if ((mColorFlag & 0x20) != 0) {
        if ((getParticleRand() & 1) == 0) {
            return mColor[1];
        }
    }
    return mColor[0];
}

MtColor cParticleGenerator::calcSrcPlaceColor() {
    if ((mColorFlag & 0xf) != 0) {
        if ((mColorFlag & 0x10) != 0) {
            return MtColor::lerp(mPlaceColor[0], mPlaceColor[1], MtVector4(getParticleRandF(), getParticleRandF(), getParticleRandF(), getParticleRandF()));
        }
        return MtColor::lerp(mPlaceColor[0], mPlaceColor[1], getParticleRandF());
    }
    if ((mColorFlag & 0x20) != 0) {
        if ((getParticleRand() & 1) == 0) {
            return mPlaceColor[1];
        }
    }
    return mPlaceColor[0];
}

__attribute__((weak)) MtMatrix cParticleGenerator::calcParticleMatrix(u32 ParticleFlag, const MtVector3& Rot, const MtVector3& Dir, f32 Scale) {
    DDON_STUB("cParticleGenerator::calcParticleMatrix")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix cParticleGenerator::calcParticleMatrix(u32 ParticleFlag, const MtVector3& Rot, const MtVector3& Dir, const MtVector3& ModelScale) {
    DDON_STUB("cParticleGenerator::calcParticleMatrix")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix cParticleGenerator::calcModelParticleMatrix(u32 ParticleFlag, const MtVector3& Rot, const MtVector3& Dir, const MtVector3& ModelScale) {
    DDON_STUB("cParticleGenerator::calcModelParticleMatrix")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleParentRotation(cParticle* pParticle) {
    DDON_STUB("cParticleGenerator::calcParticleParentRotation")
    __builtin_unreachable();
}

__attribute__((weak)) void cParticleGenerator::initParticleLineOfs(cLineParticle* pLineParticle, void* pParam, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleLineOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineFixOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX* pLineFixParam) {
    DDON_STUB("cParticleGenerator::initParticleLineFixOfs")
    /* stub */
}

void cParticleGenerator::initParticleLineFixEndOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX_END* pLineFixEndParam, cParticleGenerator::ParticleParam& Param) {
        u32 ofsNum = pLineParticle->getLineOfsNum();
        MtVector3* pOfsArray = reinterpret_cast<MtVector3*>(getParticlePosBuff(pLineParticle));
        MtVector3* pPosArray = &pOfsArray[ofsNum * 2];
        cEffectLineFixEnd* pLineFixEnd = reinterpret_cast<cEffectLineFixEnd*>(getParticlePosBuff(pLineParticle) + sizeof(MtVector3) * 3 * ofsNum);
        pLineFixEnd->mReleaseDist = pLineFixEndParam->ReleaseDist.calcRange(getParticleRandF());
        MtVector3 pos = pLineParticle->getCurPos();
        for (u32 ctr = 0; ctr < ofsNum; ctr++) {
            pOfsArray[ctr] = pOfsArray[ofsNum + ctr] = MtVector3::Zero;
            pPosArray[ctr] = pos;
        }
        // workaround
    memcpy(&pLineFixEnd->mStrip, &Param.mStrip, sizeof(cEffectStrip));
        if (pLineFixEnd->mReleaseDist > 0.0f) {
            pLineFixEnd->mStrip.mRno = cParticle::PTCL_RNO_LINE_FIX_END_CHECK;
        } else {
            pLineFixEnd->mStrip.mRno = cParticle::PTCL_RNO_LINE_FIX_END_NONE;
        }
}

__attribute__((weak)) void cParticleGenerator::initParticleLineChainOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CHAIN* pChainParam) {
    DDON_STUB("cParticleGenerator::initParticleLineChainOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineLengthParam(cLineParticle* pLineParticle, cEffectLineLength* pLineLength, rEffectList::EFL_PARAM_LINE_LENGTH* pLineLengthParam) {
    DDON_STUB("cParticleGenerator::initParticleLineLengthParam")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineZigzagOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_ZIGZAG* pLineZigzagParam) {
    DDON_STUB("cParticleGenerator::initParticleLineZigzagOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineClothChain(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_CHAIN* pClothChainParam) {
    DDON_STUB("cParticleGenerator::initParticleLineClothChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineClothCurve(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam) {
    DDON_STUB("cParticleGenerator::initParticleLineClothCurve")
    /* stub */
}

void cParticleGenerator::initParticleLineClothZigzag(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam) {
    extern MtVector3 calcKeyframeVector3(nEffect::KEYFRAME_INDEX*, u32, const MtFloat3&, u32*) __asm__("_ZN7nEffect19calcKeyframeVector3EPNS_14KEYFRAME_INDEXEjRK8MtFloat3Pj");
    initParticleLineClothCurve(pLineParticle, pClothZigzagParam);
    cClothZigzag* pClothZigzag = reinterpret_cast<cClothZigzag*>(getParticlePosBuff(pLineParticle));
    pClothZigzag->mVertexAmplitude.x = pClothZigzagParam->VertexAmplitudeX.calcRange(getParticleRandF());
    pClothZigzag->mVertexAmplitude.y = pClothZigzagParam->VertexAmplitudeY.calcRange(getParticleRandF());
    pClothZigzag->mVertexAmplitude.z = pClothZigzagParam->VertexAmplitudeZ.calcRange(getParticleRandF());
    pClothZigzag->mVertexRandCtr = mRandCtr;
    pClothZigzag->mVertexUpdateTimer = pClothZigzagParam->VertexUpdateFrame.calcRange(getParticleRand());
    pClothZigzag->mCurveStatus |= 1u;
    MtVector3 modelScale;
    if (pClothZigzagParam->KeyframeModelScaleParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pClothZigzagParam->KeyframeModelScaleParamOffset);
        MtFloat3 rate(getParticleRandF(), getParticleRandF(), getParticleRandF());
        modelScale = calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pLineParticle), rate, nullptr);
        if (pIndex->InitOnlyFlag == 0) {
            pClothZigzag->mModelScaleAdd = MtVector3(rate);
            pLineParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_MODEL_SCALE);
        } else {
            pClothZigzag->mModelScaleAdd.x = pClothZigzagParam->ModelScaleAdd[0].calcRange(getParticleRandF());
            pClothZigzag->mModelScaleAdd.y = pClothZigzagParam->ModelScaleAdd[1].calcRange(getParticleRandF());
            pClothZigzag->mModelScaleAdd.z = pClothZigzagParam->ModelScaleAdd[2].calcRange(getParticleRandF());
        }
    } else {
        modelScale.x = pClothZigzagParam->ModelScale[0].calcRange(getParticleRandF());
        modelScale.y = pClothZigzagParam->ModelScale[1].calcRange(getParticleRandF());
        modelScale.z = pClothZigzagParam->ModelScale[2].calcRange(getParticleRandF());
        pClothZigzag->mModelScaleAdd.x = pClothZigzagParam->ModelScaleAdd[0].calcRange(getParticleRandF());
        pClothZigzag->mModelScaleAdd.y = pClothZigzagParam->ModelScaleAdd[1].calcRange(getParticleRandF());
        pClothZigzag->mModelScaleAdd.z = pClothZigzagParam->ModelScaleAdd[2].calcRange(getParticleRandF());
    }
    pClothZigzag->mModelScale[0] = pClothZigzag->mModelScale[1] = modelScale;
}

bool cParticleGenerator::moveParticleLineOfs(cLineParticle* pLineParticle, void* pParam) {
    unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pLineParticle) + 0x90);
    switch (static_cast<u32>(static_cast<u8>(t1 >> 32))) {
        case rEffectList::LINE_TYPE_FOLLOW:
            moveParticleLineFollowOfs(pLineParticle);
            return true;
        case rEffectList::LINE_TYPE_FIX:
            moveParticleLineFixOfs(pLineParticle, static_cast<rEffectList::EFL_PARAM_LINE_FIX*>(pParam));
            return true;
        case rEffectList::LINE_TYPE_FIX_END: {
            // workaround
            rEffectList::EFL_PARAM_LINE_FIX_END* t2;
            moveParticleLineFixEndOfs(pLineParticle, t2);
            return true;
        }
        case rEffectList::LINE_TYPE_CHAIN:
            moveParticleLineChainOfs(pLineParticle, static_cast<rEffectList::EFL_PARAM_CHAIN*>(pParam));
            return true;
        case rEffectList::LINE_TYPE_LENGTH: {
            if (!moveParticleLineLengthParam(
                    pLineParticle,
                    reinterpret_cast<cEffectLineLength*>(reinterpret_cast<u8*>(pLineParticle) + mParticleSize + (((t1 >> 40) & 0xFFu) * (sizeof(MtVector3) * 2))),
                    static_cast<rEffectList::EFL_PARAM_LINE_LENGTH*>(pParam))) {
                return false;
            }
            // workaround
            rEffectList::EFL_PARAM_LINE_LENGTH* t3;
            calcParticleLineLengthOfs(
                pLineParticle,
                t3,
                ((*reinterpret_cast<volatile unsigned int*>(reinterpret_cast<char*>(mpJoint) + 0x118) & 0x80u) != 0) || (mConstUpdateFlag != 0));
            return true;
        }
        case rEffectList::LINE_TYPE_CLOTH:
            if ((mpOwner->mStatus & uEffect::STATUS_CHAIN_RESET) != 0) {
                pLineParticle->mStatus |= cParticle::PTCL_STATUS_RESET_CLOTH;
            }
            switch (static_cast<u32>(t1 >> 60)) {
                case rEffectList::CLOTH_TYPE_CHAIN:
                    moveParticleLineClothChain(pLineParticle, static_cast<rEffectList::EFL_PARAM_CLOTH_CHAIN*>(pParam));
                    break;
                case rEffectList::CLOTH_TYPE_CURVE:
                    moveParticleLineClothCurve(pLineParticle, static_cast<rEffectList::EFL_PARAM_CLOTH_CURVE*>(pParam));
                    break;
                case rEffectList::CLOTH_TYPE_ZIGZAG:
                    moveParticleLineClothZigzag(pLineParticle, static_cast<rEffectList::EFL_PARAM_CLOTH_ZIGZAG*>(pParam));
                    break;
            }
            return true;
        case rEffectList::LINE_TYPE_ZIGZAG:
            return moveParticleLineZigzagOfs(pLineParticle, static_cast<rEffectList::EFL_PARAM_LINE_ZIGZAG*>(pParam));
        default:
            mpOwner->moveParticleLineCustomOfs(this, pLineParticle);
            return true;
    }
}

void cParticleGenerator::moveParticleLineFollowOfs(cLineParticle* pLineParticle) {
    if (mpOwner->getLoopCtr() == 0) {
        u32 ofsNum = pLineParticle->getLineOfsNum();
        MtVector3* pPosArray = reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(pLineParticle) + mParticleSize) + ofsNum * 2;
        MtVector3 pos = pLineParticle->getCurPos();
        u32 ctr;
        for (ctr = ofsNum - 1; ctr != 0; --ctr) {
            pPosArray[ctr] = pPosArray[ctr - 1];
        }
        pPosArray[0] = pos;
    }
    calcParticleLineFollowOfs(pLineParticle, isConstUpdate());
}

void cParticleGenerator::moveParticleLineFixOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX* pLineFixParam) {
    u32 ofsNum = pLineParticle->getLineOfsNum();
    u32 curDataIndex = pLineParticle->getCurDataIndex();
    cEffectLineFix* pLineFix = reinterpret_cast<cEffectLineFix*>(getParticlePosBuff(pLineParticle) + sizeof(MtVector3) * 2 * ofsNum);
    if ((pLineParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_MODEL_SCALE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pLineFixParam->KeyframeModelScaleParamOffset);
        pLineFix->mModelScale[curDataIndex] = ::nEffect::calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pLineParticle), pLineFix->mModelScaleAdd, nullptr);
    } else {
        pLineFix->mModelScale[curDataIndex] = pLineFix->mModelScale[pLineParticle->getOldDataIndex()] + pLineFix->mModelScaleAdd;
    }
    if ((pLineParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
        moveParticleRot(pLineParticle, pLineFix->mRot[curDataIndex], pLineFix->mRot[pLineParticle->getOldDataIndex()], pLineFix->mRotAdd, pLineFixParam->KeyframeRotParamOffset, pLineFixParam->RotAddCoef);
    }
    calcParticleLineFixOfs(pLineParticle, pLineFixParam, isConstUpdate());
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineFixEndOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX_END* pLineFixEndParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineFixEndOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineChainOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CHAIN* pChainParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineChainOfs")
    /* stub */
}

bool cParticleGenerator::moveParticleLineLengthParam(cLineParticle* pLineParticle, cEffectLineLength* pLineLength, rEffectList::EFL_PARAM_LINE_LENGTH* pLineLengthParam) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    u32 curDataIndex = pLineParticle->getCurDataIndex();
    u32 oldDataIndex = pLineParticle->getOldDataIndex();
    if ((pLineParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_LENGTH) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pLineLengthParam->KeyframeLengthParamOffset);
        pLineLength->mLength[curDataIndex] = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pLineParticle), pLineLength->mLengthAdd);
        if (pLineLength->mLength[curDataIndex] < 0.0f) {
            pLineLength->mLength[curDataIndex] = 0.0f;
        }
    } else if ((pLineParticle->getStatus() & cParticle::PTCL_STATUS_CALC_LENGTH) != 0) {
        pLineLength->mLength[curDataIndex] = pLineLength->mLength[oldDataIndex] + pLineLength->mLengthAdd;
        pLineLength->mLengthAdd *= pLineLengthParam->LengthAddCoef;
        if (pLineLength->mLength[curDataIndex] <= 0.0f) {
            return false;
        }
    }
    if ((pLineParticle->getStatus() & (cParticle::PTCL_STATUS_CALC_ROT | cParticle::PTCL_STATUS_KEYFRAME_ROT)) != 0) {
        moveParticleRot(pLineParticle, pLineLength->mRot[curDataIndex], pLineLength->mRot[pLineParticle->getOldDataIndex()], pLineLength->mRotAdd, pLineLengthParam->KeyframeRotParamOffset, pLineLengthParam->RotAddCoef);
    }
    return true;
}

__attribute__((weak)) bool cParticleGenerator::moveParticleLineZigzagOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_ZIGZAG* pLineZigzagParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineZigzagOfs")
    return {};
}

void cParticleGenerator::moveParticleLineClothChain(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_CHAIN* pClothChainParam) {
    u32 ofsNum = pLineParticle->getLineOfsNum();
    u32 curDataIndex = pLineParticle->mCurDataIndex;
    cClothChain* pClothChain = reinterpret_cast<cClothChain*>(reinterpret_cast<u8*>(pLineParticle) + mParticleSize);
    u32 optionFlag = pClothChainParam->OptionFlag;
    if (pClothChainParam->ClothOptionFlag & rEffectList::CLOTH_OPTION_FLAG_CONST_OFF) {
        if (pClothChain->mConstOffTimer == 0) {
            if (pClothChainParam->ClothOptionFlag & rEffectList::CLOTH_OPTION_FLAG_ORD_CONST_OFF) {
                pClothChain->mStatus &= ~cEffectChain::CHAIN_STATUS_CONSTRAIN_ORD;
            } else if (pClothChainParam->ClothOptionFlag & rEffectList::CLOTH_OPTION_FLAG_REV_CONST_OFF) {
                pClothChain->mStatus &= ~cEffectChain::CHAIN_STATUS_CONSTRAIN_REV;
            }
        } else {
            pClothChain->mConstOffTimer--;
        }
    }
    if (pClothChainParam->ClothOptionFlag & rEffectList::CLOTH_OPTION_FLAG_DIST_CONV) {
        if ((pClothChain->mStatus & cEffectChain::CHAIN_STATUS_CONSTRAIN_ORD) && (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_CONSTRAIN_REV)) {
            f32 dist = (pLineParticle->mPos[pLineParticle->mCurDataIndex] - MtVector3(pClothChain->mSubOfs.transform(mpJoint->mSubWmat))).length() + pClothChain->mLengthAdd;
            f32 divdist = dist / (ofsNum - 1);
            f32 length = pClothChain->mLength[pLineParticle->mOldDataIndex];
            if (__builtin_fabsf(dist - length) < divdist) {
                pClothChain->mLength[curDataIndex] = dist;
            } else {
                pClothChain->mLength[curDataIndex] = length + (dist - length) * pClothChain->mDistConvRate;
            }
        }
    } else if (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_KEYFRAME_LENGTH) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pClothChainParam->KeyframeLengthParamOffset);
        f32 length = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pLineParticle), pClothChain->mLengthAdd);
        pClothChain->mLength[curDataIndex] = 0.0f > length ? 0.0f : length;
    } else if (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_CALC_LENGTH) {
        f32 length = pClothChain->mLength[curDataIndex ^ 1] + pClothChain->mLengthAdd;
        pClothChain->mLengthAdd *= pClothChainParam->LengthAddCoef;
        pClothChain->mLength[curDataIndex] = 0.0f > length ? 0.0f : length;
    }
    if (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_CONSTRAIN_ORD) {
        u32 particleFlag = pLineParticle->mFlag;
        MtVector3 dir = getParticleMoveCommon(pLineParticle)->mCurDir.normalize();
        if ((particleFlag & cParticle::PTCL_FLAG_CALC_DIR) && (optionFlag & rEffectList::CHAIN_OPTION_FLAG_REF_RANGE_DIR)) {
            if (particleFlag & cParticle::PTCL_FLAG_CALC_WORLD_DIR) {
                dir = dir * mpJoint->getScale();
            } else {
                pClothChain->mLocalDir[0] = dir;
                if (optionFlag & rEffectList::CHAIN_OPTION_FLAG_NO_MAT_DIR) {
                    dir = dir * mpJoint->getScale();
                } else {
                    dir = dir.transformNormal(mParticleScaleWmat);
                }
            }
        } else {
            if (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_KEYFRAME_ROT) {
                nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pClothChainParam->KeyframeRotParamOffset);
                MtVector3 rot = ::nEffect::calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pLineParticle), pClothChain->mRotKeyframeRate[0], nullptr);
                dir = uEffect::calcDir(rot, mParticleRotOrder, mParticleRotAxisType);
                pClothChain->mLocalDir[0] = dir;
            } else {
                dir = pClothChain->mLocalDir[0];
            }
            if (optionFlag & rEffectList::CHAIN_OPTION_FLAG_NO_MAT_DIR) {
                dir = dir * mpJoint->getScale();
            } else {
                dir = dir.transformNormal(mParticleScaleWmat);
            }
        }
        pClothChain->mDir[0][curDataIndex] = dir;
    }
    if (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_CONSTRAIN_REV) {
        u32 particleFlag = pLineParticle->mFlag;
        MtVector3 dir = getParticleMoveCommon(pLineParticle)->mCurDir.normalize();
        if ((particleFlag & cParticle::PTCL_FLAG_CALC_DIR) && (optionFlag & rEffectList::CHAIN_OPTION_FLAG_REF_RANGE_BDIR)) {
            if (particleFlag & cParticle::PTCL_FLAG_CALC_WORLD_DIR) {
                dir = dir * mpJoint->getScale();
            } else {
                pClothChain->mLocalDir[1] = dir;
                if (optionFlag & rEffectList::CHAIN_OPTION_FLAG_NO_MAT_BDIR) {
                    dir = dir * mpJoint->getScale();
                } else {
                    dir = dir.transformNormal(mpJoint->mSubWmat);
                }
            }
        } else {
            if (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_KEYFRAME_BLEND_ROT) {
                nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pClothChainParam->KeyframeBlendRotParamOffset);
                MtVector3 rot = ::nEffect::calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pLineParticle), pClothChain->mRotKeyframeRate[1], nullptr);
                dir = uEffect::calcDir(rot, pClothChainParam->BlendRotOrder, pClothChainParam->BlendRotAxisType);
                pClothChain->mLocalDir[1] = dir;
            } else {
                dir = pClothChain->mLocalDir[1];
            }
            if (optionFlag & rEffectList::CHAIN_OPTION_FLAG_NO_MAT_BDIR) {
                dir = dir * mpJoint->getScale();
            } else {
                dir = dir.transformNormal(mpJoint->mSubWmat);
            }
        }
        pClothChain->mDir[1][curDataIndex] = dir;
    }
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineClothCurve(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineClothCurve")
    /* stub */
}

void cParticleGenerator::moveParticleLineClothZigzag(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam) {
    extern MtVector3 calcKeyframeVector3(nEffect::KEYFRAME_INDEX*, u32, const MtFloat3&, u32*) __asm__("_ZN7nEffect19calcKeyframeVector3EPNS_14KEYFRAME_INDEXEjRK8MtFloat3Pj");
    moveParticleLineClothCurve(pLineParticle, pClothZigzagParam);
    cClothZigzag* pClothZigzag = reinterpret_cast<cClothZigzag*>(getParticlePosBuff(pLineParticle));
    if ((pClothZigzagParam->CurveOptionFlag & rEffectList::CLOTH_CURVE_OPTION_FLAG_VAMP_INIT) == 0) {
        if (pClothZigzag->mVertexUpdateTimer == 0) {
            pClothZigzag->mVertexUpdateTimer = pClothZigzagParam->VertexUpdateFrame.calcRange(getParticleRand());
            pClothZigzag->mCurveStatus |= 1u;
        } else {
            pClothZigzag->mVertexUpdateTimer--;
        }
    }
    if ((pLineParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_MODEL_SCALE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeParam(pClothZigzagParam->KeyframeModelScaleParamOffset);
        pClothZigzag->mModelScale[pLineParticle->getCurDataIndex()] = calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pLineParticle), pClothZigzag->mModelScaleAdd, nullptr);
    } else {
        pClothZigzag->mModelScale[pLineParticle->getCurDataIndex()] = pClothZigzag->mModelScale[pLineParticle->getOldDataIndex()] + pClothZigzag->mModelScaleAdd;
    }
}

void cParticleGenerator::calcParticleLineFollowOfs(cLineParticle* pLineParticle, bool UpdateOldFlag) {
    u32 ofsNum = pLineParticle->getLineOfsNum();
    MtVector3* pOfsArray = reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(pLineParticle) + mParticleSize);
    MtVector3* pPosArray = pOfsArray + ofsNum * 2;
    MtVector3 pos = pLineParticle->getCurPos();
    if (pLineParticle->getCurDataIndex() != 0) {
        pOfsArray += ofsNum;
    }
    u32 ctr;
    for (ctr = 0; ctr < ofsNum; ++ctr) {
        pOfsArray[ctr] = pPosArray[ctr] - pos;
    }
    if (UpdateOldFlag) {
        pos = pLineParticle->getOldPos();
        if (pLineParticle->getCurDataIndex() != 0) {
            pOfsArray -= ofsNum;
        } else {
            pOfsArray += ofsNum;
        }
        for (ctr = 0; ctr < ofsNum; ++ctr) {
            pOfsArray[ctr] = pPosArray[ctr] - pos;
        }
    }
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineFixOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX* pLineFixParam, bool UpdateOldFlag) {
    DDON_STUB("cParticleGenerator::calcParticleLineFixOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineLengthOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_LENGTH* pLineLengthParam, bool UpdateOldFlag) {
    DDON_STUB("cParticleGenerator::calcParticleLineLengthOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineZigzagOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_ZIGZAG* pLineZigzagParam, bool UpdateOldFlag) {
    DDON_STUB("cParticleGenerator::calcParticleLineZigzagOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineZigzagOfsAmplitude(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_ZIGZAG* pLineZigzagParam) {
    DDON_STUB("cParticleGenerator::calcParticleLineZigzagOfsAmplitude")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initChain(cEffectChain* pChain, rEffectList::EFL_PARAM_CHAIN* pChainParam, const MtVector3& Pos, const MtVector3& Dir, u32 ParticleFlag) {
    DDON_STUB("cParticleGenerator::initChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveChain(cEffectChain* pChain, rEffectList::EFL_PARAM_CHAIN* pChainParam, const MtVector3& Pos, const MtVector3& Dir, u32 ParticleFlag) {
    DDON_STUB("cParticleGenerator::moveChain")
    /* stub */
}

void cParticleGenerator::setVolumeBlendRate(cParticle* pParticle) {
    if (mVolumeBlendRateRange != 0) {
        pParticle->setVolumeBlendRate(mVolumeBlendRate + getParticleRand() % mVolumeBlendRateRange);
    } else {
        pParticle->setVolumeBlendRate(mVolumeBlendRate);
    }
}

u32 cParticleGenerator::getLODSkipMask(cDraw* pDraw) {
    if (mLODType == 6) {
        return 0;
    }
    return sEffect::getInstance()->getLODSkipMask(mLODType, (MtVector3(pDraw->getViewMat().m[3]) - mpJoint->getWorldPos()).length());
}

__attribute__((weak)) void cParticleGenerator::setTexture(cPrim* pPrim) {
    DDON_STUB("cParticleGenerator::setTexture")
    /* stub */
}

void cParticleGenerator::setBaseMap(cPrim* pPrim) {
    rTexture* t0 = mpResourceInfo->mpTexture[0];
    pPrim->mTexture.flags = nPrim::Texture::RESOURCE_TEXBASE;
    pPrim->mTexture.p_base = t0;
    pPrim->mTexture.p_normal = nullptr;
    pPrim->mTexture.p_mask = nullptr;
    pPrim->mTexture.p_alpha = nullptr;
    pPrim->mCurrentTexHandle = pPrim->mTexHandle.registerTexHandle(pPrim->mTexture);
}

void cParticleGenerator::setVertexPos(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum) {
    f32 inpRate = mTimeInterpolationRate;
    MtVector3* pOldOfsArray = reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(pParticle) + mParticleSize);
    MtVector3* pCurOfsArray = pOldOfsArray;
    if (pParticle->getCurDataIndex() != 0) {
        pCurOfsArray += OfsNum;
    } else {
        pOldOfsArray += OfsNum;
    }
    MtVector3 oldPos = pParticle->getOldPos();
    MtVector3 curPos = pParticle->getCurPos();
    u32 ctr;
    for (ctr = 0; ctr < OfsNum; ++ctr) {
        pVertex[ctr].pos = MtVector3::lerp(oldPos + pOldOfsArray[ctr], curPos + pCurOfsArray[ctr], inpRate);
    }
}

u32 cParticleGenerator::setVertexPosExt(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum) {
    f32 inpRate = mTimeInterpolationRate;
    u32 ofsMax = OfsNum - 1;
    MtVector3* pOldOfsArray = reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(pParticle) + mParticleSize);
    MtVector3* pCurOfsArray = pOldOfsArray;
    if (pParticle->getCurDataIndex() != 0) {
        pCurOfsArray += OfsNum;
    } else {
        pOldOfsArray += OfsNum;
    }
    MtVector3 oldPos = pParticle->getOldPos();
    MtVector3 curPos = pParticle->getCurPos();
    u32 ctr;
    for (ctr = 0; ctr < OfsNum; ++ctr) {
        pVertex[ctr].pos = MtVector3::lerp(oldPos + pOldOfsArray[ctr], curPos + pCurOfsArray[ctr], inpRate);
    }
    cEffectValueU32 line;
    if (!extractLinePos(pVertex, ofsMax, line)) {
        return 0;
    }
    u32 vnum = line.mValue1 - line.mValue0 + 1;
    if (line.mValue0 != 0) {
        for (ctr = 0; ctr < vnum; ++ctr) {
            pVertex[ctr].pos = pVertex[line.mValue0 + ctr].pos;
        }
    }
    return vnum;
}

u32 cParticleGenerator::setVertexPosDiv(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum, u32 DivNum) {
    if (OfsNum < 4) {
        setVertexPos(pParticle, pVertex, OfsNum);
        return OfsNum;
    }
    u32 vertexNum = (OfsNum - 1) * DivNum + OfsNum;
    MtVector3* pBasePos = reinterpret_cast<MtVector3*>(pVertex + vertexNum);
    setVertexPos(pParticle, pBasePos, OfsNum);
    return calcVertexPosDiv(pVertex, pBasePos, OfsNum, DivNum);
}

u32 cParticleGenerator::setVertexPosDivExt(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum, u32 DivNum) {
    if (OfsNum <= 3) {
        return setVertexPosExt(pParticle, pVertex, OfsNum);
    }
    u32 vertexNum = OfsNum + (OfsNum - 1) * DivNum;
    // workaround
    MtVector3* pBasePos = reinterpret_cast<MtVector3*>(&pVertex[vertexNum]);
    u32 extractedNum = setVertexPosExt(pParticle, pBasePos, OfsNum);
    if (extractedNum < 2) {
        return 0;
    }
    switch (extractedNum) {
    case 2:
        pBasePos[3] = pBasePos[1];
        pBasePos[2] = pBasePos[0] + (pBasePos[3] - pBasePos[0]) * (2.0f / 3.0f);
        pBasePos[1] = pBasePos[0] + (pBasePos[3] - pBasePos[0]) * (1.0f / 3.0f);
        extractedNum = 4;
        break;
    case 3: {
        MtVector3 cpos = pBasePos[1];
        pBasePos[3] = pBasePos[2];
        pBasePos[2] = pBasePos[3] + (cpos - pBasePos[3]) * (2.0f / 3.0f);
        pBasePos[1] = pBasePos[0] + (cpos - pBasePos[0]) * (2.0f / 3.0f);
        extractedNum = 4;
        break;
    }
    }
    return calcVertexPosDiv(pVertex, pBasePos, extractedNum, DivNum);
}

void cParticleGenerator::setVertexPos(cParticle* pParticle, MtVector3* pPos, u32 OfsNum) {
    f32 inpRate = mTimeInterpolationRate;
    MtVector3* pOldOfsArray = reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(pParticle) + mParticleSize);
    MtVector3* pCurOfsArray = pOldOfsArray;
    if (pParticle->getCurDataIndex() != 0) {
        pCurOfsArray += OfsNum;
    } else {
        pOldOfsArray += OfsNum;
    }
    MtVector3 oldPos = pParticle->getOldPos();
    MtVector3 curPos = pParticle->getCurPos();
    u32 ctr;
    for (ctr = 0; ctr < OfsNum; ++ctr) {
        pPos[ctr] = MtVector3::lerp(oldPos + pOldOfsArray[ctr], curPos + pCurOfsArray[ctr], inpRate);
    }
}

u32 cParticleGenerator::setVertexPosExt(cParticle* pParticle, MtVector3* pPos, u32 OfsNum) {
    f32 inpRate = mTimeInterpolationRate;
    u32 ofsMax = OfsNum - 1;
    MtVector3* pOldOfsArray = reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(pParticle) + mParticleSize);
    MtVector3* pCurOfsArray = pOldOfsArray;
    if (pParticle->getCurDataIndex() != 0) {
        pCurOfsArray += OfsNum;
    } else {
        pOldOfsArray += OfsNum;
    }
    MtVector3 oldPos = pParticle->getOldPos();
    MtVector3 curPos = pParticle->getCurPos();
    u32 ctr;
    for (ctr = 0; ctr < OfsNum; ++ctr) {
        pPos[ctr] = MtVector3::lerp(oldPos + pOldOfsArray[ctr], curPos + pCurOfsArray[ctr], inpRate);
    }
    cEffectValueU32 line;
    if (!extractLinePos(pPos, ofsMax, line)) {
        return 0;
    }
    u32 vnum = line.mValue1 - line.mValue0 + 1;
    if (line.mValue0 != 0) {
        for (ctr = 0; ctr < vnum; ++ctr) {
            pPos[ctr] = pPos[line.mValue0 + ctr];
        }
    }
    return vnum;
}

void cParticleGenerator::setVertexClothPos(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum) {
    MtVector3* pPosArray = mpClothVertex[pParticle->getParticleNo()].getPosArray();
    u32 ctr;
    for (ctr = 0; ctr < OfsNum; ++ctr) {
        pVertex[ctr].pos = MtFloat3(pPosArray[ctr]);
    }
}

u32 cParticleGenerator::setVertexClothPosDiv(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum, u32 DivNum) {
    return calcVertexPosDiv(pVertex, mpClothVertex[pParticle->mParticleNo].mPos, OfsNum, DivNum);
}

void cParticleGenerator::setVertexPos(cParticle* pParticle, sGpuParticle::Particle* pVertex, u32 OfsNum) {
    f32 inpRate = mTimeInterpolationRate;
    MtVector3* pOldOfsArray = reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(pParticle) + mParticleSize);
    MtVector3* pCurOfsArray = pOldOfsArray;
    if (pParticle->getCurDataIndex() != 0) {
        pCurOfsArray += OfsNum;
    } else {
        pOldOfsArray += OfsNum;
    }
    MtVector3 oldPos = pParticle->getOldPos();
    MtVector3 curPos = pParticle->getCurPos();
    u32 ctr;
    for (ctr = 0; ctr < OfsNum; ++ctr) {
        pVertex[ctr].pos = MtVector3::lerp(oldPos + pOldOfsArray[ctr], curPos + pCurOfsArray[ctr], inpRate);
    }
}

u32 cParticleGenerator::setVertexPosExt(cParticle* pParticle, sGpuParticle::Particle* pVertex, u32 OfsNum) {
    f32 inpRate = mTimeInterpolationRate;
    u32 ofsMax = OfsNum - 1;
    MtVector3* pOldOfsArray = reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(pParticle) + mParticleSize);
    MtVector3* pCurOfsArray = pOldOfsArray;
    if (pParticle->getCurDataIndex() != 0) {
        pCurOfsArray += OfsNum;
    } else {
        pOldOfsArray += OfsNum;
    }
    MtVector3 oldPos = pParticle->getOldPos();
    MtVector3 curPos = pParticle->getCurPos();
    u32 ctr;
    for (ctr = 0; ctr < OfsNum; ++ctr) {
        pVertex[ctr].pos = MtVector3::lerp(oldPos + pOldOfsArray[ctr], curPos + pCurOfsArray[ctr], inpRate);
    }
    cEffectValueU32 line;
    if (!extractLinePos(pVertex, ofsMax, line)) {
        return 0;
    }
    u32 vnum = line.mValue1 - line.mValue0 + 1;
    if (line.mValue0 != 0) {
        for (ctr = 0; ctr < vnum; ++ctr) {
            pVertex[ctr].pos = pVertex[line.mValue0 + ctr].pos;
        }
    }
    return vnum;
}

u32 cParticleGenerator::setVertexPosDiv(cParticle* pParticle, sGpuParticle::Particle* pVertex, u32 OfsNum, u32 DivNum) {
    if (OfsNum < 4) {
        setVertexPos(pParticle, pVertex, OfsNum);
        return OfsNum;
    }
    u32 vertexNum = (OfsNum - 1) * DivNum + OfsNum;
    MtVector3* pBasePos = reinterpret_cast<MtVector3*>(pVertex + vertexNum);
    setVertexPos(pParticle, pBasePos, OfsNum);
    return calcVertexPosDiv(pVertex, pBasePos, OfsNum, DivNum);
}

__attribute__((weak)) u32 cParticleGenerator::setVertexPosDivExt(cParticle* pParticle, sGpuParticle::Particle* pVertex, u32 OfsNum, u32 DivNum) {
    DDON_STUB("cParticleGenerator::setVertexPosDivExt")
    return {};
}

u32 cParticleGenerator::calcVertexPosDiv(nPrim::Vertex* pVertex, MtVector3* pBasePos, u32 OfsNum, u32 DivNum) {
    u32 primNum = OfsNum - 1;
    u32 vertexNum = primNum * DivNum + OfsNum;
    u32 divNum = DivNum + 1;
    f32 divCoef = 1.0f / divNum;
    MtSpline spline;
    MtVector3 tempPos;
    u32 vertexCtr = 0;
    u32 primCtr;
    for (primCtr = 0; primCtr < primNum; ++primCtr) {
        if (primCtr == 0) {
            tempPos = pBasePos[primCtr] + (pBasePos[primCtr] - pBasePos[primCtr + 1]);
            spline.setVector3(tempPos, pBasePos[primCtr], pBasePos[primCtr + 1], pBasePos[primCtr + 2]);
        } else if (primCtr == OfsNum - 2) {
            tempPos = pBasePos[primCtr + 1] + (pBasePos[primCtr] - pBasePos[primCtr + 1]);
            spline.setVector3(pBasePos[primCtr - 1], pBasePos[primCtr], pBasePos[primCtr + 1], tempPos);
        } else {
            spline.setVector3(&pBasePos[primCtr - 1]);
        }
        pVertex[vertexCtr].pos = MtFloat3(pBasePos[primCtr]);
        ++vertexCtr;
        f32 ratio = 0.333333343f;
        u32 divCtr;
        for (divCtr = 1; divCtr < divNum; ++divCtr) {
            ratio += divCoef * 0.333333343f;
            pVertex[vertexCtr].pos = spline.calcVector3(ratio);
            ++vertexCtr;
        }
    }
    pVertex[vertexNum - 1].pos = MtFloat3(pBasePos[primNum]);
    return vertexNum;
}

u32 cParticleGenerator::calcVertexPosDiv(sGpuParticle::Particle* pVertex, MtVector3* pBasePos, u32 OfsNum, u32 DivNum) {
    u32 primNum = OfsNum - 1;
    u32 vertexNum = primNum * DivNum + OfsNum;
    u32 divNum = DivNum + 1;
    f32 divCoef = 1.0f / divNum;
    MtSpline spline;
    MtVector3 tempPos;
    u32 vertexCtr = 0;
    u32 primCtr;
    for (primCtr = 0; primCtr < primNum; ++primCtr) {
        if (primCtr == 0) {
            tempPos = pBasePos[primCtr] + (pBasePos[primCtr] - pBasePos[primCtr + 1]);
            spline.setVector3(tempPos, pBasePos[primCtr], pBasePos[primCtr + 1], pBasePos[primCtr + 2]);
        } else if (primCtr == OfsNum - 2) {
            tempPos = pBasePos[primCtr + 1] + (pBasePos[primCtr] - pBasePos[primCtr + 1]);
            spline.setVector3(pBasePos[primCtr - 1], pBasePos[primCtr], pBasePos[primCtr + 1], tempPos);
        } else {
            spline.setVector3(&pBasePos[primCtr - 1]);
        }
        pVertex[vertexCtr].pos = MtFloat3(pBasePos[primCtr]);
        ++vertexCtr;
        f32 ratio = 0.333333343f;
        u32 divCtr;
        for (divCtr = 1; divCtr < divNum; ++divCtr) {
            ratio += divCoef * 0.333333343f;
            pVertex[vertexCtr].pos = spline.calcVector3(ratio);
            ++vertexCtr;
        }
    }
    pVertex[vertexNum - 1].pos = MtFloat3(pBasePos[primNum]);
    return vertexNum;
}

bool cParticleGenerator::extractLinePos(nPrim::Vertex* pVertex, u32 Max, cEffectValueU32& Line) {
    f32 distSq = mParticleScale * (mParticleScale * 0.1f);
    u32 topNo = 0;
    u32 botNo = 0;
    for (; topNo < Max; ++topNo) {
        if ((MtVector3(pVertex[topNo].pos) - MtVector3(pVertex[topNo + 1].pos)).lengthSq() > distSq) {
            for (botNo = topNo + 1; botNo < Max; ++botNo) {
                if ((MtVector3(pVertex[botNo].pos) - MtVector3(pVertex[botNo + 1].pos)).lengthSq() <= distSq) {
                    break;
                }
            }
            if (topNo < botNo) {
                Line.mValue0 = topNo;
                Line.mValue1 = botNo;
                return true;
            }
            break;
        }
    }
    Line.mValue0 = topNo;
    Line.mValue1 = botNo;
    return false;
}

bool cParticleGenerator::extractLinePos(MtVector3* pPos, u32 Max, cEffectValueU32& Line) {
    f32 distSq = mParticleScale * (mParticleScale * 0.1f);
    u32 topNo = 0;
    u32 botNo = 0;
    for (; topNo < Max; ++topNo) {
        if ((pPos[topNo] - pPos[topNo + 1]).lengthSq() > distSq) {
            for (botNo = topNo + 1; botNo < Max; ++botNo) {
                if ((pPos[botNo] - pPos[botNo + 1]).lengthSq() <= distSq) {
                    break;
                }
            }
            if (topNo < botNo) {
                Line.mValue0 = topNo;
                Line.mValue1 = botNo;
                return true;
            }
            break;
        }
    }
    Line.mValue0 = topNo;
    Line.mValue1 = botNo;
    return false;
}

void cParticleGenerator::setSetFrame() {
    if (mpGeneratorParam->SetFrameDist == 0.0f) {
        mSetTimer = mpGeneratorParam->SetFrame.calcRange(getRand());
    } else {
        s32 frame = static_cast<s32>(mpGeneratorParam->SetFrame.s + mSetFrameOfs);
        if (frame < mpGeneratorParam->SetFrame.s) {
            mSetTimer = mpGeneratorParam->SetFrame.s;
        } else if (frame > mpGeneratorParam->SetFrame.s + mpGeneratorParam->SetFrame.r) {
            mSetTimer = mpGeneratorParam->SetFrame.s + mpGeneratorParam->SetFrame.r;
        } else {
            mSetTimer = frame;
            mSetFrameOfs += mpGeneratorParam->SetFrameDist;
        }
    }
}

bool cParticleGenerator::setIntervalFrame() {
    if (mpGeneratorParam->IntervalFrameDist == 0.0f) {
        mSetTimer = mpGeneratorParam->IntervalFrame.calcRange(getRand());
    } else {
        s32 frame = static_cast<s32>(mpGeneratorParam->IntervalFrame.s + mIntervalFrameOfs);
        if (frame < mpGeneratorParam->IntervalFrame.s) {
            mSetTimer = mpGeneratorParam->IntervalFrame.s;
        } else if (frame > mpGeneratorParam->IntervalFrame.s + mpGeneratorParam->IntervalFrame.r) {
            mSetTimer = mpGeneratorParam->IntervalFrame.s + mpGeneratorParam->IntervalFrame.r;
        } else {
            mSetTimer = frame;
            mIntervalFrameOfs += mpGeneratorParam->IntervalFrameDist;
        }
    }
    return mSetTimer != 0;
}

u32 cParticleGenerator::correctSetNum(u32 SetNum) {
    // Approximate from the ELF
    if (mParticleVolume == 1) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480);
        if (mDecreaseWaitTimer == 0) {
            if (SetNum <= 1u) {
                if (SetNum != 0) {
                    mDecreaseWaitTimer = 1;
                    return SetNum;
                } else {
                    return 0;
                }
            } else {
                if (mDecreaseModNum != 0) {
                    mDecreaseModNum = 0;
                    return mDecreaseModNum + (SetNum >> 1);
                } else {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = ((SetNum & 1u) * 0x10000u) | (t0 & 0xFF00FFFFu);
                    return SetNum >> 1;
                }
            }
        } else {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = (t0 & 0xFFFF00FFu) | static_cast<unsigned short>(((t0 >> 8) * 256u) + 0xFF00u);
            return 0;
        }
    } else {
        if (mParticleVolume == 0) {
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480);
            if (mDecreaseWaitTimer != 0) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = (t1 & 0xFFFF00FFu) | static_cast<unsigned short>(((t1 >> 8) * 256u) + 0xFF00u);
                return 0;
            } else {
                if (SetNum <= 3u) {
                    if (SetNum != 0) {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = (t1 & 0xFFFF00FFu) | static_cast<unsigned short>((SetNum * 0xFF00u) + 768u);
                        return 1;
                    } else {
                        return 0;
                    }
                } else {
                    if (mDecreaseModNum != 0) {
                        mDecreaseModNum = 0;
                        return mDecreaseModNum + (SetNum >> 2);
                    } else {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = ((SetNum & 3u) * 0x10000u) | (t1 & 0xFF00FFFFu);
                        return SetNum >> 2;
                    }
                }
            }
        } else {
            return SetNum;
        }
    }
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleOfs(u32 SetNo, u32 RangeType, u32 RangeDivideNum, MtRangeF* pRange, uEffect* pChild) {
    DDON_STUB("cParticleGenerator::calcParticleOfs")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleOfsKeyframe(u32 SetNo, uEffect* pChild) {
    DDON_STUB("cParticleGenerator::calcParticleOfsKeyframe")
    __builtin_unreachable();
}

MtVector3 cParticleGenerator::calcParticleDir(const MtVector3& Ofs) {
    if (mRangeDirType != 3) {
        if (mRangeDirType == 2) {
            if (1.1920929e-7f > __builtin_sqrtf(((Ofs.x * Ofs.x) + (Ofs.y * Ofs.y)) + (Ofs.z * Ofs.z))) {
                return MtVector3(-Ofs.x, -Ofs.y, -Ofs.z);
            } else {
                return MtVector3(-(Ofs.x * (1.0f / __builtin_sqrtf(((Ofs.x * Ofs.x) + (Ofs.y * Ofs.y)) + (Ofs.z * Ofs.z)))), -(Ofs.y * (1.0f / __builtin_sqrtf(((Ofs.x * Ofs.x) + (Ofs.y * Ofs.y)) + (Ofs.z * Ofs.z)))), -(Ofs.z * (1.0f / __builtin_sqrtf(((Ofs.x * Ofs.x) + (Ofs.y * Ofs.y)) + (Ofs.z * Ofs.z)))));
            }
        } else {
            if (mRangeDirType == 1) {
                if (1.1920929e-7f > __builtin_sqrtf(((Ofs.x * Ofs.x) + (Ofs.y * Ofs.y)) + (Ofs.z * Ofs.z))) {
                    return MtVector3(Ofs.x, Ofs.y, Ofs.z);
                } else {
                    return MtVector3(Ofs.x * (1.0f / __builtin_sqrtf(((Ofs.x * Ofs.x) + (Ofs.y * Ofs.y)) + (Ofs.z * Ofs.z))), Ofs.y * (1.0f / __builtin_sqrtf(((Ofs.x * Ofs.x) + (Ofs.y * Ofs.y)) + (Ofs.z * Ofs.z))), Ofs.z * (1.0f / __builtin_sqrtf(((Ofs.x * Ofs.x) + (Ofs.y * Ofs.y)) + (Ofs.z * Ofs.z))));
                }
            } else {
                return MtVector3::AxisZ;
            }
        }
    } else {
        return mpOwner->mDir;
    }
}

bool cParticleGenerator::initRangeStripOfs(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir, u32 SetNo) {
    switch (mpGeneratorParam->RangeStripType) {
        case 0:
        {
            return initRangeStripOfsVertex(Strip, Ofs, Dir, SetNo);
        }
        case 1:
        {
            initRangeStripOfsPathCommon(Strip, SetNo);
            return calcRangeStripOfsPathLinear(Strip, Ofs, Dir);
        }
        case 2:
        {
            initRangeStripOfsPathCommon(Strip, SetNo);
            return calcRangeStripOfsPathHermite(Strip, Ofs, Dir);
        }
        case 3:
        {
            initRangeStripOfsPathCommon(Strip, SetNo);
            return calcRangeStripOfsPathSpline(Strip, Ofs, Dir);
        }
        case 4:
        {
            return initRangeStripOfsModel(Strip, Ofs, Dir, SetNo);
        }
        default:
        {
            return false;
        }
    }
}

bool cParticleGenerator::initRangeStripOfsVertex(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir, u32 SetNo) {
    rEffectStrip* pRangeStrip = mpResourceInfo->getRangeStrip();
    u32 partsNo = mpGeneratorParam->RangeStripPartsNo;
    u32 vertexNum = pRangeStrip->getPartsParam(partsNo)->VertexNum;
    u32 vertexNo;
    if ((mpGeneratorParam->RangeStripFlag & rEffectStrip::STRIP_FLAG_ALL_PARTS) != 0) {
        partsNo = getRand() % pRangeStrip->getPartsNum();
        vertexNum = pRangeStrip->getPartsParam(partsNo)->VertexNum;
    }
    if ((mpGeneratorParam->RangeStripFlag & rEffectStrip::STRIP_FLAG_ORDER) != 0) {
        vertexNo = SetNo % vertexNum;
    } else if ((mpGeneratorParam->RangeStripFlag & rEffectStrip::STRIP_FLAG_REVERSE) != 0) {
        vertexNo = vertexNum - SetNo % vertexNum - 1;
    } else {
        vertexNo = getRand() % vertexNum;
    }
    Strip.mPartsNo = partsNo;
    Strip.mVertexNo = vertexNo;
    Strip.mVertexNum = vertexNum;
    Strip.mSkiningFlag = (mpGeneratorParam->RangeStripFlag & rEffectStrip::STRIP_FLAG_SKINING) != 0 && mpOwner->isParentModel();
    return calcRangeStripOfsVertex(Strip, Ofs, Dir);
}

bool cParticleGenerator::initRangeStripOfsModel(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir, u32 SetNo) {
    rEffectStrip* pRangeStrip = mpResourceInfo->getRangeStrip();
    u32 rangeStripFlag = mpGeneratorParam->RangeStripFlag;
    u32 partsNo = mpGeneratorParam->RangeStripPartsNo;
    u32 indexNum = pRangeStrip->getPartsParam(partsNo)->IndexNum;
    u32 indexNo;
    f32 rate0;
    f32 rate1;
    if ((rangeStripFlag & rEffectStrip::STRIP_FLAG_ALL_PARTS) != 0) {
        partsNo = getRand() % pRangeStrip->getPartsNum();
        indexNum = pRangeStrip->getPartsParam(partsNo)->IndexNum;
        if (indexNum == 0) {
            partsNo = mpGeneratorParam->RangeStripPartsNo;
            indexNum = pRangeStrip->getPartsParam(partsNo)->IndexNum;
        }
    }
    if ((rangeStripFlag & rEffectStrip::STRIP_FLAG_ORDER) != 0) {
        indexNo = SetNo % indexNum;
    } else if ((rangeStripFlag & rEffectStrip::STRIP_FLAG_REVERSE) != 0) {
        indexNo = indexNum - SetNo % indexNum - 1;
    } else {
        indexNo = getRand() % indexNum;
    }
    if ((rangeStripFlag & rEffectStrip::STRIP_FLAG_CENTER_FIX) != 0) {
        rate0 = 0.333333343f;
        rate1 = 0.333333343f;
    } else {
        rate0 = getRandF();
        rate1 = (1.0f - rate0) * getRandF();
    }
    Strip.mPartsNo = partsNo;
    Strip.mVertexNo = indexNo;
    Strip.mVertexNum = indexNum;
    Strip.mBlendRate0 = rate0;
    Strip.mBlendRate1 = rate1;
    Strip.mSkiningFlag = (mpGeneratorParam->RangeStripFlag & rEffectStrip::STRIP_FLAG_SKINING) != 0 && mpOwner->isParentModel();
    return calcRangeStripOfsModel(Strip, Ofs, Dir);
}

__attribute__((weak)) void cParticleGenerator::initRangeStripOfsPathCommon(cEffectStrip& Strip, u32 SetNo) {
    DDON_STUB("cParticleGenerator::initRangeStripOfsPathCommon")
    /* stub */
}

bool cParticleGenerator::calcRangeStripOfs(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    switch (mpGeneratorParam->RangeStripType) {
        case 0:
        {
            if ((Strip.mSkiningFlag & 1u) != 0) {
                if (mpOwner->mpParent != nullptr) {
                    return mpResourceInfo->mpRangeStrip->calcVertex(Strip.mPartsNo, Strip.mVertexNo, &Ofs, &Dir, Strip.mOfs, static_cast<uModel*>(mpOwner->mpParent), mStripParentNo, mRangeScale);
                } else {
                    mpResourceInfo->mpRangeStrip->getVertex(Strip.mPartsNo, Strip.mVertexNo, &Ofs, &Dir, mRangeScale);
                    Ofs.x = Strip.mOfs.x + Ofs.x;
                    Ofs.y = Strip.mOfs.y + Ofs.y;
                    Ofs.z = Strip.mOfs.z + Ofs.z;
                    return false;
                }
            } else {
                mpResourceInfo->mpRangeStrip->getVertex(Strip.mPartsNo, Strip.mVertexNo, &Ofs, &Dir, mRangeScale);
                Ofs.x = Strip.mOfs.x + Ofs.x;
                Ofs.y = Strip.mOfs.y + Ofs.y;
                Ofs.z = Strip.mOfs.z + Ofs.z;
                return false;
            }
            break;
        }
        case 1:
        {
            return calcRangeStripOfsPathLinear(Strip, Ofs, Dir);
        }
        case 2:
        {
            return calcRangeStripOfsPathHermite(Strip, Ofs, Dir);
        }
        case 3:
        {
            return calcRangeStripOfsPathSpline(Strip, Ofs, Dir);
        }
        case 4:
        {
            return calcRangeStripOfsModel(Strip, Ofs, Dir);
        }
        default:
        {
            return false;
        }
    }
}

bool cParticleGenerator::calcRangeStripOfsPathLinear(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    rEffectStrip* pRangeStrip = mpResourceInfo->getRangeStrip();
    u32 vertexNo1 = (Strip.mVertexNo + 1) % Strip.mVertexNum;
    if (Strip.mSkiningFlag && mpOwner->getParent() != nullptr) {
        return pRangeStrip->calcPathLinearVertex(Strip.mPartsNo, Strip.mVertexNo, vertexNo1, Strip.mBlendRate0, &Ofs, &Dir, Strip.mOfs, static_cast<uModel*>(mpOwner->getParent()), mStripParentNo, mRangeScale);
    }
    pRangeStrip->getPathLinearVertex(Strip.mPartsNo, Strip.mVertexNo, vertexNo1, Strip.mBlendRate0, &Ofs, &Dir, mRangeScale);
    Ofs += Strip.mOfs;
    return false;
}

bool cParticleGenerator::calcRangeStripOfsPathHermite(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    rEffectStrip* pRangeStrip = mpResourceInfo->getRangeStrip();
    u32 vertexNo1 = (Strip.mVertexNo + 1) % Strip.mVertexNum;
    u32 vertexNo2 = (Strip.mVertexNo + 2) % Strip.mVertexNum;
    if (Strip.mPathLoopFlag || vertexNo1 < vertexNo2) {
        if (Strip.mSkiningFlag && mpOwner->getParent() != nullptr) {
            return pRangeStrip->calcPathHermiteVertex(Strip.mPartsNo, Strip.mVertexNo, vertexNo1, vertexNo2, Strip.mBlendRate0, &Ofs, &Dir, Strip.mOfs, static_cast<uModel*>(mpOwner->getParent()), mStripParentNo, mRangeScale);
        }
        pRangeStrip->getPathHermiteVertex(Strip.mPartsNo, Strip.mVertexNo, vertexNo1, vertexNo2, Strip.mBlendRate0, &Ofs, &Dir, mRangeScale);
    } else {
        if (Strip.mSkiningFlag && mpOwner->getParent() != nullptr) {
            return pRangeStrip->calcPathLinearVertex(Strip.mPartsNo, Strip.mVertexNo, vertexNo1, Strip.mBlendRate0, &Ofs, &Dir, Strip.mOfs, static_cast<uModel*>(mpOwner->getParent()), mStripParentNo, mRangeScale);
        }
        pRangeStrip->getPathLinearVertex(Strip.mPartsNo, Strip.mVertexNo, vertexNo1, Strip.mBlendRate0, &Ofs, &Dir, mRangeScale);
    }
    Ofs += Strip.mOfs;
    return false;
}

bool cParticleGenerator::calcRangeStripOfsPathSpline(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    rEffectStrip* pRangeStrip = mpResourceInfo->getRangeStrip();
    u32 vertexNo0, vertexNo1, vertexNo2, vertexNo3, node;
    if (Strip.mPathLoopFlag) {
        if (Strip.mVertexNo == 0) {
            vertexNo0 = Strip.mVertexNum - 1;
            vertexNo1 = 0;
            vertexNo2 = 1;
            vertexNo3 = 2;
        } else if (Strip.mVertexNo == Strip.mVertexNum - 2) {
            vertexNo0 = Strip.mVertexNum - 3;
            vertexNo1 = Strip.mVertexNo;
            vertexNo2 = Strip.mVertexNum - 1;
            vertexNo3 = 0;
        } else if (Strip.mVertexNo == Strip.mVertexNum - 1) {
            vertexNo0 = Strip.mVertexNum - 2;
            vertexNo1 = Strip.mVertexNo;
            vertexNo2 = 0;
            vertexNo3 = 1;
        } else {
            vertexNo0 = Strip.mVertexNo - 1;
            vertexNo1 = Strip.mVertexNo;
            vertexNo2 = Strip.mVertexNo + 1;
            vertexNo3 = Strip.mVertexNo + 2;
        }
        node = 1;
    } else {
        u32 lineNum = Strip.mVertexNum - 1;
        if (Strip.mVertexNo == 0) {
            node = 0;
        } else if (Strip.mVertexNo == lineNum - 1) {
            node = 2;
        } else {
            node = 1;
        }
        vertexNo0 = Strip.mVertexNo - node;
        vertexNo1 = vertexNo0 + 1;
        vertexNo2 = vertexNo0 + 2;
        vertexNo3 = vertexNo0 + 3;
    }
    if (Strip.mSkiningFlag && mpOwner->getParent() != nullptr) {
        return pRangeStrip->calcPathSplineVertex(Strip.mPartsNo, vertexNo0, vertexNo1, vertexNo2, vertexNo3, node, Strip.mBlendRate0, &Ofs, &Dir, Strip.mOfs, static_cast<uModel*>(mpOwner->getParent()), mStripParentNo, mRangeScale);
    }
    pRangeStrip->getPathSplineVertex(Strip.mPartsNo, vertexNo0, vertexNo1, vertexNo2, vertexNo3, node, Strip.mBlendRate0, &Ofs, &Dir, mRangeScale);
    Ofs += Strip.mOfs;
    return false;
}

bool cParticleGenerator::calcRangeStripOfsModel(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    if ((Strip.mSkiningFlag & 1u) != 0) {
        if (mpOwner->mpParent != nullptr) {
            return mpResourceInfo->mpRangeStrip->calcModelVertex(Strip.mPartsNo, Strip.mVertexNo, Strip.mBlendRate0, Strip.mBlendRate1, 1.0f - (Strip.mBlendRate0 + Strip.mBlendRate1), &Ofs, &Dir, Strip.mOfs, static_cast<uModel*>(mpOwner->mpParent), mStripParentNo, mRangeScale);
        }
    }
    mpResourceInfo->mpRangeStrip->getModelVertex(Strip.mPartsNo, Strip.mVertexNo, Strip.mBlendRate0, Strip.mBlendRate1, 1.0f - (Strip.mBlendRate0 + Strip.mBlendRate1), &Ofs, &Dir, mRangeScale);
    Ofs.x = Strip.mOfs.x + Ofs.x;
    Ofs.y = Strip.mOfs.y + Ofs.y;
    Ofs.z = Strip.mOfs.z + Ofs.z;
    return false;
}

MtVector3 cParticleGenerator::calcMoveDir(const MtVector3& Rot, const MtVector3& Dir, u32 ParticleFlag) {
    MtVector3 rot = Rot;
    if (mParticleStatus & cParticle::PTCL_STATUS_SYMMETRY) {
        switch (mMoveRotAxisType) {
            case 0:
            case 1:
                rot.x = -rot.x;
                rot.y = 3.14159274f - rot.y;
                break;
            case 2:
            case 3:
                rot.y = -rot.y;
                rot.z = -rot.z;
                break;
            case 4:
            case 5:
            case 6:
                rot.y = -rot.y;
                break;
        }
    }
    MtVector3 dir = uEffect::calcDir(rot, mMoveRotOrder, mMoveRotAxisType);
    if (ParticleFlag & cParticle::PTCL_FLAG_MOVE_ROT_LOCAL) {
        if (ParticleFlag & cParticle::PTCL_FLAG_CALC_DIR) {
            f32 blendRate = mpGeneratorParam->RangeDirBlendRate.calcRange(getRandF());
            if (ParticleFlag & cParticle::PTCL_FLAG_CALC_WORLD_DIR) {
                dir *= mpJoint->getScale();
                dir = dir * (1.0f - blendRate) + Dir * mpJoint->getScale() * blendRate;
            } else {
                dir = dir * (1.0f - blendRate) + Dir * blendRate;
                dir = dir.normalize() * mpJoint->getScale();
            }
        } else {
            dir *= mpJoint->getScale();
        }
    } else {
        if (ParticleFlag & cParticle::PTCL_FLAG_CALC_DIR) {
            f32 blendRate = mpGeneratorParam->RangeDirBlendRate.calcRange(getRandF());
            if (ParticleFlag & cParticle::PTCL_FLAG_CALC_WORLD_DIR) {
                dir *= mpJoint->getScale();
                dir = dir.transformNormal(mpJoint->mWmat);
                dir = dir * (1.0f - blendRate) + Dir * mpJoint->getScale() * blendRate;
            } else {
                dir = dir * (1.0f - blendRate) + Dir * blendRate;
                dir = dir.normalize() * mpJoint->getScale();
                dir = dir.transformNormal(mpJoint->mWmat);
            }
        } else {
            dir *= mpJoint->getScale();
            dir = dir.transformNormal(mpJoint->mWmat);
        }
    }
    return dir;
}

__attribute__((weak)) u32 cParticleGenerator::moveParticlePosEasyCollision(cParticleMoveCommon* pParticleMove, const MtVector3& OldPos, const MtVector3& OldSpeedVec, MtVector3& Pos, MtVector3& SpeedVec) {
    DDON_STUB("cParticleGenerator::moveParticlePosEasyCollision")
    return {};
}

u32 cParticleGenerator::moveParticlePosCollisionBounce(cParticleMoveCommon* pParticleMove, const MtVector3& HitPos, const MtVector3& HitDir, const MtVector3& OldSpeedVec, f32 Radius, bool CorrectSphereFlag, MtVector3& Pos, MtVector3& SpeedVec) {
    f32 j0;
    f32 j1;
    f32 j2;
    const f32 t0 = OldSpeedVec.x;
    const f32 t1 = OldSpeedVec.y;
    if (__builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (OldSpeedVec.z * OldSpeedVec.z)) >= 1.1920929e-7f) {
        j0 = t1 * (1.0f / __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (OldSpeedVec.z * OldSpeedVec.z)));
        j1 = t0 * (1.0f / __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (OldSpeedVec.z * OldSpeedVec.z)));
        j2 = OldSpeedVec.z * (1.0f / __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (OldSpeedVec.z * OldSpeedVec.z)));
    } else {
        j0 = t1;
        j1 = t0;
        j2 = OldSpeedVec.z;
    }
    f32 t2 = pParticleMove->mBounceRate;
    const f32 t3 = HitDir.x;
    const f32 t4 = HitDir.y;
    SpeedVec.x = (j1 - (t3 * ((((t3 * j1) + (t4 * j0)) + (HitDir.z * j2)) + (((t3 * j1) + (t4 * j0)) + (HitDir.z * j2))))) * (t2 * __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (OldSpeedVec.z * OldSpeedVec.z)));
    SpeedVec.y = (j0 - (t4 * ((((t3 * j1) + (t4 * j0)) + (HitDir.z * j2)) + (((t3 * j1) + (t4 * j0)) + (HitDir.z * j2))))) * (t2 * __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (OldSpeedVec.z * OldSpeedVec.z)));
    SpeedVec.z = (j2 - (HitDir.z * ((((t3 * j1) + (t4 * j0)) + (HitDir.z * j2)) + (((t3 * j1) + (t4 * j0)) + (HitDir.z * j2))))) * (t2 * __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (OldSpeedVec.z * OldSpeedVec.z)));
    SpeedVec.pad_ = 0.0f;
    if (CorrectSphereFlag) {
        const f32 t5 = HitDir.y;
        const f32 t6 = HitDir.z;
        Pos.x = Pos.x + (HitDir.x * (0.5f * Radius));
        Pos.y = Pos.y + (t5 * (0.5f * Radius));
        Pos.z = Pos.z + (t6 * (0.5f * Radius));
    } else {
        const f32 t7 = HitDir.y;
        const f32 t8 = HitDir.z;
        const f32 t9 = HitPos.y;
        const f32 t10 = HitPos.z;
        Pos.x = HitPos.x + (HitDir.x * (0.1f + Radius));
        Pos.y = t9 + (t7 * (0.1f + Radius));
        Pos.z = t10 + (t8 * (0.1f + Radius));
        Pos.pad_ = 0.0f;
    }
    pParticleMove->mBounceCtr = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParticleMove) + 16)) + 0xFF00u) >> 8;
    return ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpCollParam) + 0)) & 8192u) | 32u;
}

void cParticleGenerator::setCollEffect(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag, const MtVector3& Dir, const MtVector3& Pos, u32 Order, u32 AxisType) {
    // Approximate from the ELF
    if (!mpOwner->isCreateChildUnit()) {
        return;
    }
    uEffect* pEffect = mpOwner->openEffect();
    if (pEffect == nullptr) {
        return;
    }
    sUnit* t0 = sUnit::mpInstance;
    t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(mpOwner->mMoveLine)), static_cast<cUnit*>(pEffect), static_cast<const cUnit*>(mpOwner));
    uEffect* t1 = mpOwner;
    pEffect->mDeltaTimeCoef = t1->mDeltaTimeCoef;
    pEffect->mScale.x = t1->mScale.x;
    pEffect->mScale.y = t1->mScale.y;
    pEffect->mScale.z = t1->mScale.z;
    pEffect->mScale.pad_ = 0.0f;
    pEffect->mParticleScale = t1->mParticleScale;
    unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 312);
    pEffect->mKillNo = (t2 & 0xFFFF00000000ul) >> 32;
    pEffect->setParticleVolume(mpOwner->mParticleVolume);
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffect) + 312);
    unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 320);
    unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffect) + 320);
    pEffect->mFilterVolume = t4;
    unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 320);
    pEffect->mLifeFrameVolume = mpOwner->mLifeFrameVolume;
    pEffect->mStatus = ((mpOwner->mStatus & 128u) == 0) ? (pEffect->mStatus & 0xFFFFFF7Fu) : (pEffect->mStatus | 128u);
    pEffect->setParam(pEffectList, GroupFlag, MaterialFlag, Dir, Pos, Order, AxisType);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffect) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpOwner) + 16)) & 0x3FF0000u) | ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffect) + 16)) & 0xFC00FFFFu);
    pEffect->setChildUnitLevel(mpOwner);
}

__attribute__((weak)) bool cParticleGenerator::correctParticlePosCollision(MtVector3& Pos, MtVector3& Ofs, MtVector3& Dir, bool DirFlag) {
    DDON_STUB("cParticleGenerator::correctParticlePosCollision")
    return {};
}

u32 cParticleGenerator::moveParticlePosStandardCollision(cParticleMoveCommon* pParticleMove, const MtVector3& OldPos, const MtVector3& OldSpeedVec, MtVector3& Pos, MtVector3& SpeedVec) {
    f32 radius = pParticleMove->mCollRadius * mParticleScale;
    bool correctSphereFlag = (mpCollParam->CollFlag & rEffectList::COLL_FLAG_SPHERE_CORRECT) && radius > sCollision::EPSILON_HI_DETAILS;
    sCollision::TriangleInfo info;
    u32 particleFlag = 0;
    u32 attribute;
    if (correctSphereFlag) {
        MtVector3 nextPos = Pos;
        attribute = mpOwner->checkCollsionSphere(&info, &particleFlag, nextPos, OldPos, radius, mpCollParam);
        if (attribute != 0) {
            Pos = nextPos;
        }
    } else {
        MtVector3 vec = SpeedVec.normalize();
        MtLineSegment ls(OldPos + vec * -radius, Pos + vec * radius);
        attribute = mpOwner->checkCollisionLine(&info, &particleFlag, ls, mpCollParam);
    }
    if (attribute != 0) {
        MtVector3 hitDir = info.pHitScrGeometry != nullptr ? info.hit_normal : info.hit_plane.getNormal();
        MtVector3 hitPos = info.hit_pos;
        if (pParticleMove->mBounceCtr == 0) {
            particleFlag |= moveParticlePosCollisionEnd(pParticleMove, hitPos, hitDir, radius, correctSphereFlag, Pos);
            if (mpResourceInfo->mpFinishEffect != nullptr) {
                rEffectList::EFL_PARAM_SUB_EFFECT* pFinishEffectParam = mpCollParam->getFinishEffectParam();
                if (pFinishEffectParam != nullptr) {
                    u32 groupFlag = pFinishEffectParam->GroupFlag;
                    if (groupFlag == 0) {
                        groupFlag = mpOwner->mGroupFlag;
                    }
                    u32 materialFlag = pFinishEffectParam->MaterialFlag;
                    if (materialFlag == 0) {
                        materialFlag = mpOwner->getCollFinishMaterialFlag(&info);
                    }
                    setCollEffect(mpResourceInfo->mpFinishEffect, groupFlag, materialFlag, hitDir, hitPos, pFinishEffectParam->Order, pFinishEffectParam->AxisType);
                }
            }
            if (mpCollParam->FinishReactionType != 0) {
                mpOwner->setCollFinishReaction(mpCollParam, &info, attribute);
            }
        } else {
            particleFlag |= moveParticlePosCollisionBounce(pParticleMove, hitPos, hitDir, OldSpeedVec, radius, correctSphereFlag, Pos, SpeedVec);
            if (mpResourceInfo->mpBounceEffect != nullptr) {
                rEffectList::EFL_PARAM_SUB_EFFECT* pBounceEffectParam = mpCollParam->getBounceEffectParam();
                if (pBounceEffectParam != nullptr) {
                    u32 groupFlag = pBounceEffectParam->GroupFlag;
                    if (groupFlag == 0) {
                        groupFlag = mpOwner->mGroupFlag;
                    }
                    u32 materialFlag = pBounceEffectParam->MaterialFlag;
                    if (materialFlag == 0) {
                        materialFlag = mpOwner->getCollBounceMaterialFlag(&info);
                    }
                    setCollEffect(mpResourceInfo->mpBounceEffect, groupFlag, materialFlag, hitDir, hitPos, pBounceEffectParam->Order, pBounceEffectParam->AxisType);
                }
            }
            if (mpCollParam->BounceReactionType != 0) {
                mpOwner->setCollBounceReaction(mpCollParam, &info, attribute);
            }
        }
        particleFlag |= cParticle::PTCL_FLAG_HIT;
    }
    return particleFlag;
}

__attribute__((weak)) u32 cParticleGenerator::calcParticleMovePathStripPos(cParticleMovePathStrip* pParticleMove, MtVector3& Pos, u32 DataIndex) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathStripPos")
    return {};
}

void cParticleGenerator::updateParticleMovePathStripDistance(cParticleMovePathStrip* pParticleMove, u32 DataIndex) {
    if (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CALC_PATH_REACH_CONTROL) {
        rEffectList::EFL_MOVE_PATH_STRIP* pMovePathStripParam =
            static_cast<rEffectList::EFL_MOVE_PATH_STRIP*>(mpMoveParam);
        s32 frame = pParticleMove->mReachFrame;
        s32 timer = pParticleMove->mReachTimer;
        if (pMovePathStripParam->PathStripFlag & rEffectStrip::STRIP_FLAG_PATH_LOOP) {
            if (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CALC_PATH_REACH) {
                ++timer;
                if (static_cast<u32>(timer) >= static_cast<u32>(frame))
                    timer = 0;
            } else {
                --timer;
                if (timer <= 0)
                    timer = frame;
            }
        } else {
            if (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CALC_PATH_REACH) {
                ++timer;
                if (static_cast<u32>(timer) > static_cast<u32>(frame))
                    timer = frame;
            } else {
                --timer;
                if (timer < 0)
                    timer = 0;
            }
        }
    
        // workaround
        rEffectStrip* t1 = *reinterpret_cast<rEffectStrip**>(reinterpret_cast<u8*>(mpResourceInfo) + 0x38);
        u32 t2 = pMovePathStripParam->PathStripPartsNo;
        // workaround
        u8* t3 = *reinterpret_cast<u8**>(reinterpret_cast<u8*>(t1) + 0x70);
        u32 t4 = reinterpret_cast<rEffectStrip::PARTS_PARAM*>(
            t3 + reinterpret_cast<u32*>(t3)[t2])->VertexNum
            + ((pMovePathStripParam->PathStripFlag & rEffectStrip::STRIP_FLAG_PATH_LOOP) != 0) - 1;
        pParticleMove->mDistance[DataIndex] =
            reinterpret_cast<f32*>(mpPath + 1)[t4 * pMovePathStripParam->PathCurveDivideNum - 1]
            * pMovePathStripParam->ReachCurve.easeIn(static_cast<f32>(timer) / static_cast<f32>(frame));
        pParticleMove->mReachTimer = timer;
    } else {
        pParticleMove->mDistance[DataIndex] =
            pParticleMove->mDistance[DataIndex ^ 1] + pParticleMove->mSpeed;
    }
}

__attribute__((weak)) u32 cParticleGenerator::calcParticleMovePathChainPos(cParticleMovePathChain* pParticleMove, MtVector3& Pos, u32 DataIndex, u32 PathDataIndex) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathChainPos")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::calcParticleMovePathKeyframePos(cParticleMovePathKeyframe* pParticleMove, const MtVector3& Ofs, MtVector3& Pos) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathKeyframePos")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::calcParticleMovePathLinePos(cParticleMovePathLine* pParticleMove, MtVector3& Pos, u32 DataIndex) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathLinePos")
    return {};
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleMovePathRangeStripPos(cEffectStrip& Strip, const MtVector3& Ofs) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathRangeStripPos")
    __builtin_unreachable();
}

__attribute__((weak)) void cParticleGenerator::shiftParticleMoveAdd(cParticle* pParticle, cParticleMoveAdd* pParticleMove, const MtVector3& SpeedVec) {
    DDON_STUB("cParticleGenerator::shiftParticleMoveAdd")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcPathStripLength(bool InitFlag) {
    DDON_STUB("cParticleGenerator::calcPathStripLength")
    /* stub */
}

f32 cParticleGenerator::getPathStripLengthHermite(f32* LengthArray, MtVector3* PosArray, f32 BaseLength, u32 DivideNum) {
    MtVector3 pos0 = PosArray[0];
    MtVector3 pos1 = PosArray[1];
    MtVector3 vec0 = pos1 - pos0;
    MtVector3 vec1 = PosArray[2] - pos1;
    MtVector3 ipos0 = pos0;
    MtVector3 ipos1 = pos0;
    f32 dist = 1.0f / DivideNum;
    f32 totalLength = BaseLength;
    u32 ctr;
    u32 num = DivideNum - 1;
    for (ctr = 0; ctr < num; ctr++) {
        ipos1 = MtVector3::hermite(pos0, pos1, vec0, vec1, dist * (ctr + 1));
        totalLength += (ipos1 - ipos0).length();
        LengthArray[ctr] = totalLength;
        ipos0 = ipos1;
    }
    totalLength += (pos1 - ipos0).length();
    LengthArray[ctr] = totalLength;
    return totalLength;
}

__attribute__((weak)) void cParticleGenerator::initPathChain() {
    DDON_STUB("cParticleGenerator::initPathChain")
    /* stub */
}

void cParticleGenerator::movePathChain() {
    cEffectChain* pChain = reinterpret_cast<cEffectChain*>(mpPath + 1);
    rEffectList::EFL_MOVE_PATH_CHAIN* pMovePathChainParam = static_cast<rEffectList::EFL_MOVE_PATH_CHAIN*>(mpMoveParam);
    rEffectList::EFL_PARAM_CHAIN* pChainParam = &pMovePathChainParam->ChainParam;
    nEffect::KEYFRAME_INDEX* pIndex;
    if ((pChain->mStatus & cEffectChain::CHAIN_STATUS_KEYFRAME_LENGTH) != 0) {
        if (pChainParam->KeyframeLengthParamOffset != 0) {
            pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(pMovePathChainParam) + pChainParam->KeyframeLengthParamOffset);
            pChain->mLengthKeyframeTimer = getKeyframeTimer(pIndex);
        }
    }
    if ((pChain->mStatus & cEffectChain::CHAIN_STATUS_KEYFRAME_ROT) != 0) {
        if (pChainParam->KeyframeRotParamOffset != 0) {
            pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(pMovePathChainParam) + pChainParam->KeyframeRotParamOffset);
            pChain->mRotKeyframeTimer = getKeyframeTimer(pIndex);
        }
    }
    if ((pChain->mStatus & cEffectChain::CHAIN_STATUS_KEYFRAME_BLEND_ROT) != 0) {
        if (pChainParam->KeyframeBlendRotParamOffset != 0) {
            pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(pMovePathChainParam) + pChainParam->KeyframeBlendRotParamOffset);
            pChain->mBlendRotKeyframeTimer = getKeyframeTimer(pIndex);
        }
    }
    if ((pChain->mStatus & cEffectChain::CHAIN_STATUS_KEYFRAME_BLEND_RATE) != 0) {
        if (pChainParam->KeyframeBlendRateParamOffset != 0) {
            pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(pMovePathChainParam) + pChainParam->KeyframeBlendRateParamOffset);
            pChain->mBlendRateKeyframeTimer = getKeyframeTimer(pIndex);
        }
    }
    moveChain(pChain, pChainParam, mpJoint->getWorldPos(), MtVector3::AxisZ, 0);
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveCommon(cParticleMoveCommon* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveCommon")
    /* stub */
}

void cParticleGenerator::initParticleMoveNone(cParticle* pParticle, cParticleMoveNone* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    // workaround
    memcpy(&pParticleMove->mStrip, &Param.mStrip, sizeof(cEffectStrip));
    u32 particleFlag = pParticle->getFlag();
    if ((particleFlag & (cParticle::PTCL_FLAG_CALC_DIR | cParticle::PTCL_FLAG_CALC_WORLD_DIR)) != 0) {
        if (Param.mpChild != nullptr) {
            pParticleMove->mCurDir *= mpGeneratorParam->RangeDirBlendRate.calcRange(Param.mpChild->getRandF());
        } else {
            pParticleMove->mCurDir *= mpGeneratorParam->RangeDirBlendRate.calcRange(getRandF());
        }
        pParticleMove->mStrip.mCalcDirFlag = (particleFlag & cParticle::PTCL_FLAG_CALC_DIR) != 0;
        pParticleMove->mStrip.mCalcWorldDirFlag = (particleFlag & cParticle::PTCL_FLAG_CALC_WORLD_DIR) != 0;
    } else {
        pParticleMove->mStrip.mCalcDirFlag = pParticleMove->mStrip.mCalcWorldDirFlag = 0;
    }
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveAdd(cParticle* pParticle, cParticleMoveAdd* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveAdd")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveAddFast(cParticle* pParticle, cParticleMoveAdd* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveAddFast")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveMul(cParticle* pParticle, cParticleMoveMul* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveMul")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveMulFast(cParticle* pParticle, cParticleMoveMul* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveMulFast")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMovePathStrip(cParticle* pParticle, cParticleMovePathStrip* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMovePathStrip")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMovePathChain(cParticle* pParticle, cParticleMovePathChain* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMovePathChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMovePathKeyframe(cParticle* pParticle, cParticleMovePathKeyframe* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMovePathKeyframe")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMovePathLine(cParticle* pParticle, cParticleMovePathLine* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMovePathLine")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveSpinCommon(cParticle* pParticle, cParticleMoveSpin* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveSpinCommon")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveNone(cParticle* pParticle, cParticleMoveNone* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMoveNone")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveAdd(cParticle* pParticle, cParticleMoveAdd* pParticleMove) {
    DDON_STUB("cParticleGenerator::moveParticleMoveAdd")
    return {};
}

bool cParticleGenerator::moveParticleMoveAddFast(cParticle* pParticle, cParticleMoveAdd* pParticleMove) {
    if (pParticleMove->isStop()) {
        return true;
    }
    if (pParticleMove->isKill()) {
        return false;
    }
    MtVector3 curPos = pParticle->getCurPos();
    u32 particleFlag = cParticle::PTCL_FLAG_CALC_DIR | cParticle::PTCL_FLAG_CALC_WORLD_DIR;
    MtVector3 vec = pParticleMove->mSpeedVec;
    vec.y -= pParticleMove->mFallSpeed;
    curPos += vec;
    pParticleMove->updateCurDir(vec);
    if (pParticleMove->mForceType) {
        particleFlag |= mpOwner->updateParticlePosForce(pParticleMove->mForceType, pParticleMove->mForceRate, mForceVec, curPos);
    }
    pParticleMove->mSpeedVec += pParticleMove->mAccelerationVec;
    pParticleMove->mFallSpeed += pParticleMove->mGravity;
    pParticle->setCurPos(curPos);
    if (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CORRECT_INIT) {
        pParticleMove->mMoveStatus &= ~cParticle::PTCL_MOVE_STATUS_CORRECT_INIT;
        particleFlag |= cParticle::PTCL_FLAG_CONST_UPDATE;
    }
    pParticle->addFlag(particleFlag);
    return true;
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveMul(cParticle* pParticle, cParticleMoveMul* pParticleMove, bool CollisionFlag) {
    DDON_STUB("cParticleGenerator::moveParticleMoveMul")
    return {};
}

bool cParticleGenerator::moveParticleMoveMulFast(cParticle* pParticle, cParticleMoveMul* pParticleMove) {
    if (pParticleMove->isStop()) {
        return true;
    }
    if (pParticleMove->isKill()) {
        return false;
    }
    MtVector3 curPos = pParticle->getCurPos();
    u32 particleFlag = cParticle::PTCL_FLAG_CALC_DIR | cParticle::PTCL_FLAG_CALC_WORLD_DIR;
    MtVector3 vec = pParticleMove->mSpeedVec;
    vec.y -= pParticleMove->mFallSpeed;
    curPos += vec;
    pParticleMove->updateCurDir(vec);
    if (pParticleMove->mForceType) {
        particleFlag |= mpOwner->updateParticlePosForce(pParticleMove->mForceType, pParticleMove->mForceRate, mForceVec, curPos);
    }
    pParticleMove->mSpeed *= pParticleMove->mAcceleration;
    pParticleMove->mSpeedVec *= pParticleMove->mAcceleration;
    pParticleMove->mFallSpeed += pParticleMove->mGravity;
    pParticle->setCurPos(curPos);
    if (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CORRECT_INIT) {
        pParticleMove->mMoveStatus &= ~cParticle::PTCL_MOVE_STATUS_CORRECT_INIT;
        particleFlag |= cParticle::PTCL_FLAG_CONST_UPDATE;
    }
    pParticle->addFlag(particleFlag);
    return true;
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMovePathStrip(cParticle* pParticle, cParticleMovePathStrip* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMovePathStrip")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMovePathChain(cParticle* pParticle, cParticleMovePathChain* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMovePathChain")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMovePathKeyframe(cParticle* pParticle, cParticleMovePathKeyframe* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMovePathKeyframe")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMovePathLine(cParticle* pParticle, cParticleMovePathLine* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMovePathLine")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveSpinCommon(cParticle* pParticle, cParticleMoveSpin* pParticleMove, bool CollisionFlag) {
    DDON_STUB("cParticleGenerator::moveParticleMoveSpinCommon")
    return {};
}

void cParticleGenerator::correctParticleMoveSpin(cParticle* pParticle, cParticleMoveSpin* pParticleMove) {
    correctParticleMoveMul(pParticle, pParticleMove);
    if ((pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CORRECT_INIT) == 0 && (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CORRECT) != 0) {
        pParticleMove->mCircleCenterPos += getUpdateConstWorldOfs();
    }
}

void cParticleGenerator::moveParticleMoveNoneLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMoveNone(pParticle, reinterpret_cast<cParticleMoveNone*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)), false)) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMoveAddLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMoveAdd(pParticle, reinterpret_cast<cParticleMoveAdd*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)))) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMoveAddFastLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMoveAddFast(pParticle, reinterpret_cast<cParticleMoveAdd*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)))) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMoveMulLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMoveMul(pParticle, reinterpret_cast<cParticleMoveMul*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)), true)) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMoveMulFastLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMoveMulFast(pParticle, reinterpret_cast<cParticleMoveMul*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)))) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMovePathStripLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMovePathStrip(pParticle, reinterpret_cast<cParticleMovePathStrip*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)), false)) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMovePathChainLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMovePathChain(pParticle, reinterpret_cast<cParticleMovePathChain*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)), false)) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMovePathKeyframeLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMovePathKeyframe(pParticle, reinterpret_cast<cParticleMovePathKeyframe*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)), false)) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMovePathLineLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        u32 t0 = mParticleFlagBase;
        pParticle->mCurDataIndex ^= 1;
        pParticle->mOldDataIndex ^= 1;
        pParticle->mPos[pParticle->mCurDataIndex] = pParticle->mPos[pParticle->mOldDataIndex];
        pParticle->mFlag = t0;
        ++pParticle->mTimer;
        if (moveParticleMovePathLine(pParticle, reinterpret_cast<cParticleMovePathLine*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo)), false)) {
            pParticle = pParticle->mpNext;
        } else {
            pParticle->kill();
            if (pParticle->mpPrev != nullptr) {
                pParticle->mpPrev->mpNext = pParticle->mpNext;
                if (pParticle->mpNext != nullptr) {
                    pParticle->mpNext->mpPrev = pParticle->mpPrev;
                } else {
                    mpMoveBotParticle = pParticle->mpPrev;
                }
            } else {
                mpMoveTopParticle = pParticle->mpNext;
                if (mpMoveTopParticle != nullptr) {
                    mpMoveTopParticle->mpPrev = nullptr;
                } else {
                    mpMoveBotParticle = nullptr;
                }
            }
            if (mpStockTopParticle != nullptr) {
                pParticle->mpPrev = mpStockBotParticle;
                mpStockBotParticle->mpNext = pParticle;
                mpStockBotParticle = pParticle;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
            }
            cParticle* t1 = pParticle->mpNext;
            pParticle->mpNext = nullptr;
            pParticle = t1;
        }
    }
}

void cParticleGenerator::moveParticleMoveCustomLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->update(mParticleFlagBase);
        if (moveParticleMoveCustom(pParticle, reinterpret_cast<cParticleMoveCustom*>(getParticleMoveCommon(pParticle)), false)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
    }
}

void cParticleGenerator::moveParticleMoveSpinLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->update(mParticleFlagBase);
        if (moveParticleMoveSpin(pParticle, static_cast<cParticleMoveSpin*>(getParticleMoveCommon(pParticle)))) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
    }
}

void cParticleGenerator::moveParticleMoveSpinFastLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->update(mParticleFlagBase);
        if (moveParticleMoveSpinFast(pParticle, static_cast<cParticleMoveSpin*>(getParticleMoveCommon(pParticle)))) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
    }
}

void cParticleGenerator::moveParticleLifeFrameLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    if (mLifeRateCurveFlag) {
        while (pParticle != nullptr) {
            if (moveParticleLifeFrame(pParticle, static_cast<cParticleLifeFrame*>(getParticleLifeCommon(pParticle)))) {
                getParticleLifeCommon(pParticle)->curveLifeRate();
                pParticle = pParticle->getNext();
            } else {
                pParticle = closeParticle(pParticle);
            }
        }
    } else {
        while (pParticle != nullptr) {
            if (moveParticleLifeFrame(pParticle, static_cast<cParticleLifeFrame*>(getParticleLifeCommon(pParticle)))) {
                pParticle = pParticle->getNext();
            } else {
                pParticle = closeParticle(pParticle);
            }
        }
    }
}

void cParticleGenerator::moveParticleLifeKeyframeLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    if (mLifeRateCurveFlag) {
        while (pParticle != nullptr) {
            if (moveParticleLifeKeyframe(pParticle, static_cast<cParticleLifeKeyframe*>(getParticleLifeCommon(pParticle)))) {
                getParticleLifeCommon(pParticle)->curveLifeRate();
                pParticle = pParticle->getNext();
            } else {
                pParticle = closeParticle(pParticle);
            }
        }
    } else {
        while (pParticle != nullptr) {
            if (moveParticleLifeKeyframe(pParticle, static_cast<cParticleLifeKeyframe*>(getParticleLifeCommon(pParticle)))) {
                pParticle = pParticle->getNext();
            } else {
                pParticle = closeParticle(pParticle);
            }
        }
    }
}

void cParticleGenerator::moveParticleLifeHideframeLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    if (mLifeRateCurveFlag) {
        while (pParticle != nullptr) {
            if (moveParticleLifeHideframe(pParticle, static_cast<cParticleLifeFrame*>(getParticleLifeCommon(pParticle)))) {
                getParticleLifeCommon(pParticle)->curveLifeRate();
                pParticle = pParticle->getNext();
            } else {
                pParticle = closeParticle(pParticle);
            }
        }
    } else {
        while (pParticle != nullptr) {
            if (moveParticleLifeHideframe(pParticle, static_cast<cParticleLifeFrame*>(getParticleLifeCommon(pParticle)))) {
                pParticle = pParticle->getNext();
            } else {
                pParticle = closeParticle(pParticle);
            }
        }
    }
}

void cParticleGenerator::moveParticleLifeCurveframeLoop() {
    cParticle* pParticle = mpMoveTopParticle;
    if (mLifeRateCurveFlag) {
        while (pParticle != nullptr) {
            if (moveParticleLifeCurveframe(pParticle, static_cast<cParticleLifeCurveframe*>(getParticleLifeCommon(pParticle)))) {
                getParticleLifeCommon(pParticle)->curveLifeRate();
                pParticle = pParticle->getNext();
            } else {
                pParticle = closeParticle(pParticle);
            }
        }
    } else {
        while (pParticle != nullptr) {
            if (moveParticleLifeCurveframe(pParticle, static_cast<cParticleLifeCurveframe*>(getParticleLifeCommon(pParticle)))) {
                pParticle = pParticle->getNext();
            } else {
                pParticle = closeParticle(pParticle);
            }
        }
    }
}

inline cParticleGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGenerator::MyDTI cParticleGenerator::DTI("cParticleGenerator", &::cParticleManager::DTI, 560ul, 0u, 1u);

MtObject* cParticleGenerator::MyDTI::newInstance() const {
    return nullptr;
}

inline void cParticleGenerator::applyParticleMoveSpinWorldOffsetLoop(const MtVector3& Offset) {
    for (cParticle* pParticle = mpMoveTopParticle; pParticle != nullptr; pParticle = pParticle->getNext()) {
        reinterpret_cast<cParticleMoveSpin*>(mpParticleBuff + (mParticleMoveOffset + mParticleMoveSize * pParticle->mParticleNo))->mCircleCenterPos += Offset;
    }
}

inline bool cParticleGenerator::calcRangeStripOfsVertex(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    rEffectStrip* pRangeStrip = mpResourceInfo->getRangeStrip();
    if (Strip.mSkiningFlag && mpOwner->getParent() != nullptr) {
        return pRangeStrip->calcVertex(Strip.mPartsNo, Strip.mVertexNo, &Ofs, &Dir, Strip.mOfs, static_cast<uModel*>(mpOwner->getParent()), mStripParentNo, mRangeScale);
    }
    pRangeStrip->getVertex(Strip.mPartsNo, Strip.mVertexNo, &Ofs, &Dir, mRangeScale);
    Ofs += Strip.mOfs;
    return false;
}

inline void cParticleGenerator::closeParticleAll() {
    // unproven
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle = closeParticle(pParticle);
    }
}

inline void cParticleGenerator::correctParticleMoveMul(cParticle* pParticle, cParticleMoveMul* pParticleMove) {
    MtVector3 dir = pParticleMove->mSpeedVec;
    dir.y -= pParticleMove->mFallSpeed;
    pParticleMove->updateCurDir(dir);
    u32 flag = cParticle::PTCL_FLAG_CALC_DIR | cParticle::PTCL_FLAG_CALC_WORLD_DIR;
    if ((pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CORRECT_INIT) != 0) {
        pParticleMove->mMoveStatus &= ~cParticle::PTCL_MOVE_STATUS_CORRECT_INIT;
        flag |= cParticle::PTCL_FLAG_CONST_UPDATE;
    } else if ((pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CORRECT) != 0) {
        pParticle->applyWorldOffset(getUpdateConstWorldOfs());
        flag |= cParticle::PTCL_FLAG_CONST_UPDATE;
    }
    pParticle->addFlag(flag);
}

inline bool cParticleGenerator::extractLinePos(sGpuParticle::Particle* pVertex, u32 Max, cEffectValueU32& Line) {
    // unproven
    f32 distSq = mParticleScale * (mParticleScale * 0.1f);
    u32 topNo = 0;
    u32 botNo = 0;
    for (; topNo < Max; ++topNo) {
        if ((MtVector3(pVertex[topNo].pos) - MtVector3(pVertex[topNo + 1].pos)).lengthSq() > distSq) {
            for (botNo = topNo + 1; botNo < Max; ++botNo) {
                if ((MtVector3(pVertex[botNo].pos) - MtVector3(pVertex[botNo + 1].pos)).lengthSq() <= distSq) {
                    break;
                }
            }
            if (topNo < botNo) {
                Line.mValue0 = topNo;
                Line.mValue1 = botNo;
                return true;
            }
            break;
        }
    }
    Line.mValue0 = topNo;
    Line.mValue1 = botNo;
    return false;
}

inline void cParticleGenerator::initParticleMoveCustom(cParticle* pParticle, cParticleMoveCustom* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    mpOwner->initParticleMoveCustom(this, pParticle, pParticleMove, Param.mStrip, Param.mLifeRate);
}

inline void cParticleGenerator::initParticleMoveSpin(cParticle* pParticle, cParticleMoveSpin* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    initParticleMoveMul(pParticle, pParticleMove, Param);
    initParticleMoveSpinCommon(pParticle, pParticleMove, Param);
}

inline void cParticleGenerator::initParticleMoveSpinFast(cParticle* pParticle, cParticleMoveSpin* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    initParticleMoveMulFast(pParticle, pParticleMove, Param);
    initParticleMoveSpinCommon(pParticle, pParticleMove, Param);
}

inline bool cParticleGenerator::moveParticleMoveCustom(cParticle* pParticle, cParticleMoveCustom* pParticleMove, bool ConstUpdateMode) {
    // workaround
    cParticleMoveCommon* pMove = reinterpret_cast<cParticleMoveCommon*>(pParticleMove);
    if (pMove->isStop()) {
        return true;
    }
    if (pMove->isKill()) {
        return false;
    }
    return mpOwner->moveParticleMoveCustom(this, pParticle, pParticleMove, ConstUpdateMode);
}

inline bool cParticleGenerator::moveParticleMoveSpin(cParticle* pParticle, cParticleMoveSpin* pParticleMove) {
    pParticle->setCurPos(pParticleMove->mCircleCenterPos);
    if (!moveParticleMoveMul(pParticle, pParticleMove, false)) {
        return false;
    }
    return moveParticleMoveSpinCommon(pParticle, pParticleMove, true);
}

inline bool cParticleGenerator::moveParticleMoveSpinFast(cParticle* pParticle, cParticleMoveSpin* pParticleMove) {
    pParticle->setCurPos(pParticleMove->mCircleCenterPos);
    if (!moveParticleMoveMulFast(pParticle, pParticleMove)) {
        return false;
    }
    return moveParticleMoveSpinCommon(pParticle, pParticleMove, false);
}

inline u32 cParticleGenerator::moveParticlePosCollisionEnd(cParticleMoveCommon* pParticleMove, const MtVector3& HitPos, const MtVector3& HitDir, f32 Radius, bool CorrectSphereFlag, MtVector3& Pos) {
    switch (mpCollParam->CollType) {
        case 0:
            if (!CorrectSphereFlag) {
                Pos = HitPos + HitDir * Radius;
            }
            pParticleMove->mMoveRno = cParticle::PTCL_MOVE_RNO_KILL;
            break;
        case 1:
            if (!CorrectSphereFlag) {
                Pos = HitPos + HitDir * Radius;
            }
            pParticleMove->mMoveRno = cParticle::PTCL_MOVE_RNO_STOP;
            break;
        case 2:
            pParticleMove->mMoveRno = cParticle::PTCL_MOVE_RNO_MOVE;
            break;
    }
    u32 particleFlag = 0;
    if (mpCollParam->CollFlag != 0) {
        if (mpCollParam->CollFlag & rEffectList::COLL_FLAG_FIN_ANIM_STOP) {
            particleFlag |= cParticle::PTCL_FLAG_STOP_ANIM;
        }
        if (mpCollParam->CollFlag & rEffectList::COLL_FLAG_FIN_ROT_STOP) {
            particleFlag |= cParticle::PTCL_FLAG_STOP_ROT;
        }
        if (mpCollParam->CollFlag & rEffectList::COLL_FLAG_FIN_KEEP_HOLD_OFF) {
            particleFlag |= cParticle::PTCL_FLAG_KEEP_HOLD_OFF;
        }
    }
    return particleFlag;
}

