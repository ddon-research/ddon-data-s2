// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "cContextPlayerInfo.h"
#include "cCorePointMsg.h"
#include "cEquipData.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "nActionManager.h"
#include "nCharacterData.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "nNetMsgData.h"
#include "nObjCondition.h"
#include "nOcdMsg.h"
#include "rCharacterEdit.h"
#include "sArchiveManager.h"
#include "../../XFramework/sMain.h"
#include "sObjCondition.h"
#include "sWorldOffset.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cContextInstHm::~cContextInstHm() {
    // Approximate from the ELF
    if (mpCharacterEdit == nullptr) {
        return;
    }
    mpCharacterEdit->release();
    mpCharacterEdit = nullptr;
}

const MtDTI& cContextInstChar::getDTI() const {
    return cContextInstChar::DTI;
}

cContextInstChar::~cContextInstChar() {
    // Approximate from the ELF
}

__attribute__((weak)) void cContextInstChar::createProperty(MtPropertyList& s) {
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

MtUI* cContextInstChar::createUI(MtProperty& prop) {
    return this->cContext::createUI(prop);
}

__attribute__((weak)) void cContextInstChar::reset() {
    DDON_STUB("cContextInstChar::reset")
    /* stub */
}

MtVector3 cContextInstChar::getCliffPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mCliffPos);
}

__attribute__((weak)) void cContextInstChar::setCliffPos(const MtVector3& pos) {
    DDON_STUB("cContextInstChar::setCliffPos")
    /* stub */
}

MtVector3 cContextInstChar::getCliffStartPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mCliffStartPos);
}

__attribute__((weak)) void cContextInstChar::setCliffStartPos(const MtVector3& pos) {
    DDON_STUB("cContextInstChar::setCliffStartPos")
    /* stub */
}

MtVector3 cContextInstChar::getCliffStartOldPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mCliffStartOldPos);
}

__attribute__((weak)) void cContextInstChar::setCliffStartOldPos(const MtVector3& pos) {
    DDON_STUB("cContextInstChar::setCliffStartOldPos")
    /* stub */
}

MtVector3 cContextInstChar::getTargetPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mTargetPos);
}

__attribute__((weak)) void cContextInstChar::setTargetPos(const MtVector3& pos) {
    DDON_STUB("cContextInstChar::setTargetPos")
    /* stub */
}

MtVector3 cContextInstChar::getWallClimbPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mWallClimbPos);
}

__attribute__((weak)) void cContextInstChar::setWallClimbPos(const MtVector3& pos) {
    DDON_STUB("cContextInstChar::setWallClimbPos")
    /* stub */
}

MtVector3 cContextInstChar::getWallClimbLandPos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mWallClimbLandPos);
}

__attribute__((weak)) void cContextInstChar::setWallClimbLandPos(const MtVector3& pos) {
    DDON_STUB("cContextInstChar::setWallClimbLandPos")
    /* stub */
}

const nObjCondition::stOcdActiveMsg& cContextInstChar::getOcdActiveMsg(u32 index) const {
    return mOcdActiveMsgArray[index];
}

__attribute__((weak)) void cContextInstChar::makeOcdMsgArray() {
    DDON_STUB("cContextInstChar::makeOcdMsgArray")
    /* stub */
}

__attribute__((weak)) const nObjCondition::stOcdActiveData& cContextInstChar::getOcdActiveData(u32 OcdUID) const {
    DDON_STUB("cContextInstChar::getOcdActiveData")
    __builtin_unreachable();
}

__attribute__((weak)) const nObjCondition::stOcdActiveData& cContextInstChar::getOcdActiveData(u32 bank, u32 index) const {
    DDON_STUB("cContextInstChar::getOcdActiveData")
    __builtin_unreachable();
}

__attribute__((weak)) void cContextInstChar::setOcdActiveData(u32 OcdUID, const nObjCondition::stOcdActiveData& data, bool isTimerReset) {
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

__attribute__((weak)) void cContextInstChar::setOcdActiveData(u32 bank, u32 index, const nObjCondition::stOcdActiveData& data, bool isTimerReset) {
    DDON_STUB("cContextInstChar::setOcdActiveData")
    /* stub */
}

__attribute__((weak)) void cContextInstChar::resetOcdActiveDataAll(bool isImmuneReset) {
    DDON_STUB("cContextInstChar::resetOcdActiveDataAll")
    /* stub */
}

__attribute__((weak)) void cContextInstChar::resetOcdActiveDataGoodStatus() {
    DDON_STUB("cContextInstChar::resetOcdActiveDataGoodStatus")
    /* stub */
}

__attribute__((weak)) bool cContextInstChar::isOcdActive(u32 OcdUID) const {
    DDON_STUB("cContextInstChar::isOcdActive")
    return {};
}

__attribute__((weak)) f32 cContextInstChar::getOcdActiveTimer(u32 OcdUID) const {
    DDON_STUB("cContextInstChar::getOcdActiveTimer")
    return {};
}

__attribute__((weak)) void cContextInstChar::setOcdActiveTimer(u32 OcdUID, f32 timer) {
    DDON_STUB("cContextInstChar::setOcdActiveTimer")
    /* stub */
}

__attribute__((weak)) void cContextInstChar::setOcdActiveTimer(u32 bank, u32 index, f32 timer) {
    DDON_STUB("cContextInstChar::setOcdActiveTimer")
    /* stub */
}

void cContextInstChar::setOcdAllTimerResetFlag(bool flag) {
    mOcdAllTimerResetFlag = flag;
}

bool cContextInstChar::isOcdAllTimerReset() const {
    return mOcdAllTimerResetFlag;
}

bool cContextInstChar::isOcdTimerReset(u32 OcdUID) const {
    // Approximate from the ELF
    return ((static_cast<unsigned long>(mOcdTimerResetBit[(OcdUID >> 12) & 15u]) >> static_cast<unsigned long>((OcdUID - 1u) & 31u)) & 1ul) != 0;
}

void cContextInstChar::resetOcdTimerReset() {
    // Approximate from the ELF
    mOcdTimerResetBit[6] = 0;
    mOcdTimerResetBit[4] = 0;
    mOcdTimerResetBit[5] = 0;
    mOcdTimerResetBit[2] = 0;
    mOcdTimerResetBit[3] = 0;
    mOcdTimerResetBit[0] = 0;
    mOcdTimerResetBit[1] = 0;
}

bool cContextInstChar::isDead(u32 i) const {
    return mIsDead_pri[i];
}

void cContextInstChar::setIsDead(bool isDead, u32 i) {
    mIsDead_pri[i] = isDead;
    mIsDeadCheatCheck_pri[i] = mIsDead_pri[i];
}

void cContextInstChar::setHp(HP_DATATYPE hp, u32 i) {
    mHp_pri[i] = hp;
    mHpCheatCheck_pri[i] = ~hp;
}

void cContextInstChar::setHpMax(HP_DATATYPE hpMax, u32 i) {
    mHpMax_pri[i] = hpMax;
    mHpMaxCheatCheck_pri[i] = ~hpMax;
}

bool cContextInstChar::getIsDeadCheatCheck(u32 i) const {
    return mIsDeadCheatCheck_pri[i];
}

__attribute__((weak)) HP_DATATYPE cContextInstChar::getHpCheatCheck(u32 i) const {
    DDON_STUB("cContextInstChar::getHpCheatCheck")
    return {};
}

__attribute__((weak)) HP_DATATYPE cContextInstChar::getHpMaxCheatCheck(u32 i) const {
    DDON_STUB("cContextInstChar::getHpMaxCheatCheck")
    return {};
}

s32 cContextInstChar::getLv() const {
    return mLv_pri;
}

void cContextInstChar::setLv(s32 lv) {
    mLv_pri = lv;
}

__attribute__((weak)) void cContextInstChar::addCorePointMsg(const cCorePointMsg* pSrc) {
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

__attribute__((weak)) u32 cContextInstChar::getUnSendedCorePointMsgNum() const {
    DDON_STUB("cContextInstChar::getUnSendedCorePointMsgNum")
    return {};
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

__attribute__((weak)) void cContextInstChar::eraseCorePointMsg(u32 index) {
    DDON_STUB("cContextInstChar::eraseCorePointMsg")
    /* stub */
}

u32 cContextInstChar::getPRegionNum() const {
    return 10;
}

__attribute__((weak)) void cContextInstChar::setDummyU32(u32) {
}

inline cContextInstChar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstChar::MyDTI cContextInstChar::DTI("cContextInstChar", &::cContextInstance::DTI, 2976ul, 0x50060000u, 0u);

__attribute__((weak)) MtObject* cContextInstChar::MyDTI::newInstance() const {
    DDON_STUB("cContextInstChar::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cContextInstEm::getDTI() const {
    return cContextInstEm::DTI;
}

cContextInstEm::~cContextInstEm() {
    // Approximate from the ELF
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

inline cContextInstEm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstEm::MyDTI cContextInstEm::DTI("cContextInstEm", &::cContextInstChar::DTI, 3008ul, 0x50090000u, 0u);

__attribute__((weak)) MtObject* cContextInstEm::MyDTI::newInstance() const {
    DDON_STUB("cContextInstEm::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cContextInstHm::getDTI() const {
    return cContextInstHm::DTI;
}

void* cContextInstHm::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cContextInstHm::cContextInstHm() {
    DDON_STUB("cContextInstHm::cContextInstHm")
    /* stub */
}

__attribute__((weak)) void cContextInstHm::createProperty(MtPropertyList& s) {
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

__attribute__((weak)) void cContextInstHm::reset() {
    DDON_STUB("cContextInstHm::reset")
    /* stub */
}

void cContextInstHm::entryParty() {
    mOldGaugeContextType = 0;
}

void cContextInstHm::removeParty() {
    mIsValid = mIsValid & 247;
}

__attribute__((weak)) void cContextInstHm::subLostTime() {
    DDON_STUB("cContextInstHm::subLostTime")
    /* stub */
}

MtVector3 cContextInstHm::getLastSafePos() const {
    return sWorldOffset::getInstance()->getOffsetNetPos(mSafePos);
}

__attribute__((weak)) void cContextInstHm::setLastSafePos(const MtVector3& pos) {
    DDON_STUB("cContextInstHm::setLastSafePos")
    /* stub */
}

inline cContextInstHm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstHm::MyDTI cContextInstHm::DTI("cContextInstHm", &::cContextInstChar::DTI, 16784ul, 0x50070000u, 0u);

__attribute__((weak)) MtObject* cContextInstHm::MyDTI::newInstance() const {
    DDON_STUB("cContextInstHm::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cContextInstNpc::getDTI() const {
    return cContextInstNpc::DTI;
}

cContextInstNpc::~cContextInstNpc() {
    // Approximate from the ELF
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

inline cContextInstNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstNpc::MyDTI cContextInstNpc::DTI("cContextInstNpc", &::cContextInstHm::DTI, 16784ul, 0x500A0000u, 0u);

__attribute__((weak)) MtObject* cContextInstNpc::MyDTI::newInstance() const {
    DDON_STUB("cContextInstNpc::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cContextInstance::getDTI() const {
    return cContextInstance::DTI;
}

cContextInstance::~cContextInstance() {
}

__attribute__((weak)) void cContextInstance::createProperty(MtPropertyList& s) {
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

__attribute__((weak)) void cContextInstance::setNetPos(const MtVector3& pos) {
    DDON_STUB("cContextInstance::setNetPos")
    /* stub */
}

inline cContextInstance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cContextInstance::MyDTI cContextInstance::DTI("cContextInstance", &::cContext::DTI, 104ul, 0x50050000u, 0u);

MtObject* cContextInstance::MyDTI::newInstance() const {
    return new (16u) cContextInstance;
}

template MtTypedArray<cCorePointMsg>::~MtTypedArray();

