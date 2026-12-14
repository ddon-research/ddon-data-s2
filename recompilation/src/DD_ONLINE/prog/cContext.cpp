// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cContext.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cDamageMsg.h"
#include "cHitInfoAfterLocal.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "nNetMsgData.h"
#include "nOcdMsg.h"
#include "nRegionStatus.h"
#include "nShlBase.h"
#include "sContextManager.h"
#include "sWorldOffset.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((noinline)) cContextCharacter::~cContextCharacter() {
    // Approximate from the ELF
    if (mDamageMsgArray.mLength != 0) {
        u32 v0_0 = mDamageMsgArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDamageMsgArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDamageMsgArray.mpArray[i0_3];
                v1_0 = mDamageMsgArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDamageMsgArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDamageMsgArray.mpArray));
    }
    mDamageMsgArray.mpArray = nullptr;
    mDamageMsgArray.mBufsiz = 0;
    mDamageMsgArray.mLength = 0;
    if (mServerDamageMsgArray.mLength != 0) {
        u32 v3_0 = mServerDamageMsgArray.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mServerDamageMsgArray.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mServerDamageMsgArray.mpArray[i3_3];
                v4_0 = mServerDamageMsgArray.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mServerDamageMsgArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerDamageMsgArray.mpArray));
    }
    mServerDamageMsgArray.mpArray = nullptr;
    mServerDamageMsgArray.mBufsiz = 0;
    mServerDamageMsgArray.mLength = 0;
    if (mShlStickInfoArray.mLength != 0) {
        u32 v6_0 = mShlStickInfoArray.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mShlStickInfoArray.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mShlStickInfoArray.mpArray[i6_3];
                v7_0 = mShlStickInfoArray.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mShlStickInfoArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mShlStickInfoArray.mpArray));
    }
    mShlStickInfoArray.mpArray = nullptr;
    mShlStickInfoArray.mBufsiz = 0;
    mShlStickInfoArray.mLength = 0;
}

const MtDTI& cContext::getDTI() const {
    return cContext::DTI;
}

cContext::cContext() {
    mpNext = nullptr;
    mpPrev = nullptr;
}

cContext::~cContext() {
    sContextManager::getInstance()->removeContext(this);
}

__attribute__((weak)) void cContext::createProperty(MtPropertyList& s) {
}

MtUI* cContext::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline cContext::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContext::MyDTI cContext::DTI("cContext", &::MtObject::DTI, 32ul, 0u, 1u);

MtObject* cContext::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cContextCharacter::getDTI() const {
    return cContextCharacter::DTI;
}

void cContextCharacter::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "行動リクエスト", &mIsReqAction, 1u, 0u);
}

MtUI* cContextCharacter::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const cDamageMsg* cContextCharacter::getServerDamageMsgTop() const {
    if (mServerDamageMsgArray.mLength != 0) {
        return static_cast<const cDamageMsg*>(*mServerDamageMsgArray.mpArray);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void cContextCharacter::eraseServerDamageMsgTop() {
    DDON_STUB("cContextCharacter::eraseServerDamageMsgTop")
    /* stub */
}

__attribute__((weak)) void cContextCharacter::addServerDamageMsg(const cDamageMsg* pSrc) {
    DDON_STUB("cContextCharacter::addServerDamageMsg")
    /* stub */
}

const cDamageMsg* cContextCharacter::getDamageMsgTop() const {
    if (mDamageMsgArray.mLength != 0) {
        return static_cast<const cDamageMsg*>(*mDamageMsgArray.mpArray);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void cContextCharacter::eraseDamageMsgTop() {
    DDON_STUB("cContextCharacter::eraseDamageMsgTop")
    /* stub */
}

__attribute__((weak)) void cContextCharacter::addDamageMsg(const cDamageMsg* pSrc) {
    DDON_STUB("cContextCharacter::addDamageMsg")
    /* stub */
}

MtVector3 cContextCharacter::getOmReleasePos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mOmReleasePos);
}

__attribute__((weak)) void cContextCharacter::setOmReleasePos(const MtVector3& pos) {
    DDON_STUB("cContextCharacter::setOmReleasePos")
    /* stub */
}

MtVector3 cContextCharacter::getShlPos(u32 index) const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mShlPos[index]);
}

__attribute__((weak)) void cContextCharacter::setShlPos(const MtVector3& pos, u32 index) {
    DDON_STUB("cContextCharacter::setShlPos")
    /* stub */
}

MtVector3 cContextCharacter::getShlTarget(u32 index) const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mShlTarget[index]);
}

__attribute__((weak)) void cContextCharacter::setShlTarget(const MtVector3& pos, u32 index) {
    DDON_STUB("cContextCharacter::setShlTarget")
    /* stub */
}

nHumanBow::stNetData& cContextCharacter::popBowUpNetData() {
    mBowNetUpdateFlag = mBowNetUpdateFlag & 0xFFFFFFFEu;
    return mBowNetDataUp;
}

__attribute__((weak)) void cContextCharacter::pushBowUpNetData(const nHumanBow::stNetData& d) {
    DDON_STUB("cContextCharacter::pushBowUpNetData")
    /* stub */
}

void cContextCharacter::pushBowLockOnInfo(u32 index, u32 uid, u32 lockId) {
    if (index <= 3u) {
        mBowNetDataUp.mShlShotNum = static_cast<unsigned char>(index + 1u);
        mBowNetDataUp.mTargetUId[index] = uid;
        mBowNetDataUp.mLockOnID[index] = lockId;
    }
}

void cContextCharacter::popBowLockOnInfo(u32 index, u32& uid, u32& lockId) {
    if (index <= 3u) {
        uid = mBowNetDataUp.mTargetUId[index];
        lockId = mBowNetDataUp.mLockOnID[index];
    }
}

nHumanBow::stNetData& cContextCharacter::popBowLowNetData() {
    mBowNetUpdateFlag = mBowNetUpdateFlag & 0xFFFFFFFDu;
    return mBowNetDataLow;
}

__attribute__((weak)) void cContextCharacter::pushBowLowNetData(const nHumanBow::stNetData& d) {
    DDON_STUB("cContextCharacter::pushBowLowNetData")
    /* stub */
}

nHumanBow::stNetData& cContextCharacter::popBowPeriodNetData() {
    mBowNetUpdateFlag = mBowNetUpdateFlag & 0xFFFFFFFBu;
    return mBowNetDataPeriod;
}

__attribute__((weak)) void cContextCharacter::pushBowPeriodNetData(const nHumanBow::stNetData& d) {
    DDON_STUB("cContextCharacter::pushBowPeriodNetData")
    /* stub */
}

__attribute__((weak)) void cContextCharacter::addCorePointSlaveMsg(const nRegionStatus::stCorePointSlaveMsg& src) {
    DDON_STUB("cContextCharacter::addCorePointSlaveMsg")
    /* stub */
}

void cContextCharacter::clearCorePointSlaveMsgAll() {
    mCorePointSlaveMsg[0].mRegionCorePointID = 0;
    mCorePointSlaveMsg[0].mActiveTimer = 0;
    mCorePointSlaveMsg[0].mIsStandby = false;
    mCorePointSlaveMsg[1].mRegionCorePointID = 0;
    mCorePointSlaveMsg[1].mActiveTimer = 0;
    mCorePointSlaveMsg[1].mIsStandby = false;
    mCorePointSlaveMsg[2].mRegionCorePointID = 0;
    mCorePointSlaveMsg[2].mActiveTimer = 0;
    mCorePointSlaveMsg[2].mIsStandby = false;
    mCorePointSlaveMsg[3].mRegionCorePointID = 0;
    mCorePointSlaveMsg[3].mActiveTimer = 0;
    mCorePointSlaveMsg[3].mIsStandby = false;
    mCorePointSlaveMsg[4].mRegionCorePointID = 0;
    mCorePointSlaveMsg[4].mActiveTimer = 0;
    mCorePointSlaveMsg[4].mIsStandby = false;
    mCorePointSlaveMsg[5].mRegionCorePointID = 0;
    mCorePointSlaveMsg[5].mActiveTimer = 0;
    mCorePointSlaveMsg[5].mIsStandby = false;
    mCorePointSlaveMsg[6].mRegionCorePointID = 0;
    mCorePointSlaveMsg[6].mActiveTimer = 0;
    mCorePointSlaveMsg[6].mIsStandby = false;
    mCorePointSlaveMsg[7].mRegionCorePointID = 0;
    mCorePointSlaveMsg[7].mActiveTimer = 0;
    mCorePointSlaveMsg[7].mIsStandby = false;
}

void cContextCharacter::clearCorePointSlaveMsgTop() {
    // Approximate from the ELF
    bool* v0_0 = &mCorePointSlaveMsg[0].mIsStandby;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; v0_0 += 6, i0_1 = i0_1 + 1u) {
        if (*v0_0) {
            mCorePointSlaveMsg[i0_1].mRegionCorePointID = 0;
            mCorePointSlaveMsg[i0_1].mActiveTimer = 0;
            *v0_0 = false;
            return;
        }
    }
}

const nRegionStatus::stCorePointSlaveMsg& cContextCharacter::getCorePointSlaveMsgTop() const {
    // Approximate from the ELF
    unsigned int i0_0 = 0;
    for (const bool* v0_1 = &mCorePointSlaveMsg[0].mIsStandby; i0_0 <= 7u; i0_0 = i0_0 + 1u, v0_1 += 6) {
        if (*v0_1) {
            return mCorePointSlaveMsg[i0_0];
        }
    }
    return mCorePointSlaveMsg[0];
}

u32 cContextCharacter::getCorePointSlaveMsgNum() const {
    return static_cast<u32>(((((((mCorePointSlaveMsg[0].mIsStandby + mCorePointSlaveMsg[1].mIsStandby) + mCorePointSlaveMsg[2].mIsStandby) + mCorePointSlaveMsg[3].mIsStandby) + mCorePointSlaveMsg[4].mIsStandby) + mCorePointSlaveMsg[5].mIsStandby) + mCorePointSlaveMsg[6].mIsStandby) + mCorePointSlaveMsg[7].mIsStandby);
}

bool cContextCharacter::isSendCorePointSlaveFlag_On() const {
    return mIsSendCorePointSlaveMsg;
}

void cContextCharacter::sendCorePointSlaveFlag_On() {
    mIsSendCorePointSlaveMsg = true;
}

void cContextCharacter::sendCorePointSlaveFlag_Off() {
    mIsSendCorePointSlaveMsg = false;
}

__attribute__((weak)) const nObjCondition::stHolyAbsorpReqInfo& cContextCharacter::getAbsorpReqInfoTop() const {
    DDON_STUB("cContextCharacter::getAbsorpReqInfoTop")
    __builtin_unreachable();
}

void cContextCharacter::clearAbsorpReqInfoTop() {
    if (mAbsorpReqArray[0].isSeted()) {
        mAbsorpReqArray[0].mReqMsg.mAtkUID = 0;
        mAbsorpReqArray[0].mReqMsg.mDfdUID = 0;
        mAbsorpReqArray[0].mReqMsg.mHealVal = 0;
        mAbsorpReqArray[0].mIsSeted = false;
    }
    if (mAbsorpReqArray[1].isSeted()) {
        mAbsorpReqArray[1].mReqMsg.mAtkUID = 0;
        mAbsorpReqArray[1].mReqMsg.mDfdUID = 0;
        mAbsorpReqArray[1].mReqMsg.mHealVal = 0;
        mAbsorpReqArray[1].mIsSeted = false;
    }
    if (mAbsorpReqArray[2].isSeted()) {
        mAbsorpReqArray[2].mReqMsg.mAtkUID = 0;
        mAbsorpReqArray[2].mReqMsg.mDfdUID = 0;
        mAbsorpReqArray[2].mReqMsg.mHealVal = 0;
        mAbsorpReqArray[2].mIsSeted = false;
    }
    if (mAbsorpReqArray[3].isSeted()) {
        mAbsorpReqArray[3].mReqMsg.mAtkUID = 0;
        mAbsorpReqArray[3].mReqMsg.mDfdUID = 0;
        mAbsorpReqArray[3].mReqMsg.mHealVal = 0;
        mAbsorpReqArray[3].mIsSeted = false;
    }
    if (mAbsorpReqArray[4].isSeted()) {
        mAbsorpReqArray[4].mReqMsg.mAtkUID = 0;
        mAbsorpReqArray[4].mReqMsg.mDfdUID = 0;
        mAbsorpReqArray[4].mReqMsg.mHealVal = 0;
        mAbsorpReqArray[4].mIsSeted = false;
    }
    if (mAbsorpReqArray[5].isSeted()) {
        mAbsorpReqArray[5].mReqMsg.mAtkUID = 0;
        mAbsorpReqArray[5].mReqMsg.mDfdUID = 0;
        mAbsorpReqArray[5].mReqMsg.mHealVal = 0;
        mAbsorpReqArray[5].mIsSeted = false;
    }
    if (mAbsorpReqArray[6].isSeted()) {
        mAbsorpReqArray[6].mReqMsg.mAtkUID = 0;
        mAbsorpReqArray[6].mReqMsg.mDfdUID = 0;
        mAbsorpReqArray[6].mReqMsg.mHealVal = 0;
        mAbsorpReqArray[6].mIsSeted = false;
    }
    if (mAbsorpReqArray[7].isSeted()) {
        mAbsorpReqArray[7].mReqMsg.mAtkUID = 0;
        mAbsorpReqArray[7].mReqMsg.mDfdUID = 0;
        mAbsorpReqArray[7].mReqMsg.mHealVal = 0;
        mAbsorpReqArray[7].mIsSeted = false;
    }
}

void cContextCharacter::registAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    // Approximate from the ELF
    bool* v0_0 = &mAbsorpReqArray[0].mIsSeted;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; v0_0 += 16, i0_1 = i0_1 + 1u) {
        if (!(*v0_0)) {
            mAbsorpReqArray[i0_1].mReqMsg.mAtkUID = srcMsg.mAtkUID;
            mAbsorpReqArray[i0_1].mReqMsg.mDfdUID = srcMsg.mDfdUID;
            mAbsorpReqArray[i0_1].mReqMsg.mHealVal = srcMsg.mHealVal;
            *v0_0 = true;
            return;
        }
    }
}

u32 cContextCharacter::getAbsorpReqNum() const {
    return static_cast<u32>(((((((mAbsorpReqArray[0].mIsSeted + mAbsorpReqArray[1].mIsSeted) + mAbsorpReqArray[2].mIsSeted) + mAbsorpReqArray[3].mIsSeted) + mAbsorpReqArray[4].mIsSeted) + mAbsorpReqArray[5].mIsSeted) + mAbsorpReqArray[6].mIsSeted) + mAbsorpReqArray[7].mIsSeted);
}

void cContextCharacter::clearAbsorpReqArray() {
    mAbsorpReqArray[0].mReqMsg.mAtkUID = 0;
    mAbsorpReqArray[0].mReqMsg.mDfdUID = 0;
    mAbsorpReqArray[0].mReqMsg.mHealVal = 0;
    mAbsorpReqArray[0].mIsSeted = false;
    mAbsorpReqArray[1].mReqMsg.mAtkUID = 0;
    mAbsorpReqArray[1].mReqMsg.mDfdUID = 0;
    mAbsorpReqArray[1].mReqMsg.mHealVal = 0;
    mAbsorpReqArray[1].mIsSeted = false;
    mAbsorpReqArray[2].mReqMsg.mAtkUID = 0;
    mAbsorpReqArray[2].mReqMsg.mDfdUID = 0;
    mAbsorpReqArray[2].mReqMsg.mHealVal = 0;
    mAbsorpReqArray[2].mIsSeted = false;
    mAbsorpReqArray[3].mReqMsg.mAtkUID = 0;
    mAbsorpReqArray[3].mReqMsg.mDfdUID = 0;
    mAbsorpReqArray[3].mReqMsg.mHealVal = 0;
    mAbsorpReqArray[3].mIsSeted = false;
    mAbsorpReqArray[4].mReqMsg.mAtkUID = 0;
    mAbsorpReqArray[4].mReqMsg.mDfdUID = 0;
    mAbsorpReqArray[4].mReqMsg.mHealVal = 0;
    mAbsorpReqArray[4].mIsSeted = false;
    mAbsorpReqArray[5].mReqMsg.mAtkUID = 0;
    mAbsorpReqArray[5].mReqMsg.mDfdUID = 0;
    mAbsorpReqArray[5].mReqMsg.mHealVal = 0;
    mAbsorpReqArray[5].mIsSeted = false;
    mAbsorpReqArray[6].mReqMsg.mAtkUID = 0;
    mAbsorpReqArray[6].mReqMsg.mDfdUID = 0;
    mAbsorpReqArray[6].mReqMsg.mHealVal = 0;
    mAbsorpReqArray[6].mIsSeted = false;
    mAbsorpReqArray[7].mReqMsg.mAtkUID = 0;
    mAbsorpReqArray[7].mReqMsg.mDfdUID = 0;
    mAbsorpReqArray[7].mReqMsg.mHealVal = 0;
    mAbsorpReqArray[7].mIsSeted = false;
}

bool cContextCharacter::isAbsorpNetFlagOn() const {
    return mISendHolyAbsorpMsg;
}

void cContextCharacter::cancelAbsorpNetFlag() {
    mISendHolyAbsorpMsg = false;
}

void cContextCharacter::absorpNetFlagOn() {
    mISendHolyAbsorpMsg = true;
}

__attribute__((weak)) const nObjCondition::stHolyAbsorpReqInfo& cContextCharacter::getSoulAbsorpReqInfoTop() const {
    DDON_STUB("cContextCharacter::getSoulAbsorpReqInfoTop")
    __builtin_unreachable();
}

void cContextCharacter::clearSoulAbsorpReqInfoTop() {
    if (mSoulAbsorpReqArray[0].isSeted()) {
        mSoulAbsorpReqArray[0].mReqMsg.mAtkUID = 0;
        mSoulAbsorpReqArray[0].mReqMsg.mDfdUID = 0;
        mSoulAbsorpReqArray[0].mReqMsg.mHealVal = 0;
        mSoulAbsorpReqArray[0].mIsSeted = false;
    }
    if (mSoulAbsorpReqArray[1].isSeted()) {
        mSoulAbsorpReqArray[1].mReqMsg.mAtkUID = 0;
        mSoulAbsorpReqArray[1].mReqMsg.mDfdUID = 0;
        mSoulAbsorpReqArray[1].mReqMsg.mHealVal = 0;
        mSoulAbsorpReqArray[1].mIsSeted = false;
    }
    if (mSoulAbsorpReqArray[2].isSeted()) {
        mSoulAbsorpReqArray[2].mReqMsg.mAtkUID = 0;
        mSoulAbsorpReqArray[2].mReqMsg.mDfdUID = 0;
        mSoulAbsorpReqArray[2].mReqMsg.mHealVal = 0;
        mSoulAbsorpReqArray[2].mIsSeted = false;
    }
    if (mSoulAbsorpReqArray[3].isSeted()) {
        mSoulAbsorpReqArray[3].mReqMsg.mAtkUID = 0;
        mSoulAbsorpReqArray[3].mReqMsg.mDfdUID = 0;
        mSoulAbsorpReqArray[3].mReqMsg.mHealVal = 0;
        mSoulAbsorpReqArray[3].mIsSeted = false;
    }
    if (mSoulAbsorpReqArray[4].isSeted()) {
        mSoulAbsorpReqArray[4].mReqMsg.mAtkUID = 0;
        mSoulAbsorpReqArray[4].mReqMsg.mDfdUID = 0;
        mSoulAbsorpReqArray[4].mReqMsg.mHealVal = 0;
        mSoulAbsorpReqArray[4].mIsSeted = false;
    }
    if (mSoulAbsorpReqArray[5].isSeted()) {
        mSoulAbsorpReqArray[5].mReqMsg.mAtkUID = 0;
        mSoulAbsorpReqArray[5].mReqMsg.mDfdUID = 0;
        mSoulAbsorpReqArray[5].mReqMsg.mHealVal = 0;
        mSoulAbsorpReqArray[5].mIsSeted = false;
    }
    if (mSoulAbsorpReqArray[6].isSeted()) {
        mSoulAbsorpReqArray[6].mReqMsg.mAtkUID = 0;
        mSoulAbsorpReqArray[6].mReqMsg.mDfdUID = 0;
        mSoulAbsorpReqArray[6].mReqMsg.mHealVal = 0;
        mSoulAbsorpReqArray[6].mIsSeted = false;
    }
    if (mSoulAbsorpReqArray[7].isSeted()) {
        mSoulAbsorpReqArray[7].mReqMsg.mAtkUID = 0;
        mSoulAbsorpReqArray[7].mReqMsg.mDfdUID = 0;
        mSoulAbsorpReqArray[7].mReqMsg.mHealVal = 0;
        mSoulAbsorpReqArray[7].mIsSeted = false;
    }
}

void cContextCharacter::registSoulAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    // Approximate from the ELF
    bool* v0_0 = &mSoulAbsorpReqArray[0].mIsSeted;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; v0_0 += 16, i0_1 = i0_1 + 1u) {
        if (!(*v0_0)) {
            mSoulAbsorpReqArray[i0_1].mReqMsg.mAtkUID = srcMsg.mAtkUID;
            mSoulAbsorpReqArray[i0_1].mReqMsg.mDfdUID = srcMsg.mDfdUID;
            mSoulAbsorpReqArray[i0_1].mReqMsg.mHealVal = srcMsg.mHealVal;
            *v0_0 = true;
            return;
        }
    }
}

u32 cContextCharacter::getSoulAbsorpReqNum() const {
    return static_cast<u32>(((((((mSoulAbsorpReqArray[0].mIsSeted + mSoulAbsorpReqArray[1].mIsSeted) + mSoulAbsorpReqArray[2].mIsSeted) + mSoulAbsorpReqArray[3].mIsSeted) + mSoulAbsorpReqArray[4].mIsSeted) + mSoulAbsorpReqArray[5].mIsSeted) + mSoulAbsorpReqArray[6].mIsSeted) + mSoulAbsorpReqArray[7].mIsSeted);
}

void cContextCharacter::clearSoulAbsorpReqArray() {
    mSoulAbsorpReqArray[0].mReqMsg.mAtkUID = 0;
    mSoulAbsorpReqArray[0].mReqMsg.mDfdUID = 0;
    mSoulAbsorpReqArray[0].mReqMsg.mHealVal = 0;
    mSoulAbsorpReqArray[0].mIsSeted = false;
    mSoulAbsorpReqArray[1].mReqMsg.mAtkUID = 0;
    mSoulAbsorpReqArray[1].mReqMsg.mDfdUID = 0;
    mSoulAbsorpReqArray[1].mReqMsg.mHealVal = 0;
    mSoulAbsorpReqArray[1].mIsSeted = false;
    mSoulAbsorpReqArray[2].mReqMsg.mAtkUID = 0;
    mSoulAbsorpReqArray[2].mReqMsg.mDfdUID = 0;
    mSoulAbsorpReqArray[2].mReqMsg.mHealVal = 0;
    mSoulAbsorpReqArray[2].mIsSeted = false;
    mSoulAbsorpReqArray[3].mReqMsg.mAtkUID = 0;
    mSoulAbsorpReqArray[3].mReqMsg.mDfdUID = 0;
    mSoulAbsorpReqArray[3].mReqMsg.mHealVal = 0;
    mSoulAbsorpReqArray[3].mIsSeted = false;
    mSoulAbsorpReqArray[4].mReqMsg.mAtkUID = 0;
    mSoulAbsorpReqArray[4].mReqMsg.mDfdUID = 0;
    mSoulAbsorpReqArray[4].mReqMsg.mHealVal = 0;
    mSoulAbsorpReqArray[4].mIsSeted = false;
    mSoulAbsorpReqArray[5].mReqMsg.mAtkUID = 0;
    mSoulAbsorpReqArray[5].mReqMsg.mDfdUID = 0;
    mSoulAbsorpReqArray[5].mReqMsg.mHealVal = 0;
    mSoulAbsorpReqArray[5].mIsSeted = false;
    mSoulAbsorpReqArray[6].mReqMsg.mAtkUID = 0;
    mSoulAbsorpReqArray[6].mReqMsg.mDfdUID = 0;
    mSoulAbsorpReqArray[6].mReqMsg.mHealVal = 0;
    mSoulAbsorpReqArray[6].mIsSeted = false;
    mSoulAbsorpReqArray[7].mReqMsg.mAtkUID = 0;
    mSoulAbsorpReqArray[7].mReqMsg.mDfdUID = 0;
    mSoulAbsorpReqArray[7].mReqMsg.mHealVal = 0;
    mSoulAbsorpReqArray[7].mIsSeted = false;
}

bool cContextCharacter::isSoulAbsorpNetFlagOn() const {
    return mISendSoulAbsorpMsg;
}

void cContextCharacter::cancelSoulAbsorpNetFlag() {
    mISendSoulAbsorpMsg = false;
}

void cContextCharacter::soulAbsorpNetFlagOn() {
    mISendSoulAbsorpMsg = true;
}

__attribute__((weak)) const nHuman::stShellRequestInfo& cContextCharacter::getShellRequestInfoTop() const {
    DDON_STUB("cContextCharacter::getShellRequestInfoTop")
    __builtin_unreachable();
}

void cContextCharacter::clearShellRequestInfoTop() {
    if (mSheRequestArray[0].isSeted()) {
        mSheRequestArray[0].mReqMsg.mLockOnIndex = 0;
        mSheRequestArray[0].mReqMsg.mShotGroup = 0;
        mSheRequestArray[0].mReqMsg.mShotIndex = 0;
        mSheRequestArray[0].mReqMsg.mShotSys = 0;
        mSheRequestArray[0].mReqMsg.mShlOwnerUID = 0;
        mSheRequestArray[0].mReqMsg.mTargetUID = 0;
        mSheRequestArray[0].mIsSeted = false;
    }
    if (mSheRequestArray[1].isSeted()) {
        mSheRequestArray[1].mReqMsg.mLockOnIndex = 0;
        mSheRequestArray[1].mReqMsg.mShotGroup = 0;
        mSheRequestArray[1].mReqMsg.mShotIndex = 0;
        mSheRequestArray[1].mReqMsg.mShotSys = 0;
        mSheRequestArray[1].mReqMsg.mShlOwnerUID = 0;
        mSheRequestArray[1].mReqMsg.mTargetUID = 0;
        mSheRequestArray[1].mIsSeted = false;
    }
    if (mSheRequestArray[2].isSeted()) {
        mSheRequestArray[2].mReqMsg.mLockOnIndex = 0;
        mSheRequestArray[2].mReqMsg.mShotGroup = 0;
        mSheRequestArray[2].mReqMsg.mShotIndex = 0;
        mSheRequestArray[2].mReqMsg.mShotSys = 0;
        mSheRequestArray[2].mReqMsg.mShlOwnerUID = 0;
        mSheRequestArray[2].mReqMsg.mTargetUID = 0;
        mSheRequestArray[2].mIsSeted = false;
    }
    if (mSheRequestArray[3].isSeted()) {
        mSheRequestArray[3].mReqMsg.mLockOnIndex = 0;
        mSheRequestArray[3].mReqMsg.mShotGroup = 0;
        mSheRequestArray[3].mReqMsg.mShotIndex = 0;
        mSheRequestArray[3].mReqMsg.mShotSys = 0;
        mSheRequestArray[3].mReqMsg.mShlOwnerUID = 0;
        mSheRequestArray[3].mReqMsg.mTargetUID = 0;
        mSheRequestArray[3].mIsSeted = false;
    }
    if (mSheRequestArray[4].isSeted()) {
        mSheRequestArray[4].mReqMsg.mLockOnIndex = 0;
        mSheRequestArray[4].mReqMsg.mShotGroup = 0;
        mSheRequestArray[4].mReqMsg.mShotIndex = 0;
        mSheRequestArray[4].mReqMsg.mShotSys = 0;
        mSheRequestArray[4].mReqMsg.mShlOwnerUID = 0;
        mSheRequestArray[4].mReqMsg.mTargetUID = 0;
        mSheRequestArray[4].mIsSeted = false;
    }
    if (mSheRequestArray[5].isSeted()) {
        mSheRequestArray[5].mReqMsg.mLockOnIndex = 0;
        mSheRequestArray[5].mReqMsg.mShotGroup = 0;
        mSheRequestArray[5].mReqMsg.mShotIndex = 0;
        mSheRequestArray[5].mReqMsg.mShotSys = 0;
        mSheRequestArray[5].mReqMsg.mShlOwnerUID = 0;
        mSheRequestArray[5].mReqMsg.mTargetUID = 0;
        mSheRequestArray[5].mIsSeted = false;
    }
    if (mSheRequestArray[6].isSeted()) {
        mSheRequestArray[6].mReqMsg.mLockOnIndex = 0;
        mSheRequestArray[6].mReqMsg.mShotGroup = 0;
        mSheRequestArray[6].mReqMsg.mShotIndex = 0;
        mSheRequestArray[6].mReqMsg.mShotSys = 0;
        mSheRequestArray[6].mReqMsg.mShlOwnerUID = 0;
        mSheRequestArray[6].mReqMsg.mTargetUID = 0;
        mSheRequestArray[6].mIsSeted = false;
    }
    if (mSheRequestArray[7].isSeted()) {
        mSheRequestArray[7].mReqMsg.mLockOnIndex = 0;
        mSheRequestArray[7].mReqMsg.mShotGroup = 0;
        mSheRequestArray[7].mReqMsg.mShotIndex = 0;
        mSheRequestArray[7].mReqMsg.mShotSys = 0;
        mSheRequestArray[7].mReqMsg.mShlOwnerUID = 0;
        mSheRequestArray[7].mReqMsg.mTargetUID = 0;
        mSheRequestArray[7].mIsSeted = false;
    }
}

void cContextCharacter::registShellRequestMsg(const nHuman::stShellRequestMsg& srcMsg) {
    // Approximate from the ELF
    bool* v0_0 = &mSheRequestArray[0].mIsSeted;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; v0_0 += 20, i0_1 = i0_1 + 1u) {
        if (!(*v0_0)) {
            mSheRequestArray[i0_1].mReqMsg.mShlOwnerUID = srcMsg.mShlOwnerUID;
            mSheRequestArray[i0_1].mReqMsg.mTargetUID = srcMsg.mTargetUID;
            mSheRequestArray[i0_1].mReqMsg.mShotSys = srcMsg.mShotSys;
            mSheRequestArray[i0_1].mReqMsg.mShotGroup = srcMsg.mShotGroup;
            mSheRequestArray[i0_1].mReqMsg.mShotIndex = srcMsg.mShotIndex;
            mSheRequestArray[i0_1].mReqMsg.mLockOnIndex = srcMsg.mLockOnIndex;
            *v0_0 = true;
            return;
        }
    }
}

u32 cContextCharacter::getShellRequestInfoNum() const {
    return static_cast<u32>(((((((mSheRequestArray[0].mIsSeted + mSheRequestArray[1].mIsSeted) + mSheRequestArray[2].mIsSeted) + mSheRequestArray[3].mIsSeted) + mSheRequestArray[4].mIsSeted) + mSheRequestArray[5].mIsSeted) + mSheRequestArray[6].mIsSeted) + mSheRequestArray[7].mIsSeted);
}

void cContextCharacter::clearShellRequestInfoArray() {
    mSheRequestArray[0].mReqMsg.mLockOnIndex = 0;
    mSheRequestArray[0].mReqMsg.mShotGroup = 0;
    mSheRequestArray[0].mReqMsg.mShotIndex = 0;
    mSheRequestArray[0].mReqMsg.mShotSys = 0;
    mSheRequestArray[0].mReqMsg.mShlOwnerUID = 0;
    mSheRequestArray[0].mReqMsg.mTargetUID = 0;
    mSheRequestArray[0].mIsSeted = false;
    mSheRequestArray[1].mReqMsg.mLockOnIndex = 0;
    mSheRequestArray[1].mReqMsg.mShotGroup = 0;
    mSheRequestArray[1].mReqMsg.mShotIndex = 0;
    mSheRequestArray[1].mReqMsg.mShotSys = 0;
    mSheRequestArray[1].mReqMsg.mShlOwnerUID = 0;
    mSheRequestArray[1].mReqMsg.mTargetUID = 0;
    mSheRequestArray[1].mIsSeted = false;
    mSheRequestArray[2].mReqMsg.mLockOnIndex = 0;
    mSheRequestArray[2].mReqMsg.mShotGroup = 0;
    mSheRequestArray[2].mReqMsg.mShotIndex = 0;
    mSheRequestArray[2].mReqMsg.mShotSys = 0;
    mSheRequestArray[2].mReqMsg.mShlOwnerUID = 0;
    mSheRequestArray[2].mReqMsg.mTargetUID = 0;
    mSheRequestArray[2].mIsSeted = false;
    mSheRequestArray[3].mReqMsg.mLockOnIndex = 0;
    mSheRequestArray[3].mReqMsg.mShotGroup = 0;
    mSheRequestArray[3].mReqMsg.mShotIndex = 0;
    mSheRequestArray[3].mReqMsg.mShotSys = 0;
    mSheRequestArray[3].mReqMsg.mShlOwnerUID = 0;
    mSheRequestArray[3].mReqMsg.mTargetUID = 0;
    mSheRequestArray[3].mIsSeted = false;
    mSheRequestArray[4].mReqMsg.mLockOnIndex = 0;
    mSheRequestArray[4].mReqMsg.mShotGroup = 0;
    mSheRequestArray[4].mReqMsg.mShotIndex = 0;
    mSheRequestArray[4].mReqMsg.mShotSys = 0;
    mSheRequestArray[4].mReqMsg.mShlOwnerUID = 0;
    mSheRequestArray[4].mReqMsg.mTargetUID = 0;
    mSheRequestArray[4].mIsSeted = false;
    mSheRequestArray[5].mReqMsg.mLockOnIndex = 0;
    mSheRequestArray[5].mReqMsg.mShotGroup = 0;
    mSheRequestArray[5].mReqMsg.mShotIndex = 0;
    mSheRequestArray[5].mReqMsg.mShotSys = 0;
    mSheRequestArray[5].mReqMsg.mShlOwnerUID = 0;
    mSheRequestArray[5].mReqMsg.mTargetUID = 0;
    mSheRequestArray[5].mIsSeted = false;
    mSheRequestArray[6].mReqMsg.mLockOnIndex = 0;
    mSheRequestArray[6].mReqMsg.mShotGroup = 0;
    mSheRequestArray[6].mReqMsg.mShotIndex = 0;
    mSheRequestArray[6].mReqMsg.mShotSys = 0;
    mSheRequestArray[6].mReqMsg.mShlOwnerUID = 0;
    mSheRequestArray[6].mReqMsg.mTargetUID = 0;
    mSheRequestArray[6].mIsSeted = false;
    mSheRequestArray[7].mReqMsg.mLockOnIndex = 0;
    mSheRequestArray[7].mReqMsg.mShotGroup = 0;
    mSheRequestArray[7].mReqMsg.mShotIndex = 0;
    mSheRequestArray[7].mReqMsg.mShotSys = 0;
    mSheRequestArray[7].mReqMsg.mShlOwnerUID = 0;
    mSheRequestArray[7].mReqMsg.mTargetUID = 0;
    mSheRequestArray[7].mIsSeted = false;
}

bool cContextCharacter::isShellRequestNetFlagOn() const {
    return mIsSendShlRequestMsg;
}

void cContextCharacter::cancelShellRequestNetFlag() {
    mIsSendShlRequestMsg = false;
}

void cContextCharacter::shellRequestNetFlagOn() {
    mIsSendShlRequestMsg = true;
}

__attribute__((weak)) void cContextCharacter::addShlStickInfo(nShlBase::cShlStickContextInfo* pInfo) {
    DDON_STUB("cContextCharacter::addShlStickInfo")
    /* stub */
}

__attribute__((weak)) void cContextCharacter::requestShlStickInfoContext() {
    DDON_STUB("cContextCharacter::requestShlStickInfoContext")
    /* stub */
}

bool cContextCharacter::isReqStickShl() const {
    return mShlStickInfoArray.mLength != 0;
}

__attribute__((weak)) void cContextCharacter::copySendData(cContextInstance* pInst) {
    DDON_STUB("cContextCharacter::copySendData")
    /* stub */
}

inline cContextCharacter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextCharacter::MyDTI cContextCharacter::DTI("cContextCharacter", &::cContext::DTI, 2240ul, 0x50000000u, 0u);

__attribute__((weak)) MtObject* cContextCharacter::MyDTI::newInstance() const {
    return new (16u) cContextCharacter;
}

template MtTypedArray<cDamageMsg>::~MtTypedArray();

template MtTypedArray<nShlBase::cShlStickContextInfo>::~MtTypedArray();

