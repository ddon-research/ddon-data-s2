// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetMsgCtrl.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCorePointMsg.h"
#include "cDamageMsg.h"
#include "cGUIUtility.h"
#include "cHitInfoAfterLocal.h"
#include "cNetMsgBase.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpCatchCtrl.h"
#include "cpJob03.h"
#include "cpJob08.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "nLayout.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "nObjCondition.h"
#include "nOcdMsg.h"
#include "nRegionStatus.h"
#include "nShlStick.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sSetManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlStick.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNetMsgData { namespace CtrlAction { nNetMsgData::CtrlAction::stMsgCtrlActionData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec, bool isSameVer); } }
namespace nNetMsgData { namespace CtrlAction { void freeData(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData); } }
namespace nNetMsgData { namespace CtrlBase { nNetMsgData::CtrlBase::stMsgCtrlBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlBase { void freeData(nNetMsgData::CtrlBase::stMsgCtrlBaseData* pData); } }

MtObject* nNetMsg::cNetMsgCtrlBase::MyDTI::newInstance() const {
    return nullptr;
}

void nNetMsg::cNetMsgCtrlBase::receiveControlBaseCore(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlBase::stMsgCtrlBaseData* pMsgData, u32 msgId) {
    if (msgId != 40) {
        ::cContextInterface::setSetWaitFlag(context.mpContextInstance, false);
    }
}

MtObject* nNetMsg::cNetMsgCtrlAction::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgCtrlAction;
}

void nNetMsg::cNetMsgCtrlAction::setupIncludePacket(uControl& ctrl) {
    u32 t0 = ::nNetMsgData::createIncludePacketCtrl(mMsgId);
    mIncludePacket = mIncludePacket | t0;
}

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendMessage(uControl& rfCtrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendMessage")
    return {};
}

bool nNetMsg::cNetMsgCtrlAction::sendPktBase(uControl& rfCtrl) {
    const nNetMsgData::stNetPos& t0 = ::cContextInterface::getSendBuffNetPos(rfCtrl.mContextInterface.mpContextCharacter);
    const f64 t1 = t0.x;
    const f32 t2 = t0.y;
    const f64 t3 = t0.z;
    f32 t4 = ::cContextInterface::getSendBuffMoveSpeed(rfCtrl.mContextInterface.mpContextCharacter);
    f32 t5 = ::cContextInterface::getSendBuffMoveAngle(rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t1);
    mCod.mpCod->writeF32(t2);
    mCod.mpCod->writeF64(t3);
    mCod.mpCod->writeF32(t4);
    mCod.mpCod->writeF32(t5);
    f32 t6 = ::cContextInterface::getSendBuffNetDir(rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t6);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktAction(uControl& rfCtrl) {
    pushActionNo(rfCtrl);
    cContextInterface& pInterface = rfCtrl.getContextInterface();
    u16 atkAdjustUniqueId = pInterface.getSendBuffActAtkAdjustUniqueId();
    u32 actFreeWork = pInterface.getSendBuffActFreeWork();
    push(atkAdjustUniqueId);
    push(actFreeWork);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktCondition(uControl& rfCtrl) {
    bool result = true;
    cContextInterface& pInterface = rfCtrl.getContextInterface();
    uDDOModel* pMod = rfCtrl.getObjModel();
    
    if (pMod && pMod->isEnemyLarge()) {
        u32 hp = static_cast<u32>(pInterface.getSendBuffHp(0));
        push(hp);
        rfCtrl.updateBossCondSendInterval();
    } else if (pMod && pMod->isEnemy()) {
        u32 hp = static_cast<u32>(pInterface.getSendBuffHp(0));
        push(hp);
    } else if (pMod && pMod->isHuman()) {
        u16 hp = static_cast<u16>(pInterface.getSendBuffHp(0));
        push(hp);
        u16 whiteHp = static_cast<u16>(pInterface.getSendBuffHpWhite());
        push(whiteHp);
        u32 stamina = 0;
        uHuman* pHm = static_cast<uHuman*>(pMod);
        if (pHm->getContextPlayerInfo()) {
            stamina = static_cast<u32>(pHm->getContextPlayerInfo()->getStamina());
        }
        push(stamina);
    } else {
        u16 hp = static_cast<u16>(pInterface.getSendBuffHp(0));
        push(hp);
    }
    
    u16 useRegionBit = pInterface.getUseRegionBit();
    push(useRegionBit);
    
    u32 useNum = 0;
    u64 regionRateBit = 0;
    for (u32 regionNo = 1; regionNo < 10; regionNo++) {
        u8 check = 1;
        bool isUseRegion = (useRegionBit & (check << regionNo)) != 0;
        if (isUseRegion) {
            u64 rate = 0;
            HP_DATATYPE hpSub = pInterface.getHp(regionNo);
            HP_DATATYPE hpSubMax = pInterface.getHpMax(regionNo);
            if (hpSub == 0) {
                rate = 0;
            } else if (hpSub == hpSubMax) {
                rate = 15;
            } else {
                HP_DATATYPE hpCheck = hpSubMax / 15;
                if (hpCheck == 0) {
                    rate = 1;
                } else {
                    rate = (hpSub + hpCheck) / hpCheck;
                }
            }
            if (rate > 15) {
                rate = 15;
            }
            regionRateBit |= (rate << (useNum * 4));
            useNum++;
        }
    }
    
    if (useNum >= 9) {
        push(regionRateBit);
    } else if (useNum >= 5) {
        u32 TempBit = static_cast<u32>(regionRateBit);
        push(TempBit);
    } else {
        u16 TempBit = static_cast<u16>(regionRateBit);
        push(TempBit);
    }
    
    u16 tmp = pInterface.getSendBuffCommonWork();
    push(tmp);
    tmp = pInterface.getSendBuffCustomWork();
    push(tmp);
    
    if (pMod && pMod->isCharacter()) {
        pInterface.makeOcdMsgArray();
        u32 num = pInterface.getOcdActiveMsgNum();
        push(num);
        for (u32 i = 0; i < num; i++) {
            const nObjCondition::stOcdActiveMsg& msg = pInterface.getOcdActiveMsg(i);
            push(msg.mOcdUIDMsg);
            push(msg.mOcdActiveLvMsg);
        }
    }
    
    f32 enchantRate = pInterface.getEnchantRate();
    push(enchantRate);
    f32 ailmentDamage = pInterface.getAilmentDamage();
    push(ailmentDamage);
    
    if (pMod && pMod->isEnemy()) {
        f32 shake = pInterface.getShakeEndurance();
        push(shake);
    }
    if (pMod && pMod->isEnemy()) {
        f32 rageShrink = pInterface.getRageShrinkEndurance();
        push(rageShrink);
    }
    
    return result;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktCliffHang(uControl& rfCtrl) {
    const nNetMsgData::stNetPos& t0 = ::cContextInterface::getCliffRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t0.x);
    const nNetMsgData::stNetPos& t1 = ::cContextInterface::getCliffRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t1.y);
    const nNetMsgData::stNetPos& t2 = ::cContextInterface::getCliffRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t2.z);
    const MtVector3& t3 = ::cContextInterface::getCliffNormal(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t3.x);
    const MtVector3& t4 = ::cContextInterface::getCliffNormal(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t4.y);
    const MtVector3& t5 = ::cContextInterface::getCliffNormal(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t5.z);
    const nNetMsgData::stNetPos& t6 = ::cContextInterface::getCliffStartRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t6.x);
    const nNetMsgData::stNetPos& t7 = ::cContextInterface::getCliffStartRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t7.y);
    const nNetMsgData::stNetPos& t8 = ::cContextInterface::getCliffStartRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t8.z);
    const nNetMsgData::stNetPos& t9 = ::cContextInterface::getCliffStartOldRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t9.x);
    const nNetMsgData::stNetPos& t10 = ::cContextInterface::getCliffStartOldRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t10.y);
    const nNetMsgData::stNetPos& t11 = ::cContextInterface::getCliffStartOldRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t11.z);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktEnemyClimb(uControl& rfCtrl) {
    u32 id = ::cContextInterface::getClimbEnemyUId(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    s32 jointNo = ::cContextInterface::getClimbEnemyJointNo(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    const MtVector3& t0 = ::cContextInterface::getClimbEnemyJointOffset(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    const f32 t1 = t0.x;
    const f32 t2 = t0.y;
    const f32 t3 = t0.z;
    u16 t4 = ::cContextInterface::getClimbNodeIndex(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    u16 geomIndex = ::cContextInterface::getClimbGeomIndex(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    pushUniqueId(id);
    mCod.mpCod->writeU32(static_cast<u32>(jointNo));
    mCod.mpCod->writeF32(t1);
    mCod.mpCod->writeF32(t2);
    mCod.mpCod->writeF32(t3);
    mCod.mpCod->writeU16(t4);
    mCod.mpCod->writeU16(geomIndex);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktShlShot(uControl& rfCtrl) {
    cContextInterface& pinterface = rfCtrl.getContextInterface();
    u8 sendNum = 0;
    for (u32 i = 0; i < 8; i++) {
        u32 shlSts = pinterface.getShlNetSts(i);
        if (shlSts) {
            sendNum++;
        }
    }
    push(sendNum);
    if (sendNum) {
        for (u32 i = 0; i < 8; i++) {
            u32 shlSts = pinterface.getShlNetSts(i);
            if (shlSts) {
                u8 index = static_cast<u8>(i);
                push(index);
                push(shlSts);
                u8 shl_group = static_cast<u8>(pinterface.getShlGroup(i));
                u8 shl_index = static_cast<u8>(pinterface.getShlIndex(i));
                push(shl_group);
                push(shl_index);
                if (pinterface.isShlNetSts(cpShlShotCtrl::SHL_NET_STS_CONTROLER, i)) {
                    u32 uid = pinterface.getShlUniqueId(i);
                    push(uid);
                }
                if (pinterface.isShlNetSts(cpShlShotCtrl::SHL_NET_STS_POS, i)) {
                    nNetMsgData::stNetPos pos = pinterface.getShlRealPos(i);
                    push(pos.x); push(pos.y); push(pos.z);
                }
                if (pinterface.isShlNetSts(cpShlShotCtrl::SHL_NET_STS_TARGET_POS, i)) {
                    nNetMsgData::stNetPos pos = pinterface.getShlTargetRealPos(i);
                    push(pos.x); push(pos.y); push(pos.z);
                }
                if (pinterface.isShlNetSts(cpShlShotCtrl::SHL_NET_STS_TARGET_UID, i)) {
                    u32 id = pinterface.getShlTargetUId(i);
                    pushUniqueId(id);
                }
                if (pinterface.isShlNetSts(cpShlShotCtrl::SHL_NET_STS_DIR, i)) {
                    MtVector3 dir = pinterface.getShlDir(i);
                    push(dir.x); push(dir.y); push(dir.z);
                }
                if (pinterface.isShlNetSts(cpShlShotCtrl::SHL_NET_STS_LOCKON_ID, i)) {
                    u8 lockonId = pinterface.getShlLockOnId(i);
                    push(lockonId);
                }
            }
        }
    }
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktKillArea(uControl& rfCtrl) {
    cContextInterface& contextInterface = rfCtrl.getContextInterface();
    bool isPlayer = (rfCtrl.getCtrlType() == 0);
    s32 Buff[3];
    for (s32 i = 0; i < 3; i++) {
        Buff[i] = -1;
    }
    MtVector3 pos = sWorldOffset::getInstance()->getOffsetNetPos(contextInterface.getSendBuffNetPos());
    u32 encountAreaNum = sSetManager::getInstance()->getEncountAreaNo(pos, Buff, 3);
    if (isPlayer) {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        cContextInterface::setEncountArea(pContext, Buff, encountAreaNum);
    }
    for (s32 i = 0; i < 3; i++) {
        push(Buff[i]);
    }
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktEnemyStatusCtrl(uControl& rfCtrl) {
    cContextInterface& pInterface = rfCtrl.getContextInterface();
    u32 groupNum = pInterface.getEnemyStatusGroupNum();
    push(groupNum);
    for (u32 i = 0; i < groupNum; i++) {
        u32 group = pInterface.getEnemyStatusGroup(i);
        u32 subGroup = pInterface.getEnemyStatusSubGroup(i);
        push(group);
        push(subGroup);
    }
    u64 bitColl = pInterface.getEnemyBitCtrlCollision();
    u8 bitReg = pInterface.getEnemyCtrRegionSelectNo();
    u64 bitParts = pInterface.getEnemyBitCtrParts();
    u64 bitworkRate = pInterface.getEnemyWorkRate();
    u64 bitScale = pInterface.getEnemyScale();
    u64 bitMontage = pInterface.getEnemyBitCtrlMontage();
    u32 bitSyncBit = pInterface.getEnemyBitCtrlSyncBit();
    push(bitColl);
    push(bitReg);
    push(bitParts);
    push(bitworkRate);
    push(bitScale);
    push(bitMontage);
    push(bitSyncBit);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktWallClimb(uControl& rfCtrl) {
    const nNetMsgData::stNetPos& t0 = ::cContextInterface::getWallClimbRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t0.x);
    const nNetMsgData::stNetPos& t1 = ::cContextInterface::getWallClimbRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t1.y);
    const nNetMsgData::stNetPos& t2 = ::cContextInterface::getWallClimbRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t2.z);
    const MtVector3& t3 = ::cContextInterface::getWallClimbNormal(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t3.x);
    const MtVector3& t4 = ::cContextInterface::getWallClimbNormal(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t4.y);
    const MtVector3& t5 = ::cContextInterface::getWallClimbNormal(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t5.z);
    const nNetMsgData::stNetPos& t6 = ::cContextInterface::getWallClimbLandRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t6.x);
    const nNetMsgData::stNetPos& t7 = ::cContextInterface::getWallClimbLandRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF32(t7.y);
    const nNetMsgData::stNetPos& t8 = ::cContextInterface::getWallClimbLandRealPos(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeF64(t8.z);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendPktStateLive(uControl& rfCtrl) {
    u32 state = ::cContextInterface::getStateLive(rfCtrl.mContextInterface.mpContextInstance, rfCtrl.mContextInterface.mpContextCharacter);
    mCod.mpCod->writeU32(state);
    if (state == 513) {
        const nNetMsgData::stNetPos& t0 = ::cContextInterface::getSendBuffNetPos(rfCtrl.mContextInterface.mpContextCharacter);
        const f64 t1 = t0.x;
        const f32 t2 = t0.y;
        const f64 t3 = t0.z;
        f32 t4 = ::cContextInterface::getSendBuffMoveSpeed(rfCtrl.mContextInterface.mpContextCharacter);
        f32 t5 = ::cContextInterface::getSendBuffMoveAngle(rfCtrl.mContextInterface.mpContextCharacter);
        mCod.mpCod->writeF64(t1);
        mCod.mpCod->writeF32(t2);
        mCod.mpCod->writeF64(t3);
        mCod.mpCod->writeF32(t4);
        mCod.mpCod->writeF32(t5);
        return true;
    } else {
        return true;
    }
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgCatchRequest(uControl& rfCtrl) {
    cContextInterface& pInterface = rfCtrl.getContextInterface();
    u32 uid = pInterface.getCatchTargetUID();
    u8 type = pInterface.getCatchType();
    u8 joint = pInterface.getCatchJointNo();
    MtVector3 vec = pInterface.getCatchHitPos();
    f32 hitX = vec.x;
    f32 hitY = vec.y;
    f32 hitZ = vec.z;
    pushUniqueId(uid);
    push(type);
    push(joint);
    push(hitX);
    push(hitY);
    push(hitZ);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgCaughtResult(uControl& rfCtrl) {
    cContextInterface& pInterface = rfCtrl.getContextInterface();
    u32 catchUid = pInterface.getCatchTargetUID();
    u8 catchType = pInterface.getCatchType();
    u8 jointNo = pInterface.getCatchJointNo();
    push(catchType);
    pushUniqueId(catchUid);
    push(jointNo);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgActBow(uControl& ctrl) {
    uDDOModel* pObj = ctrl.getObjModel();
    if (!pObj->isHuman()) {
        return false;
    }
    uHuman* pHuman = static_cast<uHuman*>(pObj);
    u32 updateFlag = 0;
    if (pHuman->isBowUpActUpdate()) {
        nHumanBow::stNetData data = pHuman->popBowUpNetData();
        updateFlag |= 1;
        if (data.isAimPos()) { updateFlag |= 8; }
        if (data.mIsShlShotNum) { updateFlag |= 16; }
        if (data.mIsArrowNum) { updateFlag |= 32; }
        if (data.mIsFirstFrame) { updateFlag |= 64; }
    }
    if (pHuman->isBowLowActUpdate()) {
        nHumanBow::stNetData data = pHuman->popBowLowNetData();
        updateFlag |= 2;
        if (data.isAimPos()) { updateFlag |= 8; }
        if (data.mIsShlShotNum) { updateFlag |= 16; }
        if (data.mIsArrowNum) { updateFlag |= 32; }
        if (data.mIsFirstFrame) { updateFlag |= 128; }
    }
    if (pHuman->isBowPeriodUpdate()) {
        nHumanBow::stNetData data = pHuman->popBowPeriodNetData();
        updateFlag |= 4;
        if (data.isAimPos()) { updateFlag |= 8; }
        if (data.mIsShlShotNum) { updateFlag |= 16; }
        if (data.mIsArrowNum) { updateFlag |= 32; }
    }
    if (!updateFlag) { updateFlag |= 8; }
    push(updateFlag);
    if (updateFlag & 1) {
        nHumanBow::stNetData data = pHuman->popBowUpNetData();
        push(data.mType);
        push(data.mActNo);
        push(data.mSkillType);
        push(data.mBowNetBit);
        uDDOModel* pObj = ctrl.getObjModel();
        uHuman* pHm = static_cast<uHuman*>(pObj);
        u8 type = pHm->mpJob03->getShotArrowType();
        push(type);
        if (updateFlag & 16) {
            u8 shotNum = data.mShlShotNum;
            push(shotNum);
            for (u32 i = 0; i < shotNum; i++) {
                pushUniqueId(data.mTargetUId[i]);
                push(data.mLockOnID[i]);
            }
        }
        if (updateFlag & 32) {
            u8 arrowNum = data.mArrowNum;
            push(arrowNum);
        }
    }
    if (updateFlag & 2) {
        nHumanBow::stNetData data = pHuman->popBowLowNetData();
        push(data.mType);
        push(data.mActNo);
        push(data.mSkillType);
        push(data.mBowNetBit);
        if (updateFlag & 32) {
            u8 arrowNum = data.mArrowNum;
            push(arrowNum);
        }
    }
    if (updateFlag & 4) {
        nHumanBow::stNetData data = pHuman->popBowPeriodNetData();
        if (updateFlag & 32) {
            u8 arrowNum = data.mArrowNum;
            push(arrowNum);
        }
    }
    if (updateFlag & 8) {
        nNetMsgData::stNetPos aimPos;
        aimPos = sWorldOffset::getInstance()->getRealNetPos(pHuman->getBowNetAimPos());
        push(aimPos.x);
        push(aimPos.y);
        push(aimPos.z);
    }
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgMasterParam(uControl& rfCtrl) {
    cContextInterface& pInterface = rfCtrl.getContextInterface();
    uDDOModel* pObj = rfCtrl.getObjModel();
    if (pObj == nullptr) {
        return false;
    }
    u16 useRegionBit = pInterface.getUseRegionBit();
    push(useRegionBit);
    if (pObj->mIsEnemyLarge) {
        u32 hp;
        for (u32 regionNo = 1; regionNo < 10; regionNo++) {
            bool isUseRegion = (useRegionBit & (1 << regionNo)) != 0;
            if (isUseRegion) {
                hp = pInterface.getHp(regionNo);
                push(hp);
            }
        }
    } else if (pObj->isEnemy()) {
        u32 hp;
        for (u32 regionNo = 1; regionNo < 10; regionNo++) {
            bool isUseRegion = (useRegionBit & (1 << regionNo)) != 0;
            if (isUseRegion) {
                hp = pInterface.getHp(regionNo);
                push(hp);
            }
        }
    } else {
        u16 hp;
        for (u32 regionNo = 1; regionNo < 10; regionNo++) {
            bool isUseRegion = (useRegionBit & (1 << regionNo)) != 0;
            if (isUseRegion) {
                hp = pInterface.getHp(regionNo);
                push(hp);
            }
        }
    }
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgOmAction(uControl& rfCtrl, u32 msgId) {
    cContextInterface& pInterface = rfCtrl.getContextInterface();
    nNetMsgData::stNetPos pos;
    f32 angle;
    MtQuaternion quat;
    pos = pInterface.getOmReleaseRealPos();
    angle = pInterface.getOmReleaseAngle();
    quat = pInterface.getOmReleaseQuat();
    push(pos.x);
    push(pos.y);
    push(pos.z);
    push(angle);
    if (msgId == nNetMsgData::nCtrl::NET_MSG_ID_OM_THROW) {
        push(quat.w);
        push(quat.x);
        push(quat.y);
        push(quat.z);
    }
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgStickShlParam(uControl& rfCtrl) {
    cContextInterface& pInterface = rfCtrl.getContextInterface();
    u32 uid = pInterface.getStickUniqueId();
    u8 joint = pInterface.getStickJointNo();
    u8 group = pInterface.getStickShlGroup();
    u8 index = pInterface.getStickShlIndex();
    MtVector3 offset = pInterface.getStickJointOffset();
    MtVector3 dir = pInterface.getStickDirection();
    if (pInterface.isStickCreateControl()) {
        u8 flg = 1;
        u32 shlUId = pInterface.getStickShlUniqueId();
        push(flg);
        pushUniqueId(shlUId);
    } else {
        u8 flg = 0;
        push(flg);
    }
    pInterface.setIsStickCreateControl(false);
    pushUniqueId(uid);
    push(joint);
    push(group);
    push(index);
    push(offset.x);
    push(offset.y);
    push(offset.z);
    push(dir.x);
    push(dir.y);
    push(dir.z);
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgCustomSkillSync(uControl& rfCtrl) {
    cContextPlayerInfo* pInfo = rfCtrl.getContextInterface().getContextPlayerInfo();
    if (!pInfo) {
        return false;
    }
    
    u8 custom1[2];
    u8 custom2[2];
    u8 custom3[2];
    u8 custom4[2];
    u8 custom1Lv[2];
    u8 custom2Lv[2];
    u8 custom3Lv[2];
    u8 custom4Lv[2];
    
    for (u32 i = 0; i < 2; i++) {
        custom1[i] = pInfo->getCustomSkillPalletL(nHuman::CUSTOM_SKILL_PALLET_1, static_cast<nHuman::CUSTOM_SKILL_GROUP>(i));
        custom2[i] = pInfo->getCustomSkillPalletL(nHuman::CUSTOM_SKILL_PALLET_2, static_cast<nHuman::CUSTOM_SKILL_GROUP>(i));
        custom3[i] = pInfo->getCustomSkillPalletR(nHuman::CUSTOM_SKILL_PALLET_1, static_cast<nHuman::CUSTOM_SKILL_GROUP>(i));
        custom4[i] = pInfo->getCustomSkillPalletR(nHuman::CUSTOM_SKILL_PALLET_2, static_cast<nHuman::CUSTOM_SKILL_GROUP>(i));
        custom1Lv[i] = pInfo->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(custom1[i]));
        custom2Lv[i] = pInfo->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(custom2[i]));
        custom3Lv[i] = pInfo->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(custom3[i]));
        custom4Lv[i] = pInfo->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(custom4[i]));
    }
    
    for (u32 i = 0; i < 2; i++) {
        push<u8>(custom1[i]);
        push<u8>(custom2[i]);
        push<u8>(custom3[i]);
        push<u8>(custom4[i]);
        push<u8>(custom1Lv[i]);
        push<u8>(custom2Lv[i]);
        push<u8>(custom3Lv[i]);
        push<u8>(custom4Lv[i]);
    }
    
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgShlRequestFromSlave(uControl& rfCtrl) {
    cContextInterface& context = rfCtrl.getContextInterface();
    const nHuman::stShellRequestInfo& info = context.getShellRequestInfoTop();
    const nHuman::stShellRequestMsg& msg = info.getReqMsg();
    pushUniqueId(msg.mShlOwnerUID);
    pushUniqueId(msg.mTargetUID);
    push(msg.mShotSys);
    push(msg.mShotGroup);
    push(msg.mShotIndex);
    push(msg.mLockOnIndex);
    context.clearShellRequestInfoTop();
    return true;
}

bool nNetMsg::cNetMsgCtrlAction::receiveMessage(uControl& rfCtrl) {
    if (this->::nNetMsg::cNetMsgBase::receiveMessageCore()) {
        setupIncludePacket(rfCtrl);
        nNetMsgData::CtrlBase::stMsgCtrlBaseData* t0 = ::nNetMsgData::CtrlBase::deserialize(*mpMsgHead, mDec);
        if ((mpMsgCtrlBaseData = t0) != nullptr) {
            if (mMsgId != 40) {
                ::cContextInterface::setSetWaitFlag(rfCtrl.mContextInterface.mpContextInstance, false);
                ::nNetMsgData::CtrlBase::freeData(mpMsgCtrlBaseData);
                nNetMsgData::CtrlAction::stMsgCtrlActionData* t1 = ::nNetMsgData::CtrlAction::deserialize(*mpMsgHead, mDec, true);
                if ((mpMsgCtrlActionData = t1) != nullptr) {
                    ::nNetMsg::cNetMsgCtrlAction::receiveMessageCore(rfCtrl.mContextInterface, rfCtrl.getObjModel(), t1, mMsgId, getIncludePacket());
                    ::nNetMsgData::CtrlAction::freeData(mpMsgCtrlActionData);
                    return true;
                } else {
                    return false;
                }
            } else {
                ::nNetMsgData::CtrlBase::freeData(t0);
                nNetMsgData::CtrlAction::stMsgCtrlActionData* t1 = ::nNetMsgData::CtrlAction::deserialize(*mpMsgHead, mDec, true);
                if ((mpMsgCtrlActionData = t1) != nullptr) {
                    ::nNetMsg::cNetMsgCtrlAction::receiveMessageCore(rfCtrl.mContextInterface, rfCtrl.getObjModel(), t1, mMsgId, getIncludePacket());
                    ::nNetMsgData::CtrlAction::freeData(mpMsgCtrlActionData);
                    return true;
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receiveMessageCore(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, u32 msgId, u32 includePacket) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receiveMessageCore")
    /* stub */
}

void nNetMsg::cNetMsgCtrlAction::receivePktCondition(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    HP_DATATYPE hp = pMsgData->mHp;
    context.setHp(hp, 0);
    if (hp == 0) {
        context.setIsDead(true, 0);
    } else {
        context.setIsDead(false, 0);
    }
    if (pMsgData->mIsHuman) {
        context.setHpWhite(pMsgData->mHpWhite);
        context.setStamina(static_cast<f32>(pMsgData->mStamina));
    }
    bool isCalcHpMax = true;
    if (pMsgData->mIsEnemy) {
        isCalcHpMax = context.isHpMax_calc();
    }
    bool isRegionBreak[10] = {};
    u16 useRegionBit = pMsgData->mUseRegionBit;
    u64 regionRateBit = pMsgData->mRegionRateBit;
    u32 useNum = 0;
    for (u32 regionNo = 1; regionNo < 10; regionNo++) {
        u8 check = 1;
        bool isUseRegion = (useRegionBit & (check << regionNo)) != 0;
        if (isUseRegion) {
            u8 mask = 15;
            u8 rate = (regionRateBit >> (useNum * 4)) & mask;
            HP_DATATYPE hpSubMax = context.getHpMax(regionNo);
            HP_DATATYPE hpCheck = isCalcHpMax ? hpSubMax / 15 : 66;
            HP_DATATYPE hpSub = hpCheck * rate;
            if (hpSub == 0) {
                if (!context.isDead(regionNo)) {
                    isRegionBreak[regionNo] = true;
                }
                context.setIsDead(true, regionNo);
                context.setHp(0, regionNo);
            } else {
                context.setIsDead(false, regionNo);
            }
            if (isCalcHpMax) {
                context.setHp(hpSub, regionNo);
            }
            useNum++;
        }
    }
    context.setCommonWork(pMsgData->mCommonWork);
    context.setCustomWork(pMsgData->mCustomWork);
    if (pMsgData->mIsCharacter) {
        context.resetOcdActiveDataAll(false);
        u32 num = pMsgData->mOcdActiveMsgNum;
        for (u32 i = 0; i < num; i++) {
            nObjCondition::stOcdActiveInfo& info = pMsgData->mOcdActiveMsgArray[i];
            nObjCondition::stOcdActiveData data;
            data.setInfo(info, true);
            context.setOcdActiveData(info.mBank, info.mIndex, data, false);
        }
    }
    context.setEnchantRate(pMsgData->mEnchantRate);
    context.setAilmentDamage(pMsgData->mAilmentDamage);
    if (pMsgData->mIsEnemy) {
        context.setShakeEndurance(pMsgData->mShakeEndurance);
        context.setRageShrinkEndurance(pMsgData->mRageShrinkEndurance);
    }
    if (pModel != nullptr) {
        pModel->setupContextCondition(true);
        for (u32 i = 1; i < 10; i++) {
            if (isRegionBreak[i]) {
                pModel->callbackRegionBreakSlave(i);
            }
        }
    }
}

void nNetMsg::cNetMsgCtrlAction::receivePktCliffHang(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    MtVector3 cliffPos;
    MtVector3 cliffNormal;
    MtVector3 cliffStartPos;
    MtVector3 cliffStartOldPos;
    cliffPos = sWorldOffset::getInstance()->getOffsetNetPos(pMsgData->mCliffPos);
    cliffNormal.x = pMsgData->mCliffNormal.x;
    cliffNormal.y = pMsgData->mCliffNormal.y;
    cliffNormal.z = pMsgData->mCliffNormal.z;
    cliffStartPos = sWorldOffset::getInstance()->getOffsetNetPos(pMsgData->mCliffStartPos);
    cliffStartOldPos = sWorldOffset::getInstance()->getOffsetNetPos(pMsgData->mCliffStartOldPos);
    context.setCliffPos(cliffPos);
    context.setCliffNormal(cliffNormal);
    context.setCliffStartPos(cliffStartPos);
    context.setCliffStartOldPos(cliffStartOldPos);
}

void nNetMsg::cNetMsgCtrlAction::receivePktEnemyClimb(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    u32 t0 = ::nNetMsg::cNetMsgBase::popUniqueId(pMsgData->mClimbEnemyUId);
    ::cContextInterface::setClimbEnemyUId(context.mpContextInstance, context.mpContextCharacter, t0);
    ::cContextInterface::setClimbEnemyJointNo(context.mpContextInstance, context.mpContextCharacter, pMsgData->mJointNo);
    MtVector3 offset;
    offset.x = pMsgData->mJointOffset.x;
    offset.y = pMsgData->mJointOffset.y;
    offset.z = pMsgData->mJointOffset.z;
    ::cContextInterface::setClimbEnemyJointOffset(context.mpContextInstance, context.mpContextCharacter, offset);
    ::cContextInterface::setClimbNodeIndex(context.mpContextInstance, context.mpContextCharacter, pMsgData->mNodeIndex);
    ::cContextInterface::setClimbGeomIndex(context.mpContextInstance, context.mpContextCharacter, pMsgData->mGeomIndex);
    if (pModel == nullptr) {
        return;
    }
    if (pModel->isEnable()) {
        pModel->setupContextEnemyClimb(true);
    }
}

void nNetMsg::cNetMsgCtrlAction::receivePktTarget(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    u32 tgtUid = cNetMsgBase::popUniqueId(pMsgData->mTargetUid);
    MtVector3 tag;
    tag = sWorldOffset::getInstance()->getOffsetNetPos(pMsgData->mTargetPos);
    context.setTargetUid(tgtUid);
    context.setTargetPos(tag);
    if (pModel != nullptr && pModel->isEnable()) {
        pModel->setupContextTarget(true);
    }
}

void nNetMsg::cNetMsgCtrlAction::receivePktShlShot(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    u8 receiveNum = pMsgData->mReceiveNum;
    context.setShlShotReceiveNum(receiveNum);
    if (receiveNum && pMsgData->mpShlShot) {
        for (u32 i = 0; i < receiveNum; ++i) {
            u8 index = pMsgData->mpShlShot[i].mIndex;
            u8 shlGroup = pMsgData->mpShlShot[i].mShlGroup;
            u8 shlIndex = pMsgData->mpShlShot[i].mShlIndex;
            u32 shlSts = pMsgData->mpShlShot[i].mShlStatus;
            nNetMsgData::CtrlAction::stShlShot* pShlShot = &pMsgData->mpShlShot[i];
            if (shlSts) {
                context.setShlNetSts(shlSts, index);
                context.setShlGroup(shlGroup, index);
                context.setShlIndex(shlIndex, index);
                bool isNow = false;
                if (shlSts & cpShlShotCtrl::SHL_NET_STS_NO_ACTION) {
                    isNow = true;
                }
                if (shlSts & cpShlShotCtrl::SHL_NET_STS_CONTROLER) {
                    u32 uid = pShlShot->mUid;
                    context.setShlUniqueId(uid, index);
                }
                if (shlSts & cpShlShotCtrl::SHL_NET_STS_POS) {
                    MtVector3 pos;
                    pos = sWorldOffset::getInstance()->getOffsetNetPos(pShlShot->mPos);
                    context.setShlPos(pos, index);
                }
                if (shlSts & cpShlShotCtrl::SHL_NET_STS_TARGET_POS) {
                    MtVector3 pos;
                    pos = sWorldOffset::getInstance()->getOffsetNetPos(pShlShot->mTargetPos);
                    context.setShlTarget(pos, index);
                }
                if (shlSts & cpShlShotCtrl::SHL_NET_STS_TARGET_UID) {
                    u32 id = popUniqueId(pShlShot->mId);
                    context.setShlTargetUId(id, index);
                }
                if (shlSts & cpShlShotCtrl::SHL_NET_STS_DIR) {
                    MtVector3 dir;
                    dir.x = pShlShot->mDir.x;
                    dir.y = pShlShot->mDir.y;
                    dir.z = pShlShot->mDir.z;
                    context.setShlDir(dir, index);
                }
                if (shlSts & cpShlShotCtrl::SHL_NET_STS_LOCKON_ID) {
                    u8 lockOnId = pShlShot->mShlLockOnId;
                    context.setShlLockOnId(lockOnId, index);
                }
                if (isNow) {
                    cpShlShotCtrl::cShlShotReqInfo info;
                    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(context.getShlNetSts(index)));
                    if (shlSts & cpShlShotCtrl::SHL_NET_STS_POS) { info.mPos = context.getShlPos(index); }
                    if (shlSts & cpShlShotCtrl::SHL_NET_STS_TARGET_POS) { info.mTargetPos = context.getShlTarget(index); }
                    if (shlSts & cpShlShotCtrl::SHL_NET_STS_TARGET_UID) { info.mTargetUId = context.getShlTargetUId(index); }
                    if (shlSts & cpShlShotCtrl::SHL_NET_STS_CONTROLER) { info.mShlUId = context.getShlUniqueId(index); }
                    if (shlSts & cpShlShotCtrl::SHL_NET_STS_DIR) { info.mDirection = context.getShlDir(index); }
                    info.mShotGroup = context.getShlGroup(index);
                    info.mShotIndex = context.getShlIndex(index);
                    if (shlSts & cpShlShotCtrl::SHL_NET_STS_LOCKON_ID) { info.mLockOnIndex = context.getShlLockOnId(index); }
                    info.mShotTimer = 0.0f;
                    if (info.isShotSts(cpShlShotCtrl::SHL_NET_STS_DIR_CALC)) { info.mIsCalcDirTargetPos = true; }
                    if (pModel) { pModel->getShlShotCtrlPtr()->requestShotShell(info, true); }
                    context.setShlNetSts(0, index);
                    context.setIsShlReqSlave(false, index);
                    context.setShlGroup(-1, index);
                    context.setShlIndex(-1, index);
                }
            }
        }
    }
}

void nNetMsg::cNetMsgCtrlAction::receivePktEnemyStatusCtrl(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    ::cContextInterface::setEnemyStatusGroupNum(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyStatusGroupNoNum);
    if (pMsgData->mEnemyStatusGroupNoNum == 0) {
        ::cContextInterface::setEnemyBitCtrlCollision(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlCollision);
        ::cContextInterface::setEnemyCtrRegionSelectNo(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyCtrlRegionSelectNo);
        ::cContextInterface::setEnemyBitCtrParts(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlParts);
        ::cContextInterface::setEnemyWorkRate(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlWorkRate);
        ::cContextInterface::setEnemyScale(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlScale);
        ::cContextInterface::setEnemyBitReceive(context.mpContextInstance, context.mpContextCharacter, true);
        ::cContextInterface::setEnemyBitCtrlMontage(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlMontage);
        ::cContextInterface::setEnemyBitCtrlSyncBit(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlSyncBit);
        if (pModel != nullptr) {
            pModel->setupContextEnemyStatusChange(true);
        }
        return;
    }
    u32 i = 0;
    do {
        ::cContextInterface::setEnemyStatusGroup(context.mpContextInstance, context.mpContextCharacter, i, pMsgData->mEnemyStatusGroupNo[i]);
        ::cContextInterface::setEnemyStatusSubGroup(context.mpContextInstance, context.mpContextCharacter, i, pMsgData->mEnemyStatusSubGroupNo[i]);
        i += 1u;
    } while (i < pMsgData->mEnemyStatusGroupNoNum);
    ::cContextInterface::setEnemyBitCtrlCollision(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlCollision);
    ::cContextInterface::setEnemyCtrRegionSelectNo(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyCtrlRegionSelectNo);
    ::cContextInterface::setEnemyBitCtrParts(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlParts);
    ::cContextInterface::setEnemyWorkRate(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlWorkRate);
    ::cContextInterface::setEnemyScale(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlScale);
    ::cContextInterface::setEnemyBitReceive(context.mpContextInstance, context.mpContextCharacter, true);
    ::cContextInterface::setEnemyBitCtrlMontage(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlMontage);
    ::cContextInterface::setEnemyBitCtrlSyncBit(context.mpContextInstance, context.mpContextCharacter, pMsgData->mEnemyBitCtrlSyncBit);
    if (pModel != nullptr) {
        pModel->setupContextEnemyStatusChange(true);
    }
}

void nNetMsg::cNetMsgCtrlAction::receivePktEnemyWaitting(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    context.setEnemyWaitting(pMsgData->mEnemyWaitting);
    if (pModel != nullptr && pModel->isEnemy()) {
        static_cast<uEnemy*>(pModel)->setEnemyWaitting(pMsgData->mEnemyWaitting, false);
    }
}

void nNetMsg::cNetMsgCtrlAction::receivePktEnemyStartWait(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    context.setEnemyStartWait(pMsgData->mEnemyStartWait);
    if (pModel != nullptr && pModel->isEnemy()) {
        static_cast<uEnemy*>(pModel)->setStartWait(pMsgData->mEnemyStartWait, false);
    }
}

void nNetMsg::cNetMsgCtrlAction::receivePktStateLive(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    cContextInstance* pSetInst = context.getContextInstance();
    cContextInterface SetContext;
    SetContext.setContextInstance(pSetInst);
    u32 state = pMsgData->mStateLive;
    SetContext.setStateLive(state);
    SetContext.setStateLiveChange(false);
    if (state == 513) {
        popPos(SetContext, pModel, pMsgData, true);
        if (pModel != nullptr) {
            pModel->updateInterpolatePos(SetContext.getNetPos(), true);
        }
    }
    cContextInstHm* pInst = SetContext.getContextInstHm();
    if (pInst != nullptr && sContextManager::getInstance()->isPartyMember(pInst)) {
        s32 msgNo = -1;
        if (state == 513) {
            switch (SetContext.getHumanType()) {
            case 0: msgNo = 26; break;
            case 1: msgNo = 27; break;
            }
        } else if (state == 514) {
            switch (SetContext.getHumanType()) {
            case 0: msgNo = 29; break;
            case 1: msgNo = 30; break;
            }
        } else if (state == 512) {
            switch (SetContext.getHumanType()) {
            case 0: msgNo = 32; break;
            case 1: msgNo = 33; break;
            }
        }
        if (msgNo != -1) {
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, SetContext.getFirstName(), SetContext.getLastName(), nullptr);
            sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), msgNo), 20, nullptr, true, charName.ptr(), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        }
    }
    if (pModel != nullptr) {
        pModel->setupContextStateLive(true);
    }
}

void nNetMsg::cNetMsgCtrlAction::receiveMsgSlaveDamage(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    if (pModel == nullptr || !pModel->isEnable()) {
        return;
    }
    if (!pModel->isMaster()) {
        return;
    }
    cDamageMsg dmMsg;
    dmMsg.setAttackerUID(cNetMsgBase::popUniqueId(pMsgData->mAtkUID));
    dmMsg.setAttackParamUID(pMsgData->mAtkParamUID);
    dmMsg.setDfdNodeUID(pMsgData->mdfdNodeUID);
    dmMsg.setAtkAdjustUniqueId(pMsgData->mAtkAdjustUniqueId);
    dmMsg.setAttackAttr(pMsgData->mAttackAttr);
    MtVector3 damage_dir;
    damage_dir.x = pMsgData->mDamageDir.x;
    damage_dir.y = pMsgData->mDamageDir.y;
    damage_dir.z = pMsgData->mDamageDir.z;
    dmMsg.setDamageDir(damage_dir);
    if (nLayout::getUniqueIDKind(cNetMsgBase::popUniqueId(pMsgData->mAtkUID)) == nLayout::U_SHL) {
        dmMsg.setShlOwnerUID(cNetMsgBase::popUniqueId(pMsgData->mShlOwnerUID));
    }
    dmMsg.onReceiveFlag();
    pModel->addDamageMsg(dmMsg);
}

void nNetMsg::cNetMsgCtrlAction::receiveMsgCatchRequest(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    u32 uid = popUniqueId(pMsgData->mCatchRequestUid);
    u8 type = pMsgData->mCatchRequestType;
    u8 joint = pMsgData->mCatchJointNo;
    MtVector3 hit;
    hit.x = pMsgData->mCatchHitPos.x;
    hit.y = pMsgData->mCatchHitPos.y;
    hit.z = pMsgData->mCatchHitPos.z;
    context.setCatchTargetUID(uid);
    context.setCatchType(type);
    context.setCatchJointNo(joint);
    context.setCatchHitPos(hit);
    if (pModel != nullptr && pModel->isEnable()) {
        pModel->setupContextCatchCtrl(true);
    }
    bool result = false;
    if (uid != 0) {
        uBaseModel* pUnit = sSetManager::getInstance()->getLayoutUnit(uid);
        if (pUnit != nullptr && pUnit->isEnable()) {
            uDDOModel* pCaught = static_cast<uDDOModel*>(pUnit);
            if (pCaught->isMaster()) {
                if (pModel != nullptr && pModel->isEnable()) {
                    if (pCaught->getCatchCtrlPtr() != nullptr) {
                        result = pCaught->getCatchCtrlPtr()->checkClutched(type, *pModel, hit);
                    }
                }
                if (result) {
                    pCaught->getCatchCtrlPtr()->setClutched(type, pModel->getUnitParam(), joint);
                }
            }
        }
    }
}

void nNetMsg::cNetMsgCtrlAction::receiveMsgCaughtResult(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    u8 catchType = pMsgData->mCatchInfo.mCatchType;
    u32 catchUid = ::nNetMsg::cNetMsgBase::popUniqueId(pMsgData->mCatchInfo.mCatchUid);
    u8 jointNo = pMsgData->mCatchInfo.mJointNo;
    ::cContextInterface::setCatchTargetUID(context.mpContextInstance, context.mpContextCharacter, catchUid);
    ::cContextInterface::setCatchType(context.mpContextInstance, context.mpContextCharacter, catchType);
    ::cContextInterface::setCatchJointNo(context.mpContextInstance, context.mpContextCharacter, jointNo);
    if (pModel == nullptr) {
        return;
    }
    if (pModel->isEnable()) {
        cpCatchCtrl* pCatch = pModel->getCatchCtrlPtr();
        if (pCatch != nullptr) {
            pCatch->setClutched(catchType, catchUid, jointNo);
        }
    }
}

void nNetMsg::cNetMsgCtrlAction::receiveMsgActBow(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    if (pModel == nullptr || !pModel->isHuman()) {
        return;
    }
    uHuman* pHuman = static_cast<uHuman*>(pModel);
    
    bool isBowAct = false;
    u32 actNo = pHuman->getActMgrPtr()->getActionNo();
    if (pHuman->getJob() == nHuman::JOB_ID_03) {
        if (actNo == 0x2002 || actNo == 0x2003) {
            isBowAct = true;
        }
    }
    if (pHuman->getJob() == nHuman::JOB_ID_06) {
        if (actNo == 0x1037) {
            isBowAct = true;
        }
    } else if (pHuman->getJob() == nHuman::JOB_ID_08) {
        if (actNo == 0x2000 || actNo == 0x2001) {
            isBowAct = true;
        }
    }
    
    bool isNextBowAct = false;
    if (context.getIsReqAction(0)) {
        u32 contextActNo = context.getActNo(0);
        if (pHuman->getJob() == nHuman::JOB_ID_03) {
            if (contextActNo == 0x2002 || contextActNo == 0x2003) {
                isNextBowAct = true;
            }
        }
        if (pHuman->getJob() == nHuman::JOB_ID_08) {
            if (contextActNo == 0x2000 || contextActNo == 0x2001) {
                isNextBowAct = true;
            }
        }
    }
    
    if (!isBowAct && !isNextBowAct) {
        return;
    }
    
    u8 updateFlag = pMsgData->mBowNetUpdateFlag;
    if (updateFlag & 0x1) {
        nHumanBow::stNetData data;
        data.mType = pMsgData->mBowNetDataUp.mType;
        data.mActNo = pMsgData->mBowNetDataUp.mActNo;
        data.mBowNetBit = pMsgData->mBowNetDataUp.mBowNetBit;
        data.mSkillType = pMsgData->mBowNetDataUp.mSkillType;
        data.mArrowNum = pMsgData->mBowNetDataUp.mArrowNum;
        data.mIsArrowNum = pMsgData->mBowNetDataUp.mIsArrowNum;
        data.mShlShotNum = pMsgData->mBowNetDataUp.mShlShotNum;
        for (u32 i = 0; i < data.mShlShotNum; i++) {
            data.mTargetUId[i] = popUniqueId(pMsgData->mBowNetDataUp.mTargetUId[i]);
            data.mLockOnID[i] = pMsgData->mBowNetDataUp.mLockOnId[i];
        }
        if (updateFlag & 0x40) {
            data.mIsFirstFrame = true;
        }
        pHuman->pushBowUpNetData(data);
    
        if (pHuman->getJob() == nHuman::JOB_ID_03) {
            pHuman->mpJob03->setShotArrowType(pMsgData->mBowArrowType);
            if (data.mActNo == 4) {
                pHuman->mpJob03->setKeepAdjustSpecialArrow(pMsgData->mBowArrowType);
            }
        }
        if (pHuman->getJob() == nHuman::JOB_ID_08 && data.mActNo == 4) {
            pHuman->resetAtkAdjust();
            pHuman->mpJob08->lockOnDamageAdjust(data.mBowNetBit);
        }
    }
    
    if (updateFlag & 0x2) {
        nHumanBow::stNetData data;
        data.mType = pMsgData->mBowNetDataLow.mType;
        data.mActNo = pMsgData->mBowNetDataLow.mActNo;
        data.mBowNetBit = pMsgData->mBowNetDataLow.mBowNetBit;
        data.mSkillType = pMsgData->mBowNetDataLow.mSkillType;
        data.mArrowNum = pMsgData->mBowNetDataUp.mArrowNum;
        data.mIsArrowNum = pMsgData->mBowNetDataUp.mIsArrowNum;
        if (updateFlag & 0x80) {
            data.mIsFirstFrame = true;
        }
        pHuman->pushBowLowNetData(data);
    
        switch (data.mActNo) {
        case 4:
        case 5:
        case 6:
            pHuman->getSlavePtr()->setInterpolateType(4);
            break;
        default:
            break;
        }
    }
    
    if (updateFlag & 0x4) {
        nHumanBow::stNetData data;
        data.mArrowNum = pMsgData->mBowNetDataUp.mArrowNum;
        data.mIsArrowNum = pMsgData->mBowNetDataUp.mIsArrowNum;
        pHuman->pushBowPeriodNetData(data);
    }
    
    if (updateFlag & 0x8) {
        MtVector3 aimPos;
        aimPos = sWorldOffset::getInstance()->getOffsetNetPos(pMsgData->mBowNetAimPos);
        pHuman->setBowNetAimPos(aimPos);
    }
}

void nNetMsg::cNetMsgCtrlAction::receiveMsgMasterParam(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    if (pModel != nullptr && pModel->isMaster()) {
        return;
    }
    bool isRegionBreak[10];
    for (u32 i = 0; i < 10; i++) {
        isRegionBreak[i] = false;
    }
    for (u32 i = 1; i < 10; i++) {
        context.setHp(pMsgData->mRegionHp[i - 1], i);
        if (pMsgData->mRegionHp[i - 1] == 0) {
            if (!context.isDead(i)) {
                isRegionBreak[i] = true;
            }
            context.setIsDead(true, i);
        }
    }
    if (pModel != nullptr) {
        for (u32 i = 1; i < 10; i++) {
            if (isRegionBreak[i]) {
                pModel->callbackRegionBreakSlave(i);
            }
        }
    }
}

void nNetMsg::cNetMsgCtrlAction::receiveMsgOmAction(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, u32 msgId) {
    f32 angle;
    MtQuaternion quat;
    MtVector3 pos;
    pos = sWorldOffset::getInstance()->getOffsetNetPos(pMsgData->mOmReleasePos);
    context.setOmReleasePos(pos);
    angle = pMsgData->mOmReleaseAngle;
    context.setOmReleaseAngle(angle);
    if (msgId == 34) {
        quat.w = pMsgData->mOmReleaseQuatW;
        quat.x = pMsgData->mOmReleaseQuatX;
        quat.y = pMsgData->mOmReleaseQuatY;
        quat.z = pMsgData->mOmReleaseQuatZ;
        context.setOmReleaseQuat(quat);
    }
    if (pModel != nullptr && pModel->isEnable()) {
        cpCatchCtrl* pCc = pModel->getCatchCtrlPtr();
        if (pCc != nullptr) {
            if (msgId == 34) {
                pCc->setThrowOm();
            } else {
                pCc->setPutOm();
            }
        }
    }
}

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receiveMsgStickShlParam(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receiveMsgStickShlParam")
    /* stub */
}

void nNetMsg::cNetMsgCtrlAction::receiveMsgCustomSkillChange(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    cContextPlayerInfo* pInfo = ::cContextInterface::getContextPlayerInfo(context.mpContextInstance);
    if (pInfo == nullptr) {
        return;
    }
    u8 t0 = pMsgData->mCustomSkillGroup;
    if (pModel != nullptr) {
        if (pModel->isEnable()) {
            if (pModel->mIsHuman) {
                static_cast<uHuman*>(pModel)->requestChangeCSSlave(static_cast<const nHuman::CUSTOM_SKILL_GROUP>(t0));
            } else {
                cContextInstHm* pContextMyPlayer = ::sContextManager::getInstance()->getContextMyPlayer();
                if (pContextMyPlayer != nullptr) {
                    s32 t1 = ::cContextInterface::getStageNo(static_cast<const cContextInstance*>(pContextMyPlayer), static_cast<const cContextCharacter*>(nullptr));
                    if (t1 == ::cContextInterface::getStageNo(context.mpContextInstance, context.mpContextCharacter)) {
                        sPlayerManager* t2 = ::sPlayerManager::getInstance();
                        t2->registCSLoadWait(::cContextInterface::getPlCharacterId(context.mpContextInstance));
                        pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
                    } else {
                        pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
                    }
                } else {
                    pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
                }
            }
        } else {
            cContextInstHm* pContextMyPlayer = ::sContextManager::getInstance()->getContextMyPlayer();
            if (pContextMyPlayer != nullptr) {
                s32 t1 = ::cContextInterface::getStageNo(static_cast<const cContextInstance*>(pContextMyPlayer), static_cast<const cContextCharacter*>(nullptr));
                if (t1 == ::cContextInterface::getStageNo(context.mpContextInstance, context.mpContextCharacter)) {
                    sPlayerManager* t2 = ::sPlayerManager::getInstance();
                    t2->registCSLoadWait(::cContextInterface::getPlCharacterId(context.mpContextInstance));
                    pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
                } else {
                    pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
                }
            } else {
                pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
            }
        }
    } else {
        cContextInstHm* pContextMyPlayer = ::sContextManager::getInstance()->getContextMyPlayer();
        if (pContextMyPlayer != nullptr) {
            s32 t1 = ::cContextInterface::getStageNo(static_cast<const cContextInstance*>(pContextMyPlayer), static_cast<const cContextCharacter*>(nullptr));
            if (t1 == ::cContextInterface::getStageNo(context.mpContextInstance, context.mpContextCharacter)) {
                sPlayerManager* t2 = ::sPlayerManager::getInstance();
                t2->registCSLoadWait(::cContextInterface::getPlCharacterId(context.mpContextInstance));
                pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
            } else {
                pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
            }
        } else {
            pInfo->setNowCustomSkillGroup(static_cast<nHuman::CUSTOM_SKILL_GROUP>(t0));
        }
    }
}

void nNetMsg::cNetMsgCtrlAction::receiveMsgShlRequestFromSlave(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    if (pModel == nullptr || !pModel->isEnable()) {
        return;
    }
    u32 uniq_id = cNetMsgBase::popUniqueId(pMsgData->mShlRequestShlOwnerUID);
    for (u32 i = 0; i < 8; i++) {
        uHuman* pPartyMenber = sPlayerManager::getInstance()->getPlayerParty(i);
        if (pPartyMenber == nullptr) {
            continue;
        }
        if (pPartyMenber->mUnitParam == uniq_id) {
            if (!pPartyMenber->isMaster()) {
                break;
            }
            nHuman::stShellRequestMsg msg;
            msg.mShlOwnerUID = cNetMsgBase::popUniqueId(pMsgData->mShlRequestShlOwnerUID);
            msg.mTargetUID = cNetMsgBase::popUniqueId(pMsgData->mShlRequestTargetUID);
            msg.mShotSys = pMsgData->mShlRequestShotSys;
            msg.mShotGroup = pMsgData->mShlRequestShotGroup;
            msg.mShotIndex = pMsgData->mShlRequestShotIndex;
            msg.mLockOnIndex = pMsgData->mShlRequestLockOnIndex;
            pPartyMenber->registShlRequest(msg);
        }
    }
}

void nNetMsg::cNetMsgCtrlAction::popPos(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, bool set) {
    MtVector3 pos;
    f32 moveSpeed;
    f32 moveAngle;
    pos = sWorldOffset::getInstance()->getOffsetNetPos(pMsgData->mPos);
    moveSpeed = pMsgData->mMoveSpeed;
    moveAngle = pMsgData->mMoveAngle;
    if (set) {
        if (context.getPosReceiveInterval() < 0) {
            context.setPosReceiveInterval(0);
        } else {
            context.setPosReceiveInterval(MtNetTime::getInstance()->getTotalTime() - context.getPosReceiveTime());
        }
        context.setPosReceiveTime(MtNetTime::getInstance()->getTotalTime());
        context.setNetPos(pos);
        context.setMoveSpeed(moveSpeed);
        context.setMoveAngle(moveAngle);
        if (pModel != nullptr) {
            pModel->setupContextPos(true);
        }
    }
}

bool nNetMsg::cNetMsgCtrlAction::sendMsgDamageCore(uControl& rfCtrl, const cDamageMsg* pMsg, bool isServer) {
    if (pMsg == nullptr) {
        return false;
    }
    u32 atkUID = pMsg->getAttackerUID();
    u64 atkParamUID = pMsg->getAttackParamUID();
    u64 dfdNodeUID = pMsg->getDfdNodeUID();
    u16 atkAdjustUID = pMsg->getAtkAdjustUniqueId();
    MtVector3 damage_dir = pMsg->getDamageDir();
    u32 AtkAttr = pMsg->getAttackAttr();
    pushUniqueId(atkUID);
    push(atkParamUID);
    push(dfdNodeUID);
    push(atkAdjustUID);
    if (!isServer) {
        push(damage_dir.x);
        push(damage_dir.y);
        push(damage_dir.z);
    }
    push(AtkAttr);
    if (nLayout::getUniqueIDKind(atkUID) == nLayout::U_SHL) {
        u32 ownerID = pMsg->getShlOwnerUID();
        pushUniqueId(ownerID);
    }
    return true;
}

const MtDTI& nNetMsg::cNetMsgCtrlAction::getDTI() const {
    return nNetMsg::cNetMsgCtrlAction::DTI;
}

inline nNetMsg::cNetMsgCtrlBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgCtrlBase::MyDTI nNetMsg::cNetMsgCtrlBase::DTI("cNetMsgCtrlBase", &::nNetMsg::cNetMsgBase::DTI, 112ul, 0u, 1u);

inline nNetMsg::cNetMsgCtrlAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgCtrlAction::MyDTI nNetMsg::cNetMsgCtrlAction::DTI("cNetMsgCtrlAction", &::nNetMsg::cNetMsgCtrlBase::DTI, 120ul, 0x40010000u, 0u);

