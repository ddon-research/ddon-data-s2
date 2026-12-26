// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cJob04Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHmMagicChantAction.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpChargeCtrl.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpInput.h"
#include "cpJob04.h"
#include "cpLockOn.h"
#include "cpMotionSe.h"
#include "cpRotateCtrl.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpStateManager.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rMagicChantParam.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sEffectExt.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob04AttackAirLEnd::getDTI() const {
    return cJob04AttackAirLEnd::DTI;
}

void cJob04AttackAirLEnd::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    mpHuman->mBlendMotionCtrl.setBlendMotion(*mpHuman, 1040u, false, 0u, 5.0f, 0.0f, 1.0f, -1.0f);
    this->cAction::mRno = 0;
    mTimer = 15.0f;
    u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
    if (mpHuman->mpJob04 == nullptr) {
        return;
    }
    if (static_cast<int>(ActNo) <= 8216) {
        if (ActNo != 4122) {
            if (ActNo == 4127) {
                mpHuman->mpJob04->limitCircleAllActAir(4127u);
                mpHuman->mLimitActCtrl.setLimitedActInfo(4123, false);
                mpHuman->mpJob04->deleteSoulFull();
            } else {
                if (ActNo == 4152) {
                    mpHuman->mLimitActCtrl.setLimitedActInfo(4148, false);
                    mpHuman->mpJob04->deleteBlastOption();
                } else {
                    mpHuman->mpJob04->limitCircleAllActAir(ActNo);
                    mpHuman->mpJob04->circleEndAir(ActNo);
                }
            }
        } else {
            mpHuman->mpJob04->limitCircleAllActAir(4122u);
            mpHuman->mLimitActCtrl.setLimitedActInfo(4118, false);
            mpHuman->mpJob04->deleteGuardBit();
        }
    } else {
        if (ActNo == 8217) {
            mpHuman->mpJob04->limitCircleAllActAir(8217u);
            mpHuman->mpJob04->clearAllCircle();
        } else {
            mpHuman->mpJob04->limitCircleAllActAir(ActNo);
            mpHuman->mpJob04->circleEndAir(ActNo);
        }
    }
}

void cJob04AttackAirLEnd::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mIsLandActJudge = true;
    this->cHumanActBase::move();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (this->cAction::mRno == 0) {
        mTimer = mTimer - mpModel->mDeltaTime;
        if (0.0f > mTimer) {
            mJumpParamCtrl.initializeG(mpHuman, 1u, 6u);
            this->cAction::mRno = this->cAction::mRno + 1u;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    mpHuman->getActionRequestPtr()->mFallActionReq = mpHuman->getActionRequestPtr()->mFallAction;
}

void cJob04AttackAirLEnd::final() {
    mpHuman->mBlendMotionCtrl.cancelBlendMotion(*mpHuman);
    if (mpHuman->mpJob04 != nullptr) {
        mpHuman->mpJob04->unLimitCircleAllActAir();
    }
    this->cHumanActBase::final();
}

MtObject* cJob04AttackAirLEnd::MyDTI::newInstance() const {
    return new (16u) cJob04AttackAirLEnd;
}

const MtDTI& cJob04AttackAirS::getDTI() const {
    return cJob04AttackAirS::DTI;
}

__attribute__((weak)) void cJob04AttackAirS::preInit() {
    DDON_STUB("cJob04AttackAirS::preInit")
    /* stub */
}

__attribute__((weak)) void cJob04AttackAirS::init() {
    DDON_STUB("cJob04AttackAirS::init")
    /* stub */
}

void cJob04AttackAirS::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mpHuman->mIsLandActJudge = true;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob04AttackAirS::final() {
    this->cHumanActBase::final();
    mpModel->getShlShotCtrlPtr()->mTargetUId = 0;
    mpModel->getShlShotCtrlPtr()->mLockOnIndex = 0;
    mpModel->mVelocity.z = 0.0f;
    mpModel->mVelocity.x = 0.0f;
}

MtObject* cJob04AttackAirS::MyDTI::newInstance() const {
    return new (16u) cJob04AttackAirS;
}

const MtDTI& cJob04AttackLEnd::getDTI() const {
    return cJob04AttackLEnd::DTI;
}

void cJob04AttackLEnd::init() {
    this->cHumanActBase::init();
    u32 motNo = mpHuman->getMotionNo(0u);
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mPhase = 0;
            if ((motNo & 0xFFFFFCFEu) != 0) {
                if ((motNo & 0xFFFFFCFFu) != 1154) {
                    if ((motNo & 0xFFFFFCFFu) != 1038) {
                        mpHuman->mBlendMotionCtrl.setBlendMotion(*mpHuman, 1040u, false, 0u, 5.0f, 0.0f, 1.0f, -1.0f);
                        mpHuman->mLimitActCtrl.setLimitedActInfo(3, true);
                        mpHuman->mLimitActCtrl.setLimitedActInfo(4, true);
                        u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
                        if (mpHuman->mpJob04 != nullptr) {
                            if (static_cast<int>(ActNo) <= 8215) {
                                if (ActNo != 4121) {
                                    if (ActNo == 4126) {
                                        mpHuman->mpJob04->limitCircleAllAct(4126u);
                                        mpHuman->mLimitActCtrl.setLimitedActInfo(4123, false);
                                        mpHuman->mpJob04->deleteSoulFull();
                                    } else {
                                        if (ActNo == 4151) {
                                            mpHuman->mLimitActCtrl.setLimitedActInfo(4148, false);
                                            mpHuman->mpJob04->deleteBlastOption();
                                        } else {
                                            mpHuman->mpJob04->limitCircleAllAct(ActNo);
                                            mpHuman->mpJob04->circleEnd(ActNo);
                                        }
                                    }
                                } else {
                                    mpHuman->mpJob04->limitCircleAllAct(4121u);
                                    mpHuman->mLimitActCtrl.setLimitedActInfo(4118, false);
                                    mpHuman->mpJob04->deleteGuardBit();
                                }
                            } else {
                                if (ActNo == 8216) {
                                    mpHuman->mpJob04->limitCircleAllAct(8216u);
                                    mpHuman->mpJob04->clearAllCircle();
                                } else {
                                    mpHuman->mpJob04->limitCircleAllAct(ActNo);
                                    mpHuman->mpJob04->circleEnd(ActNo);
                                }
                            }
                        }
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 1039u, false, 0u, 5.0f, 0.0f, 1.0f);
                        mpHuman->mLimitActCtrl.setLimitedActInfo(3, true);
                        mpHuman->mLimitActCtrl.setLimitedActInfo(4, true);
                        u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
                        if (mpHuman->mpJob04 != nullptr) {
                            if (static_cast<int>(ActNo) <= 8215) {
                                if (ActNo != 4121) {
                                    if (ActNo == 4126) {
                                        mpHuman->mpJob04->limitCircleAllAct(4126u);
                                        mpHuman->mLimitActCtrl.setLimitedActInfo(4123, false);
                                        mpHuman->mpJob04->deleteSoulFull();
                                    } else {
                                        if (ActNo == 4151) {
                                            mpHuman->mLimitActCtrl.setLimitedActInfo(4148, false);
                                            mpHuman->mpJob04->deleteBlastOption();
                                        } else {
                                            mpHuman->mpJob04->limitCircleAllAct(ActNo);
                                            mpHuman->mpJob04->circleEnd(ActNo);
                                        }
                                    }
                                } else {
                                    mpHuman->mpJob04->limitCircleAllAct(4121u);
                                    mpHuman->mLimitActCtrl.setLimitedActInfo(4118, false);
                                    mpHuman->mpJob04->deleteGuardBit();
                                }
                            } else {
                                if (ActNo == 8216) {
                                    mpHuman->mpJob04->limitCircleAllAct(8216u);
                                    mpHuman->mpJob04->clearAllCircle();
                                } else {
                                    mpHuman->mpJob04->limitCircleAllAct(ActNo);
                                    mpHuman->mpJob04->circleEnd(ActNo);
                                }
                            }
                        }
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1039u, false, 0u, 5.0f, 0.0f, 1.0f);
                    mpHuman->mLimitActCtrl.setLimitedActInfo(3, true);
                    mpHuman->mLimitActCtrl.setLimitedActInfo(4, true);
                    u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
                    if (mpHuman->mpJob04 != nullptr) {
                        if (static_cast<int>(ActNo) <= 8215) {
                            if (ActNo != 4121) {
                                if (ActNo == 4126) {
                                    mpHuman->mpJob04->limitCircleAllAct(4126u);
                                    mpHuman->mLimitActCtrl.setLimitedActInfo(4123, false);
                                    mpHuman->mpJob04->deleteSoulFull();
                                } else {
                                    if (ActNo == 4151) {
                                        mpHuman->mLimitActCtrl.setLimitedActInfo(4148, false);
                                        mpHuman->mpJob04->deleteBlastOption();
                                    } else {
                                        mpHuman->mpJob04->limitCircleAllAct(ActNo);
                                        mpHuman->mpJob04->circleEnd(ActNo);
                                    }
                                }
                            } else {
                                mpHuman->mpJob04->limitCircleAllAct(4121u);
                                mpHuman->mLimitActCtrl.setLimitedActInfo(4118, false);
                                mpHuman->mpJob04->deleteGuardBit();
                            }
                        } else {
                            if (ActNo == 8216) {
                                mpHuman->mpJob04->limitCircleAllAct(8216u);
                                mpHuman->mpJob04->clearAllCircle();
                            } else {
                                mpHuman->mpJob04->limitCircleAllAct(ActNo);
                                mpHuman->mpJob04->circleEnd(ActNo);
                            }
                        }
                    }
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1039u, false, 0u, 5.0f, 0.0f, 1.0f);
                mpHuman->mLimitActCtrl.setLimitedActInfo(3, true);
                mpHuman->mLimitActCtrl.setLimitedActInfo(4, true);
                u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
                if (mpHuman->mpJob04 != nullptr) {
                    if (static_cast<int>(ActNo) <= 8215) {
                        if (ActNo != 4121) {
                            if (ActNo == 4126) {
                                mpHuman->mpJob04->limitCircleAllAct(4126u);
                                mpHuman->mLimitActCtrl.setLimitedActInfo(4123, false);
                                mpHuman->mpJob04->deleteSoulFull();
                            } else {
                                if (ActNo == 4151) {
                                    mpHuman->mLimitActCtrl.setLimitedActInfo(4148, false);
                                    mpHuman->mpJob04->deleteBlastOption();
                                } else {
                                    mpHuman->mpJob04->limitCircleAllAct(ActNo);
                                    mpHuman->mpJob04->circleEnd(ActNo);
                                }
                            }
                        } else {
                            mpHuman->mpJob04->limitCircleAllAct(4121u);
                            mpHuman->mLimitActCtrl.setLimitedActInfo(4118, false);
                            mpHuman->mpJob04->deleteGuardBit();
                        }
                    } else {
                        if (ActNo == 8216) {
                            mpHuman->mpJob04->limitCircleAllAct(8216u);
                            mpHuman->mpJob04->clearAllCircle();
                        } else {
                            mpHuman->mpJob04->limitCircleAllAct(ActNo);
                            mpHuman->mpJob04->circleEnd(ActNo);
                        }
                    }
                }
            }
        } else {
            endAction();
        }
    } else {
        endAction();
    }
}

__attribute__((weak)) void cJob04AttackLEnd::move() {
    DDON_STUB("cJob04AttackLEnd::move")
    /* stub */
}

void cJob04AttackLEnd::final() {
    this->cHumanActBase::final();
    mpHuman->mBlendMotionCtrl.cancelBlendMotion(*mpHuman);
    mpHuman->mLimitActCtrl.setLimitedActInfo(3, false);
    mpHuman->mLimitActCtrl.setLimitedActInfo(4, false);
    if (mpHuman->mpJob04 == nullptr) {
        return;
    }
    mpHuman->mpJob04->unLimitCircleAllAct();
}

MtObject* cJob04AttackLEnd::MyDTI::newInstance() const {
    return new (16u) cJob04AttackLEnd;
}

const MtDTI& cJob04AttackS::getDTI() const {
    return cJob04AttackS::DTI;
}

void cJob04AttackS::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    mIsShot = false;
    mpModel->setDDOMotion(MOT_BASE, 1035u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    if (!mpModel->mIsPlayer) {
        return;
    }
    mTargetId = mpModel->getShlShotCtrlPtr()->getTargetUId();
    mLockOnIndex = mpModel->getShlShotCtrlPtr()->getLockOnIndex();
    if (mpModel->isMaster()) {
        return;
    }
    uBaseModel* t0 = sSetManager::getInstance()->getLayoutUnit(mTargetId);
    if (t0 == nullptr) {
        return;
    }
    MtVector3 frame72;
    frame72.x = t0->getWorldPos().x - mpModel->getWorldPos().x;
    frame72.y = t0->getWorldPos().y - mpModel->getWorldPos().y;
    frame72.z = t0->getWorldPos().z - mpModel->getWorldPos().z;
    frame72.pad_ = 0.0f;
    MtVector3 frame56(nDDOMath::normalizeOwnerXZ(frame72, *mpModel));
    mShotVec.x = frame56.x;
    mShotVec.y = frame56.y;
    mShotVec.z = frame56.z;
    mShotVec.pad_ = 0.0f;
}

__attribute__((weak)) void cJob04AttackS::preInit() {
    DDON_STUB("cJob04AttackS::preInit")
    /* stub */
}

__attribute__((weak)) void cJob04AttackS::move() {
    DDON_STUB("cJob04AttackS::move")
    /* stub */
}

void cJob04AttackS::final() {
    this->cHumanActBase::final();
    uDDOModel* t1 = mpModel;
    cpShlShotCtrl* t2 = t1->getShlShotCtrlPtr();
    t2->mTargetUId = 0;
    t2->mLockOnIndex = 0;
}

MtObject* cJob04AttackS::MyDTI::newInstance() const {
    return new (16u) cJob04AttackS;
}

const MtDTI& cJob04BulastOption::getDTI() const {
    return cJob04BulastOption::DTI;
}

__attribute__((weak)) void cJob04BulastOption::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    DDON_STUB("cJob04BulastOption::ShlInitSub")
    /* stub */
}

void cJob04BulastOption::MotInit() {
    if (mpMagChanPar == nullptr) {
        return;
    }
    if (mSkillLv > 5) {
        mShotMot = 108;
    } else {
        mShotMot = 107;
    }
}

MtObject* cJob04BulastOption::MyDTI::newInstance() const {
    return new (16u) cJob04BulastOption;
}

const MtDTI& cJob04BulastOptionPre::getDTI() const {
    return cJob04BulastOptionPre::DTI;
}

void cJob04BulastOptionPre::init() {
    this->cHmMagicChantCustomPreShot::init();
    if (mSkillLv > 5) {
        mpModel->setDDOMotion(MOT_BASE, 1132u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

MtObject* cJob04BulastOptionPre::MyDTI::newInstance() const {
    return new (16u) cJob04BulastOptionPre;
}

const MtDTI& cJob04CircleShift::getDTI() const {
    return cJob04CircleShift::DTI;
}

void cJob04CircleShift::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1084u, false, 1u, -1.0f, 0.0f, 1.0f);
    mTopAct = 0;
    mBotAct = 0;
    mBeforeAct = 0.0f;
    mIsMove = false;
}

void cJob04CircleShift::move() {
    // Approximate from the ELF
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActBase::move();
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCamera != nullptr) {
                MtVector3 frame72;
                frame72.x = pCamera->mTargetPos.x - pCamera->mCameraPos.x;
                frame72.y = pCamera->mTargetPos.y - pCamera->mCameraPos.y;
                frame72.z = pCamera->mTargetPos.z - pCamera->mCameraPos.z;
                frame72.pad_ = 0.0f;
                MtVector3 frame56(nDDOMath::normalizeOwnerXZ(frame72, *mpModel));
                mpModel->mpRotateCtrl->setFinalDir(frame56, 0.5585054f);
            }
        }
    }
    if (checkChantAction()) {
        mpHuman->setDDOMotion(MOT_BLEND1, mTopAct, false, 0u, 15.0f, 0.0f, 1.0f);
        mpHuman->setDDOMotion(MOT_BASE, mBotAct, false, 1u, 15.0f, 0.0f, 1.0f);
        mBeforeAct = 1.0f;
    } else {
        if (checkChantTurn()) {
            mpModel->mVelocity.x = MtVector3::Zero.x;
            mpModel->mVelocity.y = MtVector3::Zero.y;
            mpModel->mVelocity.z = MtVector3::Zero.z;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->setDDOMotion(MOT_BASE, 1084u, false, 1u, 16.0f, 84.0f, 1.0f);
            mBeforeAct = 2.0f;
        } else {
            if (!((mBeforeAct != 1.0f) && (mBeforeAct != 2.0f))) {
                mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
                mpModel->mVelocity.x = MtVector3::Zero.x;
                mpModel->mVelocity.y = MtVector3::Zero.y;
                mpModel->mVelocity.z = MtVector3::Zero.z;
                mpModel->mVelocity.pad_ = 0.0f;
            }
            if (mBeforeAct == 0.0f) {
                mBeforeAct = 0.0f;
            } else {
                mpModel->setDDOMotion(MOT_BASE, 1084u, false, 1u, 16.0f, 84.0f, 1.0f);
                mBeforeAct = 3.0f;
            }
        }
    }
}

void cJob04CircleShift::final() {
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    this->cHumanActBase::final();
}

bool cJob04CircleShift::checkChantAction() {
    if (mpModel->isMaster()) {
        if (mpHuman->getInputPtr()->mMoveInfo.type == 0) {
            return false;
        }
        MtVector3 cameraDir;
        MtVector3 moveDir;
        MtVector3 curDir;
        if (mpModel->isPlayer()) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCamera == nullptr) {
                return false;
            }
            cameraDir = pCamera->getTargetPos() - pCamera->getCameraPos();
            if (cameraDir.length() <= 0.001f) {
                cameraDir = mpModel->getWorldMatrix(-1).m[2];
            }
        } else if (mpModel->isPawn()) {
            cameraDir = mpModel->getTargetPos() - mpModel->mPos;
            if (cameraDir.length() <= 0.001f) {
                cameraDir = mpModel->getWorldMatrix(-1).m[2];
            }
        }
        moveDir = mpHuman->getInputPtr()->mMoveInfo.dir;
        curDir = mpModel->getFinalQuat().getDirection();
        f32 moveAngle = nDDOMath::calcAngLimit(nDDOMath::calcAngleSign(curDir, moveDir, MtVector3::AxisY));
        if (moveAngle >= -0.785398185f && moveAngle <= 0.785398185f) {
            mTopAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_F_TOP;
            mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_F_BOT;
        } else if (moveAngle <= -2.3561945f || moveAngle >= 2.3561945f) {
            mTopAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_B_TOP;
            mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_B_BOT;
        } else {
            if (moveAngle >= 0.785398185f && moveAngle <= 2.3561945f) {
                mTopAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_L_TOP;
            } else {
                mTopAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_R_TOP;
            }
            if (moveAngle >= 0.785398185f) {
                if (moveAngle <= 2.3561945f) {
                    mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_L_BOT;
                } else {
                    mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_R_BOT;
                }
            } else {
                mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_R_BOT;
            }
        }
        f32 moveSpd = mpHuman->getJobAdjustParam(9);
        MtVector3 vel = nDDOMath::calcVelocityXZ(moveSpd, mpHuman->getInputPtr()->mMoveInfo.angle);
        mpHuman->setVelocity(vel);
    } else {
        MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
        f32 lengthSq = (targetPos - mpModel->mPos).lengthSq();
        if (mIsMove) {
            if (lengthSq < 400.0f) {
                mIsMove = false;
            }
        } else {
            if (lengthSq >= 10000.0f) {
                mIsMove = true;
            }
        }
        if (mIsMove) {
            MtVector3 moveDir = (targetPos - mpModel->mPos).normalize();
            MtVector3 curDir = mpModel->getFinalQuat().getDirection();
            f32 moveAngle = nDDOMath::calcAngLimit(nDDOMath::calcAngleSign(curDir, moveDir, MtVector3::AxisY));
            if (moveAngle >= -0.785398185f && moveAngle <= 0.785398185f) {
                mTopAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_F_TOP;
                mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_F_BOT;
            } else if (moveAngle <= -2.3561945f || moveAngle >= 2.3561945f) {
                mTopAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_B_TOP;
                mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_B_BOT;
            } else if (moveAngle >= 0.785398185f && moveAngle <= 2.3561945f) {
                mTopAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_L_TOP;
                mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_L_BOT;
            } else {
                mTopAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_R_TOP;
                mBotAct = nHuman::MOT_JOB04_CIRCLE_SHIFT_R_BOT;
            }
            f32 moveSpd = mpHuman->getJobAdjustParam(9);
            MtVector3 vel = moveDir * moveSpd;
            mpModel->mVelocity = vel;
        } else {
            mpModel->mVelocity = MtVector3::Zero;
            return false;
        }
    }
    return true;
}

bool cJob04CircleShift::checkChantTurn() {
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    f32 angle;
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getInputPtr()->mMoveInfo.lvRX <= 0.3f && mpHuman->getInputPtr()->mMoveInfo.lvRX >= -0.3f) {
            angle = mOldAngle;
        } else {
            angle = pCamera->getAngleY();
        }
    } else {
        angle = mpHuman->getContextInterface().getNetDir();
    }
    f32 dif = nDDOMath::getRadianDifference(mOldAngle, angle);
    if (mOldAngle != angle) {
        mTurnType = CIRCLE_SHIFT_TURN_RIGHT;
        if (dif < 0.0f) {
            mTurnType = CIRCLE_SHIFT_TURN_LEFT;
        }
        mOldAngle = angle;
        return true;
    }
    return false;
}

MtObject* cJob04CircleShift::MyDTI::newInstance() const {
    return new (16u) cJob04CircleShift;
}

const MtDTI& cJob04CircleShiftBegin::getDTI() const {
    return cJob04CircleShiftBegin::DTI;
}

void cJob04CircleShiftBegin::preInit() {
    this->cAction::preInit();
    uDDOModel* t0 = mpModel;
    if (!t0->mIsHuman) {
        return;
    }
    uHuman* pHm = static_cast<uHuman*>(t0);
    if (pHm->mpJob04 == nullptr) {
        return;
    }
    bool t1 = t0->isMaster();
    cpJob04* t2 = pHm->mpJob04;
    if (t1) {
        cContextInterface::setActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, static_cast<unsigned char>(t2->mCircleFlgs));
    } else {
        t2->mCircleFlgs = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    }
}

void cJob04CircleShiftBegin::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNoOld() == 8215) {
            if (mpHuman->getStateActionPtr() != nullptr) {
                if (mpHuman->getStateActionPtr()->mpCurrentState != nullptr) {
                    static_cast<cStateActJob04CircleShift*>(mpHuman->getStateActionPtr()->mpCurrentState)->shiftSetup();
                }
            }
        }
    }
    mpHuman->setDDOMotion(MOT_BASE, 1084u, false, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 8214;
}

__attribute__((weak)) void cJob04CircleShiftBegin::move() {
    DDON_STUB("cJob04CircleShiftBegin::move")
    /* stub */
}

MtObject* cJob04CircleShiftBegin::MyDTI::newInstance() const {
    return new (16u) cJob04CircleShiftBegin;
}

const MtDTI& cJob04CircleShiftEnd::getDTI() const {
    return cJob04CircleShiftEnd::DTI;
}

__attribute__((weak)) void cJob04CircleShiftEnd::init() {
    DDON_STUB("cJob04CircleShiftEnd::init")
    /* stub */
}

void cJob04CircleShiftEnd::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActBase::move();
    if (!mIsEndShift) {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if (t0->uDDOModel::mIsPlayer) {
                if (mUsingShlCount != 0) {
                    if (mUsingShlCount == 1) {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(108u, mpModel, false);
                    } else {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(109u, mpModel, false);
                    }
                } else {
                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(107u, mpModel, false);
                }
            }
        }
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (mpHuman->getStateActionPtr() != nullptr) {
                cStateActJob04CircleShift* pState = static_cast<cStateActJob04CircleShift*>(mpHuman->getStateActionPtr()->mpCurrentState);
                if (pState != nullptr) {
                    pState->endShift();
                }
                mIsEndShift = true;
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            } else {
                mIsEndShift = true;
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

MtObject* cJob04CircleShiftEnd::MyDTI::newInstance() const {
    return new (16u) cJob04CircleShiftEnd;
}

const MtDTI& cJob04Custom03Shot::getDTI() const {
    return cJob04Custom03Shot::DTI;
}

void cJob04Custom03Shot::init() {
    this->cHmMagicChantCustomShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpHuman->mpJob04->mIsHealSpot = true;
    mpHuman->mpJob04->setHealSpotTimer(static_cast<u32>(mSkillLv));
    mpHuman->mpJob04->killCureSpot();
    mpHuman->mpJob04->KillEnergySpot();
}

void cJob04Custom03Shot::magicEnd() {
    if ((mpMagChanPar->mEndType & 1u) != 0) {
        if (!isActionMotionEnd(MOT_BASE)) {
            return;
        }
    }
    endAction();
}

MtObject* cJob04Custom03Shot::MyDTI::newInstance() const {
    return new (16u) cJob04Custom03Shot;
}

const MtDTI& cJob04Custom04Shot::getDTI() const {
    return cJob04Custom04Shot::DTI;
}

void cJob04Custom04Shot::init() {
    this->cHmMagicChantCustomShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpHuman->mpJob04->mIsCureSpot = true;
    mpHuman->mpJob04->setCureSpotTimer(static_cast<u32>(mSkillLv));
    mpHuman->mpJob04->killHealSpot();
    mpHuman->mpJob04->KillEnergySpot();
}

void cJob04Custom04Shot::magicEnd() {
    if ((mpMagChanPar->mEndType & 1u) != 0) {
        if (!isActionMotionEnd(MOT_BASE)) {
            return;
        }
    }
    endAction();
}

MtObject* cJob04Custom04Shot::MyDTI::newInstance() const {
    return new (16u) cJob04Custom04Shot;
}

const MtDTI& cJob04Custom10Shot::getDTI() const {
    return cJob04Custom10Shot::DTI;
}

void cJob04Custom10Shot::init() {
    this->cHmMagicChantCustomShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpHuman->mpJob04->mIsEnergySpot = true;
    mpHuman->mpJob04->setEnergySpotTimer(static_cast<u32>(mSkillLv));
    mpHuman->mpJob04->killHealSpot();
    mpHuman->mpJob04->killCureSpot();
}

void cJob04Custom10Shot::magicEnd() {
    if ((mpMagChanPar->mEndType & 1u) != 0) {
        if (!isActionMotionEnd(MOT_BASE)) {
            return;
        }
    }
    endAction();
}

MtObject* cJob04Custom10Shot::MyDTI::newInstance() const {
    return new (16u) cJob04Custom10Shot;
}

const MtDTI& cJob04CustomCircleShot::getDTI() const {
    return cJob04CustomCircleShot::DTI;
}

void cJob04CustomCircleShot::init() {
    this->cHmMagicChantCustomShot::init();
    u32 nowActNo = mpHuman->getActMgrPtr()->getActionNo();
    if (nowActNo != 4120) {
        if (nowActNo == 4150) {
            mpHuman->mpJob04->setFeildBitFlg(128u, true);
            mpHuman->mLimitActCtrl.setLimitedActInfo(4148, true);
        } else {
            if (nowActNo == 4125) {
                mpHuman->mpJob04->setFeildBitFlg(8u, true);
                mpHuman->mLimitActCtrl.setLimitedActInfo(4123, true);
            } else {
                if (mpHuman->mpJob04 != nullptr) {
                    mpHuman->mpJob04->customCircleActionProc(nowActNo);
                }
            }
        }
    } else {
        if (mSkillLv > 5) {
            mpHuman->mpJob04->setGuardBits(1u);
        } else {
            mpHuman->mpJob04->setGuardBits(0u);
        }
        mpHuman->mLimitActCtrl.setLimitedActInfo(4118, true);
    }
}

MtObject* cJob04CustomCircleShot::MyDTI::newInstance() const {
    return new (16u) cJob04CustomCircleShot;
}

const MtDTI& cJob04Floating::getDTI() const {
    return cJob04Floating::DTI;
}

__attribute__((weak)) void cJob04Floating::init() {
    DDON_STUB("cJob04Floating::init")
    /* stub */
}

__attribute__((weak)) void cJob04Floating::move() {
    DDON_STUB("cJob04Floating::move")
    /* stub */
}

void cJob04Floating::final() {
    mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag & 0xFFEFFFFFFFFFFFFFul;
    this->cHumanActBase::final();
}

MtObject* cJob04Floating::MyDTI::newInstance() const {
    return new (16u) cJob04Floating;
}

const MtDTI& cJob04HolyWind::getDTI() const {
    return cJob04HolyWind::DTI;
}

__attribute__((weak)) void cJob04HolyWind::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    DDON_STUB("cJob04HolyWind::ShlInitSub")
    /* stub */
}

MtObject* cJob04HolyWind::MyDTI::newInstance() const {
    return new (16u) cJob04HolyWind;
}

const MtDTI& cJob04NormalCircleShot::getDTI() const {
    return cJob04NormalCircleShot::DTI;
}

void cJob04NormalCircleShot::init() {
    this->cHmMagicChantNormalShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
    mpHuman->mpJob04->normalCircleActionProc(nowAct);
}

MtObject* cJob04NormalCircleShot::MyDTI::newInstance() const {
    return new (16u) cJob04NormalCircleShot;
}

const MtDTI& cJob04PreAttackAirS::getDTI() const {
    return cJob04PreAttackAirS::DTI;
}

__attribute__((weak)) void cJob04PreAttackAirS::init() {
    DDON_STUB("cJob04PreAttackAirS::init")
    /* stub */
}

void cJob04PreAttackAirS::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mpHuman->mIsLandActJudge = true;
    if (!mpHuman->isMaster()) {
        return;
    }
    s32 t0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
    if (mSeqCnt != t0) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 8197;
        }
    }
    mSeqCnt = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
}

void cJob04PreAttackAirS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob04PreAttackAirS::MyDTI::newInstance() const {
    return new (16u) cJob04PreAttackAirS;
}

const MtDTI& cJob04PreAttackS::getDTI() const {
    return cJob04PreAttackS::DTI;
}

__attribute__((weak)) void cJob04PreAttackS::init() {
    DDON_STUB("cJob04PreAttackS::init")
    /* stub */
}

__attribute__((weak)) void cJob04PreAttackS::move() {
    DDON_STUB("cJob04PreAttackS::move")
    /* stub */
}

__attribute__((weak)) void cJob04PreAttackS::final() {
    DDON_STUB("cJob04PreAttackS::final")
    /* stub */
}

MtObject* cJob04PreAttackS::MyDTI::newInstance() const {
    return new (16u) cJob04PreAttackS;
}

const MtDTI& cJob04PreClimbEnemyAttack::getDTI() const {
    return cJob04PreClimbEnemyAttack::DTI;
}

void cJob04PreClimbEnemyAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1064u, true, 0u, 5.0f, 0.0f, 1.0f);
    mSeqCnt = 0;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    misCircle = false;
}

__attribute__((weak)) void cJob04PreClimbEnemyAttack::move() {
    DDON_STUB("cJob04PreClimbEnemyAttack::move")
    /* stub */
}

void cJob04PreClimbEnemyAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob04PreClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob04PreClimbEnemyAttack;
}

const MtDTI& cJob04ShortChargeEnd::getDTI() const {
    return cJob04ShortChargeEnd::DTI;
}

void cJob04ShortChargeEnd::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4139u);
    mpHuman->setCstmMotionList(mCustomSkillID);
    mpHuman->setCstmCollision(mCustomSkillID);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    cpEffectProvider* t0 = mpHuman->mpEffectProvider;
    t0->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    mpHuman->setDDOMotion(MOT_BASE, 1166u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 0x200000u;
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpHuman->mpJob04->mIsShortCharge = false;
}

void cJob04ShortChargeEnd::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanCustomBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob04ShortChargeEnd::final() {
    mpHuman->resetCstmMotionList();
    this->cHumanActBase::final();
}

MtObject* cJob04ShortChargeEnd::MyDTI::newInstance() const {
    return new (16u) cJob04ShortChargeEnd;
}

const MtDTI& cJob04ShortChargeShot::getDTI() const {
    return cJob04ShortChargeShot::DTI;
}

__attribute__((weak)) void cJob04ShortChargeShot::init() {
    DDON_STUB("cJob04ShortChargeShot::init")
    /* stub */
}

void cJob04ShortChargeShot::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHmMagicChant<cHumanCustomBase>::move();
    mIsUseLockon = false;
    mStaminaCount = mpHuman->getDeltaTime() + mStaminaCount;
    if (mpHuman->isMaster()) {
        if (mStaminaCount > 77.0f) {
            mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 16u, static_cast<u32>(mSkillLv), false);
        }
    }
    if (this->cAction::mRno0 == 1) {
        if (mpHuman->isMaster()) {
            if (mpHuman->getContextPlayerInfo() != nullptr) {
                if (mpActMgr != nullptr) {
                    if (0.0f >= mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri) {
                        mpHuman->getActionRequestPtr()->mEndAction = 29;
                        endAction();
                    }
                }
            }
        }
    } else {
        if (this->cAction::mRno0 == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                mpHuman->setDDOMotion(MOT_BASE, 1165u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        }
    }
}

void cJob04ShortChargeShot::final() {
    mIsUseLockon = false;
    mpHuman->resetCstmMotionList();
    mpHuman->mIsShotDead = false;
    this->cHmMagicChant<cHumanCustomBase>::final();
}

__attribute__((weak)) MtObject* cJob04ShortChargeShot::MyDTI::newInstance() const {
    DDON_STUB("cJob04ShortChargeShot::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob04SoulImpact::getDTI() const {
    return cJob04SoulImpact::DTI;
}

void cJob04SoulImpact::init() {
    this->cHumanActDead::init();
    mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 128u;
    getCustomSkillIDAndLevelFromActNo(4123u);
    mpHuman->setCstmMotionList(mCustomSkillID);
    mpHuman->setCstmCollision(mCustomSkillID);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    cpEffectProvider* t0 = mpHuman->mpEffectProvider;
    t0->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpHuman->mpJob04->excuteSoulBomb();
}

void cJob04SoulImpact::move() {
    this->cHumanActDead::move();
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(114u, static_cast<const uDDOModel*>(mpHuman), false);
}

void cJob04SoulImpact::final() {
    this->cHumanActDead::final();
    mpHuman->resetCstmMotionList();
    mpHuman->resetCstmCollision();
    mpHuman->resetCstmMotionSe();
}

MtObject* cJob04SoulImpact::MyDTI::newInstance() const {
    return new (16u) cJob04SoulImpact;
}

inline cJob04PreAttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04PreAttackS::MyDTI cJob04PreAttackS::DTI("cJob04PreAttackS", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob04AttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04AttackS::MyDTI cJob04AttackS::DTI("cJob04AttackS", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cJob04PreAttackAirS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04PreAttackAirS::MyDTI cJob04PreAttackAirS::DTI("cJob04PreAttackAirS", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob04AttackAirS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04AttackAirS::MyDTI cJob04AttackAirS::DTI("cJob04AttackAirS", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cJob04NormalCircleShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04NormalCircleShot::MyDTI cJob04NormalCircleShot::DTI("cJob04NormalCircleShot", &::cHmMagicChantNormalShot::DTI, 192ul, 0u, 0u);

inline cJob04AttackLEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04AttackLEnd::MyDTI cJob04AttackLEnd::DTI("cJob04AttackLEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob04AttackAirLEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04AttackAirLEnd::MyDTI cJob04AttackAirLEnd::DTI("cJob04AttackAirLEnd", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob04PreClimbEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04PreClimbEnemyAttack::MyDTI cJob04PreClimbEnemyAttack::DTI("cJob04PreClimbEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob04Custom03Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04Custom03Shot::MyDTI cJob04Custom03Shot::DTI("cJob04Custom03Shot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob04Custom04Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04Custom04Shot::MyDTI cJob04Custom04Shot::DTI("cJob04Custom04Shot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob04Custom10Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04Custom10Shot::MyDTI cJob04Custom10Shot::DTI("cJob04Custom10Shot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob04CustomCircleShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04CustomCircleShot::MyDTI cJob04CustomCircleShot::DTI("cJob04CustomCircleShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob04HolyWind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04HolyWind::MyDTI cJob04HolyWind::DTI("cJob04HolyWind", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob04Floating::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04Floating::MyDTI cJob04Floating::DTI("cJob04Floating", &::cHumanActBase::DTI, 104ul, 0u, 0u);

inline cJob04SoulImpact::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04SoulImpact::MyDTI cJob04SoulImpact::DTI("cJob04SoulImpact", &::cHumanActDead::DTI, 80ul, 0u, 0u);

inline cJob04ShortChargeEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04ShortChargeEnd::MyDTI cJob04ShortChargeEnd::DTI("cJob04ShortChargeEnd", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob04CircleShiftBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04CircleShiftBegin::MyDTI cJob04CircleShiftBegin::DTI("cJob04CircleShiftBegin", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob04CircleShift::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04CircleShift::MyDTI cJob04CircleShift::DTI("cJob04CircleShift", &::cHumanActBase::DTI, 104ul, 0u, 0u);

inline cJob04CircleShiftEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04CircleShiftEnd::MyDTI cJob04CircleShiftEnd::DTI("cJob04CircleShiftEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob04BulastOptionPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04BulastOptionPre::MyDTI cJob04BulastOptionPre::DTI("cJob04BulastOptionPre", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob04BulastOption::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob04BulastOption::MyDTI cJob04BulastOption::DTI("cJob04BulastOption", &::cJob04CustomCircleShot::DTI, 192ul, 0u, 0u);

