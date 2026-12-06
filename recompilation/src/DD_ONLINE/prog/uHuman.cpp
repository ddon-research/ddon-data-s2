// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#include "../../generated/shared/nHuman.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nKeyCommand.h"
#include "nObjCollision.h"
#include "nOcdMsg.h"
#include "nRegionStatus.h"
#include "rAdjustParam.h"
#include "rArchiveListArray.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCharacterEdit.h"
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

uHuman::uHuman() {
    DDON_STUB("uHuman::uHuman")
    /* stub */
}

__attribute__((noinline)) uHuman::~uHuman() {
    DDON_STUB("uHuman::~uHuman")
    /* stub */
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

__attribute__((weak)) void uHuman::callbackUpdateAfter() {
    DDON_STUB("uHuman::callbackUpdateAfter")
    /* stub */
}

__attribute__((weak)) void uHuman::moveAfter() {
    DDON_STUB("uHuman::moveAfter")
    /* stub */
}

__attribute__((weak)) void uHuman::sync() {
    DDON_STUB("uHuman::sync")
    /* stub */
}

__attribute__((weak)) void uHuman::updatePtr() {
    DDON_STUB("uHuman::updatePtr")
    /* stub */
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

__attribute__((weak)) void uHuman::resetPos(const MtVector3& pos) {
    DDON_STUB("uHuman::resetPos")
    /* stub */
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::calcWorldMatrix(u32 mode, bool debug_disp, MtColor col) {
    DDON_STUB("uHuman::calcWorldMatrix")
    /* stub */
}

__attribute__((weak)) void uHuman::updateWorldMatrix() {
    DDON_STUB("uHuman::updateWorldMatrix")
    /* stub */
}

void uHuman::updateObjStatus() {
    this->uCharacter::updateObjStatus();
}

__attribute__((weak)) void uHuman::checkKeyCmdFunc() {
    DDON_STUB("uHuman::checkKeyCmdFunc")
    /* stub */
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

__attribute__((weak)) void uHuman::callbackGuard(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackGuard")
    /* stub */
}

__attribute__((weak)) void uHuman::callbackGuarded(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackGuarded")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::callbackDamage(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackDamage")
    /* stub */
}

void uHuman::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::callbackMoveBegin() {
    DDON_STUB("uHuman::callbackMoveBegin")
    /* stub */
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
    if ((this->uDDOModel::mUnitId & 1024u) == 0) {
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::callbackDamageAfter_calcEnd(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::callbackDamageAfter_calcEnd")
    /* stub */
}

__attribute__((weak)) void uHuman::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::callbackDamageAfter_apply")
    /* stub */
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

__attribute__((weak)) void uHuman::callbackBlow(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::callbackBlow")
    /* stub */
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

__attribute__((weak)) void uHuman::callbackStorm(cHitInfoAfter* pHitInfo) {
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

__attribute__((weak)) void uHuman::callbackAttackEnd(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::callbackAttackEnd")
    /* stub */
}

__attribute__((weak)) void uHuman::callbackCheck(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackCheck")
    /* stub */
}

__attribute__((weak)) void uHuman::callbackChecked(cHitInfo* pHitInfo) {
    DDON_STUB("uHuman::callbackChecked")
    /* stub */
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::callbackRescue(u32 unitParam, u32 touchType) {
    DDON_STUB("uHuman::callbackRescue")
    /* stub */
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

__attribute__((weak)) void uHuman::hitInstantDeath(bool isFall, bool isWall) {
    DDON_STUB("uHuman::hitInstantDeath")
    /* stub */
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

__attribute__((weak)) void uHuman::initCharacterEdit() {
    DDON_STUB("uHuman::initCharacterEdit")
    /* stub */
}

void uHuman::initCharacterEditCommon(rCharacterEdit* pRes) {
    // Approximate from the ELF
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

__attribute__((weak)) bool uHuman::updateArmIK() {
    DDON_STUB("uHuman::updateArmIK")
    return {};
}

__attribute__((weak)) void uHuman::calcSetSitEmoHandPos() {
    DDON_STUB("uHuman::calcSetSitEmoHandPos")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::requestIK(nIKCtrl::IK_TYPE ikType, const MtVector3& pos, f32 blendrate) {
    DDON_STUB("uHuman::requestIK")
    /* stub */
}

bool uHuman::isNowEmotion() {
    return (getActMgrPtr()->getActionNo() - 242u) <= 130u;
}

bool uHuman::isNowEmotionLoop() {
    // Approximate from the ELF
    u32 nowAct = getActMgrPtr()->getActionNo();
    if ((nowAct - 281u) <= 65u) {
        if ((nowAct - 283u) <= 19u) {
            return static_cast<bool>((0x7BF78ul >> static_cast<unsigned long>(static_cast<unsigned char>(nowAct + 229u) & 31)) & 1ul);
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

__attribute__((weak)) bool uHuman::isLimitedHealingCircle(nKeyCommand::stGenericParam& param) {
    DDON_STUB("uHuman::isLimitedHealingCircle")
    return {};
}

bool uHuman::isLimitedAttackCircle(nKeyCommand::stGenericParam& param) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool uHuman::isLimitedSaintCircle(nKeyCommand::stGenericParam& param) {
    DDON_STUB("uHuman::isLimitedSaintCircle")
    return {};
}

bool uHuman::isLimitedSolaceCircle(nKeyCommand::stGenericParam& param) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

bool uHuman::isCantBoostSpirit(nKeyCommand::stGenericParam& param) {
    // Approximate from the ELF
    if (isMaster()) {
        if ((this->uDDOModel::mUnitId & 8u) != 0) {
            if (!static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) {
                if (mpContextPlayerInfo != nullptr) {
                    if (mpContextPlayerInfo->mCurrentJob_pri == 10) {
                        f32 t0 = mpJob10->getSpiritRate();
                        if ((t0 != 1.0f) && !mpJob10->isBoosting()) {
                            return static_cast<bool>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 8944)) & 1u);
                        }
                        return false;
                    }
                }
            }
        } else {
            if (mpContextPlayerInfo != nullptr) {
                if (mpContextPlayerInfo->mCurrentJob_pri == 10) {
                    f32 t0 = mpJob10->getSpiritRate();
                    if ((t0 != 1.0f) && !mpJob10->isBoosting()) {
                        return static_cast<bool>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 8944)) & 1u);
                    }
                    return false;
                }
            }
        }
    } else {
        if (mpContextPlayerInfo != nullptr) {
            if (mpContextPlayerInfo->mCurrentJob_pri == 10) {
                f32 t0 = mpJob10->getSpiritRate();
                if ((t0 != 1.0f) && !mpJob10->isBoosting()) {
                    return static_cast<bool>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 8944)) & 1u);
                }
                return false;
            }
        }
    }
    return false;
}

bool uHuman::isNowBoosting(nKeyCommand::stGenericParam& param) {
    // Approximate from the ELF
    if (isMaster()) {
        if ((this->uDDOModel::mUnitId & 8u) != 0) {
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

__attribute__((weak)) bool uHuman::isEnableTransUkemiAction(nKeyCommand::stGenericParam& param) {
    DDON_STUB("uHuman::isEnableTransUkemiAction")
    return {};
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    return static_cast<bool>(cContextInterface::getCustomWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) & 1);
}

bool uHuman::isBringOM() {
    return (getActMgrPtr()->getActionNo() - 71u) <= 29u;
}

__attribute__((weak)) bool uHuman::isInvolveOCDAction() {
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::enableWpnNullInter(bool Inter) {
    DDON_STUB("uHuman::enableWpnNullInter")
    /* stub */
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

__attribute__((weak)) void uHuman::callbackfindcliff(sCollision::TriangleInfo& info) {
    DDON_STUB("uHuman::callbackfindcliff")
    /* stub */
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

__attribute__((weak)) void uHuman::correctFallPreventionPos(const MtVector3& pos) {
    DDON_STUB("uHuman::correctFallPreventionPos")
    /* stub */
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

__attribute__((weak)) void uHuman::requestVanishEffect(bool isOldPos) {
    DDON_STUB("uHuman::requestVanishEffect")
    /* stub */
}

__attribute__((weak)) void uHuman::moveLandActJudge() {
    DDON_STUB("uHuman::moveLandActJudge")
    /* stub */
}

__attribute__((weak)) bool uHuman::checkScrSafePos(const MtVector3& checkPos, const MtVector3& old, bool isCapsule) {
    DDON_STUB("uHuman::checkScrSafePos")
    return {};
}

__attribute__((weak)) u16 uHuman::getMainWepElementType() {
    DDON_STUB("uHuman::getMainWepElementType")
    return {};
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

__attribute__((weak)) void uHuman::requestStraightAutoRun() {
    DDON_STUB("uHuman::requestStraightAutoRun")
    /* stub */
}

__attribute__((weak)) bool uHuman::isCanHomingAutoRun() {
    DDON_STUB("uHuman::isCanHomingAutoRun")
    return {};
}

void uHuman::cancelAutoRun() {
    mAutoRunInfo.mIsActive = false;
    mAutoRunInfo.mIsTranseRequest = false;
    mAutoRunInfo.mIsRequesetTimer = 0.0f;
    mAutoRunInfo.mpTarget = nullptr;
}

__attribute__((weak)) void uHuman::LimitAutoRun() {
    DDON_STUB("uHuman::LimitAutoRun")
    /* stub */
}

void uHuman::unLimitAutoRun() {
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::setupIKEffectorSimple(nIKCtrl::IK_TYPE ikType) {
    DDON_STUB("uHuman::setupIKEffectorSimple")
    /* stub */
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

__attribute__((weak)) void uHuman::actLimitItemMode(bool isLimit) {
    DDON_STUB("uHuman::actLimitItemMode")
    /* stub */
}

__attribute__((weak)) bool uHuman::cheakNearGround() {
    DDON_STUB("uHuman::cheakNearGround")
    return {};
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
    // Approximate from the ELF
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

__attribute__((weak)) bool uHuman::isCanUseSCM() {
    DDON_STUB("uHuman::isCanUseSCM")
    return {};
}

__attribute__((weak)) void uHuman::setJobChange(const nHuman::JOB_ENUM job, bool isCsSet) {
    DDON_STUB("uHuman::setJobChange")
    /* stub */
}

__attribute__((weak)) nHuman::HUMAN_JOB_ROLE uHuman::getJobRole() {
    DDON_STUB("uHuman::getJobRole")
    return {};
}

void uHuman::createEquipUnit() {
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::createWeaponUnit(const cContextInstHm* pContext) {
    DDON_STUB("uHuman::createWeaponUnit")
    /* stub */
}

__attribute__((weak)) void uHuman::createArmorUnit(const cContextInstHm* pContext) {
    DDON_STUB("uHuman::createArmorUnit")
    /* stub */
}

__attribute__((weak)) void uHuman::createGunUnit(const cContextInstHm* pContext) {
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

__attribute__((weak)) u32 uHuman::getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("uHuman::getCustomEffectEpvIndex")
    return {};
}

cpJobBase* uHuman::getJobComponent() const {
    // Approximate from the ELF
    if (mpContextPlayerInfo != nullptr) {
        if (static_cast<unsigned char>(mpContextPlayerInfo->mCurrentJob_pri + 1) > 1) {
            if (mpContextPlayerInfo->mCurrentJob_pri <= 10) {
                u32 index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mpContextPlayerInfo->mCurrentJob_pri));
                return mJobCompArray.elems[(index <= 9u) ? index : 0u];
            }
        }
    }
    return nullptr;
}

__attribute__((weak)) bool uHuman::getCustomSkillPalletFromSkillID(const nHuman::CUSTOM_SKILL_ENUM skillID, nHuman::CUSTOM_SKILL_PALLET& palletNo, bool& isRightPallet) {
    DDON_STUB("uHuman::getCustomSkillPalletFromSkillID")
    return {};
}

__attribute__((weak)) void uHuman::setJobParam(rAdjustParam* pParam) {
    DDON_STUB("uHuman::setJobParam")
    /* stub */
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

__attribute__((weak)) void uHuman::setStaminaDecTbl(u32 bank, rStaminaDecTbl* pParam) {
    DDON_STUB("uHuman::setStaminaDecTbl")
    /* stub */
}

cStaminaDecList* uHuman::getStaminaDecList(u32 bank, u32 tblIndex) const {
    if (mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u] != nullptr) {
        return mprStaminaDecTbl.elems[(bank <= 1u) ? bank : 0u]->rStaminaDecTbl::getStaminaDecList(tblIndex);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) bool uHuman::requestStaminaUpdate(nHuman::STMN_TBL_BANK bank, u32 listIndex, u32 paramIndex, bool isDeltaTime) {
    DDON_STUB("uHuman::requestStaminaUpdate")
    return {};
}

__attribute__((weak)) void uHuman::setJumpParamTbl(u32 bank, rJumpParamTbl* pParam) {
    DDON_STUB("uHuman::setJumpParamTbl")
    /* stub */
}

__attribute__((weak)) void uHuman::setJumpParam(u32 bank, u32 JumpParamIndex) {
    DDON_STUB("uHuman::setJumpParam")
    /* stub */
}

__attribute__((weak)) void uHuman::setMagicChantParam(rMagicChantParam* pParam) {
    DDON_STUB("uHuman::setMagicChantParam")
    /* stub */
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
    // Approximate from the ELF
    mEnemyClimbInfo.init();
    mEnemyClimbInfo.mTgtPos = mPos;
    mEnemyClimbInfo.mTgtQuat.x = mQuat.x;
    mEnemyClimbInfo.mTgtQuat.y = mQuat.y;
    mEnemyClimbInfo.mTgtQuat.z = mQuat.z;
    mEnemyClimbInfo.mTgtQuat.w = mQuat.w;
}

__attribute__((weak)) bool uHuman::checkCliffHang() {
    DDON_STUB("uHuman::checkCliffHang")
    return {};
}

__attribute__((weak)) bool uHuman::checkClimbWall() {
    DDON_STUB("uHuman::checkClimbWall")
    return {};
}

__attribute__((weak)) bool uHuman::checkCndCliffClimb() {
    DDON_STUB("uHuman::checkCndCliffClimb")
    return {};
}

__attribute__((weak)) bool uHuman::checkCndCliffFall() {
    DDON_STUB("uHuman::checkCndCliffFall")
    return {};
}

bool uHuman::checkCndNotDash() {
    return getActMgrPtr()->getActionNo() != 7;
}

__attribute__((weak)) bool uHuman::checkCndWallClimbStart() {
    DDON_STUB("uHuman::checkCndWallClimbStart")
    return {};
}

__attribute__((weak)) bool uHuman::checkCndEvasionEnable() {
    DDON_STUB("uHuman::checkCndEvasionEnable")
    return {};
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
    // Approximate from the ELF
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

__attribute__((weak)) bool uHuman::checkWallJump(s32 ActNo) {
    DDON_STUB("uHuman::checkWallJump")
    return {};
}

__attribute__((weak)) bool uHuman::checkWallJumpAction(u32 ActNo) {
    DDON_STUB("uHuman::checkWallJumpAction")
    return {};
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
        if ((this->uDDOModel::mUnitId & 8u) != 0) {
            return !static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI;
        }
    }
    return true;
}

bool uHuman::cheackCanReqOcd(u32 id) {
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::setCustomSkillData() {
    DDON_STUB("uHuman::setCustomSkillData")
    /* stub */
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

__attribute__((weak)) bool uHuman::checkReleaseTouch() {
    DDON_STUB("uHuman::checkReleaseTouch")
    return {};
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

__attribute__((weak)) void uHuman::callbackGatherEnd() {
    DDON_STUB("uHuman::callbackGatherEnd")
    /* stub */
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::makeOcdWepAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::makeOcdWepAttackInfo")
    /* stub */
}

void uHuman::makeOcdAttackInfoCore(cOcdDamageInfo& ocdDamageInfo, cEquipData& equipData, rItemList::rItemParam& item, nCharacterData::EQUIP_SLOT_TYPE category) {
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::makeOcdDefenceInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::makeOcdDefenceInfo")
    /* stub */
}

__attribute__((weak)) void uHuman::decideAttacklElemnt(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::decideAttacklElemnt")
    /* stub */
}

__attribute__((weak)) void uHuman::decideAttacklElemntCore(cOcdDamageInfo& ocdDamageInfo, const cAttackParam& AttackParam) {
    DDON_STUB("uHuman::decideAttacklElemntCore")
    /* stub */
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

__attribute__((weak)) f32 uHuman::calcStaminaDamage(const cHitInfo* pHitInfo) const {
    DDON_STUB("uHuman::calcStaminaDamage")
    return {};
}

void uHuman::makeHitSeInfo_Attack(cDamageSeInfo* pSeInfo) {
    // Approximate from the ELF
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

__attribute__((weak)) bool uHuman::healHp(HP_DATATYPE healHp, bool isWhiteHeal, u32 regionNo) {
    DDON_STUB("uHuman::healHp")
    return {};
}

void uHuman::healStaminaItem(f32 healStamina) {
    mStaminaCtrl.requestExternalUpdate(healStamina, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 16u, cStaminaCtrl::PRIO_MAX);
    mIsRequestUseStaminaItem = true;
}

__attribute__((weak)) void uHuman::applyHealVisual(cHitInfoAfter* pHitInfo, nObjCollision::CALC_DAMADE_MODE* mode) {
    DDON_STUB("uHuman::applyHealVisual")
    /* stub */
}

__attribute__((weak)) void uHuman::adjustAbilityUpdate() {
    DDON_STUB("uHuman::adjustAbilityUpdate")
    /* stub */
}

__attribute__((weak)) void uHuman::adjustAbilityDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::adjustAbilityDamageAttackInfo")
    /* stub */
}

__attribute__((weak)) void uHuman::adjustAbilityDamageDefenceInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::adjustAbilityDamageDefenceInfo")
    /* stub */
}

__attribute__((weak)) void uHuman::adjustAbilityElementAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHuman::adjustAbilityElementAttackInfo")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::startInstantDie() {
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
    if ((this->uDDOModel::mUnitId & 8u) != 0) {
        mInstantDieRno = 1;
    } else {
        setSafePosDie();
    }
}

__attribute__((weak)) void uHuman::startHugeble() {
    DDON_STUB("uHuman::startHugeble")
    /* stub */
}

void uHuman::startBaphometWarp() {
    mBaphometWarpRno = 4;
}

__attribute__((weak)) void uHuman::reqBaphometWarpEffect(const MtVector3& ef_pos, const bool is_start) {
    DDON_STUB("uHuman::reqBaphometWarpEffect")
    /* stub */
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

__attribute__((weak)) void uHuman::callEffectUseHealItem() {
    DDON_STUB("uHuman::callEffectUseHealItem")
    /* stub */
}

__attribute__((weak)) void uHuman::resetRotationY() {
    DDON_STUB("uHuman::resetRotationY")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::involvedCondition(u32 condition, bool isCatch, u8 type, cShlConditionInfo coninfo) {
    DDON_STUB("uHuman::involvedCondition")
    /* stub */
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

__attribute__((weak)) void uHuman::moveHugeble() {
    DDON_STUB("uHuman::moveHugeble")
    /* stub */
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

__attribute__((weak)) void uHuman::moveInsuranceWarp() {
    DDON_STUB("uHuman::moveInsuranceWarp")
    /* stub */
}

__attribute__((weak)) void uHuman::setSafePosDie() {
    DDON_STUB("uHuman::setSafePosDie")
    /* stub */
}

__attribute__((weak)) void uHuman::setSafePosDown() {
    DDON_STUB("uHuman::setSafePosDown")
    /* stub */
}

__attribute__((weak)) void uHuman::checkDeadConsistency() {
    DDON_STUB("uHuman::checkDeadConsistency")
    /* stub */
}

void uHuman::checkStaminaOut() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool uHuman::registerEnchantUid(u32 uid, f32 interval_time) {
    DDON_STUB("uHuman::registerEnchantUid")
    return {};
}

__attribute__((weak)) void uHuman::updateCircleBit() {
    DDON_STUB("uHuman::updateCircleBit")
    /* stub */
}

__attribute__((weak)) void uHuman::killCircleBit(u32 id) {
    DDON_STUB("uHuman::killCircleBit")
    /* stub */
}

__attribute__((weak)) void uHuman::reqCircleBitShell(u8 type) {
    DDON_STUB("uHuman::reqCircleBitShell")
    /* stub */
}

__attribute__((weak)) u32 uHuman::getActiveShiftCircleValue(u32 id) {
    DDON_STUB("uHuman::getActiveShiftCircleValue")
    return {};
}

__attribute__((weak)) void uHuman::checkLadder(uDDOModel* pLadder, u16 uid) {
    DDON_STUB("uHuman::checkLadder")
    /* stub */
}

__attribute__((weak)) void uHuman::requestJustEffect() {
    if (!isMaster() || !mIsPlayer) {
        return;
    }
    
    // workaround
    alignas(sEffectExt::EfcParam) unsigned char t1[sizeof(sEffectExt::EfcParam)];
    sEffectExt::EfcParam& t2 = *reinterpret_cast<sEffectExt::EfcParam*>(t1);
    
    t2.mPosition = MtVector3::Zero;
    t2.mDirection = MtVector3::Zero;
    t2.mMaterialFlag = 0;
    t2.mScale = MtVector3::One;
    t2.mOptionFlag = 0;
    t2.mMoveLine = LINE_21;
    t2.mCorrectColor.rgba = 0;
    t2.mLoopFrame = -1;
    t2.mAxisType = 6;
    t2.mOrder = 4;
    t2.mExclusionTraits = 0;
    t2.mMotSync = 0;
    t2.mMotSyncLeave = 0;
    t2.mMotSyncFreeSpeed = 0;
    t2.__Reserve__ = 0;
    t2.mMotSyncStartFrame = 0.0f;
    t2.mMotSyncEndFrame = 0.0f;
    t2.mMotSyncMotionNo = 0xffff;
    t2.mMotSyncBlendIndex = 0xff;
    t2.mDispCtrlFlag = 0;
    t2.mpParent = this;
    t2.mJointNo = -1;
    
    rEffectProvider* t3 = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(t3, 3, 6, t2, this);
}

__attribute__((weak)) void uHuman::setShellBloodOrb(const MtVector3& pos) {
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

__attribute__((weak)) bool uHuman::checkOcdActConsistency(u32 ocdId) {
    DDON_STUB("uHuman::checkOcdActConsistency")
    return {};
}

__attribute__((weak)) void uHuman::setTouch(uDDOModel* pUnit, bool isTouchSave) {
    DDON_STUB("uHuman::setTouch")
    /* stub */
}

void uHuman::setPawnTalkTouch(uDDOModel* pReqOwner) {
    // Approximate from the ELF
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

__attribute__((weak)) void uHuman::callLevelUpDraw(u32 level) {
    // workaround
    alignas(sEffectExt::EfcParam) unsigned char t1[sizeof(sEffectExt::EfcParam)];
    sEffectExt::EfcParam& param = *reinterpret_cast<sEffectExt::EfcParam*>(t1);
    
    param.mPosition = MtVector3::Zero;
    param.mDirection = MtVector3::Zero;
    param.mMaterialFlag = 0;
    param.mScale = MtVector3::One;
    param.mOptionFlag = 0;
    param.mMoveLine = LINE_21;
    param.mCorrectColor.rgba = 0;
    param.mLoopFrame = -1;
    param.mAxisType = 6;
    param.mOrder = 4;
    param.mExclusionTraits = 0;
    param.mMotSync = 0;
    param.mMotSyncLeave = 0;
    param.mMotSyncFreeSpeed = 0;
    param.__Reserve__ = 0;
    param.mMotSyncStartFrame = 0.0f;
    param.mMotSyncEndFrame = 0.0f;
    param.mMotSyncMotionNo = 0xffff;
    param.mMotSyncBlendIndex = 0xff;
    param.mDispCtrlFlag = 0;
    param.mpParent = this;
    param.mJointNo = -1;
    
    sEffectExt* t2 = static_cast<sEffectExt*>(sEffect::getInstance());
    t2->setEffect(t2->getCommonEPV(sEffectExt::COMMON_EPV_TYPE_00), 1, 3, param, this);
    requestOutline(sEffectExt::OUTLINE_LV_UP);
}

void uHuman::setEndDieAction() {
    // Approximate from the ELF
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
        if ((this->uDDOModel::mUnitId & 8u) != 0) {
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

__attribute__((weak)) void uHuman::LeadToInvincible() {
    DDON_STUB("uHuman::LeadToInvincible")
    /* stub */
}

u32 uHuman::convertJobCommonMotion(u32 motNo, bool isBattle) {
    if (isBattle && !cContextInterface::isCustomWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(1))) {
        return motNo;
    }
    return (getMotionInfo(motNo | 768u) == nullptr) ? motNo : (motNo | 768u);
}

__attribute__((weak)) bool uHuman::isEventEndWaitSet() {
    DDON_STUB("uHuman::isEventEndWaitSet")
    return {};
}

bool uHuman::isEventBusy() const {
    // Approximate from the ELF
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
    // Approximate from the ELF
    return static_cast<bool>(cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) & 1u);
}

__attribute__((weak)) nHumanBow::stNetData uHuman::popBowUpNetData() {
    DDON_STUB("uHuman::popBowUpNetData")
    __builtin_unreachable();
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
    // Approximate from the ELF
    return static_cast<bool>((cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) & 2u) >> 1);
}

__attribute__((weak)) nHumanBow::stNetData uHuman::popBowLowNetData() {
    DDON_STUB("uHuman::popBowLowNetData")
    __builtin_unreachable();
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
    // Approximate from the ELF
    return static_cast<bool>((cContextInterface::getBowNetUpdateFlag(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) & 4u) >> 2);
}

__attribute__((weak)) nHumanBow::stNetData uHuman::popBowPeriodNetData() {
    DDON_STUB("uHuman::popBowPeriodNetData")
    __builtin_unreachable();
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
    // Approximate from the ELF
    if (!isPossibleDrawFromDrawBuffer()) {
        if (isMaster()) {
            if ((this->uDDOModel::mUnitId & 8u) != 0) {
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

__attribute__((weak)) bool uHuman::checkSupJob10InParty() {
    DDON_STUB("uHuman::checkSupJob10InParty")
    return {};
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

__attribute__((weak)) void uHuman::updateBakeWepEnchant() {
    DDON_STUB("uHuman::updateBakeWepEnchant")
    /* stub */
}

__attribute__((weak)) void uHuman::updateAwakeningBracelet() {
    DDON_STUB("uHuman::updateAwakeningBracelet")
    /* stub */
}

__attribute__((weak)) bool uHuman::isAwakeningActive(nDDOModel::AWAKENING_BRACELET_TYPE type) {
    DDON_STUB("uHuman::isAwakeningActive")
    return {};
}

__attribute__((weak)) void uHuman::setDeadEffect() {
    if (mpDeadEffect != nullptr) {
        return;
    }
    
    rEffectProvider* pEpv = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
    
    // workaround
    alignas(sEffectExt::EfcParam) unsigned char t1[sizeof(sEffectExt::EfcParam)];
    sEffectExt::EfcParam& param = *reinterpret_cast<sEffectExt::EfcParam*>(t1);
    
    param.mPosition = MtVector3::Zero;
    param.mDirection = MtVector3::Zero;
    param.mMaterialFlag = 0;
    param.mScale = MtVector3::One;
    param.mOptionFlag = 0;
    param.mMoveLine = LINE_21;
    param.mCorrectColor.rgba = 0;
    param.mLoopFrame = -1;
    param.mAxisType = 6;
    param.mOrder = 4;
    param.mExclusionTraits = 0;
    param.mMotSync = 0;
    param.mMotSyncLeave = 0;
    param.mMotSyncFreeSpeed = 0;
    param.__Reserve__ = 0;
    param.mMotSyncStartFrame = 0.0f;
    param.mMotSyncEndFrame = 0.0f;
    param.mMotSyncMotionNo = 0xffff;
    param.mMotSyncBlendIndex = 0xff;
    param.mDispCtrlFlag = 0;
    param.mpParent = this;
    param.mJointNo = -1;
    
    mpDeadEffect = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 6, 0, param, this);
}

void uHuman::endDeadEffect() {
    if (mpDeadEffect == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpDeadEffect, 4u);
    mpDeadEffect = nullptr;
}

__attribute__((weak)) void uHuman::updateDeadEffectPos() {
    DDON_STUB("uHuman::updateDeadEffectPos")
    /* stub */
}

__attribute__((weak)) void uHuman::requestCraftEnchantMode(uDDOModel* pTarget, bool isForceMain) {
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

__attribute__((weak)) void uHuman::checkCheatAddVelocity() {
    DDON_STUB("uHuman::checkCheatAddVelocity")
    /* stub */
}

__attribute__((weak)) void uHuman::checkCheatChageBefore() {
    DDON_STUB("uHuman::checkCheatChageBefore")
    /* stub */
}

__attribute__((weak)) void uHuman::checkCheatChageUpdateAfter() {
    DDON_STUB("uHuman::checkCheatChageUpdateAfter")
    /* stub */
}

__attribute__((weak)) void uHuman::checkCalcCharge() {
    DDON_STUB("uHuman::checkCalcCharge")
    /* stub */
}

void uHuman::setPawnEscapeInvincible() {
    if ((this->uDDOModel::mUnitId & 64u) == 0) {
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

__attribute__((weak)) bool uHuman::isCanCsChangeAction() {
    DDON_STUB("uHuman::isCanCsChangeAction")
    return {};
}

__attribute__((weak)) void uHuman::updateCsChange() {
    DDON_STUB("uHuman::updateCsChange")
    /* stub */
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (getOcdCtrlPtr() != nullptr) {
        if (getOcdCtrlPtr()->isOcdActive(4126u)) {
            return false;
        }
    }
    return true;
}

__attribute__((weak)) bool uHuman::isDashAction() const {
    DDON_STUB("uHuman::isDashAction")
    return {};
}

void uHuman::requestSafePosSetLand() {
    if (mpSafePos == nullptr) {
        return;
    }
    mpSafePos->requestSafePosSetLand();
}

inline uHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::MyDTI uHuman::DTI("uHuman", &::uCharacter::DTI, 14192ul, 0u, 0u);

alignas(16) unsigned char uHuman_mScrCapsuleUnder_bytes[16] __asm__("_ZN6uHuman16mScrCapsuleUnderE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char uHuman_mAbilityVsEnemyAttackTable_bytes[128] __asm__("_ZN6uHuman26mAbilityVsEnemyAttackTableE") = {0x01, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xc8, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x49, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x7d, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xad, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x94, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0xaf, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x96, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0xdf, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0xe1, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x92, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0xac, 0x01, 0x00, 0x00};

alignas(4) unsigned char uHuman_mAbilityVsEnemyDefenceTable_bytes[128] __asm__("_ZN6uHuman27mAbilityVsEnemyDefenceTableE") = {0x01, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xc7, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x31, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x4a, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x7c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xac, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x93, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0xae, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x95, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0xde, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0xe0, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x91, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0xab, 0x01, 0x00, 0x00};

alignas(4) unsigned char uHuman_mAbilitySkillupTable_bytes[1344] __asm__("_ZN6uHuman20mAbilitySkillupTableE") = {0x28, 0x01, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x29, 0x01, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x2b, 0x01, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x2c, 0x01, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x2e, 0x01, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x2f, 0x01, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x31, 0x01, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x32, 0x01, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x34, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x35, 0x01, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x37, 0x01, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x38, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x3a, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x3b, 0x01, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3d, 0x01, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3e, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x40, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x41, 0x01, 0x00, 0x00, 0x22, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x43, 0x01, 0x00, 0x00, 0x23, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x44, 0x01, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x46, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x47, 0x01, 0x00, 0x00, 0x22, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x49, 0x01, 0x00, 0x00, 0x23, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4a, 0x01, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4c, 0x01, 0x00, 0x00, 0x25, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4d, 0x01, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4f, 0x01, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x4f, 0x01, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x50, 0x01, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x52, 0x01, 0x00, 0x00, 0x25, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x53, 0x01, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x55, 0x01, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x55, 0x01, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x56, 0x01, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x58, 0x01, 0x00, 0x00, 0x29, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x59, 0x01, 0x00, 0x00, 0x2a, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x5b, 0x01, 0x00, 0x00, 0x2b, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x5c, 0x01, 0x00, 0x00, 0x2c, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x5e, 0x01, 0x00, 0x00, 0x29, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x5f, 0x01, 0x00, 0x00, 0x2a, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x61, 0x01, 0x00, 0x00, 0x2b, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x62, 0x01, 0x00, 0x00, 0x2c, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x64, 0x01, 0x00, 0x00, 0x2d, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x65, 0x01, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x67, 0x01, 0x00, 0x00, 0x2d, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x68, 0x01, 0x00, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x6a, 0x01, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x6b, 0x01, 0x00, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x6d, 0x01, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x6e, 0x01, 0x00, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x70, 0x01, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x71, 0x01, 0x00, 0x00, 0x31, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x73, 0x01, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x73, 0x01, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x74, 0x01, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x76, 0x01, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x77, 0x01, 0x00, 0x00, 0x31, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x79, 0x01, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x79, 0x01, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x7a, 0x01, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x7c, 0x01, 0x00, 0x00, 0x33, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x7d, 0x01, 0x00, 0x00, 0x34, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x7f, 0x01, 0x00, 0x00, 0x35, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x80, 0x01, 0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x82, 0x01, 0x00, 0x00, 0x33, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x83, 0x01, 0x00, 0x00, 0x34, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x85, 0x01, 0x00, 0x00, 0x35, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x86, 0x01, 0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x88, 0x01, 0x00, 0x00, 0x37, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x89, 0x01, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x8b, 0x01, 0x00, 0x00, 0x39, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x8c, 0x01, 0x00, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x8e, 0x01, 0x00, 0x00, 0x37, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x8f, 0x01, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x91, 0x01, 0x00, 0x00, 0x39, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x92, 0x01, 0x00, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xad, 0x01, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xae, 0x01, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xaf, 0x01, 0x00, 0x00, 0x41, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb0, 0x01, 0x00, 0x00, 0x42, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb3, 0x01, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb4, 0x01, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb5, 0x01, 0x00, 0x00, 0x41, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xb6, 0x01, 0x00, 0x00, 0x42, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};

__attribute__((weak)) MtObject* uHuman::MyDTI::newInstance() const {
    return new (16u) uHuman;
}

const MtDTI& uHuman::cEnemyClimbInfo::getDTI() const {
    return uHuman::cEnemyClimbInfo::DTI;
}

__attribute__((weak)) void uHuman::cEnemyClimbInfo::operator delete(void* p_addr) {
    uHuman::cEnemyClimbInfo::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) void uHuman::cEnemyClimbInfo::init() {
    // Approximate from the ELF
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
    mStableLMat.m[1].x = MtMatrix::Identity.m[1].x;
    mStableLMat.m[1].y = MtMatrix::Identity.m[1].y;
    mStableLMat.m[1].z = MtMatrix::Identity.m[1].z;
    mStableLMat.m[1].w = MtMatrix::Identity.m[1].w;
    mStableLMat.m[2].x = MtMatrix::Identity.m[2].x;
    mStableLMat.m[2].y = MtMatrix::Identity.m[2].y;
    mStableLMat.m[2].z = MtMatrix::Identity.m[2].z;
    mStableLMat.m[2].w = MtMatrix::Identity.m[2].w;
    mStableLMat.m[3].x = MtMatrix::Identity.m[3].x;
    mStableLMat.m[3].y = MtMatrix::Identity.m[3].y;
    mStableLMat.m[3].z = MtMatrix::Identity.m[3].z;
    mStableLMat.m[3].w = MtMatrix::Identity.m[3].w;
    mStableWMat.m[0].x = MtMatrix::Identity.m[0].x;
    mStableWMat.m[0].y = MtMatrix::Identity.m[0].y;
    mStableWMat.m[0].z = MtMatrix::Identity.m[0].z;
    mStableWMat.m[0].w = MtMatrix::Identity.m[0].w;
    mStableWMat.m[1].x = MtMatrix::Identity.m[1].x;
    mStableWMat.m[1].y = MtMatrix::Identity.m[1].y;
    mStableWMat.m[1].z = MtMatrix::Identity.m[1].z;
    mStableWMat.m[1].w = MtMatrix::Identity.m[1].w;
    mStableWMat.m[2].x = MtMatrix::Identity.m[2].x;
    mStableWMat.m[2].y = MtMatrix::Identity.m[2].y;
    mStableWMat.m[2].z = MtMatrix::Identity.m[2].z;
    mStableWMat.m[2].w = MtMatrix::Identity.m[2].w;
    mStableWMat.m[3].x = MtMatrix::Identity.m[3].x;
    mStableWMat.m[3].y = MtMatrix::Identity.m[3].y;
    mStableWMat.m[3].z = MtMatrix::Identity.m[3].z;
    mStableWMat.m[3].w = MtMatrix::Identity.m[3].w;
    mStableCapLDir = MtVector3::Zero;
    mOrgCapMat.m[0].x = MtMatrix::Identity.m[0].x;
    mOrgCapMat.m[0].y = MtMatrix::Identity.m[0].y;
    mOrgCapMat.m[0].z = MtMatrix::Identity.m[0].z;
    mOrgCapMat.m[0].w = MtMatrix::Identity.m[0].w;
    mOrgCapMat.m[1].x = MtMatrix::Identity.m[1].x;
    mOrgCapMat.m[1].y = MtMatrix::Identity.m[1].y;
    mOrgCapMat.m[1].z = MtMatrix::Identity.m[1].z;
    mOrgCapMat.m[1].w = MtMatrix::Identity.m[1].w;
    mOrgCapMat.m[2].x = MtMatrix::Identity.m[2].x;
    mOrgCapMat.m[2].y = MtMatrix::Identity.m[2].y;
    mOrgCapMat.m[2].z = MtMatrix::Identity.m[2].z;
    mOrgCapMat.m[2].w = MtMatrix::Identity.m[2].w;
    mOrgCapMat.m[3].x = MtMatrix::Identity.m[3].x;
    mOrgCapMat.m[3].y = MtMatrix::Identity.m[3].y;
    mOrgCapMat.m[3].z = MtMatrix::Identity.m[3].z;
    mOrgCapMat.m[3].w = MtMatrix::Identity.m[3].w;
    mCurrentCapMat.m[0].x = MtMatrix::Identity.m[0].x;
    mCurrentCapMat.m[0].y = MtMatrix::Identity.m[0].y;
    mCurrentCapMat.m[0].z = MtMatrix::Identity.m[0].z;
    mCurrentCapMat.m[0].w = MtMatrix::Identity.m[0].w;
    mCurrentCapMat.m[1].x = MtMatrix::Identity.m[1].x;
    mCurrentCapMat.m[1].y = MtMatrix::Identity.m[1].y;
    mCurrentCapMat.m[1].z = MtMatrix::Identity.m[1].z;
    mCurrentCapMat.m[1].w = MtMatrix::Identity.m[1].w;
    mCurrentCapMat.m[2].x = MtMatrix::Identity.m[2].x;
    mCurrentCapMat.m[2].y = MtMatrix::Identity.m[2].y;
    mCurrentCapMat.m[2].z = MtMatrix::Identity.m[2].z;
    mCurrentCapMat.m[2].w = MtMatrix::Identity.m[2].w;
    mCurrentCapMat.m[3].x = MtMatrix::Identity.m[3].x;
    mCurrentCapMat.m[3].y = MtMatrix::Identity.m[3].y;
    mCurrentCapMat.m[3].z = MtMatrix::Identity.m[3].z;
    mCurrentCapMat.m[3].w = MtMatrix::Identity.m[3].w;
    mTgtPos = MtVector3::Zero;
    mTgtQuat.x = MtQuaternion::Identity.x;
    mTgtQuat.y = MtQuaternion::Identity.y;
    mTgtQuat.z = MtQuaternion::Identity.z;
    mTgtQuat.w = MtQuaternion::Identity.w;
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

inline uHuman::cEnemyClimbInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::cEnemyClimbInfo::MyDTI uHuman::cEnemyClimbInfo::DTI("uHuman::cEnemyClimbInfo", &::MtObject::DTI, 688ul, 0u, 0u);

__attribute__((weak)) MtObject* uHuman::cEnemyClimbInfo::MyDTI::newInstance() const {
    DDON_STUB("uHuman::cEnemyClimbInfo::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) void uHuman::cAutoRunInfo::update(f32 deltaTime) {
    DDON_STUB("uHuman::cAutoRunInfo::update")
    /* stub */
}

const MtDTI& uHuman::cHealSeCaller::getDTI() const {
    return uHuman::cHealSeCaller::DTI;
}

__attribute__((weak)) void uHuman::cHealSeCaller::createProperty(MtPropertyList& proplist) {
}

inline uHuman::cHealSeCaller::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::cHealSeCaller::MyDTI uHuman::cHealSeCaller::DTI("uHuman::cHealSeCaller", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* uHuman::cHealSeCaller::MyDTI::newInstance() const {
    return new (16u) uHuman::cHealSeCaller;
}

const MtDTI& uHuman::cLimitActCtrl::getDTI() const {
    return uHuman::cLimitActCtrl::DTI;
}

__attribute__((weak)) void uHuman::cLimitActCtrl::createProperty(MtPropertyList& proplist) {
}

bool uHuman::cLimitActCtrl::isLimited(s32 actID) {
    // Approximate from the ELF
    for (u32 i = 0; i <= 15u; i = i + 1u) {
        if (mLimitActList.elems[i].mIsLimited) {
            if (mLimitActList.elems[i].mActID == actID) {
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) void uHuman::cLimitActCtrl::setLimitedActInfo(s32 actID, bool isLimited) {
    DDON_STUB("uHuman::cLimitActCtrl::setLimitedActInfo")
    /* stub */
}

inline uHuman::cLimitActCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::cLimitActCtrl::MyDTI uHuman::cLimitActCtrl::DTI("uHuman::cLimitActCtrl", &::MtObject::DTI, 136ul, 0u, 0u);

MtObject* uHuman::cLimitActCtrl::MyDTI::newInstance() const {
    // Approximate from the ELF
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

inline uHuman::cBlendMotionCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHuman::cBlendMotionCtrl::MyDTI uHuman::cBlendMotionCtrl::DTI("uHuman::cBlendMotionCtrl", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* uHuman::cBlendMotionCtrl::MyDTI::newInstance() const {
    return new (16u) uHuman::cBlendMotionCtrl;
}

template MtTypedArray<cHitGeom>::~MtTypedArray();

template MtTypedArray<uJobEquip>::~MtTypedArray();

