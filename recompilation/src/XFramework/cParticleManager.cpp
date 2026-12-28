// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleManager.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cPrim.h"
#include "nDraw.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectList.h"
#include "rSoundRequest.h"
#include "sCamera.h"
#include "sEffect.h"
#include "sGpuParticle.h"
#include "sVibration.h"
#include "uBaseEffect.h"
#include "uCamera.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
void setMatFromAngle(MtMatrix* pMat, const MtVector3& Angle, u32 Order);
using u32 = unsigned int;
MtVector3 getAngleFromQuat(const MtQuaternion& Quat, u32 Order);
namespace nEffect { MtVector3 getCameraPos(cDraw* pDraw); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using f32 = float;
using u32 = unsigned int;
using u8 = unsigned char;
namespace nEffect { f32 calcKeyframeF32(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { u32 calcKeyframeU32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Random); }
using u32 = unsigned int;
namespace nEffect { u32 convertDrawPass(u32 EntryType); }
using u32 = unsigned int;
using u8 = unsigned char;
namespace nEffect { MtColor calcKeyframeColor(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, u32 Rate); }
using u32 = unsigned int;
using u8 = unsigned char;
namespace nEffect { MtVector3 calcKeyframeVector3(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, const MtFloat3& Rate, u32* pStatus); }

inline cParticleManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleManager::MyDTI cParticleManager::DTI("cParticleManager", &::MtObject::DTI, 208ul, 0u, 1u);

void cEffectJoint::constructParam(uEffect* pOwner) {
    mpOwner = pOwner;
    if (pOwner->mpEffectList->mUnitJointParamOffset != 0) {
        mpJointParam = reinterpret_cast<rEffectList::EFL_JOINT*>(&pOwner->mpEffectList->mpParamBuff[pOwner->mpEffectList->mUnitJointParamOffset]);
    } else {
        mpJointParam = nullptr;
    }
    mAllocBuffSize = 0;
    mpAngle = nullptr;
    mpKeyframe = nullptr;
    mpExtendedBuff = nullptr;
    mRno = 0;
    mJointIndex = 0;
    mJointNo = 0;
    mStatus = 1;
}

void cEffectJoint::constructParam(uEffect* pOwner, u32 JointIndex, u32 JointNo) {
    mpOwner = pOwner;
    mpJointParam = pOwner->getEffectList()->getJointParam(JointIndex);
    mJointIndex = JointIndex;
    mJointNo = JointNo;
    mAllocBuffSize = 0;
    mpAngle = nullptr;
    mpKeyframe = nullptr;
    mpExtendedBuff = nullptr;
    mStatus = JNT_STATUS_MOVE;
    if (mpJointParam->ConstUpdateFlag) {
        mStatus |= JNT_STATUS_CONST;
    }
    mRno = JNT_RNO_INIT;
}

bool cEffectJoint::allocMemory() {
    u32 keyframeBuffSize = 0;
    u32 angleBuffSize = 0;
    if (mpJointParam->KeyframeScaleParamOffset != 0) {
        mStatus |= JNT_STATUS_KEYFRAME_SCALE;
    }
    if (mpJointParam->KeyframeOfsParamOffset != 0) {
        mStatus |= JNT_STATUS_KEYFRAME_OFS;
    }
    if (mpJointParam->KeyframeAngleParamOffset != 0) {
        mStatus |= JNT_STATUS_KEYFRAME_ANGLE;
    }
    if ((mStatus & (JNT_STATUS_KEYFRAME_OFS | JNT_STATUS_KEYFRAME_ANGLE)) != 0) {
        keyframeBuffSize = sizeof(cEffectJointKeyframe);
    }
    if (mpJointParam->AngleRangeParamOffset != 0) {
        mStatus |= JNT_STATUS_CONST;
        angleBuffSize = sizeof(cEffectJointAngle);
    }
    const u32 extendedBuffSize = keyframeBuffSize + angleBuffSize;
    if (extendedBuffSize != 0) {
        mpExtendedBuff = static_cast<u8*>(MtMemoryAllocator::getAllocator(uEffect::DTI)->memAlloc(extendedBuffSize, 16));
        if (mpExtendedBuff == nullptr) {
            return false;
        }
        memset(mpExtendedBuff, 0, extendedBuffSize);
        u8* pBuff = mpExtendedBuff;
        if (keyframeBuffSize != 0) {
            mpKeyframe = reinterpret_cast<cEffectJointKeyframe*>(pBuff);
            pBuff += keyframeBuffSize;
        }
        if (angleBuffSize != 0) {
            mpAngle = reinterpret_cast<cEffectJointAngle*>(pBuff);
        }
    }
    mAllocBuffSize = extendedBuffSize;
    return true;
}

void cEffectJoint::freeMemory() {
    if (mpExtendedBuff == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(uEffect::DTI)->memFree(static_cast<void*>(mpExtendedBuff));
    mpAngle = nullptr;
    mpKeyframe = nullptr;
    mpExtendedBuff = nullptr;
}

void cEffectJoint::initParam() {
    mStatus &= ~JNT_STATUS_KEYFRAME;
    u32 jointOptionFlag = mpJointParam->JointOptionFlag;
    mWmat = mSubWmat = MtMatrix::Identity;
    mOfs = mpJointParam->Ofs;
    mParentNo = mpJointParam->ParentNo;
    mOrder = mpJointParam->Order;
    mSubOrder = mpJointParam->SubOrder;
    if (mpAngle != nullptr) {
        rEffectList::EFL_PARAM_ANGLE_RANGE* pAngleRangeParam = mpJointParam->getAngleRangeParam();
        u32 randomNo = pAngleRangeParam->AngleRandomNo >= 0 ? pAngleRangeParam->AngleRandomNo : mpOwner->calcRand() & 0xFFF;
        MtVector3 angle, angleAdd;
        angle.x = pAngleRangeParam->Angle[0].calcRange(MtMath::randomTF(randomNo));
        angle.y = pAngleRangeParam->Angle[1].calcRange(MtMath::randomTF(randomNo + 1));
        angle.z = pAngleRangeParam->Angle[2].calcRange(MtMath::randomTF(randomNo + 2));
        angleAdd.x = pAngleRangeParam->AngleAdd[0].calcRange(MtMath::randomTF(randomNo + 3));
        angleAdd.y = pAngleRangeParam->AngleAdd[1].calcRange(MtMath::randomTF(randomNo + 4));
        angleAdd.z = pAngleRangeParam->AngleAdd[2].calcRange(MtMath::randomTF(randomNo + 5));
        mpAngle->initAngle(angle, angleAdd);
        MtQuaternion* pQuat = &mQuat;
        MtMatrix mat;
        ::setMatFromAngle(&mat, angle, mOrder);
        pQuat->setRotationMatrix(mat);
        if (pQuat->w < 0.0f) {
            *pQuat = -*pQuat;
        }
    } else {
        mQuat = mpJointParam->Quat;
    }
    mSubOfs = mpJointParam->SubOfs;
    mSubParentNo = mpJointParam->SubParentNo;
    mSubQuat = mpJointParam->SubQuat;
    mRelationType = mpJointParam->RelationType;
    mRelationScaleType = mpJointParam->RelationScaleType;
    mSubRelationType = mpJointParam->SubRelationType;
    mSubRelationScaleType = mpJointParam->SubRelationScaleType;
    mCurDataIndex = 0;
    mOldDataIndex = 1;
    mSubWmatFlag = mpJointParam->SubWmatFlag;
    mOfsScaleFlag = mpJointParam->OfsScaleFlag;
    mParentSymmetry = mpJointParam->ParentSymmetry;
    mParentSymmetryScale = mpJointParam->ParentSymmetryScale;
    mSymmetryEnable = 0;
    mBillboardEnable = (jointOptionFlag & (rEffectList::JOINT_OPTION_FLAG_BILLBOARD | rEffectList::JOINT_OPTION_FLAG_BILLBOARD_LOOK)) != 0;
    mBillboardLookAt = (jointOptionFlag & rEffectList::JOINT_OPTION_FLAG_BILLBOARD_LOOK) != 0;
    mTimer = 0;
    if (mpJointParam->KeyframeScaleParamOffset != 0) {
        mStatus |= JNT_STATUS_KEYFRAME_SCALE;
        mScaleBase.x = getRandF();
        mScaleBase.y = getRandF();
        mScaleBase.z = getRandF();
    } else {
        mScaleBase.x = mpJointParam->Scale[0].calcRange(getRandF());
        mScaleBase.y = mpJointParam->Scale[1].calcRange(getRandF());
        mScaleBase.z = mpJointParam->Scale[2].calcRange(getRandF());
    }
    if (mpJointParam->KeyframeOfsParamOffset != 0) {
        mStatus |= JNT_STATUS_KEYFRAME_OFS;
        if (mpKeyframe != nullptr) {
            mpKeyframe->mOfsKeyframeRate = MtFloat3(getRandF(), getRandF(), getRandF());
        }
    }
    if (mpJointParam->KeyframeAngleParamOffset != 0) {
        mStatus |= JNT_STATUS_KEYFRAME_ANGLE;
        if (mpKeyframe != nullptr) {
            mpKeyframe->mAngleKeyframeRate = MtFloat3(getRandF(), getRandF(), getRandF());
        }
    }
    mWaitFrame = mpOwner->getWaitFrame() + mpJointParam->WaitFrame.calcRange(getRand());
}

void cEffectJoint::move() {
    updateDataIndex();
    if (mpAngle != nullptr) {
        mpAngle->updateAngle(mCurDataIndex, mpJointParam->getAngleRangeParam()->AngleAddCoef);
    }
}

void cEffectJoint::updateLocalMatrix(MtMatrix& Lmat, MtVector3& Ofs) {
    mScale = MtVector3(mScaleBase.x, mScaleBase.y, mScaleBase.z) * mpOwner->mScale;
    mLargestScale = mScale.x > mScale.y ? mScale.x : mScale.y;
    mLargestScale = mScale.z > mLargestScale ? mScale.z : mLargestScale;
    
    Ofs = MtVector3(mOfs.x, mOfs.y, mOfs.z);
    
    if (mSymmetryEnable) {
        MtVector3 angle = ::getAngleFromQuat(mQuat, mOrder);
        angle.y = -angle.y;
        angle.z = -angle.z;
        ::setMatFromAngle(&Lmat, angle, mOrder);
    } else {
        Lmat.setRotateQuaternion(mQuat);
    }
}

void cEffectJoint::updateLocalMatrixExtended(MtMatrix& Lmat, MtVector3& Ofs, f32 InpRate) {
    if ((mStatus & JNT_STATUS_KEYFRAME_SCALE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpJointParam->getKeyframeScaleParam();
        setScale(calcJointKeyframeVector(pIndex, mScaleBase) * mpOwner->getScale());
    } else {
        setScale(MtVector3(mScaleBase) * mpOwner->getScale());
    }
    if ((mStatus & JNT_STATUS_KEYFRAME_OFS) != 0 && mpKeyframe != nullptr) {
        nEffect::KEYFRAME_INDEX* pIndex = mpJointParam->getKeyframeOfsParam();
        Ofs = calcJointKeyframeVector(pIndex, mpKeyframe->mOfsKeyframeRate);
    } else {
        Ofs = MtVector3(mOfs);
    }
    if ((mStatus & JNT_STATUS_KEYFRAME_ANGLE) != 0 && mpKeyframe != nullptr) {
        nEffect::KEYFRAME_INDEX* pIndex = mpJointParam->getKeyframeAngleParam();
        MtVector3 angle = calcJointKeyframeVector(pIndex, mpKeyframe->mAngleKeyframeRate);
        if (isSymmetryEnable()) {
            angle.y = -angle.y;
            angle.z = -angle.z;
        }
        ::setMatFromAngle(&Lmat, angle, mOrder);
    } else if (mpAngle != nullptr) {
        MtVector3 angle = mpAngle->interpolateAngle(mCurDataIndex, InpRate);
        if (isSymmetryEnable()) {
            angle.y = -angle.y;
            angle.z = -angle.z;
        }
        ::setMatFromAngle(&Lmat, angle, mOrder);
    } else if (isSymmetryEnable()) {
        MtVector3 angle = ::getAngleFromQuat(mQuat, mOrder);
        angle.y = -angle.y;
        angle.z = -angle.z;
        ::setMatFromAngle(&Lmat, angle, mOrder);
    } else {
        Lmat.setRotateQuaternion(mQuat);
    }
}

MtVector3 cEffectJoint::calcJointKeyframeVector(nEffect::KEYFRAME_INDEX* pIndex, const MtFloat3& Rate) {
    u32 frame = correctKeyframeTimer(pIndex);
    if (pIndex->RefType == 2 && (mpOwner->getStatus() & uBaseEffect::STATUS_TIMER_CONTROL)) {
        return ::nEffect::calcKeyframeVector3(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame, Rate, nullptr);
    }
    frame += mpOwner->getLoopNum();
    MtVector3 vec0 = ::nEffect::calcKeyframeVector3(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame, Rate, nullptr);
    MtVector3 vec1 = ::nEffect::calcKeyframeVector3(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame + 1, Rate, nullptr);
    return vec0 + (vec1 - vec0) * mpOwner->getTimeInterpolationRate();
}

void cEffectJoint::updateLocalSubMatrix(MtMatrix& Lmat, MtVector3& Ofs) {
    Ofs = MtVector3(mSubOfs);
    if (isSymmetryEnable()) {
        MtVector3 angle = ::getAngleFromQuat(mSubQuat, mSubOrder);
        angle.y = -angle.y;
        angle.z = -angle.z;
        ::setMatFromAngle(&Lmat, angle, mSubOrder);
    } else {
        Lmat.setRotateQuaternion(mSubQuat);
    }
}

void cEffectJoint::updateTimer() {
    switch (mRno) {
    case JNT_RNO_INIT:
        mTimer = 0;
        mWaitTimer = mWaitFrame * static_cast<u32>(mpOwner->getWaitFrameCoef());
        mRno = JNT_RNO_WAIT;
    case JNT_RNO_WAIT:
        if (mWaitTimer) {
            --mWaitTimer;
            break;
        }
        mRno = JNT_RNO_MOVE;
    case JNT_RNO_MOVE:
        ++mTimer;
        break;
    }
}

void cEffectJoint::initRandCtr() {
    mStartRandCtr = mpJointParam->RandomNo < 0 ? sEffect::getInstance()->getRandomU32(mpOwner->getStatus() & uBaseEffect::STATUS_EVENT) & 0xfff : mpJointParam->RandomNo;
    mRandCtr = mStartRandCtr;
}

void cEffectCulling::init(rEffectList::EFL_PARAM_CULLING* pCullingParam, const MtMatrix& Wmat) {
    mLocalDir = uEffect::calcDir(MtVector3(pCullingParam->CullingRot), pCullingParam->CullingRotOrder, pCullingParam->CullingRotAxisType);
    mCullingDir[0] = mCullingDir[1] = mLocalDir.transformNormal(Wmat);
}

MtObject* cParticleManager::MyDTI::newInstance() const {
    return nullptr;
}

cParticleManager::cParticleManager() {
    mpOwner = nullptr;
    mpNext = nullptr;
    mManagerNo = 0xffff;
    mListNo = 0xffff;
    mpJoint = nullptr;
    mJointNo = 0xffff;
    mJointIndex = 0xffff;
    mParticleBuffSize = 0;
    mpParticleBuff = nullptr;
    mpResourceInfo = nullptr;
    mpContext = nullptr;
    mpGeneratorParam = nullptr;
    mpParticleParam = nullptr;
    mpLifeParam = nullptr;
    mpMoveParam = nullptr;
    mParticleType = rEffectList::PARTICLE_TYPE_NUM;
    mGeneratorType = rEffectList::GENERATOR_TYPE_NONE;
    mLifeType = rEffectList::LIFE_TYPE_NONE;
    mMoveType = 0;
    mWorkMoveType = 0;
    mColorCorrectType = 0;
    mKeepHoldFlag = 0;
    mConstUpdateFlag = 0;
    mLifeRateCurveFlag = 0;
    mOtDepthBiasFlag = 0;
    mDrawMode = 0;
    mDrawPass = nDraw::PASS_TRANSPARENT;
    mDrawType = DRAW_TYPE_NONE;
    mRno = MAN_RNO_INIT;
    mRandCtr = 0;
    mParticleRandCtr = 0;
    mStartRandCtr = 0;
    mStatus = MAN_STATUS_ACTIVE;
    mBoundingRadius = 0.0f;
    mBoundingDistanceSQ = 0.0f;
    mBoundingBox = MtAABB::Zero;
    mGeneratorOptionFlag = 0;
    mParticleOptionFlag = 0;
    mPrimRotOptionFlag = 0;
    mAllocBuffSize = 0;
    mTimeInterpolationRate = 1.0f;
    mIntTimeInterpolationRate = 256;
    mLightGroupFlag = 0;
    mVibrationId = -1;
    mSeReqNo = 0;
    mSeOptionFlag = 0;
    mBoundaryFlag = 0;
    mParticleVolume = 2;
}

cParticleManager::~cParticleManager() {
    stopRequest();
    if (mpContext != nullptr) {
        sGpuParticle::getInstance()->destroyContext(mpContext);
        mpContext = nullptr;
    }
}

void cParticleManager::stopRequest() {
    if (sEffect::getInstance()->mVibrationEnable) {
        if ((mStatus & MAN_STATUS_REQUEST_VIB_STOP) != 0) {
            sVibration::getInstance()->stopVib(mVibrationId);
            mVibrationId = -1;
        }
    }
    mStatus &= ~(MAN_STATUS_REQUEST_VIB | MAN_STATUS_REQUEST_VIB_STOP);
    if ((mStatus & MAN_STATUS_REQUEST_SE) != 0) {
        mpOwner->stopSoundSe(this);
        mStatus &= ~MAN_STATUS_REQUEST_SE;
    }
}

bool cParticleManager::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    mpOwner = pOwner;
    rEffectList* pEffectList = pOwner->getEffectList();
    rEffectList::EFL_INDEX* pIndex = pEffectList->getEFLIndex(ListNo);
    mManagerNo = ManagerNo;
    mListNo = ListNo;
    mJointIndex = pIndex->JointIndex;
    mpResourceInfo = pEffectList->getResourceInfo(ListNo);
    if (!mpResourceInfo->checkCreate()) {
        return false;
    }
    mpGeneratorParam = pEffectList->getGeneratorParam(pIndex);
    mGeneratorType = pIndex->GeneratorType;
    mParticleVolume = mpOwner->getParticleVolume();
    return true;
}

void cParticleManager::initParam() {
    mStatus &= ~(MAN_STATUS_REQUEST | MAN_STATUS_KEYFRAME | MAN_STATUS_SETUP | MAN_STATUS_SETUP_WORLD_MATRIX);
    mGeneratorOptionFlag = mpGeneratorParam->GeneratorOptionFlag;
    if (!mpOwner->mBoundaryFlag) {
        rEffectList::EFL_PARAM_BOUNDARY* pBoundaryParam = mpGeneratorParam->getBoundaryParam();
        if (pBoundaryParam && mpGeneratorParam->BoundaryFlag) {
            mBoundaryFlag = mpGeneratorParam->BoundaryFlag;
            mBoundingRadius = pBoundaryParam->BoundingRadius;
            mBoundingDistanceSQ = pBoundaryParam->BoundingDistanceSQ;
            mBoundingBox = pBoundaryParam->BoundingBox;
        } else {
            mBoundaryFlag = 0;
        }
    } else {
        mBoundaryFlag = 0;
    }
    mLifeRateCurveFlag = (mGeneratorOptionFlag & rEffectList::GENERATOR_OPTION_FLAG_LIFE_CURVE) || sEffect::getInstance()->mLifeRateCurveFlag;
    mTimer = 0;
    if (mpParticleParam) {
        mDrawMode = mpParticleParam->DrawMode;
        mDrawPass = ::nEffect::convertDrawPass(mpParticleParam->EntryType);
        mColorCorrectType = mpParticleParam->ColorCorrectType;
        mParticleOptionFlag = mpParticleParam->ParticleOptionFlag;
        mPrimRotOptionFlag = mpParticleParam->RotOptionFlag;
        mOtDepthBiasFlag = mpParticleParam->OtDepthBiasFlag;
        if (!(mpOwner->mStatus & 128)) {
            mLightGroupFlag = mpParticleParam->LightGroupFlag;
        } else {
            mLightGroupFlag = 0;
        }
    } else {
        mParticleOptionFlag = 0;
        mPrimRotOptionFlag = 0;
        mDrawMode = 0;
        mDrawPass = nDraw::PASS_TRANSPARENT;
        mColorCorrectType = 0;
        mOtDepthBiasFlag = 0;
        mLightGroupFlag = 0;
    }
}

void cParticleManager::resetParam() {
    mParticleRandCtr = mStartRandCtr;
    mRandCtr = mParticleRandCtr;
}

void cParticleManager::restart() {
    mStatus = (mStatus & 0x7FFFFFF8u) | 7u;
    mRno = 0;
    mParticleRandCtr = mStartRandCtr;
    mRandCtr = mParticleRandCtr;
}

void cParticleManager::finish(bool Mode) {
    if (!Mode) {
        return;
    }
    mKeepHoldFlag = 0;
}

void cParticleManager::setup() {
    mTimeInterpolationRate = mpOwner->mTimeInterpolationRate;
    mIntTimeInterpolationRate = mpOwner->mIntTimeInterpolationRate;
}

bool cParticleManager::isDraw(cDraw* pDraw) const {
    if ((mStatus & MAN_STATUS_DRAW) && (mDrawMode & pDraw->getDrawMode())) {
        return !isCulling(pDraw);
    }
    return false;
}

bool cParticleManager::isCulling(cDraw* pDraw) const {
    if (mpOwner->mCullingGroup != 8) {
        if ((mpJoint->mWmat.pos() - ::nEffect::getCameraPos(pDraw)).lengthSq() > sEffect::getInstance()->getCullingDistSq(mpOwner->mCullingGroup)) {
            return true;
        }
    }
    if (((mBoundaryFlag & 1) || (mBoundaryFlag & 2) || (mBoundaryFlag & 4) || (mBoundaryFlag & 8)) && mpOwner->mBoundaryType != 2) {
        if (mBoundaryFlag & 4) {
            if (mBoundingDistanceSQ < (mpJoint->mWmat.pos() - ::nEffect::getCameraPos(pDraw)).lengthSq()) {
                return true;
            }
        }
        if (mBoundaryFlag & 1) {
            if (pDraw->intersectSphere(MtSphere(mpJoint->mWmat.pos(), mBoundingRadius * mpJoint->mLargestScale)) >= 0) {
                return false;
            }
        }
        if (mBoundaryFlag & 2) {
            MtAABB aabb(mBoundingBox.minpos * mpJoint->mLargestScale, mBoundingBox.maxpos * mpJoint->mLargestScale);
            aabb += mpJoint->mWmat.pos();
            if (pDraw->intersectAABB(aabb) >= 0) {
                return false;
            }
        }
        return (mBoundaryFlag & 3) != 0;
    }
    return false;
}

rSoundRequest* cParticleManager::getSoundRequest() const {
    if (mpResourceInfo != nullptr) {
        return mpResourceInfo->mpSoundRequest;
    } else {
        return nullptr;
    }
}

void cParticleManager::initRandCtr() {
    s32 randomNo;
    if (mpGeneratorParam->RandomNoNum <= 1) {
        randomNo = mpGeneratorParam->RandomNo[0];
    } else {
        randomNo = mpGeneratorParam->RandomNo[sEffect::getInstance()->getRandomU32(mpOwner->getStatus() & uBaseEffect::STATUS_EVENT) % mpGeneratorParam->RandomNoNum];
    }
    mStartRandCtr = randomNo < 0 ? sEffect::getInstance()->getRandomU32(mpOwner->getStatus() & uBaseEffect::STATUS_EVENT) & 0xfff : randomNo;
    mRandCtr = mParticleRandCtr = mStartRandCtr;
}

void cParticleManager::setRequest() {
    if (sEffect::getInstance()->mVibrationEnable && mpGeneratorParam->VibReqType != rEffectList::VIB_REQ_TYPE_NONE) {
        sVibration::VibFlag vibFlag(mpGeneratorParam->VibPad, mpGeneratorParam->VibCamera);
        if (mpGeneratorParam->VibReqType == rEffectList::VIB_REQ_TYPE_DEFAULT) {
            mVibrationId = sVibration::getInstance()->reqVib(mpGeneratorParam->VibListNo, mpGeneratorParam->VibPriority, vibFlag, mpResourceInfo->mpExtVibration);
        } else if (mpGeneratorParam->VibReqType == rEffectList::VIB_REQ_TYPE_VIEWPORT_POS) {
            mVibrationId = sVibration::getInstance()->reqVib(mpGeneratorParam->VibListNo, mpGeneratorParam->VibPriority, mpJoint->getWorldPos(), vibFlag, mpResourceInfo->mpExtVibration);
        } else if (mpGeneratorParam->VibReqType == rEffectList::VIB_REQ_TYPE_VIEWPORT_PARENT) {
            if (mpOwner->mpParent) {
                mVibrationId = sVibration::getInstance()->reqVib(mpGeneratorParam->VibListNo, mpGeneratorParam->VibPriority, mpOwner->mpParent, mpJoint->getParentNo(), vibFlag, mpResourceInfo->mpExtVibration);
            } else {
                mVibrationId = sVibration::getInstance()->reqVib(mpGeneratorParam->VibListNo, mpGeneratorParam->VibPriority, mpJoint->getWorldPos(), vibFlag, mpResourceInfo->mpExtVibration);
            }
        }
        if (mVibrationId != -1) {
            mStatus |= MAN_STATUS_REQUEST_VIB;
            if (mpGeneratorParam->VibOptionFlag & rEffectList::VIB_OPTION_FLAG_SYNCHRO_STOP) {
                mStatus |= MAN_STATUS_REQUEST_VIB_STOP;
            }
        }
    }
    rSoundRequest* pSoundRequest = mpResourceInfo ? mpResourceInfo->mpSoundRequest : nullptr;
    if (pSoundRequest) {
        mStatus |= MAN_STATUS_REQUEST_SE;
        mSeReqNo = mpGeneratorParam->SeReqNo;
        mSeOptionFlag = mpGeneratorParam->SeOptionFlag;
        mpOwner->requestSoundSe(this);
    }
}

u32 cParticleManager::getParticleLifeSize() const {
    switch (mLifeType - 1u) {
        case 0:
        {
            return 16;
        }
        case 1:
        {
            return 16;
        }
        case 2:
        {
            return 16;
        }
        case 3:
        {
            return 16;
        }
        case 4:
        {
            return 16;
        }
        case 5:
        {
            return 16;
        }
        case 6:
        {
            return 48;
        }
        case 7:
        {
            return 48;
        }
        default:
        {
            return 4;
        }
    }
}

__attribute__((weak)) void cParticleManager::initParticleLifeFrame(cParticle* pParticle, cParticleLifeFrame* pParticleLife) {
    DDON_STUB("cParticleManager::initParticleLifeFrame")
    /* stub */
}

u32 cParticleManager::getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex) const {
    switch (pIndex->RefType) {
    case 2:
        return mpOwner->getTimer();
    case 3:
        return (mpOwner->mpParentGenerator != nullptr ? mpOwner->mpParentGenerator : mpOwner)->getTimer();
    case 4:
        return sEffect::getInstance()->getTimer();
    default:
        return mTimer;
    }
}

void cParticleManager::initParticleLifeKeyframe(cParticle* pParticle, cParticleLifeKeyframe* pParticleLife) {
    rEffectList::EFL_LIFE_KEYFRAME* pLifeParam = reinterpret_cast<rEffectList::EFL_LIFE_KEYFRAME*>(mpLifeParam);
    pParticleLife->mVanishFrame = pLifeParam->VanishFrame.calcRange(getRand());
    switch (mpOwner->getLifeFrameVolume()) {
    case 0:
        pParticleLife->reductionLifeFrame(2);
        break;
    case 2:
        break;
    default:
        pParticleLife->reductionLifeFrame(1);
        break;
    }
    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_KEEP;
    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
    nEffect::KEYFRAME_INDEX* pIndex = pLifeParam->getKeyframeLifeRateParam();
    if (pIndex != nullptr) {
        pParticleLife->mLifeRateKeyframeRate = getRandF();
        pParticleLife->mLifeRate = MtMath::clampLT0(::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleLife->mLifeRateKeyframeRate));
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_LIFE_RATE);
        }
    } else {
        pParticleLife->mLifeRate = 0.0f;
    }
}

u32 cParticleManager::getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex, cParticle* pParticle) const {
    switch (pIndex->RefType) {
    case 1:
        return getTimer();
    case 2:
        return mpOwner->getTimer();
    case 3:
        return mpOwner->getParentGeneratorTimer();
    case 4:
        return sEffect::getInstance()->getTimer();
    default:
        return pParticle->getTimer();
    }
}

void cParticleManager::initParticleLifeHideframe(cParticle* pParticle, cParticleLifeFrame* pParticleLife) {
    rEffectList::EFL_LIFE_HIDEFRAME* pLifeParam = static_cast<rEffectList::EFL_LIFE_HIDEFRAME*>(mpLifeParam);
    pParticleLife->mAppearFrame = pLifeParam->AppearFrame.calcRange(getRand());
    nEffect::KEYFRAME_INDEX* pIndex = pLifeParam->getKeyframeKeepFrameParam();
    if (pIndex != nullptr) {
        pParticleLife->mKeepFrame = ::nEffect::calcKeyframeU32(pIndex, getKeyframeTimer(pIndex), getRand());
    } else {
        pParticleLife->mKeepFrame = pLifeParam->KeepFrame.calcRange(getRand());
    }
    pParticleLife->mVanishFrame = pLifeParam->VanishFrame.calcRange(getRand());
    switch (mpOwner->getLifeFrameVolume()) {
    case 0:
        pParticleLife->reductionLifeFrame(2);
        break;
    case 2:
        break;
    default:
        pParticleLife->reductionLifeFrame(1);
        break;
    }
    pParticleLife->mKeepHoldTimer = pLifeParam->KeepHoldFrame;
    pParticleLife->mKeepHoldFlag = mKeepHoldFlag;
    pParticleLife->mLifeTimer = pLifeParam->HideFrame.calcRange(getRand());
    if (!pParticleLife->mLifeTimer) {
        pParticleLife->mLifeTimer = 1;
    }
    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_HIDE;
    pParticleLife->mLifeRate = 0.0f;
}

void cParticleManager::initParticleLifeCurveframe(cParticle* pParticle, cParticleLifeCurveframe* pParticleLife) {
    rEffectList::EFL_LIFE_CURVEFRAME* pLifeParam = reinterpret_cast<rEffectList::EFL_LIFE_CURVEFRAME*>(mpLifeParam);
    pParticleLife->mLifeRateCurve = pLifeParam->LifeRateCurve;
    pParticleLife->mCurveTimer = 0;
    pParticleLife->mCurveFrame = pLifeParam->LifeRateFrame.calcRange(getRand());
    pParticleLife->mVanishFrame = pLifeParam->VanishFrame.calcRange(getRand());
    switch (mpOwner->getLifeFrameVolume()) {
    case 0:
        pParticleLife->reductionLifeFrame(2);
        break;
    case 2:
        break;
    default:
        pParticleLife->reductionLifeFrame(1);
        break;
    }
    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_KEEP;
    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
    pParticleLife->mLifeRate = pParticleLife->mLifeRateCurve.getValue(0.0f);
}

bool cParticleManager::moveParticleLifeFrame(cParticle* pParticle, cParticleLifeFrame* pParticleLife) {
    u32 particleFlag = pParticle->getFlag();
    if ((particleFlag & cParticle::PTCL_FLAG_KEEP_HOLD_OFF) != 0) {
        pParticleLife->mKeepHoldFlag = 0;
    }
    switch (pParticleLife->mLifeRno) {
        case cParticle::PTCL_LIFE_RNO_APPEAR:
            pParticleLife->mLifeTimer++;
            if (pParticleLife->mLifeTimer < pParticleLife->mAppearFrame) {
                pParticleLife->mLifeRate = static_cast<f32>(pParticleLife->mLifeTimer + 1) / (pParticleLife->mAppearFrame + 1);
            } else {
                pParticleLife->mLifeRate = 1.0f;
                if (pParticleLife->mKeepFrame != 0) {
                    pParticleLife->mLifeTimer = pParticleLife->mKeepFrame;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_KEEP;
                } else if (isKeepHold() && pParticleLife->mKeepHoldFlag) {
                    pParticleLife->mLifeTimer = 1;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_KEEP;
                } else if (pParticleLife->mVanishFrame != 0) {
                    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
                } else {
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
                }
            }
            if ((mStatus & MAN_STATUS_VANISH) != 0) {
                if (pParticleLife->mVanishFrame != 0) {
                    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
                } else {
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
                }
            }
            particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
            break;
        case cParticle::PTCL_LIFE_RNO_KEEP:
            if (isKeepHold() && pParticleLife->mKeepHoldFlag) {
                if (pParticleLife->mKeepHoldTimer != 0) {
                    pParticleLife->mKeepHoldTimer--;
                    if (pParticleLife->mKeepHoldTimer == 0) {
                        pParticleLife->mLifeTimer = 0;
                    }
                }
            } else {
                pParticleLife->mLifeTimer--;
            }
            if (pParticleLife->mLifeTimer == 0 || (mStatus & MAN_STATUS_VANISH) != 0) {
                if (pParticleLife->mVanishFrame != 0) {
                    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
                } else {
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
                }
            }
            break;
        case cParticle::PTCL_LIFE_RNO_VANISH:
            pParticleLife->mLifeTimer--;
            if (pParticleLife->mLifeTimer != 0) {
                pParticleLife->mLifeRate = static_cast<f32>(pParticleLife->mLifeTimer) / pParticleLife->mVanishFrame;
                particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
                break;
            }
            pParticleLife->mLifeRate = 0.0f;
            pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
        case cParticle::PTCL_LIFE_RNO_FINISH:
            particleFlag |= cParticle::PTCL_FLAG_KILL;
            break;
    }
    if ((particleFlag & cParticle::PTCL_FLAG_KILL) != 0) {
        return false;
    }
    pParticle->addFlag(particleFlag);
    return true;
}

bool cParticleManager::moveParticleLifeKeyframe(cParticle* pParticle, cParticleLifeKeyframe* pParticleLife) {
    u32 particleFlag = pParticle->getFlag();
    f32 vanishRate = 1.0f;
    switch (pParticleLife->mLifeRno) {
    case cParticle::PTCL_LIFE_RNO_KEEP:
        if (!isKeepHold() || (particleFlag & cParticle::PTCL_FLAG_KEEP_HOLD_OFF) != 0) {
            if (pParticleLife->mVanishFrame != 0) {
                pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
            } else {
                pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
            }
        }
        break;
    case cParticle::PTCL_LIFE_RNO_VANISH:
        --pParticleLife->mLifeTimer;
        if (pParticleLife->mLifeTimer != 0) {
            vanishRate = static_cast<f32>(pParticleLife->mLifeTimer) / static_cast<f32>(pParticleLife->mVanishFrame);
            particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
            break;
        }
        pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
    case cParticle::PTCL_LIFE_RNO_FINISH:
        particleFlag |= cParticle::PTCL_FLAG_KILL;
        vanishRate = 0.0f;
        break;
    }
    nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<rEffectList::EFL_LIFE_KEYFRAME*>(mpLifeParam)->getKeyframeLifeRateParam();
    if (pIndex != nullptr) {
        if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_LIFE_RATE) != 0) {
            u32 frame = getKeyframeTimer(pIndex, pParticle);
            pParticleLife->mLifeRate = vanishRate * ::nEffect::calcKeyframeF32(pIndex, frame, pParticleLife->mLifeRateKeyframeRate);
            if (pParticleLife->mLifeRate < 0.0f) {
                pParticleLife->mLifeRate = 0.0f;
            }
            particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
            if (!pIndex->LoopFlag) {
                if (frame >= pIndex->getKeyframeFrame(sizeof(nEffect::KEYFRAME_F32), pIndex->KeyframeNum - 1) && pParticleLife->mLifeRate == 0.0f) {
                    particleFlag |= cParticle::PTCL_FLAG_KILL;
                }
            }
        }
    } else {
        pParticleLife->mLifeRate = 0.0f;
        particleFlag |= cParticle::PTCL_FLAG_KILL;
    }
    if ((particleFlag & cParticle::PTCL_FLAG_KILL) != 0) {
        return false;
    }
    pParticle->addFlag(particleFlag);
    return true;
}

bool cParticleManager::moveParticleLifeHideframe(cParticle* pParticle, cParticleLifeFrame* pParticleLife) {
    u32 particleFlag = pParticle->getFlag();
    if ((particleFlag & cParticle::PTCL_FLAG_KEEP_HOLD_OFF) != 0) {
        pParticleLife->mKeepHoldFlag = 0;
    }
    switch (pParticleLife->mLifeRno) {
        case cParticle::PTCL_LIFE_RNO_HIDE:
            pParticleLife->mLifeTimer--;
            if (pParticleLife->mLifeTimer == 0) {
                if (pParticleLife->mAppearFrame != 0) {
                    pParticleLife->mLifeTimer = 0;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_APPEAR;
                    pParticleLife->mLifeRate = 1.0f / (pParticleLife->mAppearFrame + 1);
                } else {
                                        if (pParticleLife->mKeepFrame != 0) {
                        pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_KEEP;
                        pParticleLife->mLifeTimer = pParticleLife->mKeepFrame;
                    } else {
                        pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                        pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
                        if (pParticleLife->mLifeTimer == 0) {
                            pParticleLife->mLifeTimer = 1;
                        }
                    }
                    pParticleLife->mLifeRate = 1.0f;
                }
            }
            particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
            break;
        case cParticle::PTCL_LIFE_RNO_APPEAR:
            pParticleLife->mLifeTimer++;
            if (pParticleLife->mLifeTimer < pParticleLife->mAppearFrame) {
                pParticleLife->mLifeRate = static_cast<f32>(pParticleLife->mLifeTimer + 1) / (pParticleLife->mAppearFrame + 1);
            } else {
                pParticleLife->mLifeRate = 1.0f;
                if (pParticleLife->mKeepFrame != 0) {
                    pParticleLife->mLifeTimer = pParticleLife->mKeepFrame;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_KEEP;
                } else if (isKeepHold() && pParticleLife->mKeepHoldFlag) {
                    pParticleLife->mLifeTimer = 1;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_KEEP;
                } else if (pParticleLife->mVanishFrame != 0) {
                    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
                } else {
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
                }
            }
            if ((mStatus & MAN_STATUS_VANISH) != 0) {
                if (pParticleLife->mVanishFrame != 0) {
                    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
                } else {
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
                }
            }
            particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
            break;
        case cParticle::PTCL_LIFE_RNO_KEEP:
            if (isKeepHold() && pParticleLife->mKeepHoldFlag) {
                if (pParticleLife->mKeepHoldTimer != 0) {
                    pParticleLife->mKeepHoldTimer--;
                    if (pParticleLife->mKeepHoldTimer == 0) {
                        pParticleLife->mLifeTimer = 0;
                    }
                }
            } else {
                pParticleLife->mLifeTimer--;
            }
            if (pParticleLife->mLifeTimer == 0 || (mStatus & MAN_STATUS_VANISH) != 0) {
                if (pParticleLife->mVanishFrame != 0) {
                    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
                } else {
                    pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
                }
            }
            break;
        case cParticle::PTCL_LIFE_RNO_VANISH:
            pParticleLife->mLifeTimer--;
            if (pParticleLife->mLifeTimer != 0) {
                pParticleLife->mLifeRate = static_cast<f32>(pParticleLife->mLifeTimer) / pParticleLife->mVanishFrame;
                particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
                break;
            }
            pParticleLife->mLifeRate = 0.0f;
            pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
        case cParticle::PTCL_LIFE_RNO_FINISH:
            particleFlag |= cParticle::PTCL_FLAG_KILL;
            break;
    }
    if ((particleFlag & cParticle::PTCL_FLAG_KILL) != 0) {
        return false;
    }
    pParticle->addFlag(particleFlag);
    return true;
}

bool cParticleManager::moveParticleLifeCurveframe(cParticle* pParticle, cParticleLifeCurveframe* pParticleLife) {
    u32 particleFlag = pParticle->getFlag();
    f32 vanishRate = 1.0f;
    switch (pParticleLife->mLifeRno) {
    case cParticle::PTCL_LIFE_RNO_KEEP:
        if (mKeepHoldFlag == 0 || (particleFlag & cParticle::PTCL_FLAG_KEEP_HOLD_OFF) != 0) {
            if (pParticleLife->mVanishFrame != 0) {
                pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_VANISH;
            } else {
                pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
            }
        }
        break;
    case cParticle::PTCL_LIFE_RNO_VANISH:
        --pParticleLife->mLifeTimer;
        if (pParticleLife->mLifeTimer != 0) {
            vanishRate = static_cast<f32>(pParticleLife->mLifeTimer) / static_cast<f32>(pParticleLife->mVanishFrame);
            particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
        } else {
            pParticleLife->mLifeRno = cParticle::PTCL_LIFE_RNO_FINISH;
            particleFlag |= cParticle::PTCL_FLAG_KILL;
            vanishRate = 0.0f;
        }
        break;
    case cParticle::PTCL_LIFE_RNO_FINISH:
        particleFlag |= cParticle::PTCL_FLAG_KILL;
        vanishRate = 0.0f;
        break;
    }
    ++pParticleLife->mCurveTimer;
    pParticleLife->mLifeRate = vanishRate * pParticleLife->mLifeRateCurve.getValue(static_cast<f32>(pParticleLife->mCurveTimer) / static_cast<f32>(pParticleLife->mCurveFrame));
    if (pParticleLife->mLifeRate < 0.0f) {
        pParticleLife->mLifeRate = 0.0f;
    }
    particleFlag |= cParticle::PTCL_FLAG_UPDATE_LIFE;
    if (!pParticleLife->mLifeRateCurve.getLoopFlag()) {
        if (pParticleLife->mCurveTimer >= pParticleLife->mCurveFrame && pParticleLife->mLifeRate == 0.0f) {
            particleFlag |= cParticle::PTCL_FLAG_KILL;
        }
    } else {
        if (pParticleLife->mCurveTimer >= pParticleLife->mCurveFrame) {
            pParticleLife->mCurveTimer = pParticleLife->mCurveTimer % pParticleLife->mCurveFrame;
        }
    }
    if ((particleFlag & cParticle::PTCL_FLAG_KILL) != 0) {
        return false;
    }
    pParticle->addFlag(particleFlag);
    return true;
}

u32 cParticleManager::getRemainderLifeFrame(cParticleLifeCommon* pParticleLifeCommon) const {
    u32 frame = 0xffffffff;
    switch (mLifeType) {
    case rEffectList::LIFE_TYPE_FRAME_ALPHA:
    case rEffectList::LIFE_TYPE_FRAME_COLOR:
    case rEffectList::LIFE_TYPE_HIDEFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_HIDEFRAME_COLOR: {
        cParticleLifeFrame* pParticleLife = static_cast<cParticleLifeFrame*>(pParticleLifeCommon);
        if (mKeepHoldFlag && pParticleLife->mKeepHoldFlag) {
            break;
        }
        switch (pParticleLife->mLifeRno) {
        case cParticle::PTCL_LIFE_RNO_HIDE:
            frame = pParticleLife->mLifeTimer + pParticleLife->mAppearFrame + pParticleLife->mKeepFrame + pParticleLife->mVanishFrame;
            break;
        case cParticle::PTCL_LIFE_RNO_APPEAR:
            frame = pParticleLife->mAppearFrame - pParticleLife->mLifeTimer + pParticleLife->mKeepFrame + pParticleLife->mVanishFrame;
            break;
        case cParticle::PTCL_LIFE_RNO_KEEP:
            frame = pParticleLife->mLifeTimer + pParticleLife->mVanishFrame;
            break;
        case cParticle::PTCL_LIFE_RNO_VANISH:
            frame = pParticleLife->mLifeTimer;
            break;
        default:
            frame = 0;
            break;
        }
        break;
    }
    }
    return frame;
}

void cParticleManager::updateLevelCorrection() {
    if (mpParticleParam == nullptr) {
        return;
    }
    rEffectList::EFL_PARAM_LEVEL_CORRECTION* pLevelCorrectionParam = mpParticleParam->getLevelCorrectionParam();
    if (pLevelCorrectionParam == nullptr) {
        return;
    }
    nEffect::KEYFRAME_INDEX* pIndex = pLevelCorrectionParam->KeyframeRangeParamOffset != 0 ? reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLevelCorrectionParam->KeyframeRangeParamOffset) : nullptr;
    if (pIndex != nullptr) {
        u32 frame = correctKeyframeTimer(pIndex);
        pLevelCorrectionParam->LevelMin = ::nEffect::calcKeyframeF32(pIndex, frame, 0.0f);
        pLevelCorrectionParam->LevelMax = ::nEffect::calcKeyframeF32(pIndex, frame, 1.0f);
        if (pLevelCorrectionParam->LevelMin < 0.0f) {
            pLevelCorrectionParam->LevelMin = 0.0f;
        } else if (pLevelCorrectionParam->LevelMin > 1.0f) {
            pLevelCorrectionParam->LevelMin = 1.0f;
        }
        if (pLevelCorrectionParam->LevelMax < pLevelCorrectionParam->LevelMin) {
            pLevelCorrectionParam->LevelMax = pLevelCorrectionParam->LevelMin;
        } else if (pLevelCorrectionParam->LevelMax > 1.0f) {
            pLevelCorrectionParam->LevelMax = 1.0f;
        }
    }
}

u32 cParticleManager::updateBoundaryControl() {
    if (mBoundaryFlag && mpOwner->getBoundaryType() && !(mpOwner->getStatus() & uBaseEffect::STATUS_INIT)) {
        bool clipFlag = true;
        u32 drawView = mpOwner->getDrawView();
        for (u32 ctr = 0; ctr < 8; ctr++) {
            if (sCamera::getInstance()->getCamera(static_cast<sCamera::VIEWPORT_NO>(ctr)) == nullptr) {
                continue;
            }
            if (drawView & (1u << ctr)) {
                if (!isBoundaryCulling(ctr)) {
                    clipFlag = false;
                    break;
                }
            }
        }
        switch (mpOwner->getBoundaryType()) {
        case 1:
            if (clipFlag && (!isFinish() || isKeepHold())) {
                mStatus &= ~MAN_STATUS_PARTICLE_MOVE;
                return 1;
            }
            mStatus |= MAN_STATUS_PARTICLE_MOVE;
            return 0;
        case 2:
            mStatus |= MAN_STATUS_PARTICLE_MOVE;
            if (clipFlag) {
                return 2;
            }
            break;
        case 3:
            mStatus |= MAN_STATUS_PARTICLE_MOVE;
            if (clipFlag) {
                return 3;
            }
            break;
        }
        return 0;
    }
    if (mpOwner->getBoundaryResult() == 1 && (!isFinish() || isKeepHold())) {
        mStatus &= ~MAN_STATUS_PARTICLE_MOVE;
        return 1;
    }
    mStatus |= MAN_STATUS_PARTICLE_MOVE;
    return 4;
}

bool cParticleManager::isBoundaryCulling(u32 ViewportNo) const {
    if (mBoundaryFlag & rEffectList::BOUNDARY_DIST) {
        uCamera* pCamera = sCamera::getInstance()->getCamera(static_cast<sCamera::VIEWPORT_NO>(ViewportNo));
        if (pCamera != nullptr) {
            if ((getWorldPos() - pCamera->getWorldPosFast()).lengthSq() > mBoundingDistanceSQ) {
                return true;
            }
        }
    }
    if (mBoundaryFlag & rEffectList::BOUNDARY_SPHERE) {
        if (sCamera::getInstance()->isDispSphere(static_cast<sCamera::VIEWPORT_NO>(ViewportNo), MtSphere(getWorldPos(), mBoundingRadius * getLargestScale()))) {
            return false;
        }
    }
    if (mBoundaryFlag & rEffectList::BOUNDARY_AABB) {
        MtAABB aabb(mBoundingBox.minpos * getLargestScale(), mBoundingBox.maxpos * getLargestScale());
        aabb += getWorldPos();
        if (sCamera::getInstance()->isDispAABB(static_cast<sCamera::VIEWPORT_NO>(ViewportNo), aabb)) {
            return false;
        }
    }
    return (mBoundaryFlag & (rEffectList::BOUNDARY_SPHERE | rEffectList::BOUNDARY_AABB)) != 0;
}

s32 cParticleManager::setPrimEnv(cDraw* pDraw, cPrim* pPrim) {
    extern const s32 elf_DEPTH_FRONT __asm__("_ZN5nPrim11DEPTH_FRONTE");
    extern const s32 elf_DEPTH_BACK __asm__("_ZN5nPrim10DEPTH_BACKE");
    extern const s32 elf_DEPTH_AUTO_CALC __asm__("_ZN5nPrim15DEPTH_AUTO_CALCE");
    if (mpParticleParam->LevelCorrectionParamOffset != 0) {
        rEffectList::EFL_PARAM_LEVEL_CORRECTION* pLevelCorrectionParam = mpParticleParam->getLevelCorrectionParam();
        pPrim->setLvCorrection(pLevelCorrectionParam->LevelMin, pLevelCorrectionParam->LevelMax, pLevelCorrectionParam->Attenuation, pLevelCorrectionParam->Color);
    }
    if (mLightGroupFlag != 0) {
        pPrim->setLight(mpJoint->getWorldPos(), mLightGroupFlag);
    }
    if (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_OT_DEPTH) {
        return elf_DEPTH_AUTO_CALC;
    }
    if (pPrim->getDispLevel() == nDraw::PASS_OVERLAP) {
        return elf_DEPTH_BACK;
    }
    if (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_OT_FIX) {
        return mpParticleParam->FixOtDepth;
    }
    MtVector3 depthPos = (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_OT_UNIT) ? mpOwner->mPos : mpJoint->getWorldPos();
    if (mOtDepthBiasFlag) {
        depthPos -= MtVector3(pDraw->getViewInverseMat().m[2]) * mpParticleParam->OtDepthBias;
    }
    s32 otDepth = pPrim->calcDepthOrder(depthPos);
    if (otDepth >= elf_DEPTH_FRONT || (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_NO_CLIP)) {
        otDepth -= mpOwner->mDrawDepthBias >> 12;
        if (otDepth < elf_DEPTH_FRONT) {
            otDepth = elf_DEPTH_FRONT;
        } else if (otDepth > elf_DEPTH_BACK) {
            otDepth = elf_DEPTH_BACK;
        }
    }
    return otDepth;
}

s32 cParticleManager::setPrimEnv(cDraw* pDraw) {
    extern const s32 elf_DEPTH_BACK __asm__("_ZN5nPrim10DEPTH_BACKE");
    if (mpParticleParam->LevelCorrectionParamOffset != 0 && mpContext != nullptr) {
        rEffectList::EFL_PARAM_LEVEL_CORRECTION* pLevelCorrectionParam = mpParticleParam->getLevelCorrectionParam();
        mpContext->setLvCorrection(pDraw, sGpuParticle::Context::LvCorrection(
            pLevelCorrectionParam->LevelMin, pLevelCorrectionParam->LevelMax, pLevelCorrectionParam->Attenuation, pLevelCorrectionParam->Color));
    }
    if (mDrawPass == 15) {
        return 0;
    }
    if (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_OT_FIX) {
        return elf_DEPTH_BACK - mpParticleParam->FixOtDepth;
    }
    MtVector3 depthPos = (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_OT_UNIT) ? mpOwner->mPos : mpJoint->getWorldPos();
    if (mOtDepthBiasFlag) {
        depthPos -= MtVector3(pDraw->getViewInverseMat().m[2]) * mpParticleParam->OtDepthBias;
    }
    const MtMatrix& vm = pDraw->getViewMat();
    s32 depth = static_cast<s32>(-(depthPos.x * vm.m[0].z + depthPos.y * vm.m[1].z + depthPos.z * vm.m[2].z + vm.m[3].z));
        depth = depth > 0x7fff ? 0x7fff : depth;
    s32 otDepth = ((0x7fff - (depth > 0 ? depth : 0)) << 12) >> 12;
    if (otDepth > 0x7fff) {
        if (!(mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_NO_CLIP)) {
            return -1;
        }
        otDepth = elf_DEPTH_BACK;
    }
    otDepth += mpOwner->mDrawDepthBias >> 12;
    if (otDepth >= 0x7fff) {
        return elf_DEPTH_BACK;
    }
    if (otDepth < 0) {
        otDepth = 0;
    }
    return otDepth;
}

bool cParticleManager::setCullingParam(rEffectList::EFL_PARAM_CULLING* pDesParam, rEffectList::EFL_PARAM_CULLING* pOrgParam) {
        if (pOrgParam != nullptr) {
            *pDesParam = *pOrgParam;
        } else {
            *pDesParam = *mpParticleParam->getCullingParam();
        }
        if ((pDesParam->CullingFlag & rEffectList::CULLING_FLAG_OCCLUSION) && !sEffect::getInstance()->isOcclusionParticleDraw()) {
        return false;
    }
    return true;
}

u32 cParticleManager::correctKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex, cParticle* pParticle) const {
    u32 frame = getKeyframeTimer(pIndex, pParticle);
    if (frame != 0 && pIndex->RefType != 0) {
        --frame;
    }
    return frame;
}

MtVector3 cParticleManager::calcGeneratorKeyframeVector(nEffect::KEYFRAME_INDEX* pIndex, const MtFloat3& Rate) {
    u32 frame = correctKeyframeTimer(pIndex);
    if (pIndex->RefType == 2 && (mpOwner->getStatus() & uBaseEffect::STATUS_TIMER_CONTROL)) {
        return ::nEffect::calcKeyframeVector3(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame, Rate, nullptr);
    }
    frame += mpOwner->getLoopNum();
    MtVector3 vec0 = ::nEffect::calcKeyframeVector3(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame, Rate, nullptr);
    MtVector3 vec1 = ::nEffect::calcKeyframeVector3(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame + 1, Rate, nullptr);
    return vec0 + (vec1 - vec0) * mpOwner->getTimeInterpolationRate();
}

MtColor cParticleManager::calcGeneratorKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Rate) {
    u32 frame = correctKeyframeTimer(pIndex);
    if (pIndex->RefType == 2 && (mpOwner->getStatus() & uBaseEffect::STATUS_TIMER_CONTROL)) {
        return ::nEffect::calcKeyframeColor(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame, Rate);
    }
    frame += mpOwner->getLoopNum();
    MtColor color0 = ::nEffect::calcKeyframeColor(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame, Rate);
    MtColor color1 = ::nEffect::calcKeyframeColor(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame + 1, Rate);
    return MtColor::lerp(color0, color1, mpOwner->getTimeInterpolationRate());
}

f32 cParticleManager::calcGeneratorKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, f32 Rate) {
    u32 frame = correctKeyframeTimer(pIndex);
    if (pIndex->RefType == 2 && (mpOwner->getStatus() & uBaseEffect::STATUS_TIMER_CONTROL)) {
        return ::nEffect::calcKeyframeF32(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame, Rate);
    }
    frame += mpOwner->getLoopNum();
    f32 v0 = ::nEffect::calcKeyframeF32(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame, Rate);
    f32 v1 = ::nEffect::calcKeyframeF32(pIndex->KeyframeNum, pIndex->getKeyframeParam(), pIndex->LoopFlag, pIndex->InpType, frame + 1, Rate);
    return v0 + (v1 - v0) * mpOwner->getTimeInterpolationRate();
}

const MtDTI& cParticleManager::getDTI() const {
    return cParticleManager::DTI;
}

bool cParticleManager::setParticleBuff(u8* pBuff) {
    mpParticleBuff = pBuff;
    return true;
}

u32 cParticleManager::getParticleNum() const {
    return 0;
}

u32 cParticleManager::getParticleMoveNum() const {
    return 0;
}

bool cParticleManager::allocMemory() {
    return true;
}

inline u32 cEffectJoint::correctKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex) const {
    // unproven
    u32 frame = getKeyframeTimer(pIndex);
    if (frame != 0 && pIndex->RefType != 1) {
        --frame;
    }
    return frame;
}

inline u32 cEffectJoint::getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex) const {
    // unproven
    switch (pIndex->RefType) {
    case 2:
        return mpOwner->getTimer();
    case 3:
        return mpOwner->getParentGeneratorTimer();
    case 4:
        return sEffect::getInstance()->getTimer();
    default:
        return getTimer();
    }
}

inline u32 cParticleManager::correctKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex) const {
    u32 frame = getKeyframeTimer(pIndex);
    if (frame != 0 && pIndex->RefType != 1) {
        --frame;
    }
    return frame;
}

