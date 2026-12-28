// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cHumanAction.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "cActList.h"
#include "cAction.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitGeom.h"
#include "cHitNode.h"
#include "cHumanActId.h"
#include "cJumpParamCtrl.h"
#include "cNetBase.h"
#include "cOcdBadStatusHuman.h"
#include "cOcdBase.h"
#include "cPlDeadFlow.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpActionSelect.h"
#include "cpAltitudeFallCtrl.h"
#include "cpCatchCtrl.h"
#include "cpCharacterEdit.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEquip.h"
#include "cpFsmCtrl.h"
#include "cpFsmItem.h"
#include "cpHugeble.h"
#include "cpInput.h"
#include "cpInvincibleCtrl.h"
#include "cpJob04.h"
#include "cpKeyCommand.h"
#include "cpLockOn.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpOmComponent.h"
#include "cpPartnerPawn.h"
#include "cpPawnThink.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpStateManager.h"
#include "cpVibration.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "nNpc.h"
#include "nObjCollision.h"
#include "nShlBase.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rEffectProvider.h"
#include "rItemList.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "uNpc.h"
#include "uOmModel.h"
#include "uPawn.h"
#include "uPlayer.h"
#include "uShlAlchemyObj.h"
#include "uShlBase.h"
#include "uSoundMotionSe.h"
#include "uStageMyRoom.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, f32 up, f32 dn, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3* pRayPos);
using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnInit(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnMove(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 getBankFromMotionNo(u32 motionNo); }

nKeyCommand::stKeyCommand HohukuCommand[14] = {
    {351, 350, 10, 1, 0, 1, 0, 65535, 65535, 0, 0, 0, 255, false},
    {297, 291, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {297, 292, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {297, 293, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {294, 291, 13, 3, 0, 1, 0, 3, 4, 2, 51, 0, 255, false},
    {296, 291, 13, 3, 0, 1, 0, 3, 4, 2, 54, 0, 255, false},
    {295, 291, 13, 3, 0, 1, 0, 3, 4, 2, 52, 0, 255, false},
    {294, 292, 13, 3, 0, 1, 0, 3, 4, 2, 51, 0, 255, false},
    {296, 292, 13, 3, 0, 1, 0, 3, 4, 2, 54, 0, 255, false},
    {295, 292, 13, 3, 0, 1, 0, 3, 4, 2, 52, 0, 255, false},
    {294, 293, 13, 3, 0, 1, 0, 3, 4, 2, 51, 0, 255, false},
    {296, 293, 13, 3, 0, 1, 0, 3, 4, 2, 54, 0, 255, false},
    {295, 293, 13, 3, 0, 1, 0, 3, 4, 2, 52, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand ItemHoldCommand[5] = {
    {190, 4294967295, 19, 1, 0, 1, 0, 0, 65535, 1, 149, 0, 255, false},
    {190, 184, 19, 1, 0, 1, 0, 9, 65535, 1, 149, 0, 255, false},
    {186, 4294967295, 1, 1, 0, 1, 0, 1, 2, 1, 0, 0, 255, false},
    {187, 4294967295, 1, 1, 0, 2, 0, 1, 2, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

f32 nHumanActUtility::getSequenceCountFrame(uHuman& human, u32 seqCnt, u32 bit, MOT_TYPE blend, u32 seqPage) {
    const s32 frm = static_cast<s32>(human.getMotion(blend)->getFrameMax());
    u32 seq;
    s32 checkframe;
    u32 count = 0;
    for (checkframe = 0; checkframe < frm; checkframe++) {
        seq = human.getMotion(blend)->calcSequence(seqPage, checkframe, checkframe);
        if (seq & (1 << bit)) {
            count++;
            if (count >= seqCnt) {
                break;
            }
        }
    }
    return static_cast<f32>(checkframe);
}

u32 nHumanActUtility::getSequenceCountNum(uHuman& human, u32 bit, MOT_TYPE blend, u32 seqPage) {
    const s32 frm = static_cast<s32>(human.getMotion(blend)->getFrameMax());
    u32 seq;
    s32 checkframe;
    u32 count = 0;
    for (checkframe = 0; checkframe < frm; checkframe++) {
        seq = human.getMotion(blend)->calcSequence(seqPage, checkframe, checkframe);
        if (seq & (1 << bit)) {
            count++;
        }
    }
    return count;
}

bool nHumanActUtility::cheakSequence(uHuman& human, u32 bit, u32 seqPage, MOT_TYPE s) {
    u32 seq = 0;
    uModel::Motion* pMot = human.getMotion(s);
    seq = pMot->getSequence(seqPage);
    return (seq & (1 << bit)) != 0;
}

f32 nHumanActUtility::getAttackAngleY(uHuman& human, f32 range) {
    if (human.getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
        return human.getInputPtr()->mMoveInfo.angle;
    }
    f32 dist = human.getComAdjustParam(4u);
    f32 angle = range;
    if (range < 0.0f) {
        angle = human.getComAdjustParam(3u);
    }
    angle *= 0.017453294f;
    cpLockOn::cLockOnTarget* pLock = sLockOnManager::mpInstance->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
    if (pLock != nullptr) {
        return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
    }
    return human.mpRotateCtrl->getFinalAngleY();
}

f32 nHumanActUtility::getAttackAngleY2(uHuman& human, f32 range) {
    if (human.getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
        f32 dist = human.getComAdjustParam(4u);
        f32 angle = range;
        if (range < 0.0f) {
            angle = human.getComAdjustParam(3u);
        }
        angle *= 0.017453294f;
        cpLockOn::cLockOnTarget* pLock = sLockOnManager::mpInstance->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
        if (pLock != nullptr) {
            return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
        }
        return human.getInputPtr()->mMoveInfo.angle;
    }
    return human.mpRotateCtrl->getFinalAngleY();
}

f32 nHumanActUtility::getAttackAngleY3(uHuman& human, f32 range) {
    f32 dist = human.getComAdjustParam(4u);
    f32 angle = range;
    if (range < 0.0f) {
        angle = human.getComAdjustParam(3u);
    }
    angle *= 0.017453294f;
    cpInput* t1 = human.getInputPtr();
    sLockOnManager* t2 = sLockOnManager::mpInstance;
    if (t1->mMoveInfo.type != cpInput::MV_NONE) {
        cpLockOn::cLockOnTarget* pLock = t2->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
        if (pLock != nullptr) {
            return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
        }
        return human.getInputPtr()->mMoveInfo.angle;
    }
    cpLockOn::cLockOnTarget* pLock = t2->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
    if (pLock != nullptr) {
        return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
    }
    return human.mpRotateCtrl->getFinalAngleY();
}

f32 nHumanActUtility::getAttackAngleY4(uHuman& human, f32 range) {
    f32 dist = human.getComAdjustParam(4);
    f32 angle = range;
    if (range < 0.0f) {
        angle = human.getComAdjustParam(3) * 0.017453294f;
    }
    cpLockOn::cLockOnTarget* pLock = sLockOnManager::mpInstance->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
    if (pLock != nullptr) {
        return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
    }
    return human.mpRotateCtrl->getFinalAngleY();
}

bool nHumanActUtility::reqSetSynchronizeEffect(uHuman* pHuman, u32 epvType, u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset) {
    bool result = false;
    if (pHuman == nullptr) {
        return false;
    }
    if (pHuman->mpEffectStatusManager == nullptr || pHuman->mpEffectProvider == nullptr) {
        return false;
    }
    rEffectProvider* pEPV = pHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(epvType));
    if (pEPV == nullptr) {
        return false;
    }
    sEffectExt::EfcParam param;
    param.setParent(pHuman, JointNo);
    param.setPos(offset);
    result = pHuman->mpEffectStatusManager->setSynchronizeEffect(syncFlag, static_cast<sEffectExt::EFC_END_TYPE>(endType), pEPV, indexNo, elementNo, param, pHuman);
    if (!result) {
        return false;
    }
    pHuman->mpEffectStatusManager->onSyncFlag(syncFlag);
    return true;
}

bool nHumanActUtility::reqSetSynchronizeEffectToTarget(uHuman* pHuman, uDDOModel* pTarget, u32 epvType, u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset) {
    bool result = false;
    if (pHuman == nullptr || pTarget == nullptr) {
        return false;
    }
    if (pHuman->mpEffectStatusManager == nullptr || pHuman->mpEffectProvider == nullptr) {
        return false;
    }
    rEffectProvider* pEPV = pHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(epvType));
    if (pEPV == nullptr) {
        return false;
    }
    sEffectExt::EfcParam param;
    param.setParent(pTarget, JointNo);
    param.setPos(offset);
    result = pHuman->mpEffectStatusManager->setSynchronizeEffect(syncFlag, static_cast<sEffectExt::EFC_END_TYPE>(endType), pEPV, indexNo, elementNo, param, pHuman);
    if (!result) {
        return false;
    }
    pHuman->mpEffectStatusManager->onSyncFlag(syncFlag);
    return true;
}

void nHumanActUtility::reqOnSyncFlag(uHuman* pHuman, u64 syncFlag) {
    if (pHuman == nullptr) {
        return;
    }
    if (pHuman->mpEffectStatusManager == nullptr) {
        return;
    }
    pHuman->mpEffectStatusManager->mSyncFlag = syncFlag | pHuman->mpEffectStatusManager->mSyncFlag;
}

void nHumanActUtility::setInvincibleTime(uHuman& human, f32 time, bool isApplyAbility) {
    if (isApplyAbility) {
        s32 level;
        s32 param;
        if (human.getContextPlayerInfo() != nullptr && human.getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0114, level, param, 0)) {
            time += static_cast<f32>(param);
        }
    }
    human.setInvincibleTime(time);
}

cpInput::unBtnInfo nHumanActUtility::getSpecifiedCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman) {
    cpInput::unBtnInfo resultBtnInfo;
    nHuman::CUSTOM_SKILL_PALLET palletNo;
    resultBtnInfo.raw = 0;
    for (s32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
        palletNo = static_cast<nHuman::CUSTOM_SKILL_PALLET>(i);
        if (pHuman->getCustomSkillPalletR(palletNo, nHuman::CSUTOM_SKILL_GROUP_CURRENT) == skillID) {
            switch (palletNo) {
                case nHuman::CUSTOM_SKILL_PALLET_1:
                    if (sInputManager::getInstance()->getInputMode() != 0 && pHuman->isMyPlayer()) {
                        resultBtnInfo.csDerive0 = true;
                    } else {
                        resultBtnInfo.attack1 = true;
                        resultBtnInfo.customSkill0 = true;
                    }
                    break;
                case nHuman::CUSTOM_SKILL_PALLET_2:
                    if (sInputManager::getInstance()->getInputMode() != 0 && pHuman->isMyPlayer()) {
                        resultBtnInfo.csDerive1 = true;
                    } else {
                        resultBtnInfo.attack2 = true;
                        resultBtnInfo.customSkill1 = true;
                    }
                    break;
            }
        }
    }
    for (s32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
        palletNo = static_cast<nHuman::CUSTOM_SKILL_PALLET>(i);
        if (pHuman->getCustomSkillPalletL(palletNo, nHuman::CSUTOM_SKILL_GROUP_CURRENT) == skillID) {
            switch (palletNo) {
                case nHuman::CUSTOM_SKILL_PALLET_1:
                    if (sInputManager::getInstance()->getInputMode() != 0 && pHuman->isMyPlayer()) {
                        resultBtnInfo.csDerive2 = true;
                    } else {
                        resultBtnInfo.attack1 = true;
                        resultBtnInfo.customSkill2 = true;
                    }
                    break;
                case nHuman::CUSTOM_SKILL_PALLET_2:
                    if (sInputManager::getInstance()->getInputMode() != 0 && pHuman->isMyPlayer()) {
                        resultBtnInfo.csDerive3 = true;
                    } else {
                        resultBtnInfo.attack2 = true;
                        resultBtnInfo.customSkill3 = true;
                    }
                    break;
            }
        }
    }
    return resultBtnInfo;
}

cpInput::unBtnInfo nHumanActUtility::getRendaCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman) {
    cpInput::unBtnInfo retBtnInfo;
    retBtnInfo.raw = 0;
    if (pHuman != nullptr) {
        cpInput::unBtnInfo skillSetBtnInfo = getSpecifiedCustomBtnInfo(skillID, pHuman);
        cpInput::unBtnInfo finalPushBtnInfo = pHuman->mpKeyCommand->getCstmBtnInfoTrg();
        if (sInputManager::getInstance()->getInputMode() != 0 && pHuman->isMyPlayer()) {
            if (skillSetBtnInfo.csDerive0 && finalPushBtnInfo.customSkill0) {
                retBtnInfo.csDerive0 = true;
            }
            if (skillSetBtnInfo.csDerive1 && finalPushBtnInfo.customSkill1) {
                retBtnInfo.csDerive1 = true;
            }
            if (skillSetBtnInfo.csDerive2 && finalPushBtnInfo.customSkill2) {
                retBtnInfo.csDerive2 = true;
            }
            if (skillSetBtnInfo.csDerive3 && finalPushBtnInfo.customSkill3) {
                retBtnInfo.csDerive3 = true;
            }
        } else if (skillSetBtnInfo.attack1) {
            if (finalPushBtnInfo.attack1) {
                retBtnInfo.attack1 = true;
            } else {
                retBtnInfo.attack2 = true;
            }
        } else {
            if (finalPushBtnInfo.attack2) {
                retBtnInfo.attack2 = true;
            }
        }
    }
    return retBtnInfo;
}

void nHumanActUtility::setCstmResource(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman) {
    pHuman->setCstmMotionList(skillID);
    pHuman->setCstmCollision(skillID);
    pHuman->setCstmMotionSe(skillID);
}

void nHumanActUtility::resetCstmResource(uHuman* pHuman) {
    pHuman->resetCstmMotionList();
    pHuman->resetCstmCollision();
    pHuman->resetCstmMotionSe();
}

u32 nHumanActUtility::getActionNo(uDDOModel& mod) {
    if (mod.getActMgrPtr() != nullptr) {
        return mod.getActMgrPtr()->getActionNo();
    } else {
        return 0xFFFFFFFF;
    }
}

bool nHumanActUtility::searchMyShlFromShlID(uDDOModel& mod, nShlBase::SHL_ID id) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(id, &shl_array, &mod);
    for (u32 i = 0; i < shl_array.length(); i++) {
        if (static_cast<uShlBase*>(shl_array.getBuffer()[i])->getOwner() != nullptr && mod.getUnitParam() == static_cast<uShlBase*>(shl_array.getBuffer()[i])->getOwner()->getUnitParam()) {
            return true;
        }
    }
    return false;
}

MtObject* cHumanActBase::MyDTI::newInstance() const {
    return new (16u) cHumanActBase;
}

void cHumanActBase::init() {
    cAction::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    if (mpActMgr != nullptr) {
        const cActParam* pParam = mpActMgr->getActParam();
        if (pParam != nullptr) {
            mpParam = const_cast<cActParam*>(pParam);
        }
    }
    mpHuman->checkCancellableAction();
    cContextInterface& pCon = mpHuman->getContextInterface();
    mIsBeforeActDrawingSword = mpHuman->isActDrawingSword();
    if (mpModel->isObjStatusOld(1)) {
        mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    }
    if (mpHuman->isMaster() && mpParam != nullptr && (mpParam->getBitWork() & nHuman::ACTBIT_HUMAN_BATTLEMODE) != 0) {
        mpHuman->setDrawingSword(true);
    }
    if (pCon.isCustomWork(1)) {
        mpHuman->setIsActDrawingSword(true);
    } else {
        mpHuman->setIsActDrawingSword(false);
    }
    if (checkActParamBit(nHuman::ACTBIT_HUMAN_CLIFF_ACT)) {
        mpHuman->setIsCliffCheckAct(true);
    } else {
        mpHuman->setIsCliffCheckAct(false);
    }
    if (checkActParamBit(nHuman::ACTBIT_HUMAN_CLIFF_NO_FALL)) {
        mpHuman->setIsCliffCheckNoMove(true);
    } else {
        mpHuman->setIsCliffCheckNoMove(false);
    }
    mpHuman->setIsCanNextCustmSkillLevel(false);
    if (mpHuman->mpEquip != nullptr) {
        mpHuman->mpEquip->resetWeaponCtrl();
    }
    mpHuman->setSlipSlope(false);
    clearActionWorkFlag();
}

void cHumanActBase::move() {
    mpHuman->setIsOmTiming(false);
    cAction::move();
    bool iscanemotion = false;
    if (mpHuman->mEmotionTimer <= 0.0f) {
        if (!mpHuman->isEventBusy()) {
            u32 actno = mpHuman->getActMgrPtr()->getActionNo();
            if (actno == 3 || actno == 4 || mpHuman->isFootWork() || actno == 382 || (actno >= 242 && actno <= 372)) {
                iscanemotion = true;
            }
        }
    }
    mpHuman->setIsCanSetEmotion(iscanemotion);
}

void cHumanActBase::final() {
    cAction::final();
    if (mpHuman != nullptr) {
        mpHuman->setDefaultRotateSpeed(mpHuman->getComAdjustParam(1) * 0.0174532942f);
        mpHuman->setIsBeforeAttackHit(false);
        mpHuman->setIsBeforeGuarded(false);
        mpHuman->setIsRecevedDamage(false);
        mpHuman->setIsCanNextCustmSkillLevel(false);
        clearActionWorkFlag();
    }
}

void cHumanActBase::changeJobCommonMotion(u32& motNo) {
    bool isBattleMode = false;
    if (motNo != nHuman::MOT_CATAPULT_JUMP_END) {
        cContextInterface& pCon = mpHuman->getContextInterface();
        isBattleMode = pCon.isCustomWork(1);
        switch (mpHuman->getJob()) {
        case nHuman::JOB_ID_ERROR:
        case nHuman::JOB_ID_NONE:
            return;
        default:
            break;
        }
        if (isBattleMode) {
            switch (motNo) {
            case nHuman::MOT_WOMAN_WAIT:
            case nHuman::MOT_WOMAN_WALK:
            case nHuman::MOT_WOMAN_RUN:
                motNo -= nHuman::MOT_WOMAN_WAIT;
                break;
            }
            motNo |= 0x300;
        }
    }
}

void cHumanActBase::getCustomSkillIDAndLevelFromActNo(u32 ActionNo) {
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) != 0) {
        nHuman::CUSTOM_SKILL_ENUM t0 = cHumanActId::getCustomSkillId(ActionNo, static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) + 40)));
        mCustomSkillID = t0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t1 != 0) {
            if (static_cast<int>(mCustomSkillID) <= 20) {
                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)) + 255) > 9) {
                    mSkillLv = nHuman::HM_SKILL_LV_NONE;
                } else {
                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)));
                    unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t1 + (static_cast<unsigned long>(t2) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(t0)) * 4)) + 2376);
                    mSkillLv = static_cast<nHuman::HM_SKILL_LV>(t3);
                    if (t3 != 0) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) != 0) {
                            nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) + 40)));
                            if (static_cast<int>(maxLv) < static_cast<int>(mSkillLv)) {
                                mSkillLv = maxLv;
                            }
                            if (static_cast<int>(mSkillLv) > 5) {
                                mpHuman->mCanNextCustmSkillLevel = true;
                            }
                        } else {
                            nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, nHuman::JOB_ID_NONE);
                            if (static_cast<int>(maxLv) < static_cast<int>(mSkillLv)) {
                                mSkillLv = maxLv;
                            }
                            if (static_cast<int>(mSkillLv) > 5) {
                                mpHuman->mCanNextCustmSkillLevel = true;
                            }
                        }
                    }
                }
            } else {
                mSkillLv = nHuman::HM_SKILL_LV_NONE;
            }
        } else {
            mSkillLv = nHuman::HM_SKILL_LV_NONE;
        }
    } else {
        nHuman::CUSTOM_SKILL_ENUM t0 = cHumanActId::getCustomSkillId(ActionNo, nHuman::JOB_ID_NONE);
        mCustomSkillID = t0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t1 != 0) {
            if (static_cast<int>(mCustomSkillID) <= 20) {
                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)) + 255) > 9) {
                    mSkillLv = nHuman::HM_SKILL_LV_NONE;
                } else {
                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)));
                    unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t1 + (static_cast<unsigned long>(t2) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(t0)) * 4)) + 2376);
                    mSkillLv = static_cast<nHuman::HM_SKILL_LV>(t3);
                    if (t3 != 0) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) != 0) {
                            nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) + 40)));
                            if (static_cast<int>(maxLv) < static_cast<int>(mSkillLv)) {
                                mSkillLv = maxLv;
                            }
                            if (static_cast<int>(mSkillLv) > 5) {
                                mpHuman->mCanNextCustmSkillLevel = true;
                            }
                        } else {
                            nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, nHuman::JOB_ID_NONE);
                            if (static_cast<int>(maxLv) < static_cast<int>(mSkillLv)) {
                                mSkillLv = maxLv;
                            }
                            if (static_cast<int>(mSkillLv) > 5) {
                                mpHuman->mCanNextCustmSkillLevel = true;
                            }
                        }
                    }
                }
            } else {
                mSkillLv = nHuman::HM_SKILL_LV_NONE;
            }
        } else {
            mSkillLv = nHuman::HM_SKILL_LV_NONE;
        }
    }
}

bool cHumanActBase::isCustomSKillBuildUp() const {
    return mSkillLv > 5;
}

void cHumanActBase::getCustomSkillIDAndLevelFromActNo_PreInit(u32 ActionNo) {
    if (mpModel == nullptr || !mpModel->isHuman()) {
        return;
    }
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    mCustomSkillID = cHumanActId::getCustomSkillId(ActionNo, pHuman->getJob());
    mSkillLv = pHuman->getCustomSkillLv(mCustomSkillID);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, pHuman->getJob());
    if (mSkillLv > maxLv) {
        mSkillLv = maxLv;
    }
}

void cHumanActBase::actionWorkFlag_On() {
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = true;
}

void cHumanActBase::setEndActNoSendOcdBadStatus() {
    if (mpHuman->getOcdCtrlPtr()->isOcdActive(4100u)) {
        mpModel->getActionRequestPtr()->mEndAction = 155;
    } else {
        if (mpHuman->getOcdCtrlPtr()->isOcdActive(4108u)) {
            mpModel->getActionRequestPtr()->mEndAction = 159;
        } else {
            if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4106u)) {
                if (mpHuman->getOcdCtrlPtr()->isOcdActive(4107u)) {
                    mpModel->getActionRequestPtr()->mEndAction = 164;
                } else {
                    if (mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                        mpModel->getActionRequestPtr()->mEndAction = 388;
                    }
                }
            } else {
                mpModel->getActionRequestPtr()->mEndAction = 164;
            }
        }
    }
    endActionNoSend();
}

bool cHumanActBase::updateFinalQuatAndVelocity(f32 velocityRate, u32 type) {
    bool isUsedHose = false;
    uDDOModel* p_model = mpModel;
    if (p_model != nullptr) {
        cpActionSelect* p_act_sel = p_model->getActionSelectPtr();
        if (p_act_sel != nullptr) {
            if (type & UPDATE_QUAT_CAM_DIR) {
                uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                if (pCamera != nullptr) {
                    f32 angle = pCamera->getAngleY();
                    p_model->setFinalAngleY(angle, -1.0f);
                }
            } else {
                p_model->setFinalAngleY(p_act_sel->getAngleY(), -1.0f);
            }
            if (type & UPDATE_VELOCITY_UPDATE) {
                f32 spd_rate;
                if (type & UPDATE_VELOCITY_NO_SPD) {
                    spd_rate = 1.0f;
                } else {
                    spd_rate = p_act_sel->getMoveSpeed();
                }
                if (type & UPDATE_VELOCITY_CAM_DIR) {
                    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
                    MtVector3 dir = moveInfo.dir;
                    p_model->mVelocity = dir * velocityRate * spd_rate;
                } else {
                    p_model->mVelocity = p_model->getFinalQuat().getDirection() * velocityRate * spd_rate;
                }
            }
        }
    }
    return isUsedHose;
}

MtObject* cHumanActFootwork::MyDTI::newInstance() const {
    return new (16u) cHumanActFootwork;
}

void cHumanActFootwork::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -2.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -2.0f * t0;
    mpModel->mAcceleration.z = -2.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpHuman->mIsAgainDash = false;
    mIsRight = false;
    mIsRight = mpHuman->getForwardLeg();
    if (mpModel->getChargeCtrlPtr() != nullptr) {
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                mpModel->getChargeCtrlPtr()->endCharge();
            }
        }
    }
    mFootWorkTime = 0.0f;
}

void cHumanActFootwork::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 0x401;
    if (mpHuman->checkSetErosionTouch()) {
        mpHuman->setTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
        mpHuman->setIsDispErosionIcon(true);
    }
    u32 motNo;
    bool isBattleMode = sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE;
    cContextInterface& pCon = mpHuman->getContextInterface();
    if (isBattleMode) {
        if (!pCon.isCustomWork(1)) {
            if (mIsRight && !mpHuman->isBattleModel()) {
                motNo = nHuman::MOT_WAIT_CAUTION_RIGHT;
            } else {
                motNo = nHuman::MOT_WAIT_CAUTION;
            }
        } else if (mpHuman->getSex() != 0) {
            if (mIsRight && !mpHuman->isBattleModel()) {
                motNo = nHuman::MOT_WOMAN_WAIT_RIGHT;
            } else {
                motNo = nHuman::MOT_WOMAN_WAIT;
            }
        } else {
            if (mIsRight && !mpHuman->isBattleModel()) {
                motNo = nHuman::MOT_WAIT_RIGHT;
            } else {
                motNo = nHuman::MOT_WAIT;
            }
        }
    } else if (mpHuman->getSex() != 0) {
        if (mIsRight && !mpHuman->isBattleModel()) {
            motNo = nHuman::MOT_WOMAN_WAIT_RIGHT;
        } else {
            motNo = nHuman::MOT_WOMAN_WAIT;
        }
    } else {
        if (mIsRight && !mpHuman->isBattleModel()) {
            motNo = nHuman::MOT_WAIT_RIGHT;
        } else {
            motNo = nHuman::MOT_WAIT;
        }
    }
    changeJobCommonMotion(motNo);
    if (mpHuman->isClosePosCheck()) {
        motNo = 170;
    }
    mpModel->setDDOMotion(motNo, false, 1, 10.0f, 0.0f, 1.0f);
    if (mpParam->getParam0() == 1 || mpParam->getParam0() == 2) {
        if (sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            if (mRno0 * 1.0f > 0.0f) {
                mpHuman->getActionRequestPtr()->setEndAction(0);
                endActionNoSend();
                return;
            }
        }
        mRno0++;
    }
    if (mpHuman->isMaster() && mpParam->getParam0() != 2) {
        if (mpHuman->mIsPlayer || mpHuman->mIsPawn) {
            if (sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                mFootWorkTime += mpHuman->getDeltaTime();
                if (mFootWorkTime >= 90.0f) {
                    mpHuman->getActionRequestPtr()->requestAction(2);
                }
            }
        }
    }
}

void cHumanActFootwork::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mIsDispErosionIcon = false;
    if (sArea::getInstance() == nullptr) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        return;
    }
    if (mpHuman->mTouchType != nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
        return;
    }
    mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
}

MtObject* cHumanActWalk::MyDTI::newInstance() const {
    return new (16u) cHumanActWalk;
}

void cHumanActWalk::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mIsRight = false;
    mIsRight = mpHuman->getForwardLeg();
    if (!mpHuman->isMaster()) {
        if (mpHuman->mGuardComponent.mpSlave != nullptr) {
            u32 oldAct = mpHuman->getActMgrPtr()->getActionNoOld();
            if ((oldAct - 3u) > 1u) {
                mpHuman->getSlavePtr()->mIsFirstMove = false;
            }
            if (mpHuman->isClosePosCheck()) {
                f32 t2 = mpHuman->getComAdjustParam(81u);
                mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
            } else {
                f32 t2 = mpHuman->getComAdjustParam(29u);
                mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
            }
            mIsOldHura = false;
        } else {
            mIsOldHura = false;
        }
    } else {
        mIsOldHura = false;
    }
}

__attribute__((weak)) void cHumanActWalk::move() {
    DDON_STUB("cHumanActWalk::move")
    /* stub */
}

void cHumanActWalk::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mIsDispErosionIcon = false;
    if (sArea::getInstance() == nullptr) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        return;
    }
    if (mpHuman->mTouchType != nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
        return;
    }
    mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
}

MtObject* cHumanActRun::MyDTI::newInstance() const {
    return new (16u) cHumanActRun;
}

void cHumanActRun::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mIsRight = false;
    mIsRight = mpHuman->getForwardLeg();
    if (!mpHuman->isMaster()) {
        if (mpHuman->mGuardComponent.mpSlave != nullptr) {
            u32 oldAct = mpHuman->getActMgrPtr()->getActionNoOld();
            if ((oldAct - 3u) > 1u) {
                mpHuman->getSlavePtr()->mIsFirstMove = false;
            }
            if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                    f32 t2 = mpHuman->getComAdjustParam(27u);
                    if (mpHuman->isClosePosCheck()) {
                        f32 t3 = mpHuman->getComAdjustParam(82u);
                        mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        mIsOldHura = false;
                    } else {
                        mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                        mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
                        mIsOldHura = false;
                    }
                } else {
                    f32 t2 = mpHuman->getComAdjustParam(28u);
                    if (mpHuman->isClosePosCheck()) {
                        f32 t3 = mpHuman->getComAdjustParam(82u);
                        mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        mIsOldHura = false;
                    } else {
                        mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                        mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
                        mIsOldHura = false;
                    }
                }
            } else {
                f32 t2 = mpHuman->getComAdjustParam(26u);
                if (mpHuman->isClosePosCheck()) {
                    f32 t3 = mpHuman->getComAdjustParam(82u);
                    mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                    mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                    mIsOldHura = false;
                } else {
                    mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                    mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
                    mIsOldHura = false;
                }
            }
        } else {
            mIsOldHura = false;
        }
    } else {
        mIsOldHura = false;
    }
}

void cHumanActRun::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 0x401;
    if (mpHuman->checkSetErosionTouch()) {
        if (mpHuman->isPawn()) {
            mpHuman->setTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
        }
    }
    if (!mpHuman->mIsCanRunOld) {
        if (mpHuman->isCanMove()) {
            mpModel->getActionRequestPtr()->setEndAction(3);
        }
        endAction();
    }
    switch (mRno0) {
    case 0: {
        mRno0++;
        u32 motNo;
        if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea() && !mpHuman->isSafeZone()) {
            motNo = nHuman::MOT_RUN_CAUTION;
        } else if (mpHuman->mSex == 0) {
            motNo = nHuman::MOT_RUN;
        } else {
            motNo = nHuman::MOT_WOMAN_RUN;
        }
        changeJobCommonMotion(motNo);
        if (mpHuman->isClosePosCheck()) {
            mIsOldHura = true;
            motNo = nHuman::MOT_CLOSE_RUN;
        }
        if (mIsRight && !mpHuman->isBattleModel()) {
            mpModel->setDDOMotion(motNo, false, 1, 10.0f, 13.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(motNo, false, 1, 10.0f, 0.0f, 1.0f);
        }
    }
    case 1: {
        if (mpHuman->isSafeZoneOld() != mpHuman->isSafeZone()) {
            u32 motNo;
            if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea() && !mpHuman->isSafeZone()) {
                motNo = nHuman::MOT_RUN_CAUTION;
            } else if (mpHuman->mSex == 0) {
                motNo = nHuman::MOT_RUN;
            } else {
                motNo = nHuman::MOT_WOMAN_RUN;
            }
            changeJobCommonMotion(motNo);
            mpModel->setDDOMotion(motNo, false, 1, 10.0f, mpHuman->getMotionFrame(MOT_BASE), 1.0f);
        }
        bool isHura = mpHuman->isClosePosCheck();
        if (isHura != mIsOldHura) {
            if (mpHuman->isClosePosCheck()) {
                mpModel->setDDOMotion(nHuman::MOT_CLOSE_RUN, false, 1, 10.0f, mpHuman->getMotionFrame(MOT_BASE), 1.0f);
            } else {
                u32 motNo;
                if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea() && !mpHuman->isSafeZone()) {
                    motNo = nHuman::MOT_RUN_CAUTION;
                } else if (mpHuman->mSex == 0) {
                    motNo = nHuman::MOT_RUN;
                } else {
                    motNo = nHuman::MOT_WOMAN_RUN;
                }
                changeJobCommonMotion(motNo);
                mpModel->setDDOMotion(motNo, false, 1, 10.0f, mpHuman->getMotionFrame(MOT_BASE), 1.0f);
            }
        }
        mIsOldHura = isHura;
        break;
    }
    }
    if (mpHuman->isClosePosCheck()) {
        if (mpHuman->getMotionNo(MOT_BASE) != nHuman::MOT_CLOSE_RUN) {
            mpModel->setDDOMotion(nHuman::MOT_CLOSE_RUN, false, 1, -1.0f, 0.0f, 1.0f);
        }
    }
    f32 speed;
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        speed = mpHuman->getComAdjustParam(26);
    } else {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
            if (!mpHuman->isSafeZone()) {
                speed = mpHuman->getComAdjustParam(27);
            } else {
                speed = mpHuman->getComAdjustParam(26);
            }
        } else if (mpHuman->isSafeZone()) {
            speed = mpHuman->getComAdjustParam(26);
        } else {
            speed = mpHuman->getComAdjustParam(28);
        }
    }
    if (mpHuman->isClosePosCheck()) {
        speed = mpHuman->getComAdjustParam(82);
    }
    if (mpHuman->isMaster() || !static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea() || mpHuman->checkZoneState(nHuman::HUMAN_ZONE_STATE_RASEN_KAIDAN)) {
        updateFinalQuatAndVelocity(speed, UPDATE_VELOCITY_UPDATE | UPDATE_VELOCITY_NO_SPD);
    }
}

void cHumanActRun::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mIsDispErosionIcon = false;
    if (sArea::getInstance() == nullptr) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        return;
    }
    if (mpHuman->mTouchType != nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
        return;
    }
    mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
}

MtObject* cHumanActAutoRunBase::MyDTI::newInstance() const {
    return new (16u) cHumanActAutoRunBase;
}

void cHumanActAutoRunBase::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    t0->mVelocity = MtVector3::Zero;
    float t4 = -10.0f;
    const f32 t5 = MtVector3::AxisY.x;
    const f32 t6 = MtVector3::AxisY.y;
    const f32 t7 = MtVector3::AxisY.z;
    t0->mAcceleration.x = t4 * t5;
    t0->mAcceleration.y = t4 * t6;
    t0->mAcceleration.z = t4 * t7;
    t0->mAcceleration.pad_ = 0.0f;
}

void cHumanActAutoRunBase::move() {
    cHumanActBase::move();
}

void cHumanActAutoRunBase::checkMotion() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->isClosePosCheck()) {
        if (mpHuman->getMotionNo(MOT_BASE) != 172) {
            mpModel->setDDOMotion(nHuman::MOT_CLOSE_RUN, false, 1, -1.0f, 0.0f, 1.0f);
        }
        return;
    }
    if (mpHuman->isCanRun()) {
        u32 checkMotNo1 = nHuman::MOT_WOMAN_RUN;
        u32 checkMotNo2 = 4;
        u32 checkMotNo3 = 7;
        changeJobCommonMotion(checkMotNo1);
        changeJobCommonMotion(checkMotNo2);
        changeJobCommonMotion(checkMotNo3);
        if (mpHuman->getMotionNo(MOT_BASE) != checkMotNo1
            || mpHuman->getMotionNo(MOT_BASE) != checkMotNo2
            || mpHuman->getMotionNo(MOT_BASE) != checkMotNo3) {
            u32 motNo = 0;
            if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()
                && !mpHuman->isSafeZone()) {
                motNo = nHuman::MOT_RUN_CAUTION;
            } else if (mpHuman->mSex == 0) {
                motNo = nHuman::MOT_RUN;
            } else {
                motNo = nHuman::MOT_WOMAN_RUN;
            }
            changeJobCommonMotion(motNo);
            mpModel->setDDOMotion(motNo, false, 1, -1.0f, 0.0f, 1.0f);
        }
    } else if (mpHuman->isCanMove()) {
        u32 checkMotNo1 = nHuman::MOT_WOMAN_WALK;
        u32 checkMotNo2 = 3;
        u32 checkMotNo3 = 6;
        changeJobCommonMotion(checkMotNo1);
        changeJobCommonMotion(checkMotNo2);
        changeJobCommonMotion(checkMotNo3);
        if (mpHuman->getMotionNo(MOT_BASE) != checkMotNo1
            || mpHuman->getMotionNo(MOT_BASE) != checkMotNo2
            || mpHuman->getMotionNo(MOT_BASE) != checkMotNo3) {
            u32 motNo = 0;
            if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()
                && !mpHuman->isSafeZone()) {
                motNo = nHuman::MOT_WALK_CAUTION;
            } else if (mpHuman->mSex == 0) {
                motNo = nHuman::MOT_WALK;
            } else {
                motNo = nHuman::MOT_WOMAN_WALK;
            }
            changeJobCommonMotion(motNo);
            mpModel->setDDOMotion(motNo, false, 1, -1.0f, 0.0f, 1.0f);
        }
    } else {
        setWaitMotion();
    }
}

void cHumanActAutoRunBase::setWaitMotion() {
    u32 motNo;
    bool isRight = false;
    isRight = mpHuman->getForwardLeg();
    if (sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE) {
        if (!mpHuman->isBattleModel()) {
            if (isRight) {
                motNo = nHuman::MOT_WAIT_CAUTION_RIGHT;
            } else {
                motNo = nHuman::MOT_WAIT_CAUTION;
            }
        } else {
            if (mpHuman->mSex != 0) {
                motNo = nHuman::MOT_WOMAN_WAIT;
            } else {
                motNo = nHuman::MOT_WAIT;
            }
        }
    } else {
        if (mpHuman->isBattleModel()) {
            if (mpHuman->getSex() != 0) {
                motNo = nHuman::MOT_WOMAN_WAIT;
            } else {
                motNo = nHuman::MOT_WAIT;
            }
        } else {
            if (mpHuman->mSex != 0) {
                if (isRight) {
                    motNo = nHuman::MOT_WOMAN_WAIT_RIGHT;
                } else {
                    motNo = nHuman::MOT_WOMAN_WAIT;
                }
            } else {
                if (isRight) {
                    motNo = nHuman::MOT_WAIT_RIGHT;
                } else {
                    motNo = nHuman::MOT_WAIT;
                }
            }
        }
    }
    changeJobCommonMotion(motNo);
    mpModel->setDDOMotion(motNo, false, uModel::Motion::A_NULL_TRANS_OFF, -1.0f, 0.0f, 1.0f);
}

void cHumanActAutoRunBase::checkMoveSpeed(f32& speed) {
    if (mpHuman == nullptr) {
        return;
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
            if (!mpHuman->isSafeZone()) {
                speed = mpHuman->getComAdjustParam(27u);
            } else {
                speed = mpHuman->getComAdjustParam(26u);
            }
        } else {
            if (mpHuman->isSafeZone()) {
                speed = mpHuman->getComAdjustParam(26u);
            } else {
                speed = mpHuman->getComAdjustParam(28u);
            }
        }
    } else {
        speed = mpHuman->getComAdjustParam(26u);
    }
    if (!mpHuman->mIsCanRunOld) {
        if (mpHuman->isCanMove()) {
            speed = mpHuman->getComAdjustParam(29u);
        } else {
            speed = 0.0f;
        }
    }
    if (!mpHuman->isClosePosCheck()) {
        return;
    }
    speed = mpHuman->getComAdjustParam(82u);
}

MtObject* cHumanActStraightAutoRun::MyDTI::newInstance() const {
    return new (16u) cHumanActStraightAutoRun;
}

void cHumanActStraightAutoRun::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    uHuman* t2 = mpHuman;
    t2->mVelocity.x = MtVector3::Zero.x;
    t2->mVelocity.y = MtVector3::Zero.y;
    t2->mVelocity.z = MtVector3::Zero.z;
    t2->mVelocity.pad_ = 0.0f;
    const f32 t3 = MtVector3::AxisY.y;
    const f32 t4 = MtVector3::AxisY.z;
    t2->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    t2->mAcceleration.y = -10.0f * t3;
    t2->mAcceleration.z = -10.0f * t4;
    t2->mAcceleration.pad_ = 0.0f;
    t2->setDefaultRotateSpeed(t2->getComAdjustParam(99u));
    if (!mpHuman->mAutoRunInfo.mIsActive) {
        mpHuman->setupStraightAutoRun();
    }
}

void cHumanActStraightAutoRun::move() {
    cHumanActAutoRunBase::move();
    mpModel->mObjStatus = 0x401;
    mpHuman->isMaster();
    checkMotion();
    f32 speed = 0.0f;
    checkMoveSpeed(speed);
    mpHuman->setVelocity(mpModel->getQuat().getDirection().normalizeFast() * speed);
    updateFinalQuatAndVelocity(speed, UPDATE_VELOCITY_NONE);
    if (mpHuman->isMaster()) {
        if (!mpHuman->mAutoRunInfo.mIsActive) {
            endAction();
        }
    } else if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        endAction();
    }
}

MtObject* cHumanActHomingAutoRun::MyDTI::newInstance() const {
    return new (16u) cHumanActHomingAutoRun;
}

void cHumanActHomingAutoRun::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    const f32 t1 = MtVector3::Zero.x;
    t0->mVelocity.x = t1;
    const f32 t2 = MtVector3::Zero.y;
    t0->mVelocity.y = t2;
    const f32 t3 = MtVector3::Zero.z;
    t0->mVelocity.z = t3;
    float t4 = -10.0f;
    const f32 t5 = MtVector3::AxisY.x;
    const f32 t6 = MtVector3::AxisY.y;
    const f32 t7 = MtVector3::AxisY.z;
    t0->mAcceleration.x = t4 * t5;
    t0->mAcceleration.y = t4 * t6;
    t0->mAcceleration.z = t4 * t7;
    t0->mVelocity = MtVector3::Zero;
    const f32 t11 = MtVector3::AxisY.x;
    const f32 t12 = MtVector3::AxisY.y;
    const f32 t13 = MtVector3::AxisY.z;
    t0->mAcceleration.x = t4 * t11;
    t0->mAcceleration.y = t4 * t12;
    t0->mAcceleration.z = t4 * t13;
    t0->mAcceleration.pad_ = 0.0f;
    uHuman* t14 = mpHuman;
    f32 t15 = t14->getComAdjustParam(96u);
    mResumeDistance = t15;
    uHuman* t16 = mpHuman;
    f32 t18 = t16->getComAdjustParam(97u);
    mStopDistance = t18;
    mIsMove = false;
}

void cHumanActHomingAutoRun::move() {
    cHumanActAutoRunBase::move();
    mpModel->mObjStatus = 0x401;
    updateTargetPos();
    if (mpHuman->isMaster()) {
        if (mpHuman->getInputPtr()) {
            cpInput::stMoveInfo& info = mpHuman->getInputPtr()->mMoveInfo;
            if (info.speed >= 0.3f) {
                cContextInterface& pInterface = mpHuman->getContextInterface();
                mTargetPos = mpHuman->getWorldPos() + info.dir * (mResumeDistance + 300.0f);
                pInterface.setTargetPos(mTargetPos);
            }
        }
    } else {
        cContextInterface& pInterface = mpHuman->getContextInterface();
        mTargetPos = pInterface.getTargetPos();
    }
    MtVector3 distance = mTargetPos - mpHuman->getWorldPos();
    if (!mIsMove) {
        f32 lengthSq = distance.lengthSq();
        if (lengthSq >= nDDOMath::Sq(mResumeDistance)) {
            mIsMove = true;
        }
    } else {
        f32 lengthSq = distance.lengthSq();
        if (lengthSq <= nDDOMath::Sq(mStopDistance)) {
            mIsMove = false;
        }
    }
    if (mIsMove) {
        checkMotion();
        f32 speed = 0.0f;
        checkMoveSpeed(speed);
        mpHuman->setFinalDir(distance.normalize(), mpHuman->getComAdjustParam(99));
        mpHuman->setVelocity(mpModel->getQuat().getDirection().normalizeFast() * speed);
    } else {
        setWaitMotion();
        mpHuman->setVelocity(MtVector3::Zero);
    }
    if (mpHuman->isMaster()) {
        if (!mpHuman->mAutoRunInfo.mIsActive) {
            endAction();
        }
    } else if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        endAction();
    }
}

MtObject* cHumanActDash::MyDTI::newInstance() const {
    return new (16u) cHumanActDash;
}

__attribute__((weak)) void cHumanActDash::init() {
    DDON_STUB("cHumanActDash::init")
    /* stub */
}

void cHumanActDash::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 0x401;
    if (mpHuman->checkSetErosionTouch() && mpHuman->isPawn()) {
        mpHuman->setTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
    }
    if (mpHuman->isMaster()) {
        cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
        if (pPlInfo) {
            if (pPlInfo->isStaminaEmpty()) {
                mpModel->getActionRequestPtr()->setEndAction(nHuman::ACT_STAMINA_OUT_WALK);
                endAction();
                return;
            }
            if (mpHuman->isTiring()) {
                if (mRno0 == 0 || mRno0 == 2) {
                    mRno0 = 1;
                }
            } else if (mRno0 == 3) {
                mRno0 = 0;
            }
        }
    }
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 2;
            mpModel->setDDOMotion(nHuman::MOT_DASH_LOOP, false, 1, 10.0f, 0.0f, mMotSpeedMagnification);
            mpHuman->setDefaultRotateSpeed(mpHuman->getComAdjustParam(2));
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 3;
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            f32 frame = 0.0f;
            if (pMot->getMotionNo() != 0xffff) {
                frame = pMot->getFrame();
            }
            mpModel->setDDOMotion(nHuman::MOT_DASH_STAMINA_LOW, false, 1, 15.0f, frame, mMotSpeedMagnification);
            mpHuman->setDefaultRotateSpeed(mpHuman->getComAdjustParam(2));
        }
        break;
    case 2:
        if (mpHuman->isMaster() && mpHuman->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
            MtVector3 p1(mpHuman->getInputPtr()->mMoveInfo.dir);
            MtVector3 p2(-mpModel->getWorldMatrix(-1).m[2].normalize());
            f32 rad = nDDOMath::calcAngle(p1, p2);
            if (rad < 3.14159274f - needRad) {
                mpHuman->setDashTurnDir(p1);
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_DASH_STOP);
                mpHuman->setDefaultRotateSpeed(0.0f);
                endAction();
            }
        }
        break;
    }
    f32 speed = mpHuman->getComAdjustParam(5);
    if (sArea::getInstance() && !static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        speed = mpHuman->getComAdjustParam(121);
    } else if (mpHuman->isSafeZone()) {
        speed = mpHuman->getComAdjustParam(121);
    }
    if ((mRno0 == 1 || mRno0 >= 3) && mpHuman->getMotion(MOT_BASE)->getMotionNo() == nHuman::MOT_DASH_STAMINA_LOW) {
        speed = mpHuman->getComAdjustParam(51);
    }
    mpModel->mVelocity = mpModel->mQuat.getDirection().normalizeFast() * speed;
    updateFinalQuatAndVelocity(speed, UPDATE_VELOCITY_NONE);
}

void cHumanActDash::final() {
    f32 speed = mpHuman->getComAdjustParam(5);
    mpModel->mVelocity = mpModel->mQuat.getDirection().normalizeFast() * speed;
    updateFinalQuatAndVelocity(speed, UPDATE_VELOCITY_NONE);
    cHumanActBase::final();
    mpHuman->setIsDispErosionIcon(false);
    mpHuman->setLimitedActInfo(3, false);
    mpHuman->setLimitedActInfo(4, false);
}

MtObject* cHumanActDashStop::MyDTI::newInstance() const {
    return new (16u) cHumanActDashStop;
}

void cHumanActDashStop::init() {
    cHumanActBase::init();
    mRno0 = 0;
    mpModel->mVelocity = MtVector3::AxisY * -10.0f;
    mpModel->mAcceleration = MtVector3::Zero;
    mpModel->setDDOMotion(nHuman::MOT_DASH_STOP, true, 0, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getForwardLeg()) {
        mdir = true;
        mpHuman->setMotion(nHuman::MOT_DASH_STOP, 10.0f, 0.0f, 1.0f, 0);
    } else {
        mdir = false;
        mpHuman->setMotion(nHuman::MOT_DASH_STOP_LEFT, 10.0f, 0.0f, 1.0f, 0);
    }
    mNeedRad = mpHuman->getComAdjustParam(76) * 3.14159274f / 180.0f;
    mIsCanDash = true;
    mpHuman->setIsAgainDash(true);
}

void cHumanActDashStop::move() {
    mpHuman->setIsCanDash(mIsCanDash);
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->getInputPtr()->mMoveInfo.type == cpInput::MV_NONE) {
            mpHuman->setIsAgainDash(false);
            mIsCanDash = false;
        }
        f32 nowFrame = mpModel->getMotion(MOT_BASE)->getFrame();
        if (mRno0 == 0 && nowFrame >= 1.0f && nowFrame <= 5.0f) {
            if (mpHuman->getInputPtr()->mMoveInfo.type == cpInput::MV_NONE) {
                return;
            } else {
                MtVector3 p1(mpHuman->getInputPtr()->mMoveInfo.dir);
                MtVector3 p2(-mpModel->getWorldMatrix(-1).m[2].normalize());
                f32 rad = nDDOMath::calcAngle(p1, p2);
                if (rad < mNeedRad) {
                    mpHuman->setDashTurnDir(p1);
                    mRno0++;
                }
            }
        }
        if (mRno0 == 1 && nowFrame >= 6.0f) {
            if (mdir) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_DASH_TURN_LEFT);
            } else {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_DASH_TURN_RIGHT);
            }
            mpHuman->setIsAgainDash(true);
            mIsCanDash = true;
            mpHuman->getActionRequestPtr()->reqEndAction();
        }
        if (mpHuman->getMotion(MOT_BASE)->getSequence(nHuman::SEQ_PAGE_SEQ_CNT) & (1 << nHuman::SEQ_SEQ_CNT0)) {
            mRno0 = 0;
        }
    }
}

void cHumanActDashStop::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActDashTurn::MyDTI::newInstance() const {
    return new (16u) cHumanActDashTurn;
}

void cHumanActDashTurn::preInit() {
}

void cHumanActDashTurn::init() {
    cHumanActBase::init();
    const u16 COUNT_FRAME = 9;
    mTargetAngle = 0.0f;
    mFrameCount = 0.0f;
    mNowSpeed = 0.0f;
    mNowAngle = 0.0f;
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        endAction();
        return;
    }
    mFirstVector = mpModel->getWorldMatrix(-1).m[2].normalize();
    mpHuman->setIsAgainDash(true);
    mpHuman->setDefaultRotateSpeed(0.0f);
    mpModel->setDDOMotion(mpParam->getUParam1(), false, 1, COUNT_FRAME, 0.0f, 1.0f);
    mIsStartTurn = false;
    if (mpHuman->isMaster() && mpHuman->getInputPtr()->mMoveInfo.type != 0) {
        mTargetAngle = nDDOMath::calcXZAngle(MtVector3(mpModel->getWorldMatrix(-1).m[2].normalize()), mpHuman->getInputPtr()->mMoveInfo.dir);
        f32 myAngle = mpHuman->getAngle().y;
        f32 tempAngele, tempAngle2;
        f32 tRight = MtMath::absf(mTargetAngle) + MtMath::absf(myAngle);
        f32 tLeft = 6.2831855f - tRight;
        if (mTargetAngle > 0.0f && myAngle > 0.0f) {
            tempAngele = mTargetAngle - myAngle;
            tempAngle2 = 6.2831855f - MtMath::absf(tempAngele);
            if (tempAngele < 0.0f) {
                tRight = tempAngele;
                tLeft = tempAngle2;
            } else {
                tRight = tempAngle2;
                tLeft = tempAngele;
            }
        }
        if (mTargetAngle <= 0.0f && myAngle <= 0.0f) {
            tempAngele = mTargetAngle - myAngle;
            tempAngle2 = 6.2831855f - MtMath::absf(tempAngele);
            if (tempAngele < 0.0f) {
                tRight = tempAngele;
                tLeft = tempAngle2;
            } else {
                tRight = tempAngle2;
                tLeft = tempAngele;
            }
        }
        if (mTargetAngle > 0.0f && myAngle <= 0.0f) {
            tLeft = mTargetAngle - myAngle;
            tRight = 6.2831855f - MtMath::absf(tLeft);
        }
        if (mTargetAngle <= 0.0f && myAngle > 0.0f) {
            tRight = mTargetAngle - myAngle;
            tLeft = 6.2831855f - MtMath::absf(tRight);
        }
        if (mpParam->getUParam1() == nHuman::MOT_DASH_TURN_LEFT) {
            mMoveAngle = MtMath::absf(tLeft) / COUNT_FRAME;
        } else {
            mMoveAngle = MtMath::absf(tRight) / COUNT_FRAME;
        }
    } else {
        mMoveAngle = 3.1415927f / COUNT_FRAME;
    }
    mIsCanDash = true;
}

__attribute__((weak)) void cHumanActDashTurn::move() {
    DDON_STUB("cHumanActDashTurn::move")
    /* stub */
}

void cHumanActDashTurn::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActMotionPlay::MyDTI::newInstance() const {
    return new (16u) cHumanActMotionPlay;
}

void cHumanActMotionPlay::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    u32 MotNo = mpModel->getActMgrPtr()->getActParam()->getParam0();
    if (MotNo == 0) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, MotNo, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActMotionPlay::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

MtObject* cHumanActJump::MyDTI::newInstance() const {
    return new (16u) cHumanActJump;
}

void cHumanActJump::init() {
    cHumanActBase::init();
    mIsVerticalJump = false;
    mBeginMotNo = nHuman::MOT_JUMP_BEGIN_FORWARD;
    mLoopMotNo = nHuman::MOT_JUMP_LOOP_FORWARD;
    changeJobCommonMotion(reinterpret_cast<u32&>(mBeginMotNo));
    changeJobCommonMotion(reinterpret_cast<u32&>(mLoopMotNo));
    mpHuman->setPawnEscapeInvincible();
}

void cHumanActJump::move() {
    cHumanActBase::move();
    mpHuman->onLandActJudge();
    switch (mRno0) {
    case 0:
        mRno0++;
        mpModel->setDDOMotion(mBeginMotNo, false, uModel::Motion::A_NULL_TRANS_OFF, 0.0f, 0.0f, 1.0f);
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            mpModel->mObjStatus |= 2;
            mpHuman->setDDOMotion(mLoopMotNo, false, uModel::Motion::A_NULL_TRANS_OFF, 0.0f, 0.0f, 1.0f);
            u32 jumpIndex = nHuman::JPRM_JUMP;
            if (mpHuman->isAwakeningActive(nDDOModel::AWAKE_TYPE_JUMP)) {
                jumpIndex = nHuman::JPRM_JUMP_AWAKENING;
            }
            if (mIsVerticalJump) {
                mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_CMN, jumpIndex);
            } else {
                mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_CMN, jumpIndex, false);
            }
            mRno0++;
        } else {
            mpModel->mObjStatus |= 1;
        }
        break;
    case 2:
        mpModel->mObjStatus |= 2;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        break;
    }
}

void cHumanActJump::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActVerticalJump::MyDTI::newInstance() const {
    return new (16u) cHumanActVerticalJump;
}

void cHumanActVerticalJump::init() {
    cHumanActJump::init();
    mIsVerticalJump = true;
    mBeginMotNo = nHuman::MOT_JUMP_BEGIN_VERTICAL;
    mLoopMotNo = nHuman::MOT_JUMP_LOOP_VERTICAL;
    changeJobCommonMotion(reinterpret_cast<u32&>(mBeginMotNo));
    changeJobCommonMotion(reinterpret_cast<u32&>(mLoopMotNo));
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_VERTICAL_LAND);
    }
}

MtObject* cHumanActCommonLand::MyDTI::newInstance() const {
    return new (16u) cHumanActCommonLand;
}

void cHumanActCommonLand::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNoOld() == 25) {
            mIsCanDash = mpHuman->isCanDash();
        } else {
            mIsCanDash = false;
        }
    }
    mpHuman->mIsAgainDash = false;
}

void cHumanActCommonLand::move() {
    mpHuman->setIsCanDash(mIsCanDash);
    cHumanActBase::move();
    mpModel->mObjStatus = 1;
    bool isHigh = false;
    switch (mRno0) {
    case 0: {
        u32 motNo = nHuman::MOT_JUMP_END_FORWARD;
        f32 height = -1000.0f;
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo() && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0122, level, param, 0)) {
            height = -1000.0f - param;
        }
        if (mpModel->getActMgrPtr() && mpModel->getActMgrPtr()->getActParam()) {
            motNo = mpModel->getActMgrPtr()->getActParam()->getParam0();
        }
        if (mpHuman->mpAltitudeFallCtrl->getLastFallDistance() <= height) {
            isHigh = true;
            motNo = nHuman::MOT_CATAPULT_JUMP_END;
        } else {
            changeJobCommonMotion(motNo);
        }
        if (mpActMgr->getActionNo() == nHuman::ACT_VERTICAL_LAND && !isHigh) {
            mpModel->setDDOMotion(motNo, false, 1, 0.0f, 0.0f, 1.0f);
        } else if (isHigh) {
            mpModel->setDDOMotion(motNo, false, 0, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(motNo, false, 0, 0.0f, 0.0f, 1.0f);
        }
        ++mRno0;
    }
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            ++mRno0;
            setEndActNoSendOcdBadStatus();
        }
        break;
    }
    if (mpHuman->isMaster() && mpHuman->getInputPtr()->mMoveInfo.type == cpInput::MV_NONE) {
        mIsCanDash = false;
    }
}

void cHumanActCommonLand::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActDashJump::MyDTI::newInstance() const {
    return new (16u) cHumanActDashJump;
}

void cHumanActDashJump::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->mLandAction = mpParam->getUParam2();
    }
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNo() == 19) {
            this->cAction::mRno0 = 2;
        }
    }
    mIsCanDash = true;
    mNeutralCount = 0;
    mpHuman->mStaminaCtrl.setJumpSTRecoverSlow();
    mpHuman->setPawnEscapeInvincible();
}

void cHumanActDashJump::move() {
    mpHuman->setIsCanDash(mIsCanDash);
    cHumanActBase::move();
    mpHuman->mObjStatus = 2;
    switch (mRno0) {
    case 0:
        ++mRno0;
        mpHuman->setDDOMotion(mpParam->getUParam0(), false, 0, 5.0f, 0.0f, 1.0f);
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 3;
            mpHuman->setIsAgainDash(true);
            mJumpParamCtrl.initialize(mpHuman, 0, 1, true);
            mpHuman->setDDOMotion(mpParam->getUParam1(), false, 1, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 2:
        mpHuman->setIsAgainDash(true);
        mpHuman->setDDOMotion(mpParam->getUParam1(), false, 1, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initialize(mpHuman, 0, 12, true);
        ++mRno0;
        break;
    case 3: {
        f32 frame = mpModel->getMotion(MOT_BASE)->getFrame();
        if (mpHuman->getActMgrPtr() != nullptr && mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_DASH_JUMP_CLIFF) {
            if (5.0f >= frame) {
                mpHuman->getActionRequestPtr()->setLandAction(-1);
            } else {
                mpHuman->getActionRequestPtr()->setLandAction(mpParam->getUParam2());
            }
        }
        if (frame > 16.0f) {
            if (mpModel != nullptr && mpModel->getCtrl() != nullptr) {
                mpModel->getCtrl()->setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_NORMAL);
            }
            ++mRno0;
        }
    }
    case 4:
        if (mpHuman->isAgainDash() && mpHuman->getInputPtr()->mMoveInfo.type == cpInput::MV_NONE) {
            mpHuman->setIsAgainDash(false);
            mIsCanDash = false;
            mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_DASH_STOP);
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        break;
    }
    if (mpHuman->getInputPtr()->mMoveInfo.type == cpInput::MV_NONE) {
        ++mNeutralCount;
    }
}

void cHumanActDashJump::final() {
    if (mNeutralCount <= 4) {
        mIsCanDash = true;
        this->cAction::final();
        uHuman* t0 = mpHuman;
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        mpHuman->mActionWorkFlag = false;
    } else {
        this->cAction::final();
        uHuman* t0 = mpHuman;
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        mpHuman->mActionWorkFlag = false;
    }
    mpHuman->mIsCanDash = mIsCanDash;
}

MtObject* cHumanActDashLand::MyDTI::newInstance() const {
    return new (16u) cHumanActDashLand;
}

void cHumanActDashLand::init() {
    cHumanActBase::init();
    mpModel->mVelocity = MtVector3::AxisY * -10.0f;
    mpModel->mAcceleration = MtVector3::Zero;
    mpHuman->setLimitedActInfo(3, true);
    mpHuman->setLimitedActInfo(4, true);
    mIsCanDash = mpHuman->isCanNowDash();
    mIsGoTurn = true;
    if (mIsCanDash) {
        mNeutralCount = 0;
    } else {
        mNeutralCount = 5;
    }
    mpHuman->setDefaultRotateSpeed(mpHuman->getComAdjustParam(2));
}

void cHumanActDashLand::move() {
    const f32 MAX_RAD = 0.1f;
    mpHuman->setIsCanDash(mIsCanDash);
    cHumanActBase::move();
    mpModel->mObjStatus = 1;
    switch (mRno0) {
    case 0: {
        mRno0++;
        f32 height = -mpHuman->getComAdjustParam(34);
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo() && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0122, level, param, 0)) {
            height -= param;
        }
        if (mpHuman->mpAltitudeFallCtrl->getLastFallDistance() > height) {
            mpModel->setDDOMotion(nHuman::MOT_DASH_JUMP_LAND_LOW, false, 0, 3.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(nHuman::MOT_DASH_JUMP_LAND, false, 0, 3.0f, 0.0f, 1.0f);
        }
    }
    case 1: {
        if (mpHuman->getInputPtr()->mMoveInfo.type == cpInput::MV_NONE) {
            mpHuman->setIsAgainDash(false);
            mIsCanDash = false;
            mNeutralCount++;
        } else if (mpHuman->getMotion(MOT_BASE)->getMotionNo() == nHuman::MOT_DASH_JUMP_LAND_LOW && nHumanActUtility::cheakSequence(*mpHuman, 16, 1, MOT_BASE)) {
            MtVector3 p1 = mpHuman->getInputPtr()->mMoveInfo.dir;
            MtVector3 p2 = mpModel->getWorldMatrix(-1).m[2].normalize();
            MtVector3 p3 = p2 * -1.0f;
            f32 rad = nDDOMath::calcAngle(p1, p3);
            f32 Dir = (p2.z - p3.z) * p1.x + (p3.z - p1.z) * p2.x + (p1.z - p2.z) * p3.x;
            if (rad > 3.1f) {
                rad = 0.0f;
            } else if (rad > MAX_RAD) {
                rad = MAX_RAD;
            } else if (rad < MAX_RAD) {
                rad = 0.0f;
            }
            if (Dir < 0.0f) {
                mpHuman->setFinalAngleY(mpHuman->getAngle().y - rad, -1.0f);
            } else if (Dir > 0.0f) {
                mpHuman->setFinalAngleY(mpHuman->getAngle().y + rad, -1.0f);
            }
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            if (mpHuman->getInputPtr()->mMoveInfo.type == cpInput::MV_NONE) {
                mpHuman->setIsAgainDash(false);
                mIsCanDash = false;
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_DASH_STOP);
                mpHuman->getActionRequestPtr()->reqEndAction();
            }
            endAction();
        }
        f32 nowFrame = mpModel->getMotion(MOT_BASE)->getFrame();
        if (mNeutralCount <= 4 && nowFrame > 9.0f && mIsGoTurn && mpHuman->getMotion(MOT_BASE)->getMotionNo() == nHuman::MOT_DASH_JUMP_LAND_LOW) {
            if (mpHuman->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
                f32 NeedRad = mpHuman->getComAdjustParam(76) * 3.14159274f / 180.0f;
                MtVector3 p1 = mpHuman->getInputPtr()->mMoveInfo.dir;
                MtVector3 p2 = -mpModel->getWorldMatrix(-1).m[2].normalize();
                f32 rad = nDDOMath::calcAngle(p1, p2);
                if (rad < NeedRad) {
                    mpHuman->setDashTurnDir(p1);
                    mpHuman->setIsAgainDash(true);
                    mIsCanDash = true;
                    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_DASH_STOP);
                    mpHuman->getActionRequestPtr()->reqEndAction();
                }
            }
            mIsGoTurn = false;
        }
        break;
    }
    }
}

void cHumanActDashLand::final() {
    cHumanActBase::final();
    mpHuman->setLimitedActInfo(nHuman::ACT_WALK, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_RUN, false);
}

MtObject* cHumanActCatapultJump::MyDTI::newInstance() const {
    return new (16u) cHumanActCatapultJump;
}

__attribute__((weak)) void cHumanActCatapultJump::init() {
    DDON_STUB("cHumanActCatapultJump::init")
    /* stub */
}

__attribute__((weak)) void cHumanActCatapultJump::move() {
    DDON_STUB("cHumanActCatapultJump::move")
    /* stub */
}

void cHumanActCatapultJump::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
    if (!mIsCollActive) {
        return;
    }
    mpHuman->getObjCollisionPtr()->killNode(15u, 8u);
}

MtObject* cHumanActDead::MyDTI::newInstance() const {
    return new (16u) cHumanActDead;
}

void cHumanActDead::init() {
    cHumanActBase::init();
    mpModel->setVelocity(MtVector3::Zero);
    mpModel->setAcceleration(MtVector3::AxisY * -10.0f);
    mTimer = 0.0f;
    mDrawMode = mpHuman->getDrawMode();
    if (mpActMgr->getActionNo() == nHuman::ACT_INSTANT_DEAD) {
        mpHuman->requestVanishEffect(false);
        if (!mpHuman->isMaster()) {
            mpHuman->requestVanishEffect(true);
        }
        mpHuman->setDrawMode(0);
        if (mpHuman->isMaster()) {
            mpHuman->onFixSafePos();
        }
    }
    if (mpParam->getParam0()) {
        mpModel->setDDOMotion(291, true, 0, -1.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(265, true, 0, -1.0f, 0.0f, 1.0f);
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_04) {
        mpHuman->mpJob04->killAllCircle();
    }
    mpHuman->getActionRequestPtr()->setFallAction(nHuman::ACT_DOWN_FALL);
    if (mpHuman->isHumanEnemy() && mpHuman->isBloodEnemy()) {
        uHumanEnemy* pHmEm = static_cast<uHumanEnemy*>(mpHuman);
        if (!pHmEm->mIsBloodOrbEff) {
            pHmEm->setIsBloodOrbEff(true);
            uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
            if (pPl && pPl->isEnable()) {
                MtVector3 pos = mpHuman->getWorldPos();
                pos.y += 80.0f;
                pPl->setShellBloodOrb(pos);
            }
        }
    }
}

void cHumanActDead::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (mpModel->getMotion(MOT_BASE)->getFrame() >= 60.0f) {
        mpModel->mObjStatus |= 0x40;
    }
    if (mpHuman->isMyPlayer()) {
        aStage* pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2));
        if (pStage != nullptr) {
            pStage->mPlDeadFlow.setReviveMenuWait();
        }
    }
    if (mRno0 == 0 && mpActMgr->getActionNo() == nHuman::ACT_INSTANT_DEAD) {
        if (mTimer >= uHuman::mWarpDrawStartFrame) {
            mRno0 = 1;
            mpHuman->setDrawMode(mDrawMode);
            mpHuman->requestOutline(sEffectExt::OUTLINE_ST_DOWN);
        }
        mTimer += mpHuman->getDeltaTime();
    }
    if (isActionMotionEnd(MOT_BASE)) {
        mRno0++;
        mpHuman->setEndDieAction();
        endAction();
    }
}

void cHumanActDead::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mDrawMode = mDrawMode;
}

MtObject* cHumanActFall::MyDTI::newInstance() const {
    return new (16u) cHumanActFall;
}

void cHumanActFall::init() {
    f32 fallSpeed = mpModel->mVelocity.y;
    cHumanActBase::init();
    mJumpParamCtrl.initializeG(mpHuman, nHuman::JPTB_BANK_CMN, nHuman::JPRM_NORMAL_FALL);
    f32 SpdMax;
    if (mpHuman->isObjStatusOld(2)) {
        SpdMax = mpHuman->getComAdjustParam(91);
    } else {
        SpdMax = mpHuman->getComAdjustParam(37);
    }
    MtVector3 Velocity = mpHuman->mMoveVelocity;
    Velocity.y = 0.0f;
    if (Velocity.length() > SpdMax) {
        Velocity.setLength(SpdMax);
    }
    Velocity.y = fallSpeed;
    mpHuman->mVelocity = Velocity;
    u32 motNo = nHuman::MOT_FALL;
    changeJobCommonMotion(motNo);
    mpModel->setDDOMotion(motNo, true, 0, 15.0f, 0.0f, 1.0f);
    if (mpHuman->getActMgrPtr() != nullptr) {
        switch (mpHuman->getActMgrPtr()->getActionNoOld()) {
        case nHuman::ACT_DASH:
        case nHuman::ACT_DASH_LAND:
            mIsCanDash = true;
            break;
        default:
            mIsCanDash = false;
            break;
        }
    }
}

void cHumanActFall::move() {
    bool isNoPad = false;
    mpModel->mObjStatus = 2;
    mpHuman->mIsCanDash = mIsCanDash;
    cHumanActBase::move();
    mpHuman->onLandActJudge();
    mJumpParamCtrl.updateParam(mpHuman);
    if (mpHuman->getOcdCtrlPtr()->isOcdActive(4108) || mpHuman->getOcdCtrlPtr()->isOcdActive(4100) || mpHuman->getOcdCtrlPtr()->isOcdActive(4106) || mpHuman->getOcdCtrlPtr()->isOcdActive(4107)) {
        isNoPad = true;
    }
    if (!isNoPad) {
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
}

void cHumanActFall::final() {
    mpHuman->mIsCanDash = mIsCanDash;
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActFallDown::MyDTI::newInstance() const {
    return new (16u) cHumanActFallDown;
}

void cHumanActFallDown::init() {
    this->cHumanActBase::init();
    mJumpParamCtrl.initializeG(mpHuman, 0u, 2u);
    mpModel->setDDOMotion(MOT_BASE, 140u, true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mLandAction = 183;
    if (!mpHuman->isDead()) {
        mpHuman->getObjCollisionPtr()->createNodeFromIndex(0u, 31, false, 0xFFFFFFFFu);
        mpHuman->getObjCollisionPtr()->createNodeFromIndex(0u, 32, false, 0xFFFFFFFFu);
    }
}

void cHumanActFallDown::move() {
    mpModel->mObjStatus |= 2;
    cHumanActBase::move();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cHumanActFallDown::final() {
    cHumanActBase::final();
    if (!mpHuman->isDead()) {
        mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_COMMON, 31);
        mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_COMMON, 32);
    }
}

MtObject* cHumanActCatchBase::MyDTI::newInstance() const {
    return new (16u) cHumanActCatchBase;
}

void cHumanActCatchBase::init() {
    this->cHumanActBase::init();
    setFallAction(25u);
}

void cHumanActCatchBase::move() {
    cHumanActBase::move();
}

void cHumanActCatchBase::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActCaughtBase::MyDTI::newInstance() const {
    return new (16u) cHumanActCaughtBase;
}

void cHumanActCaughtBase::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    t0->mVelocity = MtVector3::Zero;
    t0->mAcceleration = MtVector3::Zero;
}

void cHumanActCaughtBase::move() {
    cHumanActBase::move();
}

void cHumanActCaughtBase::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActClutched::MyDTI::newInstance() const {
    return new (16u) cHumanActClutched;
}

void cHumanActClutched::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 256u, false, 1u, -1.0f, 0.0f, 1.0f);
}

void cHumanActClutched::move() {
    cHumanActBase::move();
}

MtObject* cHumanActGraspedLoop::MyDTI::newInstance() const {
    return new (16u) cHumanActGraspedLoop;
}

void cHumanActGraspedLoop::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 304u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActGraspedLoop::move() {
    mpModel->mObjStatus |= 2;
    cHumanActBase::move();
    if (mpModel->isMaster()) {
        if (mpModel->getCatchCtrlPtr() != nullptr && mpModel->isMyPlayer()) {
            if (mpModel->getCatchCtrlPtr()->mCatchType == 7) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(73, mpModel, false);
            }
        }
    }
}

MtObject* cHumanActBowAttackBase::MyDTI::newInstance() const {
    return new (16u) cHumanActBowAttackBase;
}

MtObject* cHumanActBowAttackWait::MyDTI::newInstance() const {
    return new (16u) cHumanActBowAttackWait;
}

void cHumanActBowAttackWait::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActBowAttackWait::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    if (mRno == 0 && isActionMotionEnd(MOT_BASE)) {
        mRno++;
    }
    uDDOModel* p_model = mpModel;
    if (p_model != nullptr) {
        cpActionSelect* p_act_sel = p_model->getActionSelectPtr();
        if (p_act_sel != nullptr) {
            p_model->setFinalAngleY(p_act_sel->getAngleY(), -1.0f);
        }
    }
}

MtObject* cHumanActBowAttackMove::MyDTI::newInstance() const {
    return new (16u) cHumanActBowAttackMove;
}

void cHumanActBowAttackMove::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 11u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActBowAttackMove::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno++;
        }
        break;
    }
    updateFinalQuatAndVelocity(5.0f, UPDATE_VELOCITY_UPDATE);
}

MtObject* cHumanActBowAttackEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActBowAttackEnd;
}

void cHumanActBowAttackEnd::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 127u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActBowAttackEnd::move() {
    cHumanActBase::move();
    endAction();
}

MtObject* cHumanActInjuredStart::MyDTI::newInstance() const {
    return new (16u) cHumanActInjuredStart;
}

void cHumanActInjuredStart::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 287u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mFallAction = 26;
}

void cHumanActInjuredStart::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 65;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            mpHuman->getActionRequestPtr()->mEndAction = 107;
            endAction();
        }
    }
}

MtObject* cHumanActInjuredLoop::MyDTI::newInstance() const {
    return new (16u) cHumanActInjuredLoop;
}

void cHumanActInjuredLoop::init() {
    this->cHumanActBase::init();
    if (mpModel->mTouchType == nDDOModel::TOUCH_RESCUE_ADD) {
        if (!mpHuman->uDDOModel::mIsNpc) {
            mpModel->mTouchType = nDDOModel::TOUCH_RESCUE;
        }
    }
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 287u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mFallAction = 26;
    if ((mpHuman->uDDOModel::mUnitId & 72u) == 0) {
        return;
    }
    mpHuman->setDeadEffect();
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
}

void cHumanActInjuredLoop::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 65;
    if (mRno0 == 0) {
        if (mpHuman->isMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 288, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
    }
    if ((mpHuman->uDDOModel::mUnitId & 72) != 0) {
        mpHuman->updateDeadEffectPos();
    }
}

void cHumanActInjuredLoop::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActInjuredLoopNext::MyDTI::newInstance() const {
    return new (16u) cHumanActInjuredLoopNext;
}

void cHumanActInjuredLoopNext::init() {
    this->cHumanActBase::init();
    if (!mpHuman->uDDOModel::mIsNpc) {
        mpModel->mTouchType = nDDOModel::TOUCH_RESCUE_ADD;
    }
    mpModel->setDDOMotion(MOT_BASE, 288u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mFallAction = 26;
}

void cHumanActInjuredLoopNext::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 65;
}

MtObject* cHumanActInjuredRecover::MyDTI::newInstance() const {
    return new (16u) cHumanActInjuredRecover;
}

void cHumanActInjuredRecover::preInit() {
    this->cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->mIsHuman) {
        return;
    }
    static_cast<uHuman*>(mpModel)->endDeadEffect();
}

void cHumanActInjuredRecover::init() {
    cHumanActBase::init();
    mpModel->mVelocity = MtVector3::Zero;
    if (mpParam->getParam0() == 0) {
        mpModel->setDDOMotion(289, true, 1, -1.0f, 0.0f, 1.0f);
        if (mpHuman->getActMgrPtr()->getActionNoOld() == 111) {
            sEffectExt::EfcParam param;
            param.setParent(mpHuman, -1);
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 6, 4, param, mpHuman);
            mpHuman->requestOutline(sEffectExt::OUTLINE_REVIVE_KAISUKEN);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(0), 253, mpHuman, mpHuman->getWorldPos());
        }
    } else {
        mTimer = 20.0f;
        sEffectExt::EfcParam param;
        param.setParent(mpHuman, -1);
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 6, 3, param, mpHuman);
        mpHuman->requestOutline(sEffectExt::OUTLINE_REVIVE_KODOU);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(0), 253, mpHuman, mpHuman->getWorldPos());
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(0), 255, mpHuman, mpHuman->getWorldPos());
        mpHuman->setDrawingSword(false);
    }
    mIsOnce = false;
    mShlTimer = 0.0f;
}

void cHumanActInjuredRecover::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 1;
    if (mpParam->getParam0() == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            endAction();
        }
        return;
    }
    mShlTimer -= mpHuman->getDeltaTime();
    if (mShlTimer <= 0.0f && !mIsOnce) {
        mIsOnce = true;
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mPos = mpHuman->getWorldPos();
        info.mShotGroup = 12;
        info.mShotIndex = 0;
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_COMMON_SHL);
        mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    }
    switch (mRno0) {
    case 0:
        if (mTimer <= 0.0f) {
            mTimer = 0.0f;
            mpModel->setDDOMotion(1650, true, 0, 0.0f, 0.0f, 0.0f);
            mRno0 = 1;
        }
        mTimer -= mpHuman->getDeltaTime();
        break;
    case 1:
        if (mTimer >= 30.0f) {
            mpModel->setMotionSpeed(MOT_BASE, 1.0f);
        }
        mTimer += mpHuman->getDeltaTime();
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            endAction();
        }
        break;
    }
}

void cHumanActInjuredRecover::final() {
    cHumanActBase::final();
    if (!mpHuman->isHumanEnemy()) {
        mpHuman->setInvincibleTime(mpHuman->getComAdjustParam(104));
    }
    if (mpHuman->isMaster()) {
        mpHuman->offFixSafePos();
    }
}

MtObject* cHumanActLost::MyDTI::newInstance() const {
    return new (16u) cHumanActLost;
}

void cHumanActLost::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mIsNeedChangeMotion = false;
    if (mpModel->mMotion[0].mMotionNo == 265) {
        if (mpModel->mMotion[0].getFrame() > 120.0f) {
            mpModel->setDDOMotion(MOT_BASE, 290u, true, 1u, -1.0f, 0.0f, 1.0f);
        } else {
            mIsNeedChangeMotion = true;
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 290u, false, 0u, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getActionRequestPtr()->mFallAction = 26;
}

void cHumanActLost::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    mpModel->mObjStatus |= 0x200;
    if (mpHuman->mIsPlayer || mpHuman->mIsPawn) {
        u32 motNo = mpModel->getMotion(MOT_BASE)->getMotionNo();
        if (motNo == nHuman::MOT_INJURED_DEATH) {
            if (mpHuman->mpDeadEffect == nullptr) {
                mpHuman->setDeadEffect();
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600, mpModel, mpModel, -1);
            }
        } else {
            if (mpHuman->isMyPlayer()) {
                static_cast<aStage*>(sArea::getInstance()->getArea(2))->mPlDeadFlow.setReviveMenuWait();
            }
        }
        mpHuman->updateDeadEffectPos();
    }
    if (mIsNeedChangeMotion) {
        if (isActionMotionEnd(MOT_BASE)) {
            mpModel->setDDOMotion(nHuman::MOT_INJURED_DEATH, false, uModel::Motion::A_NULL_TRANS_OFF, -1.0f, 0.0f, 1.0f);
            mIsNeedChangeMotion = false;
        }
    }
}

void cHumanActLost::final() {
    cHumanActBase::final();
    mpHuman->endDeadEffect();
}

MtObject* cHumanActRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActRescue;
}

void cHumanActRescue::init() {
    cHumanActBase::init();
    mpModel->mVelocity = MtVector3::Zero;
    if (mpParam->getParam0() == 0) {
        u32 motno = 127;
        uDDOModel* pTgt = mpHuman->getTarget();
        if (pTgt) {
            MtVector3 tdir = pTgt->getQuat().getDirection();
            MtVector3 tdir2 = (pTgt->getPos() - mpHuman->getPos()).normalize();
            if (nHumanActUtility::judgeDirLorR(tdir, tdir2)) {
                mIsRight = true;
                motno = 131;
            } else {
                mIsRight = false;
            }
        }
        mpModel->setDDOMotion(motno, true, 1, -1.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(129, true, 1, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->setIsRescuing(true);
    mpHuman->getActionRequestPtr()->setFallAction(-1);
    uDDOModel* pTgt = mpHuman->getTarget();
    if (pTgt && mpHuman->isMaster() && pTgt->isMaster()) {
        pTgt->callbackRescue(mpHuman->getUnitParam(), 2);
    }
    mMsgSendInterval = 0.0f;
}

void cHumanActRescue::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 1;
    mpModel->mVelocity = MtVector3::Zero;
    switch (mRno0) {
    case 0: {
        uDDOModel* pTgt = mpHuman->getTarget();
        if (pTgt == nullptr) {
            mRno0++;
            break;
        }
        f32 ofset = mpHuman->getComAdjustParam(64);
        MtVector3 mypos = mpHuman->getPos();
        MtVector3 targetpos(pTgt->getPos());
        MtVector3 MovePos;
        MtVector3 vec = mypos - targetpos;
        vec.y = 0.0f;
        if (vec.length() > 0.001f) {
            MovePos = targetpos + vec.normalize() * ofset;
        } else {
            MovePos = MtVector3::AxisX * ofset + targetpos;
        }
        bool isFall = false;
        MtLineSegment ls;
        ls.p0 = MovePos;
        ls.p1 = MovePos + MtVector3(0.0f, -100.0f, 0.0f);
        sCollision::TriangleInfo info;
        sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
        param.setCollisionTarget(1, 0x20070101, 1, true);
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param) != 0) {
            mpHuman->setPos(MovePos);
        }
        mpHuman->setFinalAimPos(mpHuman->getPos(), pTgt->getPos(), -1.0f);
    }
        mRno0++;
        break;
    case 1:
        if (checkStopRescue()) {
            mRno0++;
            break;
        }
        if (mpHuman->isMaster()) {
            checkSendMsgProc();
        }
        break;
    case 2:
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_RESCUE_END);
        }
        endAction();
        mRno0++;
        break;
    default:
        break;
    }
}

void cHumanActRescue::progRescueSucceed() {
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        {
            s32 ab_level, ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0313, ab_level, ab_param, 0)) {
                mpHuman->catchAbnormalCondition(2, ab_param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
            }
        }
        {
            s32 ab_level, ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0322, ab_level, ab_param, 0)) {
                mpHuman->catchAbnormalCondition(4, ab_param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
            }
        }
        {
            s32 ab_level, ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0376, ab_level, ab_param, 0)) {
                mpHuman->catchAbnormalCondition(3, ab_param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
            }
        }
        {
            s32 ab_level, ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0433, ab_level, ab_param, 0)) {
                mpHuman->catchAbnormalCondition(1, ab_param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
            }
        }
    }
}

void cHumanActRescue::final() {
    cHumanActBase::final();
    u32 actNo = mpActMgr->getRequestActionNo();
    if (actNo != nHuman::ACT_RESCUE && actNo != nHuman::ACT_RESCUE_ADD) {
        mpHuman->setTarget(nullptr);
    }
    mpHuman->setIsRescuing(false);
}

MtObject* cHumanActRescueEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActRescueEnd;
}

void cHumanActRescueEnd::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, static_cast<u32>(mpHuman->mMotion[0].mMotionNo + 1), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActRescueEnd::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 1;
    mpModel->mVelocity = MtVector3::Zero;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActShrinkBase::MyDTI::newInstance() const {
    return new (16u) cHumanActShrinkBase;
}

void cHumanActShrinkBase::preInit() {
    mpModel->mpRotateCtrl->mInterMode = cpRotateCtrl::INTER_MODE_GAME_DELTATIME;
}

MtObject* cHumanActShrink::MyDTI::newInstance() const {
    return new (16u) cHumanActShrink;
}

__attribute__((weak)) void cHumanActShrink::init() {
    DDON_STUB("cHumanActShrink::init")
    /* stub */
}

void cHumanActShrink::move() {
    cHumanActBase::move();
    if ((mpActMgr->getActionNo() & ~1u) == nHuman::ACT_GUARD_BREAK_STAMINA) {
        if (mSlowTimer > 0.0f) {
            mpHuman->getWorkRatePtr()->setSpeed(mpHuman->getComAdjustParam(114), cpWorkRate::STAMINA_GUARD_BREAK);
            mSlowTimer -= sMain::getInstance()->getDeltaTime();
        } else {
            mpHuman->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::STAMINA_GUARD_BREAK);
        }
    }
    if (mIsLand) {
        mpModel->mObjStatus |= 1;
    } else if (mIsAir) {
        mpModel->mObjStatus |= 2;
    } else if (mIsClimb) {
        mpModel->mObjStatus |= 0x20;
    }
    mpModel->mObjStatus |= 0x1000004;
    if (mpActMgr->getActionNo() == nHuman::ACT_DAMAGE_WIND_S || mpActMgr->getActionNo() == nHuman::ACT_DAMAGE_WIND_L) {
        mpModel->mObjStatus |= 0x200000000;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (!mIsClimb) {
        mpHuman->mVelocity = nDDOMath::accelerateXZ(mpHuman->mVelocity, mAccelXZ * mpHuman->getDeltaTime());
    } else {
        mpHuman->setPos(mpHuman->getPivotPos());
    }
}

void cHumanActShrink::final() {
    mpHuman->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::STAMINA_GUARD_BREAK);
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
    this->cAction::final();
    uHuman* t3 = mpHuman;
    if (t3 == nullptr) {
        return;
    }
    f32 t4 = t3->getComAdjustParam(1u);
    t3->setDefaultRotateSpeed(0.017453294f * t4);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActShrinkAir::MyDTI::newInstance() const {
    return new (16u) cHumanActShrinkAir;
}

void cHumanActShrinkAir::init() {
    cHumanActBase::init();
    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_FALL);
    mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_SHRINK_LANDING);
    mpModel->setDDOMotion(nHuman::MOT_BLOW_BEGIN_AIR, true, 0, 0.0f, 0.0f, 1.0f);
    nObjCollision::stDmageVecInfo Info;
    if (!static_cast<uCharacter*>(mpModel)->makeDamageVec(&Info, nObjCollision::REACTION_SHRINK, true, getShrinkType(mpActMgr->getActionNo()))) {
        Info.mSpeedXZ = 5.0f;
        Info.mGravityY = -2.0f;
        Info.mSpeedY = 5.0f;
    }
    mpModel->mVelocity = -mpModel->getFinalQuat().getDirection() * Info.mSpeedXZ;
    mpModel->mVelocity.y += Info.mSpeedY;
    mpModel->mAcceleration = -mpModel->getFinalQuat().getDirection() * Info.mAccelerateXZ;
    mpModel->mAcceleration.y += Info.mGravityY;
    MtVector3 pos = mpModel->getWorldPos();
    MtVector3 v;
    f32 rot;
    MtQuaternion q;
    q = mpModel->mpRotateCtrl->getFinalQuat();
    q.getRotationAxis(v, rot);
    if (v.y < 0.0f) {
        rot = -rot;
    }
    cContextInterface& pCon = mpHuman->getContextInterface();
    pCon.setMoveAngle(rot);
    mpHuman->getContextInterface().setNetPos(pos);
}

void cHumanActShrinkAir::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 14;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            mpModel->setDDOMotion(MOT_BASE, 266, true, 0, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cHumanActShrinkAir::final() {
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
    this->cAction::final();
    uHuman* t3 = mpHuman;
    if (t3 == nullptr) {
        return;
    }
    f32 t4 = t3->getComAdjustParam(1u);
    t3->setDefaultRotateSpeed(0.017453294f * t4);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActShrinkLanding::MyDTI::newInstance() const {
    return new (16u) cHumanActShrinkLanding;
}

void cHumanActShrinkLanding::init() {
    cHumanActBase::init();
    u32 motNo = nHuman::MOT_PASSIVE;
    switch (mpHuman->getJob()) {
    case nHuman::JOB_ID_01:
    case nHuman::JOB_ID_07:
    case nHuman::JOB_ID_10:
        changeJobCommonMotion(motNo);
        mpModel->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
        break;
    default:
        mpModel->setDDOMotion(nHuman::MOT_PASSIVE, true, 0, -1.0f, 0.0f, 1.0f);
        break;
    }
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
}

void cHumanActShrinkLanding::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActUkemi::MyDTI::newInstance() const {
    return new (16u) cHumanActUkemi;
}

void cHumanActUkemi::init() {
    this->cHumanActBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            if (((1154u >> (mpHuman->mpContextPlayerInfo->mCurrentJob_pri & 31)) & 1u) != 0) {
                bool t0 = cContextInterface::isCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(1));
                if (mpHuman->mpContextPlayerInfo != nullptr) {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 0) {
                        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 0xFF) {
                            const f32 t1 = MtVector3::Zero.x;
                            mpModel->mAcceleration.x = t1;
                            const f32 t2 = MtVector3::Zero.y;
                            mpModel->mAcceleration.y = t2;
                            const f32 t3 = MtVector3::Zero.z;
                            mpModel->mAcceleration.z = t3;
                            mpModel->mAcceleration.pad_ = 0.0f;
                            mpModel->mVelocity.x = t1;
                            mpModel->mVelocity.y = t2;
                            mpModel->mVelocity.z = t3;
                            mpModel->mVelocity.pad_ = 0.0f;
                            mpModel->setDDOMotion(MOT_BASE, !t0 ? 24u : 792u, true, 0u, -1.0f, 0.0f, 1.0f);
                        } else {
                            const f32 t1 = MtVector3::Zero.x;
                            mpModel->mAcceleration.x = t1;
                            const f32 t2 = MtVector3::Zero.y;
                            mpModel->mAcceleration.y = t2;
                            const f32 t3 = MtVector3::Zero.z;
                            mpModel->mAcceleration.z = t3;
                            mpModel->mAcceleration.pad_ = 0.0f;
                            mpModel->mVelocity.x = t1;
                            mpModel->mVelocity.y = t2;
                            mpModel->mVelocity.z = t3;
                            mpModel->mVelocity.pad_ = 0.0f;
                            mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    } else {
                        const f32 t1 = MtVector3::Zero.x;
                        mpModel->mAcceleration.x = t1;
                        const f32 t2 = MtVector3::Zero.y;
                        mpModel->mAcceleration.y = t2;
                        const f32 t3 = MtVector3::Zero.z;
                        mpModel->mAcceleration.z = t3;
                        mpModel->mAcceleration.pad_ = 0.0f;
                        mpModel->mVelocity.x = t1;
                        mpModel->mVelocity.y = t2;
                        mpModel->mVelocity.z = t3;
                        mpModel->mVelocity.pad_ = 0.0f;
                        mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                } else {
                    const f32 t1 = MtVector3::Zero.x;
                    mpModel->mAcceleration.x = t1;
                    const f32 t2 = MtVector3::Zero.y;
                    mpModel->mAcceleration.y = t2;
                    const f32 t3 = MtVector3::Zero.z;
                    mpModel->mAcceleration.z = t3;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    mpModel->mVelocity.x = t1;
                    mpModel->mVelocity.y = t2;
                    mpModel->mVelocity.z = t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
            } else {
                const f32 t4 = MtVector3::Zero.x;
                mpModel->mAcceleration.x = t4;
                const f32 t5 = MtVector3::Zero.y;
                mpModel->mAcceleration.y = t5;
                const f32 t6 = MtVector3::Zero.z;
                mpModel->mAcceleration.z = t6;
                mpModel->mAcceleration.pad_ = 0.0f;
                mpModel->mVelocity.x = t4;
                mpModel->mVelocity.y = t5;
                mpModel->mVelocity.z = t6;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        } else {
            const f32 t4 = MtVector3::Zero.x;
            mpModel->mAcceleration.x = t4;
            const f32 t5 = MtVector3::Zero.y;
            mpModel->mAcceleration.y = t5;
            const f32 t6 = MtVector3::Zero.z;
            mpModel->mAcceleration.z = t6;
            mpModel->mAcceleration.pad_ = 0.0f;
            mpModel->mVelocity.x = t4;
            mpModel->mVelocity.y = t5;
            mpModel->mVelocity.z = t6;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        const f32 t4 = MtVector3::Zero.x;
        mpModel->mAcceleration.x = t4;
        const f32 t5 = MtVector3::Zero.y;
        mpModel->mAcceleration.y = t5;
        const f32 t6 = MtVector3::Zero.z;
        mpModel->mAcceleration.z = t6;
        mpModel->mAcceleration.pad_ = 0.0f;
        mpModel->mVelocity.x = t4;
        mpModel->mVelocity.y = t5;
        mpModel->mVelocity.z = t6;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (mpHuman->getContextPlayerInfo() == nullptr) {
        return;
    }
    s32 level;
    s32 param;
    if (!mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0019, level, param, 0u)) {
        return;
    }
    mpHuman->mInvincibleTime = static_cast<float>(param);
}

void cHumanActUkemi::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActBlow::MyDTI::newInstance() const {
    return new (16u) cHumanActBlow;
}

void cHumanActBlow::preInit() {
    mpModel->setDefaultRotateFrame(0.0f);
    mpModel->mpRotateCtrl->mInterMode = cpRotateCtrl::INTER_MODE_GAME_DELTATIME;
}

__attribute__((weak)) void cHumanActBlow::init() {
    DDON_STUB("cHumanActBlow::init")
    /* stub */
}

void cHumanActBlow::move() {
    cHumanActBase::move();
    if (!mIsLandType) {
        mpModel->mObjStatus |= 14;
    } else {
        mpModel->mObjStatus |= 13;
    }
    bool is_sleep = mpHuman->getOcdCtrlPtr()->isOcdActive(4099);
    if (is_sleep) {
        mpModel->mObjStatus |= 0x10000000;
    }
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mIsLandType) {
                endAction();
            } else {
                mRno0++;
                mpModel->setDDOMotion(MOT_BASE, mBlowLoopMotNo, true, 0, -1.0f, 0.0f, 1.0f);
            }
        }
    }
}

void cHumanActBlow::final() {
    cHumanActBase::final();
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
}

MtObject* cHumanActEarthQuake::MyDTI::newInstance() const {
    return new (16u) cHumanActEarthQuake;
}

void cHumanActEarthQuake::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 280u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActEarthQuake::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 0x200000005;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActBlowLanding::MyDTI::newInstance() const {
    return new (16u) cHumanActBlowLanding;
}

void cHumanActBlowLanding::init() {
    cHumanActBase::init();
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    u32 motNo = nHuman::MOT_BLOW_LANDING;
    switch (mpActMgr->getActionNo()) {
    case nHuman::ACT_BLOW_LANDING:
        motNo = nHuman::MOT_BLOW_LANDING;
        break;
    case nHuman::ACT_BLOW_UPPER_LANDING:
        motNo = nHuman::MOT_BLOW_UPPER_LANDING;
        break;
    case nHuman::ACT_BLOW_STRIKE_LANDING:
        motNo = nHuman::MOT_BLOW_STRIKE_LANDING;
        break;
    }
    mpModel->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->setEndAction(nHuman::ACT_DOWN);
    mpHuman->getActionRequestPtr()->setFallAction(nHuman::ACT_DOWN_FALL);
}

void cHumanActBlowLanding::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 0x205;
    bool is_sleep = mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SLEEP);
    if (is_sleep) {
        mpModel->mObjStatus |= 0x10000000;
    }
    if (mpHuman->isDead()) {
        mpHuman->setEndDieAction();
    }
    if (isActionMotionEnd(MOT_BASE)) {
        if (mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_FAINT) ||
            mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SPREAD) ||
            mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_ELECTRIC) ||
            mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_STONE) ||
            mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_GOLD)) {
            if (!mpHuman->isDead()) {
                mpModel->getActionRequestPtr()->setEndAction(nHuman::ACT_WAKEUP);
            }
        }
        endAction();
    }
}

void cHumanActBlowLanding::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActDown::MyDTI::newInstance() const {
    return new (16u) cHumanActDown;
}

void cHumanActDown::init() {
    this->cHumanActBase::init();
    mTimer = 0.0f;
    mDownTimer = 30.0f;
    mpModel->setDDOMotion(MOT_BASE, 286u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mEndAction = 149;
    mpHuman->getActionRequestPtr()->mFallAction = 26;
    if (mpHuman->isDead()) {
        mpHuman->setEndDieAction();
    }
    mDrawMode = mpHuman->mDrawMode;
    if (mpActMgr->getActionNo() == 179) {
        mpHuman->requestVanishEffect(false);
        mpHuman->mDrawMode = 0;
        if (mpHuman->isMaster()) {
            mpHuman->mIsFixSafePos = true;
        }
    }
    if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4099u)) {
        return;
    }
    mpActMgr->mPrio = nAction::PRIO_DMG_BAD_STATE;
}

void cHumanActDown::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 517;
    bool is_sleep = mpHuman->getOcdCtrlPtr()->isOcdActive(4099);
    if (is_sleep) {
        mpModel->mObjStatus |= 0x10000000;
    }
    if (mRno0 == 0) {
        if (mpActMgr->getActionNo() == 179) {
            if (mTimer >= uHuman::mWarpDrawStartFrame) {
                mRno0 = 1;
                mpHuman->setDrawMode(mDrawMode);
                mpHuman->requestOutline(11);
            }
            mTimer += mpHuman->mDeltaTime;
        }
    }
    if (mpHuman->isMaster()) {
        if (!is_sleep) {
            mDownTimer -= mpModel->mDeltaTime;
        }
        if (mDownTimer <= 0.0f) {
            endAction();
        }
    }
}

void cHumanActDown::final() {
    cHumanActBase::final();
    mpHuman->setDrawMode(mDrawMode);
    if (mpHuman->isMaster()) {
        mpHuman->offFixSafePos();
    }
}

MtObject* cHumanActDownDamage::MyDTI::newInstance() const {
    return new (16u) cHumanActDownDamage;
}

void cHumanActDownDamage::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 274u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mFallAction = 26;
    cpOcdCtrl* pOcdCtrl = mpHuman->getOcdCtrlPtr();
    if (pOcdCtrl != nullptr) {
        if (!pOcdCtrl->isOcdActive(4100u)) {
            if (!pOcdCtrl->isOcdActive(4108u)) {
                if (!pOcdCtrl->isOcdActive(4106u)) {
                    if (pOcdCtrl->isOcdActive(4107u)) {
                        setEndAction(149u);
                    } else {
                        setEndAction(148u);
                    }
                } else {
                    setEndAction(149u);
                }
            } else {
                setEndAction(149u);
            }
        } else {
            setEndAction(149u);
        }
    } else {
        setEndAction(148u);
    }
}

void cHumanActDownDamage::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 517;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActDownDamage::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSleep::MyDTI::newInstance() const {
    return new (16u) cHumanActSleep;
}

void cHumanActSleep::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 320u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mFallAction = 26;
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
}

void cHumanActSleep::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x10000205;
    if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4099)) {
        endAction();
    }
}

void cHumanActSleep::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStun::MyDTI::newInstance() const {
    return new (16u) cHumanActStun;
}

void cHumanActStun::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 318u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActStun::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 5;
}

void cHumanActStun::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStunRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActStunRecovery;
}

void cHumanActStunRecovery::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 319u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActStunRecovery::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActElectric::MyDTI::newInstance() const {
    return new (16u) cHumanActElectric;
}

void cHumanActElectric::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 320u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActElectric::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 5;
    if (isActionMotionEnd(MOT_BASE)) {
        mpModel->getActionRequestPtr()->mEndAction = 149;
        endAction();
    }
}

void cHumanActElectric::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActElectricRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActElectricRecovery;
}

void cHumanActElectricRecovery::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 259u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActElectricRecovery::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActSpread::MyDTI::newInstance() const {
    return new (16u) cHumanActSpread;
}

void cHumanActSpread::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno = 0;
}

void cHumanActSpread::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 5;
}

void cHumanActSpread::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSpreadRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActSpreadRecovery;
}

void cHumanActSpreadRecovery::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 341u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActSpreadRecovery::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActFreeze::MyDTI::newInstance() const {
    return new (16u) cHumanActFreeze;
}

void cHumanActFreeze::init() {
    this->cHumanActBase::init();
    mIsAir = false;
    mIsDown = false;
    mIsSetUpMot = false;
    mIsLoadCustomMot = false;
    if (mpHuman->getOcdCtrlPtr()->isOcdActive(4109u)) {
        nHuman::CUSTOM_SKILL_ENUM t0 = static_cast<cOcdFreezeHuman*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4109u))->getBeforeActCustomId();
        if (mpHuman->isSetCstmMotionList(t0)) {
            if (t0 != nHuman::CUSTOM_SKILL_ID_NONE) {
                mIsLoadCustomMot = true;
                mpHuman->setCstmMotionList(t0);
            }
        }
    }
    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, false);
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        mIsAir = true;
    } else {
        if (((mpHuman->mObjStatusOld >> 8) & 2ul) != 0) {
            mpModel->mObjStatus = mpModel->mObjStatus | 512ul;
            mIsDown = true;
        }
    }
    uHuman* v1_0 = mpHuman;
    cpActionRequest* t1 = v1_0->getActionRequestPtr();
    t1->mFallAction = 0xFFFFFFFF;
    t1->mLandAction = 0xFFFFFFFF;
    uHuman* v2_0;
    if (mpParam->mParam0 != 1) {
        v2_0 = v1_0;
    } else {
        v1_0->setDDOMotion(MOT_BASE, 286u, true, 0u, 0.0f, 0.0f, 1.0f);
        v2_0 = mpHuman;
    }
    if (v2_0->getOcdCtrlPtr()->isOcdActive(4109u)) {
        u32 t2 = static_cast<cOcdFreezeHuman*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4109u))->getBeforeUpMot();
        f32 t3 = static_cast<cOcdFreezeHuman*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4109u))->getBeforeUpMotFrame();
        if (t2 != 0xFFFF) {
            mIsSetUpMot = true;
            mpHuman->setDDOMotion(MOT_BLEND1, t2, false, 0u, -1.0f, t3, 1.0f);
            mpModel->setMotionSpeed(1u, 0.0f);
        }
    }
    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
        return;
    }
}

void cHumanActFreeze::move() {
    cHumanActBase::move();
    if (mIsAir) {
        if (mpModel->getScrCollisionPtr()->isHitLand()) {
            mpModel->mObjStatus |= 1;
            mIsAir = false;
        } else {
            mpModel->mObjStatus |= 2;
        }
    } else {
        mpModel->mObjStatus |= 1;
    }
    if (mIsDown) {
        mpModel->mObjStatus |= 0x200;
    }
    mpModel->mObjStatus |= 4;
    if (mpParam->getParam0() == 1) {
        mpModel->mObjStatus |= 0x200;
    }
    mJumpParamCtrl.updateParam(mpHuman);
}

void cHumanActFreeze::final() {
    cHumanActBase::final();
    if (mIsSetUpMot) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0xffff, true, 0, -1.0f, 0.0f, 1.0f);
    }
    if (mIsLoadCustomMot) {
        mpHuman->resetCstmMotionList();
    }
}

MtObject* cHumanActFreezeRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActFreezeRecovery;
}

void cHumanActFreezeRecovery::init() {
    this->cHumanActBase::init();
    mIsAir = false;
    if (((mpHuman->mObjStatusOld >> 8) & 2ul) != 0) {
        mpModel->setDDOMotion(MOT_BASE, 259u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if ((mpHuman->mObjStatusOld & 2ul) != 0) {
        mpModel->setDDOMotion(MOT_BASE, 342u, true, 0u, -1.0f, 0.0f, 1.0f);
        mIsAir = true;
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->setDDOMotion(MOT_BASE, 341u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cHumanActFreezeRecovery::move() {
    cHumanActBase::move();
    if (mIsAir) {
        mpModel->mObjStatus |= 2;
    } else {
        mpModel->mObjStatus |= 1;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        if (mIsAir) {
            requestAction(17);
        } else {
            endActionNoSend();
        }
    }
}

void cHumanActFreezeRecovery::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStone::MyDTI::newInstance() const {
    return new (16u) cHumanActStone;
}

void cHumanActStone::preInit() {
    this->cHumanActBase::init();
    mpHuman->getActMgrPtr()->mReqPrio = nAction::PRIO_DMG_STONE_PL;
}

void cHumanActStone::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActStone::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 5;
}

void cHumanActStone::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStoneRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActStoneRecovery;
}

void cHumanActStoneRecovery::init() {
    cHumanActBase::init();
    mpModel->setDDOMotion(nHuman::MOT_REMOVE_RESTRICTION, true, 0, -1.0f, 0.0f, 1.0f);
    u32 actNo = mpActMgr->getActionNo();
    switch (actNo) {
    case nHuman::ACT_STONE_RECOVERY: {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(sEffectExt::COMMON_EPV_TYPE_00);
        sEffectExt::EfcParam param;
        param.setParent(mpModel, -1);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 11, param, mpModel);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 276, mpModel, mpModel, 2);
        break;
    }
    case nHuman::ACT_GOLD_RECOVERY:
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 281, mpModel, mpModel, 2);
        break;
    }
    if (mpModel->mpDDMrlMgr != nullptr) {
        mpModel->mpDDMrlMgr->requestDefaultShader(0);
    }
}

void cHumanActStoneRecovery::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cHumanActStoneRecovery::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStoneLost::MyDTI::newInstance() const {
    return new (16u) cHumanActStoneLost;
}

void cHumanActStoneLost::init() {
    this->cHumanActBase::init();
    u32 motNo = mpHuman->getMotionNo(0u);
    f32 t0 = mpHuman->getMotionFrame(0u);
    mDrawMode = mpHuman->mDrawMode;
    if (mpActMgr->getActionNo() != 114) {
        if (mpActMgr->getActionNo() == 115) {
            mpHuman->requestVanishEffect(false);
            if (!mpHuman->isMaster()) {
                mpHuman->requestVanishEffect(true);
            }
            mpHuman->mDrawMode = 0;
            mpHuman->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 30.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(MOT_BASE, (motNo == 0xFFFF) ? 1u : motNo, true, 0u, -1.0f, t0, 1.0f);
        }
    } else {
        mpHuman->requestVanishEffect(false);
        if (!mpHuman->isMaster()) {
            mpHuman->requestVanishEffect(true);
        }
        mpHuman->mDrawMode = 0;
        mpHuman->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 30.0f, 1.0f);
    }
    mpModel->setMotionSpeed(0u, 0.0f);
    if ((mpHuman->uDDOModel::mUnitId & 72u) != 0) {
        mpHuman->setDeadEffect();
        mTimer = 0.0f;
        mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
        mpModel->getWorkRatePtr()->reUpdateRate();
        cpActionRequest* t1 = mpModel->getActionRequestPtr();
        t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
    } else {
        mTimer = 0.0f;
        mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
        mpModel->getWorkRatePtr()->reUpdateRate();
        cpActionRequest* t1 = mpModel->getActionRequestPtr();
        t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
    }
}

void cHumanActStoneLost::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 513;
    mpHuman->updateDeadEffectPos();
    if (mRno0 == 0) {
        if (mpActMgr->getActionNo() == 114 || mpActMgr->getActionNo() == 115) {
            if (mTimer >= uHuman::mWarpDrawStartFrame) {
                mRno0 = 1;
                mpHuman->setDrawMode(mDrawMode);
                mpHuman->requestOutline(11);
            }
            mTimer += mpHuman->mDeltaTime;
        }
    }
}

void cHumanActStoneLost::final() {
    cHumanActBase::final();
    mpHuman->endDeadEffect();
}

MtObject* cHumanActErosionLost::MyDTI::newInstance() const {
    return new (16u) cHumanActErosionLost;
}

void cHumanActErosionLost::init() {
    this->cHumanActBase::init();
    mIsLoadCustomMot = false;
    mIsSetUpMot = false;
    nHuman::CUSTOM_SKILL_ENUM beforeActCustomId = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeActCustomId();
    if (beforeActCustomId == nHuman::CUSTOM_SKILL_ID_NONE) {
        u32 motNo = mpHuman->getMotionNo(0u);
        f32 t0 = mpHuman->getMotionFrame(0u);
        mDrawMode = mpHuman->mDrawMode;
        if (mpActMgr->getActionNo() == 389) {
            mpHuman->requestVanishEffect(false);
            if (!mpHuman->isMaster()) {
                mpHuman->requestVanishEffect(true);
            }
            mpHuman->mDrawMode = 0;
            mpHuman->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 30.0f, 1.0f);
            mpModel->setMotionSpeed(0u, 0.0f);
            if ((mpHuman->uDDOModel::mUnitId & 72u) == 0) {
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            } else {
                mpHuman->setDeadEffect();
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            }
        } else {
            mpHuman->setDDOMotion(MOT_BASE, (motNo == 0xFFFF) ? 1u : motNo, true, 0u, -1.0f, t0, 1.0f);
            mpModel->setMotionSpeed(0u, 0.0f);
            if ((mpHuman->uDDOModel::mUnitId & 72u) != 0) {
                mpHuman->setDeadEffect();
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            } else {
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            }
        }
    } else {
        mIsLoadCustomMot = true;
        mpHuman->setCstmMotionList(beforeActCustomId);
        u32 motNo = mpHuman->getMotionNo(0u);
        f32 t0 = mpHuman->getMotionFrame(0u);
        mDrawMode = mpHuman->mDrawMode;
        if (mpActMgr->getActionNo() == 389) {
            mpHuman->requestVanishEffect(false);
            if (!mpHuman->isMaster()) {
                mpHuman->requestVanishEffect(true);
            }
            mpHuman->mDrawMode = 0;
            mpHuman->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 30.0f, 1.0f);
            mpModel->setMotionSpeed(0u, 0.0f);
            if ((mpHuman->uDDOModel::mUnitId & 72u) == 0) {
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            } else {
                mpHuman->setDeadEffect();
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            }
        } else {
            mpHuman->setDDOMotion(MOT_BASE, (motNo == 0xFFFF) ? 1u : motNo, true, 0u, -1.0f, t0, 1.0f);
            mpModel->setMotionSpeed(0u, 0.0f);
            if ((mpHuman->uDDOModel::mUnitId & 72u) != 0) {
                mpHuman->setDeadEffect();
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            } else {
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            }
        }
    }
}

void cHumanActErosionLost::move() {
    cHumanActBase::move();
    if (mIsAir) {
        if (mpModel->getScrCollisionPtr()->isHitLand()) {
            mpModel->mObjStatus |= 1;
            mIsAir = false;
        } else {
            mpModel->mObjStatus |= 2;
        }
    } else {
        mpModel->mObjStatus |= 1;
    }
    mpModel->mObjStatus |= 0x200;
    mJumpParamCtrl.updateParam(mpHuman);
    if (!mIsAir) {
        mpHuman->updateDeadEffectPos();
        if (mRno0 == 0 && mpActMgr->getActionNo() == nHuman::ACT_EROSION_LOST_WARP) {
            if (mTimer >= uHuman::mWarpDrawStartFrame) {
                mRno0 = 1;
                mpHuman->setDrawMode(mDrawMode);
                mpHuman->requestOutline(sEffectExt::OUTLINE_ST_DOWN);
            }
            mTimer += mpHuman->getDeltaTime();
        }
    }
}

void cHumanActErosionLost::final() {
    cHumanActBase::final();
    mpHuman->endDeadEffect();
    if (mpActMgr->getActionNo() == nHuman::ACT_EROSION_LOST_WARP) {
        mpHuman->setDrawMode(mDrawMode);
    }
    if (mIsLoadCustomMot) {
        mpHuman->resetCstmMotionList();
    }
    if (mIsSetUpMot) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0xffff, true, 0, -1.0f, 0.0f, 1.0f);
    }
}

MtObject* cHumanActLostEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActLostEnd;
}

void cHumanActLostEnd::init() {
    cHumanActBase::init();
    mpModel->setVelocity(MtVector3::Zero);
    mIsNeedChangeMotion = false;
    mIsStoneHumanEnemy = false;
    if (!mpHuman->isHumanEnemy()) {
        cpOcdCtrl* pOcdCtrl = mpHuman->getOcdCtrl();
        if (pOcdCtrl && (pOcdCtrl->isOcdActive(0x100a) || pOcdCtrl->isOcdActive(0x100b) || pOcdCtrl->isOcdActive(0x101e))) {
            mpModel->setMotionSpeed(0, 0.0f);
            cpDDMrlMgr* mrlmgr = static_cast<cpDDMrlMgr*>(mpModel->getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
            mrlmgr->requestDefaultShader(0);
            mDeadEffectTimer = 0.0f;
        } else {
            mDeadEffectTimer = 150.0f;
            u32 motNo = mpModel->getMotion(MOT_BASE)->getMotionNo();
            if (motNo == 0x109) {
                if (mpModel->getMotion(MOT_BASE)->getFrame() > 120.0f) {
                    mDeadEffectTimer = 0.0f;
                    mpModel->setDDOMotion(0x122, true, 0, -1.0f, 0.0f, 1.0f);
                } else {
                    mIsNeedChangeMotion = true;
                }
            } else {
                mDeadEffectTimer = 0.0f;
                mpModel->setDDOMotion(0x122, false, 0, -1.0f, 0.0f, 1.0f);
            }
        }
    } else {
        cpOcdCtrl* pOcdCtrl = mpHuman->getOcdCtrl();
        if (pOcdCtrl && (pOcdCtrl->isOcdActive(0x100a) || pOcdCtrl->isOcdActive(0x100b))) {
            mpHuman->getOcdCtrl()->reqOcdCure(0x100b);
            mpHuman->getOcdCtrl()->reqOcdCure(0x100a);
            mIsStoneHumanEnemy = true;
        }
        mDeadEffectTimer = 150.0f;
        u32 motNo = mpModel->getMotion(MOT_BASE)->getMotionNo();
        if (motNo == 0x109) {
            if (mpModel->getMotion(MOT_BASE)->getFrame() > 120.0f) {
                mDeadEffectTimer = 0.0f;
                mpModel->setDDOMotion(0x122, true, 0, -1.0f, 0.0f, 1.0f);
            } else {
                mIsNeedChangeMotion = true;
            }
        } else {
            mDeadEffectTimer = 0.0f;
            mpModel->setDDOMotion(0x122, false, 0, -1.0f, 0.0f, 1.0f);
        }
    }
    mpHuman->getActionRequestPtr()->setFallAction(26);
    mRno0 = 0;
    mTimer = 0.0f;
    setEndAction(-1);
    if (mpHuman->isHumanEnemy() && mpHuman->isBloodEnemy()) {
        uHumanEnemy* pHmEm = static_cast<uHumanEnemy*>(mpHuman);
        if (!pHmEm->mIsBloodOrbEff) {
            pHmEm->setIsBloodOrbEff(true);
            uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
            if (pPl && pPl->isEnable()) {
                MtVector3 pos = mpHuman->getWorldPos();
                pos.y += 80.0f;
                pPl->setShellBloodOrb(pos);
            }
        }
    }
}

__attribute__((weak)) void cHumanActLostEnd::move() {
    DDON_STUB("cHumanActLostEnd::move")
    /* stub */
}

void cHumanActLostEnd::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 != nullptr) {
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        if (mpHuman != nullptr) {
            mpHuman->mActionWorkFlag = false;
            cpDDMrlMgr* mrlmgr = static_cast<cpDDMrlMgr*>(mpModel->mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
            if (mrlmgr != nullptr) {
                mrlmgr->resetMaterialMode();
            }
            mpHuman->startChangeTrp(1.0f, 15.0f);
        } else {
            cpDDMrlMgr* mrlmgr = static_cast<cpDDMrlMgr*>(mpModel->mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
            if (mrlmgr != nullptr) {
                mrlmgr->resetMaterialMode();
            }
            mpHuman->startChangeTrp(1.0f, 15.0f);
        }
    } else {
        cpDDMrlMgr* mrlmgr = static_cast<cpDDMrlMgr*>(mpModel->mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
        if (mrlmgr != nullptr) {
            mrlmgr->resetMaterialMode();
        }
        mpHuman->startChangeTrp(1.0f, 15.0f);
    }
}

MtObject* cHumanActWakeUp::MyDTI::newInstance() const {
    return new (16u) cHumanActWakeUp;
}

void cHumanActWakeUp::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 259u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpActMgr->getActionNoOld() != 179) {
        return;
    }
    mpHuman->mIsFixSafePos = true;
}

void cHumanActWakeUp::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        setEndActNoSendOcdBadStatus();
    }
}

void cHumanActWakeUp::final() {
    cHumanActBase::final();
    if (!mpHuman->isHumanEnemy()) {
        mpHuman->setInvincibleTime(mpHuman->getComAdjustParam(104));
    }
    if (mpHuman->isMaster()) {
        mpHuman->offFixSafePos();
    }
}

MtObject* cHumanActHugeble::MyDTI::newInstance() const {
    return new (16u) cHumanActHugeble;
}

void cHumanActHugeble::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    const f32 t1 = MtVector3::Zero.x;
    t0->mAcceleration.x = t1;
    const f32 t2 = MtVector3::Zero.y;
    t0->mAcceleration.y = t2;
    const f32 t3 = MtVector3::Zero.z;
    t0->mAcceleration.z = t3;
    t0->mAcceleration.pad_ = 0.0f;
    t0->mVelocity.x = t1;
    t0->mVelocity.y = t2;
    t0->mVelocity.z = t3;
    t0->mVelocity.pad_ = 0.0f;
    const cActParam* t4 = t0->getActMgrPtr()->getActParam();
    t0->setDDOMotion(MOT_BASE, t4->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
    mIsHugeble = false;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (!mpHuman->cheackCanReqOcd(4101u)) {
        return;
    }
    mpHuman->getOcdCtrlPtr()->reqOcdApply(4101u, nObjCondition::OCD_REASON_NONE, 60.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
}

void cHumanActHugeble::move() {
    cHumanActBase::move();
    switch (mRno0) {
    case 0: {
        MtVector3 effPos;
        if (mpModel->mpHugeble != nullptr) {
            if (mpModel->mpHugeble->getHugebleEffPos(effPos)) {
                mRno0++;
                mpModel->mpHugeble->setHugebleDeathEff(effPos);
            }
        }
        break;
    }
    case 1:
        if (mpModel->mpHugeble != nullptr) {
            mpModel->mpHugeble->syncHugebleDeathEff();
        }
        break;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        mIsHugeble = true;
        if (mpModel->mpHugeble != nullptr) {
            mpModel->mpHugeble->endHugebleDeathEff();
        }
        mpHuman->startHugeble();
    }
}

void cHumanActHugeble::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 != nullptr) {
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        if (mpHuman != nullptr) {
            mpHuman->mActionWorkFlag = false;
        }
        if (!mIsHugeble) {
            if (mpModel->mpHugeble != nullptr) {
                mpModel->mpHugeble->endHugebleDeathEff();
            }
            mpHuman = static_cast<uHuman*>(mpModel);
            static_cast<uHuman*>(mpModel)->startHugeble();
        }
    } else {
        if (!mIsHugeble) {
            if (mpModel->mpHugeble != nullptr) {
                mpModel->mpHugeble->endHugebleDeathEff();
            }
            mpHuman = static_cast<uHuman*>(mpModel);
            static_cast<uHuman*>(mpModel)->startHugeble();
        }
    }
}

MtObject* cHumanActEmotionBase::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionBase;
}

void cHumanActEmotionBase::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
}

void cHumanActEmotionBase::setEmotionFingerMot() {
    u32 emoNo = mpParam->getMotNo0();
    if (getDTI() == cHumanActEmotionLoopEnd::DTI || getDTI() == cHumanActEmotionLoopEndNoIK::DTI) {
        const cActParam* pAct = mpHuman->getActMgrPtr()->getActParam(mpHuman->getActMgrPtr()->getActionNoOld());
        if (pAct != nullptr) {
            emoNo = pAct->getUParam0() + 1;
        }
    }
    u32 fingerMotNo = emoNo & ~0xE00u;
    fingerMotNo |= 0xC00u;
    mpHuman->setDDOMotion(MOT_BLEND3, fingerMotNo, false, 0, -1.0f, 0.0f, 1.0f);
}

void cHumanActEmotionBase::move() {
    cHumanActBase::move();
    if (mpHuman->isMaster()) {
        if (mIntervalTime < 0.0f) {
            mIntervalTime = 60.0f;
            if (mpHuman->getCtrl() != nullptr) {
                mpHuman->getCtrl()->setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION);
            }
        } else {
            mIntervalTime -= mpHuman->getDeltaTime();
        }
        u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
        switch (actNo) {
        case nHuman::ACT_EMOTION_DOGEZA:
        case nHuman::ACT_EMOTION_DOGEZA_LOOP:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_BEGIN:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_WAIT:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_WAIT_FAIL:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_S:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_M:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_L:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_END:
        case nHuman::ACT_HOHUKU_START:
        case nHuman::ACT_HOHUKU_LOOP:
        case nHuman::ACT_HOHUKU_END:
            mpHuman->setIsPhotoModeDisable(true);
            break;
        }
    }
}

void cHumanActEmotionBase::final() {
    cHumanActBase::final();
    mpHuman->setFingerMotion();
}

MtObject* cHumanActEmotion::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotion;
}

void cHumanActEmotion::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpHuman->backupCommandTblList();
    if (mpHuman->isBattleModel()) {
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        this->cAction::mRno0 = 1;
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 0u, 10.0f, 0.0f, 1.0f);
        setEmotionFingerMot();
    }
    if (mpHuman->uDDOModel::mIsPawn) {
        mpHuman->mpMotionSe->mMotionSe.mFilterSeq = mpHuman->mpMotionSe->mMotionSe.mFilterSeq | 0x30000000u;
    }
    mpHuman->mEmotionTimer = 30.0f;
}

void cHumanActEmotion::move() {
    cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    switch (mRno0) {
    case 0: {
        bool count = nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT1, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE);
        if (isActionMotionEnd(MOT_BASE) || count) {
            mpHuman->setDDOMotion(mpParam->getMotNo0(), true, 0, 10.0f, 0.0f, 1.0f);
            setEmotionFingerMot();
            if (mpHuman->isMaster()) {
                mpHuman->setDrawingSword(false);
                mpHuman->recoverCommandTblList();
            }
            mRno0++;
        }
        break;
    }
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cHumanActEmotion::final() {
    if (mpHuman->isPawn()) {
        mpHuman->mpMotionSe->clearSeqFilter();
    }
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionLoopBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoopBegin;
}

void cHumanActEmotionLoopBegin::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    u32 motNo = mpParam->getMotNo0();
    if (motNo == 1609) {
        if (mpHuman->mSex != 0) {
            mpHuman->backupCommandTblList();
            if (mpHuman->isBattleModel()) {
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = 0;
            } else {
                this->cAction::mRno0 = 1;
                mpModel->setDDOMotion(MOT_BASE, 1612u, false, 0u, 10.0f, 0.0f, 1.0f);
                setEmotionFingerMot();
            }
        } else {
            mpHuman->backupCommandTblList();
            if (mpHuman->isBattleModel()) {
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = 0;
            } else {
                this->cAction::mRno0 = 1;
                mpModel->setDDOMotion(MOT_BASE, 1609u, false, 0u, 10.0f, 0.0f, 1.0f);
                setEmotionFingerMot();
            }
        }
    } else {
        mpHuman->backupCommandTblList();
        if (mpHuman->isBattleModel()) {
            mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
            this->cAction::mRno0 = 0;
        } else {
            this->cAction::mRno0 = 1;
            mpModel->setDDOMotion(MOT_BASE, motNo, false, 0u, 10.0f, 0.0f, 1.0f);
            setEmotionFingerMot();
        }
    }
    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mEmotionTimer = 30.0f;
}

void cHumanActEmotionLoopBegin::move() {
    cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    switch (mRno0) {
    case 0: {
        bool count = nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT1, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE);
        if (isActionMotionEnd(MOT_BASE) || count) {
            u32 motNo = mpParam->getMotNo0();
            if (motNo == nHuman::MOT_EMOTION_SIT_00_BEGIN) {
                if (mpHuman->mSex != 0) {
                    motNo = nHuman::MOT_EMOTION_SIT_01_BEGIN;
                }
            }
            mpHuman->setDDOMotion(motNo, false, 0, 10.0f, 0.0f, 1.0f);
            setEmotionFingerMot();
            if (mpHuman->isMaster()) {
                mpHuman->setDrawingSword(false);
                mpHuman->recoverCommandTblList();
                mpHuman->backupCommandTblList();
                mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
                mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
            }
            mRno0++;
        }
        break;
    }
    case 1:
        if (mpActMgr->getActionNo() == nHuman::ACT_EMOTION_SIT_00) {
            if (mpHuman->mSex != 0) {
                mpHuman->calcSetSitEmoHandPos();
            }
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->getActionRequestPtr()->setEndAction(mpHuman->getActMgrPtr()->getActionNo() + 1);
            endAction();
        }
        break;
    }
}

void cHumanActEmotionLoopBegin::final() {
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionLoop::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoop;
}

void cHumanActEmotionLoop::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    if (mpParam->getMotNo0() == 1610) {
        if (mpHuman->mSex != 0) {
            mpModel->setDDOMotion(MOT_BASE, 1613u, false, 0u, 10.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1610u, false, 0u, 10.0f, 0.0f, 1.0f);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 0u, 10.0f, 0.0f, 1.0f);
    }
    setEmotionFingerMot();
}

void cHumanActEmotionLoop::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (mpActMgr->getActionNo() != 287) {
        return;
    }
    if (mpHuman->mSex == 0) {
        return;
    }
    mpHuman->calcSetSitEmoHandPos();
}

void cHumanActEmotionLoop::final() {
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionLoopEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoopEnd;
}

void cHumanActEmotionLoopEnd::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    cpActionManager* t0 = mpHuman->getActMgrPtr();
    const cActParam* pAct = t0->getActParam(t0->getActionNoOld());
    if (pAct == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, pAct->getUParam0() + 1u, true, 0u, -1.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
}

void cHumanActEmotionLoopEnd::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActEmotionLoopEndManual::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoopEndManual;
}

void cHumanActEmotionLoopEndManual::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
}

void cHumanActEmotionLoopEndManual::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActEmotionLoopEndNoIK::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoopEndNoIK;
}

void cHumanActEmotionLoopEndNoIK::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    cpActionManager* t0 = mpHuman->getActMgrPtr();
    const cActParam* pAct = t0->getActParam(t0->getActionNoOld());
    if (pAct == nullptr) {
        return;
    }
    u32 motNo = pAct->getUParam0();
    if (motNo == 1610) {
        if (mpHuman->mSex != 0) {
            mpModel->setDDOMotion(MOT_BASE, 1614u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1611u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, motNo + 1u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    setEmotionFingerMot();
}

void cHumanActEmotionLoopEndNoIK::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (mpHuman->getMotionNo(0u) == 1614) {
        if (mpHuman->mSex != 0) {
            mpHuman->calcSetSitEmoHandPos();
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActEmotionMoving::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionMoving;
}

void cHumanActEmotionMoving::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 1u, 10.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
    mpHuman->backupCommandTblList();
    mIsMove = false;
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    uHuman* t0 = mpHuman;
    t0->setDefaultRotateSpeed(t0->getComAdjustParam(93u));
    if (!mpHuman->isMaster()) {
        mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
        if (mpHuman->mGuardComponent.mpSlave != nullptr) {
            f32 setSpeed = mpHuman->getComAdjustParam(92u);
            mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * setSpeed;
            mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * setSpeed;
            mpHuman->mEmotionTimer = 30.0f;
        } else {
            mpHuman->mEmotionTimer = 30.0f;
        }
    } else {
        mpHuman->mEmotionTimer = 30.0f;
    }
}

void cHumanActEmotionMoving::move() {
    cHumanActEmotionBase::move();
    mpModel->mObjStatus = 0x401;
    u32 MotNo = nHuman::MOT_CREEOING_WALK;
    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
    if (mpHuman->isMaster()) {
        if (moveInfo.speed > 0.3f) {
            mIsMove = true;
        } else {
            mIsMove = false;
        }
    } else {
        mIsMove = mpHuman->getSlavePtr()->isMove();
    }
    if (mIsMove) {
        if (mpHuman->isMaster()) {
            f32 moveSpeed = mpHuman->getComAdjustParam(92) * moveInfo.speed;
            mpHuman->setMotionSpeed(MOT_BASE, moveInfo.speed);
            updateFinalQuatAndVelocity(moveSpeed, UPDATE_VELOCITY_UPDATE | UPDATE_VELOCITY_NO_SPD);
        } else {
            mpModel->setFinalAngleYByFrame(mpHuman->getSlavePtr()->getMoveAngle(), 5.0f);
            mpHuman->setMotionSpeed(MOT_BASE, 1.0f);
        }
    } else {
        if (mpHuman->isMaster()) {
            mpModel->mVelocity = MtVector3::Zero;
        }
        mpHuman->setMotionSpeed(MOT_BASE, 0.0f);
    }
    if (mpModel->getMotionNo(MOT_BASE) != MotNo) {
        mpModel->setDDOMotion(MotNo, false, 1, 15.0f, 0.0f, 1.0f);
        setEmotionFingerMot();
    }
}

void cHumanActEmotionMoving::final() {
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionRabbitJump::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionRabbitJump;
}

void cHumanActEmotionRabbitJump::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
        this->cAction::mRno0 = 1;
        if (nowAct == 291) {
            mpHuman->backupCommandTblList();
            if (mpHuman->isBattleModel()) {
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = 0;
            } else {
                this->cAction::mRno0 = 1;
                mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
                mpModel->setDDOMotion(MOT_BASE, 1617u, false, 0u, 10.0f, 0.0f, 1.0f);
                setEmotionFingerMot();
            }
            mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1618u, true, 0u, 7.0f, 0.0f, 1.0f);
            mpHuman->backupCommandTblList();
            mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
            mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            setEmotionFingerMot();
            this->cAction::mRno0 = 1;
        }
        mISCanJump = false;
        mIsBeginCharge = false;
        mIsCalledSe = false;
        mpHuman->mEmotionTimer = 30.0f;
    } else {
        this->cAction::mRno0 = 1;
        mpModel->setDDOMotion(MOT_BASE, 1618u, true, 0u, 7.0f, 0.0f, 1.0f);
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        setEmotionFingerMot();
        this->cAction::mRno0 = 1;
        mISCanJump = false;
        mIsBeginCharge = false;
        mIsCalledSe = false;
        mpHuman->mEmotionTimer = 30.0f;
    }
}

__attribute__((weak)) void cHumanActEmotionRabbitJump::move() {
    DDON_STUB("cHumanActEmotionRabbitJump::move")
    /* stub */
}

void cHumanActEmotionRabbitJump::final() {
    if (mpModel->getChargeCtrlPtr()->getNowChargeLevel() == mpModel->getChargeCtrlPtr()->getMaxChargeLevel() && !mIsCalledSe) {
        mIsCalledSe = true;
        if (mpHuman->isMyPlayer()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(0), 290, mpHuman, mpHuman, -1);
        }
    }
    cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
    if (pCharge != nullptr) {
        pCharge->endCharge();
    }
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionRabbitJumpJump::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionRabbitJumpJump;
}

void cHumanActEmotionRabbitJumpJump::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpModel->setDDOMotion(MOT_BASE, 1620u, false, 1u, -1.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mIsBeginJump = false;
    mIsEndJump = false;
    mIsFailed = false;
    mpHuman->mEmotionTimer = 30.0f;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
    if (nowAct == 296) {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if (t0->uDDOModel::mIsPlayer) {
                sSound* t1 = sSound::getInstance();
                rSoundRequest* t2 = mpHuman->mpMotionSe->getRequest(0u);
                static_cast<sSoundExt*>(t1)->requestSeEx(t2, 291u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 26u, 1u, false);
            } else {
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 26u, 1u, false);
            }
        } else {
            mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 26u, 1u, false);
        }
    } else {
        if (nowAct == 295) {
            mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 25u, 1u, false);
        }
    }
}

void cHumanActEmotionRabbitJumpJump::move() {
    u32 nowAct = 0xffffffff;
    if (mpHuman->getActMgrPtr() != nullptr) {
        nowAct = mpHuman->getActMgrPtr()->getActionNo();
    }
    if (!mIsBeginJump && mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        if (nowAct == nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_S) {
            mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_CMN, nHuman::JPRM_JUMP_RABBIT_JUMP_S, false);
            mpModel->setMotionSpeed(0, 1.0f);
        } else if (nowAct == nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_M) {
            mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_CMN, nHuman::JPRM_JUMP_RABBIT_JUMP_M, false);
            mpModel->setMotionSpeed(0, 0.9f);
        } else {
            mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_CMN, nHuman::JPRM_JUMP_RABBIT_JUMP_L, false);
            mpModel->setMotionSpeed(0, 0.8f);
        }
        mIsBeginJump = true;
    }
    cHumanActEmotionBase::move();
    mpModel->mObjStatus = 2;
    if (mpHuman->isMyPlayer()) {
        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(110, mpModel, false);
    }
    if (nowAct != nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_S) {
        mpHuman->getStaminaCtrl().requestStopRecover();
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
        if (!mIsFailed) {
            mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_EMOTION_RABBIT_JUMP_WAIT);
        } else {
            mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_EMOTION_RABBIT_JUMP_WAIT_FAIL);
        }
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
        mpModel->setMotionSpeed(0, 0.0f);
    }
    if (mIsBeginJump && !mIsEndJump) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_0, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
            mJumpParamCtrl.updateParam(mpHuman);
        } else {
            mIsEndJump = true;
        }
    }
    if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_1, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE) && !mIsFailed) {
        cpInput::unBtnInfo tbtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
        if (tbtnInfo.touch) {
            mIsFailed = true;
            mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_EMOTION_RABBIT_JUMP_WAIT_FAIL);
        }
    }
}

void cHumanActEmotionRabbitJumpJump::final() {
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionRabbitJumpEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionRabbitJumpEnd;
}

void cHumanActEmotionRabbitJumpEnd::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpModel->setDDOMotion(MOT_BASE, 1619u, true, 0u, -1.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
    mpHuman->mEmotionTimer = 30.0f;
}

void cHumanActEmotionRabbitJumpEnd::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActChangeBattleMode::MyDTI::newInstance() const {
    return new (16u) cHumanActChangeBattleMode;
}

void cHumanActChangeBattleMode::init() {
    cHumanActBase::init();
    mBlendEndHokan = 30.0f;
    u32 motNo = mpHuman->getMotionNo(0);
    motNo &= ~0x300u;
    if (mpHuman->getActMgrPtr() == nullptr) {
        endAction();
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        endAction();
        return;
    }
    s32 WaitMot = mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WAIT];
    s32 BlendMot = mMotNoTbl[pActParam->getParam0()][TBL_TYPE_BLEND];
    mPhase = 0;
    switch (motNo) {
    case 1024:
    case 1025:
    case 0:
    case 250: {
        mpHuman->setDDOMotion(WaitMot, false, 0, 5.0f, 0.0f, 1.0f);
        mTransLimitFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 1, 16, MOT_BASE, 1);
        break;
    }
    default: {
        u32 motNo = 65535;
        f32 frame = 0.0f;
        f32 speed = 1.0f;
        bool force = true;
        if (mpActMgr->getActionNoOld() == nHuman::ACT_WALK || mpActMgr->getActionNoOld() == nHuman::ACT_RUN) {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            motNo = pMot->getMotionNo();
            if (motNo != 65535) {
                frame = pMot->getFrame();
                speed = pMot->getSpeed();
                force = false;
            }
        }
        if (motNo == 3 || motNo == 253) {
            mpHuman->setDDOMotion(mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WALK], false, 1, 5.0f, frame, speed);
        } else {
            mpHuman->setDDOMotion(mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN], force, 1, 5.0f, frame, speed);
        }
        mpHuman->setBlendMotion(BlendMot, false, 0, 5.0f, 0.0f, 1.0f, mBlendEndHokan);
        mTransLimitFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 1, 16, MOT_BLEND1, 1);
        break;
    }
    }
    if (pActParam->getParam0() == 0) {
        mpHuman->setLimitedActInfo(nHuman::ACT_DRAWN_SWORD, true);
    } else {
        mpHuman->setLimitedActInfo(nHuman::ACT_PAY_SWORD, true);
    }
    mpHuman->setLimitedActInfo(nHuman::ACT_WALK, true);
    mpHuman->setLimitedActInfo(nHuman::ACT_RUN, true);
    if (mpHuman->isMaster()) {
        if (pActParam->getParam0() == 0) {
            mpHuman->setDrawingSword(false);
        } else {
            mpHuman->setDrawingSword(true);
        }
    }
}

void cHumanActChangeBattleMode::move() {
    cHumanActBase::move();
    
    mpModel->mObjStatus |= 1;
    
    if (!mpHuman->getActMgrPtr()) {
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (!pActParam) {
        return;
    }
    
    s32 WaitMot = mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WAIT];
    s32 BlendMot = mMotNoTbl[pActParam->getParam0()][TBL_TYPE_BLEND];
    u32 MotNo = WaitMot;
    
    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
    
    bool isMove = false;
    if (mpHuman->isMaster()) {
        if (moveInfo.speed > 0.3f) {
            isMove = true;
        }
    } else {
        MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
        f32 lengthSq = (targetPos - mpModel->mPos).lengthSq();
        if (lengthSq >= 2500.0f) {
            isMove = true;
        }
    }
    
    if (isMove) {
        f32 targetAngle = 0.0f;
        if (mpHuman->isMaster()) {
            targetAngle = moveInfo.angle;
            if (moveInfo.speed > 0.9f) {
                MotNo = mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN];
            } else {
                MotNo = mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WALK];
            }
        } else {
            MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
            targetAngle = nDDOMath::getTargetRadianY(targetPos, mpModel->getWorldPos());
            f32 lengthSq = (targetPos - mpModel->mPos).lengthSq();
            if (lengthSq >= 40000.0f) {
                MotNo = mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN];
            } else {
                MotNo = mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WALK];
            }
        }
    
        f32 speed = 0.0f;
        const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam(mpActMgr->getActionNo());
        if (pActParam) {
            if (MotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN]) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                    if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                        speed = mpHuman->getComAdjustParam(27);
                    } else {
                        speed = mpHuman->getComAdjustParam(28);
                    }
                } else {
                    speed = mpHuman->getComAdjustParam(26);
                }
            } else {
                speed = mpHuman->getComAdjustParam(29);
            }
        }
    
        mpModel->mVelocity = nDDOMath::calcVelocityXZ(speed, targetAngle);
        mpModel->setFinalAngleY(targetAngle, -1.0f);
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
    
    u32 nowMotNo = mpHuman->getMotionNo(0);
    
    if (mPhase == 0) {
        f32 nowFrame = 0.0f;
        if (nowMotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN]
            || nowMotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WALK]) {
            nowFrame = mpModel->getMotionFrame(1);
        } else {
            nowFrame = mpModel->getMotionFrame(0);
        }
        if (nowFrame >= mTransLimitFrame) {
            mpHuman->setLimitedActInfo(32, false);
            mpHuman->setLimitedActInfo(33, false);
            mPhase++;
        }
    }
    
    if (nowMotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN]
        || nowMotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WALK]) {
        if (mpHuman->isBlendMotionEnd()) {
            u32 MotNo = mpHuman->getMotionNo(0);
            if (MotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN]) {
                mpHuman->getActionRequestPtr()->setEndAction(4);
            } else if (MotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WALK]) {
                mpHuman->getActionRequestPtr()->setEndAction(3);
            }
            endAction();
            return;
        } else {
            uModel::Motion* pMot = mpHuman->getBlendMotion();
            if (!pMot || pMot->getMotionNo() == 0xffff) {
                endAction();
                return;
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
            return;
        }
    }
    
    u32 oldMotNo = mpHuman->getMotionNo(0);
    if (MotNo != oldMotNo) {
        u32 motNo;
        u32 attr;
        f32 frame;
        f32 speed;
        if (MotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN]
            || MotNo == mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WALK]) {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            if (pMot->getMotionNo() != 0xffff) {
                frame = pMot->getFrame();
                speed = pMot->getSpeed();
                mpHuman->setDDOMotion(MotNo, false, 1, 0.0f, frame, speed);
                if (oldMotNo != mMotNoTbl[pActParam->getParam0()][TBL_TYPE_RUN]
                    && oldMotNo != mMotNoTbl[pActParam->getParam0()][TBL_TYPE_WALK]) {
                    mpHuman->setBlendMotion(BlendMot, false, 1, 5.0f, frame, speed, mBlendEndHokan);
                }
            } else {
                mpHuman->setDDOMotion(MotNo, false, 1, 0.0f, 0.0f, 1.0f);
                mpHuman->setBlendMotion(BlendMot, false, 1, 5.0f, 0.0f, 1.0f, mBlendEndHokan);
            }
        } else {
            bool isSuccess = mpHuman->getBlendMotionParam(motNo, attr, frame, speed);
            if (isSuccess && motNo != 0xffff) {
                mpHuman->setDDOMotion(MotNo, false, 1, 5.0f, frame, speed);
            } else {
                mpHuman->setDDOMotion(MotNo, false, 1, 5.0f, 0.0f, 1.0f);
            }
            mpHuman->cancelBlendMotion();
        }
    }
}

void cHumanActChangeBattleMode::final() {
    cHumanActBase::final();
    mpHuman->cancelBlendMotion();
    mpHuman->setLimitedActInfo(nHuman::ACT_WALK, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_RUN, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_PAY_SWORD, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_DRAWN_SWORD, false);
}

MtObject* cHumanActChangeBattleModeAir::MyDTI::newInstance() const {
    return new (16u) cHumanActChangeBattleModeAir;
}

void cHumanActChangeBattleModeAir::init() {
    cHumanActBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    mBlendEndHokan = 30.0f;
    u32 motNo = mpHuman->getMotionNo(0);
    f32 startframe = mpHuman->getMotionFrame(0);
    bool isSwitchBattleMode = true;
    switch (motNo) {
    case 604:
    case 605:
    case 714:
    case 818:
    case 819:
    case 820:
    case 821:
    case 822:
    case 823:
    case 824:
    case 825:
    case 826:
        isSwitchBattleMode = false;
        break;
    case 788:
        motNo = 11;
        startframe = 15.0f;
        break;
    }
    if (isSwitchBattleMode) {
        if (pActParam->getParam0() == 0) {
            motNo &= ~0x300;
        } else {
            motNo |= 0x300;
        }
    }
    mpModel->setDDOMotion(motNo, false, 1, -1.0f, startframe, 1.0f);
    mpHuman->setBlendMotion(mMotNoTbl[pActParam->getParam0()], false, 0, 5.0f, 0.0f, 1.0f, mBlendEndHokan);
    if (mpHuman->isMaster()) {
        if (pActParam->getParam0() == 0) {
            mpHuman->setDrawingSword(false);
        } else {
            mpHuman->setDrawingSword(true);
        }
    }
    if (pActParam->getParam0() == 0) {
        mpHuman->setLimitedActInfo(nHuman::ACT_DRAWN_SWORD_AIR, true);
    } else {
        mpHuman->setLimitedActInfo(nHuman::ACT_PAY_SWORD_AIR, true);
    }
    mTransLimitFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 1, 16, static_cast<MOT_TYPE>(1), 1);
    mPhase = 0;
}

void cHumanActChangeBattleModeAir::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 2;
    mpHuman->onLandActJudge();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (mPhase == 0) {
        f32 nowFrame = mpModel->getMotionFrame(1);
        if (nowFrame >= mTransLimitFrame) {
            mpHuman->setLimitedActInfo(34, false);
            mpHuman->setLimitedActInfo(35, false);
            mPhase++;
        }
    }
}

void cHumanActChangeBattleModeAir::final() {
    cHumanActBase::final();
    mpHuman->cancelBlendMotion();
    mpHuman->setLimitedActInfo(nHuman::ACT_PAY_SWORD_AIR, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_DRAWN_SWORD_AIR, false);
}

MtObject* cHumanCustomBase::MyDTI::newInstance() const {
    return nullptr;
}

void cHumanCustomBase::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    getCustomSkillIDAndLevelFromActNo(mpHuman->getActMgrPtr()->getActionNo());
}

void cHumanCustomBase::move() {
    cHumanActBase::move();
}

cpInput::unBtnInfo cHumanCustomBase::getAllocatedBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID) {
    return nHumanActUtility::getAllocatedBtnInfo(skillID, mpHuman);
}

cpInput::unBtnInfo cHumanCustomBase::getSpecifiedCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID) {
    return nHumanActUtility::getSpecifiedCustomBtnInfo(skillID, mpHuman);
}

void cHumanCustomBase::setCstmResource(nHuman::CUSTOM_SKILL_ENUM skillID) {
    uHuman* t0 = mpHuman;
    t0->setCstmMotionList(skillID);
    t0->setCstmCollision(skillID);
    t0->setCstmMotionSe(skillID);
}

void cHumanCustomBase::resetCstmResource() {
    uHuman* t0 = mpHuman;
    t0->resetCstmMotionList();
    t0->resetCstmCollision();
    t0->resetCstmMotionSe();
}

void cHumanCustomBase::staminaRequestExternalUpdate(u32 bank, s32 index, bool isDeltaTime) {
    mpHuman->requestStaminaUpdate(static_cast<nHuman::STMN_TBL_BANK>(bank), static_cast<u32>(index), static_cast<u32>(mSkillLv), isDeltaTime);
}

MtObject* cHumanCustomDodgeBeforeBase::MyDTI::newInstance() const {
    return new (16u) cHumanCustomDodgeBeforeBase;
}

void cHumanCustomDodgeBeforeBase::preInit() {
    this->cAction::preInit();
}

void cHumanCustomDodgeBeforeBase::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        getCustomSkillIDAndLevelFromActNo(mpHuman->getActMgrPtr()->getActionNo());
    }
    uDDOModel* v0_3 = mpModel;
    if (v0_3->getStateActionPtr()->mpCurrentState != nullptr) {
        const MtDTI& t0 = v0_3->getStateActionPtr()->mpCurrentState->getDTI();
        MT_CTSTR v0_1 = cStateActDodgeAction::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                uHuman* pHu = static_cast<uHuman*>(v0_3);
                cGeneralPoint* t1 = pHu->mpKeyCommand->mAttackLockOnTarget.mpPtr;
                cState* t2 = v0_3->getStateActionPtr()->mpCurrentState;
                static_cast<cStateActDodgeAction*>(t2)->resetInfo();
                if (t1 != nullptr) {
                    cStateActDodgeAction* pDodgeState = static_cast<cStateActDodgeAction*>(t2);
                    if (pDodgeState->mDodgeLockOnTarget.mRefIdx > -1) {
                        pDodgeState->mDodgeLockOnTarget.mpPtr = t1;
                    }
                    uDDOModel* t3 = t1->getDDOModelOwner();
                    if (t3 != nullptr) {
                        if (t3->getUnitParam() != 0) {
                            pDodgeState->mDodgeTargetUID = t3->getUnitParam();
                        }
                    }
                }
                return;
            }
        }
    }
}

MtObject* cHumanCustomDodgeAfterBase::MyDTI::newInstance() const {
    return new (16u) cHumanCustomDodgeAfterBase;
}

void cHumanCustomDodgeAfterBase::preInit() {
    cAction::preInit();
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getInputPtr()->mMoveInfo.type == 0) {
            if (pHu->getStateActionPtr()->mpCurrentState != nullptr && pHu->getStateActionPtr()->mpCurrentState->getDTI() == cStateActDodgeAction::DTI) {
                cStateActDodgeAction* pDodgeState = static_cast<cStateActDodgeAction*>(pHu->getStateActionPtr()->mpCurrentState);
                if (pDodgeState->isDodgeSuccess()) {
                    MtVector3 tpos = pDodgeState->getDodgeLockOnTargetPos();
                    if (tpos != MtVector3::Zero) {
                        mpModel->setFinalAimPos(mpModel->getWorldPos(), tpos, 3.0f);
                    }
                }
            }
        }
    }
}

void cHumanCustomDodgeAfterBase::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStaminaOutWalk::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaOutWalk;
}

void cHumanActStaminaOutWalk::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mOutTimer = 0.0f;
    uHuman* t2 = mpHuman;
    if (t2->mpContextPlayerInfo != nullptr) {
        if (t2->mpContextPlayerInfo->mCurrentJob_pri == 4) {
            t2->mpJob04->clearAllCircle();
            if (mpHuman->mMotion[0].mMotionNo != 0xFFFF) {
                f32 t3 = mpHuman->mMotion[0].getFrame();
                u32 t4 = mpHuman->convertJobCommonMotion(45u, true);
                mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, t3, 1.0f);
                f32 t5 = mpHuman->getComAdjustParam(51u);
                f32 t6 = mpHuman->getComAdjustParam(30u);
                mFinalSpeed = (t5 + t6) / 3.0f;
                mSpeed = mpHuman->getComAdjustParam(51u);
            } else {
                u32 t4 = mpHuman->convertJobCommonMotion(45u, true);
                mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, 0.0f, 1.0f);
                f32 t5 = mpHuman->getComAdjustParam(51u);
                f32 t6 = mpHuman->getComAdjustParam(30u);
                mFinalSpeed = (t5 + t6) / 3.0f;
                mSpeed = mpHuman->getComAdjustParam(51u);
            }
        } else {
            if (mpHuman->mMotion[0].mMotionNo != 0xFFFF) {
                f32 t3 = mpHuman->mMotion[0].getFrame();
                u32 t4 = t2->convertJobCommonMotion(45u, true);
                mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, t3, 1.0f);
                f32 t5 = mpHuman->getComAdjustParam(51u);
                f32 t6 = mpHuman->getComAdjustParam(30u);
                mFinalSpeed = (t5 + t6) / 3.0f;
                mSpeed = mpHuman->getComAdjustParam(51u);
            } else {
                u32 t4 = t2->convertJobCommonMotion(45u, true);
                mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, 0.0f, 1.0f);
                f32 t5 = mpHuman->getComAdjustParam(51u);
                f32 t6 = mpHuman->getComAdjustParam(30u);
                mFinalSpeed = (t5 + t6) / 3.0f;
                mSpeed = mpHuman->getComAdjustParam(51u);
            }
        }
    } else {
        if (mpHuman->mMotion[0].mMotionNo != 0xFFFF) {
            f32 t3 = mpHuman->mMotion[0].getFrame();
            u32 t4 = t2->convertJobCommonMotion(45u, true);
            mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, t3, 1.0f);
            f32 t5 = mpHuman->getComAdjustParam(51u);
            f32 t6 = mpHuman->getComAdjustParam(30u);
            mFinalSpeed = (t5 + t6) / 3.0f;
            mSpeed = mpHuman->getComAdjustParam(51u);
        } else {
            u32 t4 = t2->convertJobCommonMotion(45u, true);
            mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, 0.0f, 1.0f);
            f32 t5 = mpHuman->getComAdjustParam(51u);
            f32 t6 = mpHuman->getComAdjustParam(30u);
            mFinalSpeed = (t5 + t6) / 3.0f;
            mSpeed = mpHuman->getComAdjustParam(51u);
        }
    }
}

void cHumanActStaminaOutWalk::move() {
    cHumanActBase::move();
    u16 maxOutTime = static_cast<u16>(mpHuman->getComAdjustParam(31));
    mpModel->mObjStatus = 1;
    if (mpModel->isMaster() && mpHuman->getContextPlayerInfo() != nullptr) {
        u32 nowStamina = static_cast<u32>(mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri);
        u32 tireStamina = static_cast<u32>(mpHuman->getComAdjustParam(131));
        if (nowStamina > tireStamina) {
            endAction();
        }
    }
    switch (mRno0) {
    case 0:
        if (mSpeed > mFinalSpeed) {
            mSpeed -= mpHuman->getDeltaTime() * 0.5;
        } else if (mSpeed <= mFinalSpeed) {
            mRno0++;
        }
        break;
    case 1: {
        f32 frame = 0.0f;
        uModel::Motion* pMot = &mpHuman->mMotion[MOT_BASE];
        if (pMot->mMotionNo != 0xffff) {
            frame = pMot->getFrame();
        }
        u32 motNo = mpHuman->convertJobCommonMotion(46, true);
        mpModel->setDDOMotion(motNo, true, 1, 10.0f, frame, 1.0f);
        mFinalSpeed = mpHuman->getComAdjustParam(30);
        mRno0++;
        break;
    }
    case 2:
        if (mSpeed > mFinalSpeed) {
            mSpeed -= mpHuman->getDeltaTime() * 0.1;
        }
        mOutTimer += mpHuman->getDeltaTime();
        if (mOutTimer > maxOutTime) {
            mRno0++;
        }
        break;
    case 3:
        mpModel->getActionRequestPtr()->setEndAction(nHuman::ACT_STAMINA_REFRESH_FROM_DASH);
        mpModel->getActionRequestPtr()->reqEndAction();
        return;
    default:
        break;
    }
    if (mpModel->isMaster() && mpHuman->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
        cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
        f32 targetAngle = moveInfo.angle;
        mpModel->mVelocity = nDDOMath::calcVelocityXZ(mSpeed, targetAngle);
        mpModel->mVelocity *= moveInfo.speed;
        mpHuman->setMotionSpeed(MOT_BASE, moveInfo.speed);
        mpHuman->setFinalAngleY(targetAngle, 0.2f);
    } else if (!mpModel->isMaster()) {
        MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
        f32 targetAngle = nDDOMath::getTargetRadianY(targetPos, mpModel->getWorldPos());
        mpHuman->setFinalAngleY(targetAngle, 0.2f);
        mpModel->mVelocity = nDDOMath::calcVelocityXZ(mSpeed, targetAngle);
    }
}

void cHumanActStaminaOutWalk::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStaminaRefresh::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaRefresh;
}

void cHumanActStaminaRefresh::init() {
    cHumanActBase::init();
    mTime = 0.0f;
    mFlgUseStaminaItem = false;
    if (mpHuman != nullptr) {
        u32 motNo = mpHuman->convertJobCommonMotion(mpParam->getMotNo0(), true);
        mpModel->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
        if (mpHuman->mpKeyCommand != nullptr && mpHuman->mpKeyCommand->isActive()) {
            mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
        }
        mpHuman->getStaminaCtrl().requestExternalUpdate(1.0f, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12, cStaminaCtrl::PRIO_MIN);
    }
    if (mpHuman != nullptr) {
        const cContextPlayerInfo* pContextInfo = mpHuman->getContextPlayerInfo();
        if (pContextInfo != nullptr) {
            s32 level;
            s32 param;
            if (pContextInfo->checkAbility(nAbility::ABILITY_0218, level, param, 0)) {
                mTime += param;
            }
        }
    }
    if (mpHuman != nullptr && mpHuman->getJob() == nHuman::JOB_ID_04) {
        mpHuman->mpJob04->clearAllCircle();
    }
}

void cHumanActStaminaRefresh::move() {
    cHumanActBase::move();
    u16 refreshTime = static_cast<u16>(mpHuman->getComAdjustParam(32));
    mpHuman->mObjStatus |= 1;
    if (mpHuman->isStopStaminaRecoverFlg()) {
        mpHuman->setStopStaminaRecoverFlg(false);
    }
    if (!mFlgUseStaminaItem) {
        mFlgUseStaminaItem = mpHuman->isUseStaminaItem();
    }
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
        } else if (mpModel->isMaster()) {
            if (mFlgUseStaminaItem) {
                mRno0 = 2;
            }
        }
        break;
    case 1:
        mTime += mpHuman->getDeltaTime();
        if (mTime > refreshTime) {
            mRno0++;
        } else if (mpModel->isMaster()) {
            if (mFlgUseStaminaItem) {
                mRno0 = 2;
            }
        }
        break;
    case 2:
        mRno0++;
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_STAMINA_REFRESH_RCOVER);
            endAction();
        }
        break;
    }
}

void cHumanActStaminaRefresh::final() {
    if (mpHuman->isStopStaminaRecoverFlg()) {
        mpHuman->mStopStaminaRecoverFlg = false;
        this->cAction::final();
        uHuman* t0 = mpHuman;
        if (t0 != nullptr) {
            f32 t1 = t0->getComAdjustParam(1u);
            t0->setDefaultRotateSpeed(0.017453294f * t1);
            mpHuman->mIsBeforeAttackHit = false;
            mpHuman->mIsBeforeGuarded = false;
            mpHuman->mIsRecevedDamage = false;
            mpHuman->mCanNextCustmSkillLevel = false;
            if (mpHuman != nullptr) {
                mpHuman->mActionWorkFlag = false;
            }
        }
    } else {
        this->cAction::final();
        uHuman* t0 = mpHuman;
        if (t0 != nullptr) {
            f32 t1 = t0->getComAdjustParam(1u);
            t0->setDefaultRotateSpeed(0.017453294f * t1);
            mpHuman->mIsBeforeAttackHit = false;
            mpHuman->mIsBeforeGuarded = false;
            mpHuman->mIsRecevedDamage = false;
            mpHuman->mCanNextCustmSkillLevel = false;
            if (mpHuman != nullptr) {
                mpHuman->mActionWorkFlag = false;
            }
        }
    }
}

MtObject* cHumanActStaminaRecover::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaRecover;
}

void cHumanActStaminaRecover::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 48u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->mStaminaCtrl.mSleepRecover = true;
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    const cContextPlayerInfo* pContextInfo = mpHuman->getContextPlayerInfo();
    if (pContextInfo == nullptr) {
        return;
    }
    s32 level;
    s32 param;
    if (!pContextInfo->checkAbility(nAbility::ABILITY_0218, level, param, 1u)) {
        return;
    }
    mpModel->setMotionSpeed(0u, static_cast<float>(param) / 100.0f);
}

void cHumanActStaminaRecover::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActStaminaRecover::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStaminaOutLand::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaOutLand;
}

void cHumanActStaminaOutLand::init() {
    this->cHumanActBase::init();
    mTime = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 59u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->mStaminaCtrl.mSleepRecover = true;
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpHuman->mpJob04->clearAllCircle();
}

void cHumanActStaminaOutLand::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mStaminaCtrl.requestStopRecover();
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpHuman->isMaster()) {
                cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
                if (pPlInfo != nullptr) {
                    if (pPlInfo->isStaminaEmpty()) {
                        mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_STAMINA_REFRESH_FROM_FOOTWORK);
                        mpHuman->getActionRequestPtr()->reqEndAction();
                    }
                }
            }
            endAction();
        }
    }
}

void cHumanActStaminaOutLand::final() {
    mpHuman->mStaminaCtrl.mSleepRecover = true;
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActWallStop::MyDTI::newInstance() const {
    return new (16u) cHumanActWallStop;
}

void cHumanActWallStop::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 52u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActWallStop::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActHumitodomari::MyDTI::newInstance() const {
    return new (16u) cHumanActHumitodomari;
}

void cHumanActHumitodomari::init() {
    this->cHumanActBase::init();
    u32 t0 = mpHuman->convertJobCommonMotion(66u, true);
    mpModel->setDDOMotion(MOT_BASE, t0, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActHumitodomari::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActItemPickOutWait::MyDTI::newInstance() const {
    return new (16u) cHumanActItemPickOutWait;
}

void cHumanActItemPickOutWait::init() {
    this->cHumanActBase::init();
    if (mIsBeforeActDrawingSword) {
        this->cAction::mRno0 = 0;
        mpModel->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpModel->isMaster()) {
            mpHuman->setDrawingSword(false);
            cContextInterface::addCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(2));
        }
        mpHuman->actLimitItemMode(true);
    } else {
        this->cAction::mRno0 = 1;
        mpModel->setDDOMotion(MOT_BASE, 83u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    cContextInterface::addCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(2));
    mpHuman->onItemMode();
    mpHuman->changeCommandItemTbl();
    if (this->cAction::mRno0 != 1) {
        return;
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    sItemManager::cItemBag* t0 = sItemManager::getInstance()->getEnableUseItemStorage();
    if (t0 == nullptr) {
        return;
    }
    if (t0->sItemManager::cItemBag::checkItemReq<sPlayerManager>(mpHuman->getThrowItemUId(), 1u, &::sPlayerManager::callBackItemThrowCheck, static_cast<void*>(mpHuman)) != nullptr) {
        mpModel->getActionRequestPtr()->mEndAction = 185;
    } else {
        mpModel->getActionRequestPtr()->mEndAction = 190;
        mpHuman->getActionRequestPtr()->mEndActionReq = mpHuman->getActionRequestPtr()->mEndAction;
    }
}

void cHumanActItemPickOutWait::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            checkThrowItem();
            mpModel->setDDOMotion(nHuman::MOT_ITEM_WHIP_OUT_WAIT, true, 0, -1.0f, 0.0f, 1.0f);
            mpHuman->actLimitItemMode(false);
            mRno0++;
        }
        break;
    }
}

void cHumanActItemPickOutWait::final() {
    cHumanActBase::final();
    mpHuman->actLimitItemMode(false);
    if (mpHuman->getActMgrPtr()->getRequestActionNo() != nHuman::ACT_ITEM_WHIP_OUT) {
        mpHuman->offItemMode();
    }
}

MtObject* cHumanActItemPickOut::MyDTI::newInstance() const {
    return new (16u) cHumanActItemPickOut;
}

void cHumanActItemPickOut::init() {
    cHumanActBase::init();
    mpHuman->mObjStatus |= 1;
    mpModel->setDDOMotion(84, true, 0, -1.0f, 0.0f, 1.0f);
    if (mpHuman->isMaster()) {
        mpHuman->getContextInterface().setActFreeWork(mpHuman->getThrowItemId());
    } else {
        mpHuman->setThrowItemId(mpHuman->getContextInterface().getActFreeWork());
    }
    mpHuman->createItemOmModel();
    mpHuman->mpKeyCommand->setCommandTbl(3, ItemHoldCommand);
}

void cHumanActItemPickOut::move() {
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActItemThrowPre::MyDTI::newInstance() const {
    return new (16u) cHumanActItemThrowPre;
}

void cHumanActItemThrowPre::init() {
    this->cHumanActBase::init();
    if (mpActMgr->getActionNo() == 187) {
        mpModel->setDDOMotion(MOT_BASE, 565u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getActionRequestPtr()->mEndAction = 189;
    } else {
        mpModel->setDDOMotion(MOT_BASE, 563u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getActionRequestPtr()->mEndAction = 188;
    }
    uHuman* v0_0 = mpHuman;
    v0_0->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cHumanActItemThrowPre::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 8192;
    if (mpActMgr->getActionNo() == 187) {
        mpHuman->mObjStatus |= 2;
    } else {
        mpHuman->mObjStatus |= 1;
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            endAction();
        }
    }
}

MtObject* cHumanActItemThrow::MyDTI::newInstance() const {
    return new (16u) cHumanActItemThrow;
}

void cHumanActItemThrow::init() {
    cHumanActBase::init();
    if (mpActMgr->getActionNo() == nHuman::ACT_ITEM_THROW_AIR) {
        mpModel->setDDOMotion(565, false, 0, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initialize(mpHuman, 0, 9, true);
    } else {
        mpModel->setDDOMotion(563, false, 0, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->releaseItemModel();
    cpShlShotCtrl::cShlShotReqInfo info;
    if (mpHuman->isMaster()) {
        info.mPos = mpModel->getJointFromNo(8)->getWorldPos();
        const cGeneralPoint* plock = mpHuman->mpKeyCommand->getAttackLockOnTarget();
        if (plock) {
            f32 range = 0.52532196f;
            MtVector3 targetDir = nDDOMath::normalizeOwnerXZ(info.mTargetPos - info.mPos, *mpModel);
            if (mpHuman->getWorldMatrix(-1).m[2].normalizeFast().innerProduct(targetDir) > range) {
                info.mTargetPos = plock->mPos;
            } else {
                info.mTargetPos = mpHuman->getWorldPos() + mpHuman->getWorldMatrix(-1).m[2].normalizeFast() * 500.0f;
                info.mTargetPos.y += 150.0f;
            }
        } else {
            info.mTargetPos = mpHuman->getWorldPos() + mpHuman->getWorldMatrix(-1).m[2].normalizeFast() * 500.0f;
            info.mTargetPos.y += 150.0f;
        }
        info.mIsCalcDirTargetPos = true;
        rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(mpHuman->getThrowItemId());
        if (pItemParam) {
            info.mShotGroup = pItemParam->getAttackStatus();
        }
        info.mShotIndex = 0;
        info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(147));
    } else {
        info.mPos = mpHuman->getContextInterface().getShlPos(0);
        info.mTargetPos = mpHuman->getContextInterface().getShlTarget(0);
        info.mShotGroup = mpHuman->getContextInterface().getShlGroup(0);
        info.mShotIndex = 0;
        info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(mpHuman->getContextInterface().getShlNetSts(0)));
        info.mIsCalcDirTargetPos = true;
    }
    MtVector3 dir = nDDOMath::normalizeOwnerXZ(info.mTargetPos - info.mPos, *mpModel);
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->getEnableUseItemStorage();
    if (pItemBag && mpHuman->isMaster()) {
        MT_CTSTR UID = mpHuman->getThrowItemUId();
        pItemBag->useItemReq(UID, 1, &sPlayerManager::callBackItemThrowUseReq, mpHuman);
        mpHuman->offItemMode();
    }
}

void cHumanActItemThrow::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 8192;
    if (mpActMgr->getActionNo() == 189) {
        mJumpParamCtrl.updateParam(mpHuman);
        mpHuman->mObjStatus |= 2;
    } else {
        mpHuman->mObjStatus |= 1;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActItemFinish::MyDTI::newInstance() const {
    return new (16u) cHumanActItemFinish;
}

void cHumanActItemFinish::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 572u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->releaseItemModel();
    if (!mpHuman->isMaster()) {
        return;
    }
    mpHuman->offItemMode();
}

void cHumanActItemFinish::move() {
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActAltitudeFall::MyDTI::newInstance() const {
    return new (16u) cHumanActAltitudeFall;
}

void cHumanActAltitudeFall::init() {
    this->cHumanActBase::init();
    if ((mpHuman->mObjStatusOld & 8ul) != 0) {
        mIsBlow = true;
        mpHuman->mObjStatus = mpHuman->mObjStatus | 10ul;
    } else {
        mIsBlow = false;
        mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    }
    mpModel->setDDOMotion(MOT_BASE, 281u, true, 8u, 13.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initializeG(mpHuman, 0u, 2u);
}

void cHumanActAltitudeFall::move() {
    if (mIsBlow) {
        mpHuman->mObjStatus |= 10;
    } else {
        mpHuman->mObjStatus |= 2;
    }
    cHumanActBase::move();
    isActionMotionEnd(MOT_BASE);
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

MtObject* cHumanActAltitudeFallLand::MyDTI::newInstance() const {
    return new (16u) cHumanActAltitudeFallLand;
}

void cHumanActAltitudeFallLand::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    float t1 = -1.0f;
    float t2 = 1.0f;
    t0->setDDOMotion(MOT_BASE, 283u, true, 1u, t1, 0.0f, t2);
    this->cAction::mRno0 = 0;
    uDDOModel* t3 = mpModel;
    float t4 = -10.0f;
    const f32 t5 = MtVector3::AxisY.x;
    const f32 t6 = MtVector3::AxisY.y;
    const f32 t7 = MtVector3::AxisY.z;
    t3->mVelocity.x = t4 * t5;
    t3->mVelocity.y = t4 * t6;
    t3->mVelocity.z = t4 * t7;
    t3->mVelocity.pad_ = 0.0f;
    t3->mAcceleration = MtVector3::Zero;
    cpActionRequest* t11 = t3->getActionRequestPtr();
    t11->mFallAction = 26;
}

void cHumanActAltitudeFallLand::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpHuman->isDead()) {
                mpHuman->setEndDieAction();
            } else {
                setEndAction(148);
            }
            endAction();
        }
    }
}

MtObject* cHumanActSlipSlope::MyDTI::newInstance() const {
    return new (16u) cHumanActSlipSlope;
}

void cHumanActSlipSlope::init() {
    cHumanActBase::init();
    mpHuman->setIsAgainDash(false);
    mpHuman->setSlipSlope(true);
    if (mpHuman->getScrCollisionPtr() != nullptr) {
        mpHuman->getScrCollisionPtr()->onFlag(cpScrCollision::FLAG_NO_GROUND_ADJUST);
    }
    u32 paramNo = mpActMgr->getActParam()->getParam0();
    if (paramNo != 0) {
        mAjpSpeedIndex = 87;
        mAjpAccelIndex = 86;
        mAjpSpeedMaxIndex = 88;
        mAjpAdjustMoveIndex = 89;
    } else {
        mAjpSpeedIndex = 40;
        mAjpAccelIndex = 39;
        mAjpSpeedMaxIndex = 41;
        mAjpAdjustMoveIndex = 42;
    }
    mVel = MtVector3::AxisY * mpHuman->getComAdjustParam(mAjpSpeedIndex);
    mAcc = MtVector3::AxisY * mpHuman->getComAdjustParam(mAjpAccelIndex);
    mpHuman->setVelocity(MtVector3::Zero);
    mpHuman->setAcceleration(MtVector3::Zero);
    mDstQuat = mpHuman->getQuat();
    u32 motNo = mpHuman->convertJobCommonMotion(nHuman::MOT_SLIP_SLOPE_START, true);
    mpHuman->setDDOMotion(motNo, true, 1, -1.0f, 0.0f, 1.0f);
    mRno = 0;
    mLowestPosY = mpHuman->getPos().y;
    mLowestPosYCount = 0.0f;
}

void cHumanActSlipSlope::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    MtVector3 EstimatePos = mpHuman->getPos();
    MtLineSegment sg;
    sg.p0 = EstimatePos + MtVector3::AxisY * 100.0f;
    sg.p1 = EstimatePos - MtVector3::AxisY * 100.0f;
    MtVector3 SlipDir;
    MtVector3 TriNormal;
    sCollision::TriangleInfo tri;
    sCollision::Param param(0x7fffffff, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, 0, true);
    param.setCollisionTarget(1, mpHuman->getScrFilter(), 1, true);
    u32 hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &tri, param);
    if (hit != 0) {
        u32 attr;
        bool isCpScr = false;
        if (mpHuman->getScrCollisionPtr()->getScrHitInfoHit() & 2) {
            attr = mpHuman->getScrCollisionPtr()->getResultHit();
            isCpScr = true;
        } else {
            attr = tri.getAttribute();
        }
        if (attr & 0x180000) {
            if (isCpScr) {
                TriNormal = mpHuman->getScrCollisionPtr()->mHitNormal;
            } else {
                TriNormal = tri.getHitPlane().getNormal();
            }
            SlipDir = TriNormal;
            SlipDir.y = 0.0f;
            if (SlipDir.lengthSq() >= 0.01f) {
                MtMatrix SlopeMat;
                nDDOMath::calcRotateVectorYZ(SlopeMat, TriNormal, SlipDir);
                SlipDir = MtVector3(SlopeMat.m[2]);
                SlipDir = SlipDir.normalizeFast();
                f32 spd_max = mpHuman->getComAdjustParam(mAjpSpeedMaxIndex);
                f32 ip = SlipDir.innerProduct(mVel);
                ip = ip < 0.0f ? 0.0f : ip;
                ip = spd_max < ip ? spd_max : ip;
                f32 velLength = mVel.length();
                if (ip > velLength) {
                    mVel = SlipDir * ip;
                } else {
                    mVel = SlipDir * (spd_max < velLength ? spd_max : velLength);
                }
                mVel += mAcc * mpHuman->getDeltaTime();
                EstimatePos += mVel * mpHuman->getDeltaTime();
                mpHuman->setPos(EstimatePos);
                if (mpHuman->isMaster() && mpHuman->getInputPtr() != nullptr) {
                    if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                        f32 adjustSpeed = mpHuman->getComAdjustParam(mAjpAdjustMoveIndex);
                        MtVector3 vel = mpHuman->getInputPtr()->mMoveInfo.dir * adjustSpeed * mpHuman->getDeltaTime();
                        vel += mpHuman->getPos();
                        mpHuman->setPos(vel);
                    }
                }
            }
        }
    }
    sg.p0 = EstimatePos + MtVector3::AxisY * 100.0f;
    sg.p1 = EstimatePos - MtVector3::AxisY * 100.0f;
    hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &tri, param);
    if (hit == 0) {
        endActionNoSend();
    } else {
        u32 attr;
        if (mpHuman->getScrCollisionPtr()->getScrHitInfoHit() & 2) {
            attr = mpHuman->getScrCollisionPtr()->getResultHit();
        } else {
            attr = tri.getAttribute();
        }
        if (!(attr & 0x180000)) {
            endActionNoSend();
        }
    }
    if (mRno == 0 && isActionMotionEnd(MOT_BASE)) {
        u32 motNo = mpHuman->convertJobCommonMotion(nHuman::MOT_SLIP_SLOPE_LOOP, true);
        mpHuman->setDDOMotion(motNo, true, 1, -1.0f, 0.0f, 1.0f);
        ++mRno;
    }
}

void cHumanActSlipSlope::moveAfter() {
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mLowestPosY > mpHuman->mPos.y) {
        mLowestPosY = mpHuman->mPos.y;
        mLowestPosYCount = 0.0f;
    } else {
        mLowestPosYCount = mpHuman->getDeltaTime() + mLowestPosYCount;
        if (mLowestPosYCount >= 30.0f) {
            endAction();
        }
    }
}

void cHumanActSlipSlope::final() {
    cHumanActBase::final();
    mpHuman->setVelocity(mVel);
    if (mpHuman->getScrCollisionPtr() != nullptr) {
        mpHuman->getScrCollisionPtr()->offFlag(cpScrCollision::FLAG_NO_GROUND_ADJUST);
    }
}

MtObject* cHumanActSlipSlopeEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActSlipSlopeEnd;
}

void cHumanActSlipSlopeEnd::init() {
    uDDOModel* t0 = mpModel;
    f32 t1 = t0->mVelocity.x;
    mVel.x = t1;
    f32 t2 = t0->mVelocity.y;
    mVel.y = t2;
    f32 t3 = t0->mVelocity.z;
    mVel.z = t3;
    mVel.pad_ = 0.0f;
    this->cHumanActBase::init();
    cpActionManager* t5 = mpActMgr;
    const cActParam* t6 = t5->getActParam();
    const u32 t8 = t6->mParam0;
    if (t8 != 0) {
        mAjpDamping = 90;
        uHuman* t9 = mpHuman;
        u32 motNo = t9->convertJobCommonMotion(65u, true);
        uHuman* t10 = mpHuman;
        float t11 = -1.0f;
        float t12 = 1.0f;
        t10->setDDOMotion(MOT_BASE, motNo, true, 0u, t11, 0.0f, t12);
        uHuman* t13 = mpHuman;
        f32 t14 = mVel.x;
        t13->mVelocity.x = t14;
        f32 t15 = mVel.y;
        t13->mVelocity.y = t15;
        f32 t16 = mVel.z;
    } else {
        mAjpDamping = 43;
        uHuman* t9 = mpHuman;
        u32 motNo = t9->convertJobCommonMotion(65u, true);
        uHuman* t10 = mpHuman;
        float t11 = -1.0f;
        float t12 = 1.0f;
        t10->setDDOMotion(MOT_BASE, motNo, true, 0u, t11, 0.0f, t12);
        uHuman* t13 = mpHuman;
        f32 t14 = mVel.x;
        t13->mVelocity.x = t14;
        f32 t15 = mVel.y;
        t13->mVelocity.y = t15;
        f32 t16 = mVel.z;
    }
    mpHuman->mVelocity.z = mVel.z;
    mpHuman->mVelocity.pad_ = 0.0f;
}

void cHumanActSlipSlopeEnd::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
    f32 damping = mpHuman->getComAdjustParam(mAjpDamping);
    mpHuman->mVelocity = nDDOMath::accelerateXZ(mpHuman->mVelocity, damping * mpHuman->getDeltaTime());
}

void cHumanActSlipSlopeEnd::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActCatapult::MyDTI::newInstance() const {
    return new (16u) cHumanActCatapult;
}

void cHumanActCatapult::init() {
    this->cHumanActBase::init();
    mpHuman->mTouchType = nDDOModel::TOUCH_CATAPULT;
    if (mpHuman->getObjCollisionPtr() != nullptr) {
        mpHuman->getObjCollisionPtr()->createNodeFromIndex(15u, 7, false, 0xFFFFFFFFu);
    }
    mBaseMotNo = 54;
    mpHuman->setDDOMotion(MOT_BASE, 54u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActCatapult::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    u32 nowMotNo = mpHuman->getMotionNo(MOT_BASE);
    if (mBaseMotNo != nowMotNo) {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(mBaseMotNo, true, 0, -1.0f, 21.0f, 1.0f);
        }
    }
    if (mpHuman->isTrodden()) {
        mpHuman->mpRotateCtrl->setFinalAngleY(mpHuman->getTroddenAngleY(), -1.0f);
        mpHuman->setDDOMotion(nHuman::MOT_CATAPULT_WAIT_REACTION, true, 0, -1.0f, 0.0f, 1.0f);
        mpHuman->setTrodden(false);
    }
}

void cHumanActCatapult::final() {
    cHumanActBase::final();
    if (mpHuman->getObjCollisionPtr() != nullptr) {
        mpHuman->getObjCollisionPtr()->killNode(15, nHuman::COL_PROG_CATAPULT_CHECKED);
    }
    mpHuman->clearTouchType(nDDOModel::TOUCH_CATAPULT);
}

MtObject* cHumanActTouchActBase::MyDTI::newInstance() const {
    return new (16u) cHumanActTouchActBase;
}

void cHumanActTouchActBase::preInit() {
    this->cAction::preInit();
    if (!mpModel->isMaster()) {
        return;
    }
    if (!mpModel->mIsHuman) {
        return;
    }
    mpModel->setTarget(static_cast<uHuman*>(mpModel)->getLastTouchTarget());
}

void cHumanActTouchActBase::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 actNo = mpActMgr->getActionNo();
    if ((actNo - 208u) <= 31u) {
        if (((0x80003C03u >> ((actNo - 208u) & 31u)) & 1u) != 0) {
            uHuman* t0 = mpHuman;
            if (t0->isMaster()) {
                if (t0->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                }
            }
        }
    }
}

void cHumanActTouchActBase::final() {
    cHumanActBase::final();
    mpHuman->unLimitAutoRun();
    if (mpModel->isMaster() && mpModel->getTarget() != nullptr) {
        if (mpModel->getActionRequestPtr() != nullptr) {
            u32 nextAct = mpModel->getActMgrPtr()->getRequestActionNo();
            if (nextAct != nHuman::ACT_SIT_CHAIR_BEGIN && nextAct != nHuman::ACT_SIT_CHAIR_BEGIN_SUCCESS) {
                mpModel->setTarget(nullptr);
            }
        }
    }
    if (mpHuman->isMyPlayer()) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isTouchActEnableMenu()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->offTouchActEnableMenu();
        }
    }
}

void cHumanActTouchActBase::endItemMode(bool& isRecoverKey) {
    if (!cContextInterface::isCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(2))) {
        return;
    }
    mIsItemEndMode = true;
    mpHuman->releaseItemModel();
    mpHuman->setDDOMotion(MOT_BASE, 572u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
    if (mpHuman->isMaster()) {
        mpHuman->offItemMode();
    }
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    isRecoverKey = false;
}

MtObject* cHumanActTouchAct::MyDTI::newInstance() const {
    return new (16u) cHumanActTouchAct;
}

__attribute__((weak)) void cHumanActTouchAct::init() {
    DDON_STUB("cHumanActTouchAct::init")
    /* stub */
}

void cHumanActTouchAct::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    if (mpHuman->isMyPlayer()) {
        if (mpActMgr->getActionNo() - nHuman::ACT_SIT_CHAIR_BEGIN_SUCCESS <= 2u) {
            uPlayer* pPl = static_cast<uPlayer*>(mpHuman);
            pPl->setIsTargetIconOff(true);
        }
    }
    if (mpActMgr->getActionNo() == nHuman::ACT_SIT_CHAIR_END) {
        MtLineSegment sg;
        sg.p1 = mpHuman->getPos();
        sg.p0 = sg.p1;
        sg.p0.y += 50.0f;
        sg.p1 -= 50.0f;
        sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
        param.setCollisionTarget(1, mpHuman->getScrFilter(), 1, true);
        sCollision::TriangleInfo info;
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, param)) {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            f32 rate = pMot->getFrame() / (pMot->getFrameMax() * 0.5f);
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            MtVector3 pos = mpHuman->getPos();
            f32 moveY = info.hit_pos.y - mChairEndY;
            pos.y = mChairEndY + moveY * rate;
            mpHuman->setPos(pos);
        }
    }
    if (mIsHvaeItem) {
        judgeVisibleItem();
    }
    switch (mRno0) {
    case 0:
        if (!mIsItemEndMode) {
            if (mpHuman->getMotion(MOT_BASE)->getSequence(nHuman::SEQ_PAGE_SEQ_CNT) & (1 << nHuman::SEQ_SEQ_CNT1) || isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(mpModel->getActMgrPtr()->getActParam()->getParam0(), true, 1, -1.0f, 0.0f, 1.0f);
                mpHuman->recoverCommandTblList();
                mIsRecoverKey = true;
                mpHuman->setDrawingSword(false);
                mRno0++;
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                mRno0++;
                mpHuman->setDDOMotion(mpParam->getUParam0(), true, 1, -1.0f, 0.0f, 1.0f);
                mpHuman->recoverCommandTblList();
                mIsRecoverKey = true;
            }
        }
        break;
    case 1:
        mpHuman->setIsOmTiming(true);
        mRno0++;
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cHumanActTouchAct::final() {
    this->cHumanActTouchActBase::final();
    if (!mIsRecoverKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mpModItem != nullptr) {
        mpModItem->kill();
        mpModItem = nullptr;
    }
    if ((mpActMgr->getActionNo() - 219u) <= 2u) {
        mpHuman->mOldPos.x = mpHuman->mPos.x;
        mpHuman->mOldPos.y = mpHuman->mPos.y + 20.0f;
        mpHuman->mOldPos.z = mpHuman->mPos.z;
        mpHuman->mOldPos.pad_ = 0.0f;
        mpHuman->getScrCollisionPtr()->mIsSleep = false;
        mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
    }
}

MtObject* cHumanActTouchActLoop::MyDTI::newInstance() const {
    return new (16u) cHumanActTouchActLoop;
}

void cHumanActTouchActLoop::init() {
    cHumanActTouchActBase::init();
    if (mpModel->getActMgrPtr()->getActionNo() != nHuman::ACT_SIT_CHAIR_LOOP) {
        mpModel->mVelocity = MtVector3::AxisY * -10.0f;
        mpModel->mAcceleration = MtVector3::Zero;
    } else {
        mpModel->mVelocity = MtVector3::Zero;
        mpModel->mAcceleration = MtVector3::Zero;
    }
    mIsRecoverKey = true;
    u32 MotNo = mpParam->getParam0();
    if (MotNo != 0) {
        if (mpModel->getActMgrPtr()->getActionNo() == nHuman::ACT_SIT_CHAIR_LOOP ||
            mpModel->getActMgrPtr()->getActionNo() == nHuman::ACT_SIT_CHAIR_END ||
            mpModel->getActMgrPtr()->getActionNo() == nHuman::ACT_ONSEN_OUT) {
            if (mpHuman->getSex() != 0) {
                MotNo += 3;
            }
        }
        mpModel->setDDOMotion(MotNo, true, 1, -1.0f, 0.0f, 1.0f);
    }
    ++mRno0;
    if (mpParam->getFParam0() > 0.0f) {
        if (mpHuman->isBattleModel()) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB_CMN_PAY_SWORD, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0 = 0;
            mpHuman->backupCommandTblList();
            mpHuman->mpKeyCommand->setCommandTbl(1, nullptr);
            mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
            mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
            mIsRecoverKey = false;
        }
        endItemMode(mIsRecoverKey);
    }
    u32 actno = mpHuman->getActMgrPtr()->getActionNo();
    if (mpHuman->getTarget()) {
        switch (actno) {
        case nHuman::ACT_OPEN_DOOR:
        case nHuman::ACT_SIT_CHAIR_BEGIN_SUCCESS:
        case nHuman::ACT_SIT_CHAIR_END:
            return;
        case nHuman::ACT_SIT_CHAIR_LOOP:
            break;
        default:
            mpModel->setFinalAimPos(mpModel->getWorldPos(), mpHuman->getTarget()->getPos(), -1.0f);
            break;
        }
    }
    if (actno == nHuman::ACT_SIT_CHAIR_LOOP) {
        mpHuman->getScrCollisionPtr()->setSleep(true);
        mpHuman->getScrCollisionPtr()->onFlag(cpScrCollision::FLAG_NO_GROUND_ADJUST);
    }
}

void cHumanActTouchActLoop::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (mpHuman->isMyPlayer()) {
        if (mpActMgr->getActionNo() == nHuman::ACT_SIT_CHAIR_LOOP) {
            uPlayer* pPl = static_cast<uPlayer*>(mpHuman);
            pPl->setIsTargetIconOff(true);
            if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isMyRoomStage()) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(117, mpHuman, false);
            }
        }
    }
    switch (mRno0) {
    case 0:
        if (!mIsItemEndMode) {
            if (mpHuman->getMotion(MOT_BASE)->getSequence(nHuman::SEQ_PAGE_SEQ_CNT) & (1 << nHuman::SEQ_SEQ_CNT1) || isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(mpParam->getUParam0(), true, 1, -1.0f, 0.0f, 1.0f);
                mpHuman->setDrawingSword(false);
                mRno0++;
                mpHuman->recoverCommandTblList();
                mIsRecoverKey = true;
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                mRno0++;
                mpHuman->setDDOMotion(mpParam->getUParam0(), true, 1, -1.0f, 0.0f, 1.0f);
                mpHuman->recoverCommandTblList();
                mIsRecoverKey = true;
            }
        }
        break;
    case 1:
        mpHuman->setIsOmTiming(true);
        mRno0++;
        break;
    }
}

void cHumanActTouchActLoop::final() {
    if (!mIsRecoverKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mpActMgr->getActionNo() == 220) {
        mpHuman->mOldPos.x = mpHuman->mPos.x;
        mpHuman->mOldPos.y = mpHuman->mPos.y + 20.0f;
        mpHuman->mOldPos.z = mpHuman->mPos.z;
        mpHuman->mOldPos.pad_ = 0.0f;
        mpHuman->getScrCollisionPtr()->mIsSleep = false;
        mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
    }
    this->cHumanActTouchActBase::final();
}

MtObject* cHumanActOnsenIn::MyDTI::newInstance() const {
    return new (16u) cHumanActOnsenIn;
}

void cHumanActOnsenIn::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    u32 motNo = mpParam->getUParam0();
                    if (mpHuman->mSex != 0) {
                        mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
                    }
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    u32 motNo = mpParam->getUParam0();
                    if (mpHuman->mSex != 0) {
                        mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                u32 motNo = mpParam->getUParam0();
                if (mpHuman->mSex != 0) {
                    mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
                }
            }
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            u32 motNo = mpParam->getUParam0();
            if (mpHuman->mSex != 0) {
                mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
            } else {
                mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
            }
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        u32 motNo = mpParam->getUParam0();
        if (mpHuman->mSex != 0) {
            mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cHumanActOnsenIn::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            u32 motNo = mpParam->getUParam0();
            if (mpHuman->mSex != 0) {
                motNo += 4;
            } else {
                motNo += 1;
            }
            mpHuman->setDDOMotion(MOT_BASE, motNo, true, 0, -1.0f, 0.0f, 1.0f);
            if (mpHuman->getStateActionPtr() != nullptr) {
                cStateActSittingChair* pState = static_cast<cStateActSittingChair*>(mpHuman->getStateActionPtr()->mpCurrentState);
                if (pState != nullptr) {
                    pState->setKeyCommad();
                }
            }
            mRno0++;
        }
    }
}

MtObject* cHumanActWeatherForecast::MyDTI::newInstance() const {
    return new (16u) cHumanActWeatherForecast;
}

void cHumanActWeatherForecast::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
            }
            mpHuman->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            mpHuman->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        mpHuman->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cHumanActWeatherForecast::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            u32 motNo = mpParam->getUParam0() + 1;
            mpHuman->setDDOMotion(MOT_BASE, motNo, true, 0, -1.0f, 0.0f, 1.0f);
            mpHuman->setIsOmTiming(true);
            if (mpHuman->getStateActionPtr() != nullptr) {
                cStateActSittingChair* pState = static_cast<cStateActSittingChair*>(mpHuman->getStateActionPtr()->mpCurrentState);
                if (pState != nullptr) {
                    pState->setKeyCommad();
                }
            }
            mRno0++;
        }
    }
}

MtObject* cHumanActStaminaRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaRescue;
}

void cHumanActStaminaRescue::preInit() {
    this->cAction::preInit();
    if (mpModel->isMaster()) {
        if (mpModel->mIsHuman) {
            mpModel->setTarget(static_cast<uHuman*>(mpModel)->getLastTouchTarget());
        }
    }
    if (!mpModel->isMaster()) {
        return;
    }
    cContextInterface::setActFreeWork(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, 0u);
}

void cHumanActStaminaRescue::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
            }
            mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cHumanActStaminaRescue::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActOcdRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActOcdRescue;
}

void cHumanActOcdRescue::preInit() {
    this->cAction::preInit();
    if (mpModel->isMaster()) {
        if (mpModel->mIsHuman) {
            mpModel->setTarget(static_cast<uHuman*>(mpModel)->getLastTouchTarget());
        }
    }
    if (!mpModel->isMaster()) {
        return;
    }
    cContextInterface::setActFreeWork(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, 1u);
}

void cHumanActOcdRescue::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    uDDOModel* pTgt = mpModel->getTarget();
                    if (pTgt != nullptr) {
                        if (pTgt->mIsHuman) {
                            cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                            if (pOcd != nullptr) {
                                if (!pOcd->isOcdActive(4100u)) {
                                    if (pOcd->isOcdActive(4099u)) {
                                        mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                    } else {
                                        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                                    }
                                } else {
                                    mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                }
                            }
                        }
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    uDDOModel* pTgt = mpModel->getTarget();
                    if (pTgt != nullptr) {
                        if (pTgt->mIsHuman) {
                            cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                            if (pOcd != nullptr) {
                                if (!pOcd->isOcdActive(4100u)) {
                                    if (pOcd->isOcdActive(4099u)) {
                                        mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                    } else {
                                        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                                    }
                                } else {
                                    mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                }
                            }
                        }
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                uDDOModel* pTgt = mpModel->getTarget();
                if (pTgt != nullptr) {
                    if (pTgt->mIsHuman) {
                        cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                        if (pOcd != nullptr) {
                            if (!pOcd->isOcdActive(4100u)) {
                                if (pOcd->isOcdActive(4099u)) {
                                    mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                } else {
                                    mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                                }
                            } else {
                                mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                            }
                        }
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
            }
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            uDDOModel* pTgt = mpModel->getTarget();
            if (pTgt != nullptr) {
                if (pTgt->mIsHuman) {
                    cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                    if (pOcd != nullptr) {
                        if (!pOcd->isOcdActive(4100u)) {
                            if (pOcd->isOcdActive(4099u)) {
                                mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                            } else {
                                mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                            }
                        } else {
                            mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    }
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr) {
            if (pTgt->mIsHuman) {
                cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                if (pOcd != nullptr) {
                    if (!pOcd->isOcdActive(4100u)) {
                        if (pOcd->isOcdActive(4099u)) {
                            mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                        } else {
                            mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
            }
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cHumanActOcdRescue::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActErosionRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActErosionRescue;
}

void cHumanActErosionRescue::init() {
    cHumanActTouchActBase::init();
    mpModel->mVelocity = MtVector3::Zero;
    mpModel->setDDOMotion(nHuman::MOT_EROSION_RESCUE_00, true, 1, -1.0f, 0.0f, 1.0f);
    mpHuman->setErosionIsRescuing(true);
    mpHuman->getActionRequestPtr()->setFallAction(-1);
    mMovePoint = mpHuman->getWorldPos();
    mNowCount = 0.0f;
    StartPoint = mpModel->getWorldPos();
    mWaitFrame = 0.0f;
    uDDOModel* pTgt = mpHuman->getTarget();
    if (pTgt != nullptr && pTgt->getActMgrPtr() != nullptr && pTgt->isHuman()) {
        mpModel->setFinalAimPos(mpHuman->getWorldPos(), pTgt->getWorldPos(), -1.0f);
        uHuman* pHu = static_cast<uHuman*>(pTgt);
        MtVector3 vec = StartPoint - pHu->getWorldPos();
        if (vec.length() > 0.001f) {
            mMovePoint = pHu->getWorldPos() + vec.normalize() * 150.0f;
            if (!checkScrPos()) {
                mMovePoint = mpHuman->getWorldPos();
            }
        }
        if (mpHuman->isMaster() && pTgt->isMaster()) {
            pTgt->callbackRescue(mpHuman->getUnitParam(), 13);
        }
    }
}

void cHumanActErosionRescue::move() {
    const f32 MAX_WAIT = 8.0f;
    cHumanActBase::move();
    mpModel->mObjStatus = 1;
    mpModel->mVelocity = MtVector3::Zero;
    mWaitFrame += sMain::getInstance()->getDeltaTime();
    
    switch (mRno1) {
    case 0: {
        uDDOModel* pTgt = mpHuman->getTarget();
        if (pTgt && pTgt->getActMgrPtr() && pTgt->isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(pTgt);
            if (mWaitFrame > MAX_WAIT) {
                StartPoint = mpModel->getWorldPos();
                MtVector3 vec = StartPoint - pHu->getWorldPos();
                if (vec.length() > 0.001f) {
                    mMovePoint = pHu->getWorldPos() + vec.normalize() * 150.0f;
                    if (!checkScrPos()) {
                        mMovePoint = mpHuman->getWorldPos();
                    }
                    mpModel->setFinalAimPos(mpHuman->getWorldPos(), pHu->getWorldPos(), -1.0f);
                    mRno1++;
                }
            } else {
                MtVector3 setpos = mMovePoint - StartPoint;
                setpos.x /= MAX_WAIT;
                setpos.y /= MAX_WAIT;
                setpos.z /= MAX_WAIT;
                mpModel->setPos(StartPoint + setpos * mWaitFrame);
                mpModel->setFinalAimPos(mpHuman->getWorldPos(), pHu->getWorldPos(), -1.0f);
            }
        }
        break;
    }
    case 1:
        if (mNowCount >= MAX_WAIT) {
            mRno1++;
        }
        mNowCount += sMain::getInstance()->getDeltaTime();
        break;
    }
    
    switch (mRno0) {
    case 0:
        if (checkRescueEnd()) {
            mRno0++;
        }
        break;
    case 1:
        mpModel->setDDOMotion(nHuman::MOT_EROSION_RESCUE_01, true, 0, -1.0f, 0.0f, 1.0f);
        mRno0++;
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

bool cHumanActErosionRescue::checkRescueEnd() {
    if (mpHuman->isMaster()) {
        uDDOModel* pTgt = mpHuman->getTarget();
        if (pTgt == nullptr) {
            return true;
        }
        if (!pTgt->isHuman()) {
            return true;
        }
        uHuman* pHu = static_cast<uHuman*>(pTgt);
        if (cContextInterface::isSessionLost(pHu->getContextInst())) {
            return true;
        }
        bool isActEnd = false;
        u32 targetNowAct = nHumanActUtility::getActionNo(*pHu);
        if (mWaitFrame <= 30.0f) {
            if (targetNowAct == nHuman::ACT_WALK || targetNowAct == nHuman::ACT_CATCH_FAILED_LAND || targetNowAct == nHuman::ACT_EROSION_TOUCH_REACTION || pHu->isFootWork()) {
                isActEnd = true;
            }
        } else {
            if (targetNowAct == nHuman::ACT_EROSION_TOUCH_REACTION) {
                isActEnd = true;
            }
        }
        if (!isActEnd) {
            return true;
        }
        if (mWaitFrame > 30.0f) {
            MtVector3 targetPos1 = mpHuman->getWorldPos();
            MtVector3 targetPos2 = pHu->getWorldPos();
            targetPos1.y = targetPos2.y = 0.0f;
            if ((targetPos1 - targetPos2).length() > 350.0f) {
                return true;
            }
            if (pHu->getStateLivePtr() == nullptr || pHu->getStateLivePtr()->getStateNo() != cState::STATE_ALIVE) {
                return true;
            }
        }
    }
    return false;
}

void cHumanActErosionRescue::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mMovePoint.x = offset.x + mMovePoint.x;
    mMovePoint.y = offset.y + mMovePoint.y;
    mMovePoint.z = offset.z + mMovePoint.z;
    StartPoint.x = offset.x + StartPoint.x;
    StartPoint.y = offset.y + StartPoint.y;
    StartPoint.z = offset.z + StartPoint.z;
}

void cHumanActErosionRescue::final() {
    this->cHumanActTouchActBase::final();
    if (mpActMgr->mRequestActNo != 395) {
        if (mpModel->isMaster()) {
            mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
        }
    }
    mpHuman->mIsErosionRescuing = false;
}

MtObject* cHumanActReceiveErosionRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActReceiveErosionRescue;
}

void cHumanActReceiveErosionRescue::preInit() {
    this->cAction::preInit();
    uHuman* pHu = static_cast<uHuman*>(mpModel);
    if (pHu == nullptr) {
        return;
    }
    if (!pHu->uDDOModel::mIsHuman) {
        return;
    }
    pHu->mIsReceiveErosionRescue = true;
    pHu->setupErosionRescue();
}

void cHumanActReceiveErosionRescue::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 136u, false, 0u, -1.0f, 0.0f, 1.0f);
    uDDOModel* t0 = mpModel;
    if (t0->isMaster()) {
        if (t0->mIsPlayer) {
            static_cast<sGUIExt*>(sGUI::getInstance())->startTextHud(60u, 0xFFFFFFFFu);
        }
    }
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
}

void cHumanActReceiveErosionRescue::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (mpHuman->checkSetErosionTouch()) {
        mpHuman->setTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->getOcdCtrlPtr() != nullptr && !mpHuman->isNowErosion()) {
            mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_EROSION_TOUCH_REACTION_END);
            endAction();
        }
    }
    if (mpHuman->isMaster() && mpHuman->getInputPtr() != nullptr) {
        if (!mpHuman->isReceiveErosionRescue()) {
            if (mpHuman->getNeedErosionRespawnTime() >= 1000.0f) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_EROSION_TOUCH_REACTION_SUCCESS);
            } else {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_EROSION_TOUCH_REACTION_END);
            }
            endAction();
        }
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_JUMP, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
            if (mpHuman->getInputPtr()->mBtnInfo.trg.jump) {
                if (mpHuman->checkEnableMenuUIAct()) {
                    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_EROSION_TOUCH_REACTION_END);
                    endAction();
                }
            }
        }
    }
}

void cHumanActReceiveErosionRescue::final() {
    cHumanActBase::final();
    mpHuman->recoverCommandTblList();
    if (sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        if (mpHuman->getTouchType() == nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
            mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
        }
    }
    if (mpModel->isMyPlayer()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
    }
}

MtObject* cHumanActReceiveErosionRescueEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActReceiveErosionRescueEnd;
}

void cHumanActReceiveErosionRescueEnd::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    if (mpActMgr->getActionNo() == 393) {
        mpModel->setDDOMotion(MOT_BASE, 341u, false, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(MOT_BASE, 48u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    mpHuman->mIsReceiveErosionRescue = false;
}

void cHumanActReceiveErosionRescueEnd::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActPutLever::MyDTI::newInstance() const {
    return new (16u) cHumanActPutLever;
}

__attribute__((weak)) void cHumanActPutLever::init() {
    DDON_STUB("cHumanActPutLever::init")
    /* stub */
}

void cHumanActPutLever::move() {
    const f32 MAX_TIME = 80.0f;
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (!mpHuman->getTarget()) {
        endAction();
    }
    const MtRayY ray(mpHuman->getWorldPos() + MtVector3(0.0f, 180.0f, 0.0f), -1.0f);
    sCollision::TriangleInfo info;
    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    param.setCollisionTarget(1, 0x20070101, 1, true);
    if (!sCollision::getInstance()->findIntersection(ray, info, param)) {
        endAction();
    }
    switch (mRno0) {
    case 0:
        if (!mIsItemEndMode) {
            if ((mpHuman->getMotion(MOT_BASE)->getSequence(1) & 0x20000) || isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(4, true, 0, -1.0f, 0.0f, 1.0f);
                mRno0++;
            }
        } else if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            mpHuman->setDDOMotion(4, true, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 1: {
        mTimer += sMain::getInstance()->getDeltaTime();
        if (mTimer > MAX_TIME) {
            mpHuman->getActionRequestPtr()->setEndAction(0);
            endAction();
        }
        mpModel->setDDOMotion(3, false, 1, 10.0f, 0.0f, 1.0f);
        f32 speed = 3.0f;
        mpHuman->setFinalAimPos(mpHuman->getWorldPos(), mMovePoint, 5.0f);
        mpHuman->setVelocity(mpHuman->getFinalQuat().getDirection() * speed);
        mMovePoint.y = 0.0f;
        MtVector3 tpos = mpHuman->getPos();
        tpos.y = 0.0f;
        if ((mMovePoint - tpos).length() < 6.0f) {
            mRno0++;
            cStateActPutLever* pState = nullptr;
            if (mpHuman->getStateActionPtr()) {
                pState = static_cast<cStateActPutLever*>(mpHuman->getStateActionPtr()->mpCurrentState);
            }
            if (pState && !mIsItemEndMode) {
                pState->setKeyCommad();
            }
            mpModel->setVelocity(MtVector3::AxisY * -10.0f);
            mpModel->setAcceleration(MtVector3::Zero);
            if (mIsLeft) {
                mpHuman->setDDOMotion(nHuman::MOT_PUT_LEVER_LEFT, true, 0, -1.0f, 0.0f, 1.0f);
            } else {
                mpHuman->setDDOMotion(nHuman::MOT_PUT_LEVER_RIGHT, true, 0, -1.0f, 0.0f, 1.0f);
            }
            mpHuman->setIsOmTiming(true);
            if (mpHuman->getTarget()) {
                uDDOModel* pTag = mpHuman->getTarget();
                if (pTag) {
                    mpHuman->setFinalAimPos(mpHuman->getWorldPos(), pTag->getWorldPos(), 10.0f);
                }
            }
        }
        break;
    }
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cHumanActPutLever::final() {
    uDDOModel* pTgt = mpHuman->getTarget();
    if (pTgt != nullptr) {
        mpHuman->setFinalAimPos(mpHuman->getWorldPos(), pTgt->getWorldPos(), 10.0f);
    }
    if (mIsItemEndMode) {
        mpHuman->recoverCommandTblList();
    }
    cHumanActTouchActBase::final();
}

MtObject* cHumanActSitChairBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActSitChairBegin;
}

void cHumanActSitChairBegin::preInit() {
    this->cAction::preInit();
    if (!mpModel->isMaster()) {
        return;
    }
    if (!mpModel->mIsHuman) {
        return;
    }
    mpModel->setTarget(static_cast<uHuman*>(mpModel)->getLastTouchTarget());
}

void cHumanActSitChairBegin::init() {
    cHumanActTouchActBase::init();
    mpModel->mVelocity = MtVector3::AxisY * -10.0f;
    mpModel->mAcceleration = MtVector3::Zero;
    mMovePoint = mpHuman->getWorldPos() - nDDOMath::normalizeOwnerXZ(mpHuman->getWorldPos(), *mpHuman);
    const f32 chairDistance = 40.0f;
    mpHuman->setDDOMotion(0, true, 0, -1.0f, 0.0f, 1.0f);
    uDDOModel* pTgt = mpHuman->getTarget();
    if (pTgt != nullptr) {
        mMovePoint = pTgt->getWorldPos();
        mMovePoint += pTgt->getWorldMatrix(-1).m[2].normalize() * chairDistance;
    }
    mRno0++;
    if (mpHuman->isBattleModel()) {
        mpHuman->setDDOMotion(1025, true, 0, -1.0f, 0.0f, 1.0f);
        mpHuman->setDrawingSword(false);
        mRno0 = 0;
    }
    mTimer = 0.0f;
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(1, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
}

void cHumanActSitChairBegin::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (mRno0 <= 1) {
        const MtRayY ray(mpHuman->getWorldPos(), -1.0f);
        sCollision::TriangleInfo info;
        sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
        param.setCollisionTarget(1, 0x20070101, 1, true);
        if (!sCollision::getInstance()->findIntersection(ray, info, param)) {
            mpHuman->getActionRequestPtr()->setEndAction(0);
            endAction();
        }
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->getTarget() == nullptr) {
            mpHuman->getActionRequestPtr()->setEndAction(0);
            endAction();
            mRno0 = 3;
        }
    }
    switch (mRno0) {
    case 0:
        if ((mpHuman->getSequence(1, MOT_BASE) & 0x20000) != 0 || isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 4, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 1:
        mTimer += mpHuman->getDeltaTime();
        if (mTimer > 80.0f) {
            mpHuman->getActionRequestPtr()->setEndAction(0);
            endAction();
        }
        mpModel->setDDOMotion(3, false, 1, 10.0f, 0.0f, 1.0f);
        {
            f32 speed = 4.0f;
            mpHuman->setFinalAimPos(mpHuman->getWorldPos(), mMovePoint, 1.0f);
            mpHuman->mVelocity = mpHuman->getFinalQuat().getDirection() * speed;
            MtVector3 tpos(mpHuman->mPos);
            tpos.y = 0.0f;
            if (nDDOMath::getLengthXZ(mMovePoint, tpos) <= 11.0f) {
                mRno0++;
                mpHuman->setIsOmTiming(true);
                mpModel->mVelocity = MtVector3::Zero;
                mpModel->mAcceleration = MtVector3::Zero;
                MtVector3 pos(mMovePoint);
                pos.y = mpHuman->mPos.y;
                mpHuman->setPos(pos);
                mSitStartPosY = mMovePoint.y;
                mpHuman->getScrCollisionPtr()->setSleep(true);
                mpHuman->getScrCollisionPtr()->onFlag(2);
            }
        }
        break;
    case 2:
        if (mpHuman->isMaster()) {
            mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_SIT_CHAIR_BEGIN_SUCCESS);
            endAction();
        }
        mRno0++;
        break;
    }
}

void cHumanActSitChairBegin::final() {
    this->cHumanActTouchActBase::final();
    mpHuman->recoverCommandTblList();
    mpHuman->mOldPos.x = mpHuman->mPos.x;
    mpHuman->mOldPos.y = mpHuman->mPos.y + 15.0f;
    mpHuman->mOldPos.z = mpHuman->mPos.z;
    mpHuman->mOldPos.pad_ = 0.0f;
    mpHuman->getScrCollisionPtr()->mIsSleep = false;
    mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
}

MtObject* cHumanActSitChairSuccess::MyDTI::newInstance() const {
    return new (16u) cHumanActSitChairSuccess;
}

void cHumanActSitChairSuccess::init() {
    cHumanActTouchAct::init();
    u32 motNo = nHuman::MOT_SIT_CHAIR_BEGIN;
    if (mpHuman->getSex() != 0) {
        motNo = nHuman::MOT_SIT_CHAIR_BEGIN_WO;
    }
    mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    uDDOModel* pTgt = mpHuman->getTarget();
    if (pTgt != nullptr) {
        mpHuman->setFinalDir(MtVector3(pTgt->getWorldMatrix(-1).m[2].normalize()), -1.0f);
        mSitStartPosY = pTgt->mPos.y;
    } else {
        mSitStartPosY = mpHuman->mPos.y;
    }
    mpHuman->getScrCollisionPtr()->setSleep(true);
    mpHuman->getScrCollisionPtr()->onFlag(cpScrCollision::FLAG_NO_GROUND_ADJUST);
}

void cHumanActSitChairSuccess::move() {
    this->cHumanActTouchAct::move();
    f32 t0 = mpHuman->mMotion[0].getFrame();
    f32 t1 = mpHuman->mMotion[0].getFrameMax();
    f32 t2 = mpHuman->mPos.x;
    f32 t3 = mpHuman->mPos.z;
    f32 t4 = mpHuman->getHeightScaleRate();
    f32 t5 = mSitStartPosY;
    mpHuman->mPos.x = t2;
    mpHuman->mPos.y = t5 + ((-10.0f * t4) * (!((t0 / (t1 * 0.5f)) > 1.0f) ? (t0 / (t1 * 0.5f)) : 1.0f));
    mpHuman->mPos.z = t3;
    mpHuman->mPos.pad_ = 0.0f;
}

void cHumanActSitChairSuccess::final() {
    this->cHumanActTouchActBase::final();
    if (!mIsRecoverKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mpModItem != nullptr) {
        mpModItem->kill();
        mpModItem = nullptr;
        u32 t0 = mpActMgr->getActionNo();
        uHuman* t1 = mpHuman;
        f32 t2 = t1->mPos.x;
        if ((t0 - 219u) <= 2u) {
            f32 t3 = t1->mPos.z;
            t1->mOldPos.x = t2;
            t1->mOldPos.y = t1->mPos.y + 20.0f;
            t1->mOldPos.z = t3;
            t1->mOldPos.pad_ = 0.0f;
            t1->getScrCollisionPtr()->mIsSleep = false;
            t1->getScrCollisionPtr()->mFlag = t1->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
            f32 t5 = t1->getHeightScaleRate();
            f32 t6 = mSitStartPosY;
            mpHuman->mPos.x = t2;
            mpHuman->mPos.y = t6 + (-10.0f * t5);
            mpHuman->mPos.z = t3;
            mpHuman->mPos.pad_ = 0.0f;
            mpHuman->getScrCollisionPtr()->mIsSleep = false;
            mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        } else {
            f32 t4 = t1->mPos.z;
            f32 t5 = t1->getHeightScaleRate();
            f32 t6 = mSitStartPosY;
            mpHuman->mPos.x = t2;
            mpHuman->mPos.y = t6 + (-10.0f * t5);
            mpHuman->mPos.z = t4;
            mpHuman->mPos.pad_ = 0.0f;
            mpHuman->getScrCollisionPtr()->mIsSleep = false;
            mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        }
    } else {
        u32 t0 = mpActMgr->getActionNo();
        uHuman* t1 = mpHuman;
        f32 t2 = t1->mPos.x;
        if ((t0 - 219u) <= 2u) {
            f32 t3 = t1->mPos.z;
            t1->mOldPos.x = t2;
            t1->mOldPos.y = t1->mPos.y + 20.0f;
            t1->mOldPos.z = t3;
            t1->mOldPos.pad_ = 0.0f;
            t1->getScrCollisionPtr()->mIsSleep = false;
            t1->getScrCollisionPtr()->mFlag = t1->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
            f32 t5 = t1->getHeightScaleRate();
            f32 t6 = mSitStartPosY;
            mpHuman->mPos.x = t2;
            mpHuman->mPos.y = t6 + (-10.0f * t5);
            mpHuman->mPos.z = t3;
            mpHuman->mPos.pad_ = 0.0f;
            mpHuman->getScrCollisionPtr()->mIsSleep = false;
            mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        } else {
            f32 t4 = t1->mPos.z;
            f32 t5 = t1->getHeightScaleRate();
            f32 t6 = mSitStartPosY;
            mpHuman->mPos.x = t2;
            mpHuman->mPos.y = t6 + (-10.0f * t5);
            mpHuman->mPos.z = t4;
            mpHuman->mPos.pad_ = 0.0f;
            mpHuman->getScrCollisionPtr()->mIsSleep = false;
            mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        }
    }
}

MtObject* cHumanActWarpBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActWarpBegin;
}

void cHumanActWarpBegin::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    mIsRecoverKey = true;
    mpHuman->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
    if (mpHuman->isBattleModel()) {
        mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
        this->cAction::mRno0 = 0;
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mIsRecoverKey = false;
    }
    mIsVisi = false;
    mEndTimer = 0;
    sShlManager::getInstance()->deleteShlFromOwner(static_cast<uDDOModel*>(mpHuman));
    mpHuman->mIsCanShlConst = false;
}

void cHumanActWarpBegin::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    mpHuman->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_RIM_WARP);
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(mpParam->getUParam0(), true, 1, -1.0f, 0.0f, 1.0f);
            mpHuman->recoverCommandTblList();
            mIsRecoverKey = true;
            mpHuman->setDrawingSword(false);
            mRno0++;
        }
        break;
    case 1: {
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
        sEffectExt::EfcParam param;
        s32 jointno = -1;
        rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(0, 0);
        if (pProParam != nullptr) {
            jointno = pProParam->getJointNo();
        }
        param.setParent(mpHuman, jointno);
        mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x100, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 0, 0, param, mpHuman);
        mRno0++;
        break;
    }
    case 2:
        if (mpHuman->getMotion(MOT_BASE)->getFrame() > 10.0f) {
            mpHuman->requestOutline(10);
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setIsOmTiming(true);
            mRno0++;
            mpHuman->getActionRequestPtr()->setEndAction(-1);
            endActionNoSend();
        }
        break;
    case 3:
        mEndTimer += sMain::getInstance()->getDeltaTime();
        if (mEndTimer >= 151) {
            endAction();
        }
        break;
    }
    if (mRno0 != 0 && !mIsVisi && nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT1, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
        mpHuman->setVanishEffect(nHuman::VANISH_EFFECT_WARP_MOVE);
        mMode = mpHuman->getDrawMode();
        mpHuman->setDrawMode(0);
        mIsVisi = true;
        mpHuman->setIsTouchTypeNone(true);
        mpHuman->offDDOModelFlag(1);
        mpHuman->setIsForceEndTraceAutoRun(true);
    }
}

void cHumanActWarpBegin::final() {
    cHumanActBase::final();
    if (!mIsRecoverKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mIsVisi) {
        mpHuman->setDrawMode(mMode);
        mpHuman->setIsTouchTypeNone(false);
        mpHuman->onDDOModelFlag(1);
        mpHuman->setIsForceEndTraceAutoRun(false);
    }
    mpHuman->onCanShlConst();
}

MtObject* cHumanActWarpEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActWarpEnd;
}

void cHumanActWarpEnd::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    const cActParam* pParam = mpModel->getActMgrPtr()->getActParam();
    if (pParam != nullptr) {
        mpModel->setDDOMotion(MOT_BASE, pParam->getParam0(), true, 4u, -1.0f, 0.0f, 1.0f);
    }
    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
    if (!mpHuman->isBattleModel()) {
        return;
    }
    mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
}

void cHumanActWarpEnd::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(mpModel->getActMgrPtr()->getActParam()->getParam0(), true, 1, -1.0f, 0.0f, 1.0f);
            if (mpHuman->isMaster()) {
                mpHuman->setDrawingSword(false);
            }
            mRno0++;
        }
        break;
    case 1:
        {
            mpHuman->setIsOmTiming(true);
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
            sEffectExt::EfcParam param;
            s32 jointno = -1;
            rEffectProvider::EffectParam* pParam = pEpv->getEffectInfo()->getEffectParam(0, 1);
            if (pParam != nullptr) {
                jointno = pParam->getJointNo();
            }
            param.setParent(mpHuman, jointno);
            mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x100, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 0, 1, param, mpHuman);
            mpHuman->requestOutline(0xb);
            mRno0++;
        }
        break;
    case 2:
        if (mpHuman->getMotion(MOT_BASE)->isMotionNextEnd() || isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cHumanActWarpEnd::final() {
    mpModel->setTarget(static_cast<uDDOModel*>(nullptr));
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActDeathWarp::MyDTI::newInstance() const {
    return new (16u) cHumanActDeathWarp;
}

void cHumanActDeathWarp::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    nowSpeed.x = MtVector3::Zero.x;
    nowSpeed.y = MtVector3::Zero.y;
    nowSpeed.z = MtVector3::Zero.z;
    nowSpeed.pad_ = 0.0f;
    mMode = mpHuman->mDrawMode;
    mpHuman->mDrawMode = 0;
    frameCount = 0;
    if (mpHuman->isMaster()) {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 4u, -1.0f, 0.0f, 0.0f);
    } else {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 4u, -1.0f, 0.0f, 1.0f);
        mpHuman->mPos.x = 0.0f + mpHuman->mPos.x;
        mpHuman->mPos.y = mpHuman->mPos.y + 105.0f;
        mpHuman->mPos.z = 0.0f + mpHuman->mPos.z;
        mpHuman->mPos.pad_ = 0.0f;
        const f32 t0 = MtVector3::AxisY.y;
        const f32 t1 = MtVector3::AxisY.z;
        nowSpeed.x = -0.1f * MtVector3::AxisY.x;
        nowSpeed.y = -0.1f * t0;
        nowSpeed.z = -0.1f * t1;
        nowSpeed.pad_ = 0.0f;
        maxSpeed = -1.0f;
        addSpeed = 0.016f;
        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
    }
    uHuman* v0_3 = mpHuman;
    cpActionRequest* t2 = v0_3->getActionRequestPtr();
    t2->mLandAction = 0xFFFFFFFF;
    t2->mFallAction = 0xFFFFFFFF;
    if (v0_3->isMaster()) {
        if (v0_3->uDDOModel::mIsPlayer) {
            if (mpHuman->getOcdCtrlPtr()->isOcdActive(12294u)) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 80u, static_cast<MtObject*>(mpModel));
            }
        }
    }
    if (mpHuman->isMaster()) {
        if (cContextInterface::isCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(1))) {
            mpHuman->setDrawingSword(false);
            return;
        }
    }
}

void cHumanActDeathWarp::move() {
    f32 WAIT_TIME = mpHuman->getComAdjustParam(77);
    cHumanActBase::move();
    mpModel->mAcceleration = mpModel->mVelocity = MtVector3::Zero;
    mpModel->mObjStatus |= nHumanActUtility::cheakSequence(*mpHuman, 10, 1, MOT_BASE) ? 1 : 2;
    switch (mRno0) {
    case 0:
        if (sGame::getInstance()->isFadeEnd()) {
            mpModel->setDDOMotion(mpParam->getParam0(), true, 4, -1.0f, 0.0f, 1.0f);
            fallInit();
            mRno0++;
        }
        break;
    case 1:
        {
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
            sEffectExt::EfcParam param;
            s32 jointno = -1;
            rEffectProvider::EffectParam* pParam = pEpv->getEffectInfo()->getEffectParam(0, 9);
            if (pParam != nullptr) {
                jointno = 0;
            }
            param.setParent(mpHuman, jointno);
            mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x100, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 0, 9, param, mpHuman);
            mpHuman->mpEffectStatusManager->onSyncFlag(0x100);
            mRno0++;
        }
    case 2:
        frameCount++;
        if (frameCount > WAIT_TIME) {
            mpHuman->setDrawMode(mMode);
            mpHuman->requestOutline(13);
            mRno0++;
            mpHuman->startChangeTrp(1.0f, 15.0f);
        }
        break;
    case 3:
        if (mpModel->getVelocity().length() > maxSpeed) {
            nowSpeed += MtVector3::AxisY * -(addSpeed * mpHuman->getDeltaTime());
        }
        if (mpHuman->getMotion(MOT_BASE)->isMotionNextEnd() || isActionMotionEnd(MOT_BASE)) {
            mpHuman->getActionRequestPtr()->setEndAction(0);
            endAction();
        }
        break;
    }
    mpModel->setVelocity(nowSpeed);
}

void cHumanActDeathWarp::final() {
    cHumanActBase::final();
    mpHuman->setDrawMode(mMode);
    mpHuman->startChangeTrp(1.0f, 15.0f);
}

MtObject* cHumanPickUp::MyDTI::newInstance() const {
    return new (16u) cHumanPickUp;
}

void cHumanPickUp::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 70u, true, 0u, -1.0f, 0.0f, 1.0f);
    mWaitCount = 0.0f;
    if (!mpHuman->isBattleModel()) {
        return;
    }
    mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setDrawingSword(false);
    this->cAction::mRno0 = 2;
}

void cHumanPickUp::move() {
    const f32 endCount = 10.0f;
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    switch (mRno0) {
    case 0:
        mWaitCount += sMain::getInstance()->getDeltaTime();
        if (mWaitCount > endCount) {
            mpHuman->setDDOMotion(MOT_BASE, 71, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 70, true, 0, -1.0f, 0.0f, 1.0f);
            if (mpHuman->isMaster()) {
                mRno0 = 0;
            }
        }
        break;
    }
}

void cHumanPickUp::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSetMotion::MyDTI::newInstance() const {
    return new (16u) cHumanActSetMotion;
}

void cHumanActSetMotion::init() {
    this->cHumanActBase::init();
    unsigned int t0 = mpModel->getActMgrPtr()->mActExParam.mUParam[2];
    unsigned int t1 = mpModel->getActMgrPtr()->mActExParam.mUParam[1];
    if (nNpc::getBankFromMotionNo(mpModel->getActMgrPtr()->mActExParam.mUParam[0]) == 3072) {
        mpModel->setDDOMotion(MOT_BLEND3, mpModel->mGuardComponent.mpActMgr->mActExParam.mUParam[0], true, t1 | ((t0 * 4u) & 4u), mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[0], mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[1], mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[2]);
    } else {
        mpModel->setDDOMotion(MOT_BASE, mpModel->mGuardComponent.mpActMgr->mActExParam.mUParam[0], true, t1 | ((t0 * 4u) & 4u), mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[0], mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[1], mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[2]);
    }
    if (mpModel->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t2 = mpModel->mComponentMgr.getRootComponent()->find(cpFsmCtrl::DTI, true, true);
    if (t2 == nullptr) {
        return;
    }
    cpFsmCtrl* pFsmCtl = static_cast<cpFsmCtrl*>(t2);
    if (pFsmCtl->isUseFingerMotion()) {
        mpModel->setDDOMotion(MOT_BLEND3, pFsmCtl->getFingerMotionNo() + 3072u, true, 0u, pFsmCtl->getFingerHokan(), 0.0f, pFsmCtl->getFingerSpeed());
        pFsmCtl->mIsFingerMotion = false;
        pFsmCtl->mFingerMotNo = 0;
        pFsmCtl->mFingerHokan = 0.0f;
        pFsmCtl->mFingerSpeed = 0.0f;
    }
    if (pFsmCtl->mIsSetVelocity) {
        mpModel->mVelocity.x = pFsmCtl->mVelocity.x;
        mpModel->mVelocity.y = pFsmCtl->mVelocity.y;
        mpModel->mVelocity.z = pFsmCtl->mVelocity.z;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = pFsmCtl->mAcceleration.x;
        mpModel->mAcceleration.y = pFsmCtl->mAcceleration.y;
        mpModel->mAcceleration.z = pFsmCtl->mAcceleration.z;
    } else {
        mpModel->mVelocity.x = MtVector3::Zero.x;
        mpModel->mVelocity.y = MtVector3::Zero.y;
        mpModel->mVelocity.z = MtVector3::Zero.z;
        mpModel->mVelocity.pad_ = 0.0f;
        const f32 t3 = MtVector3::AxisY.y;
        const f32 t4 = MtVector3::AxisY.z;
        mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mAcceleration.y = -10.0f * t3;
        mpModel->mAcceleration.z = -10.0f * t4;
    }
    mpModel->mAcceleration.pad_ = 0.0f;
}

void cHumanActSetMotion::move() {
    if (mpModel != nullptr) {
        uModel::Motion* pMot = mpModel->getMotion(MOT_BASE);
        u32 seq = pMot->getSequence(1);
        if (seq & (1 << 29)) {
            mpModel->mObjStatus = 2;
        } else {
            mpModel->mObjStatus = 1;
        }
        setupMotParam();
    }
    cHumanActBase::move();
    if (checkMotEnd()) {
        cpFsmCtrl* pFsmCtl = getFsmCtrl();
        if (pFsmCtl != nullptr) {
            pFsmCtl->notifyEndSetMotion();
        }
    }
}

void cHumanActSetMotion::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSetNpcMotion::MyDTI::newInstance() const {
    return new (16u) cHumanActSetNpcMotion;
}

u32 cHumanActSetNpcMotion::getCategory() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[0] - 1u;
}

u32 cHumanActSetNpcMotion::getMotionNo() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[1];
}

void cHumanActSetNpcMotion::init() {
    cHumanActBase::init();
    if (!mpHuman->isNpc()) {
        endActionNoSend();
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(mpHuman);
    bool random = sNpcManager::getInstance()->isRandomOn(getCategory(), getMotionNo());
    if (random) {
        u32 num = sNpcManager::getInstance()->getMotionListNum(getCategory(), getMotionNo());
        mNextNPCMotIndex = num ? MtRandom::getInstance().randomU32() % num : 0;
    } else {
        mNextNPCMotIndex = 0;
    }
    mNPCMotTimer = -1.0f;
    bool dispItem = false;
    f32 inter = 0.0f;
    f32 start = 0.0f;
    mNPCMotIndex = mNextNPCMotIndex;
    u32 motion = sNpcManager::getInstance()->getNPCMotion(getCategory(), getMotionNo(), mNextNPCMotIndex, mNPCMotTimer, inter, start, dispItem);
    if (getNoHokan()) {
        inter = 0.0f;
    }
    if (random) {
        start = MtRandom::getInstance().randomU32() % pNpc->getMotionList(motion >> 8)->getMotionInfo(motion & 0xff)->frame_num;
        if (mNPCMotTimer > 0.0f) {
            mNPCMotTimer = MtRandom::getInstance().randomU32() % static_cast<u32>(mNPCMotTimer);
        }
    }
    u32 attr = 0;
    if (sNpcManager::getInstance()->isTransOff(getCategory(), getMotionNo())) {
        attr = uModel::Motion::A_NULL_TRANS_OFF | uModel::Motion::A_ADD_TRANS_OFF;
    }
    if (mpModel->mpEquip && mpModel->mpEquip->getNpcItem()) {
        mpModel->mpEquip->getNpcItem()->setVisible(dispItem);
    }
    mpModel->setDDOMotion(motion, true, attr, inter, start, 1.0f);
    mInitPos = sWorldOffset::getInstance()->getRealPos(mpModel->getPos());
}

void cHumanActSetNpcMotion::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x401;
    bool changeMotion = false;
    if (mNPCMotTimer < 0.0f) {
        changeMotion = mpHuman->getMotion(MOT_BASE)->isMotionEnd();
    } else {
        mNPCMotTimer -= sMain::getInstance()->getDeltaTime();
        if (mNPCMotTimer < 0.0f) {
            changeMotion = true;
        }
    }
    if (changeMotion) {
        mNPCMotTimer = -1.0f;
        f32 inter = 0.0f;
        f32 start = 0.0f;
        bool dispItem = false;
        mNPCMotIndex = mNextNPCMotIndex;
        u32 motion = sNpcManager::getInstance()->getNPCMotion(getCategory(), getMotionNo(), mNextNPCMotIndex, mNPCMotTimer, inter, start, dispItem);
        u32 attr = 0;
        if (sNpcManager::getInstance()->isTransOff(getCategory(), getMotionNo())) {
            attr = 9;
        }
        if (mpModel->mpEquip != nullptr && mpModel->mpEquip->getNpcItem() != nullptr) {
            mpModel->mpEquip->getNpcItem()->setVisible(dispItem);
        }
        mpModel->setDDOMotion(motion, true, attr, inter, start, 1.0f);
        MtVector3 setPos(mInitPos.x, mpModel->getPos().y, mInitPos.z);
        if (mInitPos.y < setPos.y) {
            setPos.y = mInitPos.y;
        }
        mpModel->setPos(sWorldOffset::getInstance()->getOffsetPos(setPos));
    }
}

void cHumanActSetNpcMotion::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActNpcTalk::MyDTI::newInstance() const {
    return new (16u) cHumanActNpcTalk;
}

void cHumanActNpcTalk::init() {
    this->cHumanActBase::init();
    this->cAction::mRno0 = 0;
}

void cHumanActNpcTalk::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    switch (mRno0) {
    case 0:
        mRno0 = ::nNpc::actTalkTurnInit(mpModel, mParam);
        break;
    case 1:
        mRno0 = ::nNpc::actTalkTurnMove(mpModel, mParam);
        break;
    case 2:
        if (mpModel != nullptr) {
            uControlNpc* t1 = mpModel->getCtrlNpc();
            if (t1 != nullptr) {
                t1->mIsEnableTalkAct = true;
            }
        }
        break;
    }
}

void cHumanActNpcTalk::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActCatchLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActCatchLadder;
}

void cHumanActCatchLadder::init() {
    cHumanActBase::init();
    mpModel->setVelocity(MtVector3::AxisY * -10.0f);
    mpModel->setAcceleration(MtVector3::Zero);
    mCnt = 0.0f;
    mTargetPos = mpModel->getPos();
    mMoveVec = MtVector3::Zero;
    if (mpParam->getParam0()) {
        mpHuman->setDDOMotion(116, true, 0, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(110, true, 0, -1.0f, 0.0f, 1.0f);
    }
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt) {
        MtVector3 pos;
        f32 tempLeng;
        if (mpParam->getParam0()) {
            mpModel->setFinalDirByFrame(-pTgt->getQuat().getDirection(), 0.0f);
            tempLeng = -50.0f;
        } else {
            mpModel->setFinalDirByFrame(-pTgt->getQuat().getDirection(), 15.0f);
            tempLeng = 50.0f;
        }
        pos = pTgt->getWorldPos() + pTgt->getWorldMatrix(-1).m[2].normalize() * tempLeng;
        pos.y = mpModel->getWorldPos().y;
        mTargetPos = pos;
        mMoveVec = (mTargetPos - mpHuman->getWorldPos()) * 0.2f;
        mMoveVec.y = 0.0f;
    }
    if (mpHuman->isMaster() && mpHuman->isOldCustomWork(nHuman::CUSTOM_WORK_DRAWING_SWORD)) {
        mpHuman->setDrawingSword(false);
    }
}

void cHumanActCatchLadder::move() {
    mpHuman->mObjStatus |= 0x20;
    cHumanActBase::move();
    switch (mRno0) {
    case 0:
        if (mCnt <= 5.0f) {
            mpModel->setVelocity(mMoveVec);
            mCnt += mpHuman->getDeltaTime();
        } else {
            mpModel->setPos(mTargetPos);
            mpModel->setVelocity(MtVector3::Zero);
            ++mRno0;
        }
        break;
    case 1:
        if (mpHuman->getTarget() && mpHuman->getTarget()->isOmModel() && mpParam->getParam0()) {
            uOmModel* pOm = static_cast<uOmModel*>(mpHuman->getTarget());
            cpOmLadder* pCmp = pOm->getOmLadder();
            MtVector3 tpos = pOm->getWorldPos();
            u32 realHeight = pCmp->mHeight * 100.0f + 90.0f;
            f32 tDistance = MtMath::absf(realHeight - mpHuman->getWorldPos().y);
            if (tDistance < 220.0f) {
                MtVector3 tdir = pOm->getQuat().getDirection();
                MtVector2 tr = nDDOMath::calcRotateVec2(MtVector2(tdir.x, tdir.z), -1.57079637f);
                MtVector2 tl = nDDOMath::calcRotateVec2(MtVector2(tdir.x, tdir.z), 1.57079637f);
                tr *= 30.0f;
                tl *= 30.0f;
                MtVector3 rightPos(tpos.x + tr.x, tpos.y + realHeight, tpos.z + tr.y);
                MtVector3 leftPos(tpos.x + tl.x, tpos.y + realHeight, tpos.z + tl.y);
                mpHuman->requestIK(nIKCtrl::R_ARM, rightPos, mpHuman->getKeyFrameF32(nHuman::HM_MKF_IK_RHAND, MOT_BASE));
                mpHuman->requestIK(nIKCtrl::L_ARM, leftPos, mpHuman->getKeyFrameF32(nHuman::HM_MKF_IK_LHAND, MOT_BASE));
            }
        }
        mpModel->setVelocity(MtVector3::Zero);
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cHumanActCatchLadder::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActGetOffLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActGetOffLadder;
}

void cHumanActGetOffLadder::preInit() {
    this->cAction::preInit();
}

void cHumanActGetOffLadder::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    if (mpHuman->mJoint[mpHuman->mJointTable[20]].mWmat.m[3].y > mpHuman->mJoint[mpHuman->mJointTable[16]].mWmat.m[3].y) {
        mpHuman->setDDOMotion(MOT_BASE, 119u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 118u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cHumanActGetOffLadder::move() {
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->getActionRequestPtr()->mEndAction = 0;
        endAction();
    }
    mpHuman->mObjStatus |= 1;
    if ((mpHuman->mMotion[0].mSequence[1] & 0x10000) != 0) {
        mpModel->mVelocity = MtVector3::AxisY * -10.0f;
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
}

void cHumanActGetOffLadder::final() {
    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActGetOffLadderSummit::MyDTI::newInstance() const {
    return new (16u) cHumanActGetOffLadderSummit;
}

void cHumanActGetOffLadderSummit::init() {
    cHumanActBase::init();
    mpModel->mVelocity = MtVector3::AxisY * -10.0f;
    mpModel->mAcceleration = MtVector3::Zero;
    mTargetPos = MtVector3::Zero;
    MtVector3 p1 = mpHuman->getJointFromNo(20)->getWorldPos();
    MtVector3 p2 = mpHuman->getJointFromNo(16)->getWorldPos();
    if (p1.y > p2.y) {
        mpHuman->setDDOMotion(115, true, 0, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(114, true, 0, -1.0f, 0.0f, 1.0f);
    }
    mMoveMent = 0.0f;
    mIsChangeKey = false;
    if (mpHuman->isMaster()) {
        mIsChangeKey = true;
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, nullptr);
        mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
        mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    }
    mTargetPos = mpHuman->getWorldPos();
    {
        MtVector3 checkVec = mpHuman->getWorldPos();
        checkVec += mpHuman->getWorldMatrix(-1).m[2].normalize() * 110.0f;
        checkVec.y += 300.0f;
        const MtRayY ray(checkVec, -1.0f);
        sCollision::TriangleInfo info;
        sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
        param.setCollisionTarget(1, 0x20070101, 1, true);
        if (sCollision::getInstance()->findIntersection(ray, info, param)) {
            mTargetPos = info.hit_pos;
            mTargetPos.y += 1.0f;
        }
    }
    mpHuman->getActionRequestPtr()->setFallAction(-1);
    mIsOFFSBC = false;
}

void cHumanActGetOffLadderSummit::move() {
    const f32 MAX_MOVEMENT = 40.0f;
    if ((mpHuman->getMotion(MOT_BASE)->getSequence(1) & 0x10000) != 0) {
        mpHuman->mObjStatus |= 0x1;
    } else {
        mpHuman->mObjStatus |= 0x20;
    }
    uDDOModel* pTgt = mpHuman->getTarget();
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->getActionRequestPtr()->setEndAction(0);
        endAction();
    }
    if (nHumanActUtility::cheakSequence(*mpHuman, 16, 1, MOT_BASE)) {
        if (!mIsOFFSBC) {
            mpModel->mVelocity = MtVector3::AxisY * -10.0f;
        }
        MtVector3 mypos = mpHuman->getWorldPos();
        if (MtMath::absf(MtMath::absf(mTargetPos.y) - MtMath::absf(mypos.y)) > 20.0f) {
            mpHuman->setPos(mTargetPos);
            mpModel->mVelocity = MtVector3::Zero;
            if (!mIsOFFSBC) {
                mpHuman->getScrCollisionPtr()->setSleep(true);
                mpHuman->getScrCollisionPtr()->onFlag(2);
                mIsOFFSBC = true;
            }
        }
        if (mpParam->getFParam0() != 0.0f) {
            mpModel->mVelocity = mpHuman->mQuat.getDirection().normalizeFast();
        }
        if (mIsChangeKey) {
            mpHuman->recoverCommandTblList();
        }
    } else if (nHumanActUtility::cheakSequence(*mpHuman, 17, 1, MOT_BASE)) {
        if (mMoveMent <= MAX_MOVEMENT && pTgt != nullptr) {
            mpModel->mVelocity = pTgt->getWorldMatrix(-1).m[2].normalize() * -5.0f;
            mMoveMent += MtMath::absf((mpHuman->getWorldMatrix(-1).m[2].normalize() * 2.0f).length());
        }
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
    if (mpHuman->getTarget() != nullptr && mpHuman->getTarget()->isOmModel()) {
        uOmModel* pOm = static_cast<uOmModel*>(mpHuman->getTarget());
        cpOmLadder* pCmp = pOm->getOmLadder();
        MtVector3 tpos = pOm->getWorldPos();
        u32 realHeight = static_cast<u32>(static_cast<f32>(pCmp->mHeight) * 100.0f + 90.0f);
        f32 tDistance = MtMath::absf(static_cast<f32>(realHeight) - mpHuman->getWorldPos().y);
        if (tDistance < 220.0f) {
            MtVector3 tdir = pOm->mQuat.getDirection();
            MtVector2 tr = nDDOMath::calcRotateVec2(MtVector2(tdir.x, tdir.z), -1.57079637f);
            MtVector2 tl = nDDOMath::calcRotateVec2(MtVector2(tdir.x, tdir.z), 1.57079637f);
            tr *= 30.0f;
            tl *= 30.0f;
            MtVector3 rightPos(tpos.x + tr.x, tpos.y + static_cast<f32>(realHeight), tpos.z + tr.y);
            MtVector3 leftPos(tpos.x + tl.x, tpos.y + static_cast<f32>(realHeight), tpos.z + tl.y);
            mpHuman->requestIK(nIKCtrl::R_ARM, rightPos, mpHuman->getKeyFrameF32(4, MOT_BASE));
            mpHuman->requestIK(nIKCtrl::L_ARM, leftPos, mpHuman->getKeyFrameF32(5, MOT_BASE));
        }
    }
}

void cHumanActGetOffLadderSummit::final() {
    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    if (mIsChangeKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mIsOFFSBC) {
        mpHuman->getScrCollisionPtr()->mIsSleep = false;
        mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        this->cAction::final();
        uHuman* t0 = mpHuman;
        if (t0 != nullptr) {
            f32 t1 = t0->getComAdjustParam(1u);
            t0->setDefaultRotateSpeed(0.017453294f * t1);
            mpHuman->mIsBeforeAttackHit = false;
            mpHuman->mIsBeforeGuarded = false;
            mpHuman->mIsRecevedDamage = false;
            mpHuman->mCanNextCustmSkillLevel = false;
            if (mpHuman != nullptr) {
                mpHuman->mActionWorkFlag = false;
            }
        }
    } else {
        this->cAction::final();
        uHuman* t0 = mpHuman;
        if (t0 != nullptr) {
            f32 t1 = t0->getComAdjustParam(1u);
            t0->setDefaultRotateSpeed(0.017453294f * t1);
            mpHuman->mIsBeforeAttackHit = false;
            mpHuman->mIsBeforeGuarded = false;
            mpHuman->mIsRecevedDamage = false;
            mpHuman->mCanNextCustmSkillLevel = false;
            if (mpHuman != nullptr) {
                mpHuman->mActionWorkFlag = false;
            }
        }
    }
}

MtObject* cHumanActClimbLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActClimbLadder;
}

void cHumanActClimbLadder::init() {
    cHumanActBase::init();
    mpModel->setVelocity(MtVector3::Zero);
    mpModel->setAcceleration(MtVector3::Zero);
    mOnce = true;
    f32 ofset;
    hosei_right = 4.448f;
    hosei_left = -5.536f;
    f32 hokan = 10.0f;
    if (mpHuman->getActMgrPtr()) {
        u32 beforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
        if (beforeAct == 125 || beforeAct == 132) {
            mOnce = false;
            hokan = 0.0f;
        }
    }
    if (cheakTopLeg()) {
        mpHuman->setDDOMotion(nHuman::MOT_LADDER_CLIMB_WAIT_RIGHT, true, 0, hokan, 0.0f, 1.0f);
        ofset = hosei_right;
        mDir = false;
    } else {
        mpHuman->setDDOMotion(nHuman::MOT_LADDER_CLIMB_WAIT_LEFT, true, 0, hokan, 0.0f, 1.0f);
        ofset = hosei_left;
        mDir = true;
    }
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt && pTgt->isOmModel()) {
        MtVector3 pos = pTgt->getWorldPos() + pTgt->getWorldMatrix(-1).m[2].normalize() * 20.0f;
        pos.y = mpModel->getWorldPos().y;
        pos += pTgt->getWorldMatrix(-1).m[0].normalize() * ofset;
        mpModel->setPos(pos);
        mpModel->setFinalDir(-pTgt->getQuat().getDirection(), -1.0f);
        const cHitGeom* pGeo = pTgt->getObjCollisionPtr()->getGeom(1, 0);
        if (pGeo) {
            mLadderTopPos = pGeo->getSphere()->getPos();
            mLadderTopPos.y += -50.0f;
        }
    }
    mMoving = false;
}

__attribute__((weak)) void cHumanActClimbLadder::move() {
    DDON_STUB("cHumanActClimbLadder::move")
    /* stub */
}

void cHumanActClimbLadder::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSlideLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActSlideLadder;
}

void cHumanActSlideLadder::init() {
    cHumanActBase::init();
    mpModel->setVelocity(MtVector3::Zero);
    mpModel->setAcceleration(MtVector3::Zero);
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt && pTgt->isOmModel()) {
        MtVector3 tempPos = mpHuman->getWorldPos();
        tempPos.x = pTgt->getPos().x + pTgt->getWorldMatrix(-1).m[2].normalize().x * 42.96;
        tempPos.z = pTgt->getPos().z + pTgt->getWorldMatrix(-1).m[2].normalize().z * 42.96;
        tempPos += pTgt->getWorldMatrix(-1).m[0].normalize() * 2.0f;
        mpHuman->setPos(tempPos);
        mpModel->setFinalDir(-pTgt->getQuat().getDirection(), -1.0f);
    }
    mpHuman->setDDOMotion(120, true, 0, -1.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initialize(mpHuman, 0, 23, false);
}

void cHumanActSlideLadder::move() {
    mpHuman->mObjStatus |= 32;
    cHumanActBase::move();
    mJumpParamCtrl.updateParam(mpHuman);
}

void cHumanActSlideLadder::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSlideLadderEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActSlideLadderEnd;
}

void cHumanActSlideLadderEnd::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration = MtVector3::Zero;
    mpHuman->setDDOMotion(MOT_BASE, 121u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActSlideLadderEnd::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->getActionRequestPtr()->mEndAction = 0;
        endAction();
    }
}

void cHumanActSlideLadderEnd::final() {
    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActJumpLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActJumpLadder;
}

void cHumanActJumpLadder::init() {
    cHumanActBase::init();
    mpModel->mVelocity = MtVector3::Zero;
    mpModel->mAcceleration = MtVector3::Zero;
    if (mpHuman->getActionRequestPtr()) {
        mpHuman->getActionRequestPtr()->setLandAction(15);
    }
    mpModel->mVelocity = MtVector3::Zero;
    mpHuman->setDDOMotion(604, true, 0, -1.0f, 0.0f, 1.0f);
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt && pTgt->isOmModel()) {
        MtVector3 tempPos = mpHuman->getWorldPos();
        tempPos.x = pTgt->getPos().x + pTgt->getWorldMatrix(-1).m[2].normalize().x * 22.96;
        tempPos.z = pTgt->getPos().z + pTgt->getWorldMatrix(-1).m[2].normalize().z * 22.96;
        tempPos += pTgt->getWorldMatrix(-1).m[0].normalize() * 2.0f;
        mpHuman->setPos(tempPos);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
}

void cHumanActJumpLadder::move() {
    mpHuman->mObjStatus |= 2;
    cHumanActBase::move();
    switch (mRno0) {
    case 0:
        mRno0++;
    case 1:
        mpModel->mVelocity = MtVector3::Zero;
        if (!mpModel->isEnable()) {
            if (mpHuman->isMaster()) {
                mpHuman->getActionRequestPtr()->mEndAction = 25;
                endAction();
            }
        } else if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mJumpParamCtrl.initialize(mpHuman, 0, 22, false);
            mRno0++;
        }
        break;
    case 2:
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 17, false, 1, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 3:
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        break;
    }
}

void cHumanActJumpLadder::final() {
    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActAirCatchLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActAirCatchLadder;
}

void cHumanActAirCatchLadder::init() {
    cHumanActBase::init();
    mpModel->mVelocity = MtVector3::Zero;
    mpModel->mAcceleration = MtVector3::Zero;
    mTargetPos = mpModel->getWorldPos();
    mMoveVec = MtVector3::Zero;
    mCnt = 0.0f;
    mpHuman->setDDOMotion(107, true, 0, 10.0f, 4.0f, 1.0f);
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt && pTgt->isOmModel()) {
        MtVector3 pos = pTgt->getWorldPos() + pTgt->getWorldMatrix(-1).m[2].normalize() * 50.0f;
        pos.y = mpModel->getWorldPos().y;
        pos += pTgt->getWorldMatrix(-1).m[0].normalize() * 2.0f;
        mTargetPos = pos;
        mMoveVec = (mTargetPos - mpHuman->getWorldPos()) * 0.2f;
        mpModel->setFinalDirByFrame(-pTgt->getQuat().getDirection(), 7.1f);
    }
    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_CLIMB_LADDER_LOOP);
    if (mpHuman->isMaster() && mpHuman->isOldCustomWork(nHuman::CUSTOM_WORK_DRAWING_SWORD)) {
        mpHuman->setDrawingSword(false);
    }
}

void cHumanActAirCatchLadder::move() {
    mpHuman->mObjStatus |= 32;
    cHumanActBase::move();
    if (mCnt <= 5.0f) {
        mpModel->mVelocity = mMoveVec;
        mCnt += mpHuman->mDeltaTime;
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActAirCatchLadder::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActFastClimb::MyDTI::newInstance() const {
    return new (16u) cHumanActFastClimb;
}

void cHumanActFastClimb::init() {
    cHumanActBase::init();
    mpModel->setVelocity(MtVector3::Zero);
    mpModel->setAcceleration(MtVector3::Zero);
    u32 setMot = 108;
    if (mpParam->getParam0() == 0) {
        setMot = 109;
        mIsUp = false;
    } else {
        mIsUp = true;
    }
    mpHuman->setDDOMotion(setMot, true, 0, -1.0f, 0.0f, 1.0f);
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt && pTgt->isOmModel()) {
        MtVector3 pos = pTgt->getWorldPos() + pTgt->getWorldMatrix(-1).m[2].normalize() * 43.96f;
        pos.y = mpModel->getWorldNullMatrix().m[3].y;
        pos += pTgt->getWorldMatrix(-1).m[0].normalize() * 4.448f;
        mpModel->setPos(pos);
        mpModel->setFinalDirByFrame(-pTgt->getQuat().getDirection(), 7.0f);
    }
    mpHuman->getActionRequestPtr()->setEndAction(229);
}

void cHumanActFastClimb::move() {
    mpHuman->mObjStatus |= 0x20;
    cHumanActBase::move();
    if (mIsUp) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_0, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
            f32 speed = mpHuman->getComAdjustParam(79);
            uDDOModel* pTgt = mpHuman->getTarget();
            if (pTgt != nullptr) {
                const cHitGeom* pGeo = pTgt->getObjCollisionPtr()->getGeom(1, 0);
                if (pGeo != nullptr) {
                    MtVector3 topPos = pGeo->getSphere()->getPos();
                    topPos.y -= 65.0f;
                    if (mpHuman->mWmat.m[3].y > topPos.y) {
                        speed = 0.0f;
                    }
                }
            }
            mpModel->mVelocity = MtVector3(0.0f, speed, 0.0f);
        } else {
            mpModel->mVelocity = MtVector3::Zero;
        }
    } else {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_0, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
            f32 speed = -mpHuman->getComAdjustParam(79);
            mpModel->mVelocity = MtVector3(0.0f, speed, 0.0f);
        } else {
            mpModel->mVelocity = MtVector3::Zero;
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActFastClimb::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActShrinkLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActShrinkLadder;
}

void cHumanActShrinkLadder::init() {
    cHumanActBase::init();
    mpModel->mAcceleration = MtVector3::Zero;
    mpModel->mVelocity = MtVector3::Zero;
    mLastPos = mpHuman->getWorldPos();
    mIsClimb = true;
    u32 motNo = mpActMgr->getActParam()->getParam1();
    u32 nowAct = mpActMgr->getActionNoOld();
    if (nowAct == nHuman::ACT_CATCH_LADDER_TOP || nowAct == nHuman::ACT_GETOFF_LADDER_SUMMIT) {
        motNo = nHuman::MOT_SHRINK_S_BACK;
        mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_FOOTWORK);
    } else {
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr) {
            if (pTgt->isOmModel()) {
                MtVector3 actPos = mpHuman->getWorldPos();
                f32 height = actPos.y;
                actPos = pTgt->mPos + pTgt->mQuat.getDirection() * -43.96f;
                actPos.y = height;
                mpHuman->setPos(actPos);
            }
        }
        mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_CLIMB_LADDER_LOOP);
    }
    mpModel->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
}

void cHumanActShrinkLadder::move() {
    if (mIsClimb) {
        mpModel->mObjStatus |= 32;
    }
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x1000004;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActShrinkLadder::final() {
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
    mpHuman->mPos.x = mLastPos.x;
    mpHuman->mPos.y = mLastPos.y;
    mpHuman->mPos.z = mLastPos.z;
    mpHuman->mPos.pad_ = 0.0f;
    this->cAction::final();
    uHuman* t3 = mpHuman;
    if (t3 == nullptr) {
        return;
    }
    f32 t4 = t3->getComAdjustParam(1u);
    t3->setDefaultRotateSpeed(0.017453294f * t4);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActPawnFollowWarp::MyDTI::newInstance() const {
    return new (16u) cHumanActPawnFollowWarp;
}

void cHumanActPawnFollowWarp::init() {
    this->cHumanActBase::init();
}

void cHumanActPawnFollowWarp::move() {
    // workaround
    extern void recoverAIPawnNoFollowOcd(uDDOModel & target);
    cHumanActBase::move();
    uDDOModel* p_owner = mpModel;
    if (p_owner != nullptr) {
        if (p_owner->isPawn()) {
            uPawn* p_pw(static_cast<uPawn*>(p_owner));
            sAIPawnSys::getInstance()->createPawnWarpEpv(p_pw, p_pw->getWarpBeforeOfsPos());
            sAIPawnSys::getInstance()->createPawnWarpEpv(p_pw, p_pw->getWorldPos());
            recoverAIPawnNoFollowOcd(*p_pw);
        }
    }
    setEndActNoSendOcdBadStatus();
}

MtObject* cHumanActPawnPartyIn::MyDTI::newInstance() const {
    return new (16u) cHumanActPawnPartyIn;
}

void cHumanActPawnPartyIn::init() {
    cHumanActBase::init();
    uHuman* p_hm = mpHuman;
    mVisible = p_hm->isVisible();
    p_hm->setDraw(false);
    if (p_hm->isPawn()) {
        cpMotionSe* p_mot_se = p_hm->mpMotionSe;
        if (p_mot_se != nullptr) {
            p_mot_se->setSeqFilter(28);
            p_mot_se->setSeqFilter(29);
        }
    }
}

void cHumanActPawnPartyIn::move() {
    cHumanActBase::move();
    uHuman* p_hm = mpHuman;
    cpPawnThink* p_pt = p_hm->getPawnThinkPtr();
    uCharacter* p_mst = nullptr;
    if (p_pt != nullptr) {
        p_mst = p_pt->getMasterUnitChr();
    }
    switch (mRno0) {
    case 0: {
        p_hm->setDDOMotion(nHuman::MOT_PLAYER_WARP_END, true, 1, -1.0f, 0.0f, 1.0f);
        if (p_mst != nullptr) {
            f32 mst_angle = p_mst->getAngle().y;
            f32 front_angle = mst_angle;
            uCamera* p_cam = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
            if (p_cam != nullptr) {
                front_angle = nDDOMath::calcXZAngle(p_cam->getCameraPos(), p_cam->getTargetPos());
            }
            MtVector3 mst_pos = p_mst->getWorldPos();
            MtVector3 begin_pos;
            if (!::calcMoveActionGotoRangeRndPos(&begin_pos, 300.0f, 500.0f, mst_pos, front_angle, 3.14159298f, 250.0f, &mst_pos)) {
                if (!::calcMoveActionGotoRangeRndPos(&begin_pos, 300.0f, 500.0f, mst_pos, mst_angle, 3.14159298f, 250.0f, &mst_pos)) {
                    begin_pos = p_mst->getSafePos();
                }
            }
            p_hm->setPos(begin_pos);
            p_hm->mOldPos = begin_pos;
            f32 angle = nDDOMath::calcXZAngle(begin_pos, mst_pos);
            p_hm->setAngle(angle);
        }
        if (p_hm->isMaster()) {
            p_hm->setDrawingSword(false);
        }
        p_hm->setDraw(mVisible);
        ++mRno0;
        break;
    }
    case 1: {
        rEffectProvider* p_epv = p_hm->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
        sEffectExt::EfcParam param;
        s32 jointno = -1;
        rEffectProvider::EffectParam* p_param = p_epv->getEffectInfo()->getEffectParam(0, 1);
        if (p_param != nullptr) {
            jointno = p_param->getJointNo();
        }
        param.setParent(p_hm, jointno);
        p_hm->mpEffectStatusManager->setSynchronizeEffect(0x100, sEffectExt::EFC_END_TYPE_FINISH, p_epv, 0, 1, param, p_hm);
        p_hm->requestOutline(11);
        ++mRno0;
        break;
    }
    case 2: {
        if (isActionMotionEnd(MOT_BASE)) {
            p_hm->setDDOMotion(nHuman::MOT_PAWN_CREET, true, 0, 10.0f, 0.0f, 1.0f);
            if (p_mst != nullptr) {
                f32 angle = nDDOMath::calcXZAngle(p_hm->getWorldPos(), p_mst->getWorldPos());
                p_hm->setFinalAngleYByFrame(angle, 4.0f);
            }
            if (p_hm->isMaster()) {
                u32 msg_no = sAIPawnTalkMgr::getInstance()->getAIPawnTalkPartyInMsg(p_hm);
                if (msg_no != 0) {
                    s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(p_hm);
                    sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                }
            }
            ++mRno0;
        }
        break;
    }
    case 3:
        if (isActionMotionEnd(MOT_BASE)) {
            setEndActNoSendOcdBadStatus();
        }
        break;
    }
}

void cHumanActPawnPartyIn::final() {
    uHuman* p_hm = mpHuman;
    if (p_hm->isPawn()) {
        p_hm->mpMotionSe->clearSeqFilter();
    }
    cHumanActBase::final();
    p_hm->setDraw(mVisible);
}

MtObject* cHumanActPawnTalk::MyDTI::newInstance() const {
    return new (16u) cHumanActPawnTalk;
}

void cHumanActPawnTalk::init() {
    this->cHumanActBase::init();
    if (mpHuman->isBattleModel()) {
        mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->setDrawingSword(false);
        this->cAction::mRno0 = 0;
    } else {
        this->cAction::mRno0 = 1;
    }
    if (mpHuman->mpMotionSe == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman->mpMotionSe) + 447) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman->mpMotionSe) + 447)) | 48;
}

void cHumanActPawnTalk::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
        }
        break;
    case 1:
        if (!mpHuman->mpRotateCtrl->isBusy()) {
            uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
            if (pPl != nullptr) {
                f32 ang = nDDOMath::getAngleFromVector(pPl->getWorldPos() - mpHuman->getWorldPos());
                mpHuman->mpRotateCtrl->setFinalAngleY(ang, -1.0f);
            }
            mRno0++;
        } else {
            break;
        }
    case 2:
        if (!mpHuman->mpRotateCtrl->isBusy()) {
            mpHuman->setDDOMotion(1536, true, 1, 10.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 3:
        if (isActionMotionEnd(MOT_BASE)) {
            u32 motNo = 0;
            if (mpHuman->getSex() != 0) {
                motNo = 250;
            }
            mpHuman->setDDOMotion(motNo, true, 1, 10.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    }
}

void cHumanActPawnTalk::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mpMotionSe->clearSeqFilter();
}

MtObject* cHumanActCallWaitting::MyDTI::newInstance() const {
    return new (16u) cHumanActCallWaitting;
}

void cHumanActCallWaitting::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1754u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->backupCommandTblList();
    uHuman* t0 = mpHuman;
    if (t0->mpKeyCommand != nullptr) {
        t0->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        uHuman* t1 = mpHuman;
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
        }
        t1->addInvType(nObjCollision::INV_TYPE_CALL_WAITTING);
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 4) {
                mpHuman->mpJob04->killAllCircle();
            }
        }
        sShlManager::getInstance()->deleteShlFromOwner(static_cast<uDDOModel*>(mpHuman));
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
        }
        t0->addInvType(nObjCollision::INV_TYPE_CALL_WAITTING);
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 4) {
                mpHuman->mpJob04->killAllCircle();
            }
        }
        sShlManager::getInstance()->deleteShlFromOwner(static_cast<uDDOModel*>(mpHuman));
    }
}

void cHumanActCallWaitting::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->addInvType(nObjCollision::INV_TYPE_CALL_WAITTING);
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            u32 setMot = nHuman::MOT_EMOTION_CALL_WAIT_LOOP;
            mpHuman->setDDOMotion(setMot, true, 0, -1.0f, 0.0f, 1.0f);
            mRno++;
        }
        break;
    }
}

void cHumanActCallWaitting::final() {
    cHumanActBase::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cHumanActCallWaittingEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActCallWaittingEnd;
}

void cHumanActCallWaittingEnd::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1720u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActCallWaittingEnd::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActDisconnectWait::MyDTI::newInstance() const {
    return new (16u) cHumanActDisconnectWait;
}

void cHumanActDisconnectWait::init() {
    cHumanActBase::init();
    mpHuman->setDDOMotion(nHuman::MOT_DISCONNECT_WAIT, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->mVelocity = mpHuman->mAcceleration = MtVector3::Zero;
    MtVector3 safePos = mpHuman->getContextInterface().getLastSafePos();
    mpHuman->resetPos(safePos);
    mpHuman->setIsObjPushOff(true);
    mpHuman->requestVanishEffect(true);
    if (mpHuman->isMaster()) {
        mpHuman->setDrawingSword(false);
    }
    mIsOnce = false;
    mpHuman->clearTouchType(nDDOModel::TOUCH_NONE);
    mpHuman->setIsTouchTypeNone(true);
    if (mpHuman->getJob() != nHuman::JOB_ID_ERROR) {
        mpHuman->mpJob04->killAllCircle();
    }
    if (mpHuman->isBattleModel()) {
        mpHuman->setDrawingSword(false);
    }
    mpHuman->mVelocity.y = -10.0f;
}

void cHumanActDisconnectWait::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->getActionRequestPtr()->setFallAction(0xffffffff);
}

void cHumanActDisconnectWait::moveAfter() {
    this->cAction::moveAfter();
    if (!mIsOnce) {
        mIsOnce = true;
        mpHuman->requestVanishEffect(false);
    }
}

void cHumanActDisconnectWait::final() {
    cHumanActBase::final();
    mpHuman->setIsObjPushOff(false);
    mpHuman->setIsTouchTypeNone(false);
    mpHuman->checkOcdTouchTypeFromRecoverDC();
}

MtObject* cHumanActDisconnectRecover::MyDTI::newInstance() const {
    return new (16u) cHumanActDisconnectRecover;
}

void cHumanActDisconnectRecover::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1649u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->isMaster()) {
        mpHuman->setDrawingSword(false);
        if (mpHuman->getCatchCtrlPtr() != nullptr) {
            mpHuman->getCatchCtrlPtr()->forceCancel();
            mpHuman->getCatchCtrlPtr()->disconnectEscape();
        }
    }
    mpHuman->mIsTouchTypeNone = true;
}

void cHumanActDisconnectRecover::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActDisconnectRecover::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mIsTouchTypeNone = false;
}

MtObject* cHumanActJob09FrightBoardJump::MyDTI::newInstance() const {
    return new (16u) cHumanActJob09FrightBoardJump;
}

void cHumanActJob09FrightBoardJump::init() {
    cHumanActBase::init();
    if (mpHuman == nullptr) {
        return;
    }
    mAirAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mAirAction = pActParam->getParam0() == 1;
        }
    }
    if (mpHuman->isMaster()) {
        mFrightBoardLv = mpHuman->getFrightBoardLv();
    } else {
        mFrightBoardLv = mAirAction ? nHuman::HM_SKILL_LV_06 : nHuman::HM_SKILL_LV_01;
    }
    if (mAirAction) {
        mpHuman->countupJob09FrightBoardAir();
        mIsCanDash = true;
        if (!mpHuman->isAgainDash() || !mpHuman->isCanDash()) {
            mIsCanDash = false;
        }
    }
    if (mpHuman->getActionRequestPtr() != nullptr) {
        if (!mAirAction) {
            mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_CATAPULT_LAND);
        } else {
            mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_DASH_LAND);
        }
    }
    uShlBase* pShlBase = mpHuman->getFrightBoard();
    if (pShlBase != nullptr && pShlBase->isKindOf(uShlAlchemyObj::DTI)) {
        uShlAlchemyObj* pShlAlchemy = static_cast<uShlAlchemyObj*>(pShlBase);
        if (pShlAlchemy->isEnable()) {
            if (mAirAction) {
                pShlAlchemy->requestAngle(mpHuman->mpRotateCtrl->getFinalQuat());
            }
            pShlAlchemy->requestActiveEffect();
            pShlAlchemy->requestActiveSe(mpHuman);
        }
    }
    mRno0 = mRno1 = 0;
}

void cHumanActJob09FrightBoardJump::move() {
    cHumanActBase::move();
    if (mRno1 == 0) {
        f32 frame = mpHuman->getMotionFrame(MOT_BASE);
        if (frame >= 2.0f) {
            if (mpHuman->isMyPlayer()) {
                mpHuman->mpVibration->reqVibration(0, 2, 255);
            }
            mRno1++;
        }
    }
    if (!mAirAction) {
        switch (mRno0) {
        case 0: {
            u32 lv = mFrightBoardLv;
            if (lv > 5) {
                lv = 5;
            }
            mpHuman->setDDOMotion(nHuman::MOT_CATAPULT_JUMP_LOOP, false, 1, 0.0f, 0.0f, 1.0f);
            u32 param_no = lv + 24;
            if (param_no < 25) {
                param_no = 25;
            }
            mJumpParamCtrl.initialize(mpHuman, 0, param_no, true);
            mpModel->mObjStatus |= 2;
            mRno0++;
            break;
        }
        case 1:
            mpModel->mObjStatus |= 2;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            break;
        }
        f32 limitY = mpHuman->getComAdjustParam(133);
        if (mpHuman->mVelocity.y >= limitY) {
            mpHuman->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_ACT);
        } else {
            mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
        }
    } else {
        switch (mRno0) {
        case 0: {
            u32 lv = mFrightBoardLv;
            if (lv > 5) {
                lv -= 5;
            }
            mpHuman->setDDOMotion(nHuman::MOT_DASH_JUMP_LOOP_TO_CLIFF, false, 1, 0.0f, 0.0f, 1.0f);
            mJumpParamCtrl.initialize(mpHuman, 0, lv + 29, true);
            mpModel->mObjStatus |= 2;
            mpHuman->setIsAgainDash(true);
            mRno0++;
            break;
        }
        case 1:
            if (mpHuman->getInputPtr()->mMoveInfo.type == cpInput::MV_NONE) {
                mpHuman->setIsAgainDash(false);
                mIsCanDash = false;
            }
            mpModel->mObjStatus |= 2;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            break;
        }
    }
}

void cHumanActJob09FrightBoardJump::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    uHuman* v0_0;
    if (t0 == nullptr) {
        v0_0 = nullptr;
    } else {
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        if (mpHuman == nullptr) {
            v0_0 = nullptr;
        } else {
            mpHuman->mActionWorkFlag = false;
            v0_0 = mpHuman;
        }
    }
    v0_0->mIsCanDash = mIsCanDash;
    v0_0->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
}

MtObject* cHumanActNpcTurn::MyDTI::newInstance() const {
    return new (16u) cHumanActNpcTurn;
}

void cHumanActNpcTurn::init() {
    const f32 posAdjustFrame = 4.0f;
    cHumanActBase::init();
    if (!mpModel->isNpc()) {
        endActionNoSend();
        return;
    }
    mIsTurnOnly = false;
    if (mpModel->getActMgrPtr()->mActExParam.mUParam[0] != 0) {
        mIsTurnOnly = true;
    }
    if (!mIsTurnOnly) {
        mTargetPos.x = mpModel->getActMgrPtr()->mActExParam.mFParam[1];
        mTargetPos.y = mpModel->getActMgrPtr()->mActExParam.mFParam[2];
        mTargetPos.z = mpModel->getActMgrPtr()->mActExParam.mFParam[3];
        mBasePos = mpModel->getWorldPos();
        mTimer = 0.0f;
    } else {
        mTargetPos = mpModel->getWorldPos();
        mTimer = posAdjustFrame;
    }
    mTimeMax = posAdjustFrame;
}

void cHumanActNpcTurn::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x401;
    switch (mRno0) {
    case 0:
        if (mTimer < mTimeMax) {
            mTimer += sMain::getInstance()->getDeltaTime();
            f32 rate = mTimer / mTimeMax;
            MtVector3 newPos;
            newPos.x = mBasePos.x * (1.0f - rate) + mTargetPos.x * rate;
            newPos.y = mBasePos.y * (1.0f - rate) + mTargetPos.y * rate;
            newPos.z = mBasePos.z * (1.0f - rate) + mTargetPos.z * rate;
            mpModel->resetPos(newPos);
        } else {
            mpModel->resetPos(mTargetPos);
            mTimer = 0.0f;
            mBaseAngle = mpModel->getAngle().y;
            mTargetAngle = mpModel->getActMgrPtr()->getActExParam()->mFParam[0];
            f32 diff = nDDOMath::getDifference(mpModel->getAngle().y, mTargetAngle);
            if (fabsf(diff) < 0.785398245f) {
                if (!mIsTurnOnly) {
                    mTimeMax = fabsf(diff) / 0.087266475f;
                    mpModel->setDDOMotion(0, true, 1, 8.0f, 0.0f, 1.0f);
                } else {
                    endAction();
                    mRno0 = 2;
                }
            } else {
                u32 motionNo = 65535;
                if (fabsf(diff) < 2.35619473f) {
                    mTimeMax = 36.0f;
                    motionNo = diff < 0.0f ? 2293 : 2292;
                } else {
                    mTimeMax = 34.0f;
                    motionNo = diff < 0.0f ? 2295 : 2294;
                }
                mpModel->setDDOMotion(motionNo, true, 0, 8.0f, 0.0f, 1.0f);
            }
            mRno0++;
        }
        break;
    case 1:
        if (mTimer < mTimeMax) {
            mTimer += sMain::getInstance()->getDeltaTime();
            f32 diff = nDDOMath::getDifference(mTargetAngle, mBaseAngle);
            f32 newAng = nDDOMath::clampRadian(mBaseAngle + diff * mTimer / mTimeMax);
            mpModel->setAngle(newAng);
        } else {
            mpModel->setAngle(mTargetAngle);
        }
        if (mTimer >= mTimeMax) {
            endAction();
            mRno0++;
        }
        break;
    case 2:
        if (mpModel->getMotion(MOT_BASE)->isMotionEnd()) {
            requestAction(0);
        }
        break;
    }
}

void cHumanActNpcTurn::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSetNpcMotMyRoom::MyDTI::newInstance() const {
    return new (16u) cHumanActSetNpcMotMyRoom;
}

u32 cHumanActSetNpcMotMyRoom::getEmotion() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[3];
}

void cHumanActSetNpcMotMyRoom::init() {
    cHumanActBase::init();
    if (!mpHuman->isNpc()) {
        endActionNoSend();
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(mpHuman);
    mMotNo = getMotionNo();
    mSex = pNpc->getSex();
    mIsCancel = false;
    mIsLoop = false;
    mNextNPCMotIndex = getIndex();
    mCancelNPCMotIndex = 0;
    mNPCMotTimer = -1.0f;
    f32 inter = -1.0f;
    u16 haveItem = 0;
    s16 itemMotNo = -1;
    s16 message = -1;
    mNPCMotIndex = mNextNPCMotIndex;
    u32 motion;
    s16 fingerMotNo = -1;
    if (getEmotion()) {
        s16 loop;
        motion = sNpcManager::getInstance()->getNPCEmoMyRoom(mMotNo, mNextNPCMotIndex, mCancelNPCMotIndex, fingerMotNo, loop, mSex);
        if (loop != 0) {
            mIsLoop = true;
        }
    } else {
        motion = sNpcManager::getInstance()->getNPCMotMyRoom(mMotNo, mNextNPCMotIndex, mCancelNPCMotIndex, mNPCMotTimer, inter, haveItem, itemMotNo, message, mSex, mIsCancel);
    }
    if (getNoHokan()) {
        inter = 0.0f;
    }
    u32 attr;
    bool isTransOff = false;
    if (getEmotion()) {
        isTransOff = sNpcManager::getInstance()->isTransOffEmoMyRoom(mMotNo);
    } else {
        isTransOff = sNpcManager::getInstance()->isTransOffMyRoom(mMotNo);
    }
    attr = isTransOff ? 9 : 0;
    mpModel->setDDOMotion(motion, true, attr, inter, 0.0f, 1.0f);
    if (getEmotion()) {
        u32 finger = static_cast<u8>(motion);
        if (fingerMotNo >= 0) {
            finger = fingerMotNo;
        }
        mpModel->setDDOMotion(MOT_BLEND3, finger | 0xc00, true, 0, -1.0f, 0.0f, 1.0f);
    }
    cpFsmItem* pFsmItem = static_cast<cpFsmItem*>(mpModel->getRootComponent()->find(cpFsmItem::DTI, true, true));
    if (pFsmItem) {
        pFsmItem->setItemMyRoom(haveItem);
        if (itemMotNo != -1) {
            pFsmItem->setItemMotion(itemMotNo);
            uModel::Motion* pMot = mpModel->getMotion(MOT_BASE);
            if ((pMot->getSequence(1) & (1 << SEQ_DISP_ITEM)) != 0) {
                pFsmItem->setDispItem(false);
            }
        }
    }
    if (message >= 0) {
        cpPartnerPawn* pPawn = static_cast<cpPartnerPawn*>(mpModel->getRootComponent()->find(cpPartnerPawn::DTI, true, true));
        if (pPawn) {
            pPawn->reqPawnVoice(message, false);
        }
    }
}

void cHumanActSetNpcMotMyRoom::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x401;
    bool changeMotion = false;
    if (mIsCancel && mCancelNPCMotIndex) {
        mNextNPCMotIndex = mCancelNPCMotIndex;
        changeMotion = true;
    } else if (mNPCMotTimer < 0.0f) {
        if (!mIsLoop) {
            changeMotion = mpHuman->getMotion(MOT_BASE)->isMotionEnd();
        }
    } else {
        mNPCMotTimer -= sMain::getInstance()->getDeltaTime();
        if (mNPCMotTimer < 0.0f) {
            changeMotion = true;
        }
    }
    cpFsmItem* pFsmItem = static_cast<cpFsmItem*>(mpModel->getRootComponent()->find(cpFsmItem::DTI, true, true));
    if (changeMotion) {
        mNPCMotTimer = -1.0f;
        f32 inter = -1.0f;
        u16 haveItem = 0;
        s16 itemMotNo = -1;
        s16 message = -1;
        s16 fingerMotNo = -1;
        mNPCMotIndex = mNextNPCMotIndex;
        u32 motion = 0x800;
        s16 finerMotNo = -1;
        if (getEmotion() == 0) {
            if (!sNpcManager::getInstance()->isMotionFinishMyRoom(mMotNo, mNextNPCMotIndex)) {
                motion = sNpcManager::getInstance()->getNPCMotMyRoom(mMotNo, mNextNPCMotIndex, mCancelNPCMotIndex, mNPCMotTimer, inter, haveItem, itemMotNo, message, mSex, mIsCancel);
            }
        } else {
            mIsLoop = false;
            if (sNpcManager::getInstance()->isMotionFinishEmoMyRoom(mMotNo, mNextNPCMotIndex)) {
                fingerMotNo = 0xe6;
            } else {
                s16 loop;
                motion = sNpcManager::getInstance()->getNPCEmoMyRoom(mMotNo, mNextNPCMotIndex, mCancelNPCMotIndex, finerMotNo, loop, mSex);
                if (loop) {
                    mIsLoop = true;
                }
            }
        }
        u32 attr = 0;
        bool isTransOff = false;
        if (getEmotion() == 0) {
            isTransOff = sNpcManager::getInstance()->isTransOffMyRoom(mMotNo);
        } else {
            isTransOff = sNpcManager::getInstance()->isTransOffEmoMyRoom(mMotNo);
        }
        if (isTransOff) {
            attr = 9;
        }
        mpModel->setDDOMotion(motion, true, attr, inter, 0.0f, 1.0f);
        if (getEmotion()) {
            u32 finger = static_cast<u8>(motion);
            if (fingerMotNo >= 0) {
                finger = fingerMotNo;
            }
            mpModel->setDDOMotion(MOT_BLEND3, finger | 0xc00, true, 0, -1.0f, 0.0f, 1.0f);
        }
        if (pFsmItem) {
            pFsmItem->setItemMyRoom(haveItem);
            if (itemMotNo != -1) {
                pFsmItem->setItemMotion(itemMotNo);
            }
        }
        if (message >= 0) {
            cpPartnerPawn* pPawn = static_cast<cpPartnerPawn*>(mpModel->getRootComponent()->find(cpPartnerPawn::DTI, true, true));
            if (pPawn) {
                pPawn->reqPawnVoice(message, false);
            }
        }
    }
    if (pFsmItem) {
        uModel::Motion* pMot = mpModel->getMotion(MOT_BASE);
        if (pMot->getSequence(1) & (1 << SEQ_DISP_ITEM)) {
            pFsmItem->setDispItem(false);
        } else {
            pFsmItem->setDispItem(true);
        }
    }
}

void cHumanActSetNpcMotMyRoom::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

void cHumanActSetNpcMotMyRoom::setNextMotion() {
    mIsCancel = true;
}

MtObject* cHumanBedAction::MyDTI::newInstance() const {
    return new (16u) cHumanBedAction;
}

void cHumanBedAction::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    mMovePoint = mpHuman->getWorldPos();
                    mWalkMovePoint = mpHuman->getWorldPos();
                    mNowCount = 0;
                    StartPoint = mpModel->getWorldPos();
                    setFallAction(0xFFFFFFFFu);
                    uDDOModel* pTgt = mpHuman->getTarget();
                    if (pTgt != nullptr) {
                        mWalkMovePoint = pTgt->getWorldPos();
                        mMovePoint = pTgt->getWorldPos();
                    }
                    mpHuman->backupCommandTblList();
                    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    mMovePoint = mpHuman->getWorldPos();
                    mWalkMovePoint = mpHuman->getWorldPos();
                    mNowCount = 0;
                    StartPoint = mpModel->getWorldPos();
                    setFallAction(0xFFFFFFFFu);
                    uDDOModel* pTgt = mpHuman->getTarget();
                    if (pTgt != nullptr) {
                        mWalkMovePoint = pTgt->getWorldPos();
                        mMovePoint = pTgt->getWorldPos();
                    }
                    mpHuman->backupCommandTblList();
                    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                mMovePoint = mpHuman->getWorldPos();
                mWalkMovePoint = mpHuman->getWorldPos();
                mNowCount = 0;
                StartPoint = mpModel->getWorldPos();
                setFallAction(0xFFFFFFFFu);
                uDDOModel* pTgt = mpHuman->getTarget();
                if (pTgt != nullptr) {
                    mWalkMovePoint = pTgt->getWorldPos();
                    mMovePoint = pTgt->getWorldPos();
                }
                mpHuman->backupCommandTblList();
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            }
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            mMovePoint = mpHuman->getWorldPos();
            mWalkMovePoint = mpHuman->getWorldPos();
            mNowCount = 0;
            StartPoint = mpModel->getWorldPos();
            setFallAction(0xFFFFFFFFu);
            uDDOModel* pTgt = mpHuman->getTarget();
            if (pTgt != nullptr) {
                mWalkMovePoint = pTgt->getWorldPos();
                mMovePoint = pTgt->getWorldPos();
            }
            mpHuman->backupCommandTblList();
            mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        mMovePoint = mpHuman->getWorldPos();
        mWalkMovePoint = mpHuman->getWorldPos();
        mNowCount = 0;
        StartPoint = mpModel->getWorldPos();
        setFallAction(0xFFFFFFFFu);
        uDDOModel* pTgt = mpHuman->getTarget();
        if (pTgt != nullptr) {
            mWalkMovePoint = pTgt->getWorldPos();
            mMovePoint = pTgt->getWorldPos();
        }
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    }
    mType = 0;
}

__attribute__((weak)) void cHumanBedAction::move() {
    DDON_STUB("cHumanBedAction::move")
    /* stub */
}

void cHumanBedAction::final() {
    this->cHumanActTouchActBase::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cHumanBathtubAction::MyDTI::newInstance() const {
    return new (16u) cHumanBathtubAction;
}

void cHumanBathtubAction::init() {
    cHumanActTouchActBase::init();
    mpModel->mVelocity = MtVector3::AxisY * -10.0f;
    mpModel->mAcceleration = MtVector3::Zero;
    mMovePoint = mpHuman->getWorldPos();
    mMovePointChap = mpHuman->getWorldPos();
    mWalkMovePoint = mpHuman->getWorldPos();
    mNowCount = 0;
    StartPoint = mpModel->getWorldPos();
    setFallAction(0xFFFFFFFFu);
    uDDOModel* pTgt = mpHuman->getTarget();
    if (pTgt != nullptr) {
        mMovePoint = pTgt->getWorldPos();
        mWalkMovePoint = pTgt->getWorldPos();
        mpHuman->setFinalAngleY(pTgt->getAngle().y + 1.57079637f, -1.0f);
    }
    mIsChapChap = false;
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(1, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    mType = 0;
    mRno1 = 2;
}

__attribute__((weak)) void cHumanBathtubAction::move() {
    DDON_STUB("cHumanBathtubAction::move")
    /* stub */
}

void cHumanBathtubAction::final() {
    this->cHumanActTouchActBase::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cHumanActCustomSkillChange::MyDTI::newInstance() const {
    return new (16u) cHumanActCustomSkillChange;
}

void cHumanActCustomSkillChange::preInit() {
    this->cAction::preInit();
}

void cHumanActCustomSkillChange::init() {
    this->cHumanActBase::init();
    mRecoverCommandTbl = true;
    if (mpHuman->isBattleModel()) {
        mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(0, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mRecoverCommandTbl = false;
        this->cAction::mRno0 = 0;
    } else {
        this->cAction::mRno0 = 1;
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
}

void cHumanActCustomSkillChange::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 1;
    switch (mRno0) {
    case 0:
        if (!isActionMotionEnd(MOT_BASE)) {
            break;
        }
        mpHuman->setDrawingSword(false);
        if (!mRecoverCommandTbl) {
            mpHuman->recoverCommandTblList();
            mRecoverCommandTbl = true;
        }
        ++mRno0;
    case 1:
        mpHuman->setDDOMotion(133, true, 0, -1.0f, 0.0f, 1.0f);
        ++mRno0;
    case 2:
        if (!isActionMotionEnd(MOT_BASE) && mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) == 0) {
            break;
        }
        if (mpHuman->isMaster()) {
            mpHuman->requestChangeCSGUIPreDisp();
        }
        ++mRno0;
    case 3:
        if (!isActionMotionEnd(MOT_BASE) && mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) == 1) {
            break;
        }
        if (mpHuman->isMaster()) {
            mpHuman->requestChangeCS();
        }
        ++mRno0;
    case 4:
        if (!isActionMotionEnd(MOT_BASE) && mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 0) {
            break;
        }
        if (mpHuman->mCsChangeState != uHuman::CS_CHANGE_STATE_DEFAULT) {
            break;
        }
        mpHuman->setDDOMotion(134, true, 0, -1.0f, 0.0f, 1.0f);
        ++mRno0;
    case 5:
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
        break;
    }
}

void cHumanActCustomSkillChange::final() {
    cHumanActBase::final();
    if (!mRecoverCommandTbl) {
        mpHuman->recoverCommandTblList();
    }
}

MtObject* cHumanActBaphometEXMWarp::MyDTI::newInstance() const {
    return new (16u) cHumanActBaphometEXMWarp;
}

void cHumanActBaphometEXMWarp::preInit() {
    this->cAction::preInit();
}

void cHumanActBaphometEXMWarp::init() {
    this->cHumanActBase::init();
    mIsAir = false;
    this->cAction::mRno0 = 0;
    uDDOModel* t0 = mpModel;
    t0->mVelocity.z = 0.0f;
    t0->mVelocity.pad_ = 0.0f;
    t0->mVelocity.x = 0.0f;
    t0->mVelocity.y = 0.0f;
    t0->mAcceleration.x = MtVector3::Zero.x;
    t0->mAcceleration.y = MtVector3::Zero.y;
    t0->mAcceleration.z = MtVector3::Zero.z;
    t0->mAcceleration.pad_ = 0.0f;
    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        mIsAir = true;
    } else {
        this->cAction::mRno0 = 10;
    }
    uHuman* v0_3 = mpHuman;
    mIsAlreadyNoCommand = false;
    uHuman* v1_3;
    if (v0_3->mpKeyCommand == nullptr) {
        v1_3 = v0_3;
    } else {
        if (v0_3->mpKeyCommand->mIsActiveCheckCommand) {
            if (!v0_3->mpKeyCommand->isActive()) {
                v1_3 = v0_3;
            } else {
                v0_3->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_ACT);
                v1_3 = mpHuman;
            }
        } else {
            mIsAlreadyNoCommand = true;
            v1_3 = v0_3;
        }
    }
    cpActionRequest* t1 = v1_3->getActionRequestPtr();
    t1->mFallAction = 0xFFFFFFFF;
    t1->mLandAction = 0xFFFFFFFF;
    mDrawMode = v1_3->mDrawMode;
}

void cHumanActBaphometEXMWarp::move() {
    cHumanActBase::move();
    mpHuman->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_RIM_WARP);
    switch (mRno0) {
    case 0:
        mpHuman->setDDOMotion(17, true, 0, -1.0f, 0.0f, 1.0f);
        ++mRno0;
    case 1:
        if (mpModel->getScrCollisionPtr()->isHitLand()) {
            mpModel->mObjStatus |= 1;
            mIsAir = false;
            mpHuman->setDDOMotion(15, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0 = 2;
        } else {
            mpModel->mObjStatus |= 2;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 10;
        }
        break;
    case 10:
        if (mpHuman->getActMgrPtr() != nullptr && mpHuman->getActMgrPtr()->getActionNo() == 397) {
            mRno0 = 12;
            break;
        }
        {
            bool setMotion = false;
            cpOcdCtrl* pOcdCtrl = mpHuman->getOcdCtrlPtr();
            if (pOcdCtrl != nullptr) {
                setMotion = pOcdCtrl->isOcdActive(0x100d);
            }
            if (!mIsAlreadyNoCommand && !setMotion) {
                mpHuman->setDDOMotion(303, true, 0, -1.0f, 0.0f, 1.0f);
            }
        }
        mPrepareTimer = 90.0f;
        ++mRno0;
    case 11:
        mpModel->mObjStatus |= 1;
        mPrepareTimer -= sMain::getInstance()->getDeltaTime();
        if (mPrepareTimer > 0.0f) {
            break;
        }
        mpModel->setMotionSpeed(0, 0.0f);
        ++mRno0;
    case 12:
        mpModel->mObjStatus |= 1;
        mpHuman->setDrawMode(0);
        mpHuman->reqBaphometWarpEffect(mpHuman->getWorldPos(), true);
        mPrepareTimer = 30.0f;
        ++mRno0;
    case 13:
        mpModel->mObjStatus |= 1;
        mPrepareTimer -= sMain::getInstance()->getDeltaTime();
        if (mPrepareTimer > 0.0f) {
            break;
        }
        if (mpHuman->isMaster()) {
            mpHuman->startBaphometWarp();
        }
        ++mRno0;
        break;
    case 14:
        mpModel->mObjStatus |= 1;
        break;
    }
}

void cHumanActBaphometEXMWarp::final() {
    cHumanActBase::final();
    mpHuman->setDrawMode(mDrawMode);
    if (mpHuman->mpKeyCommand != nullptr && mpHuman->mpKeyCommand->isActive()) {
        mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
    }
    mpModel->setMotionSpeed(0, 1.0f);
    if (mpHuman->getActMgrPtr() != nullptr && mpHuman->getActMgrPtr()->mRequestActNo != nHuman::ACT_PL_BAPHOMET_EXM_WARP_END) {
        mpHuman->startBaphometWarp();
    }
}

MtObject* cHumanActBaphometEXMWarpEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActBaphometEXMWarpEnd;
}

void cHumanActBaphometEXMWarpEnd::preInit() {
    this->cAction::preInit();
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    if (mpModel != nullptr) {
        t0->notifyDivideWarpPlayer(true, cContextInterface::getPlCharacterId(mpModel->mContextInterface.mpContextInstance));
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm != nullptr) {
            if (pHm->uDDOModel::mIsHuman) {
                pHm->callbackWarpInStage();
            }
        }
    } else {
        t0->notifyDivideWarpPlayer(true, 0u);
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm != nullptr) {
            if (pHm->uDDOModel::mIsHuman) {
                pHm->callbackWarpInStage();
            }
        }
    }
}

void cHumanActBaphometEXMWarpEnd::init() {
    this->cHumanActBase::init();
    if (!mpHuman->isMaster()) {
        mpHuman->reqBaphometWarpEffect(mpHuman->getWorldPos(), false);
    }
    mpHuman->initInstantDeath();
}

void cHumanActBaphometEXMWarpEnd::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    setEndAction(0);
    endActionNoSend();
}

void cHumanActBaphometEXMWarpEnd::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

const MtDTI& cHumanActBase::getDTI() const {
    return cHumanActBase::DTI;
}

const MtDTI& cHumanActLost::getDTI() const {
    return cHumanActLost::DTI;
}

const MtDTI& cHumanActTouchActBase::getDTI() const {
    return cHumanActTouchActBase::DTI;
}

const MtDTI& cHumanActErosionRescue::getDTI() const {
    return cHumanActErosionRescue::DTI;
}

const MtDTI& cHumanActSitChairBegin::getDTI() const {
    return cHumanActSitChairBegin::DTI;
}

const MtDTI& cHumanActFootwork::getDTI() const {
    return cHumanActFootwork::DTI;
}

const MtDTI& cHumanActWalk::getDTI() const {
    return cHumanActWalk::DTI;
}

const MtDTI& cHumanActRun::getDTI() const {
    return cHumanActRun::DTI;
}

const MtDTI& cHumanActAutoRunBase::getDTI() const {
    return cHumanActAutoRunBase::DTI;
}

const MtDTI& cHumanActStraightAutoRun::getDTI() const {
    return cHumanActStraightAutoRun::DTI;
}

const MtDTI& cHumanActHomingAutoRun::getDTI() const {
    return cHumanActHomingAutoRun::DTI;
}

const MtDTI& cHumanActDash::getDTI() const {
    return cHumanActDash::DTI;
}

const MtDTI& cHumanActDashStop::getDTI() const {
    return cHumanActDashStop::DTI;
}

const MtDTI& cHumanActDashTurn::getDTI() const {
    return cHumanActDashTurn::DTI;
}

const MtDTI& cHumanActMotionPlay::getDTI() const {
    return cHumanActMotionPlay::DTI;
}

const MtDTI& cHumanActJump::getDTI() const {
    return cHumanActJump::DTI;
}

const MtDTI& cHumanActVerticalJump::getDTI() const {
    return cHumanActVerticalJump::DTI;
}

const MtDTI& cHumanActCommonLand::getDTI() const {
    return cHumanActCommonLand::DTI;
}

const MtDTI& cHumanActDashJump::getDTI() const {
    return cHumanActDashJump::DTI;
}

const MtDTI& cHumanActDashLand::getDTI() const {
    return cHumanActDashLand::DTI;
}

const MtDTI& cHumanActCatapultJump::getDTI() const {
    return cHumanActCatapultJump::DTI;
}

const MtDTI& cHumanActDead::getDTI() const {
    return cHumanActDead::DTI;
}

const MtDTI& cHumanActFall::getDTI() const {
    return cHumanActFall::DTI;
}

const MtDTI& cHumanActFallDown::getDTI() const {
    return cHumanActFallDown::DTI;
}

const MtDTI& cHumanActCatchBase::getDTI() const {
    return cHumanActCatchBase::DTI;
}

const MtDTI& cHumanActCaughtBase::getDTI() const {
    return cHumanActCaughtBase::DTI;
}

const MtDTI& cHumanActClutched::getDTI() const {
    return cHumanActClutched::DTI;
}

const MtDTI& cHumanActGraspedLoop::getDTI() const {
    return cHumanActGraspedLoop::DTI;
}

const MtDTI& cHumanActBowAttackWait::getDTI() const {
    return cHumanActBowAttackWait::DTI;
}

const MtDTI& cHumanActBowAttackMove::getDTI() const {
    return cHumanActBowAttackMove::DTI;
}

const MtDTI& cHumanActBowAttackEnd::getDTI() const {
    return cHumanActBowAttackEnd::DTI;
}

const MtDTI& cHumanActInjuredStart::getDTI() const {
    return cHumanActInjuredStart::DTI;
}

const MtDTI& cHumanActInjuredLoop::getDTI() const {
    return cHumanActInjuredLoop::DTI;
}

const MtDTI& cHumanActInjuredLoopNext::getDTI() const {
    return cHumanActInjuredLoopNext::DTI;
}

const MtDTI& cHumanActInjuredRecover::getDTI() const {
    return cHumanActInjuredRecover::DTI;
}

const MtDTI& cHumanActRescue::getDTI() const {
    return cHumanActRescue::DTI;
}

const MtDTI& cHumanActRescueEnd::getDTI() const {
    return cHumanActRescueEnd::DTI;
}

const MtDTI& cHumanActShrinkBase::getDTI() const {
    return cHumanActShrinkBase::DTI;
}

const MtDTI& cHumanActShrink::getDTI() const {
    return cHumanActShrink::DTI;
}

const MtDTI& cHumanActShrinkAir::getDTI() const {
    return cHumanActShrinkAir::DTI;
}

const MtDTI& cHumanActShrinkLanding::getDTI() const {
    return cHumanActShrinkLanding::DTI;
}

const MtDTI& cHumanActUkemi::getDTI() const {
    return cHumanActUkemi::DTI;
}

const MtDTI& cHumanActBlow::getDTI() const {
    return cHumanActBlow::DTI;
}

const MtDTI& cHumanActEarthQuake::getDTI() const {
    return cHumanActEarthQuake::DTI;
}

const MtDTI& cHumanActBlowLanding::getDTI() const {
    return cHumanActBlowLanding::DTI;
}

const MtDTI& cHumanActDown::getDTI() const {
    return cHumanActDown::DTI;
}

const MtDTI& cHumanActDownDamage::getDTI() const {
    return cHumanActDownDamage::DTI;
}

const MtDTI& cHumanActSleep::getDTI() const {
    return cHumanActSleep::DTI;
}

const MtDTI& cHumanActStun::getDTI() const {
    return cHumanActStun::DTI;
}

const MtDTI& cHumanActStunRecovery::getDTI() const {
    return cHumanActStunRecovery::DTI;
}

const MtDTI& cHumanActElectric::getDTI() const {
    return cHumanActElectric::DTI;
}

const MtDTI& cHumanActElectricRecovery::getDTI() const {
    return cHumanActElectricRecovery::DTI;
}

const MtDTI& cHumanActSpread::getDTI() const {
    return cHumanActSpread::DTI;
}

const MtDTI& cHumanActSpreadRecovery::getDTI() const {
    return cHumanActSpreadRecovery::DTI;
}

const MtDTI& cHumanActFreeze::getDTI() const {
    return cHumanActFreeze::DTI;
}

const MtDTI& cHumanActFreezeRecovery::getDTI() const {
    return cHumanActFreezeRecovery::DTI;
}

const MtDTI& cHumanActStone::getDTI() const {
    return cHumanActStone::DTI;
}

const MtDTI& cHumanActStoneRecovery::getDTI() const {
    return cHumanActStoneRecovery::DTI;
}

const MtDTI& cHumanActStoneLost::getDTI() const {
    return cHumanActStoneLost::DTI;
}

const MtDTI& cHumanActErosionLost::getDTI() const {
    return cHumanActErosionLost::DTI;
}

const MtDTI& cHumanActLostEnd::getDTI() const {
    return cHumanActLostEnd::DTI;
}

const MtDTI& cHumanActWakeUp::getDTI() const {
    return cHumanActWakeUp::DTI;
}

const MtDTI& cHumanActHugeble::getDTI() const {
    return cHumanActHugeble::DTI;
}

const MtDTI& cHumanActEmotionBase::getDTI() const {
    return cHumanActEmotionBase::DTI;
}

const MtDTI& cHumanActEmotion::getDTI() const {
    return cHumanActEmotion::DTI;
}

const MtDTI& cHumanActEmotionLoopBegin::getDTI() const {
    return cHumanActEmotionLoopBegin::DTI;
}

const MtDTI& cHumanActEmotionLoop::getDTI() const {
    return cHumanActEmotionLoop::DTI;
}

const MtDTI& cHumanActEmotionLoopEnd::getDTI() const {
    return cHumanActEmotionLoopEnd::DTI;
}

const MtDTI& cHumanActEmotionLoopEndManual::getDTI() const {
    return cHumanActEmotionLoopEndManual::DTI;
}

const MtDTI& cHumanActEmotionLoopEndNoIK::getDTI() const {
    return cHumanActEmotionLoopEndNoIK::DTI;
}

const MtDTI& cHumanActEmotionMoving::getDTI() const {
    return cHumanActEmotionMoving::DTI;
}

const MtDTI& cHumanActEmotionRabbitJump::getDTI() const {
    return cHumanActEmotionRabbitJump::DTI;
}

const MtDTI& cHumanActEmotionRabbitJumpJump::getDTI() const {
    return cHumanActEmotionRabbitJumpJump::DTI;
}

const MtDTI& cHumanActEmotionRabbitJumpEnd::getDTI() const {
    return cHumanActEmotionRabbitJumpEnd::DTI;
}

const MtDTI& cHumanActChangeBattleMode::getDTI() const {
    return cHumanActChangeBattleMode::DTI;
}

const MtDTI& cHumanActChangeBattleModeAir::getDTI() const {
    return cHumanActChangeBattleModeAir::DTI;
}

const MtDTI& cHumanCustomDodgeBeforeBase::getDTI() const {
    return cHumanCustomDodgeBeforeBase::DTI;
}

const MtDTI& cHumanCustomDodgeAfterBase::getDTI() const {
    return cHumanCustomDodgeAfterBase::DTI;
}

const MtDTI& cHumanActStaminaOutWalk::getDTI() const {
    return cHumanActStaminaOutWalk::DTI;
}

const MtDTI& cHumanActStaminaRefresh::getDTI() const {
    return cHumanActStaminaRefresh::DTI;
}

const MtDTI& cHumanActStaminaRecover::getDTI() const {
    return cHumanActStaminaRecover::DTI;
}

const MtDTI& cHumanActStaminaOutLand::getDTI() const {
    return cHumanActStaminaOutLand::DTI;
}

const MtDTI& cHumanActWallStop::getDTI() const {
    return cHumanActWallStop::DTI;
}

const MtDTI& cHumanActHumitodomari::getDTI() const {
    return cHumanActHumitodomari::DTI;
}

const MtDTI& cHumanActItemPickOutWait::getDTI() const {
    return cHumanActItemPickOutWait::DTI;
}

const MtDTI& cHumanActItemPickOut::getDTI() const {
    return cHumanActItemPickOut::DTI;
}

const MtDTI& cHumanActItemThrowPre::getDTI() const {
    return cHumanActItemThrowPre::DTI;
}

const MtDTI& cHumanActItemThrow::getDTI() const {
    return cHumanActItemThrow::DTI;
}

const MtDTI& cHumanActItemFinish::getDTI() const {
    return cHumanActItemFinish::DTI;
}

const MtDTI& cHumanActAltitudeFall::getDTI() const {
    return cHumanActAltitudeFall::DTI;
}

const MtDTI& cHumanActAltitudeFallLand::getDTI() const {
    return cHumanActAltitudeFallLand::DTI;
}

const MtDTI& cHumanActSlipSlope::getDTI() const {
    return cHumanActSlipSlope::DTI;
}

const MtDTI& cHumanActSlipSlopeEnd::getDTI() const {
    return cHumanActSlipSlopeEnd::DTI;
}

const MtDTI& cHumanActCatapult::getDTI() const {
    return cHumanActCatapult::DTI;
}

const MtDTI& cHumanActTouchAct::getDTI() const {
    return cHumanActTouchAct::DTI;
}

const MtDTI& cHumanActTouchActLoop::getDTI() const {
    return cHumanActTouchActLoop::DTI;
}

const MtDTI& cHumanActOnsenIn::getDTI() const {
    return cHumanActOnsenIn::DTI;
}

const MtDTI& cHumanActWeatherForecast::getDTI() const {
    return cHumanActWeatherForecast::DTI;
}

const MtDTI& cHumanActStaminaRescue::getDTI() const {
    return cHumanActStaminaRescue::DTI;
}

const MtDTI& cHumanActOcdRescue::getDTI() const {
    return cHumanActOcdRescue::DTI;
}

const MtDTI& cHumanActReceiveErosionRescue::getDTI() const {
    return cHumanActReceiveErosionRescue::DTI;
}

const MtDTI& cHumanActReceiveErosionRescueEnd::getDTI() const {
    return cHumanActReceiveErosionRescueEnd::DTI;
}

const MtDTI& cHumanActPutLever::getDTI() const {
    return cHumanActPutLever::DTI;
}

const MtDTI& cHumanActSitChairSuccess::getDTI() const {
    return cHumanActSitChairSuccess::DTI;
}

const MtDTI& cHumanActWarpBegin::getDTI() const {
    return cHumanActWarpBegin::DTI;
}

const MtDTI& cHumanActWarpEnd::getDTI() const {
    return cHumanActWarpEnd::DTI;
}

const MtDTI& cHumanActDeathWarp::getDTI() const {
    return cHumanActDeathWarp::DTI;
}

const MtDTI& cHumanPickUp::getDTI() const {
    return cHumanPickUp::DTI;
}

const MtDTI& cHumanActSetMotion::getDTI() const {
    return cHumanActSetMotion::DTI;
}

const MtDTI& cHumanActSetNpcMotion::getDTI() const {
    return cHumanActSetNpcMotion::DTI;
}

const MtDTI& cHumanActNpcTalk::getDTI() const {
    return cHumanActNpcTalk::DTI;
}

const MtDTI& cHumanActCatchLadder::getDTI() const {
    return cHumanActCatchLadder::DTI;
}

const MtDTI& cHumanActGetOffLadder::getDTI() const {
    return cHumanActGetOffLadder::DTI;
}

const MtDTI& cHumanActGetOffLadderSummit::getDTI() const {
    return cHumanActGetOffLadderSummit::DTI;
}

const MtDTI& cHumanActClimbLadder::getDTI() const {
    return cHumanActClimbLadder::DTI;
}

const MtDTI& cHumanActSlideLadder::getDTI() const {
    return cHumanActSlideLadder::DTI;
}

const MtDTI& cHumanActSlideLadderEnd::getDTI() const {
    return cHumanActSlideLadderEnd::DTI;
}

const MtDTI& cHumanActJumpLadder::getDTI() const {
    return cHumanActJumpLadder::DTI;
}

const MtDTI& cHumanActAirCatchLadder::getDTI() const {
    return cHumanActAirCatchLadder::DTI;
}

const MtDTI& cHumanActFastClimb::getDTI() const {
    return cHumanActFastClimb::DTI;
}

const MtDTI& cHumanActShrinkLadder::getDTI() const {
    return cHumanActShrinkLadder::DTI;
}

const MtDTI& cHumanActPawnFollowWarp::getDTI() const {
    return cHumanActPawnFollowWarp::DTI;
}

const MtDTI& cHumanActPawnPartyIn::getDTI() const {
    return cHumanActPawnPartyIn::DTI;
}

const MtDTI& cHumanActPawnTalk::getDTI() const {
    return cHumanActPawnTalk::DTI;
}

const MtDTI& cHumanActCallWaitting::getDTI() const {
    return cHumanActCallWaitting::DTI;
}

const MtDTI& cHumanActCallWaittingEnd::getDTI() const {
    return cHumanActCallWaittingEnd::DTI;
}

const MtDTI& cHumanActDisconnectWait::getDTI() const {
    return cHumanActDisconnectWait::DTI;
}

const MtDTI& cHumanActDisconnectRecover::getDTI() const {
    return cHumanActDisconnectRecover::DTI;
}

const MtDTI& cHumanActJob09FrightBoardJump::getDTI() const {
    return cHumanActJob09FrightBoardJump::DTI;
}

const MtDTI& cHumanActNpcTurn::getDTI() const {
    return cHumanActNpcTurn::DTI;
}

const MtDTI& cHumanActSetNpcMotMyRoom::getDTI() const {
    return cHumanActSetNpcMotMyRoom::DTI;
}

const MtDTI& cHumanBedAction::getDTI() const {
    return cHumanBedAction::DTI;
}

const MtDTI& cHumanBathtubAction::getDTI() const {
    return cHumanBathtubAction::DTI;
}

const MtDTI& cHumanActCustomSkillChange::getDTI() const {
    return cHumanActCustomSkillChange::DTI;
}

const MtDTI& cHumanActBaphometEXMWarp::getDTI() const {
    return cHumanActBaphometEXMWarp::DTI;
}

const MtDTI& cHumanActBaphometEXMWarpEnd::getDTI() const {
    return cHumanActBaphometEXMWarpEnd::DTI;
}

const MtDTI& cHumanActBowAttackBase::getDTI() const {
    return cHumanActBowAttackBase::DTI;
}

inline cHumanActBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBase::MyDTI cHumanActBase::DTI("cHumanActBase", &::cAction::DTI, 72ul, 0u, 0u);

inline cHumanActFootwork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFootwork::MyDTI cHumanActFootwork::DTI("cHumanActFootwork", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActWalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWalk::MyDTI cHumanActWalk::DTI("cHumanActWalk", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActRun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActRun::MyDTI cHumanActRun::DTI("cHumanActRun", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActAutoRunBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAutoRunBase::MyDTI cHumanActAutoRunBase::DTI("cHumanActAutoRunBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStraightAutoRun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStraightAutoRun::MyDTI cHumanActStraightAutoRun::DTI("cHumanActStraightAutoRun", &::cHumanActAutoRunBase::DTI, 72ul, 0u, 0u);

inline cHumanActHomingAutoRun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActHomingAutoRun::MyDTI cHumanActHomingAutoRun::DTI("cHumanActHomingAutoRun", &::cHumanActAutoRunBase::DTI, 112ul, 0u, 0u);

inline cHumanActDash::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDash::MyDTI cHumanActDash::DTI("cHumanActDash", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActDashStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDashStop::MyDTI cHumanActDashStop::DTI("cHumanActDashStop", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActDashTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDashTurn::MyDTI cHumanActDashTurn::DTI("cHumanActDashTurn", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActMotionPlay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActMotionPlay::MyDTI cHumanActMotionPlay::DTI("cHumanActMotionPlay", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActJump::MyDTI cHumanActJump::DTI("cHumanActJump", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActVerticalJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActVerticalJump::MyDTI cHumanActVerticalJump::DTI("cHumanActVerticalJump", &::cHumanActJump::DTI, 96ul, 0u, 0u);

inline cHumanActCommonLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCommonLand::MyDTI cHumanActCommonLand::DTI("cHumanActCommonLand", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDashJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDashJump::MyDTI cHumanActDashJump::DTI("cHumanActDashJump", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cHumanActDashLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDashLand::MyDTI cHumanActDashLand::DTI("cHumanActDashLand", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActCatapultJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCatapultJump::MyDTI cHumanActCatapultJump::DTI("cHumanActCatapultJump", &::cHumanActBase::DTI, 160ul, 0u, 0u);

inline cHumanActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDead::MyDTI cHumanActDead::DTI("cHumanActDead", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFall::MyDTI cHumanActFall::DTI("cHumanActFall", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cHumanActFallDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFallDown::MyDTI cHumanActFallDown::DTI("cHumanActFallDown", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActCatchBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCatchBase::MyDTI cHumanActCatchBase::DTI("cHumanActCatchBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActCaughtBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCaughtBase::MyDTI cHumanActCaughtBase::DTI("cHumanActCaughtBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActClutched::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActClutched::MyDTI cHumanActClutched::DTI("cHumanActClutched", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActGraspedLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActGraspedLoop::MyDTI cHumanActGraspedLoop::DTI("cHumanActGraspedLoop", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBowAttackBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBowAttackBase::MyDTI cHumanActBowAttackBase::DTI("cHumanActBowAttackBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBowAttackWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBowAttackWait::MyDTI cHumanActBowAttackWait::DTI("cHumanActBowAttackWait", &::cHumanActBowAttackBase::DTI, 72ul, 0u, 0u);

inline cHumanActBowAttackMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBowAttackMove::MyDTI cHumanActBowAttackMove::DTI("cHumanActBowAttackMove", &::cHumanActBowAttackBase::DTI, 72ul, 0u, 0u);

inline cHumanActBowAttackEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBowAttackEnd::MyDTI cHumanActBowAttackEnd::DTI("cHumanActBowAttackEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActInjuredStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActInjuredStart::MyDTI cHumanActInjuredStart::DTI("cHumanActInjuredStart", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActInjuredLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActInjuredLoop::MyDTI cHumanActInjuredLoop::DTI("cHumanActInjuredLoop", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActInjuredLoopNext::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActInjuredLoopNext::MyDTI cHumanActInjuredLoopNext::DTI("cHumanActInjuredLoopNext", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActInjuredRecover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActInjuredRecover::MyDTI cHumanActInjuredRecover::DTI("cHumanActInjuredRecover", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActLost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActLost::MyDTI cHumanActLost::DTI("cHumanActLost", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActRescue::MyDTI cHumanActRescue::DTI("cHumanActRescue", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActRescueEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActRescueEnd::MyDTI cHumanActRescueEnd::DTI("cHumanActRescueEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActShrinkBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrinkBase::MyDTI cHumanActShrinkBase::DTI("cHumanActShrinkBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActShrink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrink::MyDTI cHumanActShrink::DTI("cHumanActShrink", &::cHumanActShrinkBase::DTI, 112ul, 0u, 0u);

inline cHumanActShrinkAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrinkAir::MyDTI cHumanActShrinkAir::DTI("cHumanActShrinkAir", &::cHumanActShrinkBase::DTI, 72ul, 0u, 0u);

inline cHumanActShrinkLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrinkLanding::MyDTI cHumanActShrinkLanding::DTI("cHumanActShrinkLanding", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActUkemi::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActUkemi::MyDTI cHumanActUkemi::DTI("cHumanActUkemi", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBlow::MyDTI cHumanActBlow::DTI("cHumanActBlow", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActEarthQuake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEarthQuake::MyDTI cHumanActEarthQuake::DTI("cHumanActEarthQuake", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBlowLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBlowLanding::MyDTI cHumanActBlowLanding::DTI("cHumanActBlowLanding", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDown::MyDTI cHumanActDown::DTI("cHumanActDown", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActDownDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDownDamage::MyDTI cHumanActDownDamage::DTI("cHumanActDownDamage", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSleep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSleep::MyDTI cHumanActSleep::DTI("cHumanActSleep", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStun::MyDTI cHumanActStun::DTI("cHumanActStun", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStunRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStunRecovery::MyDTI cHumanActStunRecovery::DTI("cHumanActStunRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActElectric::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActElectric::MyDTI cHumanActElectric::DTI("cHumanActElectric", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActElectricRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActElectricRecovery::MyDTI cHumanActElectricRecovery::DTI("cHumanActElectricRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSpread::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSpread::MyDTI cHumanActSpread::DTI("cHumanActSpread", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSpreadRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSpreadRecovery::MyDTI cHumanActSpreadRecovery::DTI("cHumanActSpreadRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActFreeze::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFreeze::MyDTI cHumanActFreeze::DTI("cHumanActFreeze", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cHumanActFreezeRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFreezeRecovery::MyDTI cHumanActFreezeRecovery::DTI("cHumanActFreezeRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStone::MyDTI cHumanActStone::DTI("cHumanActStone", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStoneRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStoneRecovery::MyDTI cHumanActStoneRecovery::DTI("cHumanActStoneRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStoneLost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStoneLost::MyDTI cHumanActStoneLost::DTI("cHumanActStoneLost", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActErosionLost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActErosionLost::MyDTI cHumanActErosionLost::DTI("cHumanActErosionLost", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActLostEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActLostEnd::MyDTI cHumanActLostEnd::DTI("cHumanActLostEnd", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActWakeUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWakeUp::MyDTI cHumanActWakeUp::DTI("cHumanActWakeUp", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActHugeble::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActHugeble::MyDTI cHumanActHugeble::DTI("cHumanActHugeble", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionBase::MyDTI cHumanActEmotionBase::DTI("cHumanActEmotionBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotion::MyDTI cHumanActEmotion::DTI("cHumanActEmotion", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoopBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoopBegin::MyDTI cHumanActEmotionLoopBegin::DTI("cHumanActEmotionLoopBegin", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoop::MyDTI cHumanActEmotionLoop::DTI("cHumanActEmotionLoop", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoopEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoopEnd::MyDTI cHumanActEmotionLoopEnd::DTI("cHumanActEmotionLoopEnd", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoopEndManual::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoopEndManual::MyDTI cHumanActEmotionLoopEndManual::DTI("cHumanActEmotionLoopEndManual", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoopEndNoIK::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoopEndNoIK::MyDTI cHumanActEmotionLoopEndNoIK::DTI("cHumanActEmotionLoopEndNoIK", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionMoving::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionMoving::MyDTI cHumanActEmotionMoving::DTI("cHumanActEmotionMoving", &::cHumanActEmotionBase::DTI, 80ul, 0u, 0u);

inline cHumanActEmotionRabbitJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionRabbitJump::MyDTI cHumanActEmotionRabbitJump::DTI("cHumanActEmotionRabbitJump", &::cHumanActEmotionBase::DTI, 80ul, 0u, 0u);

inline cHumanActEmotionRabbitJumpJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionRabbitJumpJump::MyDTI cHumanActEmotionRabbitJumpJump::DTI("cHumanActEmotionRabbitJumpJump", &::cHumanActEmotionBase::DTI, 88ul, 0u, 0u);

inline cHumanActEmotionRabbitJumpEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionRabbitJumpEnd::MyDTI cHumanActEmotionRabbitJumpEnd::DTI("cHumanActEmotionRabbitJumpEnd", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActChangeBattleMode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActChangeBattleMode::MyDTI cHumanActChangeBattleMode::DTI("cHumanActChangeBattleMode", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActChangeBattleModeAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActChangeBattleModeAir::MyDTI cHumanActChangeBattleModeAir::DTI("cHumanActChangeBattleModeAir", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanCustomBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanCustomBase::MyDTI cHumanCustomBase::DTI("cHumanCustomBase", &::cHumanActBase::DTI, 72ul, 0u, 1u);

inline cHumanCustomDodgeBeforeBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanCustomDodgeBeforeBase::MyDTI cHumanCustomDodgeBeforeBase::DTI("cHumanCustomDodgeBeforeBase", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cHumanCustomDodgeAfterBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanCustomDodgeAfterBase::MyDTI cHumanCustomDodgeAfterBase::DTI("cHumanCustomDodgeAfterBase", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cHumanActStaminaOutWalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaOutWalk::MyDTI cHumanActStaminaOutWalk::DTI("cHumanActStaminaOutWalk", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActStaminaRefresh::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaRefresh::MyDTI cHumanActStaminaRefresh::DTI("cHumanActStaminaRefresh", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActStaminaRecover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaRecover::MyDTI cHumanActStaminaRecover::DTI("cHumanActStaminaRecover", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStaminaOutLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaOutLand::MyDTI cHumanActStaminaOutLand::DTI("cHumanActStaminaOutLand", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActWallStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallStop::MyDTI cHumanActWallStop::DTI("cHumanActWallStop", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActHumitodomari::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActHumitodomari::MyDTI cHumanActHumitodomari::DTI("cHumanActHumitodomari", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActItemPickOutWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemPickOutWait::MyDTI cHumanActItemPickOutWait::DTI("cHumanActItemPickOutWait", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActItemPickOut::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemPickOut::MyDTI cHumanActItemPickOut::DTI("cHumanActItemPickOut", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActItemThrowPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemThrowPre::MyDTI cHumanActItemThrowPre::DTI("cHumanActItemThrowPre", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActItemThrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemThrow::MyDTI cHumanActItemThrow::DTI("cHumanActItemThrow", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActItemFinish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemFinish::MyDTI cHumanActItemFinish::DTI("cHumanActItemFinish", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActAltitudeFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAltitudeFall::MyDTI cHumanActAltitudeFall::DTI("cHumanActAltitudeFall", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActAltitudeFallLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAltitudeFallLand::MyDTI cHumanActAltitudeFallLand::DTI("cHumanActAltitudeFallLand", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSlipSlope::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSlipSlope::MyDTI cHumanActSlipSlope::DTI("cHumanActSlipSlope", &::cHumanActBase::DTI, 176ul, 0u, 0u);

inline cHumanActSlipSlopeEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSlipSlopeEnd::MyDTI cHumanActSlipSlopeEnd::DTI("cHumanActSlipSlopeEnd", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanActCatapult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCatapult::MyDTI cHumanActCatapult::DTI("cHumanActCatapult", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActTouchActBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActTouchActBase::MyDTI cHumanActTouchActBase::DTI("cHumanActTouchActBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActTouchAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActTouchAct::MyDTI cHumanActTouchAct::DTI("cHumanActTouchAct", &::cHumanActTouchActBase::DTI, 88ul, 0u, 0u);

inline cHumanActTouchActLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActTouchActLoop::MyDTI cHumanActTouchActLoop::DTI("cHumanActTouchActLoop", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActOnsenIn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActOnsenIn::MyDTI cHumanActOnsenIn::DTI("cHumanActOnsenIn", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActWeatherForecast::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWeatherForecast::MyDTI cHumanActWeatherForecast::DTI("cHumanActWeatherForecast", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStaminaRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaRescue::MyDTI cHumanActStaminaRescue::DTI("cHumanActStaminaRescue", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActOcdRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActOcdRescue::MyDTI cHumanActOcdRescue::DTI("cHumanActOcdRescue", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActErosionRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActErosionRescue::MyDTI cHumanActErosionRescue::DTI("cHumanActErosionRescue", &::cHumanActTouchActBase::DTI, 112ul, 0u, 0u);

inline cHumanActReceiveErosionRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActReceiveErosionRescue::MyDTI cHumanActReceiveErosionRescue::DTI("cHumanActReceiveErosionRescue", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActReceiveErosionRescueEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActReceiveErosionRescueEnd::MyDTI cHumanActReceiveErosionRescueEnd::DTI("cHumanActReceiveErosionRescueEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActPutLever::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActPutLever::MyDTI cHumanActPutLever::DTI("cHumanActPutLever", &::cHumanActTouchActBase::DTI, 112ul, 0u, 0u);

inline cHumanActSitChairBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSitChairBegin::MyDTI cHumanActSitChairBegin::DTI("cHumanActSitChairBegin", &::cHumanActTouchActBase::DTI, 112ul, 0u, 0u);

inline cHumanActSitChairSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSitChairSuccess::MyDTI cHumanActSitChairSuccess::DTI("cHumanActSitChairSuccess", &::cHumanActTouchAct::DTI, 96ul, 0u, 0u);

inline cHumanActWarpBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWarpBegin::MyDTI cHumanActWarpBegin::DTI("cHumanActWarpBegin", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActWarpEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWarpEnd::MyDTI cHumanActWarpEnd::DTI("cHumanActWarpEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDeathWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDeathWarp::MyDTI cHumanActDeathWarp::DTI("cHumanActDeathWarp", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanPickUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanPickUp::MyDTI cHumanPickUp::DTI("cHumanPickUp", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSetMotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSetMotion::MyDTI cHumanActSetMotion::DTI("cHumanActSetMotion", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSetNpcMotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSetNpcMotion::MyDTI cHumanActSetNpcMotion::DTI("cHumanActSetNpcMotion", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActNpcTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActNpcTalk::MyDTI cHumanActNpcTalk::DTI("cHumanActNpcTalk", &::cHumanActBase::DTI, 104ul, 0u, 0u);

inline cHumanActCatchLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCatchLadder::MyDTI cHumanActCatchLadder::DTI("cHumanActCatchLadder", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActGetOffLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActGetOffLadder::MyDTI cHumanActGetOffLadder::DTI("cHumanActGetOffLadder", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActGetOffLadderSummit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActGetOffLadderSummit::MyDTI cHumanActGetOffLadderSummit::DTI("cHumanActGetOffLadderSummit", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanActClimbLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActClimbLadder::MyDTI cHumanActClimbLadder::DTI("cHumanActClimbLadder", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanActSlideLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSlideLadder::MyDTI cHumanActSlideLadder::DTI("cHumanActSlideLadder", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActSlideLadderEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSlideLadderEnd::MyDTI cHumanActSlideLadderEnd::DTI("cHumanActSlideLadderEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActJumpLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActJumpLadder::MyDTI cHumanActJumpLadder::DTI("cHumanActJumpLadder", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActAirCatchLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAirCatchLadder::MyDTI cHumanActAirCatchLadder::DTI("cHumanActAirCatchLadder", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActFastClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFastClimb::MyDTI cHumanActFastClimb::DTI("cHumanActFastClimb", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActShrinkLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrinkLadder::MyDTI cHumanActShrinkLadder::DTI("cHumanActShrinkLadder", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActPawnFollowWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActPawnFollowWarp::MyDTI cHumanActPawnFollowWarp::DTI("cHumanActPawnFollowWarp", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActPawnPartyIn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActPawnPartyIn::MyDTI cHumanActPawnPartyIn::DTI("cHumanActPawnPartyIn", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActPawnTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActPawnTalk::MyDTI cHumanActPawnTalk::DTI("cHumanActPawnTalk", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActCallWaitting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCallWaitting::MyDTI cHumanActCallWaitting::DTI("cHumanActCallWaitting", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActCallWaittingEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCallWaittingEnd::MyDTI cHumanActCallWaittingEnd::DTI("cHumanActCallWaittingEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDisconnectWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDisconnectWait::MyDTI cHumanActDisconnectWait::DTI("cHumanActDisconnectWait", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDisconnectRecover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDisconnectRecover::MyDTI cHumanActDisconnectRecover::DTI("cHumanActDisconnectRecover", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActJob09FrightBoardJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActJob09FrightBoardJump::MyDTI cHumanActJob09FrightBoardJump::DTI("cHumanActJob09FrightBoardJump", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActNpcTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActNpcTurn::MyDTI cHumanActNpcTurn::DTI("cHumanActNpcTurn", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActSetNpcMotMyRoom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSetNpcMotMyRoom::MyDTI cHumanActSetNpcMotMyRoom::DTI("cHumanActSetNpcMotMyRoom", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanBedAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanBedAction::MyDTI cHumanBedAction::DTI("cHumanBedAction", &::cHumanActTouchActBase::DTI, 144ul, 0u, 0u);

inline cHumanBathtubAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanBathtubAction::MyDTI cHumanBathtubAction::DTI("cHumanBathtubAction", &::cHumanActTouchActBase::DTI, 160ul, 0u, 0u);

inline cHumanActCustomSkillChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCustomSkillChange::MyDTI cHumanActCustomSkillChange::DTI("cHumanActCustomSkillChange", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBaphometEXMWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBaphometEXMWarp::MyDTI cHumanActBaphometEXMWarp::DTI("cHumanActBaphometEXMWarp", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActBaphometEXMWarpEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBaphometEXMWarpEnd::MyDTI cHumanActBaphometEXMWarpEnd::DTI("cHumanActBaphometEXMWarpEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

template sItemManager::stRequest* sItemManager::cItemBag::useItemReq<sPlayerManager>(const char*, unsigned int, void(sPlayerManager::*)(void*), void*);

template sItemManager::stRequest* sItemManager::cItemBag::checkItemReq<sPlayerManager>(const char*, unsigned int, void(sPlayerManager::*)(void*), void*);

