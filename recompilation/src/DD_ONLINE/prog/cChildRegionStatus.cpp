// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cChildRegionStatus.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "nRegionStatus.h"
#include "rRegionStatusParam.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cChildRegionStatus::getDTI() const {
    return cChildRegionStatus::DTI;
}

void* cChildRegionStatus::operator new(size_t sz, u32 align) {
    return cChildRegionStatus::getAllocator()->memAlloc(sz, align, cChildRegionStatus::DTI.getID());
}

cChildRegionStatus::cChildRegionStatus() {
    mNo = 0;
    for (u32 i = 0; i < 2; i++) {
        mParentNo[i] = 0;
    }
    for (u32 i = 0; i < 4; i++) {
        mAttackTolerance[i] = 1.0f;
    }
    for (u32 i = 0; i < 7; i++) {
        mMagicTolerance[i] = 1.0f;
    }
    mMagicTolerance[0] = 0.0f;
    mShrinkAdj = 1.0f;
    mBlowAdj = 1.0f;
    mDownAdj = 1.0f;
    mOcdAdj = 1.0f;
    mRageShrinkAdj = 1.0f;
    for (u32 i = 0; i < 4; i++) {
        mShrinkDamageRatePhys[i] = 1.0f;
    }
    for (u32 i = 0; i < 7; i++) {
        mShrinkDamageRateMagic[i] = 1.0f;
    }
    for (u32 i = 0; i < 4; i++) {
        mBlowDamageRatePhys[i] = 1.0f;
    }
    for (u32 i = 0; i < 7; i++) {
        mBlowDamageRateMagic[i] = 1.0f;
    }
    for (u32 i = 0; i < 4; i++) {
        mDownDamageRatePhys[i] = 1.0f;
    }
    for (u32 i = 0; i < 7; i++) {
        mDownDamageRateMagic[i] = 1.0f;
    }
    for (u32 i = 0; i < 4; i++) {
        mShakeAdjPhys[i] = 1.0f;
    }
    for (u32 i = 0; i < 7; i++) {
        mShakeAdjMagic[i] = 1.0f;
    }
    mShakeAdjMagic[0] = 0.0f;
    mShakeAdjShake = 1.0f;
    mHitStopAdj = 1.0f;
    mHitSlowAdj = 1.0f;
    mHitStopDefenceAttr = 0;
    mSurface = 0;
    mIsClimbBonus = false;
    mIsDownWeakRegion = false;
    mCorePointType = nRegionStatus::CORE_POINT_NONE;
    mCorePointID = -1;
    mCoreJointNo = -1;
    mCoreJointOffset = MtVector3::Zero;
    mCoreEpvIndex = -1;
    mCoreEpvElementNo = -1;
    for (u32 i = 0; i < 4; i++) {
        mAttackReactionType[i] = 1;
    }
    for (u32 i = 0; i < 7; i++) {
        mIsElementWeakRegion[i] = false;
    }
}

void cChildRegionStatus::update() {
}

void cChildRegionStatus::setParamFromRes(cChildRegionStatusParam* paramRes) {
    if (paramRes == nullptr) {
        return;
    }
    mNo = paramRes->mNo;
    mParentNo[0] = paramRes->mParentNo[0];
    mParentNo[1] = paramRes->mParentNo[1];
    mAttackTolerance[0] = paramRes->mAttackTolerance[0];
    mAttackTolerance[1] = paramRes->mAttackTolerance[1];
    mAttackTolerance[2] = paramRes->mAttackTolerance[2];
    mAttackTolerance[3] = paramRes->mAttackTolerance[3];
    mMagicTolerance[0] = paramRes->mMagicTolerance[0];
    mMagicTolerance[1] = paramRes->mMagicTolerance[1];
    mMagicTolerance[2] = paramRes->mMagicTolerance[2];
    mMagicTolerance[3] = paramRes->mMagicTolerance[3];
    mMagicTolerance[4] = paramRes->mMagicTolerance[4];
    mMagicTolerance[5] = paramRes->mMagicTolerance[5];
    mMagicTolerance[6] = paramRes->mMagicTolerance[6];
    mShrinkAdj = paramRes->mShrinkAdj;
    mBlowAdj = paramRes->mBlowAdj;
    mDownAdj = paramRes->mDownAdj;
    mOcdAdj = paramRes->mOcdAdj;
    mRageShrinkAdj = paramRes->mRageShrinkAdj;
    mShakeAdjPhys[0] = paramRes->mShakeAdjPhys[0];
    mShakeAdjPhys[1] = paramRes->mShakeAdjPhys[1];
    mShakeAdjPhys[2] = paramRes->mShakeAdjPhys[2];
    mShakeAdjPhys[3] = paramRes->mShakeAdjPhys[3];
    mShakeAdjMagic[0] = paramRes->mShakeAdjMagic[0];
    mShakeAdjMagic[1] = paramRes->mShakeAdjMagic[1];
    mShakeAdjMagic[2] = paramRes->mShakeAdjMagic[2];
    mShakeAdjMagic[3] = paramRes->mShakeAdjMagic[3];
    mShakeAdjMagic[4] = paramRes->mShakeAdjMagic[4];
    mShakeAdjMagic[5] = paramRes->mShakeAdjMagic[5];
    mShakeAdjMagic[6] = paramRes->mShakeAdjMagic[6];
    mShrinkDamageRatePhys[0] = paramRes->mShrinkDamageRatePhys[0];
    mShrinkDamageRatePhys[1] = paramRes->mShrinkDamageRatePhys[1];
    mShrinkDamageRatePhys[2] = paramRes->mShrinkDamageRatePhys[2];
    mShrinkDamageRatePhys[3] = paramRes->mShrinkDamageRatePhys[3];
    mShrinkDamageRateMagic[0] = paramRes->mShrinkDamageRateMagic[0];
    mShrinkDamageRateMagic[1] = paramRes->mShrinkDamageRateMagic[1];
    mShrinkDamageRateMagic[2] = paramRes->mShrinkDamageRateMagic[2];
    mShrinkDamageRateMagic[3] = paramRes->mShrinkDamageRateMagic[3];
    mShrinkDamageRateMagic[4] = paramRes->mShrinkDamageRateMagic[4];
    mShrinkDamageRateMagic[5] = paramRes->mShrinkDamageRateMagic[5];
    mShrinkDamageRateMagic[6] = paramRes->mShrinkDamageRateMagic[6];
    mBlowDamageRatePhys[0] = paramRes->mBlowDamageRatePhys[0];
    mBlowDamageRatePhys[1] = paramRes->mBlowDamageRatePhys[1];
    mBlowDamageRatePhys[2] = paramRes->mBlowDamageRatePhys[2];
    mBlowDamageRatePhys[3] = paramRes->mBlowDamageRatePhys[3];
    mBlowDamageRateMagic[0] = paramRes->mBlowDamageRateMagic[0];
    mBlowDamageRateMagic[1] = paramRes->mBlowDamageRateMagic[1];
    mBlowDamageRateMagic[2] = paramRes->mBlowDamageRateMagic[2];
    mBlowDamageRateMagic[3] = paramRes->mBlowDamageRateMagic[3];
    mBlowDamageRateMagic[4] = paramRes->mBlowDamageRateMagic[4];
    mBlowDamageRateMagic[5] = paramRes->mBlowDamageRateMagic[5];
    mBlowDamageRateMagic[6] = paramRes->mBlowDamageRateMagic[6];
    mDownDamageRatePhys[0] = paramRes->mDownDamageRatePhys[0];
    mDownDamageRatePhys[1] = paramRes->mDownDamageRatePhys[1];
    mDownDamageRatePhys[2] = paramRes->mDownDamageRatePhys[2];
    mDownDamageRatePhys[3] = paramRes->mDownDamageRatePhys[3];
    mDownDamageRateMagic[0] = paramRes->mDownDamageRateMagic[0];
    mDownDamageRateMagic[1] = paramRes->mDownDamageRateMagic[1];
    mDownDamageRateMagic[2] = paramRes->mDownDamageRateMagic[2];
    mDownDamageRateMagic[3] = paramRes->mDownDamageRateMagic[3];
    mDownDamageRateMagic[4] = paramRes->mDownDamageRateMagic[4];
    mDownDamageRateMagic[5] = paramRes->mDownDamageRateMagic[5];
    mDownDamageRateMagic[6] = paramRes->mDownDamageRateMagic[6];
    mShakeAdjPhys[0] = paramRes->mShakeAdjPhys[0];
    mShakeAdjPhys[1] = paramRes->mShakeAdjPhys[1];
    mShakeAdjPhys[2] = paramRes->mShakeAdjPhys[2];
    mShakeAdjPhys[3] = paramRes->mShakeAdjPhys[3];
    mShakeAdjShake = paramRes->mShakeAdjShake;
    mHitStopAdj = paramRes->mHitStopAdj;
    mHitSlowAdj = paramRes->mHitSlowAdj;
    mHitStopDefenceAttr = paramRes->mHitStopDefenceAttr;
    mSurface = paramRes->mSurface;
    mIsClimbBonus = paramRes->mIsClimbBonus;
    mIsDownWeakRegion = paramRes->mIsDownWeakRegion;
    mCorePointType = static_cast<nRegionStatus::CORE_POINT_TYPE>(paramRes->mCorePointType);
    mCorePointID = paramRes->mCorePointID;
    mCoreJointNo = paramRes->mCoreJointNo;
    mCoreJointOffset.x = paramRes->mCoreJointOffset.x;
    mCoreJointOffset.y = paramRes->mCoreJointOffset.y;
    mCoreJointOffset.z = paramRes->mCoreJointOffset.z;
    mCoreJointOffset.pad_ = 0.0f;
    mCoreEpvIndex = paramRes->mCoreEpvIndex;
    mCoreEpvElementNo = paramRes->mCoreEpvElementNo;
    mAttackReactionType[0] = paramRes->mAttackReactionType[0];
    mAttackReactionType[1] = paramRes->mAttackReactionType[1];
    mAttackReactionType[2] = paramRes->mAttackReactionType[2];
    mAttackReactionType[3] = paramRes->mAttackReactionType[3];
    mIsElementWeakRegion[0] = paramRes->mIsElementWeakRegion[0];
    mIsElementWeakRegion[1] = paramRes->mIsElementWeakRegion[1];
    mIsElementWeakRegion[2] = paramRes->mIsElementWeakRegion[2];
    mIsElementWeakRegion[3] = paramRes->mIsElementWeakRegion[3];
    mIsElementWeakRegion[4] = paramRes->mIsElementWeakRegion[4];
    mIsElementWeakRegion[5] = paramRes->mIsElementWeakRegion[5];
    mIsElementWeakRegion[6] = paramRes->mIsElementWeakRegion[6];
}

inline cChildRegionStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cChildRegionStatus::MyDTI cChildRegionStatus::DTI("cChildRegionStatus", &::MtObject::DTI, 352ul, 0u, 0u);

MtObject* cChildRegionStatus::MyDTI::newInstance() const {
    return new (16u) cChildRegionStatus;
}

