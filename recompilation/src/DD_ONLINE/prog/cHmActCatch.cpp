// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cHmActCatch.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cAction.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cHumanAction.h"
#include "cJumpParamCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "cpOmComponent.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpSlave.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCollision.h"
#include "sSetManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cHmActBringOMCancel::getDTI() const {
    return cHmActBringOMCancel::DTI;
}

void cHmActBringOMCancel::init() {
    mIsConstClear = false;
    this->cHumanActCatchBase::init();
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHmActBringOMCancel::move() {
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt == nullptr) {
        return;
    }
    if (pTgt->isOmModel()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
            if (mpModel->getCatchCtrlPtr() != nullptr && !mIsConstClear) {
                mpModel->getCatchCtrlPtr()->throwOm();
                mpModel->getCatchCtrlPtr()->forceCancel();
                if (pTgt->isMaster()) {
                    cpActionManager* pc_act = pTgt->getActMgrPtr();
                    if (pc_act != nullptr) {
                        pc_act->setAction(5, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
                    }
                }
                mIsConstClear = true;
            }
        }
    }
    cHmActCatchCancel::move();
}

void cHmActBringOMCancel::final() {
    this->cHumanActCatchBase::final();
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt == nullptr) {
        return;
    }
    if (pTgt->mIsOmModel) {
        if (!mIsConstClear) {
            if (mpModel->getCatchCtrlPtr() != nullptr) {
                mpModel->getCatchCtrlPtr()->throwOm();
                mIsConstClear = true;
            }
        }
    }
    if (mpHuman->isMaster()) {
        mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    }
    mpModel->getCatchCtrlPtr()->forceCancel();
}

MtObject* cHmActBringOMCancel::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMCancel;
}

const MtDTI& cHmActBringOMFall::getDTI() const {
    return cHmActBringOMFall::DTI;
}

void cHmActBringOMFall::init() {
    this->cHumanActCatchBase::init();
    mJumpParamCtrl.initializeG(mpHuman, 0u, 2u);
    mpModel->setDDOMotion(MOT_BASE, 558u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHmActBringOMFall::move() {
    mpModel->mObjStatus = 2;
    this->cHumanActCatchBase::move();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cHmActBringOMFall::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActBringOMFall::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMFall;
}

const MtDTI& cHmActBringOMJump::getDTI() const {
    return cHmActBringOMJump::DTI;
}

void cHmActBringOMJump::init() {
    this->cHumanActCatchBase::init();
    if (mpParam->getFParam0() == 0.0f) {
        mBeginMotNo = 549;
        mLoopMotNo = 550;
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mLandAction = 96;
        }
    } else {
        mBeginMotNo = 552;
        mLoopMotNo = 553;
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mLandAction = 95;
        }
    }
}

void cHmActBringOMJump::move() {
    cHumanActCatchBase::move();
    switch (mRno0) {
    case 0:
        mRno0++;
        mpModel->setDDOMotion(mBeginMotNo, false, 0, 8.0f, 0.0f, 1.0f);
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            mpModel->mObjStatus |= 2;
            mpHuman->setDDOMotion(mLoopMotNo, false, 0, 8.0f, 0.0f, 1.0f);
            if (mpParam->getFParam0() == 0.0f) {
                mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_CMN, nHuman::JPRM_BRING_OM_JUMP);
            } else {
                mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_CMN, nHuman::JPRM_BRING_OM_JUMP, false);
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

void cHmActBringOMJump::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActBringOMJump::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMJump;
}

const MtDTI& cHmActBringOMJumpLand::getDTI() const {
    return cHmActBringOMJumpLand::DTI;
}

void cHmActBringOMJumpLand::init() {
    this->cHumanActCatchBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration = MtVector3::Zero;
}

void cHmActBringOMJumpLand::move() {
    // Approximate from the ELF
    this->cHumanActCatchBase::move();
    mpModel->mObjStatus = 1025;
    if (this->cAction::mRno0 != 1) {
        if (this->cAction::mRno0 != 0) {
            if (mpHuman->isMaster()) {
                uDDOModel* pTgt = mpHuman->getTarget();
                if (pTgt != nullptr) {
                    if (pTgt->mIsOmModel) {
                        if (pTgt->mComponentMgr.getRootComponent() != nullptr) {
                            cpOmBreak* pc_break = static_cast<cpOmBreak*>(pTgt->mComponentMgr.getRootComponent()->find(cpOmBreak::DTI, true, true));
                            if (pc_break != nullptr) {
                                if (pc_break->mbBroken) {
                                    mpHuman->getActionRequestPtr()->mEndAction = 92;
                                    endAction();
                                }
                            }
                        }
                    }
                } else {
                    mpHuman->getActionRequestPtr()->mEndAction = 0;
                    endActionNoSend();
                    cContextInterface::setCatchType(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, static_cast<u8>(0));
                }
            }
        } else {
            if (mpModel->getActMgrPtr() == nullptr) {
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                if (isActionMotionEnd(MOT_BASE)) {
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    endAction();
                }
                if (mpHuman->isMaster()) {
                    uDDOModel* pTgt = mpHuman->getTarget();
                    if (pTgt != nullptr) {
                        if (pTgt->mIsOmModel) {
                            if (pTgt->mComponentMgr.getRootComponent() != nullptr) {
                                cpOmBreak* pc_break = static_cast<cpOmBreak*>(pTgt->mComponentMgr.getRootComponent()->find(cpOmBreak::DTI, true, true));
                                if (pc_break != nullptr) {
                                    if (pc_break->mbBroken) {
                                        mpHuman->getActionRequestPtr()->mEndAction = 92;
                                        endAction();
                                    }
                                }
                            }
                        }
                    } else {
                        mpHuman->getActionRequestPtr()->mEndAction = 0;
                        endActionNoSend();
                        cContextInterface::setCatchType(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, static_cast<u8>(0));
                    }
                }
            } else {
                const cActParam* pPram = mpModel->getActMgrPtr()->getActParam();
                if (pPram == nullptr) {
                    if (mpActMgr->getActionNo() == 551) {
                        mpModel->setDDOMotion(MOT_BASE, 554u, false, 1u, 2.0f, 0.0f, 1.0f);
                    } else {
                        mpModel->setDDOMotion(MOT_BASE, 554u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    if (isActionMotionEnd(MOT_BASE)) {
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        endAction();
                    }
                    if (mpHuman->isMaster()) {
                        uDDOModel* pTgt = mpHuman->getTarget();
                        if (pTgt != nullptr) {
                            if (pTgt->mIsOmModel) {
                                if (pTgt->mComponentMgr.getRootComponent() != nullptr) {
                                    cpOmBreak* pc_break = static_cast<cpOmBreak*>(pTgt->mComponentMgr.getRootComponent()->find(cpOmBreak::DTI, true, true));
                                    if (pc_break != nullptr) {
                                        if (pc_break->mbBroken) {
                                            mpHuman->getActionRequestPtr()->mEndAction = 92;
                                            endAction();
                                        }
                                    }
                                }
                            }
                        } else {
                            mpHuman->getActionRequestPtr()->mEndAction = 0;
                            endActionNoSend();
                            cContextInterface::setCatchType(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, static_cast<u8>(0));
                        }
                    }
                } else {
                    u32 t0 = pPram->getParam0();
                    if (mpActMgr->getActionNo() == 551) {
                        mpModel->setDDOMotion(MOT_BASE, t0, false, 1u, 2.0f, 0.0f, 1.0f);
                    } else {
                        mpModel->setDDOMotion(MOT_BASE, t0, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    if (isActionMotionEnd(MOT_BASE)) {
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        endAction();
                    }
                    if (mpHuman->isMaster()) {
                        uDDOModel* pTgt = mpHuman->getTarget();
                        if (pTgt != nullptr) {
                            if (pTgt->mIsOmModel) {
                                if (pTgt->mComponentMgr.getRootComponent() != nullptr) {
                                    cpOmBreak* pc_break = static_cast<cpOmBreak*>(pTgt->mComponentMgr.getRootComponent()->find(cpOmBreak::DTI, true, true));
                                    if (pc_break != nullptr) {
                                        if (pc_break->mbBroken) {
                                            mpHuman->getActionRequestPtr()->mEndAction = 92;
                                            endAction();
                                        }
                                    }
                                }
                            }
                        } else {
                            mpHuman->getActionRequestPtr()->mEndAction = 0;
                            endActionNoSend();
                            cContextInterface::setCatchType(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, static_cast<u8>(0));
                        }
                    }
                }
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            endAction();
        }
        if (mpHuman->isMaster()) {
            uDDOModel* pTgt = mpHuman->getTarget();
            if (pTgt != nullptr) {
                if (pTgt->mIsOmModel) {
                    if (pTgt->mComponentMgr.getRootComponent() != nullptr) {
                        cpOmBreak* pc_break = static_cast<cpOmBreak*>(pTgt->mComponentMgr.getRootComponent()->find(cpOmBreak::DTI, true, true));
                        if (pc_break != nullptr) {
                            if (pc_break->mbBroken) {
                                mpHuman->getActionRequestPtr()->mEndAction = 92;
                                endAction();
                            }
                        }
                    }
                }
            } else {
                mpHuman->getActionRequestPtr()->mEndAction = 0;
                endActionNoSend();
                cContextInterface::setCatchType(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, static_cast<u8>(0));
            }
        }
    }
}

void cHmActBringOMJumpLand::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActBringOMJumpLand::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMJumpLand;
}

const MtDTI& cHmActBringOMLoop::getDTI() const {
    return cHmActBringOMLoop::DTI;
}

void cHmActBringOMLoop::init() {
    this->cHumanActCatchBase::init();
    if (mpParam != nullptr) {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
    if (mpModel->getCatchCtrlPtr() != nullptr) {
        uBaseModel* t0 = sSetManager::getInstance()->getLayoutUnit(mpModel->getCatchCtrlPtr()->mCatchInfo.getCatchUid());
        if (t0 != nullptr) {
            if (t0->isEnable()) {
                if (static_cast<uDDOModel*>(t0)->isOmModel()) {
                    static_cast<uOmModel*>(t0)->setActiveScrSbc(false);
                    uDDOModel* pTgt = static_cast<uDDOModel*>(t0);
                    pTgt->getCatchCtrlPtr()->setConstrain();
                    if (mpHuman->uDDOModel::mIsPlayer) {
                        uOmModel* pOm = static_cast<uOmModel*>(t0);
                        pOm->mpuAtkPL = static_cast<uPlayer*>(mpHuman);
                    }
                    cpActionManager* pc_act = pTgt->getActMgrPtr();
                    if (pc_act != nullptr) {
                        if (pc_act->getActionNo() != 2) {
                            pc_act->setAction(2u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                        }
                    }
                }
            }
        }
    }
    if (!mpHuman->isMaster()) {
        if (mpHuman->mGuardComponent.mpSlave != nullptr) {
            f32 setSpeed = mpHuman->getComAdjustParam(49u);
            mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * setSpeed;
            mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * setSpeed;
        }
    }
    setFallAction(97u);
}

__attribute__((weak)) void cHmActBringOMLoop::move() {
    DDON_STUB("cHmActBringOMLoop::move")
    /* stub */
}

void cHmActBringOMLoop::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActBringOMLoop::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMLoop;
}

const MtDTI& cHmActBringOMRelease::getDTI() const {
    return cHmActBringOMRelease::DTI;
}

__attribute__((weak)) void cHmActBringOMRelease::init() {
    DDON_STUB("cHmActBringOMRelease::init")
    /* stub */
}

void cHmActBringOMRelease::move() {
    mpModel->mObjStatus = 1;
    this->cHumanActCatchBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr) {
            if (pTgt->isMaster()) {
                if (pTgt->mGuardComponent.mpCatchCtrl != nullptr) {
                    if (pTgt->mIsOmModel) {
                        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
                            if (!mIsConstClear) {
                                pTgt->getCatchCtrlPtr()->putOm();
                                mpModel->getCatchCtrlPtr()->forceCancel();
                                mIsConstClear = true;
                            }
                        }
                    }
                }
            }
        }
    } else {
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr) {
            if (pTgt->isMaster()) {
                if (pTgt->mGuardComponent.mpCatchCtrl != nullptr) {
                    if (pTgt->mIsOmModel) {
                        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
                            if (!mIsConstClear) {
                                pTgt->getCatchCtrlPtr()->putOm();
                                mpModel->getCatchCtrlPtr()->forceCancel();
                                mIsConstClear = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

void cHmActBringOMRelease::final() {
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt != nullptr) {
        if (pTgt->mIsOmModel) {
            if (pTgt->isMaster()) {
                if (mpModel->mGuardComponent.mpCatchCtrl != nullptr) {
                    if (pTgt->getCatchCtrlPtr() != nullptr) {
                        if (!mIsConstClear) {
                            pTgt->getCatchCtrlPtr()->throwOm();
                            mpModel->getCatchCtrlPtr()->forceCancel();
                            cpActionManager* pc_act = pTgt->getActMgrPtr();
                            if (pc_act != nullptr) {
                                pc_act->setAction(5u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                            }
                            if (mpHuman->isMaster()) {
                                mpModel->getCatchCtrlPtr()->forceCancel();
                                mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                            }
                            this->cHumanActCatchBase::final();
                        } else {
                            if (mpHuman->isMaster()) {
                                mpModel->getCatchCtrlPtr()->forceCancel();
                                mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                            }
                            this->cHumanActCatchBase::final();
                        }
                    } else {
                        if (mpHuman->isMaster()) {
                            mpModel->getCatchCtrlPtr()->forceCancel();
                            mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                        }
                        this->cHumanActCatchBase::final();
                    }
                } else {
                    if (mpHuman->isMaster()) {
                        mpModel->getCatchCtrlPtr()->forceCancel();
                        mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                    }
                    this->cHumanActCatchBase::final();
                }
            } else {
                if (mpHuman->isMaster()) {
                    mpModel->getCatchCtrlPtr()->forceCancel();
                    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                }
                this->cHumanActCatchBase::final();
            }
        } else {
            if (mpHuman->isMaster()) {
                mpModel->getCatchCtrlPtr()->forceCancel();
                mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
            }
            this->cHumanActCatchBase::final();
        }
    } else {
        if (mpHuman->isMaster()) {
            mpModel->getCatchCtrlPtr()->forceCancel();
            mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
        }
        this->cHumanActCatchBase::final();
    }
}

__attribute__((weak)) void cHmActBringOMRelease::cheakPutSpace() {
    DDON_STUB("cHmActBringOMRelease::cheakPutSpace")
    /* stub */
}

MtObject* cHmActBringOMRelease::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMRelease;
}

const MtDTI& cHmActBringOMReleaseAir::getDTI() const {
    return cHmActBringOMReleaseAir::DTI;
}

void cHmActBringOMReleaseAir::init() {
    mIsConstClear = false;
    this->cHumanActCatchBase::init();
}

void cHmActBringOMReleaseAir::move() {
    mpModel->mObjStatus = 2;
    this->cHumanActBase::move();
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt == nullptr) {
        return;
    }
    if (!pTgt->mIsOmModel) {
        return;
    }
    if (!nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
        return;
    }
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    if (mIsConstClear) {
        return;
    }
    mpModel->getCatchCtrlPtr()->throwOm();
    mpModel->getCatchCtrlPtr()->forceCancel();
    if (pTgt->isMaster()) {
        cpActionManager* pc_act = pTgt->getActMgrPtr();
        if (pc_act != nullptr) {
            pc_act->setAction(5u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        }
        mIsConstClear = true;
    } else {
        mIsConstClear = true;
    }
}

void cHmActBringOMReleaseAir::final() {
    this->cHumanActCatchBase::final();
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt == nullptr) {
        return;
    }
    if (pTgt->mIsOmModel) {
        if (!mIsConstClear) {
            if (mpModel->getCatchCtrlPtr() != nullptr) {
                mpModel->getCatchCtrlPtr()->throwOm();
                mIsConstClear = true;
            }
        }
    }
    if (mpHuman->isMaster()) {
        mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    }
    mpModel->getCatchCtrlPtr()->forceCancel();
}

MtObject* cHmActBringOMReleaseAir::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMReleaseAir;
}

const MtDTI& cHmActBringOMSuccess::getDTI() const {
    return cHmActBringOMSuccess::DTI;
}

void cHmActBringOMSuccess::init() {
    this->cHmActCatchSuccess::init();
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    uBaseModel* t0 = sSetManager::getInstance()->getLayoutUnit(mpModel->getCatchCtrlPtr()->mCatchInfo.getCatchUid());
    if (t0 == nullptr) {
        return;
    }
    if (t0->isEnable()) {
        if (static_cast<uDDOModel*>(t0)->isOmModel()) {
            if (mpHuman->getTarget() == nullptr) {
                mpHuman->setTarget(static_cast<uDDOModel*>(t0));
            }
            if (mpModel->isMaster()) {
                mpHuman->setDrawingSword(false);
            }
            static_cast<uOmModel*>(t0)->setActiveScrSbc(false);
            uDDOModel* pTgt = static_cast<uDDOModel*>(t0);
            pTgt->getCatchCtrlPtr()->setConstrain();
            if (mpHuman->uDDOModel::mIsPlayer) {
                uOmModel* pOm = static_cast<uOmModel*>(t0);
                pOm->mpuAtkPL = static_cast<uPlayer*>(mpHuman);
            }
            cpActionManager* pc_act = pTgt->getActMgrPtr();
            if (pc_act != nullptr) {
                pc_act->setAction(2u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
            } else {
                pTgt->isMaster();
            }
        }
    }
}

void cHmActBringOMSuccess::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActBringOMSuccess::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActBringOMSuccess::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMSuccess;
}

const MtDTI& cHmActBringOMThrow::getDTI() const {
    return cHmActBringOMThrow::DTI;
}

__attribute__((weak)) void cHmActBringOMThrow::init() {
    DDON_STUB("cHmActBringOMThrow::init")
    /* stub */
}

void cHmActBringOMThrow::move() {
    mpModel->mObjStatus = 1;
    this->cHumanActCatchBase::move();
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt == nullptr) {
        return;
    }
    if (!pTgt->isMaster()) {
        return;
    }
    if (!pTgt->mIsOmModel) {
        return;
    }
    if (pTgt->mGuardComponent.mpCatchCtrl == nullptr) {
        return;
    }
    if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
        if (!mIsConstClear) {
            pTgt->getCatchCtrlPtr()->throwOm();
            mpModel->getCatchCtrlPtr()->forceCancel();
            mIsConstClear = true;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActBringOMThrow::final() {
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt != nullptr) {
        if (pTgt->mIsOmModel) {
            if (pTgt->isMaster()) {
                if (mpModel->mGuardComponent.mpCatchCtrl != nullptr) {
                    if (pTgt->getCatchCtrlPtr() != nullptr) {
                        if (!mIsConstClear) {
                            pTgt->getCatchCtrlPtr()->throwOm();
                            mpModel->getCatchCtrlPtr()->forceCancel();
                            cpActionManager* pc_act = pTgt->getActMgrPtr();
                            if (pc_act != nullptr) {
                                pc_act->setAction(5u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                            }
                            if (mpHuman->isMaster()) {
                                mpModel->getCatchCtrlPtr()->forceCancel();
                                mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                            }
                            this->cHumanActCatchBase::final();
                        } else {
                            if (mpHuman->isMaster()) {
                                mpModel->getCatchCtrlPtr()->forceCancel();
                                mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                            }
                            this->cHumanActCatchBase::final();
                        }
                    } else {
                        if (mpHuman->isMaster()) {
                            mpModel->getCatchCtrlPtr()->forceCancel();
                            mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                        }
                        this->cHumanActCatchBase::final();
                    }
                } else {
                    if (mpHuman->isMaster()) {
                        mpModel->getCatchCtrlPtr()->forceCancel();
                        mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                    }
                    this->cHumanActCatchBase::final();
                }
            } else {
                if (mpHuman->isMaster()) {
                    mpModel->getCatchCtrlPtr()->forceCancel();
                    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
                }
                this->cHumanActCatchBase::final();
            }
        } else {
            if (mpHuman->isMaster()) {
                mpModel->getCatchCtrlPtr()->forceCancel();
                mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
            }
            this->cHumanActCatchBase::final();
        }
    } else {
        if (mpHuman->isMaster()) {
            mpModel->getCatchCtrlPtr()->forceCancel();
            mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
        }
        this->cHumanActCatchBase::final();
    }
}

MtObject* cHmActBringOMThrow::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMThrow;
}

const MtDTI& cHmActBringOMThrowAir::getDTI() const {
    return cHmActBringOMThrowAir::DTI;
}

__attribute__((weak)) void cHmActBringOMThrowAir::init() {
    DDON_STUB("cHmActBringOMThrowAir::init")
    /* stub */
}

void cHmActBringOMThrowAir::move() {
    mpModel->mObjStatus = 2;
    this->cHumanActCatchBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr) {
            if (pTgt->isMaster()) {
                if (pTgt->mIsOmModel) {
                    if (pTgt->mGuardComponent.mpCatchCtrl != nullptr) {
                        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
                            if (!mIsConstClear) {
                                pTgt->getCatchCtrlPtr()->throwOm();
                                mpModel->getCatchCtrlPtr()->forceCancel();
                                mIsConstClear = true;
                            }
                        }
                    }
                }
            }
        }
    } else {
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr) {
            if (pTgt->isMaster()) {
                if (pTgt->mIsOmModel) {
                    if (pTgt->mGuardComponent.mpCatchCtrl != nullptr) {
                        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
                            if (!mIsConstClear) {
                                pTgt->getCatchCtrlPtr()->throwOm();
                                mpModel->getCatchCtrlPtr()->forceCancel();
                                mIsConstClear = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

void cHmActBringOMThrowAir::final() {
    if (mpHuman->isMaster()) {
        mpModel->getCatchCtrlPtr()->forceCancel();
        mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    }
    this->cHumanActCatchBase::final();
}

MtObject* cHmActBringOMThrowAir::MyDTI::newInstance() const {
    return new (16u) cHmActBringOMThrowAir;
}

const MtDTI& cHmActCatchAttack::getDTI() const {
    return cHmActCatchAttack::DTI;
}

void cHmActCatchAttack::init() {
    this->cHumanActCatchBase::init();
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHmActCatchAttack::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCatchAttack::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActCatchAttack::MyDTI::newInstance() const {
    return new (16u) cHmActCatchAttack;
}

const MtDTI& cHmActCatchCancel::getDTI() const {
    return cHmActCatchCancel::DTI;
}

void cHmActCatchCancel::init() {
    this->cHumanActCatchBase::init();
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHmActCatchCancel::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCatchCancel::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActCatchCancel::MyDTI::newInstance() const {
    return new (16u) cHmActCatchCancel;
}

const MtDTI& cHmActCatchFailed::getDTI() const {
    return cHmActCatchFailed::DTI;
}

void cHmActCatchFailed::preInit() {
}

void cHmActCatchFailed::init() {
    this->cHumanActCatchBase::init();
    if (mpParam->mParam0 != 0) {
        mpModel->setDDOMotion(MOT_BASE, 528u, true, 0u, -1.0f, 15.0f, 1.0f);
        mpHuman->getActionRequestPtr()->mEndAction = 25;
        mJumpParamCtrl.initializeG(mpHuman, 0u, 21u);
    } else {
        mpModel->setDDOMotion(MOT_BASE, 512u, true, 0u, -1.0f, 15.0f, 1.0f);
    }
}

void cHmActCatchFailed::move() {
    if (mpParam->mParam0 != 0) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        mpHuman->mIsLandActJudge = true;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
        if (mpHuman->checkSetErosionTouch()) {
            mpHuman->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_EROSION;
            mpHuman->mIsDispErosionIcon = true;
        }
    }
    this->cHumanActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCatchFailed::final() {
    mpHuman->mIsDispErosionIcon = false;
    if (sArea::getInstance() != nullptr) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
            if (mpHuman->mTouchType == nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
                mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
            }
        }
    }
    if (mpModel->getTarget() != nullptr) {
        if (mpModel->isMaster()) {
            if (mpModel->mGuardComponent.mpActionRequest != nullptr) {
                if ((mpModel->getActMgrPtr()->getRequestActionNo() - 103u) > 1u) {
                    if (mpModel->getActMgrPtr()->getRequestActionNo() != 216) {
                        if (mpModel->getActMgrPtr()->getRequestActionNo() != 395) {
                            mpModel->setTarget(static_cast<uDDOModel*>(nullptr));
                        }
                    }
                }
            }
        }
    }
    this->cHumanActCatchBase::final();
}

MtObject* cHmActCatchFailed::MyDTI::newInstance() const {
    return new (16u) cHmActCatchFailed;
}

const MtDTI& cHmActCatchLoop::getDTI() const {
    return cHmActCatchLoop::DTI;
}

void cHmActCatchLoop::init() {
    this->cHumanActCatchBase::init();
    if (mpParam != nullptr) {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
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
        } else {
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
        }
    } else {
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
    }
}

void cHmActCatchLoop::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCatchBase::move();
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getContextPlayerInfo() == nullptr) {
        return;
    }
    if (0.0f >= mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri) {
        endAction();
    }
}

void cHmActCatchLoop::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActCatchLoop::MyDTI::newInstance() const {
    return new (16u) cHmActCatchLoop;
}

const MtDTI& cHmActCatchRelease::getDTI() const {
    return cHmActCatchRelease::DTI;
}

void cHmActCatchRelease::init() {
    this->cHumanActCatchBase::init();
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHmActCatchRelease::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCatchRelease::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActCatchRelease::MyDTI::newInstance() const {
    return new (16u) cHmActCatchRelease;
}

const MtDTI& cHmActCatchStart::getDTI() const {
    return cHmActCatchStart::DTI;
}

void cHmActCatchStart::init() {
    this->cHumanActCatchBase::init();
    if (mpParam->mParam0 != 0) {
        mpModel->setDDOMotion(MOT_BASE, 528u, true, 0u, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initializeG(mpHuman, 0u, 21u);
        mpHuman->mIsAirCatchUse = false;
    } else {
        mpModel->setDDOMotion(MOT_BASE, 512u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (mpParam->mParam3 == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(static_cast<unsigned int>(static_cast<long>(mpParam->mParam5)));
}

void cHmActCatchStart::move() {
    if (mpParam->mParam0 != 0) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    this->cHumanActCatchBase::move();
    if ((mpModel->mObjStatus & 2ul) == 0) {
        return;
    }
    mpHuman->mIsLandActJudge = true;
}

__attribute__((weak)) void cHmActCatchStart::moveAfter() {
    DDON_STUB("cHmActCatchStart::moveAfter")
    /* stub */
}

void cHmActCatchStart::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActCatchStart::MyDTI::newInstance() const {
    return new (16u) cHmActCatchStart;
}

const MtDTI& cHmActCatchSuccess::getDTI() const {
    return cHmActCatchSuccess::DTI;
}

void cHmActCatchSuccess::init() {
    // Approximate from the ELF
    this->cHumanActCatchBase::init();
    if (mpParam == nullptr) {
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt == nullptr) {
            uHuman* t0 = mpHuman;
            if (t0->isMaster()) {
                if (t0->uDDOModel::mIsPlayer) {
                    if (mpHuman->mpContextPlayerInfo != nullptr) {
                        switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                            case 0:
                            {
                                nDDOUtility::requestOnTutorialFlg(3);
                                break;
                            }
                            case 2:
                            {
                                nDDOUtility::requestOnTutorialFlg(15);
                                break;
                            }
                            case 3:
                            {
                                nDDOUtility::requestOnTutorialFlg(17);
                                break;
                            }
                            case 4:
                            {
                                nDDOUtility::requestOnTutorialFlg(23);
                                break;
                            }
                            case 5:
                            {
                                nDDOUtility::requestOnTutorialFlg(27);
                                break;
                            }
                            case 6:
                            {
                                nDDOUtility::requestOnTutorialFlg(31);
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
            if (!pTgt->isEnable()) {
                uHuman* t0 = mpHuman;
                if (t0->isMaster()) {
                    if (t0->uDDOModel::mIsPlayer) {
                        if (mpHuman->mpContextPlayerInfo != nullptr) {
                            switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                case 0:
                                {
                                    nDDOUtility::requestOnTutorialFlg(3);
                                    break;
                                }
                                case 2:
                                {
                                    nDDOUtility::requestOnTutorialFlg(15);
                                    break;
                                }
                                case 3:
                                {
                                    nDDOUtility::requestOnTutorialFlg(17);
                                    break;
                                }
                                case 4:
                                {
                                    nDDOUtility::requestOnTutorialFlg(23);
                                    break;
                                }
                                case 5:
                                {
                                    nDDOUtility::requestOnTutorialFlg(27);
                                    break;
                                }
                                case 6:
                                {
                                    nDDOUtility::requestOnTutorialFlg(31);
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
                f32 angle = nDDOMath::getTargetRadianY(pTgt->getWorldPos(), mpModel->getWorldPos());
                mpModel->mpRotateCtrl->setFinalAngleY(angle, 3.141593f);
                uHuman* t0 = mpHuman;
                if (t0->isMaster()) {
                    if (t0->uDDOModel::mIsPlayer) {
                        if (mpHuman->mpContextPlayerInfo != nullptr) {
                            switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                case 0:
                                {
                                    nDDOUtility::requestOnTutorialFlg(3);
                                    break;
                                }
                                case 2:
                                {
                                    nDDOUtility::requestOnTutorialFlg(15);
                                    break;
                                }
                                case 3:
                                {
                                    nDDOUtility::requestOnTutorialFlg(17);
                                    break;
                                }
                                case 4:
                                {
                                    nDDOUtility::requestOnTutorialFlg(23);
                                    break;
                                }
                                case 5:
                                {
                                    nDDOUtility::requestOnTutorialFlg(27);
                                    break;
                                }
                                case 6:
                                {
                                    nDDOUtility::requestOnTutorialFlg(31);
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
            }
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() == 0xFFFFFFFFu) {
            uDDOModel* pTgt = mpModel->getTarget();
            if (pTgt == nullptr) {
                uHuman* t0 = mpHuman;
                if (t0->isMaster()) {
                    if (t0->uDDOModel::mIsPlayer) {
                        if (mpHuman->mpContextPlayerInfo != nullptr) {
                            switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                case 0:
                                {
                                    nDDOUtility::requestOnTutorialFlg(3);
                                    break;
                                }
                                case 2:
                                {
                                    nDDOUtility::requestOnTutorialFlg(15);
                                    break;
                                }
                                case 3:
                                {
                                    nDDOUtility::requestOnTutorialFlg(17);
                                    break;
                                }
                                case 4:
                                {
                                    nDDOUtility::requestOnTutorialFlg(23);
                                    break;
                                }
                                case 5:
                                {
                                    nDDOUtility::requestOnTutorialFlg(27);
                                    break;
                                }
                                case 6:
                                {
                                    nDDOUtility::requestOnTutorialFlg(31);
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
                if (!pTgt->isEnable()) {
                    uHuman* t0 = mpHuman;
                    if (t0->isMaster()) {
                        if (t0->uDDOModel::mIsPlayer) {
                            if (mpHuman->mpContextPlayerInfo != nullptr) {
                                switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                    case 0:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(3);
                                        break;
                                    }
                                    case 2:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(15);
                                        break;
                                    }
                                    case 3:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(17);
                                        break;
                                    }
                                    case 4:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(23);
                                        break;
                                    }
                                    case 5:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(27);
                                        break;
                                    }
                                    case 6:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(31);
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
                    f32 angle = nDDOMath::getTargetRadianY(pTgt->getWorldPos(), mpModel->getWorldPos());
                    mpModel->mpRotateCtrl->setFinalAngleY(angle, 3.141593f);
                    uHuman* t0 = mpHuman;
                    if (t0->isMaster()) {
                        if (t0->uDDOModel::mIsPlayer) {
                            if (mpHuman->mpContextPlayerInfo != nullptr) {
                                switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                    case 0:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(3);
                                        break;
                                    }
                                    case 2:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(15);
                                        break;
                                    }
                                    case 3:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(17);
                                        break;
                                    }
                                    case 4:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(23);
                                        break;
                                    }
                                    case 5:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(27);
                                        break;
                                    }
                                    case 6:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(31);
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
                }
            }
        } else {
            setEndAction(mpParam->getNextAction());
            uDDOModel* pTgt = mpModel->getTarget();
            if (pTgt == nullptr) {
                uHuman* t0 = mpHuman;
                if (t0->isMaster()) {
                    if (t0->uDDOModel::mIsPlayer) {
                        if (mpHuman->mpContextPlayerInfo != nullptr) {
                            switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                case 0:
                                {
                                    nDDOUtility::requestOnTutorialFlg(3);
                                    break;
                                }
                                case 2:
                                {
                                    nDDOUtility::requestOnTutorialFlg(15);
                                    break;
                                }
                                case 3:
                                {
                                    nDDOUtility::requestOnTutorialFlg(17);
                                    break;
                                }
                                case 4:
                                {
                                    nDDOUtility::requestOnTutorialFlg(23);
                                    break;
                                }
                                case 5:
                                {
                                    nDDOUtility::requestOnTutorialFlg(27);
                                    break;
                                }
                                case 6:
                                {
                                    nDDOUtility::requestOnTutorialFlg(31);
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
                if (!pTgt->isEnable()) {
                    uHuman* t0 = mpHuman;
                    if (t0->isMaster()) {
                        if (t0->uDDOModel::mIsPlayer) {
                            if (mpHuman->mpContextPlayerInfo != nullptr) {
                                switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                    case 0:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(3);
                                        break;
                                    }
                                    case 2:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(15);
                                        break;
                                    }
                                    case 3:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(17);
                                        break;
                                    }
                                    case 4:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(23);
                                        break;
                                    }
                                    case 5:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(27);
                                        break;
                                    }
                                    case 6:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(31);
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
                    f32 angle = nDDOMath::getTargetRadianY(pTgt->getWorldPos(), mpModel->getWorldPos());
                    mpModel->mpRotateCtrl->setFinalAngleY(angle, 3.141593f);
                    uHuman* t0 = mpHuman;
                    if (t0->isMaster()) {
                        if (t0->uDDOModel::mIsPlayer) {
                            if (mpHuman->mpContextPlayerInfo != nullptr) {
                                switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                    case 0:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(3);
                                        break;
                                    }
                                    case 2:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(15);
                                        break;
                                    }
                                    case 3:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(17);
                                        break;
                                    }
                                    case 4:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(23);
                                        break;
                                    }
                                    case 5:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(27);
                                        break;
                                    }
                                    case 6:
                                    {
                                        nDDOUtility::requestOnTutorialFlg(31);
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
                }
            }
        }
    }
}

void cHmActCatchSuccess::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCatchSuccess::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActCatchSuccess::MyDTI::newInstance() const {
    return new (16u) cHmActCatchSuccess;
}

const MtDTI& cHmActCatchWait::getDTI() const {
    return cHmActCatchWait::DTI;
}

void cHmActCatchWait::init() {
    this->cHumanActCatchBase::init();
    if (mpParam->mParam0 != 0) {
        mpModel->setDDOMotion(MOT_BASE, 528u, true, 0u, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initializeG(mpHuman, 0u, 21u);
    } else {
        mpModel->setDDOMotion(MOT_BASE, 512u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpModel->mMotion[0].mFrame = 14.0f;
        mpModel->mMotion[0].mPrevFrame = 14.0f;
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpModel) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpModel) + 4624)) | 16;
    }
    if (mpParam->getNextAction() != 0xFFFFFFFFu) {
        setEndAction(mpParam->getNextAction());
    }
    mSyncTimer = 60.0f;
}

void cHmActCatchWait::move() {
    if (mpParam->mParam0 != 0) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    this->cHumanActCatchBase::move();
    mSyncTimer = mSyncTimer - mpModel->mDeltaTime;
    if (0.0f >= mSyncTimer) {
        mSyncTimer = 0.0f;
        if (mpModel->isMaster()) {
            endAction();
        }
    }
}

void cHmActCatchWait::final() {
    this->cHumanActCatchBase::final();
}

MtObject* cHmActCatchWait::MyDTI::newInstance() const {
    return new (16u) cHmActCatchWait;
}

const MtDTI& cHmActCaughtBeardownCancel::getDTI() const {
    return cHmActCaughtBeardownCancel::DTI;
}

MtObject* cHmActCaughtBeardownCancel::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBeardownCancel;
}

const MtDTI& cHmActCaughtBeardownEscape::getDTI() const {
    return cHmActCaughtBeardownEscape::DTI;
}

MtObject* cHmActCaughtBeardownEscape::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBeardownEscape;
}

const MtDTI& cHmActCaughtBeardownFailed::getDTI() const {
    return cHmActCaughtBeardownFailed::DTI;
}

MtObject* cHmActCaughtBeardownFailed::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBeardownFailed;
}

const MtDTI& cHmActCaughtBeardownLoop::getDTI() const {
    return cHmActCaughtBeardownLoop::DTI;
}

__attribute__((weak)) void cHmActCaughtBeardownLoop::init() {
    DDON_STUB("cHmActCaughtBeardownLoop::init")
    /* stub */
}

void cHmActCaughtBeardownLoop::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCaughtBase::move();
    if (mpModel->mGuardComponent.mpOcdCtrl == nullptr) {
        return;
    }
    bool t0 = mpModel->isAbnormalConditionActive(4099u);
    bool t1 = mpModel->isAbnormalConditionActive(4100u);
    if (mIsConscious) {
        if (t0 || t1) {
            mIsConscious = false;
            mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 0u, 10.0f, 0.0f, 1.0f);
        }
    } else {
        if (!(t0 || t1)) {
            mIsConscious = true;
            mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo1(), false, 0u, 10.0f, 0.0f, 1.0f);
        }
    }
}

MtObject* cHmActCaughtBeardownLoop::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBeardownLoop;
}

const MtDTI& cHmActCaughtBeardownStart::getDTI() const {
    return cHmActCaughtBeardownStart::DTI;
}

MtObject* cHmActCaughtBeardownStart::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBeardownStart;
}

const MtDTI& cHmActCaughtBeardownSuccess::getDTI() const {
    return cHmActCaughtBeardownSuccess::DTI;
}

MtObject* cHmActCaughtBeardownSuccess::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBeardownSuccess;
}

const MtDTI& cHmActCaughtBindCancel::getDTI() const {
    return cHmActCaughtBindCancel::DTI;
}

MtObject* cHmActCaughtBindCancel::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBindCancel;
}

const MtDTI& cHmActCaughtBindEscape::getDTI() const {
    return cHmActCaughtBindEscape::DTI;
}

MtObject* cHmActCaughtBindEscape::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBindEscape;
}

const MtDTI& cHmActCaughtBindFailed::getDTI() const {
    return cHmActCaughtBindFailed::DTI;
}

MtObject* cHmActCaughtBindFailed::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBindFailed;
}

const MtDTI& cHmActCaughtBindLoop::getDTI() const {
    return cHmActCaughtBindLoop::DTI;
}

MtObject* cHmActCaughtBindLoop::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBindLoop;
}

const MtDTI& cHmActCaughtBindStart::getDTI() const {
    return cHmActCaughtBindStart::DTI;
}

MtObject* cHmActCaughtBindStart::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBindStart;
}

const MtDTI& cHmActCaughtBindSuccess::getDTI() const {
    return cHmActCaughtBindSuccess::DTI;
}

void cHmActCaughtBindSuccess::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCaughtBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (this->cAction::mRno != 0) {
        return;
    }
    if ((mpModel->mObjStatus & 2ul) != 0) {
        if (mpModel->isMaster()) {
            setEndAction(139u);
            endAction();
        }
    }
    this->cAction::mRno = this->cAction::mRno + 1u;
}

MtObject* cHmActCaughtBindSuccess::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtBindSuccess;
}

const MtDTI& cHmActCaughtCancel::getDTI() const {
    return cHmActCaughtCancel::DTI;
}

void cHmActCaughtCancel::init() {
    this->cHumanActCaughtBase::init();
    if (mpParam != nullptr) {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    }
    setFallAction(25u);
}

void cHmActCaughtCancel::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCaughtBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCaughtCancel::final() {
    this->cHumanActCaughtBase::final();
}

MtObject* cHmActCaughtCancel::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtCancel;
}

const MtDTI& cHmActCaughtEscape::getDTI() const {
    return cHmActCaughtEscape::DTI;
}

void cHmActCaughtEscape::preInit() {
    this->cAction::preInit();
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->mReqPrio = nAction::PRIO_DMG_LOWEST;
}

void cHmActCaughtEscape::init() {
    this->cHumanActCaughtBase::init();
    if (mpParam != nullptr) {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    }
    setFallAction(25u);
}

void cHmActCaughtEscape::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCaughtBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCaughtEscape::final() {
    this->cHumanActCaughtBase::final();
}

MtObject* cHmActCaughtEscape::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtEscape;
}

const MtDTI& cHmActCaughtFailed::getDTI() const {
    return cHmActCaughtFailed::DTI;
}

void cHmActCaughtFailed::init() {
    this->cHumanActCaughtBase::init();
    if (mpParam != nullptr) {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    }
    setFallAction(25u);
}

void cHmActCaughtFailed::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCaughtBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCaughtFailed::final() {
    this->cHumanActCaughtBase::final();
}

MtObject* cHmActCaughtFailed::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtFailed;
}

const MtDTI& cHmActCaughtLoop::getDTI() const {
    return cHmActCaughtLoop::DTI;
}

void cHmActCaughtLoop::preInit() {
    this->cAction::preInit();
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_CONST, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cHmActCaughtLoop::init() {
    this->cHumanActCaughtBase::init();
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo1(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHmActCaughtLoop::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCaughtBase::move();
}

void cHmActCaughtLoop::final() {
    this->cHumanActCaughtBase::final();
}

MtObject* cHmActCaughtLoop::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtLoop;
}

const MtDTI& cHmActCaughtStart::getDTI() const {
    return cHmActCaughtStart::DTI;
}

void cHmActCaughtStart::init() {
    this->cHumanActCaughtBase::init();
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHmActCaughtStart::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCaughtBase::move();
}

void cHmActCaughtStart::final() {
    this->cHumanActCaughtBase::final();
}

MtObject* cHmActCaughtStart::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtStart;
}

const MtDTI& cHmActCaughtSuccess::getDTI() const {
    return cHmActCaughtSuccess::DTI;
}

void cHmActCaughtSuccess::init() {
    this->cHumanActCaughtBase::init();
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cHmActCaughtSuccess::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActCaughtBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHmActCaughtSuccess::final() {
    this->cHumanActCaughtBase::final();
}

MtObject* cHmActCaughtSuccess::MyDTI::newInstance() const {
    return new (16u) cHmActCaughtSuccess;
}

inline cHmActCatchStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCatchStart::MyDTI cHmActCatchStart::DTI("cHmActCatchStart", &::cHumanActCatchBase::DTI, 80ul, 0u, 0u);

inline cHmActCatchWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCatchWait::MyDTI cHmActCatchWait::DTI("cHmActCatchWait", &::cHumanActCatchBase::DTI, 80ul, 0u, 0u);

inline cHmActCatchSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCatchSuccess::MyDTI cHmActCatchSuccess::DTI("cHmActCatchSuccess", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActCatchLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCatchLoop::MyDTI cHmActCatchLoop::DTI("cHmActCatchLoop", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActCatchFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCatchFailed::MyDTI cHmActCatchFailed::DTI("cHmActCatchFailed", &::cHumanActCatchBase::DTI, 80ul, 0u, 0u);

inline cHmActCatchRelease::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCatchRelease::MyDTI cHmActCatchRelease::DTI("cHmActCatchRelease", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActCatchCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCatchCancel::MyDTI cHmActCatchCancel::DTI("cHmActCatchCancel", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActCatchAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCatchAttack::MyDTI cHmActCatchAttack::DTI("cHmActCatchAttack", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActCaughtStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtStart::MyDTI cHmActCaughtStart::DTI("cHmActCaughtStart", &::cHumanActCaughtBase::DTI, 72ul, 0u, 0u);

inline cHmActCaughtSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtSuccess::MyDTI cHmActCaughtSuccess::DTI("cHmActCaughtSuccess", &::cHumanActCaughtBase::DTI, 72ul, 0u, 0u);

inline cHmActCaughtLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtLoop::MyDTI cHmActCaughtLoop::DTI("cHmActCaughtLoop", &::cHumanActCaughtBase::DTI, 72ul, 0u, 0u);

inline cHmActCaughtFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtFailed::MyDTI cHmActCaughtFailed::DTI("cHmActCaughtFailed", &::cHumanActCaughtBase::DTI, 72ul, 0u, 0u);

inline cHmActCaughtEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtEscape::MyDTI cHmActCaughtEscape::DTI("cHmActCaughtEscape", &::cHumanActCaughtBase::DTI, 72ul, 0u, 0u);

inline cHmActCaughtCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtCancel::MyDTI cHmActCaughtCancel::DTI("cHmActCaughtCancel", &::cHumanActCaughtBase::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBeardownStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBeardownStart::MyDTI cHmActCaughtBeardownStart::DTI("cHmActCaughtBeardownStart", &::cHmActCaughtStart::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBeardownSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBeardownSuccess::MyDTI cHmActCaughtBeardownSuccess::DTI("cHmActCaughtBeardownSuccess", &::cHmActCaughtSuccess::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBeardownLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBeardownLoop::MyDTI cHmActCaughtBeardownLoop::DTI("cHmActCaughtBeardownLoop", &::cHmActCaughtLoop::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBeardownFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBeardownFailed::MyDTI cHmActCaughtBeardownFailed::DTI("cHmActCaughtBeardownFailed", &::cHmActCaughtFailed::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBeardownEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBeardownEscape::MyDTI cHmActCaughtBeardownEscape::DTI("cHmActCaughtBeardownEscape", &::cHmActCaughtEscape::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBeardownCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBeardownCancel::MyDTI cHmActCaughtBeardownCancel::DTI("cHmActCaughtBeardownCancel", &::cHmActCaughtCancel::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBindStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBindStart::MyDTI cHmActCaughtBindStart::DTI("cHmActCaughtBindStart", &::cHmActCaughtStart::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBindSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBindSuccess::MyDTI cHmActCaughtBindSuccess::DTI("cHmActCaughtBindSuccess", &::cHmActCaughtSuccess::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBindLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBindLoop::MyDTI cHmActCaughtBindLoop::DTI("cHmActCaughtBindLoop", &::cHmActCaughtLoop::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBindFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBindFailed::MyDTI cHmActCaughtBindFailed::DTI("cHmActCaughtBindFailed", &::cHmActCaughtFailed::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBindEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBindEscape::MyDTI cHmActCaughtBindEscape::DTI("cHmActCaughtBindEscape", &::cHmActCaughtEscape::DTI, 72ul, 0u, 0u);

inline cHmActCaughtBindCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActCaughtBindCancel::MyDTI cHmActCaughtBindCancel::DTI("cHmActCaughtBindCancel", &::cHmActCaughtCancel::DTI, 72ul, 0u, 0u);

inline cHmActBringOMSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMSuccess::MyDTI cHmActBringOMSuccess::DTI("cHmActBringOMSuccess", &::cHmActCatchSuccess::DTI, 72ul, 0u, 0u);

inline cHmActBringOMLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMLoop::MyDTI cHmActBringOMLoop::DTI("cHmActBringOMLoop", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActBringOMJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMJump::MyDTI cHmActBringOMJump::DTI("cHmActBringOMJump", &::cHumanActCatchBase::DTI, 88ul, 0u, 0u);

inline cHmActBringOMJumpLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMJumpLand::MyDTI cHmActBringOMJumpLand::DTI("cHmActBringOMJumpLand", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActBringOMFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMFall::MyDTI cHmActBringOMFall::DTI("cHmActBringOMFall", &::cHumanActCatchBase::DTI, 80ul, 0u, 0u);

inline cHmActBringOMThrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMThrow::MyDTI cHmActBringOMThrow::DTI("cHmActBringOMThrow", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActBringOMThrowAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMThrowAir::MyDTI cHmActBringOMThrowAir::DTI("cHmActBringOMThrowAir", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActBringOMRelease::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMRelease::MyDTI cHmActBringOMRelease::DTI("cHmActBringOMRelease", &::cHmActCatchRelease::DTI, 96ul, 0u, 0u);

inline cHmActBringOMReleaseAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMReleaseAir::MyDTI cHmActBringOMReleaseAir::DTI("cHmActBringOMReleaseAir", &::cHumanActCatchBase::DTI, 72ul, 0u, 0u);

inline cHmActBringOMCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHmActBringOMCancel::MyDTI cHmActBringOMCancel::DTI("cHmActBringOMCancel", &::cHmActCatchCancel::DTI, 72ul, 0u, 0u);

