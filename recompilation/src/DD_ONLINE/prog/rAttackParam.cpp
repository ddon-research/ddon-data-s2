// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rAttackParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cAttackParam>::allocData(unsigned int);
#endif

const MtDTI& cAttackParam::getDTI() const {
    return cAttackParam::DTI;
}

void* cAttackParam::operator new(size_t sz, u32 align) {
    return cAttackParam::getAllocator()->memAlloc(sz, align, cAttackParam::DTI.getID());
}

cAttackParam::cAttackParam() {
    mAttackType2 = 0;
    mIndex = 0;
    mPhysAttack2 = 0;
    mPhysAttackRate = 0.0f;
    mWeaponBadStatusRate = 1.0f;
    mIsPhysAttackOnly = false;
    mMgcAttack2 = 0;
    mMgcAttackRate = 0.0f;
    mElementType2 = 1;
    mElement = 0.0f;
    mShrinkRate = 1.0f;
    mShrinkType2 = 1;
    mBlowRate = 1.0f;
    mBlowType2 = 1;
    mDownRate = 1.0f;
    mShakesRate = 0.0f;
    mClimbAttackFlag2 = 0;
    mClimbBonusRate = 1.0f;
    mSPReactionType2 = 0;
    mStaminaUp = 0.0f;
    mStaminaUpRate = 0.0f;
    mHpUp = 0.0f;
    mHpUpRate = 0.0f;
    mClimbBonusRateShake = 0.0f;
    mClimbBonusRateDown = 0.0f;
    mClimbBonusRateShrink = 0.0f;
    mClimbBonusRateBlow = 0.0f;
    mWindReactionLv2 = 1;
    mWindReactionSpeedY = 0.0f;
    mWindReactionGravityY = 0.0f;
    mWindReactionSpeedZ = 0.0f;
    mWindReactionAccelerateZ = 0.0f;
    mRangeType2 = 1;
    mHitStopFlag2 = 0;
    mDamageFlag = 0;
    mHitSlowRate = 0.0f;
    mDamageAngle = 0.0f;
    mWork2 = 0;
    mAttackID = 0;
    mHitStopTime = 0.0f;
    mGroundShrinkLv2 = 1;
    mGroundShrinkSpeedZ = 5.0f;
    mGroundShrinkAccelerateZ = -0.1f;
    mGroundShrinkSpeedY = 0.0f;
    mGroundShrinkGravityY = -2.0f;
    mAirShrinkLv2 = 1;
    mAirShrinkSpeedZ = 5.0f;
    mAirShrinkAccelerateZ = 0.0f;
    mAirShrinkSpeedY = 5.0f;
    mAirShrinkGravityY = -2.0f;
    mGroundBlowLv2 = 1;
    mGroundBlowSpeedZ = 20.0f;
    mGroundBlowAccelerateZ = -1.0f;
    mGroundBlowSpeedY = 0.0f;
    mGroundBlowGravityY = -2.0f;
    mAirBlowLv2 = 1;
    mAirBlowSpeedZ = 20.0f;
    mAirBlowAccelerateZ = -1.0f;
    mAirBlowSpeedY = 20.0f;
    mAirBlowGravityY = -2.0f;
    mBadStatusFlag2 = 0;
    mGuardAngle = 0;
    mGuardFlag2 = 0;
    mOcdEndurance_5 = 0;
    mOcdEndurance_2 = 0;
    mOcdEndurance_1 = 0;
    mOcdEndurance_3 = 0;
    mOcdEndurance_4 = 0;
    mBadOcdUID_5 = 0;
    mGoodStatusFlag = 0;
    mBadOcdUID_3 = 0;
    mBadOcdUID_4 = 0;
    mBadOcdUID_1 = 0;
    mBadOcdUID_2 = 0;
    mGuardActionRate = 1.0f;
    mGuardDefence2 = 0;
    mGuardAttackerReaction2 = 0;
    mMultiHit = false;
    mMultiHitResetTime2 = 5;
    mHitCollisionFlag2 = 0;
    mEffectType2 = 0;
    mEffectAngle2 = 1;
    mEffectFlag2 = 0;
    mSeType2 = 1;
    mSeSize2 = 0;
    mWepCategory2 = 1;
    mSeFlag2 = 0;
    mFlag3 = 0;
    mFlag2 = 0;
    mCatchType = 0;
    mCatchFlag2 = 1;
    mCorePointDispTime2 = 450;
    mAbilityAttackFlag = 0;
    mFreeBit = 0;
    mDamageMin2 = 0;
}

void cAttackParam::copy(const cAttackParam& src) {
    // Approximate from the ELF
    mIndex = src.mIndex;
    mPhysAttack2 = src.mPhysAttack2;
    mPhysAttackRate = src.mPhysAttackRate;
    mAttackType2 = src.mAttackType2;
    mIsPhysAttackOnly = src.mIsPhysAttackOnly;
    mMgcAttack2 = src.mMgcAttack2;
    mElementType2 = src.mElementType2;
    mWeaponBadStatusRate = src.mWeaponBadStatusRate;
    mMgcAttackRate = src.mMgcAttackRate;
    mElement = src.mElement;
    mShrinkRate = src.mShrinkRate;
    mShrinkType2 = src.mShrinkType2;
    mBlowRate = src.mBlowRate;
    mBlowType2 = src.mBlowType2;
    mDownRate = src.mDownRate;
    mShakesRate = src.mShakesRate;
    mClimbAttackFlag2 = src.mClimbAttackFlag2;
    mClimbBonusRate = src.mClimbBonusRate;
    mClimbBonusRateShrink = src.mClimbBonusRateShrink;
    mClimbBonusRateBlow = src.mClimbBonusRateBlow;
    mClimbBonusRateShake = src.mClimbBonusRateShake;
    mClimbBonusRateDown = src.mClimbBonusRateDown;
    mHpUp = src.mHpUp;
    mHpUpRate = src.mHpUpRate;
    mStaminaUp = src.mStaminaUp;
    mStaminaUpRate = src.mStaminaUpRate;
    mSPReactionType2 = src.mSPReactionType2;
    mWindReactionLv2 = src.mWindReactionLv2;
    mWindReactionSpeedZ = src.mWindReactionSpeedZ;
    mWindReactionAccelerateZ = src.mWindReactionAccelerateZ;
    mWindReactionSpeedY = src.mWindReactionSpeedY;
    mWindReactionGravityY = src.mWindReactionGravityY;
    mRangeType2 = src.mRangeType2;
    mAttackID = src.mAttackID;
    mWork2 = src.mWork2;
    mHitStopTime = src.mHitStopTime;
    mHitSlowRate = src.mHitSlowRate;
    mHitStopFlag2 = src.mHitStopFlag2;
    mDamageAngle = src.mDamageAngle;
    mDamageFlag = src.mDamageFlag;
    mGroundShrinkLv2 = src.mGroundShrinkLv2;
    mGroundShrinkSpeedZ = src.mGroundShrinkSpeedZ;
    mGroundShrinkAccelerateZ = src.mGroundShrinkAccelerateZ;
    mGroundShrinkSpeedY = src.mGroundShrinkSpeedY;
    mGroundShrinkGravityY = src.mGroundShrinkGravityY;
    mAirShrinkLv2 = src.mAirShrinkLv2;
    mAirShrinkSpeedZ = src.mAirShrinkSpeedZ;
    mAirShrinkAccelerateZ = src.mAirShrinkAccelerateZ;
    mGroundBlowLv2 = src.mGroundBlowLv2;
    mAirShrinkSpeedY = src.mAirShrinkSpeedY;
    mAirShrinkGravityY = src.mAirShrinkGravityY;
    mGroundBlowSpeedZ = src.mGroundBlowSpeedZ;
    mGroundBlowAccelerateZ = src.mGroundBlowAccelerateZ;
    mAirBlowLv2 = src.mAirBlowLv2;
    mGroundBlowSpeedY = src.mGroundBlowSpeedY;
    mGroundBlowGravityY = src.mGroundBlowGravityY;
    mAirBlowSpeedZ = src.mAirBlowSpeedZ;
    mAirBlowAccelerateZ = src.mAirBlowAccelerateZ;
    mAirBlowSpeedY = src.mAirBlowSpeedY;
    mAirBlowGravityY = src.mAirBlowGravityY;
    mBadOcdUID_1 = src.mBadOcdUID_1;
    mOcdEndurance_1 = src.mOcdEndurance_1;
    mBadOcdUID_2 = src.mBadOcdUID_2;
    mOcdEndurance_2 = src.mOcdEndurance_2;
    mOcdEndurance_3 = src.mOcdEndurance_3;
    mOcdEndurance_4 = src.mOcdEndurance_4;
    mOcdEndurance_5 = src.mOcdEndurance_5;
    mBadOcdUID_3 = src.mBadOcdUID_3;
    mBadOcdUID_4 = src.mBadOcdUID_4;
    mBadOcdUID_5 = src.mBadOcdUID_5;
    mGoodStatusFlag = src.mGoodStatusFlag;
    mBadStatusFlag2 = src.mBadStatusFlag2;
    mGuardAngle = src.mGuardAngle;
    mGuardFlag2 = src.mGuardFlag2;
    mGuardActionRate = src.mGuardActionRate;
    mGuardDefence2 = src.mGuardDefence2;
    mGuardAttackerReaction2 = src.mGuardAttackerReaction2;
    mMultiHit = src.mMultiHit;
    mMultiHitResetTime2 = src.mMultiHitResetTime2;
    mHitCollisionFlag2 = src.mHitCollisionFlag2;
    mEffectType2 = src.mEffectType2;
    mEffectAngle2 = src.mEffectAngle2;
    mEffectFlag2 = src.mEffectFlag2;
    mSeType2 = src.mSeType2;
    mSeSize2 = src.mSeSize2;
    mWepCategory2 = src.mWepCategory2;
    mSeFlag2 = src.mSeFlag2;
    mFlag3 = src.mFlag3;
    mFlag2 = src.mFlag2;
    mCatchType = src.mCatchType;
    mCatchFlag2 = src.mCatchFlag2;
    mCorePointDispTime2 = src.mCorePointDispTime2;
    mAbilityAttackFlag = src.mAbilityAttackFlag;
    mFreeBit = src.mFreeBit;
    mDamageMin2 = src.mDamageMin2;
}

inline cAttackParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAttackParam::MyDTI cAttackParam::DTI("cAttackParam", &::MtObject::DTI, 288ul, 0u, 0u);

MtObject* cAttackParam::MyDTI::newInstance() const {
    return new (16u) cAttackParam;
}

const MtDTI& rAttackParam::getDTI() const {
    return rAttackParam::DTI;
}

void* rAttackParam::operator new(size_t sz, u32 align) {
    return rAttackParam::getAllocator()->memAlloc(sz, align, rAttackParam::DTI.getID());
}

rAttackParam::~rAttackParam() {
    // Approximate from the ELF
}

__attribute__((weak)) bool rAttackParam::loadData(MtDataReader& in, cAttackParam* pData) {
        nDDOIO::readData(in, pData->mIndex);
        nDDOIO::readData(in, pData->mPhysAttack2);
        nDDOIO::readData(in, pData->mPhysAttackRate);
        nDDOIO::readData(in, pData->mAttackType2);
        nDDOIO::readData(in, pData->mWeaponBadStatusRate);
        nDDOIO::readData(in, pData->mIsPhysAttackOnly);
        nDDOIO::readData(in, pData->mMgcAttack2);
        nDDOIO::readData(in, pData->mMgcAttackRate);
        nDDOIO::readData(in, pData->mElementType2);
        nDDOIO::readData(in, pData->mElement);
        nDDOIO::readData(in, pData->mShrinkRate);
        nDDOIO::readData(in, pData->mShrinkType2);
        nDDOIO::readData(in, pData->mBlowRate);
        nDDOIO::readData(in, pData->mBlowType2);
        nDDOIO::readData(in, pData->mDownRate);
        nDDOIO::readData(in, pData->mShakesRate);
        nDDOIO::readData(in, pData->mClimbAttackFlag2);
        nDDOIO::readData(in, pData->mClimbBonusRate);
        nDDOIO::readData(in, pData->mClimbBonusRateShrink);
        nDDOIO::readData(in, pData->mClimbBonusRateBlow);
        nDDOIO::readData(in, pData->mClimbBonusRateShake);
        nDDOIO::readData(in, pData->mClimbBonusRateDown);
        nDDOIO::readData(in, pData->mHpUp);
        nDDOIO::readData(in, pData->mHpUpRate);
        nDDOIO::readData(in, pData->mStaminaUp);
        nDDOIO::readData(in, pData->mStaminaUpRate);
        nDDOIO::readData(in, pData->mSPReactionType2);
        nDDOIO::readData(in, pData->mWindReactionLv2);
        nDDOIO::readData(in, pData->mWindReactionSpeedZ);
        nDDOIO::readData(in, pData->mWindReactionAccelerateZ);
        nDDOIO::readData(in, pData->mWindReactionSpeedY);
        nDDOIO::readData(in, pData->mWindReactionGravityY);
        nDDOIO::readData(in, pData->mRangeType2);
        nDDOIO::readData(in, pData->mAttackID);
        nDDOIO::readData(in, pData->mWork2);
        nDDOIO::readData(in, pData->mHitStopTime);
        nDDOIO::readData(in, pData->mHitSlowRate);
        nDDOIO::readData(in, pData->mHitStopFlag2);
        nDDOIO::readData(in, pData->mDamageAngle);
        nDDOIO::readData(in, pData->mDamageFlag);
        nDDOIO::readData(in, pData->mGroundShrinkLv2);
        nDDOIO::readData(in, pData->mGroundShrinkSpeedZ);
        nDDOIO::readData(in, pData->mGroundShrinkAccelerateZ);
        nDDOIO::readData(in, pData->mGroundShrinkSpeedY);
        nDDOIO::readData(in, pData->mGroundShrinkGravityY);
        nDDOIO::readData(in, pData->mAirShrinkLv2);
        nDDOIO::readData(in, pData->mAirShrinkSpeedZ);
        nDDOIO::readData(in, pData->mAirShrinkAccelerateZ);
        nDDOIO::readData(in, pData->mAirShrinkSpeedY);
        nDDOIO::readData(in, pData->mAirShrinkGravityY);
        nDDOIO::readData(in, pData->mGroundBlowLv2);
        nDDOIO::readData(in, pData->mGroundBlowSpeedZ);
        nDDOIO::readData(in, pData->mGroundBlowAccelerateZ);
        nDDOIO::readData(in, pData->mGroundBlowSpeedY);
        nDDOIO::readData(in, pData->mGroundBlowGravityY);
        nDDOIO::readData(in, pData->mAirBlowLv2);
        nDDOIO::readData(in, pData->mAirBlowSpeedZ);
        nDDOIO::readData(in, pData->mAirBlowAccelerateZ);
        nDDOIO::readData(in, pData->mAirBlowSpeedY);
        nDDOIO::readData(in, pData->mAirBlowGravityY);
        nDDOIO::readData(in, pData->mBadOcdUID_1);
        nDDOIO::readData(in, pData->mOcdEndurance_1);
        nDDOIO::readData(in, pData->mBadOcdUID_2);
        nDDOIO::readData(in, pData->mOcdEndurance_2);
        nDDOIO::readData(in, pData->mBadOcdUID_3);
        nDDOIO::readData(in, pData->mOcdEndurance_3);
        nDDOIO::readData(in, pData->mBadOcdUID_4);
        nDDOIO::readData(in, pData->mOcdEndurance_4);
        nDDOIO::readData(in, pData->mBadOcdUID_5);
        nDDOIO::readData(in, pData->mOcdEndurance_5);
        nDDOIO::readData(in, pData->mGoodStatusFlag);
        nDDOIO::readData(in, pData->mBadStatusFlag2);
        nDDOIO::readData(in, pData->mGuardAngle);
        nDDOIO::readData(in, pData->mGuardFlag2);
        nDDOIO::readData(in, pData->mGuardActionRate);
        nDDOIO::readData(in, pData->mGuardDefence2);
        nDDOIO::readData(in, pData->mGuardAttackerReaction2);
        nDDOIO::readData(in, pData->mMultiHit);
        nDDOIO::readData(in, pData->mMultiHitResetTime2);
        nDDOIO::readData(in, pData->mHitCollisionFlag2);
        nDDOIO::readData(in, pData->mEffectType2);
        nDDOIO::readData(in, pData->mEffectAngle2);
        nDDOIO::readData(in, pData->mEffectFlag2);
        nDDOIO::readData(in, pData->mSeType2);
        nDDOIO::readData(in, pData->mSeSize2);
        nDDOIO::readData(in, pData->mWepCategory2);
        nDDOIO::readData(in, pData->mSeFlag2);
        nDDOIO::readData(in, pData->mFlag3);
        nDDOIO::readData(in, pData->mCatchType);
        nDDOIO::readData(in, pData->mCatchFlag2);
        nDDOIO::readData(in, pData->mCorePointDispTime2);
        nDDOIO::readData(in, pData->mAbilityAttackFlag);
        nDDOIO::readData(in, pData->mFreeBit);
        nDDOIO::readData(in, pData->mDamageMin2);
        return true;
}

MT_CTSTR rAttackParam::getExt() const {
    return "atk";
}

u32 rAttackParam::getDataVersion() const {
    return 110;
}

__attribute__((weak)) bool rAttackParam::loadCore(MtDataReader& r) {
        u32 dat_num;
        this->::rTbl2Base::readDataValue(r, dat_num);
        u32 t1 = dat_num;
        if (this->mpData != nullptr) {
            delete[] this->mpData;
            this->mpData = nullptr;
        }
        this->mDataNum = 0u;
        if (t1 != 0u) {
            this->mpData = new (16u) cAttackParam[t1];
            this->mDataNum = t1;
        }
        if (dat_num != 0u) {
            u32 i = 0u;
            cAttackParam* p_dat = this->mpData;
            do {
                if (!this->loadData(r, &p_dat[i])) {
                    return false;
                }
                i += 1u;
            } while (i < dat_num);
        }
        return true;
}

inline rAttackParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAttackParam::MyDTI rAttackParam::DTI("rAttackParam", &::rTbl2Base::DTI, 160ul, 0u, 0u);

MtObject* rAttackParam::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) rAttackParam;
}

template cAttackParam* rTbl2<cAttackParam>::getData(unsigned int);

template bool rTbl2<cAttackParam>::load(MtStream&);

template bool rTbl2<cAttackParam>::loadCore(MtDataReader&);

template const cAttackParam* rTbl2<cAttackParam>::getData(unsigned int) const;

template unsigned int rTbl2<cAttackParam>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cAttackParam>::~rTbl2();

