// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cJob06Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitNode.h"
#include "cHmMagicChantAction.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cKeyCustom.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpChantCommand.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpInput.h"
#include "cpJob06.h"
#include "cpKeyCommand.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRotateCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpStateManager.h"
#include "ctl_storageArray.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "rEffectProvider.h"
#include "rMagicChantParam.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "sObjCondition.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob06AnchorDischarge::getDTI() const {
    return cJob06AnchorDischarge::DTI;
}

void cJob06AnchorDischarge::preInit() {
    this->cAction::preInit();
    if (!mpModel->mIsHuman) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) == 0) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) + 40)) != 6) {
        return;
    }
    uHuman* pHu = reinterpret_cast<uHuman*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 12128));
    mpModel->setMgcAdjust(pHu->mScale.z);
}

__attribute__((weak)) void cJob06AnchorDischarge::init() {
    DDON_STUB("cJob06AnchorDischarge::init")
    /* stub */
}

__attribute__((weak)) void cJob06AnchorDischarge::move() {
    DDON_STUB("cJob06AnchorDischarge::move")
    /* stub */
}

void cJob06AnchorDischarge::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
    if (mIsPutCol) {
        mIsPutCol = false;
        if (static_cast<int>(mSkillLv) > 5) {
            mpHuman->getObjCollisionPtr()->killNode(2u, 5u);
        } else {
            mpHuman->getObjCollisionPtr()->killNode(2u, 1u);
        }
    }
    if (static_cast<int>(mSkillLv) > 5) {
        mpHuman->getObjCollisionPtr()->killNode(2u, 7u);
    }
    if (!mIsPutBombCol) {
        mpHuman->getObjCollisionPtr()->killNode(2u, 3u);
        sSound* t0 = sSound::getInstance();
        static_cast<sSoundExt*>(t0)->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), 100u, static_cast<MtObject*>(mpHuman));
        if (mpHuman->mpContextPlayerInfo == nullptr) {
            uDDOModel* t1 = mpModel;
            if (t1->isMaster()) {
                if (t1->mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                }
            }
        } else {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                    }
                }
            } else {
                mpHuman->mpJob06->finishChainLight();
                mpHuman->mpJob06->finishAnchorLightning();
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                    }
                }
            }
        }
    } else {
        mpHuman->getObjCollisionPtr()->killNode(2u, 9u);
        mpHuman->getObjCollisionPtr()->killNode(2u, 3u);
        sSound* t0 = sSound::getInstance();
        static_cast<sSoundExt*>(t0)->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), 100u, static_cast<MtObject*>(mpHuman));
        if (mpHuman->mpContextPlayerInfo == nullptr) {
            uDDOModel* t1 = mpModel;
            if (t1->isMaster()) {
                if (t1->mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                }
            }
        } else {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                    }
                }
            } else {
                mpHuman->mpJob06->finishChainLight();
                mpHuman->mpJob06->finishAnchorLightning();
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                    }
                }
            }
        }
    }
}

__attribute__((weak)) MtObject* cJob06AnchorDischarge::MyDTI::newInstance() const {
    DDON_STUB("cJob06AnchorDischarge::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob06AnchorDischargeEnd::getDTI() const {
    return cJob06AnchorDischargeEnd::DTI;
}

void cJob06AnchorDischargeEnd::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4158u);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
    mpModel->setDDOMotion(MOT_BASE, 1161u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mpHuman->getActMgrPtr()->getActionNo() != 4165) {
        return;
    }
    mpHuman->mpJob06->killCS14Shl();
}

void cJob06AnchorDischargeEnd::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob06AnchorDischargeEnd::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob06AnchorDischargeEnd::MyDTI::newInstance() const {
    return new (16u) cJob06AnchorDischargeEnd;
}

const MtDTI& cJob06AnchorDischargeStart::getDTI() const {
    return cJob06AnchorDischargeStart::DTI;
}

__attribute__((weak)) void cJob06AnchorDischargeStart::init() {
    DDON_STUB("cJob06AnchorDischargeStart::init")
    /* stub */
}

void cJob06AnchorDischargeStart::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
}

void cJob06AnchorDischargeStart::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob06AnchorDischargeStart::MyDTI::newInstance() const {
    return new (16u) cJob06AnchorDischargeStart;
}

const MtDTI& cJob06AnchorFailed::getDTI() const {
    return cJob06AnchorFailed::DTI;
}

void cJob06AnchorFailed::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4158u);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
    mpModel->setDDOMotion(MOT_BASE, 1162u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob06AnchorFailed::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob06AnchorFailed::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob06AnchorFailed::MyDTI::newInstance() const {
    return new (16u) cJob06AnchorFailed;
}

const MtDTI& cJob06BackStep::getDTI() const {
    return cJob06BackStep::DTI;
}

void cJob06BackStep::preInit() {
    this->cAction::preInit();
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->isMaster()) {
        if (t0->getInputPtr()->mMoveInfo.type != 0) {
            t0->setFinalDir(t0->getInputPtr()->mMoveInfo.dir, -1.0f);
            cContextInterface::setNetDir(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, t0->getInputPtr()->mMoveInfo.angle + 3.1415927f);
        }
    } else {
        f32 t1 = cContextInterface::getNetDir(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
        t0->setFinalAngleY(t1, -1.0f);
    }
}

__attribute__((weak)) void cJob06BackStep::init() {
    DDON_STUB("cJob06BackStep::init")
    /* stub */
}

void cJob06BackStep::move() {
    // Approximate from the ELF
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNo() == 8209) {
            mpHuman->getActMgrPtr()->getActionNo();
            if (mBeforeAction <= 8191u) {
                mpHuman->mStaminaCtrl.mSleepRecover = true;
                f32 t0 = mpHuman->getMotionFrame(0u);
                if (t0 >= mpHuman->getJobAdjustParam(7u)) {
                    f32 accel = mpHuman->getJobAdjustParam(8u);
                    f32 t1 = nDDOMath::accelerate(mSpeed, mpHuman->mDeltaTime * (mAbilityRate * accel));
                    mSpeed = t1;
                    if (mSpeed > 0.0f) {
                        f32 t2 = mMoveVector.y;
                        f32 t3 = mMoveVector.z;
                        mpHuman->mVelocity.x = mMoveVector.x * t1;
                        mpHuman->mVelocity.y = t2 * t1;
                        mpHuman->mVelocity.z = t3 * t1;
                        mpHuman->mVelocity.pad_ = 0.0f;
                        if (isActionMotionEnd(MOT_BASE)) {
                            if (mIsNextChant) {
                                mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                            }
                            endAction();
                        }
                    } else {
                        mpHuman->mVelocity.x = MtVector3::Zero.x;
                        mpHuman->mVelocity.y = MtVector3::Zero.y;
                        mpHuman->mVelocity.z = MtVector3::Zero.z;
                        mpHuman->mVelocity.pad_ = 0.0f;
                        if (isActionMotionEnd(MOT_BASE)) {
                            if (mIsNextChant) {
                                mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                            }
                            endAction();
                        }
                    }
                } else {
                    f32 accel = mpHuman->getJobAdjustParam(9u);
                    f32 t1 = nDDOMath::accelerate(mSpeed, mpHuman->mDeltaTime * (mAbilityRate * accel));
                    mSpeed = t1;
                    if (mSpeed > 0.0f) {
                        f32 t2 = mMoveVector.y;
                        f32 t3 = mMoveVector.z;
                        mpHuman->mVelocity.x = mMoveVector.x * t1;
                        mpHuman->mVelocity.y = t2 * t1;
                        mpHuman->mVelocity.z = t3 * t1;
                        mpHuman->mVelocity.pad_ = 0.0f;
                        if (isActionMotionEnd(MOT_BASE)) {
                            if (mIsNextChant) {
                                mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                            }
                            endAction();
                        }
                    } else {
                        mpHuman->mVelocity.x = MtVector3::Zero.x;
                        mpHuman->mVelocity.y = MtVector3::Zero.y;
                        mpHuman->mVelocity.z = MtVector3::Zero.z;
                        mpHuman->mVelocity.pad_ = 0.0f;
                        if (isActionMotionEnd(MOT_BASE)) {
                            if (mIsNextChant) {
                                mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                            }
                            endAction();
                        }
                    }
                }
            } else {
                f32 t0 = mpHuman->getMotionFrame(0u);
                if (t0 >= mpHuman->getJobAdjustParam(7u)) {
                    f32 accel = mpHuman->getJobAdjustParam(8u);
                    f32 t1 = nDDOMath::accelerate(mSpeed, mpHuman->mDeltaTime * (mAbilityRate * accel));
                    mSpeed = t1;
                    if (mSpeed > 0.0f) {
                        f32 t2 = mMoveVector.y;
                        f32 t3 = mMoveVector.z;
                        mpHuman->mVelocity.x = mMoveVector.x * t1;
                        mpHuman->mVelocity.y = t2 * t1;
                        mpHuman->mVelocity.z = t3 * t1;
                        mpHuman->mVelocity.pad_ = 0.0f;
                        if (isActionMotionEnd(MOT_BASE)) {
                            if (mIsNextChant) {
                                mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                            }
                            endAction();
                        }
                    } else {
                        mpHuman->mVelocity.x = MtVector3::Zero.x;
                        mpHuman->mVelocity.y = MtVector3::Zero.y;
                        mpHuman->mVelocity.z = MtVector3::Zero.z;
                        mpHuman->mVelocity.pad_ = 0.0f;
                        if (isActionMotionEnd(MOT_BASE)) {
                            if (mIsNextChant) {
                                mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                            }
                            endAction();
                        }
                    }
                } else {
                    f32 accel = mpHuman->getJobAdjustParam(9u);
                    f32 t1 = nDDOMath::accelerate(mSpeed, mpHuman->mDeltaTime * (mAbilityRate * accel));
                    mSpeed = t1;
                    if (mSpeed > 0.0f) {
                        f32 t2 = mMoveVector.y;
                        f32 t3 = mMoveVector.z;
                        mpHuman->mVelocity.x = mMoveVector.x * t1;
                        mpHuman->mVelocity.y = t2 * t1;
                        mpHuman->mVelocity.z = t3 * t1;
                        mpHuman->mVelocity.pad_ = 0.0f;
                        if (isActionMotionEnd(MOT_BASE)) {
                            if (mIsNextChant) {
                                mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                            }
                            endAction();
                        }
                    } else {
                        mpHuman->mVelocity.x = MtVector3::Zero.x;
                        mpHuman->mVelocity.y = MtVector3::Zero.y;
                        mpHuman->mVelocity.z = MtVector3::Zero.z;
                        mpHuman->mVelocity.pad_ = 0.0f;
                        if (isActionMotionEnd(MOT_BASE)) {
                            if (mIsNextChant) {
                                mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                            }
                            endAction();
                        }
                    }
                }
            }
        } else {
            f32 t0 = mpHuman->getMotionFrame(0u);
            if (t0 >= mpHuman->getJobAdjustParam(7u)) {
                f32 accel = mpHuman->getJobAdjustParam(8u);
                f32 t1 = nDDOMath::accelerate(mSpeed, mpHuman->mDeltaTime * (mAbilityRate * accel));
                mSpeed = t1;
                if (mSpeed > 0.0f) {
                    f32 t2 = mMoveVector.y;
                    f32 t3 = mMoveVector.z;
                    mpHuman->mVelocity.x = mMoveVector.x * t1;
                    mpHuman->mVelocity.y = t2 * t1;
                    mpHuman->mVelocity.z = t3 * t1;
                    mpHuman->mVelocity.pad_ = 0.0f;
                    if (isActionMotionEnd(MOT_BASE)) {
                        if (mIsNextChant) {
                            mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                        }
                        endAction();
                    }
                } else {
                    mpHuman->mVelocity.x = MtVector3::Zero.x;
                    mpHuman->mVelocity.y = MtVector3::Zero.y;
                    mpHuman->mVelocity.z = MtVector3::Zero.z;
                    mpHuman->mVelocity.pad_ = 0.0f;
                    if (isActionMotionEnd(MOT_BASE)) {
                        if (mIsNextChant) {
                            mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                        }
                        endAction();
                    }
                }
            } else {
                f32 accel = mpHuman->getJobAdjustParam(9u);
                f32 t1 = nDDOMath::accelerate(mSpeed, mpHuman->mDeltaTime * (mAbilityRate * accel));
                mSpeed = t1;
                if (mSpeed > 0.0f) {
                    f32 t2 = mMoveVector.y;
                    f32 t3 = mMoveVector.z;
                    mpHuman->mVelocity.x = mMoveVector.x * t1;
                    mpHuman->mVelocity.y = t2 * t1;
                    mpHuman->mVelocity.z = t3 * t1;
                    mpHuman->mVelocity.pad_ = 0.0f;
                    if (isActionMotionEnd(MOT_BASE)) {
                        if (mIsNextChant) {
                            mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                        }
                        endAction();
                    }
                } else {
                    mpHuman->mVelocity.x = MtVector3::Zero.x;
                    mpHuman->mVelocity.y = MtVector3::Zero.y;
                    mpHuman->mVelocity.z = MtVector3::Zero.z;
                    mpHuman->mVelocity.pad_ = 0.0f;
                    if (isActionMotionEnd(MOT_BASE)) {
                        if (mIsNextChant) {
                            mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                        }
                        endAction();
                    }
                }
            }
        }
    } else {
        f32 t0 = mpHuman->getMotionFrame(0u);
        if (t0 >= mpHuman->getJobAdjustParam(7u)) {
            f32 accel = mpHuman->getJobAdjustParam(8u);
            f32 t1 = nDDOMath::accelerate(mSpeed, mpHuman->mDeltaTime * (mAbilityRate * accel));
            mSpeed = t1;
            if (mSpeed > 0.0f) {
                f32 t2 = mMoveVector.y;
                f32 t3 = mMoveVector.z;
                mpHuman->mVelocity.x = mMoveVector.x * t1;
                mpHuman->mVelocity.y = t2 * t1;
                mpHuman->mVelocity.z = t3 * t1;
                mpHuman->mVelocity.pad_ = 0.0f;
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mIsNextChant) {
                        mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                    }
                    endAction();
                }
            } else {
                mpHuman->mVelocity.x = MtVector3::Zero.x;
                mpHuman->mVelocity.y = MtVector3::Zero.y;
                mpHuman->mVelocity.z = MtVector3::Zero.z;
                mpHuman->mVelocity.pad_ = 0.0f;
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mIsNextChant) {
                        mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                    }
                    endAction();
                }
            }
        } else {
            f32 accel = mpHuman->getJobAdjustParam(9u);
            f32 t1 = nDDOMath::accelerate(mSpeed, mpHuman->mDeltaTime * (mAbilityRate * accel));
            mSpeed = t1;
            if (mSpeed > 0.0f) {
                f32 t2 = mMoveVector.y;
                f32 t3 = mMoveVector.z;
                mpHuman->mVelocity.x = mMoveVector.x * t1;
                mpHuman->mVelocity.y = t2 * t1;
                mpHuman->mVelocity.z = t3 * t1;
                mpHuman->mVelocity.pad_ = 0.0f;
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mIsNextChant) {
                        mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                    }
                    endAction();
                }
            } else {
                mpHuman->mVelocity.x = MtVector3::Zero.x;
                mpHuman->mVelocity.y = MtVector3::Zero.y;
                mpHuman->mVelocity.z = MtVector3::Zero.z;
                mpHuman->mVelocity.pad_ = 0.0f;
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mIsNextChant) {
                        mpHuman->getActionRequestPtr()->mEndAction = mBeforeAction;
                    }
                    endAction();
                }
            }
        }
    }
}

void cJob06BackStep::final() {
    if (mIsNextChant) {
        if (mpHuman->getChargeCtrlPtr() != nullptr) {
            mpHuman->mpChantCommand->mReqCommandPoseFlg = false;
            mpHuman->getChargeCtrlPtr()->mIsPoseCharge = false;
            mpHuman->getLockOnTargetMgrPtr()->setActive(true);
            mpHuman->getLockOnTargetMgrPtr()->init(1u, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC, nDDOModel::TYPE_ATTACK);
        }
    }
    this->cHumanActBase::final();
}

MtObject* cJob06BackStep::MyDTI::newInstance() const {
    return new (16u) cJob06BackStep;
}

const MtDTI& cJob06BlackHizePreShot::getDTI() const {
    return cJob06BlackHizePreShot::DTI;
}

void cJob06BlackHizePreShot::move() {
    cHmMagicChantCustomPreShot::move();
    if (nHumanActUtility::cheakSequence(*mpHuman, 9, 1, MOT_BASE) || mShotTimer >= mpMagChanPar->mShlBornFrame) {
        if (mpHuman->isPlayer()) {
            if (mpMagChanPar->mIsUseAutoRock && mIsUseLockon) {
                mpModel->setTargetPos(MtVector3(0.0f, 0.0f, 0.0f));
                cGeneralPoint* pLock;
                if (mpHuman->isLockOnTarget()) {
                    pLock = mpHuman->getMagicTarget();
                } else {
                    pLock = getLockonTarget(mpMagChanPar->mAutoRockRange, 72.0f);
                }
                if (pLock != nullptr) {
                    mpModel->setTargetPos(pLock->mPos);
                    mIsLockonPos = pLock->mPos;
                    mSetEffPos = getLockOnGroundPos();
                    mpHuman->setCameraExPos(pLock->mPos);
                    if (mpModel->getShlShotCtrlPtr() != nullptr && pLock->getDDOModelOwner() != nullptr) {
                        mpModel->getShlShotCtrlPtr()->setTargetUId(pLock->getDDOModelOwner()->getUnitParam());
                        mpModel->getShlShotCtrlPtr()->setLockOnIndex(pLock->mObjectID);
                    }
                } else if (mpMagChanPar->mIsAimTargetSpot) {
                    mSetEffPos = getDefaultGroundPos();
                }
            }
            mIsUseLockon = false;
        } else {
            mpModel->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
        }
    }
}

MtObject* cJob06BlackHizePreShot::MyDTI::newInstance() const {
    return new (16u) cJob06BlackHizePreShot;
}

const MtDTI& cJob06BlackHizeShot::getDTI() const {
    return cJob06BlackHizeShot::DTI;
}

void cJob06BlackHizeShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    // Approximate from the ELF
    bool t0 = mpHuman->isMaster();
    if (info == nullptr) {
        return;
    }
    if (!!t0) {
        return;
    }
    if (info->mTargetUId != 0) {
        return;
    }
    if (info->mLockOnIndex != 0) {
        return;
    }
    info->mLockOnIndex = -1;
}

MtObject* cJob06BlackHizeShot::MyDTI::newInstance() const {
    return new (16u) cJob06BlackHizeShot;
}

const MtDTI& cJob06BlackZoneShot::getDTI() const {
    return cJob06BlackZoneShot::DTI;
}

__attribute__((weak)) void cJob06BlackZoneShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    DDON_STUB("cJob06BlackZoneShot::ShlInitSub")
    /* stub */
}

MtObject* cJob06BlackZoneShot::MyDTI::newInstance() const {
    return new (16u) cJob06BlackZoneShot;
}

const MtDTI& cJob06BlizzardArrowBegin::getDTI() const {
    return cJob06BlizzardArrowBegin::DTI;
}

void cJob06BlizzardArrowBegin::init() {
    this->cHmMagicChantCustomBegin::init();
    uHuman* t1 = mpHuman;
    cpEffectProvider* t2 = t1->mpEffectProvider;
    rEffectProvider* pEpv = t2->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    rEffectProvider::EffectParam* pProParam = pEpv->mInfo.mEffectInfo.getEffectParam(0, 1);
    if (pProParam != nullptr) {
        s32 t5 = pProParam->getJointNo();
        uHuman* t6 = mpHuman;
        nHuman::CUSTOM_SKILL_ENUM t7 = mCustomSkillID;
        u32 t8 = t6->getCustomEffectEpvIndex(t7);
        bool t10 = nHumanActUtility::reqSetSynchronizeEffect(t6, t8, 0x40000000000000ul, 1u, 0, 1, t5, MtVector3::Zero);
    } else {
        uHuman* t6 = mpHuman;
        nHuman::CUSTOM_SKILL_ENUM t7 = mCustomSkillID;
        u32 t8 = t6->getCustomEffectEpvIndex(t7);
        bool t10 = nHumanActUtility::reqSetSynchronizeEffect(t6, t8, 0x40000000000000ul, 1u, 0, 1, -1, MtVector3::Zero);
    }
}

void cJob06BlizzardArrowBegin::move() {
    this->cHmMagicChantCustomBegin::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
}

MtObject* cJob06BlizzardArrowBegin::MyDTI::newInstance() const {
    return new (16u) cJob06BlizzardArrowBegin;
}

const MtDTI& cJob06BlizzardArrowNextBegin::getDTI() const {
    return cJob06BlizzardArrowNextBegin::DTI;
}

void cJob06BlizzardArrowNextBegin::init() {
    this->cHmMagicChantCustomNextChant::init();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
}

void cJob06BlizzardArrowNextBegin::move() {
    this->cHmMagicChantCustomNextChant::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
}

MtObject* cJob06BlizzardArrowNextBegin::MyDTI::newInstance() const {
    return new (16u) cJob06BlizzardArrowNextBegin;
}

const MtDTI& cJob06BlizzardArrowShot::getDTI() const {
    return cJob06BlizzardArrowShot::DTI;
}

void cJob06BlizzardArrowShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    mpHuman->getObjCollisionPtr()->makeSharedUID();
    info->copySharedUID(mpHuman->getObjCollisionPtr());
}

MtObject* cJob06BlizzardArrowShot::MyDTI::newInstance() const {
    return new (16u) cJob06BlizzardArrowShot;
}

const MtDTI& cJob06ChantClimbEnemyAttack::getDTI() const {
    return cJob06ChantClimbEnemyAttack::DTI;
}

__attribute__((weak)) void cJob06ChantClimbEnemyAttack::init() {
    DDON_STUB("cJob06ChantClimbEnemyAttack::init")
    /* stub */
}

__attribute__((weak)) void cJob06ChantClimbEnemyAttack::move() {
    DDON_STUB("cJob06ChantClimbEnemyAttack::move")
    /* stub */
}

void cJob06ChantClimbEnemyAttack::final() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 700u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    mpHuman->getChargeCtrlPtr()->requestChargeStop();
}

MtObject* cJob06ChantClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob06ChantClimbEnemyAttack;
}

const MtDTI& cJob06ClimbEnemyAttack::getDTI() const {
    return cJob06ClimbEnemyAttack::DTI;
}

__attribute__((weak)) void cJob06ClimbEnemyAttack::init() {
    DDON_STUB("cJob06ClimbEnemyAttack::init")
    /* stub */
}

void cJob06ClimbEnemyAttack::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        this->cHumanActBase::move();
        if (mpHuman->mMotion[0].isMotionEnd()) {
            endAction();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob06ClimbEnemyAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob06ClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob06ClimbEnemyAttack;
}

const MtDTI& cJob06ClimbEnemyAttackCancel::getDTI() const {
    return cJob06ClimbEnemyAttackCancel::DTI;
}

void cJob06ClimbEnemyAttackCancel::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1065u, true, 0u, 10.0f, 40.0f, 1.0f);
}

void cJob06ClimbEnemyAttackCancel::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        this->cHumanActBase::move();
        if (mpHuman->mMotion[0].isMotionEnd()) {
            endAction();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob06ClimbEnemyAttackCancel::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob06ClimbEnemyAttackCancel::MyDTI::newInstance() const {
    return new (16u) cJob06ClimbEnemyAttackCancel;
}

const MtDTI& cJob06FireBreath::getDTI() const {
    return cJob06FireBreath::DTI;
}

void cJob06FireBreath::preInit() {
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            pHu->mpJob06->setCS01LastShotRate(pHu->mpChantCommand->getBounusAtkRate());
        }
    }
    cHmMagicChantCustomShot::preInit();
}

MtObject* cJob06FireBreath::MyDTI::newInstance() const {
    return new (16u) cJob06FireBreath;
}

const MtDTI& cJob06FireBreathLv2::getDTI() const {
    return cJob06FireBreathLv2::DTI;
}

void cJob06FireBreathLv2::preInit() {
    this->cHmMagicChantCustomShot::preInit();
    if (!mpModel->mIsHuman) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) == 0) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) + 40)) != 6) {
        return;
    }
    uHuman* pHu = reinterpret_cast<uHuman*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 12128));
    mpModel->setMgcAdjust(pHu->mQuat.w);
}

MtObject* cJob06FireBreathLv2::MyDTI::newInstance() const {
    return new (16u) cJob06FireBreathLv2;
}

const MtDTI& cJob06Floating::getDTI() const {
    return cJob06Floating::DTI;
}

__attribute__((weak)) void cJob06Floating::init() {
    DDON_STUB("cJob06Floating::init")
    /* stub */
}

__attribute__((weak)) void cJob06Floating::move() {
    DDON_STUB("cJob06Floating::move")
    /* stub */
}

void cJob06Floating::final() {
    mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag & 0xFFF7FFFFFFFFFFFFul;
    this->cHumanActBase::final();
}

MtObject* cJob06Floating::MyDTI::newInstance() const {
    return new (16u) cJob06Floating;
}

const MtDTI& cJob06FrameWall::getDTI() const {
    return cJob06FrameWall::DTI;
}

void cJob06FrameWall::init() {
    this->cHmMagicChantCustomShot::init();
}

void cJob06FrameWall::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    mpHuman->getObjCollisionPtr()->makeSharedUID();
    info->copySharedUID(mpHuman->getObjCollisionPtr());
}

MtObject* cJob06FrameWall::MyDTI::newInstance() const {
    return new (16u) cJob06FrameWall;
}

const MtDTI& cJob06IceSpearBegin::getDTI() const {
    return cJob06IceSpearBegin::DTI;
}

void cJob06IceSpearBegin::init() {
    // Approximate from the ELF
    this->cHmMagicChantCustomBegin::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    if ((mpHuman->mpKeyCommand->mCstmBtnInfoTrg.attack2 & 1ul) != 0) {
        mpHuman->mpJob06->mIsPressAttack2 = true;
    } else {
        mpHuman->mpJob06->mIsPressAttack2 = false;
    }
}

MtObject* cJob06IceSpearBegin::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearBegin;
}

const MtDTI& cJob06IceSpearChargeShotSpear::getDTI() const {
    return cJob06IceSpearChargeShotSpear::DTI;
}

void cJob06IceSpearChargeShotSpear::preInit() {
    this->cHmMagicChantCustomShot::preInit();
    if (!mpModel->mIsHuman) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) == 0) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) + 40)) != 6) {
        return;
    }
    uHuman* pHu = reinterpret_cast<uHuman*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 12128));
    mpModel->setMgcAdjust(pHu->mScale.x);
}

__attribute__((weak)) void cJob06IceSpearChargeShotSpear::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    DDON_STUB("cJob06IceSpearChargeShotSpear::ShlInitSub")
    /* stub */
}

void cJob06IceSpearChargeShotSpear::init() {
    this->cHmMagicChantCustomShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mpHuman->mpJob06->mIceRemainingBullets == 1) {
        mpModel->setDDOMotion(MOT_BASE, 1206u, false, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(MOT_BASE, 1234u, false, 0u, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->mpJob06->decreaseIceRemainingBullets(true);
    mpHuman->mpJob06->killIceBarrett();
}

void cJob06IceSpearChargeShotSpear::move() {
    // Approximate from the ELF
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHmMagicChant<cHumanCustomBase>::move();
    if (mpMagChanPar != nullptr) {
        mIsUseLockon = false;
        uHuman* t0 = mpHuman;
        if (!t0->isMaster()) {
            uHuman* t3 = mpHuman;
            if (t3->isMaster()) {
                if (t3->uDDOModel::mIsPlayer) {
                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(130u, static_cast<const uDDOModel*>(mpHuman), false);
                }
            }
            if (!isActionMotionEnd(MOT_BASE)) {
                uDDOModel* t4 = mpModel;
                if (t4->isMaster()) {
                    if (t4->mIsPlayer) {
                        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
                        if (pCamera != nullptr) {
                            pCamera->mIsNoCtrlReq = true;
                        }
                    }
                }
            } else {
                endAction();
                uDDOModel* t4 = mpModel;
                if (t4->isMaster()) {
                    if (t4->mIsPlayer) {
                        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
                        if (pCamera != nullptr) {
                            pCamera->mIsNoCtrlReq = true;
                        }
                    }
                }
            }
        } else {
            if (!t0->uDDOModel::mIsPlayer) {
                uHuman* t3 = mpHuman;
                if (t3->isMaster()) {
                    if (t3->uDDOModel::mIsPlayer) {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(130u, static_cast<const uDDOModel*>(mpHuman), false);
                    }
                }
                if (!isActionMotionEnd(MOT_BASE)) {
                    uDDOModel* t4 = mpModel;
                    if (t4->isMaster()) {
                        if (t4->mIsPlayer) {
                            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
                            if (pCamera != nullptr) {
                                pCamera->mIsNoCtrlReq = true;
                            }
                        }
                    }
                } else {
                    endAction();
                    uDDOModel* t4 = mpModel;
                    if (t4->isMaster()) {
                        if (t4->mIsPlayer) {
                            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
                            if (pCamera != nullptr) {
                                pCamera->mIsNoCtrlReq = true;
                            }
                        }
                    }
                }
            } else {
                uHuman* t2 = mpHuman;
                MtVector3 frame56(cContextInterface::getTargetPos(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter));
                t2->mCameraExPos.x = frame56.x;
                t2->mCameraExPos.y = frame56.y;
                t2->mCameraExPos.z = frame56.z;
                t2->mCameraExPos.pad_ = 0.0f;
                uHuman* t3 = mpHuman;
                if (t3->isMaster()) {
                    if (t3->uDDOModel::mIsPlayer) {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(130u, static_cast<const uDDOModel*>(mpHuman), false);
                    }
                }
                if (!isActionMotionEnd(MOT_BASE)) {
                    uDDOModel* t4 = mpModel;
                    if (t4->isMaster()) {
                        if (t4->mIsPlayer) {
                            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
                            if (pCamera != nullptr) {
                                pCamera->mIsNoCtrlReq = true;
                            }
                        }
                    }
                } else {
                    endAction();
                    uDDOModel* t4 = mpModel;
                    if (t4->isMaster()) {
                        if (t4->mIsPlayer) {
                            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
                            if (pCamera != nullptr) {
                                pCamera->mIsNoCtrlReq = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

MtObject* cJob06IceSpearChargeShotSpear::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearChargeShotSpear;
}

const MtDTI& cJob06IceSpearMode::getDTI() const {
    return cJob06IceSpearMode::DTI;
}

void cJob06IceSpearMode::preInit() {
    this->cAction::preInit();
    if (!mpModel->mIsHuman) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) == 0) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) + 40)) != 6) {
        return;
    }
    uHuman* pHu = reinterpret_cast<uHuman*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 12128));
    mpModel->setMgcAdjust(pHu->mScale.x);
}

void cJob06IceSpearMode::paramInit() {
    mLockCameraNo = 107;
    mNonLockCameraNo = 130;
    mLockFollowCameraNo = 108;
    mWaitTopMot = 1220;
    mShotTopMot = 1222;
    mWaitBotMot = 1221;
    mWalkF_BotMot = 1228;
    mWalkB_BotMot = 1229;
    mWalkL_BotMot = 1230;
    mWalkR_BotMot = 1231;
    mShotBotMot = 1223;
    mTurnL_BotMot = 1226;
    mTurnR_BotMot = 1227;
    mShotNum = 3;
    mMoveSpd = 4.0f;
    mShotInterval = 7.0f;
    mShotSeTimer = 100.0f;
    mShotSeCallCount = 100;
}

__attribute__((weak)) void cJob06IceSpearMode::init() {
    DDON_STUB("cJob06IceSpearMode::init")
    /* stub */
}

__attribute__((weak)) void cJob06IceSpearMode::move() {
    DDON_STUB("cJob06IceSpearMode::move")
    /* stub */
}

void cJob06IceSpearMode::final() {
    this->cHmFreeMagic::final();
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    uDDOModel* t0 = mpModel;
    if (t0->isMaster()) {
        if (t0->mIsPlayer) {
            static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
        }
    }
    if (mpModel->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getChargeCtrlPtr()->endCharge();
    uHuman* t1 = mpHuman;
    if (!t1->isMaster()) {
        return;
    }
    if (!t1->uDDOModel::mIsPlayer) {
        return;
    }
    sSound* t2 = sSound::getInstance();
    rSoundRequest* t3 = mpHuman->mpMotionSe->getRequest(2u);
    static_cast<sSoundExt*>(t2)->requestSeEx(t3, 100u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
}

void cJob06IceSpearMode::initTop_Wait() {
    this->cHmFreeMagic::initTop_Wait();
    mIsCalledSe = false;
    mIsCanShot = true;
    mIsBeginCharge = false;
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    sSound* t1 = sSound::getInstance();
    static_cast<sSoundExt*>(t1)->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), 100u, static_cast<MtObject*>(mpHuman));
}

__attribute__((weak)) void cJob06IceSpearMode::moveTop_Wait() {
    DDON_STUB("cJob06IceSpearMode::moveTop_Wait")
    /* stub */
}

void cJob06IceSpearMode::finalTop_Wait() {
    this->cHmFreeMagic::finalTop_Wait();
    mIsCancelYoyaku = false;
    if (!mIsBeginCharge) {
        return;
    }
    if (mpModel->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getChargeCtrlPtr()->endCharge();
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    sSound* t1 = sSound::getInstance();
    static_cast<sSoundExt*>(t1)->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), 100u, static_cast<MtObject*>(mpHuman));
}

void cJob06IceSpearMode::initTop_Shot() {
    this->cHmFreeMagic::initTop_Shot();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
            mpHuman->mpJob06->decreaseIceRemainingBullets(false);
        }
    }
    mIsBeginCharge = false;
    mIsCanShot = false;
    mShotSeTimer = 0.0f;
    mShotSeCallCount = 0;
}

__attribute__((weak)) bool cJob06IceSpearMode::checkTop_PreShot() {
    DDON_STUB("cJob06IceSpearMode::checkTop_PreShot")
    return {};
}

__attribute__((weak)) void cJob06IceSpearMode::moveTop_Shot() {
    DDON_STUB("cJob06IceSpearMode::moveTop_Shot")
    /* stub */
}

MtObject* cJob06IceSpearMode::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearMode;
}

const MtDTI& cJob06IceSpearShot::getDTI() const {
    return cJob06IceSpearShot::DTI;
}

void cJob06IceSpearShot::preInit() {
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            pHu->mpJob06->setCS13LastShotRate(pHu->mpChantCommand->getBounusAtkRate());
        }
    }
    cHmMagicChantCustomShot::preInit();
}

void cJob06IceSpearShot::init() {
    this->cHmMagicChantCustomShot::init();
    mpHuman->getActionRequestPtr()->mEndAction = 4151;
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mSkillLv > 5) {
        mpHuman->mpJob06->resetIceRemainingBullets(true);
    } else {
        mpHuman->mpJob06->resetIceRemainingBullets(false);
    }
}

__attribute__((weak)) void cJob06IceSpearShot::move() {
    DDON_STUB("cJob06IceSpearShot::move")
    /* stub */
}

MtObject* cJob06IceSpearShot::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearShot;
}

const MtDTI& cJob06IceSpearShotEnd::getDTI() const {
    return cJob06IceSpearShotEnd::DTI;
}

void cJob06IceSpearShotEnd::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4147u);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_13);
    mpHuman->setDDOMotion(MOT_BLEND1, 1232u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setDDOMotion(MOT_BASE, 1233u, false, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getActMgrPtr()->getActionNo() != 4157) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    mpHuman->mpJob06->killIceBarrett();
}

void cJob06IceSpearShotEnd::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob06IceSpearShotEnd::final() {
    this->cHumanActBase::final();
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->resetCstmMotionList();
}

MtObject* cJob06IceSpearShotEnd::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearShotEnd;
}

const MtDTI& cJob06IceSpearShotSpearPre::getDTI() const {
    return cJob06IceSpearShotSpearPre::DTI;
}

void cJob06IceSpearShotSpearPre::init() {
    this->cHmMagicChantCustomPreShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr()->getActionNo() != 4155) {
        return;
    }
    if (mpHuman->mpJob06->mIceRemainingBullets > 1u) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->setMotionBlendRate(1u, 0.0f);
        mpModel->setDDOMotion(MOT_BASE, 1234u, false, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob06IceSpearShotSpearPre::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHmMagicChantCustomPreShot::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
    if (pCamera == nullptr) {
        return;
    }
    pCamera->mIsNoCtrlReq = true;
}

void cJob06IceSpearShotSpearPre::final() {
    this->cHmMagicChantCustomPreShot::final();
}

__attribute__((weak)) MtObject* cJob06IceSpearShotSpearPre::MyDTI::newInstance() const {
    DDON_STUB("cJob06IceSpearShotSpearPre::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob06LightningAnchorShot::getDTI() const {
    return cJob06LightningAnchorShot::DTI;
}

void cJob06LightningAnchorShot::preInit() {
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            pHu->mpJob06->setCS14LastShotRate(pHu->mpChantCommand->getBounusAtkRate());
        }
    }
    cHmMagicChantCustomShot::preInit();
}

void cJob06LightningAnchorShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    mpHuman->mpJob06->initCS14Timer(static_cast<u32>(mSkillLv));
}

MtObject* cJob06LightningAnchorShot::MyDTI::newInstance() const {
    return new (16u) cJob06LightningAnchorShot;
}

const MtDTI& cJob06MeteorFallBegin::getDTI() const {
    return cJob06MeteorFallBegin::DTI;
}

void cJob06MeteorFallBegin::init() {
    this->cHmMagicChantCustomBegin::init();
    uHuman* t1 = mpHuman;
    cpEffectProvider* t2 = t1->mpEffectProvider;
    rEffectProvider* pEpv = t2->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    rEffectProvider::EffectParam* pProParam = pEpv->mInfo.mEffectInfo.getEffectParam(0, 3);
    if (pProParam != nullptr) {
        s32 t5 = pProParam->getJointNo();
        uHuman* t6 = mpHuman;
        nHuman::CUSTOM_SKILL_ENUM t7 = mCustomSkillID;
        u32 t8 = t6->getCustomEffectEpvIndex(t7);
        bool t10 = nHumanActUtility::reqSetSynchronizeEffect(t6, t8, 0x20000000000000ul, 1u, 0, 3, t5, MtVector3::Zero);
    } else {
        uHuman* t6 = mpHuman;
        nHuman::CUSTOM_SKILL_ENUM t7 = mCustomSkillID;
        u32 t8 = t6->getCustomEffectEpvIndex(t7);
        bool t10 = nHumanActUtility::reqSetSynchronizeEffect(t6, t8, 0x20000000000000ul, 1u, 0, 3, -1, MtVector3::Zero);
    }
    mSeTimer = 0.0f;
    mCount = 0;
}

void cJob06MeteorFallBegin::move() {
    this->cHmMagicChantCustomBegin::move();
    mSeTimer = mpHuman->getDeltaTime() + mSeTimer;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
    if (mSeTimer > static_cast<float>((mCount * 8) + 93)) {
        mCount = mCount + 1;
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
}

MtObject* cJob06MeteorFallBegin::MyDTI::newInstance() const {
    return new (16u) cJob06MeteorFallBegin;
}

const MtDTI& cJob06MeteorFallNextBegin::getDTI() const {
    return cJob06MeteorFallNextBegin::DTI;
}

void cJob06MeteorFallNextBegin::init() {
    this->cHmMagicChantCustomNextChant::init();
    mSeTimer = 0.0f;
    mCount = 0;
}

void cJob06MeteorFallNextBegin::move() {
    mSeTimer = mpHuman->getDeltaTime() + mSeTimer;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
    this->cHmMagicChantCustomNextChant::move();
    if (mSeTimer > static_cast<float>((mCount * 8) + 8)) {
        mCount = mCount + 1;
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
}

MtObject* cJob06MeteorFallNextBegin::MyDTI::newInstance() const {
    return new (16u) cJob06MeteorFallNextBegin;
}

const MtDTI& cJob06MeteorFallPreShot::getDTI() const {
    return cJob06MeteorFallPreShot::DTI;
}

void cJob06MeteorFallPreShot::move() {
    this->cHmMagicChantCustomPreShot::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
}

MtObject* cJob06MeteorFallPreShot::MyDTI::newInstance() const {
    return new (16u) cJob06MeteorFallPreShot;
}

const MtDTI& cJob06MeteorFallShot::getDTI() const {
    return cJob06MeteorFallShot::DTI;
}

__attribute__((weak)) void cJob06MeteorFallShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    DDON_STUB("cJob06MeteorFallShot::ShlInitSub")
    /* stub */
}

void cJob06MeteorFallShot::init() {
    this->cHmMagicChantCustomShot::init();
    mpHuman->getActionRequestPtr()->mEndAction = 15;
}

MtObject* cJob06MeteorFallShot::MyDTI::newInstance() const {
    return new (16u) cJob06MeteorFallShot;
}

const MtDTI& cJob06PreClimbEnemyAttack::getDTI() const {
    return cJob06PreClimbEnemyAttack::DTI;
}

void cJob06PreClimbEnemyAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1065u, true, 0u, 5.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob06PreClimbEnemyAttack::move() {
    mpModel->mObjStatus |= 0x20;
    cHumanActBase::move();
    if (mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB_06_CLIMB_ATTACK);
                endAction();
                return;
            }
        }
    }
    updateClimbInterpolatePos(*mpHuman);
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    followCapsule(climbInfo, mpHuman);
    if (!findClimbCapsuleError()) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_FALL);
        }
    }
}

void cJob06PreClimbEnemyAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob06PreClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob06PreClimbEnemyAttack;
}

const MtDTI& cJob06ProminentSphereBegin::getDTI() const {
    return cJob06ProminentSphereBegin::DTI;
}

void cJob06ProminentSphereBegin::init() {
    this->cHmMagicChantCustomBegin::init();
}

__attribute__((weak)) void cJob06ProminentSphereBegin::move() {
    DDON_STUB("cJob06ProminentSphereBegin::move")
    /* stub */
}

MtObject* cJob06ProminentSphereBegin::MyDTI::newInstance() const {
    return new (16u) cJob06ProminentSphereBegin;
}

const MtDTI& cJob06ProminentSphereControlSphere::getDTI() const {
    return cJob06ProminentSphereControlSphere::DTI;
}

void cJob06ProminentSphereControlSphere::init() {
    mIsUseLockon = false;
    if (mpLockTarget.mRefIdx <= -1) {
        mIsDeletePoint = true;
        mIsLockonTargetNow = false;
        mIsLockonTargetOld = false;
        this->cHmMagicChant<cHumanCustomBase>::init();
        getCustomSkillIDAndLevelFromActNo(4142u);
        mpHuman->setCstmMotionList(mCustomSkillID);
        mpHuman->setCstmCollision(mCustomSkillID);
        mpHuman->setCstmMotionSe(mCustomSkillID);
        cpEffectProvider* t0 = mpHuman->mpEffectProvider;
        t0->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
        mpModel->setDDOMotion(MOT_BASE, 1214u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getLockOnTargetMgrPtr()->setActive(false);
        uHuman* t1 = mpHuman;
        if (t1->getStateActionPtr() == nullptr) {
            if (mpHuman->mpContextPlayerInfo == nullptr) {
                nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                mSphereControlTimer = 0.0f;
                mMinSize = 0;
                mMaxSize = 100;
                if (static_cast<int>(mSkillLv) <= 5) {
                    mMinSize = 13;
                    mMaxSize = 75;
                }
                if (!mpHuman->uDDOModel::mIsPlayer) {
                    if (mpHuman->uDDOModel::mIsPawn) {
                        mAddSize = 1;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    mAddSize = 4;
                    mIsUseLockon = false;
                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                }
            } else {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                    nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (t1->isMaster()) {
                        uDDOModel* t2 = mpModel;
                        t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                        mNowTimer = 0;
                        mMaxTimer = 38;
                        mNowFov = 0.0f;
                        mTargetFov = 0.0f;
                        cpJob06* t4 = mpHuman->mpJob06;
                        t4->requestCS12Effect(t4->getCS12EffectPos());
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        cpJob06* t3 = mpHuman->mpJob06;
                        t3->setCS12EffectPos(mpModel->getTargetPos());
                        mNowTimer = 0;
                        mMaxTimer = 38;
                        mNowFov = 0.0f;
                        mTargetFov = 0.0f;
                        cpJob06* t4 = mpHuman->mpJob06;
                        t4->requestCS12Effect(t4->getCS12EffectPos());
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    }
                }
            }
        } else {
            cStateMagicChant* pState = static_cast<cStateMagicChant*>(t1->getStateActionPtr()->mpCurrentState);
            if (pState == nullptr) {
                if (mpHuman->mpContextPlayerInfo == nullptr) {
                    nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                        nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        if (t1->isMaster()) {
                            uDDOModel* t2 = mpModel;
                            t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            cpJob06* t3 = mpHuman->mpJob06;
                            t3->setCS12EffectPos(mpModel->getTargetPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        }
                    }
                }
            } else {
                pState->endChantCommand();
                if (mpHuman->mpContextPlayerInfo == nullptr) {
                    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        if (mpHuman->isMaster()) {
                            uDDOModel* t2 = mpModel;
                            t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            cpJob06* t3 = mpHuman->mpJob06;
                            t3->setCS12EffectPos(mpModel->getTargetPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        }
                    }
                }
            }
        }
    } else {
        mpLockTarget.mpPtr = nullptr;
        mIsDeletePoint = true;
        mIsLockonTargetNow = false;
        mIsLockonTargetOld = false;
        this->cHmMagicChant<cHumanCustomBase>::init();
        getCustomSkillIDAndLevelFromActNo(4142u);
        mpHuman->setCstmMotionList(mCustomSkillID);
        mpHuman->setCstmCollision(mCustomSkillID);
        mpHuman->setCstmMotionSe(mCustomSkillID);
        cpEffectProvider* t0 = mpHuman->mpEffectProvider;
        t0->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
        mpModel->setDDOMotion(MOT_BASE, 1214u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getLockOnTargetMgrPtr()->setActive(false);
        uHuman* t1 = mpHuman;
        if (t1->getStateActionPtr() == nullptr) {
            if (mpHuman->mpContextPlayerInfo == nullptr) {
                nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                mSphereControlTimer = 0.0f;
                mMinSize = 0;
                mMaxSize = 100;
                if (static_cast<int>(mSkillLv) <= 5) {
                    mMinSize = 13;
                    mMaxSize = 75;
                }
                if (!mpHuman->uDDOModel::mIsPlayer) {
                    if (mpHuman->uDDOModel::mIsPawn) {
                        mAddSize = 1;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    mAddSize = 4;
                    mIsUseLockon = false;
                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                }
            } else {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                    nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (t1->isMaster()) {
                        uDDOModel* t2 = mpModel;
                        t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                        mNowTimer = 0;
                        mMaxTimer = 38;
                        mNowFov = 0.0f;
                        mTargetFov = 0.0f;
                        cpJob06* t4 = mpHuman->mpJob06;
                        t4->requestCS12Effect(t4->getCS12EffectPos());
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        cpJob06* t3 = mpHuman->mpJob06;
                        t3->setCS12EffectPos(mpModel->getTargetPos());
                        mNowTimer = 0;
                        mMaxTimer = 38;
                        mNowFov = 0.0f;
                        mTargetFov = 0.0f;
                        cpJob06* t4 = mpHuman->mpJob06;
                        t4->requestCS12Effect(t4->getCS12EffectPos());
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    }
                }
            }
        } else {
            cStateMagicChant* pState = static_cast<cStateMagicChant*>(t1->getStateActionPtr()->mpCurrentState);
            if (pState == nullptr) {
                if (mpHuman->mpContextPlayerInfo == nullptr) {
                    nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                        nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        if (t1->isMaster()) {
                            uDDOModel* t2 = mpModel;
                            t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            cpJob06* t3 = mpHuman->mpJob06;
                            t3->setCS12EffectPos(mpModel->getTargetPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        }
                    }
                }
            } else {
                pState->endChantCommand();
                if (mpHuman->mpContextPlayerInfo == nullptr) {
                    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        if (mpHuman->isMaster()) {
                            uDDOModel* t2 = mpModel;
                            t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            cpJob06* t3 = mpHuman->mpJob06;
                            t3->setCS12EffectPos(mpModel->getTargetPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        }
                    }
                }
            }
        }
    }
}

void cJob06ProminentSphereControlSphere::move() {
    // Approximate from the ELF
    mpModel->mObjStatus = mpModel->mObjStatus | 257ul;
    mSphereControlTimer = mpHuman->getDeltaTime() + mSphereControlTimer;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
    this->cHmMagicChant<cHumanCustomBase>::move();
    cpJob06* jobcon = mpHuman->mpJob06;
    if (jobcon != nullptr) {
        mpHuman->getChargeCtrlPtr()->mMgcShortChargeHosei = 1.0f;
        mpHuman->getChargeCtrlPtr()->mPysShortChargeHosei = 1.0f;
        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
        if (mNowTimer >= mMaxTimer) {
            if (mMaxTimer >= mNowTimer) {
                uHuman* t0 = mpHuman;
                if (!t0->isMaster()) {
                    jobcon->setCS12EffectSize(mNowTimer);
                    controlSphere();
                    if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                        if (!jobcon->mIsCanCS12Shot) {
                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                            jobcon->mIsCanCS12Shot = true;
                        }
                    }
                } else {
                    if (!t0->uDDOModel::mIsPlayer) {
                        jobcon->setCS12EffectSize(mNowTimer);
                        controlSphere();
                        if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                            if (!jobcon->mIsCanCS12Shot) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                jobcon->mIsCanCS12Shot = true;
                            }
                        }
                    } else {
                        if (mNowTimer <= 50) {
                            if (mNowTimer > 49) {
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                                uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                                if (pCamera != nullptr) {
                                    if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                        if (20.0f > pCamera->getPhotoFov()) {
                                            pCamera->addPhotoFov(1.0f);
                                        }
                                    } else {
                                        if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                            if (pCamera->getPhotoFov() > -20.0f) {
                                                pCamera->addPhotoFov(-1.0f);
                                            }
                                        }
                                    }
                                }
                                jobcon->setCS12EffectSize(mNowTimer);
                                controlSphere();
                                if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                    if (!jobcon->mIsCanCS12Shot) {
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                        jobcon->mIsCanCS12Shot = true;
                                    }
                                }
                            } else {
                                mTargetFov = -0.4f * static_cast<float>(50 - mNowTimer);
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                                uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                                if (pCamera != nullptr) {
                                    if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                        if (20.0f > pCamera->getPhotoFov()) {
                                            pCamera->addPhotoFov(1.0f);
                                        }
                                    } else {
                                        if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                            if (pCamera->getPhotoFov() > -20.0f) {
                                                pCamera->addPhotoFov(-1.0f);
                                            }
                                        }
                                    }
                                }
                                jobcon->setCS12EffectSize(mNowTimer);
                                controlSphere();
                                if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                    if (!jobcon->mIsCanCS12Shot) {
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                        jobcon->mIsCanCS12Shot = true;
                                    }
                                }
                            }
                        } else {
                            mTargetFov = 0.4f * static_cast<float>(mNowTimer - 50);
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                            if (pCamera != nullptr) {
                                if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                    if (20.0f > pCamera->getPhotoFov()) {
                                        pCamera->addPhotoFov(1.0f);
                                    }
                                } else {
                                    if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                        if (pCamera->getPhotoFov() > -20.0f) {
                                            pCamera->addPhotoFov(-1.0f);
                                        }
                                    }
                                }
                            }
                            jobcon->setCS12EffectSize(mNowTimer);
                            controlSphere();
                            if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                if (!jobcon->mIsCanCS12Shot) {
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                    jobcon->mIsCanCS12Shot = true;
                                }
                            }
                        }
                    }
                }
            } else {
                mNowTimer = static_cast<s32>(((mNowTimer - mAddSize) < mMaxTimer) ? mMaxTimer : static_cast<unsigned int>(mNowTimer - mAddSize));
                uHuman* t0 = mpHuman;
                if (!t0->isMaster()) {
                    jobcon->setCS12EffectSize(mNowTimer);
                    controlSphere();
                    if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                        if (!jobcon->mIsCanCS12Shot) {
                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                            jobcon->mIsCanCS12Shot = true;
                        }
                    }
                } else {
                    if (!t0->uDDOModel::mIsPlayer) {
                        jobcon->setCS12EffectSize(mNowTimer);
                        controlSphere();
                        if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                            if (!jobcon->mIsCanCS12Shot) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                jobcon->mIsCanCS12Shot = true;
                            }
                        }
                    } else {
                        if (mNowTimer <= 50) {
                            if (mNowTimer > 49) {
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                                uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                                if (pCamera != nullptr) {
                                    if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                        if (20.0f > pCamera->getPhotoFov()) {
                                            pCamera->addPhotoFov(1.0f);
                                        }
                                    } else {
                                        if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                            if (pCamera->getPhotoFov() > -20.0f) {
                                                pCamera->addPhotoFov(-1.0f);
                                            }
                                        }
                                    }
                                }
                                jobcon->setCS12EffectSize(mNowTimer);
                                controlSphere();
                                if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                    if (!jobcon->mIsCanCS12Shot) {
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                        jobcon->mIsCanCS12Shot = true;
                                    }
                                }
                            } else {
                                mTargetFov = -0.4f * static_cast<float>(50 - mNowTimer);
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                                uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                                if (pCamera != nullptr) {
                                    if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                        if (20.0f > pCamera->getPhotoFov()) {
                                            pCamera->addPhotoFov(1.0f);
                                        }
                                    } else {
                                        if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                            if (pCamera->getPhotoFov() > -20.0f) {
                                                pCamera->addPhotoFov(-1.0f);
                                            }
                                        }
                                    }
                                }
                                jobcon->setCS12EffectSize(mNowTimer);
                                controlSphere();
                                if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                    if (!jobcon->mIsCanCS12Shot) {
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                        jobcon->mIsCanCS12Shot = true;
                                    }
                                }
                            }
                        } else {
                            mTargetFov = 0.4f * static_cast<float>(mNowTimer - 50);
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                            if (pCamera != nullptr) {
                                if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                    if (20.0f > pCamera->getPhotoFov()) {
                                        pCamera->addPhotoFov(1.0f);
                                    }
                                } else {
                                    if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                        if (pCamera->getPhotoFov() > -20.0f) {
                                            pCamera->addPhotoFov(-1.0f);
                                        }
                                    }
                                }
                            }
                            jobcon->setCS12EffectSize(mNowTimer);
                            controlSphere();
                            if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                if (!jobcon->mIsCanCS12Shot) {
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                    jobcon->mIsCanCS12Shot = true;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            mNowTimer = static_cast<s32>((mMaxTimer < (mNowTimer + mAddSize)) ? mMaxTimer : static_cast<unsigned int>(mNowTimer + mAddSize));
            uHuman* t0 = mpHuman;
            if (!t0->isMaster()) {
                jobcon->setCS12EffectSize(mNowTimer);
                controlSphere();
                if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                    if (!jobcon->mIsCanCS12Shot) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                        jobcon->mIsCanCS12Shot = true;
                    }
                }
            } else {
                if (!t0->uDDOModel::mIsPlayer) {
                    jobcon->setCS12EffectSize(mNowTimer);
                    controlSphere();
                    if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                        if (!jobcon->mIsCanCS12Shot) {
                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                            jobcon->mIsCanCS12Shot = true;
                        }
                    }
                } else {
                    if (mNowTimer <= 50) {
                        if (mNowTimer > 49) {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                            if (pCamera != nullptr) {
                                if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                    if (20.0f > pCamera->getPhotoFov()) {
                                        pCamera->addPhotoFov(1.0f);
                                    }
                                } else {
                                    if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                        if (pCamera->getPhotoFov() > -20.0f) {
                                            pCamera->addPhotoFov(-1.0f);
                                        }
                                    }
                                }
                            }
                            jobcon->setCS12EffectSize(mNowTimer);
                            controlSphere();
                            if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                if (!jobcon->mIsCanCS12Shot) {
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                    jobcon->mIsCanCS12Shot = true;
                                }
                            }
                        } else {
                            mTargetFov = -0.4f * static_cast<float>(50 - mNowTimer);
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                            if (pCamera != nullptr) {
                                if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                    if (20.0f > pCamera->getPhotoFov()) {
                                        pCamera->addPhotoFov(1.0f);
                                    }
                                } else {
                                    if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                        if (pCamera->getPhotoFov() > -20.0f) {
                                            pCamera->addPhotoFov(-1.0f);
                                        }
                                    }
                                }
                            }
                            jobcon->setCS12EffectSize(mNowTimer);
                            controlSphere();
                            if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                if (!jobcon->mIsCanCS12Shot) {
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                    jobcon->mIsCanCS12Shot = true;
                                }
                            }
                        }
                    } else {
                        mTargetFov = 0.4f * static_cast<float>(mNowTimer - 50);
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, static_cast<const uDDOModel*>(mpHuman), false);
                        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                        if (pCamera != nullptr) {
                            if (static_cast<int>(pCamera->getPhotoFov()) < static_cast<int>(mTargetFov)) {
                                if (20.0f > pCamera->getPhotoFov()) {
                                    pCamera->addPhotoFov(1.0f);
                                }
                            } else {
                                if (static_cast<int>(mTargetFov) < static_cast<int>(pCamera->getPhotoFov())) {
                                    if (pCamera->getPhotoFov() > -20.0f) {
                                        pCamera->addPhotoFov(-1.0f);
                                    }
                                }
                            }
                        }
                        jobcon->setCS12EffectSize(mNowTimer);
                        controlSphere();
                        if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                            if (!jobcon->mIsCanCS12Shot) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                                jobcon->mIsCanCS12Shot = true;
                            }
                        }
                    }
                }
            }
        }
    } else {
        endAction();
    }
}

void cJob06ProminentSphereControlSphere::moveAfter() {
    this->cAction::moveAfter();
    if (mpHuman->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpHuman->getChargeCtrlPtr()->mMgcShortChargeHosei = 1.0f;
    mpHuman->getChargeCtrlPtr()->mPysShortChargeHosei = 1.0f;
}

void cJob06ProminentSphereControlSphere::final() {
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
            if (mpHuman->isMaster()) {
                mpHuman->mpJob06->mShotPrminentSphereSize = mNowTimer;
                mpHuman->mpJob06->mIsCanCS12Shot = false;
                mpHuman->mpJob06->killAimEffect();
            }
        }
    }
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->mIsUseLockOn = mIsUseLockon;
    mpHuman->mIsLockOnTarget = false;
    this->cHmMagicChant<cHumanCustomBase>::final();
    mpHuman->resetCstmMotionList();
}

__attribute__((weak)) void cJob06ProminentSphereControlSphere::controlSphere() {
    DDON_STUB("cJob06ProminentSphereControlSphere::controlSphere")
    /* stub */
}

__attribute__((weak)) MtObject* cJob06ProminentSphereControlSphere::MyDTI::newInstance() const {
    DDON_STUB("cJob06ProminentSphereControlSphere::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob06ProminentSphereNextChant::getDTI() const {
    return cJob06ProminentSphereNextChant::DTI;
}

void cJob06ProminentSphereNextChant::init() {
    this->cHmMagicChantCustomNextChant::init();
    mEffectSpotPos.x = MtVector3::Zero.x;
    mEffectSpotPos.y = MtVector3::Zero.y;
    mEffectSpotPos.z = MtVector3::Zero.z;
    mEffectSpotPos.pad_ = 0.0f;
    if (!mpHuman->isMaster()) {
        return;
    }
    uHuman* t0 = mpHuman;
    u16 work = cContextInterface::getCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, work & 61695);
}

void cJob06ProminentSphereNextChant::move() {
    this->cHmMagicChantCustomNextChant::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
}

__attribute__((weak)) void cJob06ProminentSphereNextChant::final() {
    DDON_STUB("cJob06ProminentSphereNextChant::final")
    /* stub */
}

__attribute__((weak)) MtObject* cJob06ProminentSphereNextChant::MyDTI::newInstance() const {
    DDON_STUB("cJob06ProminentSphereNextChant::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob06ProminentSpherePreShot::getDTI() const {
    return cJob06ProminentSpherePreShot::DTI;
}

void cJob06ProminentSpherePreShot::init() {
    mIsUseLockon = false;
    if (mpLockTarget.mRefIdx > -1) {
        mpLockTarget.mpPtr = nullptr;
    }
    mIsDeletePoint = true;
    mIsLockonTargetNow = false;
    mIsLockonTargetOld = false;
    this->cHmMagicChantCustomPreShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    mpHuman->mpJob06->killAimEffect();
    const MtVector3& t0 = mpHuman->mpJob06->getCS12EffectPos();
    mSetEffPos.x = t0.x;
    mSetEffPos.y = t0.y;
    mSetEffPos.z = t0.z;
    mSetEffPos.pad_ = 0.0f;
}

void cJob06ProminentSpherePreShot::move() {
    this->cHmMagicChantCustomPreShot::move();
    cpJob06* jobcon = mpHuman->mpJob06;
    if (jobcon != nullptr) {
        if (!mpHuman->isMaster()) {
            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                jobcon->setCS12EffectScale(1.0f);
            }
            if (mpHuman->mpContextPlayerInfo != nullptr) {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                    const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                    mSetEffPos.x = t3.x;
                    mSetEffPos.y = t3.y;
                    mSetEffPos.z = t3.z;
                    mSetEffPos.pad_ = 0.0f;
                }
            }
        } else {
            s32 size = jobcon->getPrminentSphereSize();
            nHuman::HM_SKILL_LV t0 = mSkillLv;
            uHuman* t1 = mpHuman;
            if (!t1->isMaster()) {
                jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                    jobcon->setCS12EffectScale(1.0f);
                }
                if (mpHuman->mpContextPlayerInfo != nullptr) {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                        mSetEffPos.x = t3.x;
                        mSetEffPos.y = t3.y;
                        mSetEffPos.z = t3.z;
                        mSetEffPos.pad_ = 0.0f;
                    }
                }
            } else {
                if (!t1->uDDOModel::mIsPlayer) {
                    jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                    if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                        jobcon->setCS12EffectScale(1.0f);
                    }
                    if (mpHuman->mpContextPlayerInfo != nullptr) {
                        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                            const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                            mSetEffPos.x = t3.x;
                            mSetEffPos.y = t3.y;
                            mSetEffPos.z = t3.z;
                            mSetEffPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    s32 t2 = jobcon->getCS12SizeLevel(size, static_cast<int>(t0) > 5);
                    switch (static_cast<unsigned int>(t2)) {
                        case 0:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(121u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 1:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(122u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 2:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(123u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 3:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(124u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 4:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(125u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 5:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(126u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 6:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(127u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        default:
                        {
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
            }
        }
    } else {
        endAction();
    }
}

__attribute__((weak)) MtObject* cJob06ProminentSpherePreShot::MyDTI::newInstance() const {
    DDON_STUB("cJob06ProminentSpherePreShot::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob06ProminentSphereShot::getDTI() const {
    return cJob06ProminentSphereShot::DTI;
}

void cJob06ProminentSphereShot::preInit() {
    this->cHmMagicChantCustomShot::preInit();
    uDDOModel* t0 = mpModel;
    if (!t0->mIsHuman) {
        return;
    }
    uHuman* pHm = static_cast<uHuman*>(t0);
    if (pHm->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (pHm->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    bool t1 = t0->isMaster();
    cpJob06* t2 = pHm->mpJob06;
    if (t1) {
        cContextInterface::setActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, static_cast<u32>(t2->getPrminentSphereSize()));
    } else {
        t2->mShotPrminentSphereSize = static_cast<s32>(cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter));
    }
}

void cJob06ProminentSphereShot::init() {
    this->cHmMagicChantCustomShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    mIsUseLockon = false;
    if (mpLockTarget.mRefIdx > -1) {
        mpLockTarget.mpPtr = nullptr;
    }
    mIsDeletePoint = true;
    mIsLockonTargetNow = false;
    mIsLockonTargetOld = false;
    mpHuman->mpJob06->killAimEffect();
}

void cJob06ProminentSphereShot::move() {
    this->cHmMagicChantCustomShot::move();
    cpJob06* jobcon = mpHuman->mpJob06;
    if (jobcon != nullptr) {
        if (mpHuman->isMaster()) {
            s32 size = jobcon->getPrminentSphereSize();
            nHuman::HM_SKILL_LV t0 = mSkillLv;
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    s32 sizelevel = jobcon->getCS12SizeLevel(size, static_cast<int>(t0) > 5);
                    switch (static_cast<unsigned int>(sizelevel)) {
                        case 0:
                        {
                            if (this->cAction::mRno0 != 2) {
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(121u, static_cast<const uDDOModel*>(mpHuman), false);
                                if (this->cAction::mRno0 == 2) {
                                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(128u, static_cast<const uDDOModel*>(mpHuman), false);
                                }
                            } else {
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(128u, static_cast<const uDDOModel*>(mpHuman), false);
                            }
                            break;
                        }
                        case 1:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(122u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 2:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(123u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 3:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(124u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 4:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(125u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 5:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(126u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 6:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(127u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        default:
                        {
                            break;
                        }
                    }
                }
            }
        }
    } else {
        endAction();
    }
}

void cJob06ProminentSphereShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    cpJob06* jobcon = mpHuman->mpJob06;
    if (jobcon != nullptr) {
        s32 size = jobcon->getPrminentSphereSize();
        s32 t0 = jobcon->getCS12SizeLevel(size, static_cast<int>(mSkillLv) > 5);
        switch (static_cast<unsigned int>(t0)) {
            case 0:
            {
                info->mShotIndex = 0;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 1:
            {
                info->mShotIndex = 1;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 2:
            {
                info->mShotIndex = 2;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 3:
            {
                info->mShotIndex = 3;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 4:
            {
                info->mShotIndex = 4;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 5:
            {
                info->mShotIndex = 5;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 6:
            {
                info->mShotIndex = 6;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            default:
            {
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
        }
    } else {
        endAction();
    }
}

MtObject* cJob06ProminentSphereShot::MyDTI::newInstance() const {
    return new (16u) cJob06ProminentSphereShot;
}

inline cJob06ChantClimbEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ChantClimbEnemyAttack::MyDTI cJob06ChantClimbEnemyAttack::DTI("cJob06ChantClimbEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob06PreClimbEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06PreClimbEnemyAttack::MyDTI cJob06PreClimbEnemyAttack::DTI("cJob06PreClimbEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob06ClimbEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ClimbEnemyAttack::MyDTI cJob06ClimbEnemyAttack::DTI("cJob06ClimbEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob06ClimbEnemyAttackCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ClimbEnemyAttackCancel::MyDTI cJob06ClimbEnemyAttackCancel::DTI("cJob06ClimbEnemyAttackCancel", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob06BackStep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BackStep::MyDTI cJob06BackStep::DTI("cJob06BackStep", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cJob06Floating::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06Floating::MyDTI cJob06Floating::DTI("cJob06Floating", &::cHumanActBase::DTI, 104ul, 0u, 0u);

inline cJob06FireBreath::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06FireBreath::MyDTI cJob06FireBreath::DTI("cJob06FireBreath", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06FireBreathLv2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06FireBreathLv2::MyDTI cJob06FireBreathLv2::DTI("cJob06FireBreathLv2", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06BlackHizePreShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlackHizePreShot::MyDTI cJob06BlackHizePreShot::DTI("cJob06BlackHizePreShot", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob06BlackHizeShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlackHizeShot::MyDTI cJob06BlackHizeShot::DTI("cJob06BlackHizeShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06FrameWall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06FrameWall::MyDTI cJob06FrameWall::DTI("cJob06FrameWall", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06MeteorFallBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06MeteorFallBegin::MyDTI cJob06MeteorFallBegin::DTI("cJob06MeteorFallBegin", &::cHmMagicChantCustomBegin::DTI, 208ul, 0u, 0u);

inline cJob06MeteorFallNextBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06MeteorFallNextBegin::MyDTI cJob06MeteorFallNextBegin::DTI("cJob06MeteorFallNextBegin", &::cHmMagicChantCustomNextChant::DTI, 208ul, 0u, 0u);

inline cJob06MeteorFallPreShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06MeteorFallPreShot::MyDTI cJob06MeteorFallPreShot::DTI("cJob06MeteorFallPreShot", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob06MeteorFallShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06MeteorFallShot::MyDTI cJob06MeteorFallShot::DTI("cJob06MeteorFallShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06BlackZoneShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlackZoneShot::MyDTI cJob06BlackZoneShot::DTI("cJob06BlackZoneShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06BlizzardArrowBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlizzardArrowBegin::MyDTI cJob06BlizzardArrowBegin::DTI("cJob06BlizzardArrowBegin", &::cHmMagicChantCustomBegin::DTI, 192ul, 0u, 0u);

inline cJob06BlizzardArrowNextBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlizzardArrowNextBegin::MyDTI cJob06BlizzardArrowNextBegin::DTI("cJob06BlizzardArrowNextBegin", &::cHmMagicChantCustomNextChant::DTI, 192ul, 0u, 0u);

inline cJob06BlizzardArrowShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlizzardArrowShot::MyDTI cJob06BlizzardArrowShot::DTI("cJob06BlizzardArrowShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06ProminentSphereBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ProminentSphereBegin::MyDTI cJob06ProminentSphereBegin::DTI("cJob06ProminentSphereBegin", &::cHmMagicChantCustomBegin::DTI, 192ul, 0u, 0u);

inline cJob06ProminentSphereNextChant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ProminentSphereNextChant::MyDTI cJob06ProminentSphereNextChant::DTI("cJob06ProminentSphereNextChant", &::cHmMagicChantCustomNextChant::DTI, 208ul, 0u, 0u);

inline cJob06ProminentSpherePreShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ProminentSpherePreShot::MyDTI cJob06ProminentSpherePreShot::DTI("cJob06ProminentSpherePreShot", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob06ProminentSphereShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ProminentSphereShot::MyDTI cJob06ProminentSphereShot::DTI("cJob06ProminentSphereShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06IceSpearBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearBegin::MyDTI cJob06IceSpearBegin::DTI("cJob06IceSpearBegin", &::cHmMagicChantCustomBegin::DTI, 192ul, 0u, 0u);

inline cJob06IceSpearShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearShot::MyDTI cJob06IceSpearShot::DTI("cJob06IceSpearShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06IceSpearShotSpearPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearShotSpearPre::MyDTI cJob06IceSpearShotSpearPre::DTI("cJob06IceSpearShotSpearPre", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob06IceSpearShotEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearShotEnd::MyDTI cJob06IceSpearShotEnd::DTI("cJob06IceSpearShotEnd", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob06IceSpearChargeShotSpear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearChargeShotSpear::MyDTI cJob06IceSpearChargeShotSpear::DTI("cJob06IceSpearChargeShotSpear", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06IceSpearMode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearMode::MyDTI cJob06IceSpearMode::DTI("cJob06IceSpearMode", &::cHmFreeMagic::DTI, 416ul, 0u, 0u);

inline cJob06LightningAnchorShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06LightningAnchorShot::MyDTI cJob06LightningAnchorShot::DTI("cJob06LightningAnchorShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06AnchorDischargeStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06AnchorDischargeStart::MyDTI cJob06AnchorDischargeStart::DTI("cJob06AnchorDischargeStart", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob06AnchorDischarge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06AnchorDischarge::MyDTI cJob06AnchorDischarge::DTI("cJob06AnchorDischarge", &::cHumanCustomBase::DTI, 96ul, 0u, 0u);

inline cJob06AnchorDischargeEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06AnchorDischargeEnd::MyDTI cJob06AnchorDischargeEnd::DTI("cJob06AnchorDischargeEnd", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob06AnchorFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06AnchorFailed::MyDTI cJob06AnchorFailed::DTI("cJob06AnchorFailed", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

