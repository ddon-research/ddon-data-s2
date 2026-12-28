// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cContextInstance.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContext.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCorePointMsg.h"
#include "cEquipData.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "nActionManager.h"
#include "nCharacterData.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "nObjCondition.h"
#include "nOcdMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharacterEdit.h"
#include "sArchiveManager.h"
#include "../../XFramework/sMain.h"
#include "sObjCondition.h"
#include "sWorldOffset.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cContextInstance::MyDTI::newInstance() const {
    return new (16u) cContextInstance;
}

MtObject* cContextInstChar::MyDTI::newInstance() const {
    return new (16u) cContextInstChar;
}

MtObject* cContextInstHm::MyDTI::newInstance() const {
    return new (16u) cContextInstHm;
}

void* cContextInstHm::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

MtObject* cContextInstPl::MyDTI::newInstance() const {
    return new (16u) cContextInstPl;
}

MtObject* cContextInstEm::MyDTI::newInstance() const {
    return new (16u) cContextInstEm;
}

MtObject* cContextInstNpc::MyDTI::newInstance() const {
    return new (16u) cContextInstNpc;
}

MtObject* cContextInstOm::MyDTI::newInstance() const {
    return new (16u) cContextInstOm;
}

__attribute__((weak)) MtObject* cContextInstHmEm::MyDTI::newInstance() const {
    DDON_STUB("cContextInstHmEm::MyDTI::newInstance")
    return nullptr;
}

cContextInstance::~cContextInstance() {
}

void cContextInstance::createProperty(MtPropertyList& s) {
    this->cContext::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUniqueId", &mUniqueId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "有効性", &mIsValid, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetWaitFlag", &mSetWaitFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PosX", &mNetPos.x, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PosY", &mNetPos.y, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PosZ", &mNetPos.z, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Dir", &mNetDir, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Stage", &mStageNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMasterIndex", &mMasterIndex, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "エンカウントエリア", &mMainEncountArea, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "掴みタイプ", &mCatchType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "掴み相手UID", &mCatchTargetUid, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "掴みコンスト関節", &mCatchJointNo, 1u, 0u);
}

MtUI* cContextInstance::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

void cContextInstance::reset() {
    mIsValid = 0;
    mNetPos.x = 0.0;
    mNetPos.y = 0.0f;
    mNetDir = 0.0f;
    mStageNo = 0;
    mNetPos.z = 0.0;
    mMasterIndex = -1;
    mMainEncountArea = -1;
    mMasterChangeFlag = false;
    mSendChangeMaster = false;
    mSetWaitFlag = false;
    mCatchType = 0;
    mCatchTargetUid = 0;
    mCatchJointNo = 0xFF;
    mQuestId = 0;
}

MtVector3 cContextInstance::getNetPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mNetPos);
}

void cContextInstance::setNetPos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mNetPos = frame56;
}

cContextInstChar::~cContextInstChar() {
}

void cContextInstChar::createProperty(MtPropertyList& s) {
    this->cContextInstance::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsDead", reinterpret_cast<MT_MFUNC>(&::cContextInstChar::isDead), reinterpret_cast<MT_MFUNC>(&::cContextInstChar::setIsDead), 161u, reinterpret_cast<MT_MFUNC>(&::cContextInstChar::getPRegionNum), reinterpret_cast<MT_MFUNC>(&::cContextInstChar::setDummyU32));
    s << MtProperty(static_cast<MtObject*>(this), "mIsInjured", &mIsInjured, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsLost", &mIsLost, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsRescue", &mIsRescue, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReturnTerritory", &mIsReturnTerritory, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "行動番号", &mActNo[0], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "移動速度", &mMoveSpeed, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "移動方向", &mMoveAngle, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetUid", &mTargetUid, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos.x", &mTargetPos.x, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos.y", &mTargetPos.y, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos.z", &mTargetPos.z, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "共通ワーク", &mCommonWork, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PL,敵用自由ワーク", &mCustomWork, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "エンチャント倍率", &mEnchantRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "状態異常値", &mAilmentDamage, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "生死ステート", &mStateLive, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "LV", reinterpret_cast<MT_MFUNC>(&::cContextInstChar::getLv), reinterpret_cast<MT_MFUNC>(&::cContextInstChar::setLv), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "モンタージュ固定番号", &mMontageFixNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "モンタージュランダム値", &mMontageRandom, 1u, 0u);
}

bool cContextInstChar::isDead(u32 i) const {
    return mIsDead_pri[i];
}

void cContextInstChar::setIsDead(bool isDead, u32 i) {
    mIsDead_pri[i] = isDead;
    mIsDeadCheatCheck_pri[i] = mIsDead_pri[i];
}

u32 cContextInstChar::getPRegionNum() const {
    return 10;
}

void cContextInstChar::setDummyU32(u32) {
}

s32 cContextInstChar::getLv() const {
    return mLv_pri;
}

void cContextInstChar::setLv(s32 lv) {
    mLv_pri = lv;
}

MtUI* cContextInstChar::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

__attribute__((weak)) void cContextInstChar::reset() {
    DDON_STUB("cContextInstChar::reset")
    /* stub */
}

void cContextInstChar::setHp(HP_DATATYPE hp, u32 i) {
    mHp_pri[i] = hp;
    mHpCheatCheck_pri[i] = ~hp;
}

void cContextInstChar::setHpMax(HP_DATATYPE hpMax, u32 i) {
    mHpMax_pri[i] = hpMax;
    mHpMaxCheatCheck_pri[i] = ~hpMax;
}

void cContextInstChar::resetOcdActiveDataAll(bool isImmuneReset) {
    for (u32 i = 0; i < 7; i++) {
        for (u32 j = 0; j < 32; j++) {
            mOcdActiveData[i][j].reset(isImmuneReset);
        }
    }
}

void cContextInstChar::resetOcdTimerReset() {
    mOcdTimerResetBit[6] = 0;
    mOcdTimerResetBit[4] = 0;
    mOcdTimerResetBit[5] = 0;
    mOcdTimerResetBit[2] = 0;
    mOcdTimerResetBit[3] = 0;
    mOcdTimerResetBit[0] = 0;
    mOcdTimerResetBit[1] = 0;
}

MtVector3 cContextInstChar::getCliffPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mCliffPos);
}

void cContextInstChar::setCliffPos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mCliffPos = frame56;
}

MtVector3 cContextInstChar::getCliffStartPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mCliffStartPos);
}

void cContextInstChar::setCliffStartPos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mCliffStartPos = frame56;
}

MtVector3 cContextInstChar::getCliffStartOldPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mCliffStartOldPos);
}

void cContextInstChar::setCliffStartOldPos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mCliffStartOldPos = frame56;
}

MtVector3 cContextInstChar::getTargetPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mTargetPos);
}

void cContextInstChar::setTargetPos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mTargetPos = frame56;
}

MtVector3 cContextInstChar::getWallClimbPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mWallClimbPos);
}

void cContextInstChar::setWallClimbPos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mWallClimbPos = frame56;
}

MtVector3 cContextInstChar::getWallClimbLandPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mWallClimbLandPos);
}

void cContextInstChar::setWallClimbLandPos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mWallClimbLandPos = frame56;
}

void cContextInstChar::addCorePointMsg(const cCorePointMsg* pSrc) {
    if (pSrc != nullptr) {
        cCorePointMsg* pMsg = new(16) cCorePointMsg();
        if (pMsg != nullptr) {
            // workaround
            *reinterpret_cast<s16*>(reinterpret_cast<u8*>(pMsg) + 0x8) = *reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(pSrc) + 0x8);
            // workaround
            *reinterpret_cast<s16*>(reinterpret_cast<u8*>(pMsg) + 0xa) = *reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(pSrc) + 0xa);
            // workaround
            *reinterpret_cast<t64*>(reinterpret_cast<u8*>(pMsg) + 0x10) = *reinterpret_cast<const t64*>(reinterpret_cast<const u8*>(pSrc) + 0x10);
            // workaround
            *reinterpret_cast<bool*>(reinterpret_cast<u8*>(pMsg) + 0x18) = *reinterpret_cast<const bool*>(reinterpret_cast<const u8*>(pSrc) + 0x18);
            // workaround
            *reinterpret_cast<bool*>(reinterpret_cast<u8*>(pMsg) + 0x19) = *reinterpret_cast<const bool*>(reinterpret_cast<const u8*>(pSrc) + 0x19);
            mCorePointMsgArray.add(pMsg);
        }
    }
}

u32 cContextInstChar::getUnSendedCorePointMsgNum() const {
    u32 num = 0;
    for (u32 i = 0; i < mCorePointMsgArray.length(); i++) {
        if (mCorePointMsgArray[i] == nullptr) {
            continue;
        }
        if (!mCorePointMsgArray[i]->isSended()) {
            num++;
        }
    }
    return num;
}

cCorePointMsg* cContextInstChar::getUnSendedTopCorePointMsg() const {
    if (mCorePointMsgArray.mLength != 0) {
        u32 i = 0;
        do {
            if (mCorePointMsgArray.mpArray[i] != nullptr) {
                if (!static_cast<cCorePointMsg*>(mCorePointMsgArray.mpArray[i])->isSended()) {
                    return static_cast<cCorePointMsg*>(mCorePointMsgArray.mpArray[i]);
                }
            }
            i += 1u;
        } while (i < mCorePointMsgArray.mLength);
    }
    return nullptr;
}

u32 cContextInstChar::getCorePointMsgNum() const {
    return mCorePointMsgArray.mLength;
}

cCorePointMsg* cContextInstChar::getCorePointMsg(u32 index) const {
    if (mCorePointMsgArray.mLength >= index) {
        return static_cast<cCorePointMsg*>(mCorePointMsgArray.mpArray[index]);
    } else {
        return nullptr;
    }
}

void cContextInstChar::eraseCorePointMsg(u32 index) {
    if (index <= mCorePointMsgArray.length()) {
        mCorePointMsgArray.erase(index);
    }
}

const nObjCondition::stOcdActiveMsg& cContextInstChar::getOcdActiveMsg(u32 index) const {
    return mOcdActiveMsgArray[index];
}

const nObjCondition::stOcdActiveData& cContextInstChar::getOcdActiveData(u32 OcdUID) const {
    u32 bank = (OcdUID >> 12) & 0xf;
    u32 index = (OcdUID & 0xffff0fff) - 1;
    return getOcdActiveData(bank, index);
}

const nObjCondition::stOcdActiveData& cContextInstChar::getOcdActiveData(u32 bank, u32 index) const {
    return mOcdActiveData[bank][index];
}

void cContextInstChar::setOcdActiveData(u32 OcdUID, const nObjCondition::stOcdActiveData& data, bool isTimerReset) {
    u32 bank = (OcdUID >> 12) & 0xF;
    u32 index = (OcdUID & 0xffff0fff) - 1;
    mOcdActiveData[bank][index].mActiveLv = data.mActiveLv;
    mOcdActiveData[bank][index].mImmuneLv = data.mImmuneLv;
    if (isTimerReset) {
        mOcdTimerResetBit[bank] |= 1 << index;
    } else {
        mOcdTimerResetBit[bank] &= ~(1 << index);
    }
}

void cContextInstChar::setOcdActiveData(u32 bank, u32 index, const nObjCondition::stOcdActiveData& data, bool isTimerReset) {
    mOcdActiveData[bank][index].mActiveLv = data.mActiveLv;
    mOcdActiveData[bank][index].mImmuneLv = data.mImmuneLv;
    setOcdTimerResetFlag(bank, index, isTimerReset);
}

void cContextInstChar::resetOcdActiveDataGoodStatus() {
    for (u32 i = 0; i < 32; i++) {
        mOcdActiveData[0][i].mActiveLv = 0;
    }
    for (u32 i = 0; i < 32; i++) {
        mOcdActiveData[2][i].mActiveLv = 0;
    }
    mOcdActiveData[3][0].mActiveLv = 0;
    mOcdActiveData[3][1].mActiveLv = 0;
    mOcdActiveData[3][3].mActiveLv = 0;
    mOcdActiveData[3][4].mActiveLv = 0;
    mOcdActiveData[3][6].mActiveLv = 0;
    mOcdActiveData[3][7].mActiveLv = 0;
    mOcdActiveData[3][8].mActiveLv = 0;
}

void cContextInstChar::makeOcdMsgArray() {
    resetOcdMsgArray();
    for (u32 bank = 0; bank < 7; bank++) {
        for (u32 index = 0; index < 32; index++) {
            if (isOcdActive(bank, index)) {
                nObjCondition::stOcdActiveInfo info;
                info.mBank = bank;
                info.mIndex = index;
                info.mActiveLv = mOcdActiveData[bank][index].mActiveLv;
                info.mImmuneLv = mOcdActiveData[bank][index].mImmuneLv;
                nObjCondition::stOcdActiveMsg msg;
                sObjCondition::getInstance()->composeOcdActiveMsg(msg, info);
                addOcdActiveMsg(msg);
            }
        }
    }
}

bool cContextInstChar::isOcdActive(u32 OcdUID) const {
    const u32 bank = (OcdUID >> 12) & 0xf;
    const u32 index = (OcdUID & 0xffff0fff) - 1;
    return isOcdActive(bank, index);
}

f32 cContextInstChar::getOcdActiveTimer(u32 OcdUID) const {
    const u32 bank = (OcdUID >> 12) & 0xf;
    const u32 index = (OcdUID & 0xffff0fff) - 1;
    return getOcdActiveTimer(bank, index);
}

void cContextInstChar::setOcdActiveTimer(u32 OcdUID, f32 timer) {
    const u32 bank = (OcdUID >> 12) & 0xf;
    const u32 index = (OcdUID & 0xffff0fff) - 1;
    setOcdActiveTimer(bank, index, timer);
}

void cContextInstChar::setOcdActiveTimer(u32 bank, u32 index, f32 timer) {
    mOcdActiveTimer[bank][index] = timer;
}

void cContextInstChar::setOcdAllTimerResetFlag(bool flag) {
    mOcdAllTimerResetFlag = flag;
}

bool cContextInstChar::isOcdAllTimerReset() const {
    return mOcdAllTimerResetFlag;
}

bool cContextInstChar::isOcdTimerReset(u32 OcdUID) const {
    u32 bank = (OcdUID >> 12) & 0xf;
    u32 index = (OcdUID & 0xffff0fff) - 1;
    return isOcdTimerReset(bank, index);
}

bool cContextInstChar::getIsDeadCheatCheck(u32 i) const {
    return mIsDeadCheatCheck_pri[i];
}

HP_DATATYPE cContextInstChar::getHpCheatCheck(u32 i) const {
    return ~mHpCheatCheck_pri[i];
}

HP_DATATYPE cContextInstChar::getHpMaxCheatCheck(u32 i) const {
    return ~mHpMaxCheatCheck_pri[i];
}

cContextInstHm::cContextInstHm() {
    mIndex = 0u;
    mpCharacterEdit = new (16u) rCharacterEdit();
    mPlayerInfo.setOwnerContext(this);
    reset();
}

cContextInstHm::~cContextInstHm() {
    if (mpCharacterEdit != nullptr) {
        mpCharacterEdit->release();
        mpCharacterEdit = nullptr;
    }
}

void cContextInstHm::createProperty(MtPropertyList& s) {
    this->cContextInstChar::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "HumanType", &mHumanType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PawnType", &mPawnType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CharId", &mCharId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PawnId", &mPawnId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PlLoadWep", &mPlayerLoadWeapon, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PlLoadStatus", &mPlayerLoadStatus, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ロスト時間", &mLostTime, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ステージ", &mStageNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "初期座標Index", &mStartPosNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "性別", &mSex, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "カラータイプ", &mColor, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ジョブ", &mJob, 1u, 0u);
    mEquip.cEquipData::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカー位置座標", &mPosFreeMarker[0], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカーステージNo.", &mStageNoFreeMarker[0], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカーグループNo.", &mGroupNoFreeMarker[0], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカー位置座標", &mPosFreeMarker[1], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカーステージNo.", &mStageNoFreeMarker[1], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカーグループNo.", &mGroupNoFreeMarker[1], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカー位置座標", &mPosFreeMarker[2], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカーステージNo.", &mStageNoFreeMarker[2], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "マップのフリーマーカーグループNo.", &mGroupNoFreeMarker[2], 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Ability099", &mIsAbility098, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Guts", &mIsGutsDisable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Ability370", &mIsAbility370, 1u, 0u);
}

MtUI* cContextInstHm::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

void cContextInstHm::reset() {
    cContextInstChar::reset();
    mOnlineStatus = 1;
    mLostTime = 0.0f;
    mSex = 0;
    mColor = 0;
    mStageNo = -1;
    mFloorGroupNo = -1;
    mStartPosNo = -1;
    mName.clearName();
    memset(mClanNickName, 0, sizeof(mClanNickName));
    mJob = nHuman::JOB_ID_01;
    mEquip.init();
    mPlayerLoadWeapon = 0;
    mPlayerLoadStatus = 0;
    mWeaponArcTicket = sArchiveManager::INVALID_TICKET;
    mLoadMgr.setLoadStatus(0);
    mHumanType = 0;
    mPawnType = 0;
    mCharId = 0;
    mPawnId = 0;
    mMemberIndex = 0;
    for (s32 i = 0; i < 3; i++) {
        mEncountArea[i] = -1;
    }
    mSafePos.x = 0.0;
    mSafePos.y = 0.0f;
    mSafePos.z = 0.0;
    mPawnAutoMotion.fill(1);
    mPawnTalkCharId.fill(0);
    mPawnTalkSituationFlag.clear();
    mReviveStock = 0;
    mReviveType = 0;
    for (u32 i = 0; i < 3; i++) {
        mPosFreeMarker[i] = MtVector3(0.0f, 0.0f, 0.0f);
        mStageNoFreeMarker[i] = 0;
        mGroupNoFreeMarker[i] = -1;
    }
    mFJobWork0 = 0.0f;
    setFJobWork1(0.0f);
    mSJobWork0 = 0;
    mSJobWork1 = 0;
    mElementGuardTime = 0.0f;
    mElementCoverType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
    mElementCoverRate = 0.0f;
    mElementCoverDamageRate = 0.0f;
    mHmRandom = 0;
    mHmEmEditType = 0;
    mHmEmPresetId = 0;
    mHmEmId = 0;
    mIsReturnPrepare = false;
    mIsAreaChangePrepare = false;
    mReqSetLostAction = false;
    mIsSyncCustomSkillGroup = false;
    mSetWaitFlag = true;
    mIsAbility098 = false;
    mIsGutsDisable = false;
    mIsAbility370 = false;
    mOldGaugeContextType = 0;
    mPlayerInfo.reset();
}

void cContextInstHm::entryParty() {
    mOldGaugeContextType = 0;
}

void cContextInstHm::removeParty() {
    mIsValid = mIsValid & 247;
}

void cContextInstHm::subLostTime() {
    f32 subTime = mLostTime - sMain::getInstance()->getDeltaTime();
    if (subTime <= 0.0f) {
        subTime = 0.0f;
    }
    mLostTime = subTime;
}

MtVector3 cContextInstHm::getLastSafePos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mSafePos);
}

void cContextInstHm::setLastSafePos(const MtVector3& pos) {
    nNetMsgData::stNetPos frame56(sWorldOffset::getInstance()->getRealNetPos(pos));
    mSafePos = frame56;
}

cContextInstPl::~cContextInstPl() {
}

void cContextInstPl::createProperty(MtPropertyList& s) {
    this->cContextInstHm::createProperty(s);
}

MtUI* cContextInstPl::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

void cContextInstPl::reset() {
    cContextInstChar::reset();
    mOnlineStatus = 1;
    mLostTime = 0.0f;
    mSex = 0;
    mColor = 0;
    mStageNo = -1;
    mFloorGroupNo = -1;
    mStartPosNo = -1;
    mName.clearName();
    memset(mClanNickName, 0, sizeof(mClanNickName));
    mJob = nHuman::JOB_ID_01;
    mEquip.init();
    mPlayerLoadWeapon = 0;
    mPlayerLoadStatus = 0;
    mWeaponArcTicket = sArchiveManager::INVALID_TICKET;
    mLoadMgr.setLoadStatus(0);
    mHumanType = 0;
    mPawnType = 0;
    mCharId = 0;
    mPawnId = 0;
    mMemberIndex = 0;
    for (s32 i = 0; i < 3; i++) {
        mEncountArea[i] = -1;
    }
    mSafePos.x = 0.0;
    mSafePos.y = 0.0f;
    mSafePos.z = 0.0;
    mPawnAutoMotion.fill(1);
    mPawnTalkCharId.fill(0);
    mPawnTalkSituationFlag.clear();
    mReviveStock = 0;
    mReviveType = 0;
    for (u32 i = 0; i < 3; i++) {
        mPosFreeMarker[i] = MtVector3(0.0f, 0.0f, 0.0f);
        mStageNoFreeMarker[i] = 0;
        mGroupNoFreeMarker[i] = -1;
    }
    mFJobWork0 = 0.0f;
    setFJobWork1(0.0f);
    mSJobWork0 = 0;
    mSJobWork1 = 0;
    mElementGuardTime = 0.0f;
    mElementCoverType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
    mElementCoverRate = 0.0f;
    mElementCoverDamageRate = 0.0f;
    mHmRandom = 0;
    mHmEmEditType = 0;
    mHmEmPresetId = 0;
    mHmEmId = 0;
    mIsReturnPrepare = false;
    mIsAreaChangePrepare = false;
    mReqSetLostAction = false;
    mIsSyncCustomSkillGroup = false;
    mSetWaitFlag = true;
    mIsAbility098 = false;
    mIsGutsDisable = false;
    mIsAbility370 = false;
    mOldGaugeContextType = 0;
    mPlayerInfo.reset();
}

cContextInstEm::~cContextInstEm() {
}

void cContextInstEm::createProperty(MtPropertyList& s) {
    this->cContextInstChar::createProperty(s);
}

MtUI* cContextInstEm::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

void cContextInstEm::reset() {
    this->cContextInstChar::reset();
}

cContextInstNpc::~cContextInstNpc() {
}

void cContextInstNpc::createProperty(MtPropertyList& s) {
    this->cContextInstHm::createProperty(s);
}

MtUI* cContextInstNpc::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

__attribute__((weak)) void cContextInstNpc::reset() {
    DDON_STUB("cContextInstNpc::reset")
    /* stub */
}

cContextInstHmEm::~cContextInstHmEm() {
}

void cContextInstHmEm::createProperty(MtPropertyList& s) {
    this->cContextInstHm::createProperty(s);
}

MtUI* cContextInstHmEm::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

void cContextInstHmEm::reset() {
    cContextInstHm::reset();
}

cContextInstOm::~cContextInstOm() {
}

void cContextInstOm::createProperty(MtPropertyList& s) {
    this->cContextInstance::createProperty(s);
}

MtUI* cContextInstOm::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

void cContextInstOm::reset() {
    mIsValid = 0;
    mNetPos.x = 0.0;
    mNetPos.y = 0.0f;
    mNetDir = 0.0f;
    mStageNo = 0;
    mNetPos.z = 0.0;
    mMasterIndex = -1;
    mMainEncountArea = -1;
    mMasterChangeFlag = false;
    mSendChangeMaster = false;
    mSetWaitFlag = false;
    mCatchType = 0;
    mCatchTargetUid = 0;
    mCatchJointNo = 0xFF;
    mQuestId = 0;
}

const MtDTI& cContextInstHm::getDTI() const {
    return cContextInstHm::DTI;
}

const MtDTI& cContextInstance::getDTI() const {
    return cContextInstance::DTI;
}

const MtDTI& cContextInstChar::getDTI() const {
    return cContextInstChar::DTI;
}

const MtDTI& cContextInstPl::getDTI() const {
    return cContextInstPl::DTI;
}

const MtDTI& cContextInstEm::getDTI() const {
    return cContextInstEm::DTI;
}

const MtDTI& cContextInstNpc::getDTI() const {
    return cContextInstNpc::DTI;
}

const MtDTI& cContextInstHmEm::getDTI() const {
    return cContextInstHmEm::DTI;
}

const MtDTI& cContextInstOm::getDTI() const {
    return cContextInstOm::DTI;
}

inline cContextInstance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstance::MyDTI cContextInstance::DTI("cContextInstance", &::cContext::DTI, 104ul, 0x50050000u, 0u);

inline cContextInstChar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstChar::MyDTI cContextInstChar::DTI("cContextInstChar", &::cContextInstance::DTI, 2976ul, 0x50060000u, 0u);

inline cContextInstHm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstHm::MyDTI cContextInstHm::DTI("cContextInstHm", &::cContextInstChar::DTI, 16784ul, 0x50070000u, 0u);

inline cContextInstPl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstPl::MyDTI cContextInstPl::DTI("cContextInstPl", &::cContextInstHm::DTI, 16784ul, 0x50080000u, 0u);

inline cContextInstEm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstEm::MyDTI cContextInstEm::DTI("cContextInstEm", &::cContextInstChar::DTI, 3008ul, 0x50090000u, 0u);

inline cContextInstNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstNpc::MyDTI cContextInstNpc::DTI("cContextInstNpc", &::cContextInstHm::DTI, 16784ul, 0x500A0000u, 0u);

inline cContextInstOm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstOm::MyDTI cContextInstOm::DTI("cContextInstOm", &::cContextInstance::DTI, 104ul, 0x500B0000u, 0u);

inline cContextInstHmEm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstHmEm::MyDTI cContextInstHmEm::DTI("cContextInstHmEm", &::cContextInstHm::DTI, 16784ul, 0x500C0000u, 0u);

template MtTypedArray<cCorePointMsg>::~MtTypedArray();

