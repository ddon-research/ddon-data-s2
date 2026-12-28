// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "nNetMsgData.h"
#include "nOcdMsg.h"
#include "nRegionStatus.h"
#include "nShlBase.h"
#include "../../generated/shared/nSound.constants.h"
#include "sContextManager.h"
#include "sWorldOffset.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cContext::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContext::MyDTI cContext::DTI("cContext", &::MtObject::DTI, 32ul, 0u, 1u);

inline cContextCharacter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextCharacter::MyDTI cContextCharacter::DTI("cContextCharacter", &::cContext::DTI, 2240ul, 0x50000000u, 0u);

MtObject* cContext::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* cContextCharacter::MyDTI::newInstance() const {
    return new (16u) cContextCharacter;
}

cContext::cContext() {
    mpNext = nullptr;
    mpPrev = nullptr;
}

cContext::~cContext() {
    sContextManager::getInstance()->removeContext(this);
}

void cContext::createProperty(MtPropertyList& s) {
}

MtUI* cContext::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cContextCharacter::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "行動リクエスト", &mIsReqAction, 1u, 0u);
}

MtUI* cContextCharacter::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cContextCharacter::copySendData(cContextInstance* pInst) {
    cContextInterface inter;
    inter.setContextCharacter(this);
    inter.setContextInstance(pInst);
    mSendDataBuff.mNetPos = inter.getNetRealPos();
    mSendDataBuff.mMoveSpeed = inter.getMoveSpeed();
    mSendDataBuff.mMoveAngle = inter.getMoveAngle();
    mSendDataBuff.mNetDir = inter.getNetDir();
    for (u32 i = 0; i < 8; i++) {
        mSendDataBuff.mActNo[i] = inter.getActNo(i);
    }
    mSendDataBuff.mActReqPrio = inter.getActReqPrio();
    mSendDataBuff.mActAtkAdjustUniqueId = inter.getActAtkAdjustUniqueId();
    mSendDataBuff.mActFreeWork = inter.getActFreeWork();
    for (u32 i = 0; i < 10; i++) {
        mSendDataBuff.mHp[i] = inter.getHp(i);
    }
    mSendDataBuff.mHpWhite = inter.getHpWhite();
    mSendDataBuff.mCustomWork = inter.getCustomWork();
    mSendDataBuff.mCustomWork = inter.getCustomWork();
    mSendDataBuff.mOcdActiveMsgNum = inter.getOcdActiveMsgNum();
    for (u32 i = 0; i < mSendDataBuff.mOcdActiveMsgNum; i++) {
        mSendDataBuff.mOcdActiveMsgArray[i].copy(inter.getOcdActiveMsg(i));
    }
    mSendDataBuff.mTargetUid = inter.getTargetUid();
    mSendDataBuff.mTargetPos = inter.getTargetPos();
    mSendDataBuff.mShakeEndurance = inter.getShakeEndurance();
    mSendDataBuff.mRageShrinkEndurance = inter.getRageShrinkEndurance();
}

MtVector3 cContextCharacter::getShlPos(u32 index) const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mShlPos[index]);
}

void cContextCharacter::setShlPos(const MtVector3& pos, u32 index) {
    nNetMsgData::stNetPos frame64(sWorldOffset::getInstance()->getRealNetPos(pos));
    mShlPos[index] = frame64;
}

MtVector3 cContextCharacter::getShlTarget(u32 index) const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mShlTarget[index]);
}

void cContextCharacter::setShlTarget(const MtVector3& pos, u32 index) {
    nNetMsgData::stNetPos frame64(sWorldOffset::getInstance()->getRealNetPos(pos));
    mShlTarget[index] = frame64;
}

nHumanBow::stNetData& cContextCharacter::popBowUpNetData() {
    mBowNetUpdateFlag = mBowNetUpdateFlag & 0xFFFFFFFEu;
    return mBowNetDataUp;
}

void cContextCharacter::pushBowUpNetData(const nHumanBow::stNetData& d) {
    mBowNetUpdateFlag = mBowNetUpdateFlag | 1u;
    mBowNetDataUp = d;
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

void cContextCharacter::pushBowLowNetData(const nHumanBow::stNetData& d) {
    mBowNetUpdateFlag = mBowNetUpdateFlag | 2u;
    mBowNetDataLow = d;
}

nHumanBow::stNetData& cContextCharacter::popBowPeriodNetData() {
    mBowNetUpdateFlag = mBowNetUpdateFlag & 0xFFFFFFFBu;
    return mBowNetDataPeriod;
}

void cContextCharacter::pushBowPeriodNetData(const nHumanBow::stNetData& d) {
    mBowNetUpdateFlag = mBowNetUpdateFlag | 4u;
    mBowNetDataPeriod = d;
}

void cContextCharacter::addServerDamageMsg(const cDamageMsg* pSrc) {
    if (pSrc == nullptr) {
        return;
    }
    cDamageMsg* pMsg = new (16u) cDamageMsg;
    if (pMsg == nullptr) {
        return;
    }
    pMsg->copy(*pSrc);
    mServerDamageMsgArray.add(pMsg);
}

const cDamageMsg* cContextCharacter::getServerDamageMsgTop() const {
    if (mServerDamageMsgArray.mLength != 0) {
        return static_cast<const cDamageMsg*>(*mServerDamageMsgArray.mpArray);
    } else {
        return nullptr;
    }
}

void cContextCharacter::eraseServerDamageMsgTop() {
    u32 length = mServerDamageMsgArray.length();
    if (length == 0) {
        return;
    }
    mServerDamageMsgArray.erase(0);
}

void cContextCharacter::addDamageMsg(const cDamageMsg* pSrc) {
    if (pSrc == nullptr) {
        return;
    }
    cDamageMsg* pMsg = new (16u) cDamageMsg;
    if (pMsg == nullptr) {
        return;
    }
    pMsg->copy(*pSrc);
    mDamageMsgArray.add(pMsg);
}

const cDamageMsg* cContextCharacter::getDamageMsgTop() const {
    if (mDamageMsgArray.mLength != 0) {
        return static_cast<const cDamageMsg*>(*mDamageMsgArray.mpArray);
    } else {
        return nullptr;
    }
}

void cContextCharacter::eraseDamageMsgTop() {
    u32 length = mDamageMsgArray.length();
    if (length == 0) {
        return;
    }
    mDamageMsgArray.erase(0);
}

void cContextCharacter::addCorePointSlaveMsg(const nRegionStatus::stCorePointSlaveMsg& src) {
    u16 v0_3 = src.mRegionCorePointID;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; i0_1 = i0_1 + 1u) {
        if (mCorePointSlaveMsg[i0_1].mIsStandby) {
            if (mCorePointSlaveMsg[i0_1].mRegionCorePointID == v0_3) {
                if (mCorePointSlaveMsg[i0_1].mActiveTimer < src.mActiveTimer) {
                    mCorePointSlaveMsg[i0_1].mActiveTimer = src.mActiveTimer;
                }
                return;
            }
        }
    }
    unsigned int i3_0 = 0;
    for (u16 v3_3 = v0_3; i3_0 <= 7u; i3_0 = i3_0 + 1u) {
        if (!mCorePointSlaveMsg[i3_0].mIsStandby) {
            mCorePointSlaveMsg[i3_0].mRegionCorePointID = v3_3;
            mCorePointSlaveMsg[i3_0].mActiveTimer = src.mActiveTimer;
            mCorePointSlaveMsg[i3_0].mIsStandby = true;
            return;
        }
    }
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

const nRegionStatus::stCorePointSlaveMsg& cContextCharacter::getCorePointSlaveMsgTop() const {
    for (u32 i = 0; i < 8; i++) {
        if (mCorePointSlaveMsg[i].mIsStandby) {
            return mCorePointSlaveMsg[i];
        }
    }
    return mCorePointSlaveMsg[0];
}

void cContextCharacter::clearCorePointSlaveMsgTop() {
    for (u32 i = 0; i < 8; i++) {
        if (mCorePointSlaveMsg[i].mIsStandby) {
            mCorePointSlaveMsg[i].clear();
            return;
        }
    }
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

MtVector3 cContextCharacter::getOmReleasePos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mOmReleasePos);
}

void cContextCharacter::setOmReleasePos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mOmReleasePos = frame56;
}

const nObjCondition::stHolyAbsorpReqInfo& cContextCharacter::getAbsorpReqInfoTop() const {
    for (u32 i = 0; i < 8; i++) {
        if (mAbsorpReqArray[i].isSeted()) {
            return mAbsorpReqArray[i];
        }
    }
    return mAbsorpReqArray[0];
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
    for (u32 i = 0; i < 8; i++) {
        if (mAbsorpReqArray[i].isSeted()) {
            continue;
        }
        mAbsorpReqArray[i].setReqMsg(srcMsg);
        break;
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

const nObjCondition::stHolyAbsorpReqInfo& cContextCharacter::getSoulAbsorpReqInfoTop() const {
    for (u32 i = 0; i < 8; i++) {
        if (mSoulAbsorpReqArray[i].isSeted()) {
            return mSoulAbsorpReqArray[i];
        }
    }
    return mSoulAbsorpReqArray[0];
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
    for (u32 i = 0; i < 8; i++) {
        if (mSoulAbsorpReqArray[i].isSeted()) {
            continue;
        }
        mSoulAbsorpReqArray[i].setReqMsg(srcMsg);
        break;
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

const nHuman::stShellRequestInfo& cContextCharacter::getShellRequestInfoTop() const {
    for (u32 i = 0; i < 8; i++) {
        if (mSheRequestArray[i].isSeted()) {
            return mSheRequestArray[i];
        }
    }
    return mSheRequestArray[0];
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
    for (u32 i = 0; i < 8; i++) {
        if (mSheRequestArray[i].isSeted()) {
            continue;
        }
        mSheRequestArray[i].setReqMsg(srcMsg);
        break;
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

void cContextCharacter::addShlStickInfo(nShlBase::cShlStickContextInfo* pInfo) {
    if (pInfo != nullptr) {
        nShlBase::cShlStickContextInfo* pStickInfo = new (16) nShlBase::cShlStickContextInfo;
        pStickInfo->mIsStickCreateControl = pInfo->mIsStickCreateControl;
        pStickInfo->mStickShlUniqueId = pInfo->mStickShlUniqueId;
        pStickInfo->mStickUniqueId = pInfo->mStickUniqueId;
        pStickInfo->mStickJointNo = pInfo->mStickJointNo;
        pStickInfo->mStickShlGroup = pInfo->mStickShlGroup;
        pStickInfo->mStickShlIndex = pInfo->mStickShlIndex;
        pStickInfo->mStickJointOffset = pInfo->mStickJointOffset;
        pStickInfo->mStickDirection = pInfo->mStickDirection;
        mShlStickInfoArray.add(pStickInfo);
    }
}

bool cContextCharacter::isReqStickShl() const {
    return mShlStickInfoArray.mLength != 0;
}

void cContextCharacter::requestShlStickInfoContext() {
    if (mShlStickInfoArray.length() != 0) {
        nShlBase::cShlStickContextInfo* pInfo = static_cast<nShlBase::cShlStickContextInfo*>(mShlStickInfoArray.mpArray[0]);
        if (pInfo != nullptr) {
            mIsStickCreateControl = pInfo->mIsStickCreateControl;
            mStickShlUniqueId = pInfo->mStickShlUniqueId;
            mStickUniqueId = pInfo->mStickUniqueId;
            mStickJointNo = pInfo->mStickJointNo;
            mStickShlGroup = pInfo->mStickShlGroup;
            mStickShlIndex = pInfo->mStickShlIndex;
            mStickJointOffset = pInfo->mStickJointOffset;
            mStickDirection = pInfo->mStickDirection;
        }
        mShlStickInfoArray.MtArray::erase(0);
    }
}

const MtDTI& cContext::getDTI() const {
    return cContext::DTI;
}

cContextCharacter::~cContextCharacter() {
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

const MtDTI& cContextCharacter::getDTI() const {
    return cContextCharacter::DTI;
}

cContextCharacter::cContextCharacter() {
    mPosReceiveTime = 0;
    mPosReceiveInterval = -1;
    mIsReqAction = 0u;
    mAttackParamUIDForDmVec = 0u;
    mIsSlaveDamaged = false;
    mIsServerDamaged = false;
    mAttackerUID = 0u;
    mDamage = 0.0f;
    mShlOwnerID = 0u;
    mDfdCollNodeUID = 0u;
    mAttackParamUID = 0u;
    mDamageDir = MtVector3::Zero;
    mCatchResult = 0u;
    mIsCatchHit = false;
    mIsCaughtResult = false;
    mDamageDir.pad_ = 0.0f;
    mAttackAttr = 0u;
    mCatchHitPos = MtVector3::Zero;
    mIsOmReleaseThrow = false;
    mIsOmReleasePut = false;
    mOmReleasePos.x = 0.0f;
    mOmReleasePos.y = 0.0f;
    mOmReleasePos.z = 0.0f;
    mOmReleaseAngle = 0.0f;
    mOmReleaseQuat = MtQuaternion::Identity;
    mIsInstantDead = false;
    mShlDelete = 0u;
    mShlShotReceiveNum = 0u;
    mIsShotReqNoAct = false;
    for (u32 i = 0; i < 8; i++) {
        mShlNetSts[i] = 0u;
        mShlTargetUId[i] = 0u;
        mShlUniqueId[i] = 0u;
        mShlGroup[i] = -1;
        mShlIndex[i] = -1;
        mShlPos[i].x = 0.0f;
        mShlPos[i].y = 0.0f;
        mShlPos[i].z = 0.0f;
        mShlTarget[i].x = 0.0f;
        mShlTarget[i].y = 0.0f;
        mShlTarget[i].z = 0.0f;
        mShlDir[i] = MtVector3::Zero;
        mIsShlReqSlave[i] = false;
        mShlLockOnId[i] = 0u;
    }
    mIsStickCreateControl = false;
    mStickShlIndex = 0u;
    mStickJointNo = 0u;
    mStickShlGroup = 0u;
    mStickUniqueId = 0u;
    mStickJointOffset = MtVector3::Zero;
    mStickDirection = MtVector3::Zero;
    mShlSlaveKillSyncSts = 0u;
    mIsShlKillSync = false;
    mIsShlSlaveKill = false;
    mPower = 0.0f;
    mDefenceWepPhys = 0.0f;
    mDefenceWepMagic = 0.0f;
    mDefenceBasePhys = 0.0f;
    mDefenceBaseMagic = 0.0f;
    mAttackWepPhys = 0.0f;
    mAttackWepMagic = 0.0f;
    mAttackBasePhys = 0.0f;
    mAttackBaseMagic = 0.0f;
    mWeight = 10.0f;
    mGuardDefenceBase = 0.0f;
    mGuardDefenceWep = 0.0f;
    mShakeBase = 0.0f;
    mGuardAttackBase = 0.0f;
    mDownBase = 0.0f;
    mDownWep = 0.0f;
    mShrinkWep = 0.0f;
    mBlowWep = 0.0f;
    mWeaponType = 1u;
    mWeaponTypeSe = 0xffffffffu;
    mBodySize = 1u;
    mDamageMsgArray.setAutoDelete(true);
    mDamageMsgArray.deleteAll(true);
    mServerDamageMsgArray.setAutoDelete(true);
    mServerDamageMsgArray.deleteAll(true);
    mShlStickInfoArray.setAutoDelete(true);
    mShlStickInfoArray.deleteAll(true);
    mIsSendCorePointSlaveMsg = false;
    mISendHolyAbsorpMsg = false;
    mISendSoulAbsorpMsg = false;
    mIsSendShlRequestMsg = false;
    mBowNetUpdateFlag = 0u;
    mMoveBowRadian = 0.0f;
    mBowNetAimPos = MtVector3::AxisZ;
}

template MtTypedArray<nShlBase::cShlStickContextInfo>::~MtTypedArray();

template MtTypedArray<cDamageMsg>::~MtTypedArray();

