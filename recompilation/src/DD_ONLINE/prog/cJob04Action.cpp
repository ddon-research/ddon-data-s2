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

MtObject* cJob04PreAttackS::MyDTI::newInstance() const {
    return new (16u) cJob04PreAttackS;
}

void cJob04PreAttackS::init() {
    cHumanActBase::init();
    mSeqCnt = 0;
    mChargeCount = 0;
    
    mpModel->setDDOMotion(nHuman::MOT_JOB04_SHOT_00, true, 0, -1.0f, 0.0f, 1.0f);
    
    if (mpHuman->isMaster()) {
        cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
        pCharge->setupChargeStart(2, true, cpChargeCtrl::CHGTYPE_NONE);
        f32 lv1time = mpHuman->getJobAdjustParam(11);
        f32 lv2time = mpHuman->getJobAdjustParam(12);
        pCharge->setChargeParm(0, lv1time, 1.0f, 10.0f);
        pCharge->setChargeParm(1, lv2time, 1.0f, 10.0f);
        pCharge->requestChargeStart();
    
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
        sEffectExt::EfcParam param;
        u32 jointno = 0;
        rEffectProvider::EffectParam* pPara = pEpv->getEffectInfo()->getEffectParam(3, 7);
        if (pPara != nullptr) {
            jointno = pPara->getJointNo();
            param.setParent(mpHuman, jointno);
            mpHuman->mpEffectStatusManager->setSynchronizeEffect(
                0x8000000000000ULL,
                sEffectExt::EFC_END_TYPE_FINISH,
                pEpv,
                3,
                7,
                param,
                mpHuman);
        }
    }
    
    f32 dist = mpHuman->getComAdjustParam(4);
    (void)dist;
    if (mpHuman->isMyPlayer()) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->getTargetPos() - pCamera->getCameraPos(), *mpModel);
            mpModel->mpRotateCtrl->setFinalDir(dir, 1.0f);
        }
    }
}

void cJob04PreAttackS::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    mpModel->mObjStatus |= 0x2000;
    if (mpHuman->isMaster()) {
        if (mpModel->getChargeCtrlPtr()->getIsGoingNextLevel()) {
            if (mChargeCount == 0) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 101, mpHuman, mpHuman, -1);
            } else {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 102, mpHuman, mpHuman, -1);
            }
            mChargeCount++;
        }
        if (mpModel->getChargeCtrlPtr()->getMaxChargeLevel() != mpModel->getChargeCtrlPtr()->getNowChargeLevel()) {
            mpHuman->mpEffectStatusManager->onSyncFlag(0x8000000000000);
        }
    }
}

void cJob04PreAttackS::final() {
    if (mpHuman->isMyPlayer()) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->getTargetPos() - pCamera->getCameraPos(), *mpModel);
            mpModel->mpRotateCtrl->setFinalDirByFrame(dir, 1.0f);
            cContextInterface& pInterface = mpModel->getContextInterface();
            pInterface.setNetDir(nDDOMath::getAngleFromVector(dir));
        }
    }
    mpHuman->getChargeCtrlPtr()->endCharge();
    cHumanActBase::final();
}

MtObject* cJob04AttackS::MyDTI::newInstance() const {
    return new (16u) cJob04AttackS;
}

void cJob04AttackS::preInit() {
    cAction::preInit();
    if (!mpModel->isHuman()) {
        return;
    }
    uHuman* pHm = static_cast<uHuman*>(mpModel);
    if (pHm->mpJob04 == nullptr) {
        return;
    }
    cContextInterface& pInterface = pHm->getContextInterface();
    if (pHm->isPlayer()) {
        const cpLockOn::cLockOnTarget* plock;
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pHm->isMaster()) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCamera == nullptr) {
                return;
            }
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->getTargetPos() - pCamera->getCameraPos(), *mpModel);
            mpModel->mpRotateCtrl->setFinalDir(dir, 1.0f);
            MtVector3 cameraVec = (pCamera->getTargetPos() - pCamera->getCameraPos()).normalize();
            plock = sLockOnManager::getInstance()->getShootTarget(pHm, cameraVec, pCamera->getCameraPos(), 2000.0f, cos(0.52359885f), nullptr, nullptr, 0);
            if (plock != nullptr) {
                if (plock->getDDOModelOwner() != nullptr) {
                    mpModel->getShlShotCtrlPtr()->setTargetUId(plock->getDDOModelOwner()->getUnitParam());
                    pInterface.setActFreeWork(plock->getDDOModelOwner()->getUnitParam());
                }
                mpModel->getShlShotCtrlPtr()->setLockOnIndex(mLockOnIndex);
            } else {
                pInterface.setActFreeWork(0);
            }
        } else {
            u32 uid = pInterface.getActFreeWork();
            if (uid != 0) {
                uDDOModel* pTgt = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(uid));
                if (pTgt != nullptr) {
                    mpModel->getShlShotCtrlPtr()->setTargetUId(pTgt->getUnitParam());
                    MtVector3 dir = nDDOMath::normalizeOwnerXZ(pTgt->getWorldPos() - mpModel->getWorldPos(), *mpModel);
                    mpModel->mpRotateCtrl->setFinalDir(dir, 1.0f);
                }
            } else {
                sLockOnManager::getInstance()->getShootTarget(pHm, pHm->getQuat().getDirection(), pHm->getWorldPos(), 2000.0f, cos(0.52359885f), nullptr, nullptr, 0);
            }
        }
    } else {
        pHm->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
    }
}

void cJob04AttackS::init() {
    cHumanActBase::init();
    mIsShot = false;
    mpModel->setDDOMotion(nHuman::MOT_JOB04_SHOT_01, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    if (mpModel->isPlayer()) {
        mTargetId = mpModel->getShlShotCtrlPtr()->getTargetUId();
        mLockOnIndex = mpModel->getShlShotCtrlPtr()->getLockOnIndex();
        if (!mpModel->isMaster()) {
            uDDOModel* pTgt = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(mTargetId));
            if (pTgt != nullptr) {
                mShotVec = nDDOMath::normalizeOwnerXZ(pTgt->getWorldPos() - mpModel->getWorldPos(), *mpModel);
            }
        }
    }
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

MtObject* cJob04PreAttackAirS::MyDTI::newInstance() const {
    return new (16u) cJob04PreAttackAirS;
}

void cJob04PreAttackAirS::init() {
    cHumanActBase::init();
    
    mSeqCnt = 0;
    mpModel->setDDOMotion(0x419, true, 0, -1.0f, 0.0f, 1.0f);
    
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    
    if (mpHuman->isMyPlayer()) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->getTargetPos() - pCamera->getCameraPos(), *mpModel);
            mpModel->mpRotateCtrl->setFinalDirByFrame(dir, 1.0f);
        }
    }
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

MtObject* cJob04AttackAirS::MyDTI::newInstance() const {
    return new (16u) cJob04AttackAirS;
}

void cJob04AttackAirS::preInit() {
    cAction::preInit();
    if (!mpModel->isHuman()) {
        return;
    }
    uHuman* pHm = static_cast<uHuman*>(mpModel);
    if (pHm->mpJob04 == nullptr) {
        return;
    }
    cContextInterface& pInterface = pHm->getContextInterface();
    if (pHm->isPlayer()) {
        const cpLockOn::cLockOnTarget* plock;
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pHm->isMaster()) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCamera == nullptr) {
                return;
            }
            MtVector3 cameraVec = (pCamera->getTargetPos() - pCamera->getCameraPos()).normalize();
            plock = sLockOnManager::getInstance()->getShootTarget(pHm, cameraVec, pCamera->getCameraPos(), 2000.0f, cos(0.52359885f), nullptr, nullptr, 0);
            if (plock != nullptr) {
                if (plock->getDDOModelOwner() != nullptr) {
                    mpModel->getShlShotCtrlPtr()->setTargetUId(plock->getDDOModelOwner()->getUnitParam());
                    pInterface.setActFreeWork(plock->getDDOModelOwner()->getUnitParam());
                }
                mpModel->getShlShotCtrlPtr()->setLockOnIndex(mLockOnIndex);
            } else {
                pInterface.setActFreeWork(0);
            }
        } else {
            u32 uid = pInterface.getActFreeWork();
            if (uid != 0) {
                uDDOModel* pTgt = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(uid));
                if (pTgt != nullptr) {
                    mpModel->getShlShotCtrlPtr()->setTargetUId(pTgt->getUnitParam());
                    MtVector3 dir = nDDOMath::normalizeOwnerXZ(pTgt->getWorldPos() - mpModel->getWorldPos(), *mpModel);
                    mpModel->mpRotateCtrl->setFinalDir(dir, 1.0f);
                }
            } else {
                sLockOnManager::getInstance()->getShootTarget(pHm, pHm->getQuat().getDirection(), pHm->getWorldPos(), 2000.0f, cos(0.52359885f), nullptr, nullptr, 0);
            }
        }
    } else {
        pHm->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
    }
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

MtObject* cJob04NormalCircleShot::MyDTI::newInstance() const {
    return new (16u) cJob04NormalCircleShot;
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

MtObject* cJob04AttackLEnd::MyDTI::newInstance() const {
    return new (16u) cJob04AttackLEnd;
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

void cJob04AttackLEnd::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    const s32 WaitMot = nHuman::MOT_JOB04_HEALING_END;
    const s32 BlendMot = nHuman::MOT_JOB04_HEALING_END_TOP;
    u32 MotNo = WaitMot;
    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
    bool isMove = false;
    if (mpHuman->isMaster()) {
        if (moveInfo.type == cpInput::MV_WALK || moveInfo.type == cpInput::MV_RUN) {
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
                MotNo = 0x307;
            } else {
                MotNo = 0x306;
            }
        } else {
            MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
            targetAngle = nDDOMath::getTargetRadianY(targetPos, mpModel->getWorldPos());
            f32 lengthSq = (targetPos - mpModel->mPos).lengthSq();
            if (lengthSq >= 40000.0f) {
                MotNo = 0x307;
            } else {
                MotNo = 0x306;
            }
        }
        f32 speed = 0.0f;
        const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam(mpActMgr->getActionNo());
        if (pActParam != nullptr) {
            if (MotNo == 0x307) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                    speed = mpHuman->getComAdjustParam(0x1a);
                } else if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                    speed = mpHuman->getComAdjustParam(0x1b);
                } else {
                    speed = mpHuman->getComAdjustParam(0x1c);
                }
            } else {
                speed = mpHuman->getComAdjustParam(0x1d);
            }
        }
        mpModel->mVelocity = nDDOMath::calcVelocityXZ(speed, targetAngle);
        mpModel->setFinalAngleY(targetAngle, -1.0f);
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
    u32 nowMotNo = mpHuman->getMotionNo(MOT_BASE);
    if (nowMotNo == 0x306 || nowMotNo == 0x307) {
        if (mpHuman->isBlendMotionEnd()) {
            u32 MotNo = mpHuman->getMotionNo(MOT_BASE);
            if (MotNo == 0x307) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_RUN);
            } else if (MotNo == 0x306) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_WALK);
            }
            endAction();
            return;
        } else {
            uModel::Motion* pMot = mpHuman->getBlendMotion();
            if (pMot == nullptr || pMot->getMotionNo() == 0xffff) {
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
    u32 oldMotNo = mpHuman->getMotionNo(MOT_BASE);
    if (MotNo != oldMotNo) {
        u32 motNo;
        u32 attr;
        f32 frame;
        f32 speed;
        if (MotNo != 0x306 && MotNo != 0x307) {
            bool isSuccess = mpHuman->getBlendMotionParam(motNo, attr, frame, speed);
            if (isSuccess && motNo != 0xffff) {
                mpHuman->setDDOMotion(MotNo, false, 1, 10.0f, frame, speed);
            } else {
                mpHuman->setDDOMotion(MotNo, false, 1, 10.0f, 0.0f, 1.0f);
            }
            mpHuman->cancelBlendMotion();
        } else {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            if (pMot->getMotionNo() != 0xffff) {
                frame = pMot->getFrame();
                speed = pMot->getSpeed();
                mpHuman->setDDOMotion(MotNo, false, 1, 10.0f, frame, speed);
                if (oldMotNo != 0x306 && oldMotNo != 0x307) {
                    mpHuman->setBlendMotion(BlendMot, false, 1, 5.0f, frame, speed, -1.0f);
                }
            } else {
                mpHuman->setDDOMotion(MotNo, false, 1, 10.0f, 0.0f, 1.0f);
                mpHuman->setBlendMotion(BlendMot, false, 1, 5.0f, 0.0f, 1.0f, -1.0f);
            }
        }
    }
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

MtObject* cJob04AttackAirLEnd::MyDTI::newInstance() const {
    return new (16u) cJob04AttackAirLEnd;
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

MtObject* cJob04PreClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob04PreClimbEnemyAttack;
}

void cJob04PreClimbEnemyAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1064u, true, 0u, 5.0f, 0.0f, 1.0f);
    mSeqCnt = 0;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    misCircle = false;
}

void cJob04PreClimbEnemyAttack::move() {
    mpModel->mObjStatus |= 0x20;
    cHumanActBase::move();
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != mSeqCnt) {
        u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
        if (mpHuman->getJob() == nHuman::JOB_ID_04 && !misCircle) {
            mpHuman->mpJob04->climbCircleActionProc(nowAct);
            u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
            switch (nowAct) {
            case nHuman::ACT_JOB_04_PRE_CLIMEB_HEAL:
                mpHuman->setLimitedActInfo(nHuman::ACT_JOB_04_PRE_CLIMEB_HEAL, true);
                break;
            case nHuman::ACT_JOB_04_PRE_CLIMEB_SAINT:
                mpHuman->setLimitedActInfo(nHuman::ACT_JOB_04_PRE_CLIMEB_SAINT, true);
                break;
            }
            misCircle = true;
        }
        if (mpHuman->isMyPlayer()) {
            u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
            switch (nowAct) {
            case nHuman::ACT_JOB_04_PRE_CLIMEB_HEAL:
                nDDOUtility::requestOnTutorialFlg(76);
                break;
            case nHuman::ACT_JOB_04_PRE_CLIMEB_SAINT:
                nDDOUtility::requestOnTutorialFlg(89);
                break;
            }
        }
    }
    updateClimbInterpolatePos(*mpHuman);
    if (!findClimbCapsuleError()) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_FALL);
        }
        return;
    }
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    followCapsule(climbInfo, mpHuman);
    if (mpHuman->isMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cJob04PreClimbEnemyAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob04Custom03Shot::MyDTI::newInstance() const {
    return new (16u) cJob04Custom03Shot;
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

MtObject* cJob04Custom04Shot::MyDTI::newInstance() const {
    return new (16u) cJob04Custom04Shot;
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

MtObject* cJob04Custom10Shot::MyDTI::newInstance() const {
    return new (16u) cJob04Custom10Shot;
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

MtObject* cJob04CustomCircleShot::MyDTI::newInstance() const {
    return new (16u) cJob04CustomCircleShot;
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

MtObject* cJob04HolyWind::MyDTI::newInstance() const {
    return new (16u) cJob04HolyWind;
}

void cJob04HolyWind::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    MtVector3 tTarPos = mpModel->getTargetPos();
    if (tTarPos == MtVector3::Zero) {
        tTarPos = mpModel->getWorldPos();
        tTarPos += mpModel->getQuat().getDirection() * 700.0f;
        tTarPos.y = mpModel->getWorldPos().y + 200.0f;
        info->mTargetPos = tTarPos;
        info->mShotGroup = 9;
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            info->mShotIndex = 12;
        } else {
            info->mShotIndex = 11;
        }
    }
}

MtObject* cJob04Floating::MyDTI::newInstance() const {
    return new (16u) cJob04Floating;
}

void cJob04Floating::init() {
    this->cHumanActBase::init();
    mMoveType = (mpParam->getParam0() != 0);
    mpModel->mVelocity = MtVector3::Zero;
    mpModel->mAcceleration = MtVector3::AxisY * -10.0f;
    u32 motNo = nHuman::MOT_JOB04_FLOATING_BEGIN;
    mpHuman->setDDOMotion(motNo, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->setFallAction(nHuman::ACT_FALL);
    mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 3u);
    mMaxFloatingTime = mpHuman->getJobAdjustParam(8u);
    mMaxFloatingTime = (mMaxFloatingTime != 0.0f) ? mMaxFloatingTime : 0.0f;
    mNowFloatingTime = 0.0f;
    mMovement = mpHuman->getJumpParam()->mSpeedZ;
    if (mpHuman->getJob() == nHuman::JOB_ID_04 && mpHuman->mpJob04 != nullptr) {
        mpHuman->mpJob04->setCanFloating(false);
    }
    mStaminaVal = 0.0f;
    mStaminaVal = mpHuman->getJobAdjustParam(10u);
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(4, 0);
    if (pProParam != nullptr) {
        param.setParent(mpHuman, pProParam->getJointNo());
    }
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x10000000000000ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 4, 0, param, mpHuman);
    s32 level;
    s32 abiparam;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0143, level, abiparam, 0u)) {
        mMaxFloatingTime *= (1.0f + (static_cast<f32>(abiparam) / 100.0f));
    }
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0142, level, abiparam, 0u)) {
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 21u, static_cast<u32>(level), false);
    }
}

void cJob04Floating::move() {
    mpModel->mObjStatus |= 0x2;
    mpHuman->onLandActJudge();
    cHumanActBase::move();
    mpHuman->mpEffectStatusManager->onSyncFlag(0x10000000000000ULL);
    mJumpParamCtrl.updateParam(mpHuman);
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB04_FLOATING_LOOP, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
    }
    if (mpModel->isMaster()) {
        if (mpHuman->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE && !mMoveType) {
            mMoveType = true;
        }
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 6, 1, false);
        cContextPlayerInfo* pInfo = mpHuman->getContextPlayerInfo();
        if (pInfo != nullptr && pInfo->isStaminaEmpty()) {
            endAction();
            mpHuman->getActionRequestPtr()->reqFallAction();
            return;
        }
    }
    if (mpHuman->isMaster() && mpHuman->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
        mpHuman->setFinalAngleY(mpHuman->getInputPtr()->mMoveInfo.angle, 0.1f);
    }
    mNowFloatingTime += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
    if (mNowFloatingTime >= mMaxFloatingTime) {
        mpHuman->getActionRequestPtr()->reqFallAction();
    }
    if (mMoveType) {
        mpHuman->mVelocity.x = (mpHuman->mQuat.getDirection().normalizeFast() * mMovement).x;
        mpHuman->mVelocity.z = (mpHuman->mQuat.getDirection().normalizeFast() * mMovement).z;
        if (mMovement > mpHuman->getJumpParam()->mDampingZ) {
            mMovement -= mpHuman->getJumpParam()->mDampingZ * mpModel->mDeltaTime;
        }
    }
    s32 level;
    s32 abiparam;
    if (mpHuman->getContextPlayerInfo() != nullptr &&
        mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0142, level, abiparam, 0)) {
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 21, level, false);
    }
}

void cJob04Floating::final() {
    mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag & 0xFFEFFFFFFFFFFFFFul;
    this->cHumanActBase::final();
}

MtObject* cJob04SoulImpact::MyDTI::newInstance() const {
    return new (16u) cJob04SoulImpact;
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

MtObject* cJob04ShortChargeShot::MyDTI::newInstance() const {
    return new (16u) cJob04ShortChargeShot;
}

void cJob04ShortChargeShot::init() {
    cHmMagicChantCustomBase::init();
    mpHuman->setShotDead(false);
    LoadCustomSkillResouce(static_cast<u32>(mpParam->getParam4()));
    mprEpvSkill = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    if (mprEpvSkill == nullptr) {
        mprEpvSkill = mprEpvCmn;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    u32 group = 0;
    u32 index = 0;
    if (mpMagChanPar != nullptr) {
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            group = mpMagChanPar->mShlGroupNumberNext;
            index = mpMagChanPar->mShlIndexNumberNext;
        } else {
            group = mpMagChanPar->mShlGroupNumber;
            index = mpMagChanPar->mShlIndexNumber;
        }
        MtMatrix mat;
        MtMatrix offsetMat;
        mat = mpModel->getWorldMatrix(-1);
        offsetMat = mpMagChanPar->mShotPosOffset;
        offsetMat.mulMatrix(mat);
        info.mPos = offsetMat.m[3];
        info.mDirection = offsetMat.m[2].normalizeFast();
        info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
        info.mShotGroup = group;
        info.mShotIndex = index;
        mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
        setMagicMotion(mpMagChanPar->mShotMot, false);
        if (mpHuman->getJob() == nHuman::JOB_ID_04) {
            mpHuman->mpJob04->setIsShortChargeFlg(true);
        }
    }
    mStaminaCount = 0.0f;
    mIsUseLockon = false;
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

MtObject* cJob04ShortChargeEnd::MyDTI::newInstance() const {
    return new (16u) cJob04ShortChargeEnd;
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

MtObject* cJob04CircleShiftBegin::MyDTI::newInstance() const {
    return new (16u) cJob04CircleShiftBegin;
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

void cJob04CircleShiftBegin::move() {
    cHumanActBase::move();
    if (mpHuman->isMaster() && nHumanActUtility::cheakSequence(*mpHuman, 0x10, 1, MOT_BASE)) {
        endAction();
    }
    if (mpHuman->isMyPlayer()) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->getTargetPos() - pCamera->getCameraPos(), *mpModel);
            mpModel->mpRotateCtrl->setFinalDir(dir, 0.558505416f);
        }
    }
}

MtObject* cJob04CircleShift::MyDTI::newInstance() const {
    return new (16u) cJob04CircleShift;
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
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    if (mpHuman->isMyPlayer()) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->mTargetPos - pCamera->mCameraPos, *mpModel);
            mpModel->mpRotateCtrl->setFinalDir(dir, 0.5585054f);
        }
    }
    if (checkChantAction()) {
        moveTop();
        moveBot();
        mBeforeAct = CIRCLE_SHIFT_MOVE_TYPE_MOVE;
    } else if (checkChantTurn()) {
        mpModel->mVelocity = MtVector3::Zero;
        mpModel->setDDOMotion(nHuman::MOT_JOB04_CIRCLE_SHIFT, false, 1, 16.0f, 84.0f, 1.0f);
        mBeforeAct = CIRCLE_SHIFT_MOVE_TYPE_TURN;
    } else {
        if (mBeforeAct == CIRCLE_SHIFT_MOVE_TYPE_MOVE || mBeforeAct == CIRCLE_SHIFT_MOVE_TYPE_TURN) {
            mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFF, true, 0, -1.0f, 0.0f, 1.0f);
            mpModel->mVelocity = MtVector3::Zero;
        }
        if (mBeforeAct == CIRCLE_SHIFT_MOVE_TYPE_BEGIN) {
            mBeforeAct = CIRCLE_SHIFT_MOVE_TYPE_BEGIN;
        } else {
            mpModel->setDDOMotion(nHuman::MOT_JOB04_CIRCLE_SHIFT, false, 1, 16.0f, 84.0f, 1.0f);
            mBeforeAct = CIRCLE_SHIFT_MOVE_TYPE_WAIT;
        }
    }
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

void cJob04CircleShift::final() {
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    this->cHumanActBase::final();
}

MtObject* cJob04CircleShiftEnd::MyDTI::newInstance() const {
    return new (16u) cJob04CircleShiftEnd;
}

void cJob04CircleShiftEnd::init() {
    cHumanActBase::init();
    mpModel->setDDOMotion(nHuman::MOT_JOB04_CIRCLE_SHIFT_END, false, 1, -1.0f, 0.0f, 1.0f);
    mUsingShlCount = 0;
    if (mpHuman->mpJob04 != nullptr) {
        if (mpHuman->mpJob04->isActiveShiftNormalCircle()) {
            mUsingShlCount++;
        }
        if (mpHuman->mpJob04->isActiveShiftCustomCircle()) {
            mUsingShlCount++;
        }
        if (mUsingShlCount != 0) {
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mPos = mpHuman->getWorldPos();
            info.mDirection = mpHuman->mQuat.getDirection();
            info.mShotGroup = 15;
            info.mShotIndex = (mUsingShlCount == 1) ? 0 : 1;
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
        }
    }
    mIsEndShift = false;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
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

MtObject* cJob04BulastOptionPre::MyDTI::newInstance() const {
    return new (16u) cJob04BulastOptionPre;
}

void cJob04BulastOptionPre::init() {
    this->cHmMagicChantCustomPreShot::init();
    if (mSkillLv > 5) {
        mpModel->setDDOMotion(MOT_BASE, 1132u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

MtObject* cJob04BulastOption::MyDTI::newInstance() const {
    return new (16u) cJob04BulastOption;
}

void cJob04BulastOption::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        cpShlShotCtrl::cShlShotReqInfo info2 = *info;
        info2.mShotIndex = 16;
        mpHuman->getShlShotCtrlPtr()->requestShotShell(info2, false);
    }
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

const MtDTI& cJob04AttackS::getDTI() const {
    return cJob04AttackS::DTI;
}

const MtDTI& cJob04AttackAirS::getDTI() const {
    return cJob04AttackAirS::DTI;
}

const MtDTI& cJob04ShortChargeShot::getDTI() const {
    return cJob04ShortChargeShot::DTI;
}

const MtDTI& cJob04CircleShiftEnd::getDTI() const {
    return cJob04CircleShiftEnd::DTI;
}

const MtDTI& cJob04PreAttackS::getDTI() const {
    return cJob04PreAttackS::DTI;
}

const MtDTI& cJob04PreAttackAirS::getDTI() const {
    return cJob04PreAttackAirS::DTI;
}

const MtDTI& cJob04NormalCircleShot::getDTI() const {
    return cJob04NormalCircleShot::DTI;
}

const MtDTI& cJob04AttackLEnd::getDTI() const {
    return cJob04AttackLEnd::DTI;
}

const MtDTI& cJob04AttackAirLEnd::getDTI() const {
    return cJob04AttackAirLEnd::DTI;
}

const MtDTI& cJob04PreClimbEnemyAttack::getDTI() const {
    return cJob04PreClimbEnemyAttack::DTI;
}

const MtDTI& cJob04Custom03Shot::getDTI() const {
    return cJob04Custom03Shot::DTI;
}

const MtDTI& cJob04Custom04Shot::getDTI() const {
    return cJob04Custom04Shot::DTI;
}

const MtDTI& cJob04Custom10Shot::getDTI() const {
    return cJob04Custom10Shot::DTI;
}

const MtDTI& cJob04CustomCircleShot::getDTI() const {
    return cJob04CustomCircleShot::DTI;
}

const MtDTI& cJob04HolyWind::getDTI() const {
    return cJob04HolyWind::DTI;
}

const MtDTI& cJob04Floating::getDTI() const {
    return cJob04Floating::DTI;
}

const MtDTI& cJob04SoulImpact::getDTI() const {
    return cJob04SoulImpact::DTI;
}

const MtDTI& cJob04ShortChargeEnd::getDTI() const {
    return cJob04ShortChargeEnd::DTI;
}

const MtDTI& cJob04CircleShiftBegin::getDTI() const {
    return cJob04CircleShiftBegin::DTI;
}

const MtDTI& cJob04CircleShift::getDTI() const {
    return cJob04CircleShift::DTI;
}

const MtDTI& cJob04BulastOptionPre::getDTI() const {
    return cJob04BulastOptionPre::DTI;
}

const MtDTI& cJob04BulastOption::getDTI() const {
    return cJob04BulastOption::DTI;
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

