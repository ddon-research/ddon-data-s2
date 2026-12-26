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

const MtDTI& nNetMsg::cNetMsgCtrlAction::getDTI() const {
    return nNetMsg::cNetMsgCtrlAction::DTI;
}

void nNetMsg::cNetMsgCtrlAction::setupIncludePacket(uControl& ctrl) {
    u32 t0 = ::nNetMsgData::createIncludePacketCtrl(mMsgId);
    mIncludePacket = mIncludePacket | t0;
}

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendMessage(uControl& rfCtrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendMessage")
    return {};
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

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::popPos(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData, bool set) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::popPos")
    /* stub */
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

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendPktCondition(uControl& rfCtrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendPktCondition")
    return {};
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

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendPktShlShot(uControl& rfCtrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendPktShlShot")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendPktKillArea(uControl& rfCtrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendPktKillArea")
    return {};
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

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendMsgActBow(uControl& ctrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendMsgActBow")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendMsgMasterParam(uControl& rfCtrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendMsgMasterParam")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendMsgOmAction(uControl& rfCtrl, u32 msgId) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendMsgOmAction")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendMsgStickShlParam(uControl& rfCtrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendMsgStickShlParam")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendMsgCustomSkillSync(uControl& rfCtrl) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendMsgCustomSkillSync")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgCtrlAction::sendMsgDamageCore(uControl& rfCtrl, const cDamageMsg* pMsg, bool isServer) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::sendMsgDamageCore")
    return {};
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

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receivePktCondition(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receivePktCondition")
    /* stub */
}

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receivePktCliffHang(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receivePktCliffHang")
    /* stub */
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
    // Approximate from the ELF
    u32 t0 = pMsgData->mTargetUid;
    u32 tgtUid = ::nNetMsg::cNetMsgBase::popUniqueId(t0);
    sWorldOffset* t2 = ::sWorldOffset::getInstance();
    MtVector3 frame88(t2->getOffsetNetPos(pMsgData->mTargetPos));
    f32 t3 = frame88.x;
    f32 t4 = frame88.y;
    f32 t5 = frame88.z;
    cContextInstance* t6 = context.mpContextInstance;
    cContextCharacter* t7 = context.mpContextCharacter;
    ::cContextInterface::setTargetUid(t6, t7, tgtUid);
    cContextInstance* t9 = context.mpContextInstance;
    cContextCharacter* t10 = context.mpContextCharacter;
    MtVector3 tag;
    ::cContextInterface::setTargetPos(t9, t10, tag);
    if (pModel == nullptr) {
        return;
    }
    unsigned int t12 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pModel) + 16);
    if (pModel->isEnable()) {
        pModel->setupContextTarget(true);
    }
}

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receivePktShlShot(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receivePktShlShot")
    /* stub */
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

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receivePktStateLive(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receivePktStateLive")
    /* stub */
}

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receivePktEnemyWaitting(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receivePktEnemyWaitting")
    /* stub */
}

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receivePktEnemyStartWait(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receivePktEnemyStartWait")
    /* stub */
}

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receiveMsgSlaveDamage(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receiveMsgSlaveDamage")
    /* stub */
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

__attribute__((weak)) void nNetMsg::cNetMsgCtrlAction::receiveMsgActBow(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlAction::stMsgCtrlActionData* pMsgData) {
    DDON_STUB("nNetMsg::cNetMsgCtrlAction::receiveMsgActBow")
    /* stub */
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
    // Approximate from the ELF
    MtVector3 frame104(::sWorldOffset::getInstance()->getOffsetNetPos(pMsgData->mOmReleasePos));
    MtVector3 pos;
    pos.x = frame104.x;
    pos.y = frame104.y;
    pos.z = frame104.z;
    ::cContextInterface::setOmReleasePos(context.mpContextInstance, context.mpContextCharacter, pos);
    ::cContextInterface::setOmReleaseAngle(context.mpContextInstance, context.mpContextCharacter, pMsgData->mOmReleaseAngle);
    if (msgId == 34) {
        MtQuaternion quat;
        quat.x = pMsgData->mOmReleaseQuatX;
        quat.y = pMsgData->mOmReleaseQuatY;
        quat.z = pMsgData->mOmReleaseQuatZ;
        quat.w = pMsgData->mOmReleaseQuatW;
        ::cContextInterface::setOmReleaseQuat(context.mpContextInstance, context.mpContextCharacter, quat);
        if (pModel != nullptr) {
            if (pModel->isEnable()) {
                if (pModel->getCatchCtrlPtr() != nullptr) {
                    pModel->getCatchCtrlPtr()->setThrowOm();
                }
            }
        }
    } else {
        if (pModel != nullptr) {
            if (pModel->isEnable()) {
                if (pModel->getCatchCtrlPtr() != nullptr) {
                    pModel->getCatchCtrlPtr()->setPutOm();
                }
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
    // Approximate from the ELF
    if (pModel != nullptr) {
        unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pModel) + 16);
        if (pModel->isEnable()) {
            u32 t3 = pMsgData->mShlRequestShlOwnerUID;
            u32 uniq_id = ::nNetMsg::cNetMsgBase::popUniqueId(t3);
            for (unsigned int i0_3 = 0; i0_3 <= 7u; i0_3 += 1u) {
                sPlayerManager* t4 = ::sPlayerManager::getInstance();
                uHuman* pPartyMenber = t4->getPlayerParty(static_cast<s32>(i0_3));
                if (pPartyMenber != nullptr) {
                    u32 t6 = pPartyMenber->mUnitParam;
                    if (t6 == uniq_id) {
                        if (!pPartyMenber->isMaster()) {
                            break;
                        } else {
                            u32 t8 = pMsgData->mShlRequestShlOwnerUID;
                            u32 t9 = ::nNetMsg::cNetMsgBase::popUniqueId(t8);
                            u32 t11 = pMsgData->mShlRequestTargetUID;
                            u32 t12 = ::nNetMsg::cNetMsgBase::popUniqueId(t11);
                            u32 t14 = pMsgData->mShlRequestShotSys;
                            u8 t15 = pMsgData->mShlRequestShotGroup;
                            u8 t16 = pMsgData->mShlRequestShotIndex;
                            u8 t17 = pMsgData->mShlRequestLockOnIndex;
                            nHuman::stShellRequestMsg frame72;
                            frame72.mTargetUID = t12;
                            frame72.mShotSys = t14;
                            frame72.mShotGroup = t15;
                            frame72.mShotIndex = t16;
                            frame72.mLockOnIndex = t17;
                            pPartyMenber->registShlRequest(frame72);
                        }
                    }
                }
            }
        }
    }
}

MtObject* nNetMsg::cNetMsgCtrlAction::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgCtrlAction;
}

void nNetMsg::cNetMsgCtrlBase::receiveControlBaseCore(cContextInterface& context, uDDOModel* pModel, nNetMsgData::CtrlBase::stMsgCtrlBaseData* pMsgData, u32 msgId) {
    if (msgId != 40) {
        ::cContextInterface::setSetWaitFlag(context.mpContextInstance, false);
    }
}

MtObject* nNetMsg::cNetMsgCtrlBase::MyDTI::newInstance() const {
    return nullptr;
}

inline nNetMsg::cNetMsgCtrlBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgCtrlBase::MyDTI nNetMsg::cNetMsgCtrlBase::DTI("cNetMsgCtrlBase", &::nNetMsg::cNetMsgBase::DTI, 112ul, 0u, 1u);

inline nNetMsg::cNetMsgCtrlAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgCtrlAction::MyDTI nNetMsg::cNetMsgCtrlAction::DTI("cNetMsgCtrlAction", &::nNetMsg::cNetMsgCtrlBase::DTI, 120ul, 0x40010000u, 0u);

