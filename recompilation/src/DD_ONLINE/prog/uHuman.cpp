// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uHuman.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "cAction.h"
#include "../../XFramework/cArea.h"
#include "cBlowShrinkDmInfo.h"
#include "cChildRegionStatus.h"
#include "cComponentManager.h"
#include "cContext.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEditParam.h"
#include "cEfcHandle.h"
#include "cEquipData.h"
#include "cEvaluation.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cGuardInfo.h"
#include "cHitGeom.h"
#include "cHitInfoAfter.h"
#include "cHitNode.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "cOcdBadStatus.h"
#include "cOcdBase.h"
#include "cOcdCustomReqInfo.h"
#include "cOcdDamageInfo.h"
#include "cOcdEnchant.h"
#include "cOcdGoodStatusHuman.h"
#include "cOcdInfo.h"
#include "cParentRegionStatus.h"
#include "cPcTouchAction.h"
#include "cPlDeadFlow.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "cShlNotifyInfo.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cUnitDieInfo.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpActionSelect.h"
#include "cpAltitudeFallCtrl.h"
#include "cpBakeJoint.h"
#include "cpBakeJointHuman.h"
#include "cpCatchCtrl.h"
#include "cpChantCommand.h"
#include "cpCharacterEdit.h"
#include "cpChargeCtrl.h"
#include "cpCheckWallCliff.h"
#include "cpComponent.h"
#include "cpCorePointCtrl.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpHeadCtrl.h"
#include "cpHmHeadCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpHugeble.h"
#include "cpHumanWarpCtrl.h"
#include "cpIKCtrl.h"
#include "cpInput.h"
#include "cpInvincibleCtrl.h"
#include "cpItemThrow.h"
#include "cpJob01.h"
#include "cpJob02.h"
#include "cpJob03.h"
#include "cpJob04.h"
#include "cpJob05.h"
#include "cpJob06.h"
#include "cpJob07.h"
#include "cpJob08.h"
#include "cpJob09.h"
#include "cpJobBase.h"
#include "cpJointEx2.h"
#include "cpJointOrder.h"
#include "cpKeepAtkAdjust.h"
#include "cpKeyCommand.h"
#include "cpLayout.h"
#include "cpLegCtrl.h"
#include "cpLockOn.h"
#include "cpMotionFilter.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpOmComponent.h"
#include "cpPathFinding.h"
#include "cpPawnThink.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpSafePos.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShakeCtrl.h"
#include "cpShlCondition.h"
#include "cpShlConditionJob10.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpStateManager.h"
#include "cpTransparencyCtrl.h"
#include "cpVibration.h"
#include "cpWaypoint.h"
#include "cpWorkRate.h"
#include "cpjob10.h"
#include "ctl_storageArray.h"
#include "../../generated/shared/nAbility.h"
#include "../../generated/shared/nAction.h"
#include "nCharacterData.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nKeyCommand.h"
#include "nObjCollision.h"
#include "nOcdMsg.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAbilityList.h"
#include "rAdjustParam.h"
#include "rArchiveListArray.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCharacterEdit.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rEffectProvider.h"
#include "rHeadCtrl.h"
#include "rItemList.h"
#include "rJointEx2.h"
#include "rJointOrder.h"
#include "rJumpParamTbl.h"
#include "rLegCtrl.h"
#include "rLocationData.h"
#include "rMagicChantParam.h"
#include "rMotionFilter.h"
#include "../../XFramework/rMotionList.h"
#include "rMotionParam.h"
#include "rObjCollision.h"
#include "rOcdParam.h"
#include "rRegionStatusParam.h"
#include "rShakeCtrl.h"
#include "rSoundAttributeSe.h"
#include "../../XFramework/rSoundRequest.h"
#include "rStageInfo.h"
#include "rStaminaDecTbl.h"
#include "res_ptr.h"
#include "sAIPawnSys.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBakingJointOrder.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sMyRoom.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sObjCollision.h"
#include "sObjCondition.h"
#include "sOmManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCharacter.h"
#include "uCnsBowUpper.h"
#include "uCnsTurnUpper.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uCustomSimSoftBody.h"
#include "uDDOModel.h"
#include "uEffectExt.h"
#include "uEnemy.h"
#include "uGUIGaugeNpc.h"
#include "uHumanEnemy.h"
#include "uJobEquip.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uPlayer.h"
#include "uShlBase.h"
#include "uShlComponentCtrl.h"
#include "uShlCondition.h"
#include "uShlCustomCondition.h"
#include "uShlEnchant.h"
#include "uShlFriendSupport.h"
#include "uShlShortCharge.h"
#include "../../XFramework/uSimSoftBody.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand CommonCommand[46] = {
    {33, 4294967295, 18, 1, 2, 1, 16384, 11, 65535, 1, 13, 0, 255, false},
    {33, 4294967295, 18, 1, 1, 1, 16384, 11, 65535, 1, 13, 0, 255, false},
    {35, 4294967295, 18, 1, 0, 2, 16384, 11, 65535, 1, 13, 0, 255, false},
    {32, 4294967295, 18, 1, 2, 1, 16384, 11, 65535, 1, 14, 0, 255, false},
    {32, 4294967295, 18, 1, 1, 1, 16384, 11, 65535, 1, 14, 0, 255, false},
    {34, 4294967295, 18, 1, 0, 2, 16384, 11, 65535, 1, 14, 0, 255, false},
    {7, 14, 0, 0, 4, 1, 0, 0, 65535, 1, 38, 0, 255, true},
    {7, 15, 0, 0, 4, 1, 0, 0, 65535, 1, 38, 0, 255, true},
    {8, 18, 0, 0, 4, 1, 0, 0, 65535, 1, 43, 0, 255, true},
    {7, 18, 0, 0, 4, 1, 0, 0, 65535, 1, 42, 0, 255, true},
    {7, 8, 0, 0, 4, 1, 0, 0, 65535, 1, 38, 0, 255, true},
    {7, 8, 0, 0, 4, 1, 0, 0, 65535, 1, 38, 0, 255, true},
    {7, 9, 0, 0, 4, 1, 0, 0, 65535, 1, 38, 0, 255, true},
    {7, 10, 0, 0, 4, 1, 0, 0, 65535, 1, 38, 0, 255, true},
    {20, 4294967295, 10, 1, 0, 1, 0, 3, 4, 1, 139, 0, 255, false},
    {21, 4294967295, 10, 1, 0, 2, 0, 3, 4, 1, 140, 0, 255, false},
    {355, 354, 0, 0, 4, 0, 0, 0, 65535, 1, 27, 0, 255, true},
    {355, 354, 10, 1, 0, 0, 0, 3, 65535, 0, 27, 0, 255, false},
    {347, 4294967295, 0, 0, 4, 0, 0, 0, 65535, 1, 26, 0, 255, true},
    {348, 4294967295, 0, 0, 4, 0, 0, 0, 65535, 1, 27, 0, 255, true},
    {347, 4294967295, 10, 1, 0, 0, 0, 3, 65535, 0, 26, 0, 255, false},
    {348, 4294967295, 10, 1, 0, 0, 0, 3, 65535, 0, 27, 0, 255, false},
    {17, 7, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {11, 5, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {11, 6, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {12, 4294967295, 10, 1, 1, 1, 0, 3, 4, 0, 151, 0, 255, false},
    {11, 4294967295, 10, 1, 3, 1, 0, 3, 4, 0, 151, 0, 255, false},
    {11, 4294967295, 10, 1, 2, 1, 0, 3, 4, 0, 151, 0, 255, false},
    {7, 4, 9, 2, 3, 1, 0, 0, 65535, 1, 38, 0, 255, true},
    {3, 4294967295, 0, 0, 2, 1, 0, 0, 65535, 1, 40, 0, 255, true},
    {3, 0, 0, 0, 3, 1, 0, 0, 65535, 1, 41, 0, 255, true},
    {4, 4294967295, 0, 0, 3, 1, 0, 0, 65535, 1, 39, 0, 255, true},
    {0, 3, 0, 0, 1, 1, 0, 0, 65535, 1, 0, 0, 255, true},
    {0, 4, 0, 0, 1, 1, 0, 0, 65535, 1, 0, 0, 255, true},
    {8, 7, 0, 0, 1, 1, 0, 0, 65535, 1, 0, 0, 255, true},
    {71, 4294967295, 13, 1, 0, 1, 16384, 1, 2, 1, 28, 0, 255, false},
    {73, 4294967295, 13, 1, 0, 2, 16384, 1, 2, 1, 29, 0, 255, false},
    {72, 4294967295, 13, 1, 0, 2, 16384, 1, 2, 1, 28, 0, 255, false},
    {117, 4294967295, 0, 0, 0, 2, 16384, 0, 65535, 1, 1, 0, 255, false},
    {118, 4294967295, 0, 0, 0, 2, 16384, 0, 65535, 1, 2, 0, 255, false},
    {118, 117, 0, 0, 0, 16, 16384, 65535, 65535, 1, 3, 0, 255, false},
    {25, 117, 0, 0, 0, 16, 0, 65535, 65535, 1, 4, 0, 255, false},
    {79, 78, 10, 1, 0, 0, 0, 65535, 65535, 1, 0, 0, 255, true},
    {209, 208, 0, 1, 2, 0, 0, 0, 65535, 1, 0, 0, 255, false},
    {391, 4294967295, 0, 2, 0, 1, 0, 0, 65535, 1, 153, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction CommonFuncCommandTbl[3] = {
    {10, 32, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
    {11, 9, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

const MtDTI& uHuman::getDTI() const {
    return uHuman::DTI;
}

uHuman::~uHuman() {
    // Approximate from the ELF
    if (mSpecialEquipArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSpecialEquipArray.mpArray));
    }
    mSpecialEquipArray.mpArray = nullptr;
    mSpecialEquipArray.mLength = 0;
    mSpecialEquipArray.mBufsiz = 0;
    if (mEnchantEquipArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEnchantEquipArray.mpArray));
    }
    mEnchantEquipArray.mpArray = nullptr;
    mEnchantEquipArray.mLength = 0;
    mEnchantEquipArray.mBufsiz = 0;
}

__attribute__((weak)) void uHuman::createComponent() {
    DDON_STUB("uHuman::createComponent")
    /* stub */
}

void uHuman::setupComponentPtr() {
    this->uCharacter::setupComponentPtr();
    mpChantCommand = static_cast<cpChantCommand*>(mComponentMgr.getRootComponent()->find(cpChantCommand::DTI, true, true));
    mpJob01 = static_cast<cpJob01*>(mComponentMgr.getRootComponent()->find(cpJob01::DTI, true, true));
    mpJob02 = static_cast<cpJob02*>(mComponentMgr.getRootComponent()->find(cpJob02::DTI, true, true));
    mpJob03 = static_cast<cpJob03*>(mComponentMgr.getRootComponent()->find(cpJob03::DTI, true, true));
    mpJob04 = static_cast<cpJob04*>(mComponentMgr.getRootComponent()->find(cpJob04::DTI, true, true));
    mpJob05 = static_cast<cpJob05*>(mComponentMgr.getRootComponent()->find(cpJob05::DTI, true, true));
    mpJob06 = static_cast<cpJob06*>(mComponentMgr.getRootComponent()->find(cpJob06::DTI, true, true));
    mpJob08 = static_cast<cpJob08*>(mComponentMgr.getRootComponent()->find(cpJob08::DTI, true, true));
    mpJob07 = static_cast<cpJob07*>(mComponentMgr.getRootComponent()->find(cpJob07::DTI, true, true));
    mpJob09 = static_cast<cpJob09*>(mComponentMgr.getRootComponent()->find(cpJob09::DTI, true, true));
    mpJob10 = static_cast<cpJob10*>(mComponentMgr.getRootComponent()->find(cpJob10::DTI, true, true));
    mpKeyCommand = static_cast<cpKeyCommand*>(mComponentMgr.getRootComponent()->find(cpKeyCommand::DTI, true, true));
    mpCharacterEdit = static_cast<cpCharacterEdit*>(mComponentMgr.getRootComponent()->find(cpCharacterEdit::DTI, true, true));
    mpMotionFilter = static_cast<cpMotionFilter*>(mComponentMgr.getRootComponent()->find(cpMotionFilter::DTI, true, true));
    mpHmHeadCtrl = static_cast<cpHmHeadCtrl*>(mComponentMgr.getRootComponent()->find(cpHmHeadCtrl::DTI, true, true));
    mpBakeJoint = static_cast<cpBakeJointHuman*>(mComponentMgr.getRootComponent()->find(cpBakeJoint::DTI, true, true));
    mpTransparencyCtrl = static_cast<cpTransparencyCtrl*>(mComponentMgr.getRootComponent()->find(cpTransparencyCtrl::DTI, true, true));
    mpItemThrow = static_cast<cpItemThrow*>(mComponentMgr.getRootComponent()->find(cpItemThrow::DTI, true, true));
    cpJob01* t0 = mpJob01;
    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u] = static_cast<cpJobBase*>(t0);
    cpJob02* t2 = mpJob02;
    u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_02);
    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u] = static_cast<cpJobBase*>(t2);
    cpJob03* t4 = mpJob03;
    u32 t5 = nHuman::getJobArrayIndex(nHuman::JOB_ID_03);
    mJobCompArray.elems[(t5 <= 9u) ? t5 : 0u] = static_cast<cpJobBase*>(t4);
    cpJob04* t6 = mpJob04;
    u32 t7 = nHuman::getJobArrayIndex(nHuman::JOB_ID_04);
    mJobCompArray.elems[(t7 <= 9u) ? t7 : 0u] = static_cast<cpJobBase*>(t6);
    cpJob05* t8 = mpJob05;
    u32 t9 = nHuman::getJobArrayIndex(nHuman::JOB_ID_05);
    mJobCompArray.elems[(t9 <= 9u) ? t9 : 0u] = static_cast<cpJobBase*>(t8);
    cpJob06* t10 = mpJob06;
    u32 t11 = nHuman::getJobArrayIndex(nHuman::JOB_ID_06);
    mJobCompArray.elems[(t11 <= 9u) ? t11 : 0u] = static_cast<cpJobBase*>(t10);
    cpJob08* t12 = mpJob08;
    u32 t13 = nHuman::getJobArrayIndex(nHuman::JOB_ID_08);
    mJobCompArray.elems[(t13 <= 9u) ? t13 : 0u] = static_cast<cpJobBase*>(t12);
    cpJob07* t14 = mpJob07;
    u32 t15 = nHuman::getJobArrayIndex(nHuman::JOB_ID_07);
    mJobCompArray.elems[(t15 <= 9u) ? t15 : 0u] = static_cast<cpJobBase*>(t14);
    cpJob09* t16 = mpJob09;
    u32 t17 = nHuman::getJobArrayIndex(nHuman::JOB_ID_09);
    mJobCompArray.elems[(t17 <= 9u) ? t17 : 0u] = static_cast<cpJobBase*>(t16);
    cpJob10* t18 = mpJob10;
    u32 t19 = nHuman::getJobArrayIndex(nHuman::JOB_ID_10);
    mJobCompArray.elems[(t19 <= 9u) ? t19 : 0u] = static_cast<cpJobBase*>(t18);
    mpHumanWarpCtrl = static_cast<cpHumanWarpCtrl*>(mComponentMgr.getRootComponent()->find(cpHumanWarpCtrl::DTI, true, true));
}

__attribute__((weak)) void uHuman::setup() {
    DDON_STUB("uHuman::setup")
    /* stub */
}

__attribute__((weak)) void uHuman::kill() {
    DDON_STUB("uHuman::kill")
    /* stub */
}

void uHuman::callbackUpdateAfter() {
    this->uCharacter::callbackUpdateAfter();
    moveLandActJudge();
    if (mIsUpdateAbility) {
        if (getContextPlayerInfo() != nullptr) {
            getContextPlayerInfo()->updateAbility();
        }
    }
    checkStaminaOut();
    mStaminaCtrl.update(*this);
    moveTouchStart();
    mIsHittingShortCharge = false;
    if (mpContextPlayerInfo == nullptr) {
        updateEnchantColInfo();
        if (mIsUseMoveRateInWate) {
            if ((mObjStatus & 8193ul) == 1) {
                mVelocity.x = getMoveRateInWater() * mVelocity.x;
                mVelocity.z = getMoveRateInWater() * mVelocity.z;
            }
        }
        if ((mObjStatus & 1ul) != 0) {
            if (!mIsAirCatchUse) {
                mIsAirCatchUse = true;
            }
        }
        checkCheatAddVelocity();
        checkCheatChageUpdateAfter();
    } else {
        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) <= 1) {
            updateEnchantColInfo();
            if (mIsUseMoveRateInWate) {
                if ((mObjStatus & 8193ul) == 1) {
                    mVelocity.x = getMoveRateInWater() * mVelocity.x;
                    mVelocity.z = getMoveRateInWater() * mVelocity.z;
                }
            }
            if ((mObjStatus & 1ul) != 0) {
                if (!mIsAirCatchUse) {
                    mIsAirCatchUse = true;
                }
            }
            checkCheatAddVelocity();
            checkCheatChageUpdateAfter();
        } else {
            if (mpContextPlayerInfo->mCurrentJob_pri > 10) {
                updateEnchantColInfo();
                if (mIsUseMoveRateInWate) {
                    if ((mObjStatus & 8193ul) == 1) {
                        mVelocity.x = getMoveRateInWater() * mVelocity.x;
                        mVelocity.z = getMoveRateInWater() * mVelocity.z;
                    }
                }
                if ((mObjStatus & 1ul) != 0) {
                    if (!mIsAirCatchUse) {
                        mIsAirCatchUse = true;
                    }
                }
                checkCheatAddVelocity();
                checkCheatChageUpdateAfter();
            } else {
                u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] == nullptr) {
                    updateEnchantColInfo();
                    if (mIsUseMoveRateInWate) {
                        if ((mObjStatus & 8193ul) == 1) {
                            mVelocity.x = getMoveRateInWater() * mVelocity.x;
                            mVelocity.z = getMoveRateInWater() * mVelocity.z;
                        }
                    }
                    if ((mObjStatus & 1ul) != 0) {
                        if (!mIsAirCatchUse) {
                            mIsAirCatchUse = true;
                        }
                    }
                    checkCheatAddVelocity();
                    checkCheatChageUpdateAfter();
                } else {
                    if (mpContextPlayerInfo != nullptr) {
                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackUpdateAfter();
                        updateEnchantColInfo();
                        if (mIsUseMoveRateInWate) {
                            if ((mObjStatus & 8193ul) == 1) {
                                mVelocity.x = getMoveRateInWater() * mVelocity.x;
                                mVelocity.z = getMoveRateInWater() * mVelocity.z;
                            }
                        }
                        if ((mObjStatus & 1ul) != 0) {
                            if (!mIsAirCatchUse) {
                                mIsAirCatchUse = true;
                            }
                        }
                        checkCheatAddVelocity();
                        checkCheatChageUpdateAfter();
                    } else {
                        u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackUpdateAfter();
                        updateEnchantColInfo();
                        if (mIsUseMoveRateInWate) {
                            if ((mObjStatus & 8193ul) == 1) {
                                mVelocity.x = getMoveRateInWater() * mVelocity.x;
                                mVelocity.z = getMoveRateInWater() * mVelocity.z;
                            }
                        }
                        if ((mObjStatus & 1ul) != 0) {
                            if (!mIsAirCatchUse) {
                                mIsAirCatchUse = true;
                            }
                        }
                        checkCheatAddVelocity();
                        checkCheatChageUpdateAfter();
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uHuman::moveAfter() {
    DDON_STUB("uHuman::moveAfter")
    /* stub */
}

__attribute__((weak)) void uHuman::sync() {
    DDON_STUB("uHuman::sync")
    /* stub */
}

void uHuman::updatePtr() {
    uCharacter::updatePtr();
    nDDOUtility::updateUnitPtr(&mEnemyClimbInfo.mpModel);
    nDDOUtility::updateUnitPtr(&mpClimbEnemy);
    nDDOUtility::updateUnitPtr(&mAutoRunInfo.mpTarget);
    nDDOUtility::updateUnitPtr(&mpTouchSelectTarget);
    nDDOUtility::updateUnitPtr(&mpLastTouchTarget);
    for (u32 i = 0; i < mTouchArray.length(); i++) {
        uDDOModel* pMod = mTouchArray.at(i);
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mTouchArray.erase(i);
            i--;
        }
    }
    for (u32 i = 0; i < mTouchNpcOmArray.length(); i++) {
        uDDOModel* pMod = mTouchNpcOmArray.at(i);
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mTouchNpcOmArray.erase(i);
            i--;
        }
    }
    for (u32 i = 0; i < mTouchPtmArray.length(); i++) {
        uDDOModel* pMod = mTouchPtmArray.at(i);
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mTouchPtmArray.erase(i);
            i--;
        }
    }
    nDDOUtility::updateUnitPtr(&mpFrightBoard);
}

void uHuman::updateEfcHandle() {
    this->uDDOModel::updateEfcHandle();
    if (mpAwakeningHand == nullptr) {
        if (mpAwakeningKirakira == nullptr) {
            if (mpDeadEffect != nullptr) {
                if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpDeadEffect)) {
                    mpDeadEffect->mpOwner = nullptr;
                    mpDeadEffect = nullptr;
                }
            }
        } else {
            if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpAwakeningKirakira)) {
                if (mpDeadEffect != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpDeadEffect)) {
                        mpDeadEffect->mpOwner = nullptr;
                        mpDeadEffect = nullptr;
                    }
                }
            } else {
                mpAwakeningKirakira->mpOwner = nullptr;
                mpAwakeningKirakira = nullptr;
                if (mpDeadEffect != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpDeadEffect)) {
                        mpDeadEffect->mpOwner = nullptr;
                        mpDeadEffect = nullptr;
                    }
                }
            }
        }
    } else {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpAwakeningHand)) {
            mpAwakeningHand->mpOwner = nullptr;
            mpAwakeningHand = nullptr;
        }
        if (mpAwakeningKirakira != nullptr) {
            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpAwakeningKirakira)) {
                mpAwakeningKirakira->mpOwner = nullptr;
                mpAwakeningKirakira = nullptr;
            }
        }
        if (mpDeadEffect != nullptr) {
            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpDeadEffect)) {
                mpDeadEffect->mpOwner = nullptr;
                mpDeadEffect = nullptr;
            }
        }
    }
    if (mpOcdImuneEftHand != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpOcdImuneEftHand)) {
            mpOcdImuneEftHand->mpOwner = nullptr;
            mpOcdImuneEftHand = nullptr;
        }
    }
}

void uHuman::resetPos(const MtVector3& pos) {
    uCharacter::resetPos(pos);
    if (isBaked()) {
        BakedQueue* BakeQueue = &sBakingJointOrder::getInstance()->mBakeModelQueue[mpBakeJoint->mHandle];
        for (u32 i = 0; i < BakeQueue->mSoftModelNum; i++) {
            uCustomSimSoftBody* t0 = BakeQueue->mSoftModels[i].mpCustomSoftBody;
            if (t0 != nullptr && t0->isEnable()) {
                t0->restartSimulation(10);
            }
        }
    }
    if (isPlayer() || isPawn()) {
        if (mGuardComponent.mpScrCollision != nullptr) {
            mGuardComponent.mpScrCollision->mLastNormal = 1.0f;
        }
    }
}

u32 uHuman::getLODLevel(s32 dist) {
    if (mLODType > -1) {
        if (mLODType == 2) {
            uCamera* puc = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
            if (puc != nullptr) {
                if (20.0f > puc->mFov) {
                    return 1;
                }
            }
            return 2;
        } else {
            return static_cast<u32>(mLODType);
        }
    } else {
        if (static_cast<float>(dist) > mLODLowDist) {
            return 4;
        } else {
            if (static_cast<float>(dist) > mLODMidDist) {
                uCamera* puc = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
                if (puc != nullptr) {
                    if (20.0f > puc->mFov) {
                        return 1;
                    }
                }
                return 2;
            } else {
                return 1;
            }
        }
    }
}

__attribute__((weak)) void uHuman::before() {
    DDON_STUB("uHuman::before")
    /* stub */
}

__attribute__((weak)) void uHuman::update() {
    DDON_STUB("uHuman::update")
    /* stub */
}

__attribute__((weak)) void uHuman::after() {
    DDON_STUB("uHuman::after")
    /* stub */
}

void uHuman::callbackHpZero() {
    sShlManager::getInstance()->deleteShlFromOwner(static_cast<uDDOModel*>(this));
}

__attribute__((weak)) u32 uHuman::actionConvert(u32 actNo) {
    DDON_STUB("uHuman::actionConvert")
    return {};
}

void uHuman::setupContextParam() {
    this->uDDOModel::setupContextParam();
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    mpContextPlayerInfo->setContextCalcParam();
    cParentRegionStatus* t0 = getHpDamageCtrlPtr()->getParentRegion(0u);
    if (t0 == nullptr) {
        return;
    }
    cContextPlayerInfo* t1 = mpContextPlayerInfo;
    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t1->mCurrentJob_pri));
    u32 t3 = t1->mFinalJobInfoList.elems[(t2 <= 9u) ? t2 : 0u].mConstitution_pri;
    t0->mBlowInfo.mEnduranceMax = static_cast<float>(t3);
    t0->mShrinkInfo.mEnduranceMax = static_cast<float>(t3);
    t0->mBlowInfo.mEndurance = static_cast<float>(t3);
    t0->mShrinkInfo.mEndurance = static_cast<float>(t3);
}

void uHuman::setupBeforeContext(bool initSet) {
    if (mGuardComponent.mpHpDamageCtrl == nullptr) {
        return;
    }
    cResource* t0 = sArchiveManager::getInstance()->createRes("Human", "RES_ID_HUMANPARENTREGIONPARAM_PRS", 1u, false);
    getHpDamageCtrlPtr()->setResParentRegion(static_cast<rParentRegionStatusParam*>(t0), false);
    if (t0 != nullptr) {
        t0->release();
        cResource* t1 = sArchiveManager::getInstance()->createRes("Human", "RES_ID_HUMANCHILDREGIONPARAM_CRS", 1u, false);
        getHpDamageCtrlPtr()->setResChildRegion(static_cast<rChildRegionStatusParam*>(t1));
        if (t1 != nullptr) {
            t1->release();
        }
    } else {
        cResource* t1 = sArchiveManager::getInstance()->createRes("Human", "RES_ID_HUMANCHILDREGIONPARAM_CRS", 1u, false);
        getHpDamageCtrlPtr()->setResChildRegion(static_cast<rChildRegionStatusParam*>(t1));
        if (t1 != nullptr) {
            t1->release();
        }
    }
}

void uHuman::setContextCalcParam(bool initSet) {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    mpContextPlayerInfo->setContextCalcParam();
    cParentRegionStatus* pRegion = getHpDamageCtrlPtr()->getParentRegion(0u);
    if (pRegion == nullptr) {
        return;
    }
    cContextPlayerInfo* t0 = mpContextPlayerInfo;
    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t0->mCurrentJob_pri));
    u32 t2 = t0->mFinalJobInfoList.elems[(t1 <= 9u) ? t1 : 0u].mConstitution_pri;
    pRegion->mBlowInfo.mEnduranceMax = static_cast<float>(t2);
    pRegion->mShrinkInfo.mEnduranceMax = static_cast<float>(t2);
    if (!initSet) {
        return;
    }
    pRegion->mBlowInfo.mEndurance = static_cast<float>(t2);
    pRegion->mShrinkInfo.mEndurance = static_cast<float>(t2);
}

void uHuman::setupContextEnemyClimb(bool recvFlag) {
    mClimbEnemyUId = cContextInterface::getClimbEnemyUId(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    mClimbJointNo = cContextInterface::getClimbEnemyJointNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    const MtVector3& t0 = cContextInterface::getClimbEnemyJointOffset(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    mClimbJointOffset.x = t0.x;
    mClimbJointOffset.y = t0.y;
    mClimbJointOffset.z = t0.z;
    mClimbJointOffset.pad_ = 0.0f;
    mClimbNodeIndex = cContextInterface::getClimbNodeIndex(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    mClimbGeomIndex = cContextInterface::getClimbGeomIndex(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

__attribute__((weak)) void uHuman::setEnemyClimbPivot(const MtVector3& pivot) {
    DDON_STUB("uHuman::setEnemyClimbPivot")
    /* stub */
}

__attribute__((weak)) void uHuman::updateMatrix() {
    DDON_STUB("uHuman::updateMatrix")
    /* stub */
}

void uHuman::calcWorldMatrix(u32 mode, bool debug_disp, MtColor col) {
    if (mJointNum == 0) {
        uBaseModel::updateWorldMatrix();
        return;
    }
    rJointOrder* pJointOrderRes = nullptr;
    cJointOrder* pJointOrder = nullptr;
    bool calc = false;
    if (mpJointOrder != nullptr && (pJointOrderRes = mpJointOrder->getResource()) != nullptr) {
        if (mode == 0) {
            if (mpBakeJoint != nullptr && mpBakeJoint->isBaked()) {
                if (mpBakeJoint != nullptr) {
                    pJointOrder = pJointOrderRes->getData(mpBakeJoint->getBakeType());
                }
            } else {
                pJointOrder = pJointOrderRes->getData(0);
            }
        } else {
            pJointOrder = pJointOrderRes->getData(mode);
        }
        if (pJointOrder != nullptr && pJointOrder->mpJointTable != nullptr) {
            uBaseModel::updateWorldMatrix();
            updateJointWorldMatrixEx(pJointOrder->mpJointTable, pJointOrder->mNum, 0);
            calc = true;
        }
    }
    if (!calc) {
        uCharacter::calcWorldMatrix(0, debug_disp, MtColor::Green);
    }
}

void uHuman::updateWorldMatrix() {
    u32 v0_0 = mJointNum;
    if (v0_0 != 0) {
        Joint* p0_1 = mJoint;
        for (u32 i = 0;;) {
            if (p0_1 != nullptr) {
                p0_1->mWmat.m[3] = mWmat.m[3];
            }
            if ((i + 1u) < v0_0) {
                p0_1 += 1;
                i += 1u;
            } else {
                break;
            }
        }
    }
    this->uCharacter::updateWorldMatrix();
}

void uHuman::updateObjStatus() {
    this->uCharacter::updateObjStatus();
}

void uHuman::checkKeyCmdFunc() {
    cpComponent* pRoot = this->getRootComponent();
    if (pRoot != nullptr) {
        cpKeyCommand* pKeyCmd = static_cast<cpKeyCommand*>(pRoot->find(cpKeyCommand::DTI, true, true));
        if (pKeyCmd != nullptr && pKeyCmd->isActive()) {
            s32 funcNo = pKeyCmd->checkKeyCommandFunction();
            if (funcNo != -1 && funcNo < 18) {
                (this->*uHuman::mpCmdFuncTbl[funcNo])();
            }
        }
    }
}

void uHuman::callbackReplaceHitInfo_Atk(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackReplaceHitInfo_Atk(pHitInfo);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackReplaceHitInfo_Atk(pHitInfo);
                }
            }
        }
    }
}

void uHuman::callbackReplaceHitInfo_Def(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackReplaceHitInfo_Def(pHitInfo);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackReplaceHitInfo_Def(pHitInfo);
                }
            }
        }
    }
}

void uHuman::callbackGuard(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkModel == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    this->uCharacter::callbackGuard(pHitInfo);
    if (pHitInfo->getAttackParam()->mAttackID != 5) {
        cpPawnThink* p_pw_think = getPawnThinkPtr();
        if (p_pw_think != nullptr) {
            p_pw_think->callbackGuardPawnThink(pHitInfo);
        }
        if (mpContextPlayerInfo != nullptr) {
            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) <= 1) {
                if (mpContextPlayerInfo != nullptr) {
                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                            u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                if (mpContextPlayerInfo != nullptr) {
                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                } else {
                                    u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpContextPlayerInfo->mCurrentJob_pri > 10) {
                    if (mpContextPlayerInfo != nullptr) {
                        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                    if (mpContextPlayerInfo != nullptr) {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                        mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] == nullptr) {
                        if (mpContextPlayerInfo != nullptr) {
                            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                        if (mpContextPlayerInfo != nullptr) {
                                            u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                        } else {
                                            u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (mpContextPlayerInfo != nullptr) {
                            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackGuard(pHitInfo);
                            if (mpContextPlayerInfo != nullptr) {
                                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                        u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                            if (mpContextPlayerInfo != nullptr) {
                                                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                            } else {
                                                u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackGuard(pHitInfo);
                            if (mpContextPlayerInfo != nullptr) {
                                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                        u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                            if (mpContextPlayerInfo != nullptr) {
                                                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                            } else {
                                                u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        pHitInfo->mpGuardInfo->mGuardDefenceResultType = 0;
        cpPawnThink* p_pw_think = getPawnThinkPtr();
        if (p_pw_think != nullptr) {
            p_pw_think->callbackGuardPawnThink(pHitInfo);
            if (mpContextPlayerInfo != nullptr) {
                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) <= 1) {
                    if (mpContextPlayerInfo != nullptr) {
                        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                    if (mpContextPlayerInfo != nullptr) {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                        mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (mpContextPlayerInfo->mCurrentJob_pri > 10) {
                        if (mpContextPlayerInfo != nullptr) {
                            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                        if (mpContextPlayerInfo != nullptr) {
                                            u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                        } else {
                                            u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] == nullptr) {
                            if (mpContextPlayerInfo != nullptr) {
                                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                        u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                            if (mpContextPlayerInfo != nullptr) {
                                                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                            } else {
                                                u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (mpContextPlayerInfo != nullptr) {
                                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackGuard(pHitInfo);
                                if (mpContextPlayerInfo != nullptr) {
                                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                            u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                                if (mpContextPlayerInfo != nullptr) {
                                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                                } else {
                                                    u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackGuard(pHitInfo);
                                if (mpContextPlayerInfo != nullptr) {
                                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                            u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                                if (mpContextPlayerInfo != nullptr) {
                                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                                } else {
                                                    u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (mpContextPlayerInfo != nullptr) {
                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                        u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] == nullptr) {
                            if (mpContextPlayerInfo != nullptr) {
                                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                        u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                            if (mpContextPlayerInfo != nullptr) {
                                                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                            } else {
                                                u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (mpContextPlayerInfo != nullptr) {
                                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackGuard(pHitInfo);
                                if (mpContextPlayerInfo != nullptr) {
                                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                            u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                                if (mpContextPlayerInfo != nullptr) {
                                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                                } else {
                                                    u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackGuard(pHitInfo);
                                if (mpContextPlayerInfo != nullptr) {
                                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                            u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                                if (mpContextPlayerInfo != nullptr) {
                                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                                } else {
                                                    u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (mpContextPlayerInfo != nullptr) {
                            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                        if (mpContextPlayerInfo != nullptr) {
                                            u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                        } else {
                                            u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (mpContextPlayerInfo != nullptr) {
                        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                    if (mpContextPlayerInfo != nullptr) {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                        mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackGuardEffect(pHitInfo);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uHuman::callbackGuarded(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uCharacter::callbackGuarded(pHitInfo);
    mIsBeforeGuarded = true;
    u32 result = pHitInfo->mpGuardInfo->mGuardDefenceResultType;
    if (result == 1u) {
        if (pHitInfo->mpDfdNode != nullptr) {
            const cAttackParam* pParam = pHitInfo->mpDfdNode->getAttackParam();
            if (pParam != nullptr && !mIsNoGuardedHajikare) {
                u32 react = pParam->mGuardAttackerReaction2;
                if (react == 0u) {
                    bool isRot = true;
                    if (isObjStatus(1ul)) {
                        getActionRequestPtr()->requestAction(170u);
                    } else if (isObjStatus(32ul)) {
                        getActionRequestPtr()->requestAction(383u);
                        isRot = false;
                    } else {
                        getActionRequestPtr()->requestAction(171u);
                    }
                    if (isRot && pHitInfo->mpDfdModel != nullptr) {
                        MtVector3 dir = pHitInfo->mpDfdModel->getWorldPos() - getWorldPos();
                        MtMatrix mat;
                        nDDOMath::calcRotateVectorYZ(mat, MtVector3::AxisY, dir, MtVector3::Zero, MtVector3::Zero);
                        mDamageQuat.setRotationMatrix(mat);
                    }
                } else if (react == 1u) {
                    bool isRot = true;
                    if (isObjStatus(1ul)) {
                        getActionRequestPtr()->requestAction(172u);
                    } else if (isObjStatus(32ul)) {
                        getActionRequestPtr()->requestAction(384u);
                        isRot = false;
                    } else {
                        getActionRequestPtr()->requestAction(173u);
                    }
                    if (isRot && pHitInfo->mpDfdModel != nullptr) {
                        MtVector3 dir = pHitInfo->mpDfdModel->getWorldPos() - getWorldPos();
                        MtMatrix mat;
                        nDDOMath::calcRotateVectorYZ(mat, MtVector3::AxisY, dir, MtVector3::Zero, MtVector3::Zero);
                        mDamageQuat.setRotationMatrix(mat);
                    }
                }
            }
        }
    } else if (result == 2u) {
        mIsBeforeAttackHit = true;
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 251u, this, pHitInfo->mHitPos);
        sEffectExt::EfcParam param;
        param.setPos(pHitInfo->mHitPos);
        static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(4, 2, param, this, 0u);
        if (getContextPlayerInfo() != nullptr) {
            s32 ab_level;
            s32 ab_param;
            if (getContextPlayerInfo()->checkAbility(static_cast<nAbility::ABILITY_ID>(298), ab_level, ab_param, 0u)) {
                catchAbnormalCondition(1u, static_cast<f32>(ab_param), nObjCondition::OCD_REASON_NONE, -1.0f, false,
                    static_cast<nObjCondition::IMMUNE_BOOST_LV>(9));
            }
        }
    }
}

__attribute__((weak)) void uHuman::callbackGuard_make(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackGuard_make")
    /* stub */
}

__attribute__((weak)) void uHuman::callbackGuard_calc(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackGuard_calc")
    /* stub */
}

__attribute__((weak)) void uHuman::callbackGuard_apply(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackGuard_apply")
    /* stub */
}

__attribute__((weak)) void uHuman::callbackDie(cUnitDieInfo& dieInfo) {
    DDON_STUB("uHuman::callbackDie")
    /* stub */
}

void uHuman::callbackAttack(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackAttack(pHitInfo);
    pHitInfo->mAtkAdjustUniqueId = getAtkAdjustUniqueId();
    mIsBeforeAttackHit = true;
    searchCorepoint(pHitInfo);
    if (mpContextPlayerInfo != nullptr) {
        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                    if (mpContextPlayerInfo != nullptr) {
                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackAttack(pHitInfo);
                        sAIPawnSys::getInstance()->setPawnOwnerTarget(static_cast<uDDOModel*>(this), pHitInfo->mpDfdModel);
                    } else {
                        u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackAttack(pHitInfo);
                        sAIPawnSys::getInstance()->setPawnOwnerTarget(static_cast<uDDOModel*>(this), pHitInfo->mpDfdModel);
                    }
                } else {
                    sAIPawnSys::getInstance()->setPawnOwnerTarget(static_cast<uDDOModel*>(this), pHitInfo->mpDfdModel);
                }
            } else {
                sAIPawnSys::getInstance()->setPawnOwnerTarget(static_cast<uDDOModel*>(this), pHitInfo->mpDfdModel);
            }
        } else {
            sAIPawnSys::getInstance()->setPawnOwnerTarget(static_cast<uDDOModel*>(this), pHitInfo->mpDfdModel);
        }
    } else {
        sAIPawnSys::getInstance()->setPawnOwnerTarget(static_cast<uDDOModel*>(this), pHitInfo->mpDfdModel);
    }
}

void uHuman::callbackDamage(cHitInfo* pHitInfo) {
    uDDOModel::callbackDamage(pHitInfo);
    mIsRecevedDamage = true;
    if (isNowJobCompEnable()) {
        mJobCompArray[getJobIndex()]->callbackDamage(pHitInfo);
    }
    if (isMyPlayer()) {
        mpVibration->reqVibration(0, 2, 255);
    }
    if (pHitInfo->getAttackParam() != nullptr && pHitInfo->getAttackParam()->mAttackID == 6) {
        if (isObjStatus(32)) {
            if (!checkClimbEndure()) {
                if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, nullptr, false)) {
                    getActionRequestPtr()->requestAction(152);
                }
            } else {
                if (isMyPlayer()) {
                    switch (getJob()) {
                    case nHuman::JOB_ID_01:
                        nDDOUtility::requestOnTutorialFlg(55);
                        break;
                    case nHuman::JOB_ID_03:
                        nDDOUtility::requestOnTutorialFlg(63);
                        break;
                    case nHuman::JOB_ID_04:
                        nDDOUtility::requestOnTutorialFlg(73);
                        break;
                    case nHuman::JOB_ID_05:
                        nDDOUtility::requestOnTutorialFlg(82);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}

void uHuman::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 9) {
            if (isInvTypeActive(nObjCollision::INV_TYPE_GRAZE_ENTRY)) {
                if (mpJob09->canGraze(pHitInfo)) {
                    if (mprJobParam != nullptr) {
                        cAdjustParam* t0 = mprJobParam->getData(66u);
                        if (t0 != nullptr) {
                            f32 t1 = t0->mParam;
                            pHitInfo->mLocalInfo.mIsForceHitStop = true;
                            pHitInfo->mLocalInfo.mHitStopTime = t1;
                            pHitInfo->mLocalInfo.mHitStopFlag = 2;
                            this->uDDOModel::callbackDamageAfter(pHitInfo);
                            if (mpContextPlayerInfo != nullptr) {
                                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                        u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                            if (mpContextPlayerInfo != nullptr) {
                                                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                                calcWhiteGage(pHitInfo);
                                            } else {
                                                u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                                calcWhiteGage(pHitInfo);
                                            }
                                        } else {
                                            calcWhiteGage(pHitInfo);
                                        }
                                    } else {
                                        calcWhiteGage(pHitInfo);
                                    }
                                } else {
                                    calcWhiteGage(pHitInfo);
                                }
                            } else {
                                calcWhiteGage(pHitInfo);
                            }
                        } else {
                            pHitInfo->mLocalInfo.mIsForceHitStop = true;
                            pHitInfo->mLocalInfo.mHitStopTime = 0.0f;
                            pHitInfo->mLocalInfo.mHitStopFlag = 2;
                            this->uDDOModel::callbackDamageAfter(pHitInfo);
                            if (mpContextPlayerInfo != nullptr) {
                                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                        u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                            if (mpContextPlayerInfo != nullptr) {
                                                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                                calcWhiteGage(pHitInfo);
                                            } else {
                                                u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                                calcWhiteGage(pHitInfo);
                                            }
                                        } else {
                                            calcWhiteGage(pHitInfo);
                                        }
                                    } else {
                                        calcWhiteGage(pHitInfo);
                                    }
                                } else {
                                    calcWhiteGage(pHitInfo);
                                }
                            } else {
                                calcWhiteGage(pHitInfo);
                            }
                        }
                    } else {
                        pHitInfo->mLocalInfo.mIsForceHitStop = true;
                        pHitInfo->mLocalInfo.mHitStopTime = 0.0f;
                        pHitInfo->mLocalInfo.mHitStopFlag = 2;
                        this->uDDOModel::callbackDamageAfter(pHitInfo);
                        if (mpContextPlayerInfo != nullptr) {
                            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                        if (mpContextPlayerInfo != nullptr) {
                                            u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                            calcWhiteGage(pHitInfo);
                                        } else {
                                            u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                            calcWhiteGage(pHitInfo);
                                        }
                                    } else {
                                        calcWhiteGage(pHitInfo);
                                    }
                                } else {
                                    calcWhiteGage(pHitInfo);
                                }
                            } else {
                                calcWhiteGage(pHitInfo);
                            }
                        } else {
                            calcWhiteGage(pHitInfo);
                        }
                    }
                } else {
                    this->uDDOModel::callbackDamageAfter(pHitInfo);
                    if (mpContextPlayerInfo != nullptr) {
                        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                    if (mpContextPlayerInfo != nullptr) {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                        calcWhiteGage(pHitInfo);
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                        mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                        calcWhiteGage(pHitInfo);
                                    }
                                } else {
                                    calcWhiteGage(pHitInfo);
                                }
                            } else {
                                calcWhiteGage(pHitInfo);
                            }
                        } else {
                            calcWhiteGage(pHitInfo);
                        }
                    } else {
                        calcWhiteGage(pHitInfo);
                    }
                }
            } else {
                this->uDDOModel::callbackDamageAfter(pHitInfo);
                if (mpContextPlayerInfo != nullptr) {
                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                            u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                                if (mpContextPlayerInfo != nullptr) {
                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                    calcWhiteGage(pHitInfo);
                                } else {
                                    u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                    mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                    calcWhiteGage(pHitInfo);
                                }
                            } else {
                                calcWhiteGage(pHitInfo);
                            }
                        } else {
                            calcWhiteGage(pHitInfo);
                        }
                    } else {
                        calcWhiteGage(pHitInfo);
                    }
                } else {
                    calcWhiteGage(pHitInfo);
                }
            }
        } else {
            this->uDDOModel::callbackDamageAfter(pHitInfo);
            if (mpContextPlayerInfo != nullptr) {
                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                        u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                            if (mpContextPlayerInfo != nullptr) {
                                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                calcWhiteGage(pHitInfo);
                            } else {
                                u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                                calcWhiteGage(pHitInfo);
                            }
                        } else {
                            calcWhiteGage(pHitInfo);
                        }
                    } else {
                        calcWhiteGage(pHitInfo);
                    }
                } else {
                    calcWhiteGage(pHitInfo);
                }
            } else {
                calcWhiteGage(pHitInfo);
            }
        }
    } else {
        this->uDDOModel::callbackDamageAfter(pHitInfo);
        if (mpContextPlayerInfo != nullptr) {
            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    if (mJobCompArray.elems[(t2 <= 9u) ? t2 : 0u] != nullptr) {
                        if (mpContextPlayerInfo != nullptr) {
                            u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                            calcWhiteGage(pHitInfo);
                        } else {
                            u32 t3 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                            mJobCompArray.elems[(t3 <= 9u) ? t3 : 0u]->callbackDamageAfter(pHitInfo);
                            calcWhiteGage(pHitInfo);
                        }
                    } else {
                        calcWhiteGage(pHitInfo);
                    }
                } else {
                    calcWhiteGage(pHitInfo);
                }
            } else {
                calcWhiteGage(pHitInfo);
            }
        } else {
            calcWhiteGage(pHitInfo);
        }
    }
}

void uHuman::callbackMoveBegin() {
    if (!(isMaster() && isPlayer()) && !isMyPawn()) {
        return;
    }
    if (!sFlag::getInstance()->chkFlag_SystemFix(14)) {
        return;
    }
    mGuardComponent.mpInvincibleCtrl->addInvType(nObjCollision::INV_TYPE_NO_DAMAGE);
    mGuardComponent.mpInvincibleCtrl->addInvType(nObjCollision::INV_TYPE_INIT);
}

void uHuman::callbackAfterUpdateMotion() {
    if (((getSequenceCtrlPtr()->getSequence(1u, MOT_BASE) >> 8) & 16u) == 0) {
        return;
    }
    mObjStatus = mObjStatus | 0x100000000ul;
}

__attribute__((weak)) bool uHuman::callbackHealedAfter_apply(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::callbackHealedAfter_apply")
    return {};
}

bool uHuman::callbackHealedAfter_apply_slave(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (!this->uDDOModel::mIsHumanEnemy) {
        if (pHitInfo != nullptr) {
            bool t0 = isDamageAttrActive(16u);
            if (t0) {
                return false;
            } else {
                if (pHitInfo->mHealedInfo.mHpHealVal > 0.0f) {
                    HP_DATATYPE hp = getHpRoot();
                    HP_DATATYPE white = cContextInterface::getHpWhite(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
                    mHealSeCaller.mIsHp = hp < white;
                    if (pHitInfo->mHealedInfo.mStaminaHealVal > 0.0f) {
                        if ((mpContextPlayerInfo != nullptr) && (mpContextPlayerInfo->getFinalMaxStamina() > mpContextPlayerInfo->mBaseInfo.mStamina_pri)) {
                            mHealSeCaller.mIsStamina = true;
                            if (hp < white) {
                            }
                            return true;
                        }
                    }
                    if (hp < white) {
                        return true;
                    } else {
                        return mHealSeCaller.isStamina();
                    }
                } else {
                    if (pHitInfo->mHealedInfo.mStaminaHealVal > 0.0f) {
                        if ((mpContextPlayerInfo != nullptr) && (mpContextPlayerInfo->getFinalMaxStamina() > mpContextPlayerInfo->mBaseInfo.mStamina_pri)) {
                            mHealSeCaller.mIsStamina = true;
                            if (mHealSeCaller.mIsHp) {
                            }
                            return true;
                        }
                    }
                    if (mHealSeCaller.mIsHp) {
                        return true;
                    } else {
                        return mHealSeCaller.isStamina();
                    }
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void uHuman::makeHealedAttackInfo(cHitInfoAfter* pHitInfo) {
    if (mpContextPlayerInfo != nullptr) {
        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                    if (mpContextPlayerInfo != nullptr) {
                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->makeHealedAttackInfo(pHitInfo);
                        adjustAbilityHealAttackInfo(pHitInfo);
                    } else {
                        u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->makeHealedAttackInfo(pHitInfo);
                        adjustAbilityHealAttackInfo(pHitInfo);
                    }
                } else {
                    adjustAbilityHealAttackInfo(pHitInfo);
                }
            } else {
                adjustAbilityHealAttackInfo(pHitInfo);
            }
        } else {
            adjustAbilityHealAttackInfo(pHitInfo);
        }
    } else {
        adjustAbilityHealAttackInfo(pHitInfo);
    }
}

void uHuman::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo != nullptr) {
        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                    if (mpContextPlayerInfo != nullptr) {
                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageAfter_make(pHitInfo);
                        this->uCharacter::callbackDamageAfter_make(pHitInfo);
                    } else {
                        u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageAfter_make(pHitInfo);
                        this->uCharacter::callbackDamageAfter_make(pHitInfo);
                    }
                } else {
                    this->uCharacter::callbackDamageAfter_make(pHitInfo);
                }
            } else {
                this->uCharacter::callbackDamageAfter_make(pHitInfo);
            }
        } else {
            this->uCharacter::callbackDamageAfter_make(pHitInfo);
        }
    } else {
        this->uCharacter::callbackDamageAfter_make(pHitInfo);
    }
}

void uHuman::callbackDamageAfter_calcEnd(cHitInfoAfter* pHitInfo) {
    this->uCharacter::callbackDamageAfter_calcEnd(pHitInfo);
    if ((this->uDDOModel::mUnitId & 72u) != 0) {
        if (mpContextPlayerInfo != nullptr) {
            const cDmJobAdjParam* t0 = sObjCollision::getInstance()->getDmJobAdjParam(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (t0 != nullptr) {
                const f32 t1 = t0->mDamageAdj;
                pHitInfo->mHpDamageInfo.mDamage = t1 * pHitInfo->mHpDamageInfo.mDamage;
                pHitInfo->mHpDamageInfo.mDamageGui = t1 * pHitInfo->mHpDamageInfo.mDamageGui;
            }
            if (getOcdCtrlPtr()->isOcdActive(12294u)) {
                if (mprComParam != nullptr) {
                    cAdjustParam* t2 = mprComParam->getData(119u);
                    if (t2 != nullptr) {
                        pHitInfo->mHpDamageInfo.mDamage = t2->mParam * pHitInfo->mHpDamageInfo.mDamage;
                    } else {
                        pHitInfo->mHpDamageInfo.mDamage = 0.0f * pHitInfo->mHpDamageInfo.mDamage;
                    }
                } else {
                    pHitInfo->mHpDamageInfo.mDamage = 0.0f * pHitInfo->mHpDamageInfo.mDamage;
                }
                if (mprComParam != nullptr) {
                    cAdjustParam* t3 = mprComParam->getData(119u);
                    if (t3 != nullptr) {
                        pHitInfo->mHpDamageInfo.mDamageGui = t3->mParam * pHitInfo->mHpDamageInfo.mDamageGui;
                    } else {
                        pHitInfo->mHpDamageInfo.mDamageGui = 0.0f * pHitInfo->mHpDamageInfo.mDamageGui;
                    }
                } else {
                    pHitInfo->mHpDamageInfo.mDamageGui = 0.0f * pHitInfo->mHpDamageInfo.mDamageGui;
                }
            }
            return;
        }
        const cDmJobAdjParam* t0 = sObjCollision::getInstance()->getDmJobAdjParam(nHuman::JOB_ID_NONE);
        if (t0 != nullptr) {
            const f32 t1 = t0->mDamageAdj;
            pHitInfo->mHpDamageInfo.mDamage = t1 * pHitInfo->mHpDamageInfo.mDamage;
            pHitInfo->mHpDamageInfo.mDamageGui = t1 * pHitInfo->mHpDamageInfo.mDamageGui;
        }
    }
    if (getOcdCtrlPtr()->isOcdActive(12294u)) {
        if (mprComParam != nullptr) {
            cAdjustParam* t2 = mprComParam->getData(119u);
            if (t2 != nullptr) {
                pHitInfo->mHpDamageInfo.mDamage = t2->mParam * pHitInfo->mHpDamageInfo.mDamage;
            } else {
                pHitInfo->mHpDamageInfo.mDamage = 0.0f * pHitInfo->mHpDamageInfo.mDamage;
            }
        } else {
            pHitInfo->mHpDamageInfo.mDamage = 0.0f * pHitInfo->mHpDamageInfo.mDamage;
        }
        if (mprComParam != nullptr) {
            cAdjustParam* t3 = mprComParam->getData(119u);
            if (t3 != nullptr) {
                pHitInfo->mHpDamageInfo.mDamageGui = t3->mParam * pHitInfo->mHpDamageInfo.mDamageGui;
            } else {
                pHitInfo->mHpDamageInfo.mDamageGui = 0.0f * pHitInfo->mHpDamageInfo.mDamageGui;
            }
        } else {
            pHitInfo->mHpDamageInfo.mDamageGui = 0.0f * pHitInfo->mHpDamageInfo.mDamageGui;
        }
    }
}

void uHuman::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        mIsDamage = true;
        if (mFrameDamageCnt <= 4u) {
            mFrameDamageHistory.elems[mFrameDamageCnt] = pHitInfo->mHpDamageInfo.mDamage;
        }
        mFrameDamageCnt = mFrameDamageCnt + 1u;
        this->uCharacter::callbackDamageAfter_apply(pHitInfo);
        if (mpContextPlayerInfo == nullptr) {
            if (isMaster()) {
                if (this->uDDOModel::mIsPlayer) {
                    if (getActionRequestPtr() != nullptr) {
                        if (getActionRequestPtr()->mDamageAction != 0xFFFFFFFFu) {
                            cContextPlayerInfo* pPlInfo = getContextPlayerInfo();
                            if (pPlInfo != nullptr) {
                                if (0.0f >= pPlInfo->mBaseInfo.mStamina_pri) {
                                    mStaminaCtrl.requestExternalUpdate(1.0f, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12u, cStaminaCtrl::PRIO_MIN);
                                    mStopStaminaRecoverFlg = false;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) <= 1) {
                if (isMaster()) {
                    if (this->uDDOModel::mIsPlayer) {
                        if (getActionRequestPtr() != nullptr) {
                            if (getActionRequestPtr()->mDamageAction != 0xFFFFFFFFu) {
                                cContextPlayerInfo* pPlInfo = getContextPlayerInfo();
                                if (pPlInfo != nullptr) {
                                    if (0.0f >= pPlInfo->mBaseInfo.mStamina_pri) {
                                        mStaminaCtrl.requestExternalUpdate(1.0f, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12u, cStaminaCtrl::PRIO_MIN);
                                        mStopStaminaRecoverFlg = false;
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpContextPlayerInfo->mCurrentJob_pri > 10) {
                    if (isMaster()) {
                        if (this->uDDOModel::mIsPlayer) {
                            if (getActionRequestPtr() != nullptr) {
                                if (getActionRequestPtr()->mDamageAction != 0xFFFFFFFFu) {
                                    cContextPlayerInfo* pPlInfo = getContextPlayerInfo();
                                    if (pPlInfo != nullptr) {
                                        if (0.0f >= pPlInfo->mBaseInfo.mStamina_pri) {
                                            mStaminaCtrl.requestExternalUpdate(1.0f, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12u, cStaminaCtrl::PRIO_MIN);
                                            mStopStaminaRecoverFlg = false;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] == nullptr) {
                        if (isMaster()) {
                            if (this->uDDOModel::mIsPlayer) {
                                if (getActionRequestPtr() != nullptr) {
                                    if (getActionRequestPtr()->mDamageAction != 0xFFFFFFFFu) {
                                        cContextPlayerInfo* pPlInfo = getContextPlayerInfo();
                                        if (pPlInfo != nullptr) {
                                            if (0.0f >= pPlInfo->mBaseInfo.mStamina_pri) {
                                                mStaminaCtrl.requestExternalUpdate(1.0f, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12u, cStaminaCtrl::PRIO_MIN);
                                                mStopStaminaRecoverFlg = false;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (mpContextPlayerInfo != nullptr) {
                            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageAfter_apply(pHitInfo);
                            if (isMaster()) {
                                if (this->uDDOModel::mIsPlayer) {
                                    if (getActionRequestPtr() != nullptr) {
                                        if (getActionRequestPtr()->mDamageAction != 0xFFFFFFFFu) {
                                            cContextPlayerInfo* pPlInfo = getContextPlayerInfo();
                                            if (pPlInfo != nullptr) {
                                                if (0.0f >= pPlInfo->mBaseInfo.mStamina_pri) {
                                                    mStaminaCtrl.requestExternalUpdate(1.0f, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12u, cStaminaCtrl::PRIO_MIN);
                                                    mStopStaminaRecoverFlg = false;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageAfter_apply(pHitInfo);
                            if (isMaster()) {
                                if (this->uDDOModel::mIsPlayer) {
                                    if (getActionRequestPtr() != nullptr) {
                                        if (getActionRequestPtr()->mDamageAction != 0xFFFFFFFFu) {
                                            cContextPlayerInfo* pPlInfo = getContextPlayerInfo();
                                            if (pPlInfo != nullptr) {
                                                if (0.0f >= pPlInfo->mBaseInfo.mStamina_pri) {
                                                    mStaminaCtrl.requestExternalUpdate(1.0f, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12u, cStaminaCtrl::PRIO_MIN);
                                                    mStopStaminaRecoverFlg = false;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uHuman::callbackFlick(cHitInfoAfter* pHitInfo) {
    if (mpShakeCtrl == nullptr) {
        return;
    }
    if (!isMoveFreeze()) {
        mpShakeCtrl->shake(pHitInfo, false, 0);
    }
}

__attribute__((weak)) void uHuman::callbackShrink(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::callbackShrink")
    /* stub */
}

void uHuman::callbackBlow(cHitInfoAfter* pHitInfo) {
    if (getActMgrPtr() == nullptr || getActionRequestPtr() == nullptr) {
        return;
    }
    if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_BLOW, pHitInfo, false)) {
        return;
    }
    uCharacter::callbackBlow(pHitInfo);
    if (pHitInfo == nullptr || pHitInfo->mCommonInfo.getAttckerPtr() == nullptr) {
        return;
    }
    u32 blowType = pHitInfo->mCommonInfo.mpAttackParam->mBlowType2;
    bool isAir = isObjStatus(2);
    bool isClimb = isObjStatus(0x20);
    bool isWallClimb = isObjStatus(0x8000);
    MtVector3 dir = nDDOMath::normalizeOwnerXZ(mDmActParam.getDamageDir(), *this);
    MtMatrix mat;
    nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, dir, MtVector3::Zero);
    mDamageQuat.setRotationMatrix(mat);
    u32 actNo = nHuman::ACT_BLOW;
    switch (blowType) {
        case 1:
            actNo = isAir ? nHuman::ACT_BLOW_AIR : nHuman::ACT_BLOW;
            break;
        case 2:
            actNo = isAir ? nHuman::ACT_BLOW_UPPER_AIR : nHuman::ACT_BLOW_UPPER;
            break;
        case 3:
            actNo = isAir ? nHuman::ACT_BLOW_STRIKE_AIR : nHuman::ACT_BLOW_STRIKE;
            break;
        case 4:
            if (isAir) {
                actNo = nHuman::ACT_BLOW_DROP_ON_AIR;
            } else if (isClimb || isWallClimb) {
                actNo = nHuman::ACT_BLOW;
            } else {
                actNo = nHuman::ACT_BLOW_DROP_ON;
            }
            break;
    }
    if (getActionRequestPtr() != nullptr) {
        getActionRequestPtr()->setDamageAction(actNo);
        getActionRequestPtr()->reqDamageAction();
        getOcdCtrlPtr()->reqOcdCure(0x1003);
    }
    if (isAir) {
        getHpDamageCtrlPtr()->startReactionRestraint(cpHpDamageCtrl::RESTRAINT_BLOW, 9.0f);
    }
}

bool uHuman::callbackShake(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (this->uCharacter::callbackShake(pHitInfo)) {
            if (getActMgrPtr() != nullptr) {
                if (mGuardComponent.mpActionRequest != nullptr) {
                    if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
                        if (pHitInfo->mCommonInfo.getAttckerPtr() != nullptr) {
                            if ((mObjStatus & 32ul) != 0) {
                                getActionRequestPtr()->mDamageAction = 152;
                                getActionRequestPtr()->mDamageActionReq = 152;
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

void uHuman::callbackQuake(cHitInfoAfter* pHitInfo) {
    getActionRequestPtr()->mDamageAction = 169;
    getActionRequestPtr()->reqDamageAction();
    mForceDmgActTimer = 30.0f;
}

void uHuman::callbackStorm(cHitInfoAfter* pHitInfo) {
    uCharacter::callbackStorm(pHitInfo);
    if (!mIsNoStorm) {
        // workaround
        MtVector3 dir = nDDOMath::normalizeOwnerXZ(
            *reinterpret_cast<const MtVector3*>(&reinterpret_cast<const char*>(&mDmActParam)[0x20]), *this);
        MtMatrix mat;
        nDDOMath::calcRotateVectorYZ(mat, MtVector3::AxisY, dir, MtVector3::Zero, MtVector3::Zero);
        mDamageQuat.setRotationMatrix(mat);
        u32 ActNo = decideDamageReactionOnlyFront(pHitInfo, nHuman::ACT_DAMAGE_WIND_S, true);
        mForceDmgActTimer = 30.0f;
        getActionRequestPtr()->mDamageAction = ActNo;
        getActionRequestPtr()->mDamageActionReq = ActNo;
    }
}

bool uHuman::isEnableStorm(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (this->uCharacter::isEnableStorm(pHitInfo)) {
        if (getActMgrPtr() != nullptr) {
            if (mGuardComponent.mpActionRequest != nullptr) {
                if ((mObjStatus & 513ul) == 1) {
                    if ((mObjStatus & 0x200000000ul) != 0) {
                        if (mForceDmgActTimer > 0.0f) {
                            return false;
                        }
                    }
                    return getActMgrPtr()->checkPriority(static_cast<nAction::ACT_PRIO>(static_cast<unsigned int>((static_cast<unsigned long>((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 8040)) & 1024) >> 10) + 7ul)), pHitInfo, false);
                }
            }
        }
    }
    return false;
}

bool uHuman::isEnableQuake(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (this->uCharacter::isEnableQuake(pHitInfo)) {
        if (getActMgrPtr() != nullptr) {
            if (mGuardComponent.mpActionRequest != nullptr) {
                if (!mIsNoQuake) {
                    if ((mObjStatus & 513ul) == 1) {
                        if ((mObjStatus & 0x200000000ul) != 0) {
                            if (mForceDmgActTimer > 0.0f) {
                                return false;
                            }
                        }
                        return getActMgrPtr()->checkPriority(static_cast<nAction::ACT_PRIO>(static_cast<unsigned int>((static_cast<unsigned long>((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 8040)) & 1024) >> 9) + 6ul)), pHitInfo, false);
                    }
                }
            }
        }
    }
    return false;
}

void uHuman::callbackAttackTest(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    this->uDDOModel::callbackAttackTest(pHitInfo);
    searchCorepoint(pHitInfo);
    cpPawnThink* p_pw_think = getPawnThinkPtr();
    if (p_pw_think != nullptr) {
        p_pw_think->callbackAttackTestPawnThink(pHitInfo);
    }
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackAttackTest(pHitInfo);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackAttackTest(pHitInfo);
                }
            }
        }
    }
}

void uHuman::callbackAttackTest_ShlNotify(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackAttackTest_ShlNotify(pHitInfo);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackAttackTest_ShlNotify(pHitInfo);
                }
            }
        }
    }
}

void uHuman::callbackDamageTest(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    this->uDDOModel::callbackDamageTest(pHitInfo);
    uDDOModel* pDfd = pHitInfo->mpDfdModel;
    if (pDfd != nullptr) {
        if (pDfd->isEnable()) {
            if (pHitInfo->mpDfdNode->getCollNode()->mNodeID == 9) {
                uDDOModel* pAtk = pHitInfo->mpAtkModel;
                if (pAtk != nullptr) {
                    if (pAtk->isEnable()) {
                        if (getStateActionPtr()->mpCurrentState != nullptr) {
                            if (getStateActionPtr()->getStateNo() == 283) {
                                cStateActDodgeAction* pDodgeState = static_cast<cStateActDodgeAction*>(getStateActionPtr()->mpCurrentState);
                                if (pDodgeState->getDodgeTargetUID() == pAtk->mUnitParam) {
                                    pDodgeState->mIsDodgeSuccess = true;
                                }
                                if (mpContextPlayerInfo != nullptr) {
                                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                                if (mpContextPlayerInfo != nullptr) {
                                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                                } else {
                                                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (mpContextPlayerInfo != nullptr) {
                                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                                if (mpContextPlayerInfo != nullptr) {
                                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                                } else {
                                                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (mpContextPlayerInfo != nullptr) {
                                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                        u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                            if (mpContextPlayerInfo != nullptr) {
                                                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                            } else {
                                                u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (mpContextPlayerInfo != nullptr) {
                            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                    u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                        if (mpContextPlayerInfo != nullptr) {
                                            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                        } else {
                                            u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (mpContextPlayerInfo != nullptr) {
                        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                    if (mpContextPlayerInfo != nullptr) {
                                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                    } else {
                                        u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpContextPlayerInfo != nullptr) {
                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                if (mpContextPlayerInfo != nullptr) {
                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                } else {
                                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (mpContextPlayerInfo != nullptr) {
                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                        u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                            if (mpContextPlayerInfo != nullptr) {
                                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                            } else {
                                u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mpContextPlayerInfo != nullptr) {
            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                    u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                        if (mpContextPlayerInfo != nullptr) {
                            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                        } else {
                            u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackDamageTest(pHitInfo);
                        }
                    }
                }
            }
        }
    }
}

void uHuman::callbackCaughtTest(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    this->uDDOModel::callbackCaughtTest(pHitInfo);
    uDDOModel* pDfd = pHitInfo->mpDfdModel;
    if (pDfd != nullptr) {
        if (pDfd->isEnable()) {
            if (pHitInfo->mpDfdNode->getCollNode()->mNodeID == 9) {
                uDDOModel* pAtk = pHitInfo->mpAtkModel;
                if (pAtk != nullptr) {
                    if (pAtk->isEnable()) {
                        if (getStateActionPtr()->mpCurrentState != nullptr) {
                            if (getStateActionPtr()->getStateNo() == 283) {
                                cStateActDodgeAction* pDodgeState = static_cast<cStateActDodgeAction*>(getStateActionPtr()->mpCurrentState);
                                if (pDodgeState->getDodgeTargetUID() == pAtk->mUnitParam) {
                                    pDodgeState->mIsDodgeSuccess = true;
                                }
                                if (mpContextPlayerInfo != nullptr) {
                                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                                if (mpContextPlayerInfo != nullptr) {
                                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                                } else {
                                                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (mpContextPlayerInfo != nullptr) {
                                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                                if (mpContextPlayerInfo != nullptr) {
                                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                                } else {
                                                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (mpContextPlayerInfo != nullptr) {
                                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                        u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                            if (mpContextPlayerInfo != nullptr) {
                                                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                            } else {
                                                u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (mpContextPlayerInfo != nullptr) {
                            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                    u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                        if (mpContextPlayerInfo != nullptr) {
                                            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                        } else {
                                            u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (mpContextPlayerInfo != nullptr) {
                        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                                u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                    if (mpContextPlayerInfo != nullptr) {
                                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                    } else {
                                        u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpContextPlayerInfo != nullptr) {
                    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                                if (mpContextPlayerInfo != nullptr) {
                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                } else {
                                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (mpContextPlayerInfo != nullptr) {
                if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                    if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                        u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                            if (mpContextPlayerInfo != nullptr) {
                                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                            } else {
                                u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                                mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mpContextPlayerInfo != nullptr) {
            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                    u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                        if (mpContextPlayerInfo != nullptr) {
                            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                        } else {
                            u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                            mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCaughtTest(pHitInfo);
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uHuman::callbackWinTarget(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::callbackWinTarget")
    /* stub */
}

void uHuman::callbackAttackEnd(cHitInfoAfter* pHitInfo) {
    uDDOModel::callbackAttackEnd(pHitInfo);
    playAttackReaction(pHitInfo);
    if (isMaster()) {
        s32 level;
        s32 param;
        if (mpContextPlayerInfo != nullptr && mpContextPlayerInfo->checkAbility(nAbility::ABILITY_0162, level, param, 0)) {
            f32 dam = pHitInfo->mHpDamageInfo.mDamage;
            if (dam > 0.0f) {
                f32 recover = dam * (static_cast<f32>(param) / 100.0f) + 1.0f;
                healHp(static_cast<HP_DATATYPE>(recover), false, 0);
            }
        }
    }
}

__attribute__((weak)) void uHuman::callbackCheck(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackCheck")
    /* stub */
}

void uHuman::callbackChecked(cHitInfo* pHitInfo) {
    uCharacter::callbackChecked(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAtk = pHitInfo->mpAtkModel;
    if (pAtk == nullptr || !pAtk->isEnable()) {
        return;
    }
    u16 nodeID = pHitInfo->mpAtkNode->getCollNode()->mNodeID;
    switch (nodeID) {
    case 1:
        if (mTouchType == nDDOModel::TOUCH_CATAPULT) {
            if (pAtk->isPlayer() || pAtk->isPawn()) {
                if (isEnable() && !isDead()) {
                    mIsTrodden = true;
                    mTroddenAngleY = nDDOMath::getTargetRadianY(pAtk->getPos(), getPos());
                }
            }
        }
        break;
    case 2:
        if (pHitInfo->mpDfdModel != nullptr) {
            if (pAtk->getObjCollisionPtr() != nullptr) {
                if (pHitInfo->mpDfdModel->getObjCollisionPtr() != nullptr) {
                    bool IsFriend = cpObjCollisionBase::isFriendHitAttr(pAtk->getObjCollisionPtr()->getHitGroup(), pHitInfo->mpDfdModel->getObjCollisionPtr()->getHitGroup());
                    if (IsFriend) {
                        if (pAtk->isShlBase()) {
                            uShlEnchant* pShl = static_cast<uShlEnchant*>(pAtk);
                            u32 uid = pHitInfo->mpAtkNode->getUID();
                            if (registerEnchantUid(uid, pShl->getEnchantIntervalTime())) {
                                uHuman* pHm = nullptr;
                                uDDOModel* pOwner = pShl->getOwner();
                                if (pOwner != nullptr) {
                                    if (pOwner->isHuman()) {
                                        pHm = static_cast<uHuman*>(pOwner);
                                        if (pOwner->isMyPlayer() && isNpc()) {
                                            nDDOUtility::requestOnTutorialFlg(78);
                                        }
                                        f32 extendTime = 0.0f;
                                        s32 level = 0, value = 0;
                                        if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0081, level, value, 0)) {
                                            extendTime = value;
                                        }
                                        cContextInterface& pInterface = mContextInterface;
                                        f32 rate = 0.0f;
                                        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0419, level, value, 0)) {
                                            rate = value / 100.0f - 1.0f;
                                        }
                                        pInterface.setEnchantRate(rate + (pShl->getEnchantRate() - 1.0f));
                                        rate = 1.0f;
                                        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0421, level, value, 0)) {
                                            rate = value / 100.0f;
                                        }
                                        pInterface.setAilmentDamage(rate * pShl->getAilmentDamage());
                                        nDDOGame::ELEMENT_TYPE elementType = pShl->getElementType();
                                        nObjCondition::OCD_ENCHANT_TYPE enchantType = nObjCondition::OCD_ENCHANT_FIRE;
                                        u32 effectIndex = 0;
                                        u32 seIndex = 101;
                                        switch (elementType) {
                                        case nDDOGame::ELEMENT_TYPE_FIRE:
                                            enchantType = nObjCondition::OCD_ENCHANT_FIRE;
                                            effectIndex = 0;
                                            seIndex = 101;
                                            break;
                                        case nDDOGame::ELEMENT_TYPE_ICE:
                                            enchantType = nObjCondition::OCD_ENCHANT_ICE;
                                            effectIndex = 1;
                                            seIndex = 102;
                                            break;
                                        case nDDOGame::ELEMENT_TYPE_THUNDER:
                                            enchantType = nObjCondition::OCD_ENCHANT_THUNDER;
                                            effectIndex = 2;
                                            seIndex = 103;
                                            break;
                                        case nDDOGame::ELEMENT_TYPE_HOLY:
                                            enchantType = nObjCondition::OCD_ENCHANT_HOLY;
                                            effectIndex = 3;
                                            seIndex = 104;
                                            break;
                                        case nDDOGame::ELEMENT_TYPE_DARK:
                                            enchantType = nObjCondition::OCD_ENCHANT_DARK;
                                            effectIndex = 4;
                                            seIndex = 105;
                                            break;
                                        default:
                                            break;
                                        }
                                        cOcdCustomReqInfo reqInfo;
                                        reqInfo.mActiveTime = extendTime + pShl->getEnchantTime();
                                        if (getOcdCtrlPtr()->isOcdActive(enchantType)) {
                                            cOcdStatusParam* pOcdParam = getOcdCtrlPtr()->getStatusParam(enchantType);
                                            if (pOcdParam != nullptr) {
                                                if (pOcdParam->getActiveTime() < reqInfo.mActiveTime) {
                                                    pOcdParam->setActiveTime(reqInfo.mActiveTime);
                                                    pOcdParam->setActiveTimeMax(reqInfo.mActiveTime);
                                                }
                                            }
                                        } else {
                                            getOcdCtrlPtr()->reqOcdApplyCustom(enchantType, reqInfo, nObjCondition::OCD_REASON_HIT, 60.0f, 0);
                                        }
                                        rEffectProvider* pEpv = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
                                        sEffectExt::EfcParam param;
                                        param.setParent(pHitInfo->mpDfdModel, -1);
                                        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 5, effectIndex, param, pHitInfo->mpDfdModel);
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getHitEnchantResource(), seIndex, pHitInfo->mpDfdModel, pHitInfo->mpDfdModel, 1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case 6:
        if (pAtk->isShlBase()) {
            uShlBase* pSb = static_cast<uShlBase*>(pAtk);
            bool flg = false;
            u32 good = 0;
            u32 bad = 0;
            u32 humanOnly = 0;
            cShlConditionInfo coninfo;
            bool add = false;
            if (pSb->getShlParam()->cast(cShlParamConditionBase::DTI) != nullptr) {
                uShlConditionBase* pShlCondition = static_cast<uShlConditionBase*>(pSb);
                pShlCondition->reCreateInfo();
                const cShlParamConditionBase* pPm = static_cast<const cShlParamConditionBase*>(pSb->getShlParam()->cast(cShlParamConditionBase::DTI));
                if (pPm->isCondition) {
                    flg = true;
                    good = pPm->goodStatus;
                    bad = pPm->badStatus;
                    humanOnly = pPm->HumanOriginalStatus;
                    add = pPm->isAdd;
                    coninfo.copy(pShlCondition->mInfo);
                    if (pSb->cast(uShlCustomConditionBase::DTI) != nullptr) {
                        if (pSb->getShlParam()->cast(cShlParamCustomConditionBase::DTI) != nullptr) {
                            const cShlParamCustomConditionBase* pcPm = static_cast<const cShlParamCustomConditionBase*>(pSb->getShlParam()->cast(cShlParamCustomConditionBase::DTI));
                            const uShlCustomConditionBase* pucPm = static_cast<const uShlCustomConditionBase*>(pSb->cast(uShlCustomConditionBase::DTI));
                            if (pucPm->mOwnerSkillLv > 0 && pucPm->mOwnerSkillLv <= sizeof(pcPm->mHosei) / sizeof(pcPm->mHosei[0])) {
                                coninfo.mActiveTime *= pcPm->mHosei[pucPm->mOwnerSkillLv - 1];
                            } else {
                                coninfo.mActiveTime = 300.0f;
                            }
                        }
                    }
                }
            }
            if (pSb->getShlParam()->cast(cShlParamConditionFollowMove::DTI) != nullptr) {
                const cShlParamConditionFollowMove* pPm = static_cast<const cShlParamConditionFollowMove*>(pSb->getShlParam()->cast(cShlParamConditionFollowMove::DTI));
                if (pPm->isCondition) {
                    flg = true;
                    good = pPm->goodStatus;
                    bad = pPm->badStatus;
                    humanOnly = pPm->HumanOriginalStatus;
                    add = pPm->isAdd;
                    coninfo.copy(pPm->mInfo);
                    if (pSb->cast(uShlCustomConditionFollowMove::DTI) != nullptr) {
                        if (pSb->getShlParam()->cast(cShlParamCustomConditionFollowMove::DTI) != nullptr) {
                            const cShlParamCustomConditionFollowMove* pcPm = static_cast<const cShlParamCustomConditionFollowMove*>(pSb->getShlParam()->cast(cShlParamCustomConditionFollowMove::DTI));
                            const uShlCustomConditionFollowMove* pucPm = static_cast<const uShlCustomConditionFollowMove*>(pSb->cast(uShlCustomConditionFollowMove::DTI));
                            if (pucPm->mOwnerSkillLv > 0 && pucPm->mOwnerSkillLv <= sizeof(pcPm->mHosei) / sizeof(pcPm->mHosei[0])) {
                                coninfo.mActiveTime *= pcPm->mHosei[pucPm->mOwnerSkillLv - 1];
                            } else {
                                coninfo.mActiveTime = 300.0f;
                            }
                        }
                    }
                }
            }
            using cShlParamConditionStick = cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>;
            if (pSb->getShlParam()->cast(cShlParamConditionStick::DTI) != nullptr) {
                const cShlParamConditionStick* pPm = static_cast<const cShlParamConditionStick*>(pSb->getShlParam()->cast(cShlParamConditionStick::DTI));
                if (pPm->isCondition) {
                    flg = true;
                    good = pPm->goodStatus;
                    bad = pPm->badStatus;
                    humanOnly = pPm->HumanOriginalStatus;
                    add = pPm->isAdd;
                    coninfo.copy(pPm->mInfo);
                }
            }
            if (pSb->cast(uShlComponentCtrl::DTI) != nullptr) {
                uShlComponentCtrl* pShl = static_cast<uShlComponentCtrl*>(pSb->cast(uShlComponentCtrl::DTI));
                if (pShl->hasCondition()) {
                    const cShlParamCompCondition* pPmCond = pShl->getParamCondition();
                    flg = true;
                    good = pPmCond->goodStatus;
                    bad = pPmCond->badStatus;
                    humanOnly = pPmCond->HumanOriginalStatus;
                    add = pPmCond->isAdd;
                    coninfo.copy(pPmCond->mInfo);
                    const cpShlConditionJob10Cs08* pPmCondJob10Cs08 = static_cast<const cpShlConditionJob10Cs08*>(pShl->getShlComponent(cpShlConditionJob10Cs08::DTI));
                    if (pPmCondJob10Cs08 != nullptr) {
                        coninfo.mBoostLv = pPmCondJob10Cs08->getBoostLv();
                    }
                    const cShlParamCompCustomCondition* pPmCstmCnd = static_cast<const cShlParamCompCustomCondition*>(pPmCond->cast(cShlParamCompCustomCondition::DTI));
                    if (pPmCstmCnd != nullptr) {
                        if (pShl->getOwnerSkillLv() > 0 && pShl->getOwnerSkillLv() <= sizeof(pPmCstmCnd->mHosei) / sizeof(pPmCstmCnd->mHosei[0])) {
                            coninfo.mActiveTime *= pPmCstmCnd->mHosei[pShl->getOwnerSkillLv() - 1];
                        } else {
                            coninfo.mActiveTime = 300.0f;
                        }
                    }
                }
            }
            if (flg) {
                if (add) {
                    if (humanOnly != 0) {
                        involvedCondition(humanOnly, true, 2, coninfo);
                    }
                    if (bad != 0) {
                        involvedCondition(bad, true, 0, coninfo);
                    }
                    if (good != 0) {
                        involvedCondition(good, true, 1, coninfo);
                    }
                } else {
                    if (humanOnly != 0) {
                        involvedCondition(humanOnly, false, 2, coninfo);
                    }
                    if (bad != 0) {
                        involvedCondition(bad, false, 0, coninfo);
                    }
                    if (good != 0) {
                        involvedCondition(good, false, 1, coninfo);
                    }
                }
            }
        }
        break;
    case 12:
        if (pHitInfo->mpDfdModel != nullptr) {
            if (pAtk->getObjCollisionPtr() != nullptr) {
                if (pHitInfo->mpDfdModel->getObjCollisionPtr() != nullptr) {
                    bool IsFriend = cpObjCollisionBase::isFriendHitAttr(pAtk->getObjCollisionPtr()->getHitGroup(), pHitInfo->mpDfdModel->getObjCollisionPtr()->getHitGroup());
                    if (IsFriend) {
                        addInvType(nObjCollision::INV_TYPE_HANDS_OF_GOD);
                        mIsJob05CS11InArea = true;
                        if (!mIsJob05CS11InAreaOld) {
                            nHumanActUtility::reqSetSynchronizeEffect(this, cpEffectProvider::EPV_TYPE_COMMON, 0x100000000ul, 1, 0, 18, -1, MtVector3::Zero);
                        } else {
                            nHumanActUtility::reqOnSyncFlag(this, 0x100000000ul);
                        }
                    }
                }
            }
        }
        break;
    case 13:
        if (pAtk->isShlBase()) {
            if (pHitInfo->mpDfdModel != nullptr && pHitInfo->mpDfdModel->isHuman()) {
                if (pHitInfo->mpDfdModel->getChargeCtrlPtr() != nullptr) {
                    uShlBase* pAtk = static_cast<uShlBase*>(pHitInfo->mpAtkModel);
                    uHuman* pDef = static_cast<uHuman*>(pHitInfo->mpDfdModel);
                    if (pAtk->getShlParam()->cast(cShlParamShortCharge::DTI) != nullptr) {
                        const cShlParamShortCharge* pPm = static_cast<const cShlParamShortCharge*>(pAtk->getShlParam()->cast(cShlParamShortCharge::DTI));
                        pDef->getChargeCtrlPtr()->setMgcShortChargeHosei(pPm->MgcChargeRate);
                        pDef->getChargeCtrlPtr()->setPysShortChargeHosei(pPm->PysChargeRate);
                    }
                    pDef->setIsHittingShortCharge(true);
                }
            }
        }
        break;
    case 14:
        if (pAtk->isShlBase()) {
            if (pHitInfo->mpDfdModel != nullptr) {
                if (pAtk->getObjCollisionPtr() != nullptr) {
                    if (pHitInfo->mpDfdModel->getObjCollisionPtr() != nullptr) {
                        if (!isNpc()) {
                            bool IsFriend = cpObjCollisionBase::isFriendHitAttr(pAtk->getObjCollisionPtr()->getHitGroup(), pHitInfo->mpDfdModel->getObjCollisionPtr()->getHitGroup());
                            if (IsFriend) {
                                uShlBase* pAtkShl = static_cast<uShlBase*>(pHitInfo->mpAtkModel);
                                if (pAtkShl != nullptr) {
                                    uDDOModel* pModel = pAtkShl->getOwner();
                                    if (pModel != nullptr && pModel->isHuman()) {
                                        uHuman* pHuman = static_cast<uHuman*>(pModel);
                                        if (pHuman->mpJob09 != nullptr) {
                                            mFrightBoardLv = pHuman->mpJob09->getFrightBoardLevel();
                                            mCanJob09FrightBoardJump = true;
                                            if (isObjStatus(1)) {
                                                setJob09FrightBoardLand();
                                                mpFrightBoard = pAtkShl;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case 15:
        if (pAtk->isShlBase()) {
            if (pHitInfo->mpDfdModel != nullptr) {
                if (pAtk->getObjCollisionPtr() != nullptr) {
                    if (pHitInfo->mpDfdModel->getObjCollisionPtr() != nullptr) {
                        if (!isNpc()) {
                            bool IsFriend = cpObjCollisionBase::isFriendHitAttr(pAtk->getObjCollisionPtr()->getHitGroup(), pHitInfo->mpDfdModel->getObjCollisionPtr()->getHitGroup());
                            if (IsFriend) {
                                uShlBase* pAtkShl = static_cast<uShlBase*>(pHitInfo->mpAtkModel);
                                if (pAtkShl != nullptr) {
                                    uDDOModel* pModel = pAtkShl->getOwner();
                                    if (pModel != nullptr && pModel->isHuman()) {
                                        uHuman* pHuman = static_cast<uHuman*>(pModel);
                                        if (pHuman->mpJob09 != nullptr) {
                                            mFrightBoardLv = pHuman->mpJob09->getFrightBoardLevel();
                                            mCanJob09FrightBoardJump = true;
                                            if (isObjStatus(2)) {
                                                setJob09FrightBoardAir();
                                                mpFrightBoard = pAtkShl;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case 22:
        if (isMaster()) {
            if (pHitInfo->mpAtkModel != nullptr) {
                if (pHitInfo->mpDfdModel != nullptr) {
                    if (pHitInfo->mpAtkModel->getObjCollisionPtr() != nullptr) {
                        if (pHitInfo->mpDfdModel->getObjCollisionPtr() != nullptr) {
                            bool IsFriend = cpObjCollisionBase::isFriendHitAttr(pHitInfo->mpAtkModel->getObjCollisionPtr()->getHitGroup(), pHitInfo->mpDfdModel->getObjCollisionPtr()->getHitGroup());
                            if (IsFriend) {
                                if (pAtk->isShlBase() && pAtk->isKindOf(uShlFriendSupport::DTI)) {
                                    uShlFriendSupport* pSupportShl = static_cast<uShlFriendSupport*>(pAtk);
                                    const cShlParamFriendSupport* pParam = pSupportShl->getShlParam();
                                    if (pParam != nullptr) {
                                        u32 uid = pHitInfo->mpAtkNode->getUID();
                                        if (registerEnchantUid(uid, pParam->mConstInterval)) {
                                            if (pSupportShl->getOwner() != nullptr && pSupportShl->getOwner()->isEnable()) {
                                                if (pSupportShl->getOwner()->isMaster()) {
                                                    if (pParam->mCheckShl >= 0) {
                                                        cpShlShotCtrl::cShlShotReqInfo info;
                                                        info.mShotGroup = pSupportShl->getShlParamGroup();
                                                        info.mTargetUId = getUnitParam();
                                                        info.mLockOnIndex = 0;
                                                        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
                                                        info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_LOCKON);
                                                        info.mShotIndex = pParam->mCheckShl;
                                                        pSupportShl->getOwner()->getShlShotCtrlPtr()->requestShotShell(info, false);
                                                    }
                                                } else {
                                                    nHuman::stShellRequestMsg msg;
                                                    msg.mShlOwnerUID = pSupportShl->getOwner()->getUnitParam();
                                                    msg.mTargetUID = getUnitParam();
                                                    msg.mLockOnIndex = 0;
                                                    msg.mShotSys = cpShlShotCtrl::SHL_NET_FILTER_LOCKON | cpShlShotCtrl::SHL_NET_STS_NO_ACTION;
                                                    msg.mShotGroup = pSupportShl->getShlParamGroup();
                                                    msg.mShotIndex = pParam->mCheckShl;
                                                    cContextInterface& context = mContextInterface;
                                                    context.registShellRequestMsg(msg);
                                                    context.shellRequestNetFlagOn();
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    }
}

void uHuman::callbackCatch(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    this->uDDOModel::callbackCatch(pHitInfo);
    callbackCatch_Sub(pHitInfo->mpAtkNode->getAttackParam(), pHitInfo->mpDfdModel, pHitInfo->mHitPos);
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCatch(pHitInfo);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCatch(pHitInfo);
                }
            }
        }
    }
}

void uHuman::callbackCatch_Shl(cShlNotifyInfo* pInfo) {
    // Approximate from the ELF
    callbackCatch_Sub(pInfo->mpAttackParam, pInfo->mpDfdModel, pInfo->mHitPos);
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCatch_Shl(pInfo);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCatch_Shl(pInfo);
                }
            }
        }
    }
}

__attribute__((weak)) void uHuman::callbackCatch_Sub(const cAttackParam* pAttackParam, uDDOModel* pDfdModel, MtVector3& hitPos) {
    DDON_STUB("uHuman::callbackCatch_Sub")
    /* stub */
}

void uHuman::callbackHitLand() {
    if (mpContextPlayerInfo != nullptr) {
        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                    if (mpContextPlayerInfo != nullptr) {
                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackHitLand();
                        if (mpHugeble != nullptr) {
                            if (!mpHugeble->isHugebleFixed()) {
                                if (sArea::getInstance() != nullptr) {
                                    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                                        if (!isMaster()) {
                                            cContextInterface::setActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u, 0u);
                                            cContextInterface::clrIsReqAction(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u);
                                        }
                                    }
                                }
                                this->uCharacter::callbackHitLand();
                            }
                        }
                    } else {
                        u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                        mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackHitLand();
                        if (mpHugeble != nullptr) {
                            if (!mpHugeble->isHugebleFixed()) {
                                if (sArea::getInstance() != nullptr) {
                                    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                                        if (!isMaster()) {
                                            cContextInterface::setActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u, 0u);
                                            cContextInterface::clrIsReqAction(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u);
                                        }
                                    }
                                }
                                this->uCharacter::callbackHitLand();
                            }
                        }
                    }
                } else {
                    if (mpHugeble != nullptr) {
                        if (!mpHugeble->isHugebleFixed()) {
                            if (sArea::getInstance() != nullptr) {
                                if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                                    if (!isMaster()) {
                                        cContextInterface::setActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u, 0u);
                                        cContextInterface::clrIsReqAction(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u);
                                    }
                                }
                            }
                            this->uCharacter::callbackHitLand();
                        }
                    }
                }
            } else {
                if (mpHugeble != nullptr) {
                    if (!mpHugeble->isHugebleFixed()) {
                        if (sArea::getInstance() != nullptr) {
                            if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                                if (!isMaster()) {
                                    cContextInterface::setActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u, 0u);
                                    cContextInterface::clrIsReqAction(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u);
                                }
                            }
                        }
                        this->uCharacter::callbackHitLand();
                    }
                }
            }
        } else {
            if (mpHugeble != nullptr) {
                if (!mpHugeble->isHugebleFixed()) {
                    if (sArea::getInstance() != nullptr) {
                        if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                            if (!isMaster()) {
                                cContextInterface::setActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u, 0u);
                                cContextInterface::clrIsReqAction(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u);
                            }
                        }
                    }
                    this->uCharacter::callbackHitLand();
                }
            }
        }
    } else {
        if (mpHugeble != nullptr) {
            if (!mpHugeble->isHugebleFixed()) {
                if (sArea::getInstance() != nullptr) {
                    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                        if (!isMaster()) {
                            cContextInterface::setActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u, 0u);
                            cContextInterface::clrIsReqAction(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u);
                        }
                    }
                }
                this->uCharacter::callbackHitLand();
            }
        }
    }
}

void uHuman::callbackFall() {
    u32 t0 = getActMgrPtr()->getActionNo();
    if (t0 == 191) {
        return;
    }
    if (t0 != 193) {
        this->uCharacter::callbackFall();
    }
}

void uHuman::callbackAltitudeFall() {
    if (mGuardComponent.mpActionRequest == nullptr) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(4109u)) {
        return;
    }
    if ((mObjStatusOld & 8ul) != 0) {
        return;
    }
    getActionRequestPtr()->mFallAction = 182;
    getActionRequestPtr()->mFallActionReq = 182;
}

__attribute__((weak)) void uHuman::callbackAltitudeFallLand() {
    DDON_STUB("uHuman::callbackAltitudeFallLand")
    /* stub */
}

void uHuman::callbackCreateShl(uShlBase* pShl) {
    // Approximate from the ELF
    this->uDDOModel::callbackCreateShl(pShl);
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCreateShl(pShl);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackCreateShl(pShl);
                }
            }
        }
    }
}

void uHuman::callbackLostEnd(bool setupFlag) {
    getStateLivePtr()->setState(515);
    if (setupFlag) {
        return;
    }
    if (!isMaster()) {
        return;
    }
    cContextInterface::setStateLive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 515u);
    getActionRequestPtr()->mRequestActionReq = 116;
}

void uHuman::callbackRescue(u32 unitParam, u32 touchType) {
    uCharacter::callbackRescue(unitParam, touchType);
    if (!isMaster() || !isHuman()) {
        return;
    }
    switch (getTouchType()) {
    case nDDOModel::TOUCH_RESCUE:
    case nDDOModel::TOUCH_RESCUE_ADD: {
        cContextInterface& pInterface = mContextInterface;
        if (pInterface.isInjured()) {
            if (mGuardComponent.mpStateAction != nullptr) {
                if (getStateLivePtr()->getStateNo() == cState::STATE_INJURED && getStateLivePtr()->mpCurrentState != nullptr) {
                    cStateLiveInjured* pState = static_cast<cStateLiveInjured*>(getStateLivePtr()->mpCurrentState);
                    pState->addInjurePlayer(unitParam);
                    return;
                }
            }
        }
        break;
    }
    case nDDOModel::TOUCH_STAMINA_RESCUE: {
        f32 stamina = getComAdjustParam(50);
        getStaminaCtrl().requestExternalUpdate(stamina, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12, cStaminaCtrl::PRIO_MIN);
        if (getActMgrPtr() != nullptr && getActionRequestPtr() != nullptr) {
            if (getActMgrPtr()->getActionNo() == nHuman::ACT_STAMINA_REFRESH_FROM_DASH || getActMgrPtr()->getActionNo() == nHuman::ACT_STAMINA_REFRESH_FROM_FOOTWORK) {
                getActionRequestPtr()->setEndAction(nHuman::ACT_STAMINA_REFRESH_RCOVER);
                getActionRequestPtr()->reqEndAction();
            }
        }
        break;
    }
    case nDDOModel::TOUCH_OCD_RESCUE_STUN:
    case nDDOModel::TOUCH_OCD_RESCUE_SLEEP:
    case nDDOModel::TOUCH_OCD_RESCUE_SPREAD:
    case nDDOModel::TOUCH_OCD_RESCUE_FREEZE: {
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FAINT)) {
            getOcdCtrlPtr()->reqOcdCure(nObjCondition::OCD_BAD_FAINT);
        }
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SLEEP)) {
            getOcdCtrlPtr()->reqOcdCure(nObjCondition::OCD_BAD_SLEEP);
        }
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SPREAD)) {
            getOcdCtrlPtr()->reqOcdCure(nObjCondition::OCD_BAD_SPREAD);
        }
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FREEZE)) {
            getOcdCtrlPtr()->reqOcdCure(nObjCondition::OCD_BAD_FREEZE);
        }
        uBaseModel* pUnit = sSetManager::getInstance()->getLayoutUnit(unitParam);
        if (pUnit != nullptr && pUnit->isEnable()) {
            uDDOModel* pDm = static_cast<uDDOModel*>(pUnit);
            if (pDm->isHuman()) {
                uHuman* pHu = static_cast<uHuman*>(pDm);
                {
                    s32 level;
                    s32 param;
                    if (pHu->getContextPlayerInfo() != nullptr && pHu->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0416, level, param, 0)) {
                        catchAbnormalCondition(nObjCondition::OCD_GOOD_PHYS_ATK, param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                        catchAbnormalCondition(nObjCondition::OCD_GOOD_MGC_ATK, param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                    }
                }
                {
                    s32 level;
                    s32 param;
                    if (pHu->getContextPlayerInfo() != nullptr && pHu->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0417, level, param, 0)) {
                        catchAbnormalCondition(nObjCondition::OCD_GOOD_PHYS_DEF, param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                        catchAbnormalCondition(nObjCondition::OCD_GOOD_MGC_DEF, param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                    }
                }
                {
                    s32 level;
                    s32 param;
                    if (pHu->getContextPlayerInfo() != nullptr && pHu->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0418, level, param, 0)) {
                        catchAbnormalCondition(nObjCondition::OCD_GOOD_STAMINA, param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                    }
                }
            }
        }
        break;
    }
    case nDDOModel::TOUCH_OCD_RESCUE_EROSION: {
        if (getActionRequestPtr() != nullptr) {
            bool issuccess = false;
            u32 actno = getActMgrPtr()->getActionNo();
            if (isPawn()) {
                if (actno == nHuman::ACT_WALK || actno == nHuman::ACT_EROSION_TOUCH_REACTION || isFootWork() || actno == nHuman::ACT_RUN || actno == nHuman::ACT_DASH || actno == nHuman::ACT_CATCH_FAILED_LAND) {
                    issuccess = true;
                }
            } else {
                if (actno == nHuman::ACT_WALK || actno == nHuman::ACT_EROSION_TOUCH_REACTION || isFootWork() || actno == nHuman::ACT_CATCH_FAILED_LAND) {
                    issuccess = true;
                }
            }
            if (issuccess) {
                issuccess = false;
                if (!isReceiveErosionRescue()) {
                    for (s8 i = 0; i < 8; i++) {
                        mUniqueId[i] = 0;
                    }
                }
                for (s8 i = 0; i < 8; i++) {
                    if (mUniqueId[i] == unitParam) {
                        issuccess = true;
                        break;
                    }
                }
                if (!issuccess) {
                    for (s8 i = 0; i < 8; i++) {
                        if (mUniqueId[i] == 0) {
                            uHuman* pTgt = static_cast<uHuman*>(sSetManager::getInstance()->getLayoutUnit(unitParam));
                            if (pTgt != nullptr) {
                                pTgt->setErosionIsRescuing(true);
                            }
                            mUniqueId[i] = unitParam;
                            issuccess = true;
                            break;
                        }
                    }
                }
                if (issuccess || !isReceiveErosionRescue()) {
                    getActionRequestPtr()->setEndAction(nHuman::ACT_EROSION_TOUCH_REACTION);
                    getActionRequestPtr()->reqEndAction();
                }
            }
        }
        break;
    }
    default:
        break;
    }
}

void uHuman::callbackOcdSeal() {
    // Approximate from the ELF
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackOcdSeal();
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->callbackOcdSeal();
                }
            }
        }
    }
}

__attribute__((weak)) void uHuman::callbackReqOcdAction(cOcdInfo& OcdInfo, bool initFlag) {
    DDON_STUB("uHuman::callbackReqOcdAction")
    /* stub */
}

void uHuman::callbackEquip(nCharacterData::EQUIP_SLOT_TYPE category, nCharacterData::EQUIP_TYPE type) {
    // Approximate from the ELF
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    mpContextPlayerInfo->setContextCalcParam();
    cParentRegionStatus* t0 = getHpDamageCtrlPtr()->getParentRegion(0u);
    if (t0 != nullptr) {
        cContextPlayerInfo* t1 = mpContextPlayerInfo;
        u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t1->mCurrentJob_pri));
        u32 t3 = t1->mFinalJobInfoList.elems[(t2 <= 9u) ? t2 : 0u].mConstitution_pri;
        t0->mBlowInfo.mEnduranceMax = static_cast<float>(t3);
        t0->mShrinkInfo.mEnduranceMax = static_cast<float>(t3);
        if (mpContextPlayerInfo != nullptr) {
            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                    u32 t4 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    cpJobBase* pJobComp = mJobCompArray.elems[(t4 <= 9u) ? t4 : 0u];
                    if (pJobComp != nullptr) {
                        pJobComp->callbackEquipJob(category);
                    }
                }
            }
        }
    } else {
        if (mpContextPlayerInfo != nullptr) {
            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                    u32 t4 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    cpJobBase* pJobComp = mJobCompArray.elems[(t4 <= 9u) ? t4 : 0u];
                    if (pJobComp != nullptr) {
                        pJobComp->callbackEquipJob(category);
                    }
                }
            }
        }
    }
}

void uHuman::notifyDeleteShell(s32 work) {
    // Approximate from the ELF
    mIsShotDead = true;
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->notifyDeleteShell(work);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->notifyDeleteShell(work);
                }
            }
        }
    }
}

__attribute__((weak)) u32 uHuman::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    DDON_STUB("uHuman::replaceCollisionAttr")
    return {};
}

bool uHuman::callbackRegistInterPolateGeom(MtVector3& oldPos, const MtVector3& currentPos, f32 radius, const cHitGeom* pGeom) {
    return false;
}

void uHuman::callbackBeginEvent() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    if (mpJob04 == nullptr) {
        return;
    }
    mpJob04->clearAllCircle();
}

void uHuman::hitInstantDeath(bool isFall, bool isWall) {
    // Approximate from the ELF
    this->uCharacter::hitInstantDeath(isFall, isWall);
    if (!this->uDDOModel::mIsHumanEnemy) {
        bool t0 = isMaster();
        if (!t0 || !this->uDDOModel::mIsPawn) {
            if (!this->uDDOModel::mIsNpc) {
                if (getOcdCtrlPtr()->isOcdActive(12295u)) {
                    if (isMaster()) {
                        if (this->uDDOModel::mIsPlayer) {
                            if (mGoldWarpRno == 0) {
                                mGoldWarpRno = 1;
                            }
                        } else {
                            setSafePosDown();
                        }
                    } else {
                        setSafePosDown();
                    }
                } else {
                    mIsInstantDeath = true;
                    if (mIsInstantDeathFall) {
                        if (isFall) {
                            if (isWall) {
                                mInstantDeathFallTimer = 0.0f;
                            }
                        }
                    } else {
                        if (isFall) {
                            mIsInstantDeathFall = true;
                            mInstantDeathFallTimer = 60.0f;
                        }
                    }
                }
            } else {
                setSafePosDown();
            }
        } else {
            setSafePosDown();
        }
    } else {
        setSafePosDown();
    }
}

void uHuman::setHugebleDeath() {
    if (!isMaster()) {
        return;
    }
    if (getActMgrPtr() != nullptr) {
        if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_HUGEBLE, static_cast<cHitInfoAfter*>(nullptr), false)) {
            if (getActionRequestPtr() != nullptr) {
                getActionRequestPtr()->mDamageAction = 178;
                getActionRequestPtr()->mDamageActionReq = 178;
            }
        }
    } else {
        if (getActionRequestPtr() != nullptr) {
            getActionRequestPtr()->mDamageAction = 178;
            getActionRequestPtr()->mDamageActionReq = 178;
        }
    }
}

void uHuman::initCharacterEdit() {
    rCharacterEdit* pRes = cContextInterface::getCharacterEdit(mContextInterface.mpContextInstance);
    if (this->uDDOModel::mIsPlayer) {
        pRes->mpEditParam->mFlag = 5;
    } else {
        if (this->uDDOModel::mIsPawn) {
            pRes->mpEditParam->mFlag = 10;
        }
    }
    initCharacterEditCommon(pRes);
}

void uHuman::initCharacterEditCommon(rCharacterEdit* pRes) {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    if (pRes == nullptr) {
        return;
    }
    mpCharacterEdit->setResource(pRes);
    mpCharacterEdit->updateBody(true);
    if ((mpMotionFilter = static_cast<cpMotionFilter*>(mComponentMgr.find(cpMotionFilter::DTI, true))) == nullptr) {
        return;
    }
    cResource* t0 = sArchiveManager::getInstance()->createRes("Human", "RES_ID_MOTION_FILTER_MOT_FILTER", 1u, false);
    if (t0 != nullptr) {
        mpMotionFilter->setResource(static_cast<rMotionFilter*>(t0));
        t0->release();
    }
    mpMotionFilter->init();
}

void uHuman::initBake() {
    if (mpBakeJoint == nullptr) {
        return;
    }
    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEvent()) {
        mpBakeJoint->requestBake(10u, 2);
    } else {
        mpBakeJoint->requestBake(7u, 2);
    }
}

bool uHuman::isBaked() {
    if (mpBakeJoint != nullptr) {
        return sBakingJointOrder::getInstance()->isBaked(mpBakeJoint->mHandle);
    } else {
        return false;
    }
}

bool uHuman::updateArmIK() {
    bool UseGSwordIK = false;
    f32 blend_r = 0.0f;
    f32 blend_l = 0.0f;
    nIKCtrl::EFF_BEHAVIOR behavior = nIKCtrl::EB_ROT_EFFECTOR;
    for (u32 i = 0; i < 2; i++) {
        u32 mot_no = getMotionNo(i);
        u32 bank = (mot_no >> 8) & 0xf;
        u32 index = mot_no & 0xff;
        rMotionParam* pMotParam = getMotionParam(bank);
        if (pMotParam != nullptr) {
            cMotionParam* pData = pMotParam->getData(index);
            if (pData != nullptr) {
                u32 IKFlag;
                if (isNpc() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->isFsmEventPlay()) {
                    IKFlag = pData->mIKFlagFSM;
                } else {
                    IKFlag = pData->mIKFlag;
                }
                if ((IKFlag & 1) != 0) {
                    f32 blend = 0.0f;
                    blend = getKeyFrameF32(4, static_cast<MOT_TYPE>(i));
                    blend_r = blend < 0.0f ? 0.0f : blend;
                    blend = getKeyFrameF32(5, static_cast<MOT_TYPE>(i));
                    blend_l = blend < 0.0f ? 0.0f : blend;
                    if ((IKFlag & 2) != 0) {
                        behavior = nIKCtrl::EB_ROT_MOTION;
                    }
                    UseGSwordIK = true;
                }
            }
        }
    }
    if (getJob() == nHuman::JOB_ID_07 || getJob() == nHuman::JOB_ID_10) {
        if (isBattleModel()) {
            bool isUseGSwordIKForce = false;
            u32 bank = getMotionNo(0) & 0xf00;
            if (bank == 0x300 || bank == 0x400) {
                isUseGSwordIKForce = true;
            }
            if (getJob() == nHuman::JOB_ID_10) {
                if (bank == 0xe00) {
                    isUseGSwordIKForce = true;
                }
            }
            if (isUseGSwordIKForce) {
                blend_r = 1.0f;
                blend_l = 1.0f;
                UseGSwordIK = true;
            }
        }
    }
    u32 workR = getKeyFrameWork(4, MOT_BASE);
    u32 workL = getKeyFrameWork(5, MOT_BASE);
    if (workR == 1) {
        blend_r = 0.0f;
    }
    if (workL == 1) {
        blend_l = 0.0f;
    }
    if (UseGSwordIK) {
        if (mpIKCtrl != nullptr) {
            cIKHandle* pIKHandle;
            pIKHandle = mpIKCtrl->getIKHandle(nIKCtrl::R_ARM);
            pIKHandle->setIKActive(true);
            pIKHandle->setIKTarget(this, 153, 9001);
            pIKHandle->setBehavior(behavior);
            pIKHandle->setCnsIKBlend(blend_r, 0.2f);
            pIKHandle = mpIKCtrl->getIKHandle(nIKCtrl::L_ARM);
            pIKHandle->setIKActive(true);
            pIKHandle->setIKTarget(this, 154, 9001);
            pIKHandle->setBehavior(behavior);
            pIKHandle->setCnsIKBlend(blend_l, 0.2f);
        }
    } else {
        if (mpIKCtrl != nullptr) {
            cIKHandle* pIKHandle;
            pIKHandle = mpIKCtrl->getIKHandle(nIKCtrl::R_ARM);
            pIKHandle->setIKActive(false);
            pIKHandle->setCnsIKBlend(0.0f, 0.2f);
            pIKHandle = mpIKCtrl->getIKHandle(nIKCtrl::L_ARM);
            pIKHandle->setIKActive(false);
            pIKHandle->setCnsIKBlend(0.0f, 0.2f);
        }
    }
    return UseGSwordIK;
}

void uHuman::calcSetSitEmoHandPos() {
    uModel::Joint* pJnt14 = getJointFromNo(14);
    uModel::Joint* pJnt15 = getJointFromNo(15);
    uModel::Joint* pJnt18 = getJointFromNo(18);
    uModel::Joint* pJnt19 = getJointFromNo(19);
    if (pJnt14 == nullptr || pJnt15 == nullptr || pJnt18 == nullptr || pJnt19 == nullptr) {
        return;
    }
    MtVector3 vec1 = (pJnt15->getWorldPos() - pJnt14->getWorldPos()).normalizeFast();
    MtVector3 vec2 = (pJnt19->getWorldPos() - pJnt18->getWorldPos()).normalizeFast();
    f32 length1 = (pJnt14->getWorldPos() - pJnt15->getWorldPos()).length();
    f32 length2 = (pJnt18->getWorldPos() - pJnt19->getWorldPos()).length();
    MtVector3 pos1 = pJnt14->getWorldPos() + vec1 * (length1 * 0.4f);
    MtVector3 pos2 = pJnt18->getWorldPos() + vec2 * (length2 * 0.4f);
    MtVector3 pos3 = (pos1 + pos2) * 0.5f;
    pos3.y += 7.0f;
    f32 rate = getKeyFrameF32(4, MOT_BASE);
    requestIK(nIKCtrl::R_ARM, pos3, rate);
}

void uHuman::initHeadCtrl() {
    if (mpHeadCtrl == nullptr) {
        return;
    }
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("Human");
    cResource* pRes = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_HUMAN_HEAD_CTRL"), 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHeadCtrl->setResource(static_cast<rHeadCtrl*>(pRes));
    pRes->release();
}

void uHuman::updateHeadCtrl() {
    if (mpHeadCtrl == nullptr) {
        return;
    }
    mpHeadCtrl->updateHeadCtrl();
}

void uHuman::initLegCtrl() {
    if (mpLegCtrl == nullptr) {
        return;
    }
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("Human");
    cResource* pRes = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_HUMAN_LEG_CTRL"), 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpLegCtrl->setResource(static_cast<rLegCtrl*>(pRes));
    pRes->release();
}

void uHuman::updateLegCtrl() {
    if (mpLegCtrl == nullptr) {
        return;
    }
    mpLegCtrl->updateLegCtrl();
}

void uHuman::initShakeCtrl() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("Human");
    cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_HUMAN_DAMAGE_SHAKE_CTRL"), 1u, false);
    if (mpShakeCtrl != nullptr) {
        if (t2 != nullptr) {
            mpShakeCtrl->setResource(static_cast<rShakeCtrl*>(t2), 0u);
            t2->release();
            sArchiveManager* t3 = sArchiveManager::getInstance();
            ARC_TAGID t4 = rArchiveListArray::convTagId("Human");
            cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_HUMAN_ICE_SHAKE_CTRL"), 1u, false);
            if (mpShakeCtrl != nullptr) {
                if (t5 != nullptr) {
                    mpShakeCtrl->setResource(static_cast<rShakeCtrl*>(t5), 1u);
                    t5->release();
                }
            } else {
                if (t5 != nullptr) {
                    t5->release();
                }
            }
        } else {
            sArchiveManager* t3 = sArchiveManager::getInstance();
            ARC_TAGID t4 = rArchiveListArray::convTagId("Human");
            cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_HUMAN_ICE_SHAKE_CTRL"), 1u, false);
            if (mpShakeCtrl != nullptr) {
                if (t5 != nullptr) {
                    mpShakeCtrl->setResource(static_cast<rShakeCtrl*>(t5), 1u);
                    t5->release();
                }
            } else {
                if (t5 != nullptr) {
                    t5->release();
                }
            }
        }
    } else {
        if (t2 != nullptr) {
            t2->release();
            sArchiveManager* t3 = sArchiveManager::getInstance();
            ARC_TAGID t4 = rArchiveListArray::convTagId("Human");
            cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_HUMAN_ICE_SHAKE_CTRL"), 1u, false);
            if (mpShakeCtrl != nullptr) {
                if (t5 != nullptr) {
                    mpShakeCtrl->setResource(static_cast<rShakeCtrl*>(t5), 1u);
                    t5->release();
                }
            } else {
                if (t5 != nullptr) {
                    t5->release();
                }
            }
        } else {
            sArchiveManager* t3 = sArchiveManager::getInstance();
            ARC_TAGID t4 = rArchiveListArray::convTagId("Human");
            cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_HUMAN_ICE_SHAKE_CTRL"), 1u, false);
            if (mpShakeCtrl != nullptr) {
                if (t5 != nullptr) {
                    mpShakeCtrl->setResource(static_cast<rShakeCtrl*>(t5), 1u);
                    t5->release();
                }
            } else {
                if (t5 != nullptr) {
                    t5->release();
                }
            }
        }
    }
}

void uHuman::updateShakeCtrl() {
    if (mpShakeCtrl == nullptr) {
        return;
    }
    mpShakeCtrl->updateShakeCtrl();
}

void uHuman::requestIK(nIKCtrl::IK_TYPE ikType, const MtVector3& pos, f32 blendrate) {
    if (static_cast<u32>(ikType) >= nIKCtrl::IK_TYPE_NUM) {
        return;
    }
    cReqIKInfo& t0 = mReqIKInfo[ikType];
    t0.mIsActive = true;
    t0.mBehavior = static_cast<nIKCtrl::EFF_BEHAVIOR>(0);
    t0.mEffector = MtMatrix::Identity;
    t0.mEffector.m[3] = MtVector4(pos, 1.0f);
    cIKHandle* pHandle = mpIKCtrl->getIKHandle(ikType);
    pHandle->setCnsIKBlend(blendrate, 0.2f);
}

bool uHuman::isNowEmotion() {
    return (getActMgrPtr()->getActionNo() - 242u) <= 130u;
}

bool uHuman::isNowEmotionLoop() {
    // Approximate from the ELF
    u32 nowAct = getActMgrPtr()->getActionNo();
    if ((nowAct - 281u) <= 65u) {
        if ((nowAct - 283u) <= 19u) {
            return static_cast<bool>((0x7BF78u >> (static_cast<unsigned char>(nowAct + 229u) & 31)) & 1u);
        }
    } else {
        if (nowAct != 272) {
            if (nowAct != 354) {
                return false;
            }
        }
    }
    return true;
}

bool uHuman::isContinuousCallEmotion(u32 ReqActNo) {
    // Approximate from the ELF
    if (getActMgrPtr() != nullptr) {
        u32 nowActNo = getActMgrPtr()->getActionNo();
        const MtDTI& t0 = getActMgrPtr()->getAction()->getDTI();
        MT_CTSTR v0_1 = cHumanActEmotionLoop::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent == nullptr) {
                    return ReqActNo != nowActNo;
                } else {
                    v0_0 = v0_0->mpParent;
                }
            } else {
                if (nowActNo != (ReqActNo + 1u)) {
                    return ReqActNo != nowActNo;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool uHuman::checkGuardCharge() {
    if (mpJob05 != nullptr) {
        return mpJob05->checkGuardCharge();
    } else {
        return false;
    }
}

bool uHuman::isFootWork() const {
    return getActMgrPtr()->getActionNo() <= 2u;
}

bool uHuman::isLimitedHealingCircle(nKeyCommand::stGenericParam& param) {
    u32 actNo = getActMgrPtr()->getActionNo();
    switch (actNo) {
    case 0x2006:
    case 0x2007:
    case 0x2008:
    case 0x200b:
        return false;
    }
    bool result = false;
    result |= isLimitedAction(0x2006);
    result |= isLimitedAction(0x200b);
    return result;
}

bool uHuman::isLimitedAttackCircle(nKeyCommand::stGenericParam& param) {
    if ((getActMgrPtr()->getActionNo() - 4096u) > 2u) {
        for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 = i0_1 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mIsLimited) {
                if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 4096) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool uHuman::isLimitedDefenceCircle(nKeyCommand::stGenericParam& param) {
    if ((getActMgrPtr()->getActionNo() - 4101u) > 2u) {
        for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 = i0_1 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mIsLimited) {
                if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 4101) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool uHuman::isLimitedGuardBit(nKeyCommand::stGenericParam& param) {
    if ((getActMgrPtr()->getActionNo() - 4118u) > 2u) {
        for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 = i0_1 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mIsLimited) {
                if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 4118) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool uHuman::isLimitedSoulFull(nKeyCommand::stGenericParam& param) {
    if ((getActMgrPtr()->getActionNo() - 4123u) > 2u) {
        for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 = i0_1 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mIsLimited) {
                if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 4123) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool uHuman::isLimitedIronCircle(nKeyCommand::stGenericParam& param) {
    if ((getActMgrPtr()->getActionNo() - 4128u) > 2u) {
        for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 = i0_1 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mIsLimited) {
                if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 4128) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool uHuman::isLimitedSaintCircle(nKeyCommand::stGenericParam& param) {
    bool result = false;
    u32 actNo = getActMgrPtr()->getActionNo();
    switch (actNo) {
        case nHuman::ACT_JOB_04_PRE_CLIMEB_SAINT:
        case nHuman::ACT_JOB_04_SAINT_CIRCLE:
        case nHuman::ACT_JOB_04_SAINT_CIRCLE_SHOT_PRE:
        case nHuman::ACT_JOB_04_SAINT_CIRCLE_SHOT:
            return false;
        default:
            break;
    }
    result |= isLimitedAction(nHuman::ACT_JOB_04_SAINT_CIRCLE);
    result |= isLimitedAction(nHuman::ACT_JOB_04_PRE_CLIMEB_SAINT);
    return result;
}

bool uHuman::isLimitedSolaceCircle(nKeyCommand::stGenericParam& param) {
    if ((getActMgrPtr()->getActionNo() - 4143u) > 2u) {
        for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 = i0_1 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mIsLimited) {
                if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 4143) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool uHuman::isLimitedBlastOption(nKeyCommand::stGenericParam& param) {
    if ((getActMgrPtr()->getActionNo() - 4148u) > 2u) {
        for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 = i0_1 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mIsLimited) {
                if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 4148) {
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool uHuman::isCantBoostSpirit(nKeyCommand::stGenericParam& param) {
    DDON_STUB("uHuman::isCantBoostSpirit")
    return {};
}

bool uHuman::isNowBoosting(nKeyCommand::stGenericParam& param) {
    if (isMaster()) {
        if (this->uDDOModel::mIsPlayer) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) {
                return false;
            }
        }
    }
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 10) {
            u32 nowAct = nHumanActUtility::getActionNo(*this);
            if ((nowAct - 8208u) > 1u) {
                if (nowAct != 4124) {
                    if (mpJob10->isBoosting()) {
                        if (mpJob10 != nullptr) {
                            return mpJob10->checkCanEndBoost();
                        } else {
                            return true;
                        }
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool uHuman::isEnableTransUkemiAction(nKeyCommand::stGenericParam& param) {
    bool result = false;
    if (isCancellableAction()) {
        u32 ukemiActNo = 0;
        if (getJob() == nHuman::JOB_ID_01) {
            ukemiActNo = nHuman::ACT_JOB_01_UKEMI;
        } else if (getJob() == nHuman::JOB_ID_07) {
            ukemiActNo = nHuman::ACT_JOB_07_UKEMI;
        } else if (getJob() == nHuman::JOB_ID_10) {
            ukemiActNo = nHuman::ACT_JOB_10_UKEMI;
        }
        if (ukemiActNo != 0) {
            nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(ukemiActNo, getJob());
            nHuman::HM_SKILL_LV skillLv = getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_03);
            if (skillLv != nHuman::HM_SKILL_LV_NONE) {
                u32 actNo = getActMgrPtr()->getActionNo();
                if (actNo == nHuman::ACT_BLOW || actNo == nHuman::ACT_BLOW_UPPER || actNo == nHuman::ACT_BLOW_STRIKE || actNo == nHuman::ACT_BLOW_AIR || actNo == nHuman::ACT_BLOW_UPPER_AIR || actNo == nHuman::ACT_BLOW_STRIKE_AIR || actNo == nHuman::ACT_BLOW_DROP_ON_AIR) {
                    result = true;
                }
            }
        }
    }
    return result;
}

bool uHuman::isJob02Cs11End(nKeyCommand::stGenericParam& param) {
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 2) {
            return mpJob02->mKaenkoromoInfo.mTimer > 0.0f;
        }
    }
    return false;
}

bool uHuman::isDeleteAllCircle(nKeyCommand::stGenericParam& param) {
    if (mpContextPlayerInfo != nullptr) {
        if ((mpContextPlayerInfo->mCurrentJob_pri == 4) && ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpJob04) + 92)) != 0)) {
            return true;
        }
    }
    return false;
}

bool uHuman::checkCanCounter(cHitInfoAfter& HitInfo) {
    return HitInfo.mCommonInfo.mpAttackParam->mGuardAngle != 2;
}

bool uHuman::isBattleModel() {
    return static_cast<bool>(cContextInterface::getCustomWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) & 1);
}

bool uHuman::isBringOM() {
    return (getActMgrPtr()->getActionNo() - 71u) <= 29u;
}

bool uHuman::isInvolveOCDAction() {
    cpOcdCtrl* pOcdCtrl = getOcdCtrlPtr();
    if (pOcdCtrl != nullptr) {
        if (!pOcdCtrl->isOcdActive(4109u)) {
            if (!pOcdCtrl->isOcdActive(4106u)) {
                if (!pOcdCtrl->isOcdActive(4107u)) {
                    if (!pOcdCtrl->isOcdActive(4108u)) {
                        if (!pOcdCtrl->isOcdActive(4099u)) {
                            if (!pOcdCtrl->isOcdActive(4100u)) {
                                return false;
                            }
                        }
                    }
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

void uHuman::enableWpnNullInter(bool Inter) {
    if (Inter) {
        if (mJointTable[150] != 0xFF) {
            if ((&mJoint[mJointTable[150]]) != nullptr) {
                mJoint[mJointTable[150]].mAttr = mJoint[mJointTable[150]].mAttr & 191u;
            }
        }
        const u8* v0_0 = mJointTable;
        const u8* v1_0;
        if (v0_0[151] == 0xFF) {
            v1_0 = v0_0;
        } else {
            if ((&mJoint[v0_0[151]]) == nullptr) {
                v1_0 = v0_0;
            } else {
                mJoint[v0_0[151]].mAttr = mJoint[v0_0[151]].mAttr & 191u;
                v1_0 = mJointTable;
            }
        }
        const u8* v2_0;
        if (v1_0[152] == 0xFF) {
            v2_0 = v1_0;
        } else {
            if ((&mJoint[v1_0[152]]) == nullptr) {
                v2_0 = v1_0;
            } else {
                mJoint[v1_0[152]].mAttr = mJoint[v1_0[152]].mAttr & 191u;
                v2_0 = mJointTable;
            }
        }
        const u8* v3_0;
        if (v2_0[153] == 0xFF) {
            v3_0 = v2_0;
        } else {
            if ((&mJoint[v2_0[153]]) == nullptr) {
                v3_0 = v2_0;
            } else {
                mJoint[v2_0[153]].mAttr = mJoint[v2_0[153]].mAttr & 191u;
                v3_0 = mJointTable;
            }
        }
        if (v3_0[154] != 0xFF) {
            if ((&mJoint[v3_0[154]]) != nullptr) {
                mJoint[v3_0[154]].mAttr = mJoint[v3_0[154]].mAttr & 191u;
                return;
            }
        }
    } else {
        if (mJointTable[150] != 0xFF) {
            if ((&mJoint[mJointTable[150]]) != nullptr) {
                mJoint[mJointTable[150]].mAttr = mJoint[mJointTable[150]].mAttr | 64u;
            }
        }
        const u8* v4_0 = mJointTable;
        const u8* v5_0;
        if (v4_0[151] == 0xFF) {
            v5_0 = v4_0;
        } else {
            if ((&mJoint[v4_0[151]]) == nullptr) {
                v5_0 = v4_0;
            } else {
                mJoint[v4_0[151]].mAttr = mJoint[v4_0[151]].mAttr | 64u;
                v5_0 = mJointTable;
            }
        }
        const u8* v6_0;
        if (v5_0[152] == 0xFF) {
            v6_0 = v5_0;
        } else {
            if ((&mJoint[v5_0[152]]) == nullptr) {
                v6_0 = v5_0;
            } else {
                mJoint[v5_0[152]].mAttr = mJoint[v5_0[152]].mAttr | 64u;
                v6_0 = mJointTable;
            }
        }
        const u8* v7_0;
        if (v6_0[153] == 0xFF) {
            v7_0 = v6_0;
        } else {
            if ((&mJoint[v6_0[153]]) == nullptr) {
                v7_0 = v6_0;
            } else {
                mJoint[v6_0[153]].mAttr = mJoint[v6_0[153]].mAttr | 64u;
                v7_0 = mJointTable;
            }
        }
        if (v7_0[154] != 0xFF) {
            if ((&mJoint[v7_0[154]]) != nullptr) {
                mJoint[v7_0[154]].mAttr = mJoint[v7_0[154]].mAttr | 64u;
            }
        }
    }
}

void uHuman::callbackPreSetMotion(u32 src, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    u32 t0 = getMotionNo(src);
    rMotionParam* pMotParam = mpMotionParam[(t0 >> 8) & 15u];
    if (pMotParam == nullptr) {
        return;
    }
    cMotionParam* pData = pMotParam->getData(static_cast<unsigned char>(t0));
    if (pData == nullptr) {
        return;
    }
    if ((pData->mIKFlag & 8u) != 0) {
        enableWpnNullInter(false);
    } else {
        enableWpnNullInter(true);
    }
}

__attribute__((weak)) void uHuman::callbackfindwall(sCollision::TriangleInfo& info) {
    DDON_STUB("uHuman::callbackfindwall")
    /* stub */
}

void uHuman::callbackfindcliff(sCollision::TriangleInfo& info) {
    if (!mIsCliffCheckAct) {
        return;
    }
    if ((mObjStatusOld & 1ul) == 0) {
        return;
    }
    if (((0.0f + ((getDeltaTime() * mMoveVelocity.x) * (getDeltaTime() * mMoveVelocity.x))) + ((getDeltaTime() * mMoveVelocity.z) * (getDeltaTime() * mMoveVelocity.z))) >= 1.0f) {
        if (getActMgrPtr()->getActionNo() != 181) {
            getActionRequestPtr()->mRequestActionReq = 181;
        }
    }
}

__attribute__((weak)) bool uHuman::transWallClimb() {
    DDON_STUB("uHuman::transWallClimb")
    return {};
}

__attribute__((weak)) bool uHuman::transWallClimbSub(const sCollision::TriangleInfo& info, f32 height) {
    DDON_STUB("uHuman::transWallClimbSub")
    return {};
}

bool uHuman::transDashJumpCliff() {
    u32 actNo = getActMgrPtr()->getActionNo();
    if (actNo != 7) {
        if (actNo == 18) {
            if (isMaster()) {
                if (getInputPtr()->mMoveInfo.type != 0) {
                    getActionRequestPtr()->mRequestActionReq = 19;
                    return true;
                }
            }
        }
    } else {
        if (isMaster()) {
            if (getInputPtr()->mMoveInfo.type != 0) {
                getActionRequestPtr()->mRequestActionReq = 19;
                return true;
            }
        }
    }
    return false;
}

void uHuman::correctFallPreventionPos(const MtVector3& pos) {
    setPos(pos);
    mWmat.m[3] = MtVector4(pos, 1.0f);
}

void uHuman::callbackReqOcdEndAction(u32 actNo, nAction::ACT_PRIO priority) {
    if (mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mGuardComponent.mpActionRequest == nullptr) {
        return;
    }
    if (isDead()) {
        return;
    }
    if (getActMgrPtr()->getActionNo() == 183) {
        return;
    }
    if (!getActMgrPtr()->checkPriority(priority, static_cast<cHitInfoAfter*>(nullptr), false)) {
        return;
    }
    getActionRequestPtr()->mRequestActionReq = actNo;
}

void uHuman::requestClimbEnd() {
    if (!isMaster()) {
        return;
    }
    getActionRequestPtr()->mRequestActionReq = 40;
}

void uHuman::requestVanishEffect(bool isOldPos) {
    rEffectProvider* pEpv = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
    sEffectExt::EfcParam param;
    if (isOldPos) {
        param.setPos(mWarpBeforePos);
    } else {
        const uModel::Joint* pJnt = mJointTable[0] != 255 ? &mJoint[mJointTable[0]] : nullptr;
        MtVector3 pos;
        if (pJnt != nullptr) {
            pos = MtVector3(pJnt->mWmat.m[3]);
        } else {
            pos = mPos;
        }
        param.setPos(pos);
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 10, param, this);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpMotionSe->getRequest(0u), 252u, this, mPos);
}

void uHuman::moveLandActJudge() {
    if (!mIsLandActJudge) {
        return;
    }
    if (isMaster()) {
        if (getInputPtr() != nullptr && getInputPtr()->isActive() && getActionRequestPtr() != nullptr) {
            if (getInputPtr()->mMoveInfo.type != 0) {
                MtVector3 vecZ = getWorldMatrix(-1).m[2].normalizeFast();
                f32 naiseki = vecZ.innerProduct(getInputPtr()->mMoveInfo.dir);
                if (naiseki > 0.0f) {
                    getActionRequestPtr()->setLandAction(nHuman::ACT_LAND);
                } else {
                    getActionRequestPtr()->setLandAction(nHuman::ACT_VERTICAL_LAND);
                }
            } else {
                getActionRequestPtr()->setLandAction(nHuman::ACT_VERTICAL_LAND);
            }
        }
    } else {
        if (mMoveVelocity.lengthSq() >= 2500.0f) {
            getActionRequestPtr()->setLandAction(nHuman::ACT_LAND);
        } else {
            getActionRequestPtr()->setLandAction(nHuman::ACT_VERTICAL_LAND);
        }
    }
}

__attribute__((weak)) bool uHuman::checkScrSafePos(const MtVector3& checkPos, const MtVector3& old, bool isCapsule) {
    DDON_STUB("uHuman::checkScrSafePos")
    return {};
}

u16 uHuman::getMainWepElementType() {
    cContextInterface& context = mContextInterface;
    cEquipData& equipData = context.getContextEquip();
    return static_cast<u16>(equipData.getMainWepElement());
}

void uHuman::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    // Approximate from the ELF
    this->uDDOModel::checkReplaceInfo(HitInfo);
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->checkReplaceInfo(HitInfo);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->checkReplaceInfo(HitInfo);
                }
            }
        }
    }
}

__attribute__((weak)) void uHuman::addHealHate(f32 add) {
    DDON_STUB("uHuman::addHealHate")
    /* stub */
}

__attribute__((weak)) u32 uHuman::getCustomSkillIdFromBowSkillType(u32 skillType, sPadExt::PAD_BTN_TYPE* pBtn) {
    DDON_STUB("uHuman::getCustomSkillIdFromBowSkillType")
    return {};
}

void uHuman::checkOcdTouchTypeFromRecoverDC() {
    cpOcdCtrl* pOcdCtrl = getOcdCtrlPtr();
    if (pOcdCtrl == nullptr) {
        return;
    }
    if (pOcdCtrl->isOcdActive(4109u)) {
        mTouchType = nDDOModel::TOUCH_OCD_RESCUE_FREEZE;
    } else {
        if (pOcdCtrl->isOcdActive(4108u)) {
            mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
        } else {
            if (pOcdCtrl->isOcdActive(4099u)) {
                mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SLEEP;
            } else {
                if (pOcdCtrl->isOcdActive(4100u)) {
                    mTouchType = nDDOModel::TOUCH_OCD_RESCUE_STUN;
                }
            }
        }
    }
}

void uHuman::startHomingAutoRun(uDDOModel* pTarget) {
    mAutoRunInfo.mIsActive = true;
    mAutoRunInfo.mIsTranseRequest = false;
    mAutoRunInfo.mIsRequesetTimer = 0.0f;
    mAutoRunInfo.mRunType = uHuman::cAutoRunInfo::eRunTypeHoming;
    mAutoRunInfo.mpTarget = pTarget;
    if ((mObjStatus & 1ul) == 0) {
        return;
    }
    if (!nHumanActUtility::cheakSequence(*this, 0u, 1u, MOT_BASE)) {
        return;
    }
    getActionRequestPtr()->mRequestActionReq = 6;
}

void uHuman::requestStraightAutoRun() {
    bool autorunRequest = true;
        if (sTalkManager::getInstance()->isTalkNow()) {
            autorunRequest = false;
        }
        if (static_cast<sPadExt*>(sPad::getInstance())->isAutoRunButtonHold()) {
            autorunRequest = false;
        }
        if (mAutoRunInfo.mIsActive) {
            autorunRequest = false;
        }
        if (isEventBusy()) {
            autorunRequest = false;
        }
        if (mpTouchTarget != nullptr) {
            autorunRequest = false;
        }
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            autorunRequest = false;
        }
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FAINT)
            || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SLEEP)
            || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SPREAD)
            || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_ELECTRIC)
            || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FREEZE)
            || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_STONE)
            || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_GOLD)) {
            autorunRequest = false;
        }
        u32 nowAct = getActMgrPtr()->getActionNo();
        switch (nowAct) {
            case nHuman::ACT_WALK:
            case nHuman::ACT_RUN:
                break;
            default:
                if (!isFootWork()) {
                    autorunRequest = false;
                }
                break;
        }
        if (autorunRequest) {
            mAutoRunInfo.mRunType = cAutoRunInfo::eRunTypeStraight;
            mAutoRunInfo.mpTarget = nullptr;
            mAutoRunInfo.mIsTranseRequest = true;
            mAutoRunInfo.mIsRequesetTimer = 60.0f;
        } else {
            mAutoRunInfo.clear();
        }
}

bool uHuman::isCanHomingAutoRun() {
    bool isCanAutorun = true;
    if (mpKeyCommand != nullptr) {
        isCanAutorun = mpKeyCommand->isActiveCheckCommand();
    }
    if (isTouchActStop()) {
        isCanAutorun = false;
    }
    if (sFlag::getInstance()->chkFlag_SystemFix(11)) {
        isCanAutorun = false;
    }
    if (isEventBusy()) {
        isCanAutorun = false;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
        isCanAutorun = false;
    }
    if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FAINT)
        || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SLEEP)
        || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SPREAD)
        || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_ELECTRIC)
        || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FREEZE)
        || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_STONE)
        || getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_GOLD)) {
        isCanAutorun = false;
    }
    u32 nowAct = getActMgrPtr()->getActionNo();
    switch (nowAct) {
        case nHuman::ACT_WALK:
        case nHuman::ACT_RUN:
        case nHuman::ACT_AUTO_RUN_HOMING:
            break;
        default:
            if (!isFootWork()) {
                isCanAutorun = false;
            }
            break;
    }
    return isCanAutorun;
}

void uHuman::cancelAutoRun() {
    mAutoRunInfo.mIsActive = false;
    mAutoRunInfo.mIsTranseRequest = false;
    mAutoRunInfo.mIsRequesetTimer = 0.0f;
    mAutoRunInfo.mpTarget = nullptr;
}

void uHuman::LimitAutoRun() {
    unsigned int i0_1 = 0;
    unsigned int i1_1;
    for (;;) {
        if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 5) {
            break;
        } else {
            if ((i0_1 + 1u) <= 15u) {
                i0_1 += 1u;
            } else {
                i1_1 = 0;
                for (;;) {
                    if (mLimitActCtrl.mLimitActList.elems[i1_1].mIsLimited) {
                        if ((i1_1 + 1u) <= 15u) {
                            i1_1 = i1_1 + 1u;
                        } else {
                            goto loop_c882e0_end;
                        }
                    } else {
                        mLimitActCtrl.mLimitActList.elems[i1_1].mActID = 5;
                        mLimitActCtrl.mLimitActList.elems[i1_1].mIsLimited = true;
                        goto loop_c882e0_end;
                    }
                }
                break;
            }
        }
    }
    loop_c882e0_end:;
    for (unsigned int i3_1 = 0; i3_1 <= 15u; i3_1 += 1u) {
        if (mLimitActCtrl.mLimitActList.elems[i3_1].mActID == 6) {
            return;
        }
    }
    for (unsigned int i5_1 = 0; i5_1 <= 15u; i5_1 = i5_1 + 1u) {
        if (!mLimitActCtrl.mLimitActList.elems[i5_1].mIsLimited) {
            mLimitActCtrl.mLimitActList.elems[i5_1].mActID = 6;
            mLimitActCtrl.mLimitActList.elems[i5_1].mIsLimited = true;
            return;
        }
    }
}

void uHuman::unLimitAutoRun() {
    for (unsigned int i0_0 = 0; i0_0 != 16; i0_0 = i0_0 + 1u) {
        if (mLimitActCtrl.mLimitActList.elems[i0_0].mActID == 5) {
            mLimitActCtrl.mLimitActList.elems[i0_0].mIsLimited = false;
            mLimitActCtrl.mLimitActList.elems[i0_0].mActID = -1;
        }
    }
    for (unsigned int i3_0 = 0; i3_0 != 16; i3_0 = i3_0 + 1u) {
        if (mLimitActCtrl.mLimitActList.elems[i3_0].mActID == 6) {
            mLimitActCtrl.mLimitActList.elems[i3_0].mIsLimited = false;
            mLimitActCtrl.mLimitActList.elems[i3_0].mActID = -1;
        }
    }
}

void uHuman::setupStraightAutoRun() {
    mAutoRunInfo.mIsActive = true;
    mAutoRunInfo.mRunType = uHuman::cAutoRunInfo::eRunTypeStraight;
    mAutoRunInfo.mpTarget = nullptr;
}

void uHuman::setupIKEffectorSimple(nIKCtrl::IK_TYPE ikType) {
    // Approximate from the ELF
    if (!mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mIsActive) {
        return;
    }
    cpIKCtrl* t0 = mpIKCtrl;
    if (t0->mIKHandle[ikType].getCnsIKBlend() == 0.0f) {
        switch (ikType) {
            case nIKCtrl::R_ARM:
            {
                f32 t1 = mMotion[0].getKeyFrameF32(4u);
                if (t1 > 0.0f) {
                    t0->mIKHandle[ikType].setCnsIKBlend(t1, 0.2f);
                    t0->mIKHandle[ikType].setIKActive(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mIsActive);
                    t0->mIKHandle[ikType].setEffector(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mEffector);
                    t0->mIKHandle[ikType].setBehavior(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mBehavior);
                    t0->mIKHandle[ikType].setIKTarget(static_cast<uModel*>(nullptr), 255u, 9001u);
                }
                break;
            }
            case nIKCtrl::L_ARM:
            {
                f32 t1 = mMotion[0].getKeyFrameF32(5u);
                if (t1 > 0.0f) {
                    t0->mIKHandle[ikType].setCnsIKBlend(t1, 0.2f);
                    t0->mIKHandle[ikType].setIKActive(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mIsActive);
                    t0->mIKHandle[ikType].setEffector(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mEffector);
                    t0->mIKHandle[ikType].setBehavior(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mBehavior);
                    t0->mIKHandle[ikType].setIKTarget(static_cast<uModel*>(nullptr), 255u, 9001u);
                }
                break;
            }
            case nIKCtrl::R_LEG:
            {
                f32 t1 = mMotion[0].getKeyFrameF32(6u);
                if (t1 > 0.0f) {
                    t0->mIKHandle[ikType].setCnsIKBlend(t1, 0.2f);
                    t0->mIKHandle[ikType].setIKActive(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mIsActive);
                    t0->mIKHandle[ikType].setEffector(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mEffector);
                    t0->mIKHandle[ikType].setBehavior(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mBehavior);
                    t0->mIKHandle[ikType].setIKTarget(static_cast<uModel*>(nullptr), 255u, 9001u);
                }
                break;
            }
            case nIKCtrl::L_LEG:
            {
                f32 t1 = mMotion[0].getKeyFrameF32(7u);
                if (t1 > 0.0f) {
                    t0->mIKHandle[ikType].setCnsIKBlend(t1, 0.2f);
                    t0->mIKHandle[ikType].setIKActive(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mIsActive);
                    t0->mIKHandle[ikType].setEffector(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mEffector);
                    t0->mIKHandle[ikType].setBehavior(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mBehavior);
                    t0->mIKHandle[ikType].setIKTarget(static_cast<uModel*>(nullptr), 255u, 9001u);
                }
                break;
            }
            default:
            {
                t0->mIKHandle[ikType].setCnsIKBlend(1.0f, 0.2f);
                if (1.0f > 0.0f) {
                    t0->mIKHandle[ikType].setIKActive(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mIsActive);
                    t0->mIKHandle[ikType].setEffector(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mEffector);
                    t0->mIKHandle[ikType].setBehavior(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mBehavior);
                    t0->mIKHandle[ikType].setIKTarget(static_cast<uModel*>(nullptr), 255u, 9001u);
                }
                break;
            }
        }
    } else {
        t0->mIKHandle[ikType].setIKActive(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mIsActive);
        t0->mIKHandle[ikType].setEffector(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mEffector);
        t0->mIKHandle[ikType].setBehavior(mReqIKInfo.elems[(static_cast<unsigned int>(ikType) <= 4) ? ikType : nIKCtrl::R_ARM].mBehavior);
        t0->mIKHandle[ikType].setIKTarget(static_cast<uModel*>(nullptr), 255u, 9001u);
    }
}

void uHuman::deleteAllCircle() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    if ((getActMgrPtr()->getActionNo() - 8213u) > 2u) {
        mpJob04->clearAllCircle();
    }
}

void uHuman::deleteHealingCircle() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteHealingCircle();
}

void uHuman::deleteAttackCircle() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteAttackCircle();
}

void uHuman::deleteDefenceCircle() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteDefenceCircle();
}

void uHuman::deleteGuardBit() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteGuardBit();
}

void uHuman::deleteSoulFull() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteSoulFull();
}

void uHuman::deleteIronCircle() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteIronField();
}

void uHuman::deleteSaintCircle() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteSaintCircle();
}

void uHuman::deleteSolaceCircle() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteSolaceCircle();
}

void uHuman::deleteBlastOption() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpJob04->deleteBlastOption();
}

void uHuman::dispNoSpirit() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 10) {
        return;
    }
    mpJob10->reqDispNoSpirit();
}

void uHuman::endReqJobSpecial() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 10) {
        return;
    }
    mpJob10->rgeEndBoostMode();
}

void uHuman::deleteJob02cs11() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 2) {
        return;
    }
    mpJob02->clearKaenKoromo();
}

void uHuman::startBlowUKEMIAcsept() {
    if (isDead()) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(4100u)) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(4106u)) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(4107u)) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(4108u)) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(4110u)) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(4111u)) {
        return;
    }
    mUkemiInfo.mIsActive = true;
    mUkemiInfo.mTimer = 30.0f;
    mIsActivedUkemi = true;
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpContextPlayerInfo->mCurrentJob_pri != 10) {
        if (mpContextPlayerInfo->mCurrentJob_pri != 7) {
            if (mpContextPlayerInfo->mCurrentJob_pri == 1) {
                getActionRequestPtr()->mLandAction = 8220;
            }
        } else {
            getActionRequestPtr()->mLandAction = 8220;
        }
    } else {
        getActionRequestPtr()->mLandAction = 8218;
    }
}

void uHuman::checkTransEngetsuGiri() {
    if ((mObjStatus & 0x1000001ul) != 0x1000001) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(4103u)) {
        return;
    }
    cpOcdCtrl* pOcdCtrl = getOcdCtrlPtr();
    if (pOcdCtrl != nullptr) {
        if (!pOcdCtrl->isOcdActive(4108u)) {
            if (!pOcdCtrl->isOcdActive(4100u)) {
                if (!pOcdCtrl->isOcdActive(4106u)) {
                    if (!pOcdCtrl->isOcdActive(4107u)) {
                        if (!pOcdCtrl->isOcdActive(4110u)) {
                            if (!pOcdCtrl->isOcdActive(4111u)) {
                                getActionRequestPtr()->mRequestActionReq = 4111;
                            }
                        }
                    }
                }
            }
        }
    } else {
        getActionRequestPtr()->mRequestActionReq = 4111;
    }
}

inline void uHuman::checkOnDefaultTouchType() {
    if ((this->uDDOModel::mUnitId & 72u) == 0) {
        return;
    }
    if ((sSoundManager::mpInstance)->sSoundManager::getBattleState() != sBattleState::SYS_STATE_NORMAL) {
        if (mTouchType == nDDOModel::TOUCH_PLAYER_DEFAULT) {
            mTouchType = nDDOModel::TOUCH_NONE;
        }
    } else {
        if (mTouchType == nDDOModel::TOUCH_NONE) {
            mTouchType = nDDOModel::TOUCH_PLAYER_DEFAULT;
        }
    }
    if (mIsTouchTypeNone) {
        mTouchType = nDDOModel::TOUCH_NONE;
    }
    if (!(sQuestManagerExt::mpInstance)->sQuestManagerExt::isContentsPlayNowEndFlow()) {
        return;
    }
    if (mTouchType != nDDOModel::TOUCH_PLAYER_DEFAULT) {
        return;
    }
    mTouchType = nDDOModel::TOUCH_NONE;
}

void uHuman::setDrawingSword(bool flg) {
    mIsActDrawingSword = flg;
    if (flg) {
        cContextInterface::addCustomWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(1));
    } else {
        cContextInterface::subCustomWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(1));
    }
}

void uHuman::backupCommandTblList() {
    if (mpKeyCommand == nullptr) {
        return;
    }
    mCommandTblList.elems[0] = mpKeyCommand->mpCommandTbl[0];
    mCommandTblList.elems[1] = mpKeyCommand->mpCommandTbl[1];
    mCommandTblList.elems[2] = mpKeyCommand->mpCommandTbl[2];
    mCommandTblList.elems[3] = mpKeyCommand->mpCommandTbl[3];
}

void uHuman::recoverCommandTblList() {
    if (mpKeyCommand == nullptr) {
        return;
    }
    mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
    mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
    mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
    mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
}

void uHuman::actLimitItemMode(bool isLimit) {
    if (isLimit) {
        unsigned int i0_1 = 0;
        unsigned int i1_1;
        for (;;) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == 33) {
                break;
            } else {
                if ((i0_1 + 1u) <= 15u) {
                    i0_1 += 1u;
                } else {
                    i1_1 = 0;
                    for (;;) {
                        if (mLimitActCtrl.mLimitActList.elems[i1_1].mIsLimited) {
                            if ((i1_1 + 1u) <= 15u) {
                                i1_1 = i1_1 + 1u;
                            } else {
                                goto loop_c92b40_end;
                            }
                        } else {
                            mLimitActCtrl.mLimitActList.elems[i1_1].mActID = 33;
                            mLimitActCtrl.mLimitActList.elems[i1_1].mIsLimited = true;
                            goto loop_c92b40_end;
                        }
                    }
                    break;
                }
            }
        }
        loop_c92b40_end:;
    } else {
        for (unsigned int i2_0 = 0; i2_0 != 16; i2_0 = i2_0 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i2_0].mActID == 33) {
                mLimitActCtrl.mLimitActList.elems[i2_0].mIsLimited = false;
                mLimitActCtrl.mLimitActList.elems[i2_0].mActID = -1;
            }
        }
    }
    if (isLimit) {
        unsigned int i6_1 = 0;
        unsigned int i7_1;
        for (;;) {
            if (mLimitActCtrl.mLimitActList.elems[i6_1].mActID == 32) {
                break;
            } else {
                if ((i6_1 + 1u) <= 15u) {
                    i6_1 += 1u;
                } else {
                    i7_1 = 0;
                    for (;;) {
                        if (mLimitActCtrl.mLimitActList.elems[i7_1].mIsLimited) {
                            if ((i7_1 + 1u) <= 15u) {
                                i7_1 = i7_1 + 1u;
                            } else {
                                goto loop_c92bd0_end;
                            }
                        } else {
                            mLimitActCtrl.mLimitActList.elems[i7_1].mActID = 32;
                            mLimitActCtrl.mLimitActList.elems[i7_1].mIsLimited = true;
                            goto loop_c92bd0_end;
                        }
                    }
                    break;
                }
            }
        }
        loop_c92bd0_end:;
    } else {
        for (unsigned int i8_0 = 0; i8_0 != 16; i8_0 = i8_0 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i8_0].mActID == 32) {
                mLimitActCtrl.mLimitActList.elems[i8_0].mIsLimited = false;
                mLimitActCtrl.mLimitActList.elems[i8_0].mActID = -1;
            }
        }
    }
    if (isLimit) {
        unsigned int i12_1 = 0;
        unsigned int i13_1;
        for (;;) {
            if (mLimitActCtrl.mLimitActList.elems[i12_1].mActID == 3) {
                break;
            } else {
                if ((i12_1 + 1u) <= 15u) {
                    i12_1 += 1u;
                } else {
                    i13_1 = 0;
                    for (;;) {
                        if (mLimitActCtrl.mLimitActList.elems[i13_1].mIsLimited) {
                            if ((i13_1 + 1u) <= 15u) {
                                i13_1 = i13_1 + 1u;
                            } else {
                                goto loop_c92c60_end;
                            }
                        } else {
                            mLimitActCtrl.mLimitActList.elems[i13_1].mActID = 3;
                            mLimitActCtrl.mLimitActList.elems[i13_1].mIsLimited = true;
                            goto loop_c92c60_end;
                        }
                    }
                    break;
                }
            }
        }
        loop_c92c60_end:;
    } else {
        for (unsigned int i14_0 = 0; i14_0 != 16; i14_0 = i14_0 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i14_0].mActID == 3) {
                mLimitActCtrl.mLimitActList.elems[i14_0].mIsLimited = false;
                mLimitActCtrl.mLimitActList.elems[i14_0].mActID = -1;
            }
        }
    }
    if (isLimit) {
        unsigned int i18_1 = 0;
        unsigned int i19_1;
        for (;;) {
            if (mLimitActCtrl.mLimitActList.elems[i18_1].mActID == 4) {
                break;
            } else {
                if ((i18_1 + 1u) <= 15u) {
                    i18_1 += 1u;
                } else {
                    i19_1 = 0;
                    for (;;) {
                        if (mLimitActCtrl.mLimitActList.elems[i19_1].mIsLimited) {
                            if ((i19_1 + 1u) <= 15u) {
                                i19_1 = i19_1 + 1u;
                            } else {
                                goto loop_c92cf0_end;
                            }
                        } else {
                            mLimitActCtrl.mLimitActList.elems[i19_1].mActID = 4;
                            mLimitActCtrl.mLimitActList.elems[i19_1].mIsLimited = true;
                            goto loop_c92cf0_end;
                        }
                    }
                    break;
                }
            }
        }
        loop_c92cf0_end:;
    } else {
        for (unsigned int i20_0 = 0; i20_0 != 16; i20_0 = i20_0 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i20_0].mActID == 4) {
                mLimitActCtrl.mLimitActList.elems[i20_0].mIsLimited = false;
                mLimitActCtrl.mLimitActList.elems[i20_0].mActID = -1;
            }
        }
    }
    if (isLimit) {
        unsigned int i24_1 = 0;
        unsigned int i25_1;
        for (;;) {
            if (mLimitActCtrl.mLimitActList.elems[i24_1].mActID == 7) {
                break;
            } else {
                if ((i24_1 + 1u) <= 15u) {
                    i24_1 += 1u;
                } else {
                    i25_1 = 0;
                    for (;;) {
                        if (mLimitActCtrl.mLimitActList.elems[i25_1].mIsLimited) {
                            if ((i25_1 + 1u) <= 15u) {
                                i25_1 = i25_1 + 1u;
                            } else {
                                goto loop_c92d80_end;
                            }
                        } else {
                            mLimitActCtrl.mLimitActList.elems[i25_1].mActID = 7;
                            mLimitActCtrl.mLimitActList.elems[i25_1].mIsLimited = true;
                            goto loop_c92d80_end;
                        }
                    }
                    break;
                }
            }
        }
        loop_c92d80_end:;
    } else {
        for (unsigned int i26_0 = 0; i26_0 != 16; i26_0 = i26_0 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i26_0].mActID == 7) {
                mLimitActCtrl.mLimitActList.elems[i26_0].mIsLimited = false;
                mLimitActCtrl.mLimitActList.elems[i26_0].mActID = -1;
            }
        }
    }
    if (isLimit) {
        unsigned int i30_1 = 0;
        unsigned int i31_1;
        for (;;) {
            if (mLimitActCtrl.mLimitActList.elems[i30_1].mActID == 11) {
                break;
            } else {
                if ((i30_1 + 1u) <= 15u) {
                    i30_1 += 1u;
                } else {
                    i31_1 = 0;
                    for (;;) {
                        if (mLimitActCtrl.mLimitActList.elems[i31_1].mIsLimited) {
                            if ((i31_1 + 1u) <= 15u) {
                                i31_1 = i31_1 + 1u;
                            } else {
                                goto loop_c92e10_end;
                            }
                        } else {
                            mLimitActCtrl.mLimitActList.elems[i31_1].mActID = 11;
                            mLimitActCtrl.mLimitActList.elems[i31_1].mIsLimited = true;
                            goto loop_c92e10_end;
                        }
                    }
                    break;
                }
            }
        }
        loop_c92e10_end:;
    } else {
        for (unsigned int i32_0 = 0; i32_0 != 16; i32_0 = i32_0 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i32_0].mActID == 11) {
                mLimitActCtrl.mLimitActList.elems[i32_0].mIsLimited = false;
                mLimitActCtrl.mLimitActList.elems[i32_0].mActID = -1;
            }
        }
    }
    if (isLimit) {
        for (unsigned int i36_1 = 0; i36_1 <= 15u; i36_1 += 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i36_1].mActID == 12) {
                return;
            }
        }
        for (unsigned int i38_1 = 0; i38_1 <= 15u; i38_1 = i38_1 + 1u) {
            if (!mLimitActCtrl.mLimitActList.elems[i38_1].mIsLimited) {
                mLimitActCtrl.mLimitActList.elems[i38_1].mActID = 12;
                mLimitActCtrl.mLimitActList.elems[i38_1].mIsLimited = true;
                return;
            }
        }
    } else {
        for (unsigned int i40_0 = 0; i40_0 != 16; i40_0 = i40_0 + 1u) {
            if (mLimitActCtrl.mLimitActList.elems[i40_0].mActID == 12) {
                mLimitActCtrl.mLimitActList.elems[i40_0].mIsLimited = false;
                mLimitActCtrl.mLimitActList.elems[i40_0].mActID = -1;
            }
        }
    }
}

bool uHuman::cheakNearGround() {
    if (!isObjStatus(2u)) {
        return false;
    }
    MtVector3 checkVec = getWorldPos();
    const MtRayY ray(checkVec, -1.0f);
    sCollision::TriangleInfo info;
    sCollision::Param param(0x7fffffffu, 0x3fffffffu, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true);
    param.setCollisionTarget(1u, 0x20070101u, 1u, true);
    if (sCollision::getInstance()->findIntersection(ray, info, param) != 0u) {
        if (mMoveVelocity.y < 0.0f) {
            if (MtMath::absf(info.hit_pos.y - mWmat.m[3].y) < 145.0f) {
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) void uHuman::searchCorepoint(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::searchCorepoint")
    /* stub */
}

__attribute__((weak)) bool uHuman::isCorepoint(cHitInfo* pHitInfo, nRegionStatus::CORE_POINT_TYPE coreType) {
    DDON_STUB("uHuman::isCorepoint")
    return {};
}

void uHuman::setBowUpperDir(const MtVector3& dir) {
    mCnsBowUpper.mDir = dir;
}

void uHuman::checkCancellableAction() {
    // Approximate from the ELF
    u32 nowAct = getActMgrPtr()->getActionNo();
    if ((nowAct - 27u) <= 3u) {
        bool t0 = isInvolveOCDAction();
        s32 state = getStateActionPtr()->getStateNo();
        if (!t0) {
        }
        if (!((state == 263) || (state == 265))) {
        }
        mIsCancellableAction = false;
    } else {
        if (nowAct == 182) {
            bool t0 = isInvolveOCDAction();
            s32 state = getStateActionPtr()->getStateNo();
            if (!t0) {
            }
            if (!((state == 263) || (state == 265))) {
            }
            mIsCancellableAction = false;
        } else {
            bool t0 = isInvolveOCDAction();
            s32 state = getStateActionPtr()->getStateNo();
            if (!t0) {
                if (!((state == 263) || (state == 265))) {
                    mIsCancellableAction = true;
                } else {
                    mIsCancellableAction = false;
                }
            } else {
                if (!((state == 263) || (state == 265))) {
                }
                mIsCancellableAction = false;
            }
        }
    }
}

bool uHuman::isCanCustomCancelAction() {
    if (isCancellableAction()) {
        if ((getContextPlayerInfo() != nullptr) && (0.0f >= getContextPlayerInfo()->mBaseInfo.mStamina_pri)) {
            return false;
        }
        if (mpAltitudeFallCtrl->mIsAltitudeFall) {
            return false;
        } else {
            if ((getStateLivePtr() != nullptr) && (getStateLivePtr()->getStateNo() != 512)) {
                return false;
            }
            if (getActMgrPtr() != nullptr) {
                if (getActMgrPtr()->getActionNo() == 391) {
                    return false;
                }
            }
            return true;
        }
    } else {
        return false;
    }
}

bool uHuman::isCanUseSCM() {
    u32 nowAct = 0;
    if (!this->checkEnableMenuUIAct()) {
        return true;
    }
    if (this->getActMgrPtr() != nullptr) {
        nowAct = this->getActMgrPtr()->getActionNo();
    }
    if (((this->getJob() == nHuman::JOB_ID_06) & (nowAct == 0x1037)) == true) {
        if (sInputManager::getInstance()->getInputMode() == sKeyboard::TYPE_DEFAULT) {
            return false;
        }
    }
    return true;
}

__attribute__((weak)) void uHuman::setJobChange(const nHuman::JOB_ENUM job, bool isCsSet) {
    DDON_STUB("uHuman::setJobChange")
    /* stub */
}

nHuman::HUMAN_JOB_ROLE uHuman::getJobRole() {
    if (mpContextPlayerInfo != nullptr) {
        switch (static_cast<unsigned int>(mpContextPlayerInfo->mCurrentJob_pri - 1)) {
            case 0:
            {
                return nHuman::JOB_ROLE_ATTACKER;
            }
            case 3:
            {
                return nHuman::JOB_ROLE_HEALER;
            }
            case 4:
            {
                return nHuman::JOB_ROLE_TANKER;
            }
            case 7:
            {
                return nHuman::JOB_ROLE_HEALER;
            }
            case 8:
            {
                return nHuman::JOB_ROLE_TANKER;
            }
            case 9:
            {
                return nHuman::JOB_ROLE_HEALER;
            }
            default:
            {
                return nHuman::JOB_ROLE_ATTACKER;
            }
        }
    } else {
        return nHuman::JOB_ROLE_ATTACKER;
    }
}

void uHuman::createEquipUnit() {
    uControl* pCtrl = getCtrl();
    if (pCtrl != nullptr) {
        cContextInstance* t0 = pCtrl->getContextInst();
        if (t0 != nullptr) {
            createWeaponUnit(static_cast<const cContextInstHm*>(t0));
            createArmorUnit(static_cast<const cContextInstHm*>(t0));
        }
        if (mpBakeJoint != nullptr) {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEvent()) {
                mpBakeJoint->requestBake(10u, 2);
            } else {
                mpBakeJoint->requestBake(7u, 2);
            }
        }
    } else {
        if (mpBakeJoint != nullptr) {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEvent()) {
                mpBakeJoint->requestBake(10u, 2);
            } else {
                mpBakeJoint->requestBake(7u, 2);
            }
        }
    }
}

void uHuman::createArmorUnit() {
    if (getCtrl() == nullptr) {
        return;
    }
    if (getCtrl()->getContextInst() == nullptr) {
        return;
    }
    createArmorUnit(static_cast<const cContextInstHm*>(getCtrl()->getContextInst()));
}

void uHuman::createGunUnit() {
    if (getCtrl() == nullptr) {
        return;
    }
    if (getCtrl()->getContextInst() == nullptr) {
        return;
    }
    createGunUnit(static_cast<const cContextInstHm*>(getCtrl()->getContextInst()));
}

void uHuman::createWeaponUnit(const cContextInstHm* pContext) {
    for (u32 i = 1; i < 16; i++) {
        s8 colorPatern;
        const cEquipData equipData = cContextInterface::getContextEquipConst(pContext);
        const cItemParam* pItemParam = equipData.getEquipParam(static_cast<u8>(i), nCharacterData::EQUIP_TYPE_VISUAL, true);
        u16 itemNo = pItemParam->getItemNo();
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemNo);
        if (pParam != nullptr && pParam->isWeapon()) {
            nWeapon::WEAPON_CATEGORY wepCategory = static_cast<nWeapon::WEAPON_CATEGORY>(pParam->getWepCategory());
            if (pItemParam->getColorNo() >= 3) {
                colorPatern = pItemParam->getColorNo() + 7;
            } else {
                colorPatern = pParam->getMaterialColNo();
            }
            if (i <= 2) {
                cPlayerLoadManager::createWeaponEx(this, i, wepCategory, cPlayerLoadManager::getWeaponArcTagEx(itemNo, cContextInterface::getSex(pContext)), pParam->getModelParts(), colorPatern);
            }
        }
    }
}

void uHuman::createArmorUnit(const cContextInstHm* pContext) {
    for (u32 i = 1; i < nCharacterData::EQUIP_SLOT_TYPE_NUM; i++) {
        if (mIsPlayer || mIsPawn) {
            if (sMyRoom::getInstance()->isReqPlayerChangeWear(pContext)) {
                if (sMyRoom::getInstance()->isChangePlayerWear(i, pContext)) {
                    continue;
                }
            } else {
                if (cContextInterface::getContextEquip(const_cast<cContextInstHm*>(pContext)).isEquipChange(nCharacterData::EQUIP_TYPE_VISUAL, i, true)) {
                    continue;
                }
            }
        }
        u8 partsPatern = 0;
        s8 colorPatern = -1;
        const cEquipData equipData = cContextInterface::getContextEquipConst(pContext);
        const cItemParam* pItemParam = equipData.getEquipParam(i, nCharacterData::EQUIP_TYPE_VISUAL, true);
        u16 itemNo;
        if (sMyRoom::getInstance()->isPlayerRoomWear(pContext)) {
            itemNo = sMyRoom::getInstance()->getItemIdPlayerWearNow(i, pContext);
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemNo);
            if (pParam != nullptr) {
                partsPatern = pParam->getModelParts();
                colorPatern = pParam->getMaterialColNo();
            }
        } else {
            itemNo = pItemParam->getItemNo();
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemNo);
            if (pParam != nullptr) {
                switch (i) {
                case nCharacterData::EQUIP_SLOT_ARMOR_HELM:
                    if (equipData.checkHelmVisualOff()) {
                        partsPatern = 3;
                    } else {
                        partsPatern = pParam->getModelParts();
                    }
                    break;
                case nCharacterData::EQUIP_SLOT_LANTERN:
                    if (equipData.checkLanternVisualOff()) {
                        partsPatern = 3;
                    } else {
                        partsPatern = pParam->getModelParts();
                    }
                    break;
                default:
                    partsPatern = pParam->getModelParts();
                    break;
                }
                if (pItemParam->mColorNo >= 3) {
                    colorPatern = pItemParam->mColorNo + 7;
                } else {
                    colorPatern = pParam->getMaterialColNo();
                }
            }
        }
        if (i >= nCharacterData::EQUIP_SLOT_PROTECTOR_TOP) {
            cPlayerLoadManager::createProtectorEx(this, i, cPlayerLoadManager::getWeaponArcTagEx(itemNo, cContextInterface::getSex(pContext)), partsPatern, colorPatern);
        }
    }
}

void uHuman::createGunUnit(const cContextInstHm* pContext) {
    u32 slot = nCharacterData::EQUIP_SLOT_WEP_MAIN;
    if ((this->uDDOModel::mUnitId & 0x48u) != 0) {
        if (cContextInterface::getContextEquip(const_cast<cContextInstHm*>(pContext)).isEquipChange(nCharacterData::EQUIP_TYPE_VISUAL, slot, true)) {
            return;
        }
    }
    const cEquipData equipData = cContextInterface::getContextEquipConst(pContext);
    const cItemParam* pItemParam = equipData.getEquipParam(static_cast<u8>(slot), nCharacterData::EQUIP_TYPE_VISUAL, true);
    u16 itemNo = static_cast<u16>(pItemParam->getItemNo());
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemNo);
    if (pParam != nullptr) {
        nWeapon::WEAPON_CATEGORY wepCategory = static_cast<nWeapon::WEAPON_CATEGORY>(pParam->getWepCategory());
        if (wepCategory == static_cast<nWeapon::WEAPON_CATEGORY>(8)) {
            u8 t1;
            t1 = *reinterpret_cast<const u8*>(reinterpret_cast<const char*>(pItemParam) + 0x67);
            s8 colorPatern;
            if (t1 >= rItemList::rParam::CRAFT_COLOR_RED) {
                colorPatern = static_cast<s8>(t1 + 7);
            } else {
                colorPatern = pParam->getMaterialColNo();
            }
            cPlayerLoadManager::createWeaponEx(
                this,
                slot,
                wepCategory,
                cPlayerLoadManager::getWeaponArcTagEx(itemNo, cContextInterface::getSex(pContext)),
                pParam->getModelParts(),
                colorPatern
            );
        }
    }
}

__attribute__((weak)) void uHuman::updateWaterEff() {
    DDON_STUB("uHuman::updateWaterEff")
    /* stub */
}

u32 uHuman::getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ENUM skillID) {
    if (mpContextPlayerInfo != nullptr) {
        for (u32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
            nHuman::CUSTOM_SKILL_ENUM palletId = mpContextPlayerInfo->getCustomSkillPalletR(static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT);
            if (palletId == skillID) {
                return i + 9;
            }
        }
        for (u32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
            nHuman::CUSTOM_SKILL_ENUM palletId = (mpContextPlayerInfo->mCurrentSkillPallet == nHuman::CUSTOM_SKILL_GROUP_NONE || mpContextPlayerInfo->mCurrentSkillPallet >= nHuman::CUSTOM_SKILL_GROUP_NUM) ? nHuman::CUSTOM_SKILL_ID_NONE : mpContextPlayerInfo->mCustomSkillPalletL[i][mpContextPlayerInfo->mCurrentSkillPallet];
            if (palletId == skillID) {
                return i + 11;
            }
        }
    }
    return 0;
}

cpJobBase* uHuman::getJobComponent() const {
    if (getJob() != nHuman::JOB_ID_NONE && getJob() != nHuman::JOB_ID_ERROR) {
        if (getJob() < nHuman::JOB_ID_END) {
            u32 index = nHuman::getJobArrayIndex(getJob());
            return mJobCompArray[index];
        }
    }
    return nullptr;
}

bool uHuman::getCustomSkillPalletFromSkillID(const nHuman::CUSTOM_SKILL_ENUM skillID, nHuman::CUSTOM_SKILL_PALLET& palletNo, bool& isRightPallet) {
    bool result = false;
    isRightPallet = false;
    for (s32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
        if (getCustomSkillPalletR(static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT) == skillID) {
            palletNo = static_cast<nHuman::CUSTOM_SKILL_PALLET>(i);
            isRightPallet = true;
            return true;
        }
    }
    for (s32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
        if (getCustomSkillPalletL(static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT) == skillID) {
            palletNo = static_cast<nHuman::CUSTOM_SKILL_PALLET>(i);
            return true;
        }
    }
    return result;
}

void uHuman::setJobParam(rAdjustParam* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (pParam == mprJobParam) {
        return;
    }
    if (mprJobParam != nullptr) {
        mprJobParam->release();
        mprJobParam = nullptr;
    }
    mprJobParam = pParam;
    pParam->addRef();
}

f32 uHuman::getComAdjustParam(u32 index) const {
    if (mprComParam != nullptr) {
        cAdjustParam* pParam = mprComParam->getData(index);
        if (pParam != nullptr) {
            return pParam->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

f32 uHuman::getJobAdjustParam(u32 index) const {
    if (mprJobParam != nullptr) {
        cAdjustParam* pParam = mprJobParam->getData(index);
        if (pParam != nullptr) {
            return pParam->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

void uHuman::setStaminaDecTbl(u32 bank, rStaminaDecTbl* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (pParam == mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u]) {
        return;
    }
    if (mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u] != nullptr) {
        mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u]->cResource::release();
        mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u] = nullptr;
    }
    mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u] = pParam;
    pParam->addRef();
}

cStaminaDecList* uHuman::getStaminaDecList(u32 bank, u32 tblIndex) const {
    if (mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u] != nullptr) {
        return mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u]->rStaminaDecTbl::getStaminaDecList(tblIndex);
    } else {
        return nullptr;
    }
}

bool uHuman::requestStaminaUpdate(nHuman::STMN_TBL_BANK bank, u32 listIndex, u32 paramIndex, bool isDeltaTime) {
    if (mprStaminaDecTbl.elems[(static_cast<unsigned int>(bank) <= 1) ? bank : nHuman::STMN_BANK_CMN] != nullptr) {
        cStaminaDecList* pParamList = mprStaminaDecTbl.elems[(static_cast<unsigned int>(bank) <= 1) ? bank : nHuman::STMN_BANK_CMN]->rStaminaDecTbl::getStaminaDecList(listIndex);
        if (pParamList != nullptr) {
            if (paramIndex < pParamList->mStaminaDecList.mLength) {
                if (pParamList->mStaminaDecList.mpArray[paramIndex] != nullptr) {
                    f32 stamina = static_cast<cStaminaDecParam*>(pParamList->mStaminaDecList.mpArray[paramIndex])->getStamina();
                    mStaminaCtrl.requestExternalUpdate(stamina, pParamList->getValueType(), pParamList->getExecuteType(), pParamList->getContinuationType(), pParamList->getStaminaType(), cStaminaCtrl::PRIO_MIN);
                    return true;
                }
            }
        }
        return false;
    } else {
        return false;
    }
}

void uHuman::setJumpParamTbl(u32 bank, rJumpParamTbl* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (pParam == mpJumpParamTbl.elems[(bank <= 1u) ? bank : 0u]) {
        return;
    }
    if (mpJumpParamTbl.elems[(bank <= 1u) ? bank : 0u] != nullptr) {
        mpJumpParamTbl.elems[(bank <= 1u) ? bank : 0u]->cResource::release();
        mpJumpParamTbl.elems[(bank <= 1u) ? bank : 0u] = nullptr;
    }
    mpJumpParamTbl.elems[(bank <= 1u) ? bank : 0u] = pParam;
    pParam->addRef();
}

void uHuman::setJumpParam(u32 bank, u32 JumpParamIndex) {
    if (mpJumpParamTbl[bank] != nullptr) {
        if (JumpParamIndex < mpJumpParamTbl[bank]->getDataNum()) {
            mJumpParam = *mpJumpParamTbl[bank]->getData(JumpParamIndex);
            if (mJumpParam.mIsAwakening) {
                if (isAwakeningActive(nDDOModel::AWAKE_TYPE_JUMP)) {
                    mJumpParam.mSpeedY += mJumpParam.mAwakeJumpAdd;
                }
            }
        }
    }
}

void uHuman::setMagicChantParam(rMagicChantParam* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (pParam == mprMagicChantParam) {
        return;
    }
    if (mprMagicChantParam != nullptr) {
        mprMagicChantParam->release();
        mprMagicChantParam = nullptr;
    }
    mprMagicChantParam = pParam;
    pParam->addRef();
}

rMagicChantParam* uHuman::getMagicChantParam() const {
    return mprMagicChantParam;
}

void uHuman::deleteMagicChantParam() {
    if (mprMagicChantParam == nullptr) {
        return;
    }
    mprMagicChantParam->release();
    mprMagicChantParam = nullptr;
}

__attribute__((weak)) uDDOModel* uHuman::getClimbEnemy() const {
    DDON_STUB("uHuman::getClimbEnemy")
    return nullptr;
}

void uHuman::initEnemyClimbInfo() {
    mEnemyClimbInfo.init();
    mEnemyClimbInfo.mTgtPos = mPos;
    mEnemyClimbInfo.mTgtQuat = mQuat;
}

bool uHuman::checkCliffHang() {
    if (!isMaster() || getInputPtr() == nullptr) {
        return false;
    }
    if (mCliffDisableTimer > 0.0f) {
        mCliffDisableTimer -= mDeltaTime;
        if (mCliffDisableTimer < 0.0f) {
            mCliffDisableTimer = 0.0f;
        }
        return false;
    }
    cpInput::stMoveInfo moveInfo;
    moveInfo = getInputPtr()->mMoveInfo;
    mIsCliffHang = false;
    mIsCliffClimbShort = false;
    if (isObjStatus(2) && !isObjStatus(4)) {
        if (moveInfo.speed < 0.7f) {
            return false;
        }
        u32 actNo = getActMgrPtr()->getActionNo();
        switch (actNo) {
        case nHuman::ACT_JUMP:
        case nHuman::ACT_VERTICAL_JUMP:
        case nHuman::ACT_DASH_JUMP:
        case nHuman::ACT_DASH_JUMP_CLIFF:
        case nHuman::ACT_FALL:
        case nHuman::ACT_PAY_SWORD_AIR:
        case nHuman::ACT_DRAWN_SWORD_AIR:
            break;
        case nHuman::ACT_JOB_02_WIRE_JUMP:
        case nHuman::ACT_JOB_02_WIRE_JUMP_AIR:
        case nHuman::ACT_JOB_02_WALL_JUMP_VERT:
        case nHuman::ACT_JOB_02_WALL_JUMP_NORMAL:
            if (getJob() != nHuman::JOB_ID_02) {
                return false;
            }
            break;
        case nHuman::ACT_JOB_02_SECOND_JUMP_VERT:
        case nHuman::ACT_JOB_02_SECOND_JUMP:
            if (getJob() != nHuman::JOB_ID_02) {
                return false;
            }
            if (!getSequenceCtrlPtr()->checkSequence(10, 1, MOT_BASE)) {
                return false;
            }
            break;
        case nHuman::ACT_JOB_09_SECOND_JUMP:
            if (getJob() != nHuman::JOB_ID_09) {
                return false;
            }
        case nHuman::ACT_ENEMY_CLIMB_JUMP:
        case nHuman::ACT_WALL_CLIMB_JUMP:
            if (!getSequenceCtrlPtr()->checkSequence(10, 1, MOT_BASE)) {
                return false;
            }
            break;
        default:
            return false;
        }
        sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
        param.setCollisionTarget(1, 0x20070101, 1, true);
        MtVector3 p0, p1;
        p0 = getWorldPos();
        p0.y += 100.0f;
        MtVector3 vecPad = moveInfo.dir;
        p1 = p0 + vecPad * 130.0f;
        MtLineSegment ls(p0, p1);
        sCollision::TriangleInfo info;
        u32 contact = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param);
        if ((contact & (sCollision::CONTACT_SLOPE | sCollision::CONTACT_WALL)) == 0) {
            return false;
        }
        if ((info.getAttribute() & 0x400000) != 0) {
            return false;
        }
        MtVector3 vecWall = info.hit_plane.getNormal();
        MtVector3 vec(-vecWall.x, 0.0f, -vecWall.z);
        if (vec.lengthSq() < 0.001f) {
            return false;
        }
        vec = vec.normalizeFast();
        ls.p0 = info.hit_pos + vec * 10.0f;
        ls.p0 += vec * -50.0f;
        ls.p1 = ls.p0;
        ls.p0.y += 150.0f;
        ls.p1.y -= 35.0f;
        bool isHit[10], isHitOnce = false;
        MtVector3 hitPos[10];
        s32 firstHit = -1;
        for (u32 i = 0; i < 10; i++) {
            isHit[i] = false;
            contact = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param);
            if ((contact & sCollision::CONTACT_GROUND) != 0) {
                if (firstHit == -1) {
                    firstHit = i;
                }
                isHitOnce = true;
                isHit[i] = true;
                hitPos[i] = info.hit_pos;
            }
            ls.p0 += vec * (10.0f + i);
            ls.p1 += vec * (10.0f + i);
        }
        if (!isHitOnce) {
            return false;
        }
        u32 cliffIndex = firstHit + 1;
        if (cliffIndex >= 9) {
            return false;
        }
        if (!isHit[cliffIndex]) {
            return false;
        }
        MtVector3 cliffPos = hitPos[firstHit];
        if (cliffIndex == 0) {
            return false;
        }
        ls.p0 = ls.p1 = cliffPos;
        ls.p0 -= vec * 50.0f;
        ls.p1 += vec * 50.0f;
        bool isHitOnce2 = false;
        MtVector3 resultWallVec;
        for (u32 i = 0; i < 10; i++) {
            contact = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param);
            if ((contact & sCollision::CONTACT_WALL) != 0) {
                resultWallVec = info.hit_plane.getNormal();
                isHitOnce2 = true;
                break;
            }
            ls.p0.y -= 10.0f;
            ls.p1.y -= 10.0f;
        }
        if (!isHitOnce2) {
            return false;
        }
        vecWall = resultWallVec;
        if (vecWall.y < 0.0f) {
            vecWall.y = 0.0f;
            if (vecWall.length() < 0.01f) {
                return false;
            }
            vecWall = vecWall.normalizeFast();
        }
        if (vecWall.length() < 0.001f) {
            return false;
        }
        vecWall = vecWall.normalizeFast();
        p0 = p1 = getWorldPos();
        p1.y += 250.0f;
        ls.p0 = p0;
        ls.p1 = p1;
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param) != 0) {
            return false;
        }
        MtVector3 checkVec = getWorldPos() - cliffPos;
        checkVec.y = 0.0f;
        if (checkVec.lengthSq() <= 0.001f) {
            return false;
        }
        p0 = cliffPos + checkVec.normalizeFast() * 150.0f;
        p1 = cliffPos;
        p0.y += 15.0f;
        p1.y += 15.0f;
        ls.p0 = p0;
        ls.p1 = p1;
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param) != 0) {
            return false;
        }
        if (cliffPos.y < mWmat.m[3].y + 120.0f) {
            return false;
        }
        ls.p0 = ls.p1 = cliffPos;
        ls.p1.y += 200.0f;
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param) != 0) {
            return false;
        }
        p0 = cliffPos + vecWall * 50.0f;
        MtMatrix mat;
        nDDOMath::calcRotateVectorZY(mat, vecWall, MtVector3::AxisY);
        MtVector3 underVec = mat.m[1].normalizeFast() * -1.0f;
        p1 = p0;
        p1 += underVec * getCliffPivotOffsetY();
        ls.p0 = p0;
        ls.p1 = p1;
        MtVector3 oldVec = mPos - cliffPos;
        oldVec.y = 0.0f;
        if (oldVec.lengthSq() < 0.001f) {
            return false;
        }
        oldVec = oldVec.normalizeFast();
        MtVector3 old = cliffPos + oldVec * 5.0f;
        old.y -= 5.0f;
        if (checkScrSafePos(cliffPos, old, true)) {
            MtSphere sphere;
            sphere.r = 20.0f;
            sphere.setPos(MtVector3::Zero);
            contact = sCollision::getInstance()->castConvex(ls.p1, ls.p0, sphere, &info, param);
            MtVector3 nullPos = ls.p1;
            if (contact != 0) {
                p1 = info.hit_pos;
                f32 lengthSq = (p0 - p1).lengthSq();
                if (lengthSq < 22500.0f) {
                    return false;
                }
                nullPos = p1; mIsCliffClimbShort = true;
            } else {
                mIsCliffHang = true;
            }
            sphere.setPos(MtVector3::Zero);
            p0 = ls.p0 = mPos;
            p1 = ls.p1 = nullPos;
            if (!mIsCliffClimbShort) {
                u32 contact = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param);
                if (contact != 0) {
                    mIsCliffClimbShort = false;
                    mIsCliffHang = false;
                    return false;
                }
            }
            u32 checkContact = sCollision::getInstance()->castConvex(p1, p0, sphere, param);
            if (checkContact != 0 && !(checkContact & sCollision::CONTACT_GROUND) && !(checkContact & sCollision::CONTACT_SLOPE) &&
                !(checkContact & sCollision::CONTACT_FORCEGROUND) && !(checkContact & sCollision::CONTACT_FORCESLOPE)) {
                mIsCliffClimbShort = false;
                mIsCliffHang = false;
                return false;
            }
            cContextInterface& pCon = mContextInterface;
            pCon.setCliffNormal(vecWall);
            pCon.setCliffPos(cliffPos);
            return true;
        }
    }
    return false;
}

__attribute__((weak)) bool uHuman::checkClimbWall() {
    DDON_STUB("uHuman::checkClimbWall")
    return {};
}

bool uHuman::checkCndCliffClimb() {
    if (getInputPtr() == nullptr) {
        return false;
    }
    if (!mIsCliffClimb) {
        return false;
    }
    mIsCliffClimb = false;
    cpInput::stMoveInfo moveInfo;
    moveInfo = getInputPtr()->mMoveInfo;
    if (moveInfo.speed > 0.95f) {
                MtVector3 vecZ = getWorldMatrix(-1).m[2].normalizeFast();
        vecZ.y = 0.0f;
        vecZ = vecZ.normalizeFast();
        f32 naiseki = moveInfo.dir.innerProduct(vecZ);
        if (naiseki >= 0.8f) {
            return true;
        }
    }
    return false;
}

bool uHuman::checkCndCliffFall() {
    if (getInputPtr() == nullptr) {
        return false;
    }
    cpInput::stMoveInfo moveInfo;
    moveInfo = getInputPtr()->mMoveInfo;
    if (moveInfo.speed > 0.8f) {
        MtVector3 vecZ = getWorldMatrix(-1).m[2].normalize();
        vecZ.y = 0.0f;
        vecZ = vecZ.normalizeFast();
        f32 naiseki = moveInfo.dir.innerProduct(vecZ);
        if (naiseki <= -0.8f) {
            return true;
        }
    }
    return false;
}

bool uHuman::checkCndNotDash() {
    return getActMgrPtr()->getActionNo() != 7;
}

__attribute__((weak)) bool uHuman::checkCndWallClimbStart() {
    DDON_STUB("uHuman::checkCndWallClimbStart")
    return {};
}

bool uHuman::checkCndEvasionEnable() {
    nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8201u, this->getJob());
    return this->getNormalSkillLv(skillID) != nHuman::HM_SKILL_LV_NONE;
}

__attribute__((weak)) u32 uHuman::checkCndJoltGrade() {
    DDON_STUB("uHuman::checkCndJoltGrade")
    return {};
}

__attribute__((weak)) void uHuman::checkSlipSlope() {
    DDON_STUB("uHuman::checkSlipSlope")
    /* stub */
}

__attribute__((weak)) void uHuman::checkWaterResist() {
    DDON_STUB("uHuman::checkWaterResist")
    /* stub */
}

bool uHuman::checkCndEnableDelayCombo() const {
    if (mpContextPlayerInfo != nullptr) {
        switch (static_cast<unsigned int>(mpContextPlayerInfo->mCurrentJob_pri - 1)) {
            case 0:
            {
                if (mpJob01 != nullptr) {
                    return mpJob01->checkCndEnableDelayCombo();
                } else {
                    return false;
                }
                break;
            }
            case 1:
            {
                if (mpJob02 != nullptr) {
                    return mpJob02->checkCndEnableDelayCombo();
                } else {
                    return false;
                }
                break;
            }
            case 6:
            {
                if (mpJob07 != nullptr) {
                    return mpJob07->checkCndEnableDelayCombo();
                } else {
                    return false;
                }
                break;
            }
            case 8:
            {
                if (mpJob09 != nullptr) {
                    return mpJob09->checkCndEnableDelayCombo();
                } else {
                    return false;
                }
                break;
            }
            case 9:
            {
                if (mpJob09 != nullptr) {
                    return mpJob10->checkCndEnableDelayCombo();
                } else {
                    return false;
                }
                break;
            }
            default:
            {
                return false;
            }
        }
    } else {
        return false;
    }
}

bool uHuman::checkCndButtonNagaoshi(u32 inputType) const {
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 5) {
            if (mpJob05 != nullptr) {
                if (mpJob05->isActive()) {
                    return mpJob05->isButtonNagaoshi(inputType);
                }
            }
        }
    }
    return false;
}

bool uHuman::checkSkillLevel(s32 ActNo, nHuman::HM_SKILL_LV skillLv) const {
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri != 2) {
            if (mpContextPlayerInfo->mCurrentJob_pri == 6) {
                if (mpJob06 != nullptr) {
                    if (mpJob06->isActive()) {
                        return mpJob06->checkSkillLevel(ActNo, skillLv);
                    }
                }
            } else {
                if (mpContextPlayerInfo->mCurrentJob_pri == 5) {
                    if (mpJob05 != nullptr) {
                        if (mpJob05->isActive()) {
                            return mpJob05->checkSkillLevel(ActNo, skillLv);
                        }
                    }
                }
            }
        } else {
            if (mpJob02 != nullptr) {
                if (mpJob02->isActive()) {
                    return mpJob02->checkSkillLevel(ActNo, skillLv);
                }
            }
        }
    }
    return false;
}

bool uHuman::checkSecondJump(s32 ActNo) const {
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 9) {
            if (mpJob09 != nullptr) {
                if (mpJob09->isActive()) {
                    return mpJob09->checkCndEnableSecondJump();
                }
            }
        } else {
            if (mpContextPlayerInfo->mCurrentJob_pri == 2) {
                if (mpJob02 != nullptr) {
                    if (mpJob02->isActive()) {
                        if (mpJob02->isCanSecondJump()) {
                            if (mpContextPlayerInfo != nullptr) {
                                if (mpContextPlayerInfo->mCurrentJob_pri != 2) {
                                    if (mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        if (mpJob06 != nullptr) {
                                            if (mpJob06->isActive()) {
                                                return mpJob06->checkSkillLevel(ActNo, nHuman::HM_SKILL_LV_01);
                                            }
                                        }
                                    } else {
                                        if (mpContextPlayerInfo->mCurrentJob_pri == 5) {
                                            if (mpJob05 != nullptr) {
                                                if (mpJob05->isActive()) {
                                                    return mpJob05->checkSkillLevel(ActNo, nHuman::HM_SKILL_LV_01);
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (mpJob02 != nullptr) {
                                        if (mpJob02->isActive()) {
                                            return mpJob02->checkSkillLevel(ActNo, nHuman::HM_SKILL_LV_01);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool uHuman::checkWallJump(s32 ActNo) {
    if (mWallJumpInfo.mIsJumped) {
        return false;
    }
    if (mWallJumpInfo.mIsChecked) {
        if ((mWallJumpInfo.mContact & sCollision::HIT_WALL) == 0) {
            return false;
        }
        return checkWallJumpAction(ActNo);
    }
    mWallJumpInfo.mIsChecked = true;
    bool result = false;
    const MtVector3 DirTbl[8] = {
        MtVector3::AxisZ,
        MtVector3(sin(45.0f * 0.017453294f), 0.0f, cos(45.0f * 0.017453294f)),
        MtVector3::AxisX,
        MtVector3(sin(135.0f * 0.017453294f), 0.0f, cos(135.0f * 0.017453294f)),
        -MtVector3::AxisZ,
        MtVector3(sin(225.0f * 0.017453294f), 0.0f, cos(225.0f * 0.017453294f)),
        -MtVector3::AxisX,
        MtVector3(sin(315.0f * 0.017453294f), 0.0f, cos(315.0f * 0.017453294f)),
    };
    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    param.setCollisionTarget(sCollision::TYPE_00, sCollision::FILTER_21 | sCollision::FILTER_10 | sCollision::FILTER_09 | sCollision::FILTER_08 | sCollision::FILTER_00 | sCollision::FILTER_EXTRA_0, 1, true);
    sCollision::TriangleInfo info;
    MtVector3 p0;
    MtVector3 p1;
    p0 = getWorldPos();
    p0.y += 100.0f;
    for (u32 i = 0; i < 8; i++) {
        p1 = p0 + DirTbl[i] * 100.0f;
        MtLineSegment ls(p0, p1);
        sCollision::TriangleInfo info;
        u32 contact = sCollision::getInstance()->findIntersection(ls, false, &info, param);
        if (contact & sCollision::HIT_WALL) {
            if (mWallJumpInfo.mContact == 0) {
                mWallJumpInfo.mTriInfo = info;
                mWallJumpInfo.mContact = contact;
                result = true;
            } else {
                f32 tmpLengthSq = (mWallJumpInfo.mTriInfo.hit_pos - p0).lengthSq();
                f32 tmpLengthSq2 = (info.hit_pos - p0).lengthSq();
                result = true;
                if (tmpLengthSq >= tmpLengthSq2) {
                    mWallJumpInfo.mTriInfo = info;
                }
            }
        }
    }
    if (result) {
        result = checkWallJumpAction(ActNo);
    }
    return result;
}

bool uHuman::checkWallJumpAction(u32 ActNo) {
    enum ANGLE_TYPE {
        AT_LEFT = 0,
        AT_CENTER = 1,
        AT_RIGHT = 2,
    };
    const f32 centerAngle = 30.0f;
    MtVector3 wallDir(mWallJumpInfo.mTriInfo.hit_plane.normal);
    mWallJumpInfo.mMoveDir = getInputPtr()->mMoveInfo.dir;
    MtVector3 AngleDir = getWorldMatrix(-1).axisZ();
    f32 InAngle = nDDOMath::calcAngleSign(wallDir, -AngleDir, MtVector3::AxisY);
    f32 OutAngle = nDDOMath::calcAngleSign(wallDir, getInputPtr()->mMoveInfo.dir, MtVector3::AxisY);
    ANGLE_TYPE InType;
    ANGLE_TYPE OutType;
    if (OutAngle < -centerAngle * 0.017453294f) {
        OutType = AT_LEFT;
    } else if (OutAngle > centerAngle * 0.017453294f) {
        OutType = AT_RIGHT;
    } else {
        OutType = AT_CENTER;
    }
    if (InAngle < -centerAngle * 0.017453294f) {
        InType = AT_LEFT;
    } else if (InAngle > centerAngle * 0.017453294f) {
        InType = AT_RIGHT;
    } else {
        InType = AT_CENTER;
    }
    f32 DistAngle = nDDOMath::calcAngleSign(-AngleDir, getInputPtr()->mMoveInfo.dir, MtVector3::AxisY);
    f32 dot = wallDir.innerProduct(getInputPtr()->mMoveInfo.dir);
    bool result = true;
    switch (ActNo) {
    case nHuman::ACT_JOB_02_WALL_JUMP_FRONT_VERT_MOVE:
        if (dot >= 0.0f) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_RIGHT_VERT:
        if (InType != AT_RIGHT) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_RIGHT_VERT_MOVE:
        if (dot >= 0.0f) {
            result = false;
        }
        if (InType != AT_RIGHT) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_LEFT_VERT:
        if (InType != AT_LEFT) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_LEFT_VERT_MOVE:
        if (dot >= 0.0f) {
            result = false;
        }
        if (InType != AT_LEFT) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_RIGHT_RIGHT:
        if (dot < 0.0f) {
            result = false;
        }
        if (OutAngle <= 0.0f) {
            result = false;
        }
        if (InType != AT_RIGHT) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_RIGHT_FRONT:
        if (OutType != AT_CENTER || OutAngle >= 0.0f) {
            result = false;
        }
        if (InType != AT_RIGHT) {
            result = false;
        }
        if (InType == AT_CENTER && OutType == AT_LEFT) {
            result = true;
        }
        if (dot < 0.0f) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_RIGHT_LEFT:
        if (dot < 0.0f) {
            result = false;
        }
        if (OutType != AT_LEFT) {
            result = false;
        }
        if (InType != AT_RIGHT) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_LEFT_LEFT:
        if (dot < 0.0f) {
            result = false;
        }
        if (OutAngle > 0.0f) {
            result = false;
        }
        if (InType != AT_LEFT) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_LEFT_FRONT:
        if (OutType != AT_CENTER || OutAngle < 0.0f) {
            result = false;
        }
        if (InType != AT_LEFT) {
            result = false;
        }
        if (InType == AT_CENTER && OutType == AT_RIGHT) {
            result = true;
        }
        if (dot < 0.0f) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_LEFT_RIGHT:
        if (dot < 0.0f) {
            result = false;
        }
        if (OutType != AT_RIGHT) {
            result = false;
        }
        if (InType != AT_LEFT) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_FRONT_FRONT:
        if (dot < 0.0f) {
            result = false;
        }
        if (InType == AT_CENTER && OutAngle > 0.0f) {
            result = false;
        }
        if (InType == AT_LEFT && OutAngle > 0.0f) {
            result = false;
        }
        break;
    case nHuman::ACT_JOB_02_WALL_JUMP_FRONT_FRONT_R:
        if (dot < 0.0f) {
            result = false;
        }
        if (InType == AT_CENTER && OutAngle < 0.0f) {
            result = false;
        }
        if (InType == AT_RIGHT && OutAngle < 0.0f) {
            result = false;
        }
        break;
    }
    return result;
}

bool uHuman::checkGuardModeCancel() {
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 1) {
            if (mpJob01 != nullptr) {
                if (mpJob01->isActive()) {
                    return 0.0f >= mpJob01->mGuardModeNoCancelTimer;
                }
            }
        } else {
            if (mpContextPlayerInfo->mCurrentJob_pri == 5) {
                if (mpJob05 != nullptr) {
                    if (mpJob05->isActive()) {
                        return 0.0f >= mpJob05->mGuardModeNoCancelTimer;
                    }
                }
            }
        }
    }
    return false;
}

bool uHuman::checkEnableMenuUIAct() {
    if (isMaster()) {
        if (this->uDDOModel::mIsPlayer) {
            return !static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI;
        }
    }
    return true;
}

bool uHuman::cheackCanReqOcd(u32 id) {
    if ((id - 4097u) <= 31u) {
        if (getContextPlayerInfo() != nullptr) {
            switch (id - 4097u) {
                case 0:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getPoisonResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 1:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getSlowResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 2:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getSleepResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 3:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getStunResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 4:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getWetResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 5:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getOilResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 6:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getSealResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 7:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getCurseResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 8:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getSoftResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 9:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getStoneResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 10:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getGoldResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 11:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getSpreadResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 12:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getFreezeResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 13:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getShockResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 14:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getAbsorbResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 15:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getDarkElmResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 16:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getFireReduceResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 17:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getIceReduceResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 18:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getThunderReduceResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 19:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getHolyReduceResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 20:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getDarkReduceResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 21:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getAtkDownResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 22:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getDefDownResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 23:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getMAtkDownResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 24:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getMDefDownResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 26:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getErosionResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                case 30:
                {
                    if (static_cast<unsigned short>(getContextPlayerInfo()->getItemSealResistTotal()) > 99) {
                        return false;
                    } else {
                        return true;
                    }
                    break;
                }
                default:
                {
                    return true;
                }
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

__attribute__((weak)) void uHuman::effectCondistionFromScr() {
    DDON_STUB("uHuman::effectCondistionFromScr")
    /* stub */
}

void uHuman::setMaster(bool is_master) {
    this->uDDOModel::setMaster(is_master);
    if (mpKeyCommand != nullptr) {
        mpKeyCommand->setActive(isMaster());
    }
    if (getSlavePtr() == nullptr) {
        return;
    }
    getSlavePtr()->setActive(!isMaster());
}

void uHuman::setMotionSeResource(rSoundRequest* pResource, u32 motSeType) {
    if (mpMotionSe == nullptr) {
        return;
    }
    mpMotionSe->setRequest(pResource, motSeType);
}

void uHuman::setCustomSkillData() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    for (u32 i = 0; i < nHuman::CUSTOM_SKLILL_SET_MAX; i++) {
        if (mpCstmSkillAtkParamList[i] != nullptr) {
            sObjCollision::getInstance()->releaseAttackParamTable(mpCstmSkillAtkParamList[i]);
        }
    }
    nHuman::CUSTOM_SKILL_ENUM skillID;
    for (u32 i = 0; i < nHuman::CUSTOM_SKLILL_SET_MAX; i++) {
        if (mpCstmSkillMotionList[i] != nullptr) {
            mpCstmSkillMotionList[i]->release();
            mpCstmSkillMotionList[i] = nullptr;
        }
        if (mpCstmSkillMotionList2[i] != nullptr) {
            mpCstmSkillMotionList2[i]->release();
            mpCstmSkillMotionList2[i] = nullptr;
        }
        if (mpCstmSkillMotionParam[i] != nullptr) {
            mpCstmSkillMotionParam[i]->release();
            mpCstmSkillMotionParam[i] = nullptr;
        }
        if (mpCstmSkillCollisonList[i] != nullptr) {
            mpCstmSkillCollisonList[i]->release();
            mpCstmSkillCollisonList[i] = nullptr;
        }
        if (mpCstmSkillAtkParamList[i] != nullptr) {
            mpCstmSkillAtkParamList[i]->release();
            mpCstmSkillAtkParamList[i] = nullptr;
        }
        if (mpCstmSkillMotionSeList[i] != nullptr) {
            mpCstmSkillMotionSeList[i]->release();
            mpCstmSkillMotionSeList[i] = nullptr;
        }
    }
    if (sArea::getInstance() != nullptr && !static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        return;
    }
    for (u32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
        skillID = mpContextPlayerInfo->getCustomSkillPalletL(static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT);
        if (skillID == nHuman::CUSTOM_SKILL_ID_NONE) {
            continue;
        }
        cResource* pRes;
        u32 jobId = getJob();
        u32 csId = skillID;
        u32 csLv = mpContextPlayerInfo->getCustomSkillLv(skillID);
        MT_CHAR tagId[64];
        snprintf(tagId, sizeof(tagId), "job%02d_cs%02d", jobId, csId);
        if (mIsHumanEnemy && sEnemyManager::getInstance()->isHumanEnemyOriginalCsArc(getContextInterface().getHmEmPresetId())) {
            u32 emid = getContextInterface().getHmEmId();
            MT_CHAR addTag[64];
            snprintf(addTag, sizeof(addTag), "_em%06x", emid);
            strcat(tagId, addTag);
        }
        MT_CHAR motId[64];
        snprintf(motId, sizeof(motId), "RES_ID_M00%02d_CS%02d_LMT", jobId, csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, motId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillMotionList[i] = static_cast<rMotionList*>(pRes);
            pRes->addRef();
            pRes->release();
        }
        if (mpContextPlayerInfo->getJob() == nHuman::JOB_ID_10) {
            MT_CHAR motId[64];
            snprintf(motId, sizeof(motId), "RES_ID_M00%02d_BOOST_CS%02d_LMT", jobId, csId);
            pRes = sArchiveManager::getInstance()->createRes(tagId, motId, 1, false);
            if (pRes != nullptr) {
                mpCstmSkillMotionList2[i] = static_cast<rMotionList*>(pRes);
                pRes->addRef();
                pRes->release();
            }
        }
        MT_CHAR motparamId[64];
        snprintf(motparamId, sizeof(motparamId), "RES_ID_M00%02d_CS%02d_MOTPARAM", jobId, csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, motparamId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillMotionParam[i] = static_cast<rMotionParam*>(pRes);
            pRes->addRef();
            pRes->release();
        }
        MT_CHAR colId[64];
        snprintf(colId, sizeof(colId), "RES_ID_CS%02d_COL", csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, colId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillCollisonList[i] = static_cast<rObjCollision*>(pRes);
            pRes->addRef();
            pRes->release();
        }
        MT_CHAR atkId[64];
        snprintf(atkId, sizeof(atkId), "RES_ID_CS%02d_%02d_ATK", csId, csLv);
        pRes = sArchiveManager::getInstance()->createRes(tagId, atkId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillAtkParamList[i] = static_cast<rAttackParam*>(pRes);
            pRes->addRef();
            sObjCollision::getInstance()->registAttackParamTable(mpCstmSkillAtkParamList[i], true);
            pRes->release();
        }
        MT_CHAR sndId[64];
        snprintf(sndId, sizeof(sndId), "RES_ID_JOB%02d_CS%02d_SRQR", jobId, csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, sndId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillMotionSeList[i] = static_cast<rSoundRequest*>(pRes);
            pRes->addRef();
            pRes->release();
        }
        MT_CHAR epvId[64];
        snprintf(epvId, sizeof(epvId), "RES_ID_P_PL00%02d_CS%02d_EPV", jobId, csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, epvId, 1, false);
        if (pRes != nullptr) {
            mpEffectProvider->setResource(static_cast<rEffectProvider*>(pRes), static_cast<cpEffectProvider::EPV_TYPE>(cpEffectProvider::EPV_TYPE_CUSTOM_SKILL02 + i));
            pRes->release();
        }
        if (isNowJobCompEnable()) {
            mJobCompArray[getJobIndex()]->setupCustomData(csId, i);
        }
    }
    for (u32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
        skillID = mpContextPlayerInfo->getCustomSkillPalletR(static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT);
        if (skillID == nHuman::CUSTOM_SKILL_ID_NONE) {
            continue;
        }
        cResource* pRes;
        u32 jobId = getJob();
        u32 csId = skillID;
        u32 csLv = mpContextPlayerInfo->getCustomSkillLv(skillID);
        MT_CHAR tagId[64];
        snprintf(tagId, sizeof(tagId), "job%02d_cs%02d", jobId, csId);
        if (mIsHumanEnemy && sEnemyManager::getInstance()->isHumanEnemyOriginalCsArc(getContextInterface().getHmEmPresetId())) {
            u32 emid = getContextInterface().getHmEmId();
            MT_CHAR addTag[64];
            snprintf(addTag, sizeof(addTag), "_em%06x", emid);
            strcat(tagId, addTag);
        }
        MT_CHAR motId[64];
        snprintf(motId, sizeof(motId), "RES_ID_M00%02d_CS%02d_LMT", jobId, csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, motId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillMotionList[i + nHuman::CUSTOM_SKILL_PALLET_NUM] = static_cast<rMotionList*>(pRes);
            pRes->addRef();
            pRes->release();
        }
        if (mpContextPlayerInfo->getJob() == nHuman::JOB_ID_10) {
            MT_CHAR motId[64];
            snprintf(motId, sizeof(motId), "RES_ID_M00%02d_BOOST_CS%02d_LMT", jobId, csId);
            pRes = sArchiveManager::getInstance()->createRes(tagId, motId, 1, false);
            if (pRes != nullptr) {
                mpCstmSkillMotionList2[i + nHuman::CUSTOM_SKILL_PALLET_NUM] = static_cast<rMotionList*>(pRes);
                pRes->addRef();
                pRes->release();
            }
        }
        MT_CHAR motparamId[64];
        snprintf(motparamId, sizeof(motparamId), "RES_ID_M00%02d_CS%02d_MOTPARAM", jobId, csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, motparamId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillMotionParam[i + nHuman::CUSTOM_SKILL_PALLET_NUM] = static_cast<rMotionParam*>(pRes);
            pRes->addRef();
            pRes->release();
        }
        MT_CHAR colId[64];
        snprintf(colId, sizeof(colId), "RES_ID_CS%02d_COL", csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, colId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillCollisonList[i + nHuman::CUSTOM_SKILL_PALLET_NUM] = static_cast<rObjCollision*>(pRes);
            pRes->addRef();
            pRes->release();
        }
        MT_CHAR atkId[64];
        snprintf(atkId, sizeof(atkId), "RES_ID_CS%02d_%02d_ATK", csId, csLv);
        pRes = sArchiveManager::getInstance()->createRes(tagId, atkId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillAtkParamList[i + nHuman::CUSTOM_SKILL_PALLET_NUM] = static_cast<rAttackParam*>(pRes);
            pRes->addRef();
            sObjCollision::getInstance()->registAttackParamTable(mpCstmSkillAtkParamList[i + nHuman::CUSTOM_SKILL_PALLET_NUM], true);
            pRes->release();
        }
        MT_CHAR sndId[64];
        snprintf(sndId, sizeof(sndId), "RES_ID_JOB%02d_CS%02d_SRQR", jobId, csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, sndId, 1, false);
        if (pRes != nullptr) {
            mpCstmSkillMotionSeList[i + nHuman::CUSTOM_SKILL_PALLET_NUM] = static_cast<rSoundRequest*>(pRes);
            pRes->addRef();
            pRes->release();
        }
        MT_CHAR epvId[64];
        snprintf(epvId, sizeof(epvId), "RES_ID_P_PL00%02d_CS%02d_EPV", jobId, csId);
        pRes = sArchiveManager::getInstance()->createRes(tagId, epvId, 1, false);
        if (pRes != nullptr) {
            mpEffectProvider->setResource(static_cast<rEffectProvider*>(pRes), static_cast<cpEffectProvider::EPV_TYPE>(cpEffectProvider::EPV_TYPE_CUSTOM_SKILL00 + i));
            pRes->release();
        }
        if (isNowJobCompEnable()) {
            mJobCompArray[getJobIndex()]->setupCustomData(csId, i + nHuman::CUSTOM_SKILL_PALLET_NUM);
        }
    }
}

__attribute__((weak)) void uHuman::setCstmMotionList(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::setCstmMotionList")
    /* stub */
}

void uHuman::resetCstmMotionList() {
    setMotionList(mpBaseAtMotionList, 4u);
    setMotionParam(mpBaseAtMotionParam, 4u);
}

__attribute__((weak)) void uHuman::setCstmMotionListJobBank2(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::setCstmMotionListJobBank2")
    /* stub */
}

void uHuman::resetCstmMotionListJobBank2() {
    setMotionList(mpBaseAtMotionList2, 14u);
    setMotionParam(mpBaseAtMotionParam, 14u);
}

__attribute__((weak)) bool uHuman::isSetCstmMotionList(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::isSetCstmMotionList")
    return {};
}

__attribute__((weak)) void uHuman::setCstmCollision(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::setCstmCollision")
    /* stub */
}

void uHuman::resetCstmCollision() {
    getObjCollisionPtr()->setResource(static_cast<rObjCollision*>(nullptr), 2u);
    getObjCollisionPtr()->setAttackParam(static_cast<rAttackParam*>(nullptr), 2u);
}

__attribute__((weak)) void uHuman::setCstmMotionSe(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::setCstmMotionSe")
    /* stub */
}

__attribute__((weak)) rSoundRequest* uHuman::getCstmMotionSe(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::getCstmMotionSe")
    return nullptr;
}

void uHuman::resetCstmMotionSe() {
    if (mpMotionSe == nullptr) {
        return;
    }
    mpMotionSe->setRequest(static_cast<rSoundRequest*>(nullptr), 2u);
}

rSoundRequest* uHuman::getCommonShlSe() {
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 8) {
            return mpJob08->getShlCommonSe();
        } else {
            if (mpContextPlayerInfo->mCurrentJob_pri == 3) {
                return mpJob03->getShlCommonSe();
            } else {
                return nullptr;
            }
        }
    } else {
        return nullptr;
    }
}

__attribute__((weak)) rSoundRequest* uHuman::getCstmShlSe(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::getCstmShlSe")
    return nullptr;
}

__attribute__((weak)) rAttackParam* uHuman::getCustomSKillAttackParam(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::getCustomSKillAttackParam")
    return nullptr;
}

__attribute__((weak)) void uHuman::moveTouchStart() {
    DDON_STUB("uHuman::moveTouchStart")
    /* stub */
}

__attribute__((weak)) bool uHuman::checkTouch(bool bChkInput) const {
    DDON_STUB("uHuman::checkTouch")
    return {};
}

bool uHuman::checkReleaseTouch() {
    f32 length = (mpTouchTarget->getWorldPos() - getWorldPos()).length();
    f32 sabun = mTouchLength - length;
    bool ret = sTalkManager::getInstance()->isPawnTalk(mpTouchTarget);
    if (ret) {
        sabun = 0.0f;
    }
    if (sabun < -150.0f) {
        mpTouchTarget->requestReleaseTouch(this, nDDOModel::TOUCH_RELEASE_NOT_FOUND);
        if (mpTouchTarget == getTarget()) {
            setTarget(nullptr);
        }
    }
    if (mObjStatus & 0xc) {
        mpTouchTarget->requestReleaseTouch(this, nDDOModel::TOUCH_RELEASE_DAMAGE);
        return true;
    }
    if (getCatchCtrlPtr() != nullptr && getCatchCtrlPtr()->isOwnerBeaDown()) {
        mpTouchTarget->requestReleaseTouch(this, nDDOModel::TOUCH_RELEASE_DAMAGE);
        return true;
    }
    if (isDead()) {
        mpTouchTarget->requestReleaseTouch(this, nDDOModel::TOUCH_RELEASE_DEAD);
        return true;
    }
    return false;
}

__attribute__((weak)) void uHuman::moveTouchChangeTarget() {
    DDON_STUB("uHuman::moveTouchChangeTarget")
    /* stub */
}

void uHuman::requestTouchReleaseEventEnd() {
    if (mpTouchTarget == nullptr) {
        return;
    }
    mpTouchTarget->requestReleaseTouch(static_cast<uDDOModel*>(this), nDDOModel::TOUCH_RELEASE_EVENT_END);
    uDDOModel* t0 = mpTouchTarget;
    if (t0 == getTarget()) {
        setTarget(static_cast<uDDOModel*>(nullptr));
    }
}

void uHuman::callbackGatherEnd() {
    if (isMaster()) {
        if (getContextPlayerInfo() != nullptr) {
            {
                s32 level = 0;
                s32 param = 0;
                const bool isEnableAbility0411 = getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0411, level, param, 0);
                if (isEnableAbility0411 && getJob() == nHuman::JOB_ID_10) {
                    mpJob10->addSpirit(static_cast<f32>(param));
                }
            }
            {
                s32 level = 0;
                s32 param = 0;
                const bool isEnableAbility0415 = getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0415, level, param, 0);
                if (isEnableAbility0415) {
                    healHp(param, false, 0);
                }
            }
        }
    }
}

__attribute__((weak)) void uHuman::selectPawnTouchTarget(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::selectPawnTouchTarget")
    /* stub */
}

uJobEquip* uHuman::getWireModel() const {
    if (mpJob02 != nullptr) {
        return mpJob02->mpWire;
    } else {
        return nullptr;
    }
}

bool uHuman::isTouchNow() const {
    return mpTouchTarget != nullptr;
}

bool uHuman::checkSeqCntMotionEnd(u32 type) {
    if (type == 1) {
        if (!getSequenceCtrlPtr()->checkSequence(30u, 0u, MOT_BLEND1)) {
            if (!mMotion[1].isMotionNextEnd()) {
                return false;
            }
        }
        return true;
    } else {
        if (type == 0) {
            if (!getSequenceCtrlPtr()->checkSequence(30u, 0u, MOT_BASE)) {
                if (!mMotion[0].isMotionNextEnd()) {
                    return false;
                }
            }
            return true;
        } else {
            return false;
        }
    }
}

bool uHuman::isHajikareNow() const {
    return (getActMgrPtr()->getActionNo() - 170u) <= 7u;
}

void uHuman::setFingerMotion() {
    if (sArea::getInstance() != nullptr) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
            if (mpContextPlayerInfo != nullptr) {
                setMotionEx(3u, static_cast<u32>((mpContextPlayerInfo->mCurrentJob_pri + 230) | 3072), -1.0f, 0.0f, 1.0f, 0u);
            } else {
                setMotionEx(3u, 3557u, -1.0f, 0.0f, 1.0f, 0u);
            }
        } else {
            setMotionEx(3u, 3302u, -1.0f, 0.0f, 1.0f, 0u);
        }
    } else {
        setMotionEx(3u, 3302u, -1.0f, 0.0f, 1.0f, 0u);
    }
}

bool uHuman::checkCalc(const cAttackParam* pAtkParam) {
    return pAtkParam->mAttackID == 5;
}

__attribute__((weak)) void uHuman::calcWhiteGage(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::calcWhiteGage")
    /* stub */
}

__attribute__((weak)) void uHuman::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::makeDamageAttackInfo")
    /* stub */
}

__attribute__((weak)) void uHuman::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::makeShlDamageAttackInfo")
    /* stub */
}

__attribute__((weak)) void uHuman::makeAdjustDownChanceCommon(cHitInfoAfter* pInfo) {
    DDON_STUB("uHuman::makeAdjustDownChanceCommon")
    /* stub */
}

__attribute__((weak)) void uHuman::makeDamageDefenceInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::makeDamageDefenceInfo")
    /* stub */
}

void uHuman::makeBlowShrinkAttackInfo(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender, u32 atkAdjustUniqueId) {
    // Approximate from the ELF
    if (pInfo == nullptr) {
        return;
    }
    if (pAttacker == nullptr) {
        return;
    }
    if (pDefender == nullptr) {
        return;
    }
    this->uCharacter::makeBlowShrinkAttackInfo(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
        if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            u32 t0 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
            if (mJobCompArray.elems[(t0 <= 9u) ? t0 : 0u] != nullptr) {
                if (mpContextPlayerInfo != nullptr) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->makeBlowShrinkAttackInfo(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
                } else {
                    u32 t1 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                    mJobCompArray.elems[(t1 <= 9u) ? t1 : 0u]->makeBlowShrinkAttackInfo(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
                }
            }
        }
    }
}

void uHuman::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeOcdAttackInfo(pHitInfo);
    u16 t0 = getAtkAdjustUniqueId();
    f32 t1 = getKeepAtkAdjustPtr()->getOcdValue(t0, 2u);
    f32 t2 = getKeepAtkAdjustPtr()->getOcdValue(t0, 3u);
    f32 t3 = getKeepAtkAdjustPtr()->getOcdValue(t0, 4u);
    f32 t4 = getKeepAtkAdjustPtr()->getOcdValue(t0, 5u);
    f32 t5 = getKeepAtkAdjustPtr()->getOcdValue(t0, 6u);
    addOcdDamageParam(pHitInfo, 4097u, t1);
    addOcdDamageParam(pHitInfo, 4102u, t2);
    addOcdDamageParam(pHitInfo, 4099u, t3);
    addOcdDamageParam(pHitInfo, 4103u, t4);
    addOcdDamageParam(pHitInfo, 4098u, t5);
    if (mpContextPlayerInfo != nullptr) {
        makeOcdWepAttackInfo(pHitInfo);
        decideAttacklElemnt(pHitInfo);
    }
    adjustAbilityElementAttackInfo(pHitInfo);
}

void uHuman::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::makeOcdAttackInfoShl(pHitInfo);
    u16 t0 = pHitInfo->mCommonInfo.mAtkAdjustUniqueId;
    f32 t1 = getKeepAtkAdjustPtr()->getOcdValue(t0, 2u);
    f32 t2 = getKeepAtkAdjustPtr()->getOcdValue(t0, 3u);
    f32 t3 = getKeepAtkAdjustPtr()->getOcdValue(t0, 4u);
    f32 t4 = getKeepAtkAdjustPtr()->getOcdValue(t0, 5u);
    f32 t5 = getKeepAtkAdjustPtr()->getOcdValue(t0, 6u);
    addOcdDamageParam(pHitInfo, 4097u, t1);
    addOcdDamageParam(pHitInfo, 4102u, t2);
    addOcdDamageParam(pHitInfo, 4099u, t3);
    addOcdDamageParam(pHitInfo, 4103u, t4);
    addOcdDamageParam(pHitInfo, 4098u, t5);
    if (mpContextPlayerInfo != nullptr) {
        makeOcdWepAttackInfo(pHitInfo);
        decideAttacklElemnt(pHitInfo);
        if (mpContextPlayerInfo != nullptr) {
            if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
                if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                    u32 t6 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                    if (mJobCompArray.elems[(t6 <= 9u) ? t6 : 0u] != nullptr) {
                        if (mpContextPlayerInfo != nullptr) {
                            u32 t7 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                            mJobCompArray.elems[(t7 <= 9u) ? t7 : 0u]->makeOcdAttackInfoShl(pHitInfo);
                            adjustAbilityElementAttackInfo(pHitInfo);
                        } else {
                            u32 t7 = nHuman::getJobArrayIndex(nHuman::JOB_ID_TOP);
                            mJobCompArray.elems[(t7 <= 9u) ? t7 : 0u]->makeOcdAttackInfoShl(pHitInfo);
                            adjustAbilityElementAttackInfo(pHitInfo);
                        }
                    } else {
                        adjustAbilityElementAttackInfo(pHitInfo);
                    }
                } else {
                    adjustAbilityElementAttackInfo(pHitInfo);
                }
            } else {
                adjustAbilityElementAttackInfo(pHitInfo);
            }
        } else {
            adjustAbilityElementAttackInfo(pHitInfo);
        }
    } else {
        adjustAbilityElementAttackInfo(pHitInfo);
    }
}

void uHuman::makeOcdWepAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr || mpContextPlayerInfo == nullptr) {
        return;
    }
    if (pHitInfo->checkAttackParamFlag(32u)) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    nCharacterData::EQUIP_SLOT_TYPE category = static_cast<nCharacterData::EQUIP_SLOT_TYPE>(pAttackParam->mWepCategory2);
    nCharacterData::EQUIP_TYPE type = nCharacterData::EQUIP_TYPE_PERFORMANCE;
    u16 equipID = getEquipID(category, type);
    rItemList::rItemParam* pItem = sItemManager::getInstance()->getItemParam(equipID);
    if (pItem == nullptr) {
        return;
    }
    cContextInterface& context = mContextInterface;
    cEquipData& equipData = context.getContextEquip();
    makeOcdAttackInfoCore(pHitInfo->mOcdDamageInfo, equipData, *pItem, category);
}

void uHuman::makeOcdAttackInfoCore(cOcdDamageInfo& ocdDamageInfo, cEquipData& equipData, rItemList::rItemParam& item, nCharacterData::EQUIP_SLOT_TYPE category) {
    if (mpContextPlayerInfo != nullptr) {
        for (unsigned int i0_9 = 0; i0_9 <= 30u; i0_9 += 1u) {
            cOcdDamageInfo::stDamageData* t0 = ocdDamageInfo.getOcdDataFromUID((i0_9 | 4096u) + 1u);
            if (t0 == nullptr) {
                return;
            } else {
                switch ((i0_9 | 4096u) - 4096u) {
                    case 0:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[0]);
                        break;
                    }
                    case 1:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[1]);
                        break;
                    }
                    case 2:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[4]);
                        break;
                    }
                    case 3:
                    {
                        t0->mWepAttack = static_cast<float>(mpContextPlayerInfo->getStanPowerTotal());
                        break;
                    }
                    case 4:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[5]);
                        break;
                    }
                    case 5:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[2]);
                        break;
                    }
                    case 6:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[6]);
                        break;
                    }
                    case 8:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[7]);
                        break;
                    }
                    case 9:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[8]);
                        break;
                    }
                    case 10:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[9]);
                        break;
                    }
                    case 11:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[10]);
                        break;
                    }
                    case 12:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[11]);
                        break;
                    }
                    case 13:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[12]);
                        break;
                    }
                    case 14:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[13]);
                        break;
                    }
                    case 15:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[3]);
                        break;
                    }
                    case 16:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[14]);
                        break;
                    }
                    case 17:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[15]);
                        break;
                    }
                    case 18:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[16]);
                        break;
                    }
                    case 19:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[17]);
                        break;
                    }
                    case 20:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[18]);
                        break;
                    }
                    case 21:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[19]);
                        break;
                    }
                    case 22:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[20]);
                        break;
                    }
                    case 23:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[21]);
                        break;
                    }
                    case 24:
                    {
                        t0->mWepAttack = static_cast<float>(equipData.mKindParamU16[22]);
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            }
        }
        ocdDamageInfo.mWepItemRank = item.mRank;
    }
}

void uHuman::makeOcdDefenceInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr || mpContextPlayerInfo == nullptr) {
        return;
    }
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    uCharacter::makeOcdDefenceInfo(pHitInfo);
    cContextInterface& context = mContextInterface;
    cEquipData& equipData = context.getContextEquip();
    for (u32 i = 0; i < nObjCondition::OCD_BAD_TYPE_NUM; i++) {
        u32 OcdUID = (0x1000 | i) + 1;
        cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataFromUID(OcdUID);
        if (pData == nullptr) {
            return;
        }
        switch (OcdUID) {
        case nObjCondition::OCD_BAD_POISON: {
            f32 adj = mpContextPlayerInfo->getPoisonResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_SLOW: {
            f32 adj = mpContextPlayerInfo->getSlowResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_SLEEP: {
            f32 adj = mpContextPlayerInfo->getSleepResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_FAINT: {
            f32 adj = mpContextPlayerInfo->getStunResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_WET: {
            f32 adj = mpContextPlayerInfo->getWetResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_OIL: {
            f32 adj = mpContextPlayerInfo->getOilResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_SEAL: {
            f32 adj = mpContextPlayerInfo->getSealResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_CURSE: {
            f32 adj = mpContextPlayerInfo->getCurseResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_SOFT_BODY: {
            f32 adj = mpContextPlayerInfo->getSoftResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_STONE: {
            f32 adj = mpContextPlayerInfo->getStoneResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_GOLD: {
            f32 adj = mpContextPlayerInfo->getGoldResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_SPREAD: {
            f32 adj = mpContextPlayerInfo->getSpreadResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_FREEZE: {
            f32 adj = mpContextPlayerInfo->getFreezeResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_ELECTRIC: {
            f32 adj = mpContextPlayerInfo->getShockResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_HOLY_ABSORP: {
            f32 adj = mpContextPlayerInfo->getAbsorbResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_BLIND: {
            f32 adj = mpContextPlayerInfo->getDarkElmResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_FIRE_DEF: {
            f32 adj = mpContextPlayerInfo->getFireReduceResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_ICE_DEF: {
            f32 adj = mpContextPlayerInfo->getIceReduceResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_ELECTRIC_DEF: {
            f32 adj = mpContextPlayerInfo->getThunderReduceResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_HOLY_DEF: {
            f32 adj = mpContextPlayerInfo->getHolyReduceResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_DARK_DEF: {
            f32 adj = mpContextPlayerInfo->getDarkReduceResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_PHYS_ATK: {
            f32 adj = mpContextPlayerInfo->getAtkDownResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_PHYS_DEF: {
            f32 adj = mpContextPlayerInfo->getDefDownResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_MGC_ATK: {
            f32 adj = mpContextPlayerInfo->getMAtkDownResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_MGC_DEF: {
            f32 adj = mpContextPlayerInfo->getMDefDownResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_EROSION_LV1: {
            f32 adj = mpContextPlayerInfo->getErosionResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        case nObjCondition::OCD_BAD_ITEM_SEAL: {
            f32 adj = mpContextPlayerInfo->getItemSealResistTotal() * 0.01f;
            pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_ABILITY, -adj);
            break;
        }
        }
    }
    bool isAdd = true;
    f32 addDef = 0.0f;
    switch (pHitInfo->mOcdDamageInfo.mElementResultType) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        addDef = mpContextPlayerInfo->getFireResistTotal();
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        addDef = mpContextPlayerInfo->getIceResistTotal();
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        addDef = mpContextPlayerInfo->getThunderResistTotal();
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        addDef = mpContextPlayerInfo->getHolyResistTotal();
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        addDef = mpContextPlayerInfo->getDarkResistTotal();
        break;
    default:
        isAdd = false;
        break;
    }
    if (isAdd) {
        pHitInfo->mHpDamageInfo.mDefenceBasePhys += addDef;
        pHitInfo->mHpDamageInfo.mDefenceBaseMagic += addDef;
    }
    if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_HUMAN_ELEMENT_COVER)) {
        const cOcdElementCover* pOcdClass = static_cast<cOcdElementCover*>(getOcdCtrlPtr()->getObjCondition(nObjCondition::OCD_HUMAN_ELEMENT_COVER));
        if (pOcdClass != nullptr && pOcdClass->getElemnentType() == pHitInfo->mOcdDamageInfo.mElementResultType) {
            f32 rate = pOcdClass->getAdjustDamageRate();
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, rate);
        }
    }
    if (getJob() == nHuman::JOB_ID_07 && nHumanActUtility::cheakSequence(*this, 10, 1, MOT_BASE)) {
        u32 nowAct = getActMgrPtr()->getActionNo();
        f32 magnification = 1.0f;
        if (nowAct == nHuman::ACT_JOB07_CUSTOM09 || nowAct == nHuman::ACT_JOB07_CUSTOM09_AIR) {
            magnification = getJobAdjustParam(66);
        } else {
            magnification = getJobAdjustParam(65);
        }
        if (pHitInfo->mCommonInfo.mpAttackParam != nullptr) {
            f32 adj = 0.0f;
            adj = magnification / 100.0f;
            for (s32 i = 0; i < 31; i++) {
                u32 OcdUID = (0x1000 | i) + 1;
                cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataFromUID(OcdUID);
                if (pData == nullptr) {
                    return;
                }
                pData->addOcdDefenceAdj(nObjCollision::OCD_DEFENCE_ADJ_STATUS, -adj);
            }
        }
    }
}

__attribute__((weak)) void uHuman::decideAttacklElemnt(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::decideAttacklElemnt")
    /* stub */
}

void uHuman::decideAttacklElemntCore(cOcdDamageInfo& ocdDamageInfo, const cAttackParam& AttackParam) {
    nDDOGame::ELEMENT_TYPE elementType;
    cOcdDamageInfo::ELEMENT_FINAL_TYPE finalType;
    bool isWepInfoUse = true;
    if ((AttackParam.mFlag3 & 32u) != 0u) {
        isWepInfoUse = false;
    }
    if (isWepInfoUse) {
        if (AttackParam.mWepCategory2 == nCharacterData::EQUIP_SLOT_WEP_MAIN) {
            ocdDamageInfo.mWepElmentType = static_cast<nDDOGame::ELEMENT_TYPE>(getMainWepElementType());
        } else if (AttackParam.mWepCategory2 == nCharacterData::EQUIP_SLOT_WEP_SUB) {
            ocdDamageInfo.mWepElmentType = static_cast<nDDOGame::ELEMENT_TYPE>(getSubWepElementType());
        }
        for (u32 i = 0; i <= 4u; i++) {
            u32 OcdUID = (i | 8192u) + 1u;
            if (getOcdCtrlPtr()->isOcdActive(OcdUID)) {
                ocdDamageInfo.mEnchantOcdType = sObjCondition::getInstance()->convertOcdToElement(OcdUID);
                break;
            }
        }
        elementType = ocdDamageInfo.mWepElmentType;
        finalType = elementType != nDDOGame::ELEMENT_TYPE_NONE ? cOcdDamageInfo::FINAL_ELEMENT_WEP : cOcdDamageInfo::FINAL_ELEMENT_NONE;
        if (ocdDamageInfo.mEnchantOcdType != nDDOGame::ELEMENT_TYPE_NONE) {
            finalType = cOcdDamageInfo::FINAL_ELEMENT_ENCHANT;
            elementType = ocdDamageInfo.mEnchantOcdType;
        }
        ocdDamageInfo.mEnchantResultType = elementType;
    } else {
        finalType = cOcdDamageInfo::FINAL_ELEMENT_NONE;
        elementType = nDDOGame::ELEMENT_TYPE_NONE;
    }
    finalType = AttackParam.mElementType2 < nDDOGame::ELEMENT_TYPE_START_ELEMENT ? finalType : cOcdDamageInfo::FINAL_ELEMENT_ATTACK_PATAM;
    elementType = AttackParam.mElementType2 < nDDOGame::ELEMENT_TYPE_START_ELEMENT ? elementType : static_cast<nDDOGame::ELEMENT_TYPE>(AttackParam.mElementType2);
    ocdDamageInfo.mElementResultType = elementType;
    ocdDamageInfo.setElementFinalType(finalType);
    if (elementType == nDDOGame::ELEMENT_TYPE_NONE && AttackParam.mIsPhysAttackOnly) {
        ocdDamageInfo.mIsElementNone = true;
    }
}

__attribute__((weak)) void uHuman::decideGuardAttacklElemnt(cOcdDamageInfo& ocdDamageInfo, const cAttackParam& AttackParam, uDDOModel* pAttacker) {
    DDON_STUB("uHuman::decideGuardAttacklElemnt")
    /* stub */
}

void uHuman::makeGuardAttackInfo(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeGuardAttackInfo(pHitInfo);
}

void uHuman::makeGuardDefenceInfo(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeGuardDefenceInfo(pHitInfo);
}

f32 uHuman::calcStaminaDamage(const cHitInfo* pHitInfo) const {
    f32 jobAdj = 1.0f;
    const cDmJobAdjParam* pJobAdjData = sObjCollision::getInstance()->getDmJobAdjParam(getJob());
    if (pJobAdjData != nullptr) {
        jobAdj = pJobAdjData->mStaminaDamageAdj;
    }
    f32 guardDamageFix = 0.0f;
    f32 LvAdj = 1.0f;
    const cCalcDamageLvAdj* pLvAdjData = sObjCollision::getInstance()->getLvAdjData(pHitInfo->getAttackerUnitPtr(), pHitInfo->mpDfdModel);
    if (pLvAdjData != nullptr) {
        LvAdj = pLvAdjData->mLvAdj[5];
    }
    f32 staminaDamageAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::STAMINA_DAMAGE_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mpGuardInfo->getSaminaDamageAdj(static_cast<nObjCollision::STAMINA_DAMAGE_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getStaminaDamageAdjMax(static_cast<nObjCollision::STAMINA_DAMAGE_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getStaminaDamageAdjMin(static_cast<nObjCollision::STAMINA_DAMAGE_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        staminaDamageAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getStaminaDamageAdjMax(nObjCollision::STAMINA_DAMAGE_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getStaminaDamageAdjMin(nObjCollision::STAMINA_DAMAGE_ADJ_SUM);
    if (staminaDamageAdj > max) {
        staminaDamageAdj = max;
    }
    if (staminaDamageAdj < min) {
        staminaDamageAdj = min;
    }
    staminaDamageAdj += 1.0f;
    if (staminaDamageAdj < 1.1920929e-07f) {
        staminaDamageAdj = 0.0f;
    }
    f32 coefficient = sObjCollision::getInstance()->getSystemParam(sObjCollision::STAMINA_GUARD_SCALE);
    f32 pawnAdj = pHitInfo->mpGuardInfo->mPawnAdjStaminaDamage;
    f32 staminaDamage = pHitInfo->mpGuardInfo->mGuardAttack;
    staminaDamage *= jobAdj;
    staminaDamage += guardDamageFix;
    staminaDamage *= LvAdj;
    staminaDamage *= staminaDamageAdj;
    staminaDamage *= coefficient;
    staminaDamage *= pawnAdj;
    return staminaDamage;
}

void uHuman::makeHitSeInfo_Attack(cDamageSeInfo* pSeInfo) {
    if (pSeInfo == nullptr) {
        return;
    }
    uControl* pCtrl = getCtrl();
    if (pCtrl == nullptr) {
        return;
    }
    const cContextInstHm* pContext = static_cast<const cContextInstHm*>(pCtrl->getContextInst());
    if (pContext == nullptr) {
        return;
    }
    u16 equipID = cContextInterface::getEquipData(pContext, *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pSeInfo) + 64), static_cast<u8>(1));
    rItemList::rItemParam* pItem = sItemManager::getInstance()->getItemParam(equipID);
    if (pItem == nullptr) {
        return;
    }
    u32 wepType = pItem->getWepCategory();
    pSeInfo->mWeaponType = wepType;
}

bool uHuman::healHp(HP_DATATYPE healHp, bool isWhiteHeal, u32 regionNo) {
    if (mpContextPlayerInfo == nullptr) {
        return false;
    }
    cContextInterface& pCon = mContextInterface;
    HP_DATATYPE hpMax = getHpMaxRoot();
    HP_DATATYPE hp = getHpRoot();
    HP_DATATYPE white = pCon.getHpWhite();
    if (!isWhiteHeal) {
        if (hp >= white) {
            return false;
        }
    } else {
        if (hp >= hpMax) {
            return false;
        }
    }
    if (!isWhiteHeal) {
        HP_DATATYPE addAbilityHp = 0;
        f32 abilityRate = 0.0f;
        s32 level, param;
        if (mpContextPlayerInfo->checkAbility(nAbility::ABILITY_0158, level, param, 0)) {
            abilityRate += param / 100.0f - 1.0f;
        }
        level = 0;
        param = 0;
        if (mpContextPlayerInfo->checkDying()) {
            if (mpContextPlayerInfo->checkAbility(nAbility::ABILITY_0159, level, param, 0)) {
                abilityRate += param / 100.0f - 1.0f;
            }
        }
        f32 value = healHp * abilityRate;
        value += 0.5f;
        addAbilityHp = static_cast<HP_DATATYPE>(value);
        healHp += addAbilityHp;
    }
    HP_DATATYPE dif = white - hp;
    hp += healHp;
    if (!isWhiteHeal && hp > white) {
        hp = white;
        healHp = dif;
    }
    if (hp > hpMax) {
        hp = hpMax;
    }
    getHpDamageCtrlPtr()->healHp(healHp, 0, false);
    if (isWhiteHeal) {
        HP_DATATYPE whiteHp = pCon.getHpWhite();
        if (hp > whiteHp) {
            pCon.setHpWhite(hp);
        }
    }
    return true;
}

void uHuman::healStaminaItem(f32 healStamina) {
    mStaminaCtrl.requestExternalUpdate(healStamina, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 16u, cStaminaCtrl::PRIO_MAX);
    mIsRequestUseStaminaItem = true;
}

void uHuman::applyHealVisual(cHitInfoAfter* pHitInfo, nObjCollision::CALC_DAMADE_MODE* mode) {
    if (pHitInfo->mIsReceiveInfo) {
        return;
    }
    if (mHealSeCaller.mIsHp) {
        sEffectExt::EfcParam param;
        param.setParent(this, 0);
        if (!mOutLineCtrl.isExecute()) {
            static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(1, 0, param, nullptr, 0u);
        }
        mOutLineCtrl.setup(this, 1u, 120.0f);
    } else if (mHealSeCaller.isStamina()) {
        sEffectExt::EfcParam param;
        param.setParent(this, 0);
        if (!mOutLineCtrl.isExecute()) {
            static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(1, 1, param, nullptr, 0u);
        }
        mOutLineCtrl.setup(this, 2u, 120.0f);
    }
    if (mHealSeCaller.mTimer <= 0.0f) {
        if (mHealSeCaller.mIsHp) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 510u, this, this, 2);
        } else if (mHealSeCaller.isStamina()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 530u, this, this, 2);
        }
        mHealSeCaller.mTimer = 40.0f;
    }
}

void uHuman::adjustAbilityUpdate() {
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    if (!mpContextPlayerInfo->checkDying()) {
        return;
    }
    s32 level;
    s32 param;
    if (!mpContextPlayerInfo->checkAbility(nAbility::ABILITY_0163, level, param, 0u)) {
        return;
    }
    s32 damageTime;
    mpContextPlayerInfo->checkAbility(nAbility::ABILITY_0163, level, damageTime, 2u);
    if (getHpDamageCtrlPtr()->getLastDamageTime() >= static_cast<float>(damageTime)) {
        if (0.0f >= mAbiId0163Interval) {
            s32 interval = 0;
            mpContextPlayerInfo->checkAbility(nAbility::ABILITY_0163, level, interval, 1u);
            mAbiId0163Interval = static_cast<float>(interval);
            healHp(param, false, 0u);
        }
    }
    mAbiId0163Interval = mAbiId0163Interval - mDeltaTime;
}

__attribute__((weak)) void uHuman::adjustAbilityDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::adjustAbilityDamageAttackInfo")
    /* stub */
}

void uHuman::adjustAbilityDamageDefenceInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (!isPlayer() && !isPawn()) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    s32 level, param;
    if (pAttacker != nullptr) {
        if (pAttacker->isEnemy() || pAttacker->isHumanEnemy()) {
            uEnemy* pEm = nullptr;
            uHumanEnemy* pHmEm = nullptr;
            if (pAttacker->isEnemy()) {
                pEm = static_cast<uEnemy*>(pAttacker);
            } else if (pAttacker->isHumanEnemy()) {
                pHmEm = static_cast<uHumanEnemy*>(pAttacker);
            }
            for (u32 i = 0; i < 16; i++) {
                bool isVersion = true;
                const nAbility::ABILITY_ID& id = mAbilityVsEnemyDefenceTable[i].mAbilityId;
                if (!isVersion) {
                    continue;
                }
                if (pEm != nullptr) {
                    if (sEnemyManager::getInstance()->isCategoryActive(mAbilityVsEnemyDefenceTable[i].mEnemyCategory, pEm->getEnemyID())) {
                        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(id, level, param, 0)) {
                            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
                        }
                    }
                }
                if (pHmEm != nullptr) {
                    if (sEnemyManager::getInstance()->isCategoryActive(mAbilityVsEnemyDefenceTable[i].mEnemyCategory, pHmEm->getEnemyID())) {
                        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(id, level, param, 0)) {
                            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
                        }
                    }
                }
            }
        }
    }
    if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0060, level, param, 0)) {
        pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
    }
    if (pHitInfo->mCommonInfo.mpAttackParam != nullptr) {
        if (pHitInfo->mCommonInfo.mpAttackParam->mAttackType2 == 0) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0100, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
    }
    if (isObjStatus(0x100)) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0140, level, param, 0)) {
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
    }
    if (getActMgrPtr() != nullptr) {
        u32 actNo = getActMgrPtr()->getActionNo();
        if (actNo == nHuman::ACT_CATAPULT) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0018, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
                pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
                pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
    }
    if ((mObjStatus & 0x100) != 0) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0139, level, param, 0)) {
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
    }
    if (getStateActionPtr() != nullptr) {
        if (getStateActionPtr()->getStateNo() == 265) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0017, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
    }
    if ((mObjStatus & 0x20) != 0) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0110, level, param, 0)) {
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
    }
    if (isObjStatus(0x40000000)) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0115, level, param, 0)) {
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
    }
    if (isObjStatus(0x40000000)) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0116, level, param, 0)) {
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
    }
    if ((mObjStatus & 0x2) != 0) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0119, level, param, 0)) {
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
    }
    if (getActMgrPtr() != nullptr) {
        u32 actNo = getActMgrPtr()->getActionNo();
        if (actNo == nHuman::ACT_JOB_03_ARROW_RELOAD || actNo == nHuman::ACT_JOB_03_ARROW_RELOAD_END) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0028, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
        if (actNo == nHuman::ACT_STAMINA_OUT_WALK || actNo == nHuman::ACT_STAMINA_OUT_LAND || actNo == nHuman::ACT_STAMINA_REFRESH_FROM_FOOTWORK || actNo == nHuman::ACT_STAMINA_REFRESH_FROM_DASH) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0061, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
        if (isHajikareNow()) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0089, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
    }
    if (getChargeCtrlPtr() != nullptr && getChargeCtrlPtr()->isCharging()) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0195, level, param, 0)) {
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0304, level, param, 0)) {
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
    }
    if (pHitInfo->mCommonInfo.mpAttackParam != nullptr) {
        if (pHitInfo->mCommonInfo.mpAttackParam->mAttackType2 == 1) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0020, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
        if (pHitInfo->mCommonInfo.mpAttackParam->mAttackType2 == 2) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0044, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
        if ((pHitInfo->mCommonInfo.mpAttackParam->mAbilityAttackFlag & 0x400) != 0) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0231, level, param, 0)) {
                pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            }
        }
        if (pHitInfo->mCommonInfo.mpAttackParam->mGuardAngle == nObjCollision::GUARD_ANGLE_NO_GUARD) {
            if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0086, level, param, 0)) {
                bool enableAbility = false;
                switch (getJob()) {
                case nHuman::JOB_ID_01:
                    if (getStateActionPtr() != nullptr && getStateActionPtr()->getStateNo() == 288) {
                        enableAbility = true;
                    }
                    break;
                case nHuman::JOB_ID_05:
                    if (getStateActionPtr() != nullptr && getStateActionPtr()->getStateNo() == 269) {
                        enableAbility = true;
                    }
                    break;
                default:
                    break;
                }
                if (enableAbility) {
                    pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
                }
            }
        }
    }
    if (isBowAim()) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0035, level, param, 0)) {
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_ABILITY, param / 100.0f - 1.0f);
        }
    }
}

void uHuman::adjustAbilityElementAttackInfo(cHitInfoAfter* pHitInfo) {
    nAbility::ABILITY_ID atk_ability_id = nAbility::ABILITY_ID_NONE, ocd_ability_id = nAbility::ABILITY_ID_NONE;
    u32 ocd_bad_type = nObjCondition::OCD_BAD_TYPE_END;
    nObjCondition::OCD_ENCHANT_TYPE enchantType = nObjCondition::OCD_ENCHANT_TYPE_END;
    switch (pHitInfo->mOcdDamageInfo.mElementResultType) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        atk_ability_id = nAbility::ABILITY_0130;
        enchantType = nObjCondition::OCD_ENCHANT_FIRE;
        ocd_bad_type = nObjCondition::OCD_BAD_SPREAD;
        ocd_ability_id = nAbility::ABILITY_0167;
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        atk_ability_id = nAbility::ABILITY_0131;
        enchantType = nObjCondition::OCD_ENCHANT_ICE;
        ocd_bad_type = nObjCondition::OCD_BAD_FREEZE;
        ocd_ability_id = nAbility::ABILITY_0168;
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        atk_ability_id = nAbility::ABILITY_0132;
        enchantType = nObjCondition::OCD_ENCHANT_THUNDER;
        ocd_bad_type = nObjCondition::OCD_BAD_ELECTRIC;
        ocd_ability_id = nAbility::ABILITY_0169;
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        atk_ability_id = nAbility::ABILITY_0133;
        enchantType = nObjCondition::OCD_ENCHANT_HOLY;
        ocd_bad_type = nObjCondition::OCD_BAD_HOLY_ABSORP;
        ocd_ability_id = nAbility::ABILITY_0170;
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        atk_ability_id = nAbility::ABILITY_0134;
        enchantType = nObjCondition::OCD_ENCHANT_DARK;
        ocd_bad_type = nObjCondition::OCD_BAD_BLIND;
        ocd_ability_id = nAbility::ABILITY_0171;
        break;
    default:
        break;
    }
    s32 level, param;
    if (atk_ability_id != nAbility::ABILITY_ID_NONE && getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(atk_ability_id, level, param, 0)) {
        if (pHitInfo->mCommonInfo.mpAttackParam->mMgcAttack2 != 0 || pHitInfo->mCommonInfo.mpAttackParam->mMgcAttackRate > 0.0f) {
            pHitInfo->mHpDamageInfo.mAttackBaseMagic += param;
        } else {
            pHitInfo->mHpDamageInfo.mAttackBasePhys += param;
        }
    }
    if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0420, level, param, pHitInfo->mOcdDamageInfo.mElementResultType)) {
        cpOcdCtrl* pAtkOcdCtrl = pHitInfo->mCommonInfo.getAttckerPtr()->getOcdCtrl();
        const bool isAtkOcdActive = pAtkOcdCtrl != nullptr && enchantType != nObjCondition::OCD_ENCHANT_TYPE_END && pAtkOcdCtrl->isOcdActive(enchantType);
        cpOcdCtrl* pDfdOcdCtrl = pHitInfo->mCommonInfo.mpDfdModel->getOcdCtrl();
        const bool isDfdOcdActive = pDfdOcdCtrl != nullptr && ocd_bad_type != nObjCondition::OCD_BAD_TYPE_END && pDfdOcdCtrl->isOcdActive(ocd_bad_type);
        if (isAtkOcdActive && isDfdOcdActive) {
            if (pHitInfo->mCommonInfo.mpAttackParam->mMgcAttack2 != 0 || pHitInfo->mCommonInfo.mpAttackParam->mMgcAttackRate > 0.0f) {
                pHitInfo->mHpDamageInfo.mAttackBaseMagic += param;
            } else {
                pHitInfo->mHpDamageInfo.mAttackBasePhys += param;
            }
        }
    }
    if (ocd_ability_id != nAbility::ABILITY_ID_NONE && ocd_bad_type != nObjCondition::OCD_BAD_TYPE_END) {
        if (getContextPlayerInfo() != nullptr && getContextPlayerInfo()->checkAbility(ocd_ability_id, level, param, 0)) {
            cOcdDamageInfo::stDamageData* pDD = pHitInfo->mOcdDamageInfo.getOcdDataFromUID(ocd_bad_type);
            if (pDD != nullptr) {
                pDD->addOcdAttackAdj(static_cast<nObjCollision::OCD_ATTACK_ADJ_TYPE>(0), param / 100.0f - 1.0f);
            }
        }
    }
}

__attribute__((weak)) void uHuman::adjustAbilityHealAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::adjustAbilityHealAttackInfo")
    /* stub */
}

void uHuman::resetContext() {
    cContextInterface::setCustomWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(0));
    cContextInterface::setCommonWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(0));
    cContextInterface::setFJobWork0(mContextInterface.mpContextInstance, 0.0f);
    cContextInterface::setFJobWork1(mContextInterface.mpContextInstance, 0.0f);
    cContextInterface::setSJobWork0(mContextInterface.mpContextInstance, 0);
    cContextInterface::setFJobWork1(mContextInterface.mpContextInstance, 0.0f);
}

bool uHuman::isLimitedAction(s32 actID) {
    for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 = i0_1 + 1u) {
        if (mLimitActCtrl.mLimitActList.elems[i0_1].mIsLimited) {
            if (mLimitActCtrl.mLimitActList.elems[i0_1].mActID == actID) {
                return true;
            }
        }
    }
    return false;
}

void uHuman::initInstantDeath() {
    mIsInstantDeath = false;
    mIsInstantDeathFall = false;
    mInstantDeathFallTimer = 0.0f;
    mInstantDieRno = 0;
    mHugebleRno = 0;
    initHugeble();
}

void uHuman::startInstantDie() {
    cContextInterface::setIsInstantDead(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, true);
    if (mHugebleRno != 0) {
        return;
    }
    if (mInstantDieRno != 0) {
        return;
    }
    if (!isMaster()) {
        return;
    }
    cContextInterface::setHp(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0ul, 0u);
    cContextInterface::setHpWhite(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0ul);
    if (this->uDDOModel::mIsPlayer) {
        mInstantDieRno = 1;
    } else {
        setSafePosDie();
    }
}

void uHuman::startHugeble() {
    if (mHugebleRno != 0) {
        return;
    }
    if (mInstantDieRno != 0) {
        return;
    }
    if (!isMaster()) {
        return;
    }
    if (this->uDDOModel::mIsPlayer) {
        if (isDead()) {
            mHugebleRno = 3;
        } else {
            mHugebleRno = 1;
        }
    } else {
        mHugebleRno = 1;
    }
}

void uHuman::startBaphometWarp() {
    mBaphometWarpRno = 4;
}

void uHuman::reqBaphometWarpEffect(const MtVector3& ef_pos, const bool is_start) {
    rEffectProvider* pEpv = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
    if (pEpv != nullptr) {
        cpCharacterEdit* p_edit = mpCharacterEdit;
        f32 height = p_edit != nullptr ? p_edit->getHeightScale() : 1.0f;
        MtVector3 pos = ef_pos;
        pos.y += height * 120.0f;
        MtVector3 scale(height, height, height);
        sEffectExt::EfcParam param;
        param.setPos(pos);
        param.setScale(scale);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 3, 8, param, nullptr);
        u32 se_no = is_start ? 280u : 281u;
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpMotionSe->getRequest(0u), se_no, this, pos);
    }
}

void uHuman::requestBaphometWarp(const MtVector3& tar_pos, const f32& tar_angle, bool is_come_back) {
    mBaphometWarpRno = 1;
    mBaphometWarpPos = tar_pos;
    mBaphometWarpAng = tar_angle;
    mFlgBaphmetWarpComeBack = is_come_back;
}

__attribute__((weak)) void uHuman::callbackWarpInStage() {
    DDON_STUB("uHuman::callbackWarpInStage")
    /* stub */
}

void uHuman::startChangeTrp(f32 initTrp, f32 endTrp, f32 frame) {
    if (mpTransparencyCtrl == nullptr) {
        return;
    }
    mpTransparencyCtrl->startChangeTrp(initTrp, endTrp, frame);
}

void uHuman::startChangeTrp(f32 endTrp, f32 frame) {
    if (mpTransparencyCtrl == nullptr) {
        return;
    }
    mpTransparencyCtrl->startChangeTrp(endTrp, frame);
}

bool uHuman::isActiveTrp() {
    if (mpTransparencyCtrl != nullptr) {
        return mpTransparencyCtrl->isActive();
    } else {
        return false;
    }
}

void uHuman::callEffectUseHealItem() {
    sEffectExt::EfcParam param;
    param.setParent(this, 0);
    static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(1, 0, param, nullptr, 0u);
}

void uHuman::resetRotationY() {
    MtVector3 vec;
    vec = getWorldMatrix(-1).m[2].normalizeFast();
    vec.y = 0.0f;
    if (vec.length() < 0.001f) {
        return;
    }
    vec.setLength(1.0f);
    MtQuaternion quat;
    nDDOMath::calcRotateVectorZY(quat, vec, MtVector3::AxisY);
    setQuat(quat);
    updateLocalMatrix();
    updateWorldMatrix();
}

void uHuman::setScrCapsuleWallClimb() {
    cpScrCollision* t0 = getScrCollisionPtr();
    if (t0 == nullptr) {
        return;
    }
    t0->mCap.p0.x = 0.0f;
    t0->mCap.p0.y = 80.0f;
    t0->mCap.p0.z = -50.0f;
    t0->mCap.p0.pad_ = 0.0f;
    t0->mCap.p1.x = 0.0f;
    t0->mCap.p1.y = 140.0f;
    t0->mCap.p1.z = -50.0f;
    t0->mCap.p1.pad_ = 0.0f;
    t0->mCap.r = 15.0f;
}

void uHuman::resetScrCapsule() {
    if (getScrCollisionPtr() == nullptr) {
        return;
    }
    const f32 t0 = uHuman::mScrCapsuleUnder.y;
    const f32 t1 = uHuman::mScrCapsuleUnder.z;
    const f32 t2 = uHuman::mScrCapsuleTop.x;
    const f32 t3 = uHuman::mScrCapsuleTop.y;
    const f32 t4 = uHuman::mScrCapsuleTop.z;
    getScrCollisionPtr()->mCap.p0.x = uHuman::mScrCapsuleUnder.x;
    getScrCollisionPtr()->mCap.p0.y = t0;
    getScrCollisionPtr()->mCap.p0.z = t1;
    getScrCollisionPtr()->mCap.p0.pad_ = 0.0f;
    getScrCollisionPtr()->mCap.p1.x = t2;
    getScrCollisionPtr()->mCap.p1.y = t3;
    getScrCollisionPtr()->mCap.p1.z = t4;
    getScrCollisionPtr()->mCap.p1.pad_ = 0.0f;
    getScrCollisionPtr()->mCap.r = 30.0f;
}

void uHuman::involvedCondition(u32 condition, bool isCatch, u8 type, cShlConditionInfo coninfo) {
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    u32 count = 1;
    if (!isCatch) {
        if (type == 0) {
            for (u32 i = 0; i < 31; i++) {
                if ((condition & (1 << i)) == count) {
                    if (getOcdCtrlPtr() != nullptr) {
                        getOcdCtrlPtr()->reqOcdChargeClear(nObjCondition::OCD_BAD_TYPE_INIT + i);
                    }
                    if (isAbnormalConditionActive(nObjCondition::OCD_BAD_TYPE_INIT + i)) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 520, this, this, 2);
                        recoverAbnormalCondition(nObjCondition::OCD_BAD_TYPE_INIT + i);
                    }
                }
                count += count;
            }
        } else if (type == 1) {
            for (u32 i = 0; i < 27; i++) {
                if ((condition & (1 << i)) == count) {
                    if (isAbnormalConditionActive(nObjCondition::OCD_GOOD_TYPE_INIT + i)) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 520, this, this, 2);
                        recoverAbnormalCondition(nObjCondition::OCD_GOOD_TYPE_INIT + i);
                    }
                }
                count += count;
            }
        } else {
            for (u32 i = 0; i < 9; i++) {
                if ((condition & (1 << i)) == count) {
                    if (isAbnormalConditionActive(nObjCondition::OCD_HUMAN_TYPE_INIT + i)) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 520, this, this, 2);
                        recoverAbnormalCondition(nObjCondition::OCD_HUMAN_TYPE_INIT + i);
                    }
                }
                count += count;
            }
        }
    } else {
        if (type == 0) {
            for (u32 i = 0; i < 31; i++) {
                if ((condition & (1 << i)) == count) {
                    if (!coninfo.mIsSetActiveTime) {
                        catchAbnormalCondition(nObjCondition::OCD_BAD_TYPE_INIT + i, nObjCondition::OCD_REASON_HIT, 60.0f, false);
                    } else {
                        catchAbnormalCondition(nObjCondition::OCD_BAD_TYPE_INIT + i, coninfo.mActiveTime, nObjCondition::OCD_REASON_HIT, 60.0f, false, coninfo.mBoostLv);
                    }
                    u32 OcdUID = nObjCondition::OCD_BAD_TYPE_INIT + i;
                    if (getOcdCtrlPtr() != nullptr) {
                        getOcdCtrlPtr()->callbackHitShlCondition_Catch(OcdUID, &coninfo);
                    }
                }
                count += count;
            }
        } else if (type == 1) {
            for (u32 i = 0; i < 27; i++) {
                if ((condition & (1 << i)) == count) {
                    if (!coninfo.mIsSetActiveTime) {
                        catchAbnormalCondition(nObjCondition::OCD_GOOD_TYPE_INIT + i, nObjCondition::OCD_REASON_HIT, 60.0f, false);
                    } else {
                        catchAbnormalCondition(nObjCondition::OCD_GOOD_TYPE_INIT + i, coninfo.mActiveTime, nObjCondition::OCD_REASON_HIT, 60.0f, false, coninfo.mBoostLv);
                    }
                    u32 OcdUID = nObjCondition::OCD_GOOD_TYPE_INIT + i;
                    if (getOcdCtrlPtr() != nullptr) {
                        getOcdCtrlPtr()->callbackHitShlCondition_Catch(OcdUID, &coninfo);
                    }
                }
                count += count;
            }
        } else {
            for (u32 i = 0; i < 9; i++) {
                if ((condition & (1 << i)) == count) {
                    u32 OcdUID = nObjCondition::OCD_HUMAN_TYPE_INIT + i;
                    if (OcdUID == nObjCondition::OCD_HUMAN_ELEMENT_COVER) {
                        if (getOcdCtrlPtr() != nullptr) {
                            if (getOcdCtrlPtr()->isOcdActive(OcdUID)) {
                                cOcdStatusParam* pOcdParam = getOcdCtrlPtr()->getStatusParam(OcdUID);
                                if (pOcdParam != nullptr) {
                                    if (pOcdParam->getActiveTime() < coninfo.mActiveTime) {
                                        pOcdParam->setActiveTime(coninfo.mActiveTime);
                                        pOcdParam->setActiveTimeMax(coninfo.mActiveTime);
                                    }
                                }
                            } else {
                                if (!coninfo.mIsSetActiveTime) {
                                    catchAbnormalCondition(OcdUID, nObjCondition::OCD_REASON_HIT, 60.0f, false);
                                } else {
                                    catchAbnormalCondition(OcdUID, coninfo.mActiveTime, nObjCondition::OCD_REASON_HIT, 60.0f, false, coninfo.mBoostLv);
                                }
                            }
                        }
                    } else {
                        if (!coninfo.mIsSetActiveTime) {
                            catchAbnormalCondition(OcdUID, nObjCondition::OCD_REASON_HIT, 60.0f, false);
                        } else {
                            catchAbnormalCondition(OcdUID, coninfo.mActiveTime, nObjCondition::OCD_REASON_HIT, 60.0f, false, coninfo.mBoostLv);
                        }
                    }
                    if (getOcdCtrlPtr() != nullptr) {
                        getOcdCtrlPtr()->callbackHitShlCondition_Catch(OcdUID, &coninfo);
                    }
                }
                count += count;
            }
        }
    }
}

bool uHuman::requestThrowItem(u32 id, MT_CTSTR uid) {
    if (mpItemThrow != nullptr) {
        return mpItemThrow->requestThrowItem(id, uid);
    } else {
        return false;
    }
}

bool uHuman::isItemMode() const {
    if (mpItemThrow != nullptr) {
        return mpItemThrow->isItemMode();
    } else {
        return false;
    }
}

void uHuman::onItemMode() {
    if (mpItemThrow == nullptr) {
        return;
    }
    mpItemThrow->mIsItemMode = true;
}

void uHuman::offItemMode() {
    if (mpItemThrow == nullptr) {
        return;
    }
    mpItemThrow->offItemMode();
}

uModel* uHuman::getItemModel() const {
    if (mpItemThrow != nullptr) {
        return mpItemThrow->getItemModel();
    } else {
        return nullptr;
    }
}

MT_CTSTR uHuman::getNowThrowItemUId() const {
    if (mpItemThrow != nullptr) {
        return mpItemThrow->getNowThrowItemUId();
    } else {
        return "";
    }
}

MT_CTSTR uHuman::getThrowItemUId() const {
    if (mpItemThrow != nullptr) {
        return mpItemThrow->getThrowItemUId();
    } else {
        return "";
    }
}

u32 uHuman::getThrowItemId() const {
    if (mpItemThrow != nullptr) {
        return mpItemThrow->getThrowItemId();
    } else {
        return 0;
    }
}

void uHuman::changeCommandItemTbl() {
    if (mpItemThrow == nullptr) {
        return;
    }
    mpItemThrow->changeCommandItemTbl();
}

void uHuman::releaseItemModel() {
    if (mpItemThrow == nullptr) {
        return;
    }
    mpItemThrow->releaseItemModel();
}

void uHuman::setThrowItemId(u32 itemID) {
    if (mpItemThrow == nullptr) {
        return;
    }
    mpItemThrow->mThrowItemId = itemID;
}

void uHuman::createItemOmModel() {
    if (mpItemThrow == nullptr) {
        return;
    }
    mpItemThrow->createItemOmModel();
}

void uHuman::moveInstantDie() {
    if (mInstantDieRno != 2) {
        if (mInstantDieRno == 1) {
            mInstantDieRno = 2;
            if (mpTransparencyCtrl != nullptr) {
                mpTransparencyCtrl->startChangeTrp(0.0f, 15.0f);
            }
            sGame::getInstance()->fadeOut(15.0f, 0u);
        } else {
            if (mInstantDieRno == 0) {
                if (!mIsInstantDeathFall) {
                    if (mIsInstantDeath) {
                        startInstantDie();
                    }
                }
            }
        }
    } else {
        if (sGame::getInstance()->isFadeEnd()) {
            setSafePosDie();
            sGame::getInstance()->fadeIn(15.0f, 0u);
            static_cast<sCameraExt*>(sCamera::getInstance())->resetFallinstantdeath();
        }
    }
}

void uHuman::moveHugeble() {
    if (this->uDDOModel::mIsPlayer) {
        if (mHugebleRno != 3) {
            if (mHugebleRno == 2) {
                if (sGame::getInstance()->isFadeEnd()) {
                    setSafePosDown();
                    sGame::getInstance()->fadeIn(15.0f, 0u);
                    sQuestManagerExt::getInstance()->notifyHugeble();
                }
            } else {
                if (mHugebleRno == 1) {
                    mHugebleRno = 2;
                    if (mpTransparencyCtrl != nullptr) {
                        mpTransparencyCtrl->startChangeTrp(0.0f, 15.0f);
                    }
                    sGame::getInstance()->fadeOut(15.0f, 0u);
                }
            }
        } else {
            setSafePosDown();
        }
    } else {
        if (mHugebleRno == 1) {
            setSafePosDown();
        }
    }
}

void uHuman::moveGoldWarp() {
    if (mGoldWarpRno == 2) {
        if (sGame::getInstance()->isFadeEnd()) {
            setSafePosDown();
            sGame::getInstance()->fadeIn(15.0f, 0u);
            mGoldWarpRno = 0;
            static_cast<sCameraExt*>(sCamera::getInstance())->resetFallinstantdeath();
        }
    } else {
        if (mGoldWarpRno == 1) {
            mGoldWarpRno = 2;
            if (mpTransparencyCtrl != nullptr) {
                mpTransparencyCtrl->startChangeTrp(0.0f, 15.0f);
            }
            sGame::getInstance()->fadeOut(15.0f, 0u);
        }
    }
}

void uHuman::moveInsuranceWarp() {
    u32 actNo = getActMgrPtr()->getActionNo();
    if (mpHugeble != nullptr && mpHugeble->isHugeble()) {
        mInsuranceTimer = 0.0f;
    }
    if (isObjStatusOld(0x8030)) {
        mInsuranceTimer = 0.0f;
    }
    if (actNo == 218 || actNo == 219 || actNo == 220 || actNo == 221 || actNo == 377) {
        mInsuranceTimer = 0.0f;
    }
    switch (getJob()) {
    case nHuman::JOB_ID_02:
        if (actNo == 4139 || actNo == 4140 || actNo == 4117 || actNo == 8217) {
            mInsuranceTimer = 0.0f;
        }
        break;
    case nHuman::JOB_ID_05:
        if (actNo == 8218 || actNo == 8233) {
            mInsuranceTimer = 0.0f;
        }
        break;
    case nHuman::JOB_ID_09:
        if (actNo == 8206) {
            mInsuranceTimer = 0.0f;
        }
        break;
    case nHuman::JOB_ID_08:
        if (actNo == 8195) {
            mInsuranceTimer = 0.0f;
        }
        break;
    default:
        break;
    }
    if (isObjStatus(256)) {
        mInsuranceTimer = 0.0f;
    }
    if (getStateActionPtr()->getStateNo() == 265) {
        mInsuranceTimer = 0.0f;
    }
    if (!getScrCollisionPtr()->mIsHitLand) {
        mInsuranceTimer += getDeltaTime();
    } else if (actNo == 191 || actNo == 193) {
        mInsuranceTimer += getDeltaTime();
    } else {
        mInsuranceTimer = 0.0f;
    }
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isFsmEventPlay()) {
        mInsuranceTimer = 0.0f;
    }
    if (getCtrlNpc() != nullptr) {
        if (getCtrlNpc()->isAdjScrOff()) {
            mInsuranceTimer = 0.0f;
        }
    }
    if (getScrCollisionPtr() != nullptr) {
        if (!getScrCollisionPtr()->mIsEnableFall) {
            mInsuranceTimer = 0.0f;
        }
    }
    if (mInsuranceTimer >= 300.0f) {
        setSafePosFootWork();
        mInsuranceTimer = 0.0f;
    }
}

void uHuman::setSafePosDie() {
    if (isMaster()) {
        if (this->uDDOModel::mIsPlayer) {
            sGUI* t0 = sGUI::getInstance();
            if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&t0->mCS.mCSection) != 0) {
                    abort();
                }
            }
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 26896) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 26896)) | 1;
            if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&t0->mCS.mCSection) != 0) {
                    abort();
                }
            }
            if (getActMgrPtr() != nullptr) {
                if (getActMgrPtr()->checkPriority(nAction::PRIO_DIE_NORMAL, static_cast<cHitInfoAfter*>(nullptr), false)) {
                    requestVanishEffect(false);
                    resetPos(getSafePos());
                    if (mpTransparencyCtrl != nullptr) {
                        mpTransparencyCtrl->startChangeTrp(0.0f, 1.0f, 15.0f);
                    }
                    if (mGuardComponent.mpActionRequest != nullptr) {
                        if (getOcdCtrlPtr()->isOcdActive(4106u)) {
                            getActionRequestPtr()->mDamageAction = 114;
                            getActionRequestPtr()->mDamageActionReq = 114;
                        } else {
                            if (getOcdCtrlPtr()->isOcdActive(4107u)) {
                                getActionRequestPtr()->mDamageAction = 115;
                                getActionRequestPtr()->mDamageActionReq = 115;
                            } else {
                                if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                                    getActionRequestPtr()->mDamageAction = 389;
                                    getActionRequestPtr()->mDamageActionReq = 389;
                                } else {
                                    getActionRequestPtr()->mDamageAction = 23;
                                    getActionRequestPtr()->mDamageActionReq = 23;
                                }
                            }
                        }
                    }
                    mIsInstantDeath = false;
                    mIsInstantDeathFall = false;
                    mInstantDeathFallTimer = 0.0f;
                    mInstantDieRno = 0;
                    mHugebleRno = 0;
                    initHugeble();
                }
            } else {
                requestVanishEffect(false);
                resetPos(getSafePos());
                if (mpTransparencyCtrl != nullptr) {
                    mpTransparencyCtrl->startChangeTrp(0.0f, 1.0f, 15.0f);
                }
                if (mGuardComponent.mpActionRequest != nullptr) {
                    if (getOcdCtrlPtr()->isOcdActive(4106u)) {
                        getActionRequestPtr()->mDamageAction = 114;
                        getActionRequestPtr()->mDamageActionReq = 114;
                    } else {
                        if (getOcdCtrlPtr()->isOcdActive(4107u)) {
                            getActionRequestPtr()->mDamageAction = 115;
                            getActionRequestPtr()->mDamageActionReq = 115;
                        } else {
                            if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                                getActionRequestPtr()->mDamageAction = 389;
                                getActionRequestPtr()->mDamageActionReq = 389;
                            } else {
                                getActionRequestPtr()->mDamageAction = 23;
                                getActionRequestPtr()->mDamageActionReq = 23;
                            }
                        }
                    }
                }
                mIsInstantDeath = false;
                mIsInstantDeathFall = false;
                mInstantDeathFallTimer = 0.0f;
                mInstantDieRno = 0;
                mHugebleRno = 0;
                initHugeble();
            }
        } else {
            if (getActMgrPtr() != nullptr) {
                if (getActMgrPtr()->checkPriority(nAction::PRIO_DIE_NORMAL, static_cast<cHitInfoAfter*>(nullptr), false)) {
                    requestVanishEffect(false);
                    resetPos(getSafePos());
                    if (mpTransparencyCtrl != nullptr) {
                        mpTransparencyCtrl->startChangeTrp(0.0f, 1.0f, 15.0f);
                    }
                    if (mGuardComponent.mpActionRequest != nullptr) {
                        if (getOcdCtrlPtr()->isOcdActive(4106u)) {
                            getActionRequestPtr()->mDamageAction = 114;
                            getActionRequestPtr()->mDamageActionReq = 114;
                        } else {
                            if (getOcdCtrlPtr()->isOcdActive(4107u)) {
                                getActionRequestPtr()->mDamageAction = 115;
                                getActionRequestPtr()->mDamageActionReq = 115;
                            } else {
                                if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                                    getActionRequestPtr()->mDamageAction = 389;
                                    getActionRequestPtr()->mDamageActionReq = 389;
                                } else {
                                    getActionRequestPtr()->mDamageAction = 23;
                                    getActionRequestPtr()->mDamageActionReq = 23;
                                }
                            }
                        }
                    }
                    mIsInstantDeath = false;
                    mIsInstantDeathFall = false;
                    mInstantDeathFallTimer = 0.0f;
                    mInstantDieRno = 0;
                    mHugebleRno = 0;
                    initHugeble();
                }
            } else {
                requestVanishEffect(false);
                resetPos(getSafePos());
                if (mpTransparencyCtrl != nullptr) {
                    mpTransparencyCtrl->startChangeTrp(0.0f, 1.0f, 15.0f);
                }
                if (mGuardComponent.mpActionRequest != nullptr) {
                    if (getOcdCtrlPtr()->isOcdActive(4106u)) {
                        getActionRequestPtr()->mDamageAction = 114;
                        getActionRequestPtr()->mDamageActionReq = 114;
                    } else {
                        if (getOcdCtrlPtr()->isOcdActive(4107u)) {
                            getActionRequestPtr()->mDamageAction = 115;
                            getActionRequestPtr()->mDamageActionReq = 115;
                        } else {
                            if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                                getActionRequestPtr()->mDamageAction = 389;
                                getActionRequestPtr()->mDamageActionReq = 389;
                            } else {
                                getActionRequestPtr()->mDamageAction = 23;
                                getActionRequestPtr()->mDamageActionReq = 23;
                            }
                        }
                    }
                }
                mIsInstantDeath = false;
                mIsInstantDeathFall = false;
                mInstantDeathFallTimer = 0.0f;
                mInstantDieRno = 0;
                mHugebleRno = 0;
                initHugeble();
            }
        }
    } else {
        if (getActMgrPtr() != nullptr) {
            if (getActMgrPtr()->checkPriority(nAction::PRIO_DIE_NORMAL, static_cast<cHitInfoAfter*>(nullptr), false)) {
                requestVanishEffect(false);
                resetPos(getSafePos());
                if (mpTransparencyCtrl != nullptr) {
                    mpTransparencyCtrl->startChangeTrp(0.0f, 1.0f, 15.0f);
                }
                if (mGuardComponent.mpActionRequest != nullptr) {
                    if (getOcdCtrlPtr()->isOcdActive(4106u)) {
                        getActionRequestPtr()->mDamageAction = 114;
                        getActionRequestPtr()->mDamageActionReq = 114;
                    } else {
                        if (getOcdCtrlPtr()->isOcdActive(4107u)) {
                            getActionRequestPtr()->mDamageAction = 115;
                            getActionRequestPtr()->mDamageActionReq = 115;
                        } else {
                            if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                                getActionRequestPtr()->mDamageAction = 389;
                                getActionRequestPtr()->mDamageActionReq = 389;
                            } else {
                                getActionRequestPtr()->mDamageAction = 23;
                                getActionRequestPtr()->mDamageActionReq = 23;
                            }
                        }
                    }
                }
                mIsInstantDeath = false;
                mIsInstantDeathFall = false;
                mInstantDeathFallTimer = 0.0f;
                mInstantDieRno = 0;
                mHugebleRno = 0;
                initHugeble();
            }
        } else {
            requestVanishEffect(false);
            resetPos(getSafePos());
            if (mpTransparencyCtrl != nullptr) {
                mpTransparencyCtrl->startChangeTrp(0.0f, 1.0f, 15.0f);
            }
            if (mGuardComponent.mpActionRequest != nullptr) {
                if (getOcdCtrlPtr()->isOcdActive(4106u)) {
                    getActionRequestPtr()->mDamageAction = 114;
                    getActionRequestPtr()->mDamageActionReq = 114;
                } else {
                    if (getOcdCtrlPtr()->isOcdActive(4107u)) {
                        getActionRequestPtr()->mDamageAction = 115;
                        getActionRequestPtr()->mDamageActionReq = 115;
                    } else {
                        if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                            getActionRequestPtr()->mDamageAction = 389;
                            getActionRequestPtr()->mDamageActionReq = 389;
                        } else {
                            getActionRequestPtr()->mDamageAction = 23;
                            getActionRequestPtr()->mDamageActionReq = 23;
                        }
                    }
                }
            }
            mIsInstantDeath = false;
            mIsInstantDeathFall = false;
            mInstantDeathFallTimer = 0.0f;
            mInstantDieRno = 0;
            mHugebleRno = 0;
            initHugeble();
        }
    }
}

__attribute__((weak)) void uHuman::setSafePosDown() {
    DDON_STUB("uHuman::setSafePosDown")
    /* stub */
}

void uHuman::checkDeadConsistency() {
    if (sArea::getInstance() != nullptr) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            return;
        }
    }
    u64 v2_1;
    if (isDead()) {
        u32 t0 = getActMgrPtr()->getActionNo();
        if ((t0 - 3u) > 1u) {
            if (t0 != 7) {
                if (t0 != 164) {
                    u32 t1 = getActMgrPtr()->getActionNo();
                    if ((mObjStatus & 8352ul) == 0) {
                        if (t1 > 2u) {
                            return;
                        }
                    }
                    v2_1 = mObjStatus;
                    goto region_c79fc0;
                }
            }
        }
        v2_1 = mObjStatus;
    } else {
        return;
    }
    region_c79fc0:;
    if ((v2_1 & 1ul) != 0) {
        if (getOcdCtrlPtr()->isOcdActive(4106u)) {
            getActionRequestPtr()->mDamageAction = 112;
            getActionRequestPtr()->mDamageActionReq = 112;
        } else {
            if (getOcdCtrlPtr()->isOcdActive(4107u)) {
                getActionRequestPtr()->mDamageAction = 113;
                getActionRequestPtr()->mDamageActionReq = 113;
            } else {
                if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                    getActionRequestPtr()->mDamageAction = 388;
                    getActionRequestPtr()->mDamageActionReq = 388;
                } else {
                    getActionRequestPtr()->mDamageAction = 22;
                    getActionRequestPtr()->mDamageActionReq = 22;
                }
            }
        }
    } else {
        getActionRequestPtr()->mDamageAction = 139;
        getActionRequestPtr()->mDamageActionReq = 139;
    }
}

void uHuman::checkStaminaOut() {
    cContextPlayerInfo* pPlInfo = getContextPlayerInfo();
    u32 v0_0;
    if (getActMgrPtr() == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = getActMgrPtr()->getActionNo();
    }
    if (pPlInfo != nullptr) {
        if (0.0f >= pPlInfo->mBaseInfo.mStamina_pri) {
            if ((mObjStatus & 2ul) == 0) {
                goto region_c7a159;
            } else {
                if (!mIsLandActJudge) {
                    if (v0_0 != 17) {
                        goto region_c7a159;
                    }
                }
            }
            getActionRequestPtr()->mLandAction = 28;
            if (mpKeyCommand != nullptr) {
                if (mpKeyCommand->isActive()) {
                    mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_ACT);
                }
            }
            region_c7a159:;
            mStopStaminaRecoverFlg = true;
        }
    }
    if (mStopStaminaRecoverFlg) {
        if ((mObjStatus & 2ul) == 0) {
            if (nHumanActUtility::cheakSequence(*this, 0u, 1u, static_cast<MOT_TYPE>(mIsBowAim))) {
                if (mpKeyCommand != nullptr) {
                    if (mpKeyCommand->isActive()) {
                        if (!isInvolveOCDAction()) {
                            mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
                        }
                    }
                }
            } else {
                if (!isInvolveOCDAction()) {
                    goto region_c7a1da;
                }
            }
        } else {
            goto region_c7a1da;
        }
    } else {
        goto region_c7a1da;
    }
    mStopStaminaRecoverFlg = false;
    region_c7a1da:;
    if (isDead()) {
        mStopStaminaRecoverFlg = false;
    } else {
        if (mStopStaminaRecoverFlg) {
            mStaminaCtrl.mSleepRecover = true;
        }
    }
}

__attribute__((weak)) void uHuman::moveBaphometWarp() {
    DDON_STUB("uHuman::moveBaphometWarp")
    /* stub */
}

__attribute__((weak)) void uHuman::moveCliffFallCheck() {
    DDON_STUB("uHuman::moveCliffFallCheck")
    /* stub */
}

void uHuman::updateEnchantColInfo() {
    if (mEnchaColUidListIndex < mEnchaColUidListBottom) {
        s32 i;
        if (mEnchaColUidListIndex <= -1) {
            i = mEnchaColUidListBottom;
        } else {
            for (int i0_0 = 0;;) {
                f32 t0 = mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantIntervalTime;
                if (t0 > 0.0f) {
                    f32 t1 = mDeltaTime;
                    mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantIntervalTime = t0 - t1;
                    if (0.0f > mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantIntervalTime) {
                        mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantIntervalTime = 0.0f;
                    }
                }
                bool t2 = mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantArea;
                mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantAreaOld = t2;
                mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantArea = false;
                if (!t2) {
                    mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mCanReEnchant = true;
                }
                if (i0_0 < mEnchaColUidListIndex) {
                    i0_0 = i0_0 + 1;
                } else {
                    break;
                }
            }
            i = mEnchaColUidListBottom;
        }
        if (i <= 15) {
            for (s32 v4_0 = i;;) {
                f32 t3 = mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantIntervalTime;
                if (t3 > 0.0f) {
                    f32 t4 = mDeltaTime;
                    mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantIntervalTime = t3 - t4;
                    if (0.0f > mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantIntervalTime) {
                        mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantIntervalTime = 0.0f;
                    }
                }
                bool t5 = mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantArea;
                mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantAreaOld = t5;
                mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantArea = false;
                if (!t5) {
                    mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mCanReEnchant = true;
                }
                if ((v4_0 + 1) != 16) {
                    v4_0 += 1;
                } else {
                    break;
                }
            }
        }
    } else {
        for (s32 v7_1 = mEnchaColUidListIndex;;) {
            f32 t6 = mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantIntervalTime;
            if (t6 > 0.0f) {
                f32 t7 = mDeltaTime;
                mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantIntervalTime = t6 - t7;
                if (0.0f > mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantIntervalTime) {
                    mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantIntervalTime = 0.0f;
                }
            }
            bool t8 = mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantArea;
            mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantAreaOld = t8;
            mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantArea = false;
            if (!t8) {
                mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mCanReEnchant = true;
            }
            if (mEnchaColUidListBottom < v7_1) {
                v7_1 += -1;
            } else {
                break;
            }
        }
    }
}

bool uHuman::registerEnchantUid(u32 uid, f32 interval_time) {
    u32 index = 0xffffffff;
    if (mEnchaColUidListIndex < mEnchaColUidListBottom) {
        for (s32 i = 0; i <= mEnchaColUidListIndex; i++) {
            if (mEnchantColList[i].mEnchantColUID == uid) {
                index = i;
            }
        }
        for (s32 i = mEnchaColUidListBottom; i < 16; i++) {
            if (mEnchantColList[i].mEnchantColUID == uid) {
                index = i;
            }
        }
    } else {
        for (s32 i = mEnchaColUidListIndex; i >= mEnchaColUidListBottom; i--) {
            if (mEnchantColList[i].mEnchantColUID == uid) {
                index = i;
            }
        }
    }
    if (index != 0xffffffff) {
        if (mEnchantColList[index].mEnchantIntervalTime < 0.0f) {
            return false;
        }
        mEnchantColList[index].mEnchantArea = true;
        if (mEnchantColList[index].mEnchantIntervalTime > 0.0f) {
            return false;
        }
        if (mEnchantColList[index].mCanReEnchant) {
            mEnchantColList[index].mEnchantIntervalTime = interval_time;
            mEnchantColList[index].mCanReEnchant = false;
            return true;
        }
        return false;
    }
    mEnchantColList[mEnchaColUidListIndex].mEnchantColUID = uid;
    mEnchantColList[mEnchaColUidListIndex].mEnchantIntervalTime = interval_time;
    mEnchantColList[mEnchaColUidListIndex].mEnchantArea = true;
    mEnchantColList[mEnchaColUidListIndex].mEnchantAreaOld = false;
    mEnchantColList[mEnchaColUidListIndex].mCanReEnchant = false;
    mEnchaColUidListIndex++;
    if (mEnchaColUidListIndex >= 16) {
        mEnchaColUidListIndex = 0;
    }
    if (mEnchaColUidListIndex == mEnchaColUidListBottom) {
        mEnchaColUidListBottom++;
        if (mEnchaColUidListBottom >= 16) {
            mEnchaColUidListBottom = 0;
        }
    }
    return true;
}

void uHuman::updateCircleBit() {
    mActiveCircleCount[0] = getActiveShiftCircleValue(nShlBase::SHL_ID_JOB04_CIRCLE_SHIFT_HEAL);
    mActiveCircleCount[1] = getActiveShiftCircleValue(nShlBase::SHL_ID_JOB04_CIRCLE_SHIFT_SAINT);
    mActiveCircleCount[2] = getActiveShiftCircleValue(nShlBase::SHL_ID_JOB04_CIRCLE_SHIFT_ATTACK);
    mActiveCircleCount[3] = getActiveShiftCircleValue(nShlBase::SHL_ID_JOB04_CIRCLE_SHIFT_DEFENCE);
    mActiveCircleCount[4] = getActiveShiftCircleValue(nShlBase::SHL_ID_JOB04_CIRCLE_SHIFT_IRON);
    mActiveCircleCount[5] = getActiveShiftCircleValue(nShlBase::SHL_ID_JOB04_CIRCLE_SHIFT_SOLACE);
    mActiveCircleCount[6] = 0;
    mActiveCircleCount[0] += getActiveShiftCircleValue(nShlBase::SHL_ID_JOB10_CS07_CONST);
    mActiveCircleCount[3] += getActiveShiftCircleValue(nShlBase::SHL_ID_JOB10_CS07_CONST);
    u32 boost_num = getActiveShiftCircleValue(nShlBase::SHL_ID_JOB10_CS07_CONST_BOOST);
    mActiveCircleCount[0] += boost_num;
    mActiveCircleCount[2] += boost_num;
    mActiveCircleCount[3] += boost_num;
    mActiveCircleCount[7] = getActiveShiftCircleValue(nShlBase::SHL_ID_JOB10_SUP_LIMIT_BREAK);
    if (mActiveCircleCount[7] != 0) {
        requestOutline(3);
        if (getInvincibleCtrlPtr() != nullptr) {
            getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_NO_OCD_NOT_CURE);
        }
        if (mpOcdImuneEftHand == nullptr) {
            rEffectProvider* pEpv = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
            sEffectExt::EfcParam param;
            rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(7, 1);
            if (pProParam != nullptr) {
                param.setParent(this, pProParam->getJointNo());
            }
            mpOcdImuneEftHand = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 7, 1, param, this);
        }
    } else {
        if (mpOcdImuneEftHand != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpOcdImuneEftHand, 1);
            mpOcdImuneEftHand = nullptr;
        }
    }
    if (mIsJob10HarfOcdImn) {
        requestOutline(8);
    }
    bool isAlloff = false;
    for (u32 i = 0; i < 8; i++) {
        if ((cheackActiveCircleBit(i) && !mIsActiveBitEffect[i]) || (!cheackActiveCircleBit(i) && mIsActiveBitEffect[i])) {
            for (u32 j = 0; j < 8; j++) {
                switch (j) {
                case 0:
                    killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_HEAL);
                    break;
                case 1:
                    killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_SAINT);
                    break;
                case 2:
                    killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_ATTACK);
                    break;
                case 3:
                    killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_DEFENCE);
                    break;
                case 4:
                    killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_IRON);
                    break;
                case 5:
                    killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_SOLACE);
                    break;
                case 6:
                    killCircleBit(nShlBase::SHL_ID_JOB10_SHIFT_BIT_STAMINA);
                    break;
                }
                mIsActiveBitEffect[j] = false;
                isAlloff = true;
            }
            break;
        }
    }
    bool flg = false;
    mIsEnableAnyBits = false;
    for (u32 i = 0; i < 8; i++) {
        if (cheackActiveCircleBit(i)) {
            if (!mIsActiveBitEffect[i]) {
                reqCircleBitShell(i);
                mIsActiveBitEffect[i] = true;
            }
            if (i < 2) {
                flg = true;
            }
            mIsEnableAnyBits = true;
        } else if (mIsActiveBitEffect[i]) {
            switch (i) {
            case 0:
                killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_HEAL);
                break;
            case 1:
                killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_SAINT);
                break;
            case 2:
                killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_ATTACK);
                break;
            case 3:
                killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_DEFENCE);
                break;
            case 4:
                killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_IRON);
                break;
            case 5:
                killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_SOLACE);
                break;
            case 6:
                killCircleBit(nShlBase::SHL_ID_JOB10_SHIFT_BIT_STAMINA);
                break;
            }
            mIsActiveBitEffect[i] = false;
            isAlloff = true;
        }
    }
    if (flg) {
        if (!mIsActiveBitRangeEffect) {
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mConstUId = getUnitParam();
            info.mConstJoint = 2;
            info.mIsConst = true;
            info.mPos = MtVector3::Zero;
            info.mShotGroup = 11;
            info.mShotIndex = 5;
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_COMMON_SHL);
            getShlShotCtrlPtr()->requestShotShell(info, false);
            mIsActiveBitRangeEffect = true;
        }
    } else {
        if (mIsActiveBitRangeEffect) {
            killCircleBit(nShlBase::SHL_ID_JOB04_SHIFT_BIT_RANGE);
            mIsActiveBitRangeEffect = false;
        }
    }
    if (mIsEnableAnyBits && !mIsEnableAnyBitsOld) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpMotionSe->getRequest(0), 241, this, this, -1);
    }
    if (isAlloff && mIsEnableAnyBitsOld) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpMotionSe->getRequest(0), 240, this, this, -1);
    }
    mIsEnableAnyBitsOld = mIsEnableAnyBits;
}

void uHuman::killCircleBit(u32 id) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(static_cast<nShlBase::SHL_ID>(id), &shl_array, this);
    if (shl_array.length() != 0) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            if (shl_array[i]->getTarget() != nullptr) {
                if (getUnitParam() == shl_array[i]->getTarget()->getUnitParam()) {
                    shl_array[i]->kill();
                }
            }
        }
    }
}

void uHuman::reqCircleBitShell(u8 type) {
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mTargetUId = getUnitParam();
    info.mPos = MtVector3::Zero;
    switch (type) {
    case 0:
        info.mShotGroup = 11;
        info.mShotIndex = 0;
        break;
    case 1:
        info.mShotGroup = 11;
        info.mShotIndex = 1;
        break;
    case 2:
        info.mShotGroup = 11;
        info.mShotIndex = 2;
        break;
    case 3:
        info.mShotGroup = 11;
        info.mShotIndex = 3;
        break;
    case 4:
        info.mShotGroup = 11;
        info.mShotIndex = 4;
        break;
    case 5:
        info.mShotGroup = 11;
        info.mShotIndex = 6;
        break;
    case 6:
        info.mShotGroup = 16;
        info.mShotIndex = 0;
        break;
    default:
        return;
    }
    info.setShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    info.addShotSts(cpShlShotCtrl::SHL_NET_STS_COMMON_SHL);
    getShlShotCtrlPtr()->requestShotShell(info, false);
}

u32 uHuman::getActiveShiftCircleValue(u32 id) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(static_cast<nShlBase::SHL_ID>(id), &shl_array, nullptr);
    u32 count = 0;
    if (shl_array.length() != 0) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            if (shl_array[i]->getTarget() != nullptr) {
                if (getUnitParam() == shl_array[i]->getTarget()->getUnitParam()) {
                    count++;
                }
            }
        }
    }
    return count;
}

void uHuman::checkLadder(uDDOModel* pLadder, u16 uid) {
    {
        bool isCheack = false;
        u32 nowAct = getActMgrPtr()->getActionNo();
        if (pLadder == nullptr || !pLadder->isEnable()) {
            isCheack = true;
        }
        isCheack = isObjStatus(8) || isCheack;
        isCheack = isObjStatus(8192) || isCheack;
        isCheack = isObjStatus(4) || isCheack;
        isCheack = isObjStatus(64) || isCheack;
        isCheack = isBringOM() || isCheack;
        isCheack = isNpc() || isCheack;
                if (!isMaster() || isCheack) {
            return;
        }
    }
    u32 nowAct = getActMgrPtr()->getActionNo();
    const f32 MAX_RAD = 1.5f;
    const f32 CHECK_DISTANCE = 40.0f;
    MtVector3 vec = pLadder->mPos - mPos;
    switch (uid) {
    case 3: {
        if (pLadder->isOmModel() && nowAct == nHuman::ACT_CLIMB_LADDER_LOOP) {
            uOmModel* pOm = static_cast<uOmModel*>(pLadder);
            cpOmLadder* pCmp = pOm->getOmLadder();
            MtVector3 tpos = pOm->getWorldPos();
            u32 realHeight = pCmp->mHeight * 100.0f + 90.0f;
            MtVector3 tdir = pOm->mQuat.getDirection();
            MtVector2 tr = nDDOMath::calcRotateVec2(MtVector2(tdir.x, tdir.z), -1.57079637f);
            MtVector2 tl = nDDOMath::calcRotateVec2(MtVector2(tdir.x, tdir.z), 1.57079637f);
            tr *= 25.0f;
            tl *= 25.0f;
            MtVector3 rightPos(tpos.x + tr.x, tpos.y + realHeight, tpos.z + tr.y);
            MtVector3 leftPos(tpos.x + tl.x, tpos.y + realHeight, tpos.z + tl.y);
            uModel::Joint* pRightJoint = getJointFromNo(8);
            uModel::Joint* pLeftJoint = getJointFromNo(12);
            f32 tDistance = MtMath::absf(realHeight - MtMath::absf(mWmat.m[3].y - pLadder->mWmat.m[3].y));
            f32 rightDistance = MtMath::absf(realHeight - MtMath::absf(pRightJoint->getWorldPos().y - pLadder->mWmat.m[3].y));
            f32 leftDistance = MtMath::absf(realHeight - MtMath::absf(pLeftJoint->getWorldPos().y - pLadder->mWmat.m[3].y));
            if (tDistance < 300.0f) {
                if (rightDistance < 40.0f) {
                    f32 BlendRate = 1.0f - rightDistance / 40.0f;
                    requestIK(nIKCtrl::R_ARM, rightPos, BlendRate);
                }
                if (leftDistance < 40.0f) {
                    f32 BlendRate = 1.0f - leftDistance / 40.0f;
                    requestIK(nIKCtrl::L_ARM, leftPos, BlendRate);
                }
            }
        }
        if (getStateActionPtr()->getStateNo() == cState::STATE_CLIMB_LADDER && nowAct == nHuman::ACT_STEP_UP_LADDER) {
            MtVector3 checkVec = getWorldPos();
            checkVec += getWorldMatrix(-1).m[2].normalize() * 150.0f;
            checkVec.y += 300.0f;
            const MtRayY ray(checkVec, -1.0f);
            sCollision::TriangleInfo info;
            sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
            param.setCollisionTarget(1, 0x20070101, 1, true);
            if (sCollision::getInstance()->findIntersection(ray, info, param)) {
                if (MtMath::absf(info.hit_pos.y - mWmat.m[3].y) < 95.0f) {
                    setTarget(pLadder);
                    getActionRequestPtr()->requestAction(nHuman::ACT_GETOFF_LADDER_SUMMIT);
                }
            }
        }
        if (getInputPtr()->mMoveInfo.type != 0) {
            MtVector3 stickVec = getInputPtr()->mMoveInfo.dir;
            MtVector3 distanceDir = vec.normalizeFast();
            distanceDir.y = 0.0f;
            f32 cos = stickVec.innerProduct(distanceDir) / (stickVec.length() * distanceDir.length());
            f32 rad = nDDOMath::dd_acos(cos);
            if (getStateActionPtr()->getStateNo() != cState::STATE_CLIMB_LADDER && nowAct != nHuman::ACT_GETOFF_LADDER_SUMMIT && nowAct != nHuman::ACT_JUMP_LADDER && nowAct != nHuman::ACT_STEP_UP_LADDER) {
                MtVector3 tmypos = getWorldPos();
                MtVector3 ttarpos = pLadder->getWorldPos();
                tmypos.y = 0.0f;
                ttarpos.y = 0.0f;
                if ((tmypos - ttarpos).length() < CHECK_DISTANCE * 2.0f) {
                    if (rad < MAX_RAD && nowAct != nHuman::ACT_CATCH_LADDER_TOP) {
                        if ((mObjStatus & 0x22) == 0) {
                            setTarget(pLadder);
                            getActionRequestPtr()->requestAction(nHuman::ACT_CATCH_LADDER_TOP);
                        }
                    }
                }
            } else if (getStateActionPtr()->getStateNo() == cState::STATE_CLIMB_LADDER) {
                if (getInputPtr()->mMoveInfo.lvLY > 0.0f && nowAct != nHuman::ACT_CATCH_LADDER_TOP && nowAct != nHuman::ACT_GETOFF_LADDER && nowAct != nHuman::ACT_GETOFF_LADDER_SUMMIT && nowAct != nHuman::ACT_JUMP_LADDER) {
                    MtVector3 checkVec = getWorldPos();
                    checkVec += getWorldMatrix(-1).m[2].normalize() * 150.0f;
                    checkVec.y += 300.0f;
                    const MtRayY ray(checkVec, -1.0f);
                    sCollision::TriangleInfo info;
                    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                    param.setCollisionTarget(1, 0x20070101, 1, true);
                    if (sCollision::getInstance()->findIntersection(ray, info, param)) {
                        if (MtMath::absf(info.hit_pos.y - mWmat.m[3].y) < 75.0f) {
                            setTarget(pLadder);
                            getActionRequestPtr()->requestAction(nHuman::ACT_GETOFF_LADDER_SUMMIT);
                        }
                    }
                }
            }
        }
        break;
    }
    case 4: {
        if (getInputPtr()->mMoveInfo.type != 0) {
            MtVector3 stickVec = getInputPtr()->mMoveInfo.dir;
            MtVector3 distanceDir = vec.normalizeFast();
            f32 cos = stickVec.innerProduct(distanceDir) / (stickVec.length() * distanceDir.length());
            f32 rad = nDDOMath::dd_acos(cos);
            if (getStateActionPtr()->getStateNo() != cState::STATE_CLIMB_LADDER && nowAct != nHuman::ACT_GETOFF_LADDER && nowAct != nHuman::ACT_JUMP_LADDER && nowAct != nHuman::ACT_SLIDE_LADDER_END) {
                MtVector3 tmypos = getWorldPos();
                MtVector3 ttarpos = pLadder->getWorldPos();
                tmypos.y = 0.0f;
                ttarpos.y = 0.0f;
                if ((tmypos - ttarpos).length() < CHECK_DISTANCE && rad < MAX_RAD) {
                    setTarget(pLadder);
                    getActionRequestPtr()->requestAction(nHuman::ACT_CATCH_LADDER_BOT);
                }
            } else if (getStateActionPtr()->getStateNo() == cState::STATE_CLIMB_LADDER) {
                if (getInputPtr()->mMoveInfo.lvLY < 0.0f && nowAct != nHuman::ACT_CATCH_LADDER_BOT && nowAct != nHuman::ACT_GETOFF_LADDER && nowAct != nHuman::ACT_SLIDE_LADDER && nowAct != nHuman::ACT_SLIDE_LADDER_END && nowAct != nHuman::ACT_JUMP_LADDER) {
                    MtVector3 checkVec = getWorldPos();
                    checkVec += getWorldMatrix(-1).m[2].normalize() * -150.0f;
                    checkVec.y += 300.0f;
                    const MtRayY ray(checkVec, -1.0f);
                    sCollision::TriangleInfo info;
                    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                    param.setCollisionTarget(1, 0x20070101, 1, true);
                    if (sCollision::getInstance()->findIntersection(ray, info, param)) {
                        if (info.hit_pos.y - mWmat.m[3].y > -33.0f) {
                            setTarget(pLadder);
                            getActionRequestPtr()->requestAction(nHuman::ACT_GETOFF_LADDER);
                        }
                    }
                }
            }
        }
        if (getStateActionPtr()->getStateNo() == cState::STATE_CLIMB_LADDER && nowAct == nHuman::ACT_SLIDE_LADDER) {
            setTarget(pLadder);
            getActionRequestPtr()->requestAction(nHuman::ACT_SLIDE_LADDER_END);
        }
        break;
    }
    case 5: {
        if (getInputPtr()->mMoveInfo.type != 0) {
            MtVector3 stickVec = getInputPtr()->mMoveInfo.dir;
            MtVector3 distanceDir = vec.normalizeFast();
            f32 cos = stickVec.innerProduct(distanceDir) / (stickVec.length() * distanceDir.length());
            f32 rad = nDDOMath::dd_acos(cos);
            if (getStateActionPtr()->getStateNo() != cState::STATE_CLIMB_LADDER && nowAct != nHuman::ACT_SLIDE_LADDER_END && nowAct != nHuman::ACT_JUMP_LADDER && rad < MAX_RAD) {
                if (isObjStatus(2)) {
                    MtVector3 tmypos = getWorldPos();
                    MtVector3 ttarpos = pLadder->getWorldPos();
                    tmypos.y = 0.0f;
                    ttarpos.y = 0.0f;
                    if ((tmypos - ttarpos).length() < CHECK_DISTANCE) {
                        setTarget(pLadder);
                        getActionRequestPtr()->requestAction(nHuman::ACT_AIR_CATCH_LADDER);
                    }
                }
            }
        }
        break;
    }
    default:
        break;
    }
}

void uHuman::requestJustEffect() {
    if (!isMaster() || !mIsPlayer) {
        return;
    }
    
    sEffectExt::EfcParam param;
    param.setParent(this, -1);
    rEffectProvider* t3 = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(t3, 3, 6, param, this);
}

void uHuman::setShellBloodOrb(const MtVector3& pos) {
    alignas(cpShlShotCtrl::cShlShotReqInfo) unsigned char t1[sizeof(cpShlShotCtrl::cShlShotReqInfo)];
    // workaround
    cpShlShotCtrl::cShlShotReqInfo& info = *new (t1) cpShlShotCtrl::cShlShotReqInfo;
    info.mPos = pos;
    info.mDirection = MtVector3::AxisY;
    info.mTargetUId = getUnitParam();
    info.mLockOnIndex = 0;
    info.mShotGroup = 13;
    info.mShotIndex = 0;
    // workaround
    *reinterpret_cast<s32*>(t1 + 0xc4) = cpShlShotCtrl::SHL_NET_STS_COMMON_SHL;
    getShlShotCtrlPtr()->requestShotShell(info, false);
}

bool uHuman::checkOcdActConsistency(u32 ocdId) {
    if (isDead()) {
        return false;
    }
    
    bool isActSet = false;
    u32 actNo = getActMgrPtr()->getActionNo();
    if (actNo == nHuman::ACT_WALK || actNo == nHuman::ACT_RUN || actNo == nHuman::ACT_DASH) {
        isActSet = true;
    } else {
        isActSet = isFootWork();
    }
    
    if (isObjStatus(8192u) && (mObjStatus & 2u) == 0) {
        isActSet = true;
    } else if (__builtin_expect((mObjStatus & 128u) != 0, false)) {
        isActSet = true;
    }
    if (!isActSet) {
        return false;
    }
    
    u32 ocdActNo = static_cast<u32>(-1);
    switch (ocdId) {
    case nObjCondition::OCD_BAD_SLEEP:
        ocdActNo = nHuman::ACT_SLEEP;
        break;
    case nObjCondition::OCD_BAD_FAINT:
        ocdActNo = nHuman::ACT_STUN;
        break;
    case nObjCondition::OCD_BAD_STONE:
    case nObjCondition::OCD_BAD_GOLD:
        ocdActNo = nHuman::ACT_STONE;
        break;
    case nObjCondition::OCD_BAD_SPREAD:
        ocdActNo = nHuman::ACT_SPREAD;
        break;
    default:
        break;
    }
    if (ocdActNo != static_cast<u32>(-1)) {
        getActionRequestPtr()->setDamageAction(ocdActNo);
        getActionRequestPtr()->mDamageActionReq = ocdActNo;
    }
    return true;
}

__attribute__((weak)) void uHuman::setTouch(uDDOModel* pUnit, bool isTouchSave) {
    DDON_STUB("uHuman::setTouch")
    /* stub */
}

void uHuman::setPawnTalkTouch(uDDOModel* pReqOwner) {
    if (pReqOwner == nullptr) {
        return;
    }
    pReqOwner->mpTouchTarget = static_cast<uDDOModel*>(this);
    size_t t0 = mTouchedArray.mBufferPt;
    if (static_cast<unsigned int>(t0) <= 7) {
        mTouchedArray.mBufferPt = t0 + 1ul;
        mTouchedArray.mBuffer[t0] = pReqOwner;
    }
}

f32 uHuman::getCliffPivotOffsetY() {
    return 217.0f + (-180.0f + (mpCharacterEdit->getHeightScale() * 180.0f));
}

f32 uHuman::getWallClimbPivotOffsetY() {
    return 100.0f + (-180.0f + (mpCharacterEdit->getHeightScale() * 180.0f));
}

f32 uHuman::getHeightScaleRate() {
    if ((-180.0f + (mpCharacterEdit->getHeightScale() * 180.0f)) > 0.0f) {
        return (-180.0f + (mpCharacterEdit->getHeightScale() * 180.0f)) / 30.0f;
    } else {
        if (0.0f > (-180.0f + (mpCharacterEdit->getHeightScale() * 180.0f))) {
            return (-180.0f + (mpCharacterEdit->getHeightScale() * 180.0f)) / 40.0f;
        } else {
            return 0.0f;
        }
    }
}

f32 uHuman::getHeightScaleValue() {
    return -180.0f + (mpCharacterEdit->getHeightScale() * 180.0f);
}

void uHuman::callLevelUpDraw(u32 level) {
    sEffectExt::EfcParam param;
    param.setParent(this, -1);
    sEffectExt* t2 = static_cast<sEffectExt*>(sEffect::getInstance());
    t2->setEffect(t2->getCommonEPV(sEffectExt::COMMON_EPV_TYPE_00), 1, 3, param, this);
    requestOutline(sEffectExt::OUTLINE_LV_UP);
}

void uHuman::setEndDieAction() {
    switch (static_cast<unsigned int>(getStateLivePtr()->getStateNo() - 512)) {
        case 0:
        {
            if (getOcdCtrlPtr()->isOcdActive(4106u)) {
                getActionRequestPtr()->mEndAction = 112;
            } else {
                if (getOcdCtrlPtr()->isOcdActive(4107u)) {
                    getActionRequestPtr()->mEndAction = 113;
                } else {
                    if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                        getActionRequestPtr()->mEndAction = 388;
                    } else {
                        getActionRequestPtr()->mEndAction = 106;
                    }
                }
            }
            break;
        }
        case 1:
        {
            getActionRequestPtr()->mEndAction = 107;
            break;
        }
        case 2:
        {
            getActionRequestPtr()->mEndAction = 111;
            break;
        }
        case 3:
        {
            getActionRequestPtr()->mEndAction = 116;
            break;
        }
        default:
        {
            if (!getOcdCtrlPtr()->isOcdActive(4106u)) {
                if (!getOcdCtrlPtr()->isOcdActive(4107u)) {
                    if (getOcdCtrlPtr()->isOcdActive(4126u)) {
                        getActionRequestPtr()->mEndAction = 388;
                    } else {
                        getActionRequestPtr()->mEndAction = 106;
                    }
                } else {
                    getActionRequestPtr()->mEndAction = 113;
                }
            } else {
                getActionRequestPtr()->mEndAction = 112;
            }
            break;
        }
    }
}

void uHuman::requestHumanHighPriorityAction(u32 actNo) {
    if (isMaster()) {
        if (this->uDDOModel::mIsPlayer) {
            mAutoRunInfo.mIsActive = false;
            mAutoRunInfo.mIsTranseRequest = false;
            mAutoRunInfo.mIsRequesetTimer = 0.0f;
            mAutoRunInfo.mpTarget = nullptr;
        }
    }
    getActionRequestPtr()->mHighPriorityActionReq = actNo;
}

__attribute__((weak)) bool uHuman::isClosePosCheck() {
    DDON_STUB("uHuman::isClosePosCheck")
    return {};
}

__attribute__((weak)) bool uHuman::getForwardLeg() {
    DDON_STUB("uHuman::getForwardLeg")
    return {};
}

void uHuman::LeadToInvincible() {
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isTrainingRoomStage() && !mIsHumanEnemy) {
        mGuardComponent.mpInvincibleCtrl->addInvType(nObjCollision::INV_TYPE_TRAINING_ROOM);
    }
    if (sQuestManagerExt::getInstance()->isCycleContentsPlayNowResult()) {
        if (!mIsInvi && !sFlag::getInstance()->chkFlag_SystemFix(14)) {
            sFlag::getInstance()->setFlagOn_SystemFix(14);
            mIsInvi = !mIsInvi;
        }
        addInvType(nObjCollision::INV_TYPE_NO_DAMAGE_NO_SE_NO_EFF);
    } else if (mIsInvi) {
        sFlag::getInstance()->setFlagOff_SystemFix(14);
        mIsInvi = !mIsInvi;
    }
}

u32 uHuman::convertJobCommonMotion(u32 motNo, bool isBattle) {
    if (isBattle && !cContextInterface::isCustomWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(1))) {
        return motNo;
    }
    return (getMotionInfo(motNo | 768u) == nullptr) ? motNo : (motNo | 768u);
}

bool uHuman::isEventEndWaitSet() {
    if (isDead()) {
        return false;
    } else {
        s32 stateNo = getStateActionPtr()->getStateNo();
        if (static_cast<unsigned int>(stateNo - 259) <= 15) {
            if (((32773u >> (static_cast<unsigned int>(stateNo - 259) & 31)) & 1u) == 0) {
                if (!getOcdCtrlPtr()->isOcdActive(4100u)) {
                    if (!getOcdCtrlPtr()->isOcdActive(4099u)) {
                        if (!getOcdCtrlPtr()->isOcdActive(4106u)) {
                            if (!getOcdCtrlPtr()->isOcdActive(4107u) && !getOcdCtrlPtr()->isOcdActive(4108u)) {
                                bool t0 = getOcdCtrlPtr()->isOcdActive(4109u);
                                return !t0;
                            }
                        }
                    }
                }
            }
        } else {
            if (!getOcdCtrlPtr()->isOcdActive(4100u)) {
                if (!getOcdCtrlPtr()->isOcdActive(4099u)) {
                    if (!getOcdCtrlPtr()->isOcdActive(4106u)) {
                        if (!getOcdCtrlPtr()->isOcdActive(4107u) && !getOcdCtrlPtr()->isOcdActive(4108u)) {
                            bool t0 = getOcdCtrlPtr()->isOcdActive(4109u);
                            return !t0;
                        }
                    }
                }
            }
        }
        return false;
    }
}

bool uHuman::isEventBusy() const {
    if (!sFlag::getInstance()->isHumanEventBusy()) {
        if ((sArea::getInstance()->mpArea[2] != nullptr) && static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
            return true;
        }
        return false;
    } else {
        return true;
    }
}

bool uHuman::isBowUpActUpdate() {
    return static_cast<bool>(cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) & 1u);
}

nHumanBow::stNetData uHuman::popBowUpNetData() {
    u32 flag = getContextInterface().getBowNetUpdateFlag();
    flag &= ~0x41u;
    getContextInterface().setBowNetUpdateFlag(flag);
    return getContextInterface().popBowUpNetData();
}

void uHuman::pushBowUpNetData(const nHumanBow::stNetData& d) {
    u32 flag = cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    if (d.mIsFirstFrame) {
        cContextInterface::setBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, flag | 65u);
    } else {
        cContextInterface::setBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, flag | 1u);
    }
    cContextInterface::pushBowUpNetData(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, d);
}

bool uHuman::isBowLowActUpdate() {
    return static_cast<bool>((cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) & 2u) >> 1);
}

nHumanBow::stNetData uHuman::popBowLowNetData() {
    u32 flag = getContextInterface().getBowNetUpdateFlag();
    flag &= ~0x82u;
    getContextInterface().setBowNetUpdateFlag(flag);
    return getContextInterface().popBowLowNetData();
}

void uHuman::pushBowLowNetData(const nHumanBow::stNetData& d) {
    u32 flag = cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    if (d.mIsFirstFrame) {
        cContextInterface::setBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, flag | 130u);
    } else {
        cContextInterface::setBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, flag | 2u);
    }
    cContextInterface::pushBowLowNetData(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, d);
}

bool uHuman::isBowPeriodUpdate() {
    return static_cast<bool>((cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) & 4u) >> 2);
}

nHumanBow::stNetData uHuman::popBowPeriodNetData() {
    u32 flag = getContextInterface().getBowNetUpdateFlag();
    flag &= ~0x4u;
    getContextInterface().setBowNetUpdateFlag(flag);
    return getContextInterface().popBowPeriodNetData();
}

void uHuman::pushBowPeriodNetData(const nHumanBow::stNetData& d) {
    u32 flag = cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    cContextInterface::setBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, flag | 4u);
    cContextInterface::pushBowPeriodNetData(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, d);
}

const MtVector3& uHuman::getBowNetAimPos() {
    return cContextInterface::getBowNetAimPos(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

void uHuman::setBowNetAimPos(const MtVector3& pos) {
    cContextInterface::setBowNetAimPos(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pos);
}

bool uHuman::checkCndCliffHang() {
    return mIsCliffHang;
}

void uHuman::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        if (isMaster()) {
            if (this->uDDOModel::mIsPlayer) {
                if (mpBakeJoint != nullptr) {
                    if (mpBakeJoint->isBaked()) {
                        if (mpBakeJoint != nullptr) {
                            if ((mDDOModelFlag & 1u) != 0) {
                                if (1.0f > mTransparency) {
                                    mDissolveEnable = 1;
                                } else {
                                    mDissolveEnable = 0;
                                }
                                mpBakeJoint->drawBake(pDraw);
                            }
                        } else {
                            this->uDDOModel::draw(pDraw);
                        }
                    } else {
                        this->uDDOModel::draw(pDraw);
                    }
                } else {
                    this->uDDOModel::draw(pDraw);
                }
            }
        }
    } else {
        if (mpBakeJoint != nullptr) {
            if (mpBakeJoint->isBaked()) {
                if (mpBakeJoint != nullptr) {
                    if ((mDDOModelFlag & 1u) != 0) {
                        if (1.0f > mTransparency) {
                            mDissolveEnable = 1;
                        } else {
                            mDissolveEnable = 0;
                        }
                        mpBakeJoint->drawBake(pDraw);
                    }
                } else {
                    this->uDDOModel::draw(pDraw);
                }
            } else {
                this->uDDOModel::draw(pDraw);
            }
        } else {
            this->uDDOModel::draw(pDraw);
        }
    }
}

bool uHuman::checkSupJob10InParty() {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_OCD_REDIST_AURA, &shl_array, nullptr);
    u32 count = 0;
    for (u32 i = 0; i < shl_array.length(); i++) {
        if (shl_array[i]->getTarget() != nullptr) {
            if (getUnitParam() == shl_array[i]->getTarget()->getUnitParam()) {
                count++;
            }
        }
    }
    mIsJob10HarfOcdImn = count != 0;
    return count != 0;
}

bool uHuman::isBakeWep() const {
    if (mpContextPlayerInfo != nullptr) {
        return mpContextPlayerInfo->mCurrentJob_pri == 9;
    } else {
        return false;
    }
}

s32 uHuman::getBakeWepEnchantEffecyJoint() const {
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri != 9) {
            return -1;
        } else {
            return 12;
        }
    } else {
        return -1;
    }
}

void uHuman::updateBakeWepEnchant() {
    if (!isBakeWep()) {
        return;
    }
    if (!isBaked()) {
        return;
    }
    if (mFlgBakeWepEnchantFinish) {
        return;
    }
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    bool is_enchant = false;
    for (u32 i = 8193u; i < 8198u; i++) {
        if (!getOcdCtrlPtr()->isOcdActive(i)) {
            continue;
        }
        cOcdBase* pOcdBase = getOcdCtrlPtr()->getObjCondition(i);
        if (pOcdBase == nullptr) {
            continue;
        }
        if (!pOcdBase->isKindOf(cOcdEnchant::DTI)) {
            continue;
        }
        cOcdEnchant* pOcdEnchant = static_cast<cOcdEnchant*>(pOcdBase);
        pOcdEnchant->setupEnchantBakeWep();
        is_enchant = true;
    }
    if (!is_enchant) {
        setBakeWepEnchantFinish(true);
    }
}

__attribute__((weak)) void uHuman::updateAwakeningBracelet() {
    DDON_STUB("uHuman::updateAwakeningBracelet")
    /* stub */
}

bool uHuman::isAwakeningActive(nDDOModel::AWAKENING_BRACELET_TYPE type) {
    return (type & mAwakeningBraceletType) != 0;
}

void uHuman::setDeadEffect() {
    if (mpDeadEffect != nullptr) {
        return;
    }
    
    rEffectProvider* pEpv = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
    sEffectExt::EfcParam param;
    param.setParent(this, -1);
    mpDeadEffect = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 6, 0, param, this);
}

void uHuman::endDeadEffect() {
    if (mpDeadEffect == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpDeadEffect, 4u);
    mpDeadEffect = nullptr;
}

void uHuman::updateDeadEffectPos() {
    if (mpDeadEffect != nullptr) {
        MtTypedArray<uEffectExt> ar;
        static_cast<sEffectExt*>(sEffect::getInstance())->getEffect(mpDeadEffect, &ar);
        for (u32 i = 0; i < ar.length(); i++) {
            uEffectExt* pefc = ar.at(i);
            pefc->setPos(getWorldPos());
        }
    }
}

void uHuman::requestCraftEnchantMode(uDDOModel* pTarget, bool isForceMain) {
    if (pTarget->mpDDMrlMgr == nullptr) {
        return;
    }
    
    uHuman* pHOwner = this;
    uControl* pCtrl = pHOwner->getCtrl();
    uWeapon* Main00 = pHOwner->mpEquip->getWeapon(cpEquip::WEAPON_MAIN);
    uWeapon* Main02 = pHOwner->mpEquip->getWeapon(cpEquip::WEAPON_MAIN2);
    bool isMain = true;
    if (!isForceMain) {
        isMain = (Main00 == pTarget) | (Main02 == pTarget);
    }
    
    if (pCtrl == nullptr) {
        return;
    }
    cContextInstHm* pContext = static_cast<cContextInstHm*>(pCtrl->getContextInst());
    if (pContext == nullptr) {
        return;
    }
    
    cEquipData EquipData = cContextInterface::getContextEquipConst(pContext);
    EquipData.attachCraftEnchantElement(pTarget, isMain);
}

void uHuman::connectCraftEnchantMode() {
    if (mpJob03 == nullptr) {
        return;
    }
    if (mpJob03->mpArrowMod == nullptr) {
        return;
    }
    requestCraftEnchantMode(static_cast<uDDOModel*>(mpJob03->mpArrowMod), true);
}

void uHuman::checkCheatAddVelocity() {
    if (!isMaster()) {
        if (isMaster()) {
            if (this->uDDOModel::mIsPawn) {
                u32 actNo = getActMgrPtr()->getActionNo();
                if (actNo != 3) {
                    if (actNo != 7) {
                        if (actNo == 4) {
                            if (sArea::getInstance() == nullptr) {
                                if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 0.0f) {
                                    if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                        mCheckCheatAddVelTime = 0.0f;
                                    } else {
                                        mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                    }
                                }
                            } else {
                                if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                                    static_cast<sAreaExt*>(sArea::getInstance())->isField();
                                    if (isSafeZone()) {
                                        if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 17.0f) {
                                            if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                                mCheckCheatAddVelTime = 0.0f;
                                            } else {
                                                mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                            }
                                        }
                                    } else {
                                        if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 13.0f) {
                                            if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                                mCheckCheatAddVelTime = 0.0f;
                                            } else {
                                                mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                            }
                                        }
                                    }
                                } else {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 17.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (sArea::getInstance() != nullptr) {
                            if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                                if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                    if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                        mCheckCheatAddVelTime = 0.0f;
                                    } else {
                                        mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                    }
                                }
                            } else {
                                if (isSafeZone()) {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                } else {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 25.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (isSafeZone()) {
                                if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                    if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                        mCheckCheatAddVelTime = 0.0f;
                                    } else {
                                        mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                    }
                                }
                            } else {
                                if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 25.0f) {
                                    if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                        mCheckCheatAddVelTime = 0.0f;
                                    } else {
                                        mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 6.0f) {
                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                            mCheckCheatAddVelTime = 0.0f;
                        } else {
                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                        }
                    }
                }
            }
        }
    } else {
        if (!this->uDDOModel::mIsPlayer) {
            if (isMaster()) {
                if (this->uDDOModel::mIsPawn) {
                    u32 actNo = getActMgrPtr()->getActionNo();
                    if (actNo != 3) {
                        if (actNo != 7) {
                            if (actNo == 4) {
                                if (sArea::getInstance() == nullptr) {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 0.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                } else {
                                    if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                                        static_cast<sAreaExt*>(sArea::getInstance())->isField();
                                        if (isSafeZone()) {
                                            if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 17.0f) {
                                                if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                                    mCheckCheatAddVelTime = 0.0f;
                                                } else {
                                                    mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                                }
                                            }
                                        } else {
                                            if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 13.0f) {
                                                if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                                    mCheckCheatAddVelTime = 0.0f;
                                                } else {
                                                    mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                                }
                                            }
                                        }
                                    } else {
                                        if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 17.0f) {
                                            if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                                mCheckCheatAddVelTime = 0.0f;
                                            } else {
                                                mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (sArea::getInstance() != nullptr) {
                                if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                } else {
                                    if (isSafeZone()) {
                                        if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                            if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                                mCheckCheatAddVelTime = 0.0f;
                                            } else {
                                                mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                            }
                                        }
                                    } else {
                                        if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 25.0f) {
                                            if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                                mCheckCheatAddVelTime = 0.0f;
                                            } else {
                                                mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (isSafeZone()) {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                } else {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 25.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 6.0f) {
                            if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                mCheckCheatAddVelTime = 0.0f;
                            } else {
                                mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                            }
                        }
                    }
                }
            }
        } else {
            u32 actNo = getActMgrPtr()->getActionNo();
            if (actNo != 3) {
                if (actNo != 7) {
                    if (actNo == 4) {
                        if (sArea::getInstance() == nullptr) {
                            if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 0.0f) {
                                if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                    mCheckCheatAddVelTime = 0.0f;
                                } else {
                                    mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                }
                            }
                        } else {
                            if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                                static_cast<sAreaExt*>(sArea::getInstance())->isField();
                                if (isSafeZone()) {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 17.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                } else {
                                    if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 13.0f) {
                                        if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                            mCheckCheatAddVelTime = 0.0f;
                                        } else {
                                            mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                        }
                                    }
                                }
                            } else {
                                if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 17.0f) {
                                    if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                        mCheckCheatAddVelTime = 0.0f;
                                    } else {
                                        mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (sArea::getInstance() != nullptr) {
                        if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                            if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                    mCheckCheatAddVelTime = 0.0f;
                                } else {
                                    mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                }
                            }
                        } else {
                            if (isSafeZone()) {
                                if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                    if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                        mCheckCheatAddVelTime = 0.0f;
                                    } else {
                                        mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                    }
                                }
                            } else {
                                if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 25.0f) {
                                    if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                        mCheckCheatAddVelTime = 0.0f;
                                    } else {
                                        mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                    }
                                }
                            }
                        }
                    } else {
                        if (isSafeZone()) {
                            if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 29.0f) {
                                if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                    mCheckCheatAddVelTime = 0.0f;
                                } else {
                                    mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                }
                            }
                        } else {
                            if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 25.0f) {
                                if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                                    mCheckCheatAddVelTime = 0.0f;
                                } else {
                                    mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                                }
                            }
                        }
                    }
                }
            } else {
                if (__builtin_sqrtf((0.0f + (mVelocity.x * mVelocity.x)) + (mVelocity.z * mVelocity.z)) > 6.0f) {
                    if ((getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime) >= 300.0f) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(15));
                        mCheckCheatAddVelTime = 0.0f;
                    } else {
                        mCheckCheatAddVelTime = getCheckCheatAddVelTime() + sMain::getInstance()->mDeltaTime;
                    }
                }
            }
        }
    }
}

void uHuman::checkCheatChageBefore() {
    if (isMaster()) {
        if (this->uDDOModel::mIsPlayer) {
            goto region_c76ebc;
        }
    }
    if (!isMaster()) {
        return;
    }
    if (!this->uDDOModel::mIsPawn) {
        return;
    }
    region_c76ebc:;
    cpChargeCtrl* v3_4;
    u8 v3_9;
    u8 v3_10;
    f32 v3_12;
    if (!getChargeCtrlPtr()->isCharging()) {
        return;
    } else {
        if (getChargeCtrlPtr()->mIsPoseCharge) {
            return;
        } else {
            f32 t0 = getCheckCheatChageNow_Gi();
            v3_9 = getChargeCtrlPtr()->mNowChargeLevel;
            v3_10 = getChargeCtrlPtr()->mMaxChargeLevel;
            if (v3_9 >= v3_10) {
                v3_4 = getChargeCtrlPtr();
                v3_12 = t0;
            } else {
                v3_12 = t0 + (getChargeCtrlPtr()->getChargeSpeedHosei() * (getChargeCtrlPtr()->mChargeSpeed_Gi[v3_9] * mDeltaTime));
                v3_4 = getChargeCtrlPtr();
            }
        }
    }
    float v4_12;
    if (v3_12 > v3_4->mChargeMax_Gi[v3_9]) {
        if (v3_9 < v3_10) {
            v4_12 = 0.0f;
        } else {
            v4_12 = v3_4->mChargeMax_Gi[v3_9];
        }
    } else {
        v4_12 = v3_12;
    }
    mCheckCheatChageNow_Gi = v4_12;
}

void uHuman::checkCheatChageUpdateAfter() {
    if (isMaster()) {
        unsigned char t1 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8040);
        if (this->uDDOModel::mIsPlayer) {
            f32 t5 = mCheckCheatChargeInterval;
            if (0.0f >= t5) {
                cpChargeCtrl* t8 = getChargeCtrlPtr();
                bool t9 = t8->isCharging();
                if (t9) {
                    u8 t10 = t8->mNowChargeLevel;
                    f32 real = t8->mCharge_Gi[t10];
                    f32 t11 = mCheckCheatChageNow_Gi;
                    if (real > t11) {
                        mCheckCheatChargeInterval = 1800.0f;
                        sNetwork* t12 = sNetwork::getInstance();
                        cNetGameServer* t13 = static_cast<sNetworkExt*>(t12)->getGameServer();
                        cContextPlayerInfo* t14 = mpContextPlayerInfo;
                        if (t14 == nullptr) {
                            cpActionManager* t16 = getActMgrPtr();
                            u32 t17 = t16->getActionNo();
                            t13->reportCheat(static_cast<u8>(17), 0u, 255u, t17);
                            cpChargeCtrl* t19 = getChargeCtrlPtr();
                            float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                            float t21 = 3.0f;
                            if (t20 >= t21) {
                                mCheckCheatChargeInterval = 1800.0f;
                                sNetwork* t22 = sNetwork::getInstance();
                                cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                                cContextPlayerInfo* t24 = mpContextPlayerInfo;
                                if (t24 == nullptr) {
                                    cpActionManager* t26 = getActMgrPtr();
                                    u32 t27 = t26->getActionNo();
                                    t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                    cpChargeCtrl* t29 = getChargeCtrlPtr();
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                } else {
                                    u8 t25 = t24->mCurrentJob_pri;
                                    cpActionManager* t26 = getActMgrPtr();
                                    u32 t27 = t26->getActionNo();
                                    t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                    cpChargeCtrl* t29 = getChargeCtrlPtr();
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                }
                            } else {
                                float t30 = 2.0f;
                                float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                if (t30 >= t31) {
                                    mCheckCheatChargeInterval = 1800.0f;
                                    sNetwork* t32 = sNetwork::getInstance();
                                    cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                    cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                    if (t34 == nullptr) {
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                    } else {
                                        u8 t35 = t34->mCurrentJob_pri;
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                    }
                                }
                            }
                        } else {
                            u8 t15 = t14->mCurrentJob_pri;
                            cpActionManager* t16 = getActMgrPtr();
                            u32 t17 = t16->getActionNo();
                            t13->reportCheat(static_cast<u8>(17), 0u, t15, t17);
                            cpChargeCtrl* t19 = getChargeCtrlPtr();
                            float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                            float t21 = 3.0f;
                            if (t20 >= t21) {
                                mCheckCheatChargeInterval = 1800.0f;
                                sNetwork* t22 = sNetwork::getInstance();
                                cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                                cContextPlayerInfo* t24 = mpContextPlayerInfo;
                                if (t24 == nullptr) {
                                    cpActionManager* t26 = getActMgrPtr();
                                    u32 t27 = t26->getActionNo();
                                    t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                    cpChargeCtrl* t29 = getChargeCtrlPtr();
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                } else {
                                    u8 t25 = t24->mCurrentJob_pri;
                                    cpActionManager* t26 = getActMgrPtr();
                                    u32 t27 = t26->getActionNo();
                                    t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                    cpChargeCtrl* t29 = getChargeCtrlPtr();
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                }
                            } else {
                                float t30 = 2.0f;
                                float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                if (t30 >= t31) {
                                    mCheckCheatChargeInterval = 1800.0f;
                                    sNetwork* t32 = sNetwork::getInstance();
                                    cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                    cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                    if (t34 == nullptr) {
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                    } else {
                                        u8 t35 = t34->mCurrentJob_pri;
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                    }
                                }
                            }
                        }
                    } else {
                        float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                        float t21 = 3.0f;
                        if (t20 >= t21) {
                            mCheckCheatChargeInterval = 1800.0f;
                            sNetwork* t22 = sNetwork::getInstance();
                            cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                            cContextPlayerInfo* t24 = mpContextPlayerInfo;
                            if (t24 == nullptr) {
                                cpActionManager* t26 = getActMgrPtr();
                                u32 t27 = t26->getActionNo();
                                t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                cpChargeCtrl* t29 = getChargeCtrlPtr();
                                float t30 = 2.0f;
                                float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                if (t30 >= t31) {
                                    mCheckCheatChargeInterval = 1800.0f;
                                    sNetwork* t32 = sNetwork::getInstance();
                                    cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                    cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                    if (t34 == nullptr) {
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                    } else {
                                        u8 t35 = t34->mCurrentJob_pri;
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                    }
                                }
                            } else {
                                u8 t25 = t24->mCurrentJob_pri;
                                cpActionManager* t26 = getActMgrPtr();
                                u32 t27 = t26->getActionNo();
                                t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                cpChargeCtrl* t29 = getChargeCtrlPtr();
                                float t30 = 2.0f;
                                float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                if (t30 >= t31) {
                                    mCheckCheatChargeInterval = 1800.0f;
                                    sNetwork* t32 = sNetwork::getInstance();
                                    cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                    cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                    if (t34 == nullptr) {
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                    } else {
                                        u8 t35 = t34->mCurrentJob_pri;
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                    }
                                }
                            }
                        } else {
                            float t30 = 2.0f;
                            float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                            if (t30 >= t31) {
                                mCheckCheatChargeInterval = 1800.0f;
                                sNetwork* t32 = sNetwork::getInstance();
                                cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                if (t34 == nullptr) {
                                    cpActionManager* t36 = getActMgrPtr();
                                    u32 t37 = t36->getActionNo();
                                    t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                } else {
                                    u8 t35 = t34->mCurrentJob_pri;
                                    cpActionManager* t36 = getActMgrPtr();
                                    u32 t37 = t36->getActionNo();
                                    t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                }
                            }
                        }
                    }
                }
            } else {
                sMain* t6 = sMain::getInstance();
                f32 t7 = t6->mDeltaTime;
                mCheckCheatChargeInterval = t5 - t7;
            }
        } else {
            bool t2 = isMaster();
            if (t2) {
                unsigned char t4 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8040);
                if (this->uDDOModel::mIsPawn) {
                    f32 t5 = mCheckCheatChargeInterval;
                    if (0.0f >= t5) {
                        cpChargeCtrl* t8 = getChargeCtrlPtr();
                        bool t9 = t8->isCharging();
                        if (t9) {
                            u8 t10 = t8->mNowChargeLevel;
                            f32 real = t8->mCharge_Gi[t10];
                            f32 t11 = mCheckCheatChageNow_Gi;
                            if (real > t11) {
                                mCheckCheatChargeInterval = 1800.0f;
                                sNetwork* t12 = sNetwork::getInstance();
                                cNetGameServer* t13 = static_cast<sNetworkExt*>(t12)->getGameServer();
                                cContextPlayerInfo* t14 = mpContextPlayerInfo;
                                if (t14 == nullptr) {
                                    cpActionManager* t16 = getActMgrPtr();
                                    u32 t17 = t16->getActionNo();
                                    t13->reportCheat(static_cast<u8>(17), 0u, 255u, t17);
                                    cpChargeCtrl* t19 = getChargeCtrlPtr();
                                    float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                                    float t21 = 3.0f;
                                    if (t20 >= t21) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t22 = sNetwork::getInstance();
                                        cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                                        cContextPlayerInfo* t24 = mpContextPlayerInfo;
                                        if (t24 == nullptr) {
                                            cpActionManager* t26 = getActMgrPtr();
                                            u32 t27 = t26->getActionNo();
                                            t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                            cpChargeCtrl* t29 = getChargeCtrlPtr();
                                            float t30 = 2.0f;
                                            float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                            if (t30 >= t31) {
                                                mCheckCheatChargeInterval = 1800.0f;
                                                sNetwork* t32 = sNetwork::getInstance();
                                                cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                                cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                                if (t34 == nullptr) {
                                                    cpActionManager* t36 = getActMgrPtr();
                                                    u32 t37 = t36->getActionNo();
                                                    t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                                } else {
                                                    u8 t35 = t34->mCurrentJob_pri;
                                                    cpActionManager* t36 = getActMgrPtr();
                                                    u32 t37 = t36->getActionNo();
                                                    t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                                }
                                            }
                                        } else {
                                            u8 t25 = t24->mCurrentJob_pri;
                                            cpActionManager* t26 = getActMgrPtr();
                                            u32 t27 = t26->getActionNo();
                                            t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                            cpChargeCtrl* t29 = getChargeCtrlPtr();
                                            float t30 = 2.0f;
                                            float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                            if (t30 >= t31) {
                                                mCheckCheatChargeInterval = 1800.0f;
                                                sNetwork* t32 = sNetwork::getInstance();
                                                cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                                cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                                if (t34 == nullptr) {
                                                    cpActionManager* t36 = getActMgrPtr();
                                                    u32 t37 = t36->getActionNo();
                                                    t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                                } else {
                                                    u8 t35 = t34->mCurrentJob_pri;
                                                    cpActionManager* t36 = getActMgrPtr();
                                                    u32 t37 = t36->getActionNo();
                                                    t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                                }
                                            }
                                        }
                                    } else {
                                        float t30 = 2.0f;
                                        float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                        if (t30 >= t31) {
                                            mCheckCheatChargeInterval = 1800.0f;
                                            sNetwork* t32 = sNetwork::getInstance();
                                            cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                            cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                            if (t34 == nullptr) {
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                            } else {
                                                u8 t35 = t34->mCurrentJob_pri;
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                            }
                                        }
                                    }
                                } else {
                                    u8 t15 = t14->mCurrentJob_pri;
                                    cpActionManager* t16 = getActMgrPtr();
                                    u32 t17 = t16->getActionNo();
                                    t13->reportCheat(static_cast<u8>(17), 0u, t15, t17);
                                    cpChargeCtrl* t19 = getChargeCtrlPtr();
                                    float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                                    float t21 = 3.0f;
                                    if (t20 >= t21) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t22 = sNetwork::getInstance();
                                        cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                                        cContextPlayerInfo* t24 = mpContextPlayerInfo;
                                        if (t24 == nullptr) {
                                            cpActionManager* t26 = getActMgrPtr();
                                            u32 t27 = t26->getActionNo();
                                            t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                            cpChargeCtrl* t29 = getChargeCtrlPtr();
                                            float t30 = 2.0f;
                                            float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                            if (t30 >= t31) {
                                                mCheckCheatChargeInterval = 1800.0f;
                                                sNetwork* t32 = sNetwork::getInstance();
                                                cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                                cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                                if (t34 == nullptr) {
                                                    cpActionManager* t36 = getActMgrPtr();
                                                    u32 t37 = t36->getActionNo();
                                                    t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                                } else {
                                                    u8 t35 = t34->mCurrentJob_pri;
                                                    cpActionManager* t36 = getActMgrPtr();
                                                    u32 t37 = t36->getActionNo();
                                                    t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                                }
                                            }
                                        } else {
                                            u8 t25 = t24->mCurrentJob_pri;
                                            cpActionManager* t26 = getActMgrPtr();
                                            u32 t27 = t26->getActionNo();
                                            t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                            cpChargeCtrl* t29 = getChargeCtrlPtr();
                                            float t30 = 2.0f;
                                            float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                            if (t30 >= t31) {
                                                mCheckCheatChargeInterval = 1800.0f;
                                                sNetwork* t32 = sNetwork::getInstance();
                                                cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                                cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                                if (t34 == nullptr) {
                                                    cpActionManager* t36 = getActMgrPtr();
                                                    u32 t37 = t36->getActionNo();
                                                    t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                                } else {
                                                    u8 t35 = t34->mCurrentJob_pri;
                                                    cpActionManager* t36 = getActMgrPtr();
                                                    u32 t37 = t36->getActionNo();
                                                    t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                                }
                                            }
                                        }
                                    } else {
                                        float t30 = 2.0f;
                                        float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                        if (t30 >= t31) {
                                            mCheckCheatChargeInterval = 1800.0f;
                                            sNetwork* t32 = sNetwork::getInstance();
                                            cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                            cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                            if (t34 == nullptr) {
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                            } else {
                                                u8 t35 = t34->mCurrentJob_pri;
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                            }
                                        }
                                    }
                                }
                            } else {
                                float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                                float t21 = 3.0f;
                                if (t20 >= t21) {
                                    mCheckCheatChargeInterval = 1800.0f;
                                    sNetwork* t22 = sNetwork::getInstance();
                                    cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                                    cContextPlayerInfo* t24 = mpContextPlayerInfo;
                                    if (t24 == nullptr) {
                                        cpActionManager* t26 = getActMgrPtr();
                                        u32 t27 = t26->getActionNo();
                                        t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                        cpChargeCtrl* t29 = getChargeCtrlPtr();
                                        float t30 = 2.0f;
                                        float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                        if (t30 >= t31) {
                                            mCheckCheatChargeInterval = 1800.0f;
                                            sNetwork* t32 = sNetwork::getInstance();
                                            cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                            cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                            if (t34 == nullptr) {
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                            } else {
                                                u8 t35 = t34->mCurrentJob_pri;
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                            }
                                        }
                                    } else {
                                        u8 t25 = t24->mCurrentJob_pri;
                                        cpActionManager* t26 = getActMgrPtr();
                                        u32 t27 = t26->getActionNo();
                                        t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                        cpChargeCtrl* t29 = getChargeCtrlPtr();
                                        float t30 = 2.0f;
                                        float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                        if (t30 >= t31) {
                                            mCheckCheatChargeInterval = 1800.0f;
                                            sNetwork* t32 = sNetwork::getInstance();
                                            cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                            cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                            if (t34 == nullptr) {
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                            } else {
                                                u8 t35 = t34->mCurrentJob_pri;
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                            }
                                        }
                                    }
                                } else {
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        sMain* t6 = sMain::getInstance();
                        f32 t7 = t6->mDeltaTime;
                        mCheckCheatChargeInterval = t5 - t7;
                    }
                }
            }
        }
    } else {
        bool t2 = isMaster();
        if (t2) {
            unsigned char t4 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8040);
            if (this->uDDOModel::mIsPawn) {
                f32 t5 = mCheckCheatChargeInterval;
                if (0.0f >= t5) {
                    cpChargeCtrl* t8 = getChargeCtrlPtr();
                    bool t9 = t8->isCharging();
                    if (t9) {
                        u8 t10 = t8->mNowChargeLevel;
                        f32 real = t8->mCharge_Gi[t10];
                        f32 t11 = mCheckCheatChageNow_Gi;
                        if (real > t11) {
                            mCheckCheatChargeInterval = 1800.0f;
                            sNetwork* t12 = sNetwork::getInstance();
                            cNetGameServer* t13 = static_cast<sNetworkExt*>(t12)->getGameServer();
                            cContextPlayerInfo* t14 = mpContextPlayerInfo;
                            if (t14 == nullptr) {
                                cpActionManager* t16 = getActMgrPtr();
                                u32 t17 = t16->getActionNo();
                                t13->reportCheat(static_cast<u8>(17), 0u, 255u, t17);
                                cpChargeCtrl* t19 = getChargeCtrlPtr();
                                float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                                float t21 = 3.0f;
                                if (t20 >= t21) {
                                    mCheckCheatChargeInterval = 1800.0f;
                                    sNetwork* t22 = sNetwork::getInstance();
                                    cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                                    cContextPlayerInfo* t24 = mpContextPlayerInfo;
                                    if (t24 == nullptr) {
                                        cpActionManager* t26 = getActMgrPtr();
                                        u32 t27 = t26->getActionNo();
                                        t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                        cpChargeCtrl* t29 = getChargeCtrlPtr();
                                        float t30 = 2.0f;
                                        float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                        if (t30 >= t31) {
                                            mCheckCheatChargeInterval = 1800.0f;
                                            sNetwork* t32 = sNetwork::getInstance();
                                            cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                            cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                            if (t34 == nullptr) {
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                            } else {
                                                u8 t35 = t34->mCurrentJob_pri;
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                            }
                                        }
                                    } else {
                                        u8 t25 = t24->mCurrentJob_pri;
                                        cpActionManager* t26 = getActMgrPtr();
                                        u32 t27 = t26->getActionNo();
                                        t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                        cpChargeCtrl* t29 = getChargeCtrlPtr();
                                        float t30 = 2.0f;
                                        float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                        if (t30 >= t31) {
                                            mCheckCheatChargeInterval = 1800.0f;
                                            sNetwork* t32 = sNetwork::getInstance();
                                            cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                            cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                            if (t34 == nullptr) {
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                            } else {
                                                u8 t35 = t34->mCurrentJob_pri;
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                            }
                                        }
                                    }
                                } else {
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                }
                            } else {
                                u8 t15 = t14->mCurrentJob_pri;
                                cpActionManager* t16 = getActMgrPtr();
                                u32 t17 = t16->getActionNo();
                                t13->reportCheat(static_cast<u8>(17), 0u, t15, t17);
                                cpChargeCtrl* t19 = getChargeCtrlPtr();
                                float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                                float t21 = 3.0f;
                                if (t20 >= t21) {
                                    mCheckCheatChargeInterval = 1800.0f;
                                    sNetwork* t22 = sNetwork::getInstance();
                                    cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                                    cContextPlayerInfo* t24 = mpContextPlayerInfo;
                                    if (t24 == nullptr) {
                                        cpActionManager* t26 = getActMgrPtr();
                                        u32 t27 = t26->getActionNo();
                                        t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                        cpChargeCtrl* t29 = getChargeCtrlPtr();
                                        float t30 = 2.0f;
                                        float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                        if (t30 >= t31) {
                                            mCheckCheatChargeInterval = 1800.0f;
                                            sNetwork* t32 = sNetwork::getInstance();
                                            cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                            cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                            if (t34 == nullptr) {
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                            } else {
                                                u8 t35 = t34->mCurrentJob_pri;
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                            }
                                        }
                                    } else {
                                        u8 t25 = t24->mCurrentJob_pri;
                                        cpActionManager* t26 = getActMgrPtr();
                                        u32 t27 = t26->getActionNo();
                                        t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                        cpChargeCtrl* t29 = getChargeCtrlPtr();
                                        float t30 = 2.0f;
                                        float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                        if (t30 >= t31) {
                                            mCheckCheatChargeInterval = 1800.0f;
                                            sNetwork* t32 = sNetwork::getInstance();
                                            cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                            cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                            if (t34 == nullptr) {
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                            } else {
                                                u8 t35 = t34->mCurrentJob_pri;
                                                cpActionManager* t36 = getActMgrPtr();
                                                u32 t37 = t36->getActionNo();
                                                t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                            }
                                        }
                                    }
                                } else {
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                }
                            }
                        } else {
                            float t20 = getChargeCtrlPtr()->mChargeSpeed_Gi[0];
                            float t21 = 3.0f;
                            if (t20 >= t21) {
                                mCheckCheatChargeInterval = 1800.0f;
                                sNetwork* t22 = sNetwork::getInstance();
                                cNetGameServer* t23 = static_cast<sNetworkExt*>(t22)->getGameServer();
                                cContextPlayerInfo* t24 = mpContextPlayerInfo;
                                if (t24 == nullptr) {
                                    cpActionManager* t26 = getActMgrPtr();
                                    u32 t27 = t26->getActionNo();
                                    t23->reportCheat(static_cast<u8>(17), 1u, 255u, t27);
                                    cpChargeCtrl* t29 = getChargeCtrlPtr();
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                } else {
                                    u8 t25 = t24->mCurrentJob_pri;
                                    cpActionManager* t26 = getActMgrPtr();
                                    u32 t27 = t26->getActionNo();
                                    t23->reportCheat(static_cast<u8>(17), 1u, t25, t27);
                                    cpChargeCtrl* t29 = getChargeCtrlPtr();
                                    float t30 = 2.0f;
                                    float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                    if (t30 >= t31) {
                                        mCheckCheatChargeInterval = 1800.0f;
                                        sNetwork* t32 = sNetwork::getInstance();
                                        cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                        cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                        if (t34 == nullptr) {
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                        } else {
                                            u8 t35 = t34->mCurrentJob_pri;
                                            cpActionManager* t36 = getActMgrPtr();
                                            u32 t37 = t36->getActionNo();
                                            t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                        }
                                    }
                                }
                            } else {
                                float t30 = 2.0f;
                                float t31 = getChargeCtrlPtr()->mChargeMax_Gi[0];
                                if (t30 >= t31) {
                                    mCheckCheatChargeInterval = 1800.0f;
                                    sNetwork* t32 = sNetwork::getInstance();
                                    cNetGameServer* t33 = static_cast<sNetworkExt*>(t32)->getGameServer();
                                    cContextPlayerInfo* t34 = mpContextPlayerInfo;
                                    if (t34 == nullptr) {
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, 255u, t37);
                                    } else {
                                        u8 t35 = t34->mCurrentJob_pri;
                                        cpActionManager* t36 = getActMgrPtr();
                                        u32 t37 = t36->getActionNo();
                                        t33->reportCheat(static_cast<u8>(17), 2u, t35, t37);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    sMain* t6 = sMain::getInstance();
                    f32 t7 = t6->mDeltaTime;
                    mCheckCheatChargeInterval = t5 - t7;
                }
            }
        }
    }
}

void uHuman::checkCalcCharge() {
    if (getChargeCtrlPtr()->isCharging()) {
        if (!getChargeCtrlPtr()->mIsPoseCharge) {
            f32 t0 = getCheckCheatChageNow_Gi();
            u8 v0_7 = getChargeCtrlPtr()->mNowChargeLevel;
            u8 v0_8 = getChargeCtrlPtr()->mMaxChargeLevel;
            cpChargeCtrl* v0_4;
            f32 v0_10;
            if (v0_7 >= v0_8) {
                v0_4 = getChargeCtrlPtr();
                v0_10 = t0;
            } else {
                v0_10 = t0 + (getChargeCtrlPtr()->getChargeSpeedHosei() * (getChargeCtrlPtr()->mChargeSpeed_Gi[v0_7] * mDeltaTime));
                v0_4 = getChargeCtrlPtr();
            }
            float v1_10;
            if (v0_10 > v0_4->mChargeMax_Gi[v0_7]) {
                if (v0_7 < v0_8) {
                    v1_10 = 0.0f;
                } else {
                    v1_10 = v0_4->mChargeMax_Gi[v0_7];
                }
            } else {
                v1_10 = v0_10;
            }
            mCheckCheatChageNow_Gi = v1_10;
        }
    }
}

void uHuman::setPawnEscapeInvincible() {
    if (!this->uDDOModel::mIsPawn) {
        return;
    }
    cpPawnThink* pPawnThink = getPawnThinkPtr();
    if (pPawnThink == nullptr) {
        return;
    }
    if (!pPawnThink->isNowEscapeThink()) {
        return;
    }
    f32 inv_time = sAIPawnSys::getInstance()->getPawnPrmF32("ESCAPE_JUMP_INV_TIME", 30.0f);
    if (mInvincibleTime >= inv_time) {
    } else {
        mInvincibleTime = inv_time;
    }
}

void uHuman::requestChangeCS() {
    mCsChangeState = CS_CHANGE_STATE_REQUEST;
}

void uHuman::requestChangeCSSlave(const nHuman::CUSTOM_SKILL_GROUP group) {
    mSlaveReqCSGroup = group;
    mCsChangeState = CS_CHANGE_STATE_REQUEST;
}

void uHuman::requestLoadCSSlave() {
    mCsChangeState = CS_CHANGE_STATE_BEFORE_RELOAD;
}

void uHuman::requestChangeCSGUIPreDisp() {
    mCsChangeGUIState = CS_CHANGE_GUI_STATE_PRE_DISP;
    if (mpContextPlayerInfo == nullptr) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->showHudCustomSkillPallet(mpContextPlayerInfo->getNowCustomSkillGroup());
}

bool uHuman::isCanCsChangeAction() {
    f32 t0 = mPushCsChangeButtonFrame;
    if (mprComParam != nullptr) {
        cAdjustParam* t1 = mprComParam->getData(150u);
        if (t1 != nullptr) {
            return !(t1->mParam > t0);
        } else {
            return !(0.0f > t0);
        }
    } else {
        return !(0.0f > t0);
    }
}

void uHuman::updateCsChange() {
    if (!isPlayer()) {
        return;
    }
    updateCsChangeSubKeyCommand();
    updateCsChangeSubProg();
    updateCsChangeSubGUI();
}

__attribute__((weak)) void uHuman::updateCsChangeSubProg() {
    DDON_STUB("uHuman::updateCsChangeSubProg")
    /* stub */
}

void uHuman::updateCsChangeSubGUI() {
    if (!isMaster()) {
        return;
    }
    switch (mCsChangeGUIState) {
        case CS_CHANGE_GUI_STATE_DEFAULT:
        {
            break;
        }
        case CS_CHANGE_GUI_STATE_PRE_DISP:
        {
            if (getActMgrPtr()->getActionNo() != 391) {
                mCsChangeGuiTimer = mCsChangeGuiTimer - sMain::getInstance()->mDeltaTime;
                if (mCsChangeGuiTimer > 0.0f) {
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->hideHudCustomSkillPallet();
                    mCsChangeGUIState = CS_CHANGE_GUI_STATE_DEFAULT;
                }
            }
            break;
        }
        case CS_CHANGE_GUI_STATE_CHANGE_REQUEST:
        {
            mCsChangeGuiTimer = 57.0f;
            if (mpContextPlayerInfo != nullptr) {
                static_cast<sGUIExt*>(sGUI::getInstance())->switchHudCustomSkillPallet(mpContextPlayerInfo->getNowCustomSkillGroup());
                mCsChangeGUIState = CS_CHANGE_GUI_STATE_DISP;
            } else {
                mCsChangeGUIState = CS_CHANGE_GUI_STATE_DISP;
            }
            break;
        }
        case CS_CHANGE_GUI_STATE_DISP:
        {
            mCsChangeGuiTimer = mCsChangeGuiTimer - sMain::getInstance()->mDeltaTime;
            if (mCsChangeGuiTimer > 0.0f) {
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->hideHudCustomSkillPallet();
                mCsChangeGUIState = CS_CHANGE_GUI_STATE_DEFAULT;
            }
            break;
        }
        default:
        {
            mCsChangeGUIState = CS_CHANGE_GUI_STATE_DEFAULT;
            break;
        }
    }
}

void uHuman::setupErosionRescue() {
    mMaxErosionRespawnTimer = 1000.0f;
    mErosionRescueTimerRate = 1.0f;
    mStartErosionRescueDir.z = cContextInterface::getNetDir(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    mStartErosionRescueDir.y = mStartErosionRescueDir.z;
    mStartErosionRescueDir.x = mStartErosionRescueDir.y;
    mStartErosionRescueDir.pad_ = 0.0f;
}

__attribute__((weak)) void uHuman::moveRecoverErosion() {
    DDON_STUB("uHuman::moveRecoverErosion")
    /* stub */
}

bool uHuman::isNowErosion() {
    if (!getOcdCtrlPtr()->isOcdActive(4123u)) {
        if (!getOcdCtrlPtr()->isOcdActive(4124u)) {
            if (!getOcdCtrlPtr()->isOcdActive(4125u)) {
                if (isMaster()) {
                    if (!getOcdCtrlPtr()->isOCDapplyContinue()) {
                        return false;
                    } else {
                        return true;
                    }
                } else {
                    if (misErosionOld) {
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

bool uHuman::checkSetErosionTouch() {
    if (sArea::getInstance() != nullptr) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
            if (getTouchType() != nDDOModel::TOUCH_NONE) {
                if (getTouchType() == nDDOModel::TOUCH_PLAYER_DEFAULT) {
                    if (!getOcdCtrlPtr()->isOcdActive(4123u)) {
                        if (!getOcdCtrlPtr()->isOcdActive(4124u)) {
                            if (!getOcdCtrlPtr()->isOcdActive(4125u)) {
                                if (isMaster()) {
                                    if (!getOcdCtrlPtr()->isOCDapplyContinue()) {
                                        return false;
                                    }
                                } else {
                                    if (!misErosionOld) {
                                        return false;
                                    }
                                }
                            }
                        }
                    }
                    return true;
                } else {
                    return false;
                }
            } else {
                if (!getOcdCtrlPtr()->isOcdActive(4123u)) {
                    if (!getOcdCtrlPtr()->isOcdActive(4124u)) {
                        if (!getOcdCtrlPtr()->isOcdActive(4125u)) {
                            if (isMaster()) {
                                if (!getOcdCtrlPtr()->isOCDapplyContinue()) {
                                    return false;
                                }
                            } else {
                                if (!misErosionOld) {
                                    return false;
                                }
                            }
                        }
                    }
                }
                return true;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void uHuman::requestOneWayWarp(const MtVector3& realPos, const f32 angle) {
    if (mpHumanWarpCtrl == nullptr) {
        return;
    }
    mpHumanWarpCtrl->requestOneWayWarp(realPos, angle);
}

bool uHuman::isCanOpenGameMenu() const {
    if (getOcdCtrlPtr() != nullptr) {
        if (getOcdCtrlPtr()->isOcdActive(4126u)) {
            return false;
        }
    }
    return true;
}

bool uHuman::isDashAction() const {
    bool ret = false;
    if (getActMgrPtr() != nullptr) {
        u32 act_no = getActMgrPtr()->getActionNo();
        switch (act_no) {
        case nHuman::ACT_DASH:
        case nHuman::ACT_DASH_TURN_LEFT:
        case nHuman::ACT_DASH_TURN_RIGHT:
        case nHuman::ACT_DASH_JUMP:
        case nHuman::ACT_DASH_JUMP_CLIFF:
            ret = true;
            break;
        case nHuman::ACT_DASH_STOP:
        case nHuman::ACT_DASH_LAND:
            ret = isAgainDash();
            break;
        }
    }
    return ret;
}

void uHuman::requestSafePosSetLand() {
    if (mpSafePos == nullptr) {
        return;
    }
    mpSafePos->requestSafePosSetLand();
}

alignas(16) unsigned char uHuman_mScrCapsuleUnder_bytes[16] __asm__("_ZN6uHuman16mScrCapsuleUnderE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(16) unsigned char uHuman_mScrCapsuleTop_bytes[16] __asm__("_ZN6uHuman14mScrCapsuleTopE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x16, 0x43, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char uHuman_mAbilityVsEnemyAttackTable_bytes[128] __asm__("_ZN6uHuman26mAbilityVsEnemyAttackTableE") = {0x01, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xc8, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x49, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x7d, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xad, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x94, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0xaf, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x96, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0xdf, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0xe1, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x92, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0xac, 0x01, 0x00, 0x00};

alignas(4) unsigned char uHuman_mAbilityVsEnemyDefenceTable_bytes[128] __asm__("_ZN6uHuman27mAbilityVsEnemyDefenceTableE") = {0x01, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xc7, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x31, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x4a, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x7c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xac, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x93, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0xae, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x95, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0xde, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0xe0, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x91, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0xab, 0x01, 0x00, 0x00};

alignas(4) unsigned char uHuman_mAbilitySkillupTable_bytes[1344] __asm__("_ZN6uHuman20mAbilitySkillupTableE") = {0x28, 0x01, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x29, 0x01, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x2b, 0x01, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x2c, 0x01, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x2e, 0x01, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x2f, 0x01, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x31, 0x01, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x32, 0x01, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x34, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x35, 0x01, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x37, 0x01, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x38, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x3a, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x3b, 0x01, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3d, 0x01, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3e, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x40, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x41, 0x01, 0x00, 0x00, 0x22, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x43, 0x01, 0x00, 0x00, 0x23, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x44, 0x01, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x46, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x47, 0x01, 0x00, 0x00, 0x22, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x49, 0x01, 0x00, 0x00, 0x23, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4a, 0x01, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4c, 0x01, 0x00, 0x00, 0x25, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4d, 0x01, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4f, 0x01, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4f, 0x01, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x50, 0x01, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x52, 0x01, 0x00, 0x00, 0x25, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x53, 0x01, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x55, 0x01, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x55, 0x01, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x56, 0x01, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x58, 0x01, 0x00, 0x00, 0x29, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x59, 0x01, 0x00, 0x00, 0x2a, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x5b, 0x01, 0x00, 0x00, 0x2b, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x5c, 0x01, 0x00, 0x00, 0x2c, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x5e, 0x01, 0x00, 0x00, 0x29, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x5f, 0x01, 0x00, 0x00, 0x2a, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x61, 0x01, 0x00, 0x00, 0x2b, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x62, 0x01, 0x00, 0x00, 0x2c, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x64, 0x01, 0x00, 0x00, 0x2d, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x65, 0x01, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x67, 0x01, 0x00, 0x00, 0x2d, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x68, 0x01, 0x00, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x6a, 0x01, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x6b, 0x01, 0x00, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x6d, 0x01, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x6e, 0x01, 0x00, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x70, 0x01, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x71, 0x01, 0x00, 0x00, 0x31, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x73, 0x01, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x73, 0x01, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x74, 0x01, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x76, 0x01, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x77, 0x01, 0x00, 0x00, 0x31, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x79, 0x01, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x79, 0x01, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x7a, 0x01, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x7c, 0x01, 0x00, 0x00, 0x33, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x7d, 0x01, 0x00, 0x00, 0x34, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x7f, 0x01, 0x00, 0x00, 0x35, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x80, 0x01, 0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x82, 0x01, 0x00, 0x00, 0x33, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x83, 0x01, 0x00, 0x00, 0x34, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x85, 0x01, 0x00, 0x00, 0x35, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x86, 0x01, 0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x88, 0x01, 0x00, 0x00, 0x37, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x89, 0x01, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x8b, 0x01, 0x00, 0x00, 0x39, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x8c, 0x01, 0x00, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x8e, 0x01, 0x00, 0x00, 0x37, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x8f, 0x01, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x91, 0x01, 0x00, 0x00, 0x39, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x92, 0x01, 0x00, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xad, 0x01, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xae, 0x01, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xaf, 0x01, 0x00, 0x00, 0x41, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb0, 0x01, 0x00, 0x00, 0x42, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb3, 0x01, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb4, 0x01, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb5, 0x01, 0x00, 0x00, 0x41, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb6, 0x01, 0x00, 0x00, 0x42, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

MtObject* uHuman::MyDTI::newInstance() const {
    return new (16u) uHuman;
}

const MtDTI& uHuman::cEnemyClimbInfo::getDTI() const {
    return uHuman::cEnemyClimbInfo::DTI;
}

void uHuman::cEnemyClimbInfo::operator delete(void* p_addr) {
    uHuman::cEnemyClimbInfo::getAllocator()->memFree(p_addr);
}

void uHuman::cEnemyClimbInfo::init() {
    mShape = 0;
    mIsValid = false;
    mIsMultiAlign = false;
    mChainBusy = false;
    mIsClimbActive = false;
    mIsStop[0] = false;
    mIsStop[1] = false;
    mIsStop[2] = false;
    mIsStop[3] = false;
    const f32 t0 = MtVector3::Zero.y;
    const f32 t1 = MtVector3::Zero.z;
    mCap.p0.x = MtVector3::Zero.x;
    mCap.p0.y = t0;
    mCap.p0.z = t1;
    mCap.p0.pad_ = 0.0f;
    mCap.p1.x = 0.0f;
    mCap.p1.y = 100.0f;
    mCap.p1.z = 0.0f;
    mCap.p1.pad_ = 0.0f;
    mCap.r = 100.0f;
    mOffset0 = MtVector3::Zero;
    mOffset1 = MtVector3::Zero;
    mpModel = nullptr;
    mJoint0 = -1;
    mJoint1 = -1;
    mStableLMat.m[0].x = MtMatrix::Identity.m[0].x;
    mStableLMat.m[0].y = MtMatrix::Identity.m[0].y;
    mStableLMat.m[0].z = MtMatrix::Identity.m[0].z;
    mStableLMat.m[0].w = MtMatrix::Identity.m[0].w;
    mStableLMat.m[1] = MtMatrix::Identity.m[1];
    mStableLMat.m[2] = MtMatrix::Identity.m[2];
    mStableLMat.m[3] = MtMatrix::Identity.m[3];
    mStableWMat.m[0].x = MtMatrix::Identity.m[0].x;
    mStableWMat.m[0].y = MtMatrix::Identity.m[0].y;
    mStableWMat.m[0].z = MtMatrix::Identity.m[0].z;
    mStableWMat.m[0].w = MtMatrix::Identity.m[0].w;
    mStableWMat.m[1] = MtMatrix::Identity.m[1];
    mStableWMat.m[2] = MtMatrix::Identity.m[2];
    mStableWMat.m[3] = MtMatrix::Identity.m[3];
    mStableCapLDir = MtVector3::Zero;
    mOrgCapMat.m[0].x = MtMatrix::Identity.m[0].x;
    mOrgCapMat.m[0].y = MtMatrix::Identity.m[0].y;
    mOrgCapMat.m[0].z = MtMatrix::Identity.m[0].z;
    mOrgCapMat.m[0].w = MtMatrix::Identity.m[0].w;
    mOrgCapMat.m[1] = MtMatrix::Identity.m[1];
    mOrgCapMat.m[2] = MtMatrix::Identity.m[2];
    mOrgCapMat.m[3] = MtMatrix::Identity.m[3];
    mCurrentCapMat.m[0].x = MtMatrix::Identity.m[0].x;
    mCurrentCapMat.m[0].y = MtMatrix::Identity.m[0].y;
    mCurrentCapMat.m[0].z = MtMatrix::Identity.m[0].z;
    mCurrentCapMat.m[0].w = MtMatrix::Identity.m[0].w;
    mCurrentCapMat.m[1] = MtMatrix::Identity.m[1];
    mCurrentCapMat.m[2] = MtMatrix::Identity.m[2];
    mCurrentCapMat.m[3] = MtMatrix::Identity.m[3];
    mTgtPos = MtVector3::Zero;
    mTgtQuat = MtQuaternion::Identity;
    mBlend = 0.0f;
    mAutoMove = false;
    mCantAutoMove = false;
    mMoveVec = MtVector3::Zero;
    mStandSVel = MtVector3::Zero;
    mStandSVelOld.x = MtVector3::Zero.x;
    mStandSVelOld.y = MtVector3::Zero.y;
    mStandSVelOld.z = MtVector3::Zero.z;
    mStandSVelOld.pad_ = 0.0f;
    mStandSTimer = 0.0f;
    mCapsuleChanged = 0;
    mChainPlaneNormal = MtVector3::Zero;
    mChainPlanePos = MtVector3::Zero;
    mChainRootPos = MtVector3::Zero;
    mChainWaistPos = MtVector3::Zero;
    mChainRFootPos = MtVector3::Zero;
    mChainLFootPos = MtVector3::Zero;
    mChainWaistVel = MtVector3::Zero;
    mChainRFootVel = MtVector3::Zero;
    mChainLFootVel.x = MtVector3::Zero.x;
    mChainLFootVel.y = MtVector3::Zero.y;
    mChainLFootVel.z = MtVector3::Zero.z;
    mGeomRadius = 0.0f;
    mFlgUseFit = false;
    mGroupNo = 0;
    mNodeNo = 0;
    mNodeAttr = 0;
    mChainLLegLen = 0.0f;
    mSeqIndexNo = 0;
    mChainLFootVel.pad_ = 0.0f;
    mChainRLegLen = 0.0f;
}

void uHuman::cEnemyClimbInfo::copyCapsule(const MtCapsule* cap) {
    if (cap == nullptr) {
        return;
    }
    mCap.p0.x = cap->p0.x;
    mCap.p0.y = cap->p0.y;
    mCap.p0.z = cap->p0.z;
    mCap.p0.pad_ = 0.0f;
    mCap.p1.x = cap->p1.x;
    mCap.p1.y = cap->p1.y;
    mCap.p1.z = cap->p1.z;
    mCap.p1.pad_ = 0.0f;
    mCap.r = cap->r;
}

void uHuman::cEnemyClimbInfo::copyCapsulefromSphere(const MtSphere* sphere) {
    if (sphere == nullptr) {
        return;
    }
    mCap.p0.x = sphere->pos.x;
    mCap.p0.y = sphere->pos.y;
    mCap.p0.z = sphere->pos.z;
    mCap.p0.pad_ = 0.0f;
    mCap.p1.x = mCap.p0.x;
    mCap.p1.y = mCap.p0.y;
    mCap.p1.z = mCap.p0.z;
    mCap.p1.pad_ = 0.0f;
    mCap.r = sphere->r;
}

MtObject* uHuman::cEnemyClimbInfo::MyDTI::newInstance() const {
    return new (16u) uHuman::cEnemyClimbInfo;
}

void uHuman::cAutoRunInfo::update(f32 deltaTime) {
    if (mIsTranseRequest) {
        f32 v0_1 = mIsRequesetTimer;
        if (0.0f >= v0_1) {
            mIsTranseRequest = false;
        }
        mIsRequesetTimer = v0_1 - deltaTime;
    }
    if (mIsActive) {
        if (static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
            mpTarget = nullptr;
            mIsActive = false;
            mIsTranseRequest = false;
            mIsRequesetTimer = 0.0f;
        }
    }
    if (mRunType != eRunTypeHoming) {
        return;
    } else {
        if (mpTarget != nullptr) {
            if (!mpTarget->mIsHuman) {
                return;
            } else {
                cContextInstance* t0 = mpTarget->getContextInst();
                if (sContextManager::getInstance()->isPartyMember(static_cast<const cContextInstHm*>(t0))) {
                    uDDOModel* v3_0 = mpTarget;
                    if (v3_0 == nullptr) {
                        return;
                    } else {
                        uHuman* pHm = static_cast<uHuman*>(v3_0);
                        if (pHm->isForceEndTraceAutoRun()) {
                            mIsActive = false;
                            mIsTranseRequest = false;
                            mIsRequesetTimer = 0.0f;
                            mpTarget = nullptr;
                            pHm->mIsForceEndTraceAutoRun = false;
                            return;
                        }
                        uDDOModel* v5_1 = mpOwner;
                        if (v5_1 == nullptr) {
                            return;
                        }
                        if (((((v5_1->getWorldPos().x - v3_0->getWorldPos().x) * (v5_1->getWorldPos().x - v3_0->getWorldPos().x)) + ((v5_1->getWorldPos().y - v3_0->getWorldPos().y) * (v5_1->getWorldPos().y - v3_0->getWorldPos().y))) + ((v5_1->getWorldPos().z - v3_0->getWorldPos().z) * (v5_1->getWorldPos().z - v3_0->getWorldPos().z))) >= 56250000.0f) {
                        } else {
                            return;
                        }
                    }
                }
            }
        } else {
            mIsActive = false;
            mIsTranseRequest = false;
            mIsRequesetTimer = 0.0f;
            return;
        }
    }
    mIsActive = false;
    mIsTranseRequest = false;
    mIsRequesetTimer = 0.0f;
    mpTarget = nullptr;
}

const MtDTI& uHuman::cHealSeCaller::getDTI() const {
    return uHuman::cHealSeCaller::DTI;
}

void uHuman::cHealSeCaller::createProperty(MtPropertyList& proplist) {
}

MtObject* uHuman::cHealSeCaller::MyDTI::newInstance() const {
    return new (16u) uHuman::cHealSeCaller;
}

const MtDTI& uHuman::cLimitActCtrl::getDTI() const {
    return uHuman::cLimitActCtrl::DTI;
}

void uHuman::cLimitActCtrl::createProperty(MtPropertyList& proplist) {
}

bool uHuman::cLimitActCtrl::isLimited(s32 actID) {
    for (u32 i = 0; i <= 15u; i = i + 1u) {
        if (mLimitActList.elems[i].mIsLimited) {
            if (mLimitActList.elems[i].mActID == actID) {
                return true;
            }
        }
    }
    return false;
}

void uHuman::cLimitActCtrl::setLimitedActInfo(s32 actID, bool isLimited) {
    if (isLimited) {
        for (unsigned int i0_1 = 0; i0_1 <= 15u; i0_1 += 1u) {
            if (mLimitActList.elems[i0_1].mActID == actID) {
                return;
            }
        }
        for (unsigned int i2_1 = 0; i2_1 <= 15u; i2_1 = i2_1 + 1u) {
            if (!mLimitActList.elems[i2_1].mIsLimited) {
                mLimitActList.elems[i2_1].mActID = actID;
                mLimitActList.elems[i2_1].mIsLimited = true;
                return;
            }
        }
    } else {
        for (unsigned int i4_0 = 0; i4_0 != 16; i4_0 = i4_0 + 1u) {
            if (mLimitActList.elems[i4_0].mActID == actID) {
                mLimitActList.elems[i4_0].mIsLimited = false;
                mLimitActList.elems[i4_0].mActID = -1;
            }
        }
    }
}

MtObject* uHuman::cLimitActCtrl::MyDTI::newInstance() const {
    return new (16u) uHuman::cLimitActCtrl;
}

const MtDTI& uHuman::cBlendMotionCtrl::getDTI() const {
    return uHuman::cBlendMotionCtrl::DTI;
}

uHuman::cBlendMotionCtrl::~cBlendMotionCtrl() {
}

void uHuman::cBlendMotionCtrl::setBlendMotion(uHuman& Owner, u32 motNo, bool forcible, u32 attr, f32 hokan, f32 frame, f32 speed, f32 endhokan) {
    Owner.setDDOMotion(MOT_BLEND1, motNo, forcible, attr, hokan, frame, speed);
    mIsMotionEnd = false;
    mIsActive = true;
    mEndHokan = endhokan;
}

void uHuman::cBlendMotionCtrl::cancelBlendMotion(uHuman& Owner) {
    Owner.setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mIsMotionEnd = false;
    mIsActive = false;
}

uModel::Motion* uHuman::cBlendMotionCtrl::getBlendMotion(uHuman& Owner) {
    return &Owner.mMotion[1];
}

bool uHuman::cBlendMotionCtrl::getMotionParam(uHuman& Owner, u32& motNo, u32& attr, f32& frame, f32& speed) {
    if (mIsActive) {
        motNo = Owner.mMotion[1].mMotionNo;
        attr = Owner.mMotion[1].getAttr();
        frame = Owner.mMotion[1].getFrame();
        speed = Owner.mMotion[1].mSpeed;
        return true;
    } else {
        return false;
    }
}

MtObject* uHuman::cBlendMotionCtrl::MyDTI::newInstance() const {
    return new (16u) uHuman::cBlendMotionCtrl;
}

inline uHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::MyDTI uHuman::DTI("uHuman", &::uCharacter::DTI, 14192ul, 0u, 0u);

inline uHuman::cEnemyClimbInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::cEnemyClimbInfo::MyDTI uHuman::cEnemyClimbInfo::DTI("uHuman::cEnemyClimbInfo", &::MtObject::DTI, 688ul, 0u, 0u);

inline uHuman::cBlendMotionCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::cBlendMotionCtrl::MyDTI uHuman::cBlendMotionCtrl::DTI("uHuman::cBlendMotionCtrl", &::MtObject::DTI, 16ul, 0u, 0u);

inline uHuman::cLimitActCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::cLimitActCtrl::MyDTI uHuman::cLimitActCtrl::DTI("uHuman::cLimitActCtrl", &::MtObject::DTI, 136ul, 0u, 0u);

inline uHuman::cHealSeCaller::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::cHealSeCaller::MyDTI uHuman::cHealSeCaller::DTI("uHuman::cHealSeCaller", &::MtObject::DTI, 24ul, 0u, 0u);

template MtTypedArray<cHitGeom>::~MtTypedArray();

template MtTypedArray<uJobEquip>::~MtTypedArray();

