// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cJob05Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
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
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJob05.h"
#include "cpLockOn.h"
#include "cpMotionSe.h"
#include "cpRotateCtrl.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpStateManager.h"
#include "cpVibration.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sLockOnManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#include "uShlElementCover.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cJob05AttackS::MyDTI::newInstance() const {
    return new (16u) cJob05AttackS;
}

void cJob05AttackS::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    cpActionManager* pActMgr = t0->getActMgrPtr();
    if (pActMgr == nullptr) {
        return;
    }
    const cActParam* t1 = pActMgr->getActParam();
    t0->setDDOMotion(MOT_BASE, t1->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05AttackS::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05AttackS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05AttackAirS::MyDTI::newInstance() const {
    return new (16u) cJob05AttackAirS;
}

void cJob05AttackAirS::init() {
    this->cHumanActBase::init();
    cpActionManager* pActMgr = mpModel->getActMgrPtr();
    if (pActMgr != nullptr) {
        const cActParam* pActParam = pActMgr->getActParam();
        if (pActParam != nullptr) {
            mpModel->setDDOMotion(MOT_BASE, pActParam->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
        }
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    } else {
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    }
}

void cJob05AttackAirS::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    this->cHumanActBase::move();
    if (this->cAction::mRno0 == 1) {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        mpHuman->mIsLandActJudge = true;
    } else {
        if (this->cAction::mRno0 == 0) {
            mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mJumpParamCtrl.initializeY(mpHuman, 1u, 7u);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    requestAction(25u);
}

void cJob05AttackAirS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ProvokeStart::MyDTI::newInstance() const {
    return new (16u) cJob05ProvokeStart;
}

void cJob05ProvokeStart::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1098u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob05ProvokeStart::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActBase::move();
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        if (mpHuman->getStateActionPtr() != nullptr) {
            if (mpHuman->getStateActionPtr()->getStateNo() == 279) {
                cStateJob05Provoke* pStateProvoke = static_cast<cStateJob05Provoke*>(mpHuman->getStateActionPtr()->mpCurrentState);
                pStateProvoke->mIsHateUpEnable = true;
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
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
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

void cJob05ProvokeStart::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ProvokeLoop00::MyDTI::newInstance() const {
    return new (16u) cJob05ProvokeLoop00;
}

void cJob05ProvokeLoop00::init() {
    this->cHumanActBase::init();
    if (mpHuman->getStateActionPtr() == nullptr) {
        return;
    }
    if (mpHuman->getStateActionPtr()->getStateNo() != 279) {
        return;
    }
    cStateJob05Provoke* pStateProvoke = static_cast<cStateJob05Provoke*>(mpHuman->getStateActionPtr()->mpCurrentState);
    pStateProvoke->mIsHateUpEnable = true;
}

void cJob05ProvokeLoop00::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    u32 MotNo = nHuman::MOT_JOB05_PROVOKE_LOOP;
    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
    if (mpHuman->isMaster()) {
        if (moveInfo.speed > 0.3f) {
            mIsMove = true;
        } else {
            mIsMove = false;
        }
    } else {
        MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
        f32 lengthSq = (targetPos - mpModel->getPos()).lengthSq();
        if (mIsMove) {
            if (lengthSq < 400.0f) {
                mIsMove = false;
            }
        } else {
            if (lengthSq >= 10000.0f) {
                mIsMove = true;
            }
        }
    }
    if (mIsMove) {
        f32 targetAngle;
        if (mpHuman->isMaster()) {
            targetAngle = moveInfo.angle;
        } else {
            MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
            targetAngle = nDDOMath::getTargetRadianY(targetPos, mpModel->getWorldPos());
        }
        f32 diffAngle = nDDOMath::getRadianDifference(mpModel->getFinalAngleY(), targetAngle);
        f32 front = 0.78539825f;
        f32 back = 2.3561947f;
        if (fabs(diffAngle) <= front) {
            MotNo = nHuman::MOT_JOB05_PROVOKE_MOVE_FRONT;
        } else if (fabs(diffAngle) >= back) {
            MotNo = nHuman::MOT_JOB05_PROVOKE_MOVE_BACK;
        } else if (diffAngle > 0.0f) {
            MotNo = nHuman::MOT_JOB05_PROVOKE_MOVE_RIGHT;
        } else {
            MotNo = nHuman::MOT_JOB05_PROVOKE_MOVE_LEFT;
        }
        f32 speed = mpHuman->getJobAdjustParam(52);
        mpModel->mVelocity = nDDOMath::calcVelocityXZ(speed, targetAngle);
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
    if (MotNo != mpModel->getMotionNo(MOT_BASE)) {
        mpModel->setDDOMotion(MotNo, false, 1, -1.0f, 0.0f, 1.0f);
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->isStaminaEmpty()) {
            mpHuman->getActionRequestPtr()->setEndAction(0);
            endAction();
        }
    }
}

void cJob05ProvokeLoop00::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ProvokeEnd00::MyDTI::newInstance() const {
    return new (16u) cJob05ProvokeEnd00;
}

void cJob05ProvokeEnd00::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1100u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05ProvokeEnd00::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05ProvokeEnd00::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ProvokeLoopAir::MyDTI::newInstance() const {
    return new (16u) cJob05ProvokeLoopAir;
}

void cJob05ProvokeLoopAir::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1101u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob05ProvokeLoopAir::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    this->cHumanActBase::move();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    mpHuman->mIsLandActJudge = true;
    if (mpHuman->getStateActionPtr() != nullptr) {
        cState* v0_9 = mpHuman->getStateActionPtr()->mpCurrentState;
        if (v0_9 != nullptr) {
            const MtDTI& t0 = v0_9->getDTI();
            MT_CTSTR v0_1 = cStateJob05Provoke::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                        cStateJob05Provoke* pStateProvoke = static_cast<cStateJob05Provoke*>(v0_9);
                        pStateProvoke->mIsHateUpEnable = true;
                    }
                    return;
                }
            }
        }
    }
}

void cJob05ProvokeLoopAir::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ProvokeEndAir::MyDTI::newInstance() const {
    return new (16u) cJob05ProvokeEndAir;
}

void cJob05ProvokeEndAir::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1102u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05ProvokeEndAir::move() {
    uDDOModel* t0 = mpModel;
    u64 t1 = t0->mObjStatus;
    t0->mObjStatus = t1 | 2ul;
    this->cHumanActBase::move();
    uHuman* t3 = mpHuman;
    t3->onLandActJudge();
    mJumpParamCtrl.updateParam(t3);
    uHuman* t5 = mpHuman;
    mJumpParamCtrl.updatePadAdjustPos(t5);
}

void cJob05ProvokeEndAir::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardBase::MyDTI::newInstance() const {
    return new (16u) cJob05GuardBase;
}

void cJob05GuardBase::init() {
    this->cHumanActBase::init();
}

MtObject* cJob05GuardStart::MyDTI::newInstance() const {
    return new (16u) cJob05GuardStart;
}

void cJob05GuardStart::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1074u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05GuardStart::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 129ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05GuardStart::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardEnd::MyDTI::newInstance() const {
    return new (16u) cJob05GuardEnd;
}

void cJob05GuardEnd::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1076u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05GuardEnd::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob05GuardEnd::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardJump::MyDTI::newInstance() const {
    return new (16u) cJob05GuardJump;
}

void cJob05GuardJump::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1089u, false, 1u, -1.0f, 0.0f, 1.0f);
    if (!mpHuman->isBlendMotionActive()) {
        return;
    }
    u32 motNo;
    u32 frame40;
    f32 frame44;
    f32 frame48;
    mpHuman->mBlendMotionCtrl.getMotionParam(*mpHuman, motNo, frame40, frame44, frame48);
    if (motNo == 1094) {
        mpHuman->mBlendMotionCtrl.setBlendMotion(*mpHuman, 1096u, true, frame40, 0.0f, frame44, frame48, -1.0f);
    } else {
        if (motNo == 1091) {
            mpHuman->mBlendMotionCtrl.setBlendMotion(*mpHuman, 1093u, true, frame40, 0.0f, frame44, frame48, -1.0f);
        }
    }
}

void cJob05GuardJump::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    if (this->cAction::mRno0 == 1) {
        mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno0 == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
                mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
                mJumpParamCtrl.initializeY(mpHuman, 0u, 0u);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            } else {
                mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
            }
        }
    }
}

void cJob05GuardJump::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardLand::MyDTI::newInstance() const {
    return new (16u) cJob05GuardLand;
}

void cJob05GuardLand::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    float t1 = -1.0f;
    float t2 = 1.0f;
    t0->setDDOMotion(MOT_BASE, 1090u, true, 0u, t1, 0.0f, t2);
    uDDOModel* t3 = mpModel;
    t3->mVelocity = MtVector3::Zero;
    t3->mAcceleration = MtVector3::Zero;
}

void cJob05GuardLand::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 129ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05GuardLand::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05Guard::MyDTI::newInstance() const {
    return new (16u) cJob05Guard;
}

void cJob05Guard::init() {
    this->cHumanActBase::init();
    mIsMove = false;
    if (mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->mGuardComponent.mpSlave == nullptr) {
        return;
    }
    f32 setSpeed = mpHuman->getJobAdjustParam(52u);
    mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * setSpeed;
    mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * setSpeed;
}

void cJob05Guard::move() {
    mpModel->mObjStatus |= 0x81ul;
    
    this->cHumanActBase::move();
    
    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
    u32 nowMotNo = mpModel->getMotionNo(MOT_BASE);
    
    enum eMoveType {
        eTypeNone = 0,
        eTypeNormalGuard = 1,
        eTypeJustGuard = 2,
    };
    
    u32 moveType = eTypeNone;
    switch (nowMotNo) {
    case nHuman::MOT_JOB05_NORM_GUARD_MOVE_LOOP:
    case nHuman::MOT_JOB05_NORM_GUARD_MOVE_FRONT:
    case nHuman::MOT_JOB05_NORM_GUARD_MOVE_BACK:
    case nHuman::MOT_JOB05_NORM_GUARD_MOVE_RIGHT:
    case nHuman::MOT_JOB05_NORM_GUARD_MOVE_LEFT:
        moveType = eTypeNormalGuard;
        break;
    case nHuman::MOT_JOB05_JUST_GUARD_MOVE_LOOP:
    case nHuman::MOT_JOB05_JUST_GUARD_MOVE_FRONT:
    case nHuman::MOT_JOB05_JUST_GUARD_MOVE_BACK:
    case nHuman::MOT_JOB05_JUST_GUARD_MOVE_RIGHT:
    case nHuman::MOT_JOB05_JUST_GUARD_MOVE_LEFT:
        moveType = eTypeJustGuard;
        break;
    default:
        moveType = eTypeNone;
        break;
    }
    
    u32 MotNo = nHuman::MOT_JOB05_GUARD_LOOP;
    if (moveType == eTypeNormalGuard) {
        MotNo = nHuman::MOT_JOB05_NORM_GUARD_MOVE_LOOP;
    } else if (moveType == eTypeJustGuard) {
        MotNo = nHuman::MOT_JOB05_JUST_GUARD_MOVE_LOOP;
    }
    
    if (moveType != eTypeNone) {
        if (isActionMotionEnd(MOT_BASE)) {
            moveType = eTypeNone;
            switch (nowMotNo) {
            case nHuman::MOT_JOB05_NORM_GUARD_MOVE_LOOP:
            case nHuman::MOT_JOB05_JUST_GUARD_MOVE_LOOP:
                MotNo = nHuman::MOT_JOB05_GUARD_LOOP;
                break;
            case nHuman::MOT_JOB05_NORM_GUARD_MOVE_FRONT:
            case nHuman::MOT_JOB05_JUST_GUARD_MOVE_FRONT:
                MotNo = nHuman::MOT_JOB05_GUARD_WALK_FRONT;
                break;
            case nHuman::MOT_JOB05_NORM_GUARD_MOVE_BACK:
            case nHuman::MOT_JOB05_JUST_GUARD_MOVE_BACK:
                MotNo = nHuman::MOT_JOB05_GUARD_WALK_BACK;
                break;
            case nHuman::MOT_JOB05_NORM_GUARD_MOVE_RIGHT:
            case nHuman::MOT_JOB05_JUST_GUARD_MOVE_RIGHT:
                MotNo = nHuman::MOT_JOB05_GUARD_WALK_RIGHT;
                break;
            case nHuman::MOT_JOB05_NORM_GUARD_MOVE_LEFT:
            case nHuman::MOT_JOB05_JUST_GUARD_MOVE_LEFT:
                MotNo = nHuman::MOT_JOB05_GUARD_WALK_LEFT;
                break;
            default:
                break;
            }
        }
    }
    
    if (mpHuman->isMaster()) {
        if (moveInfo.speed > 0.3f) {
            mIsMove = true;
        } else {
            mIsMove = false;
        }
    } else {
        MtVector3 targetPos = mpHuman->mContextInterface.getNetPos();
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
    }
    
    if (mIsMove) {
        f32 targetAngle = 0.0f;
        if (mpHuman->isMaster()) {
            targetAngle = moveInfo.angle;
        } else {
            MtVector3 targetPos = mpHuman->mContextInterface.getNetPos();
            targetAngle = nDDOMath::getTargetRadianY(targetPos, mpModel->getWorldPos());
        }
    
        f32 diffAngle = nDDOMath::getRadianDifference(mpModel->getFinalAngleY(), targetAngle);
        const f32 front = 0.785398245f;
        const f32 back = 2.35619473f;
        if (fabs(diffAngle) <= front) {
            switch (moveType) {
            case eTypeNormalGuard:
                MotNo = nHuman::MOT_JOB05_NORM_GUARD_MOVE_FRONT;
                break;
            case eTypeJustGuard:
                MotNo = nHuman::MOT_JOB05_JUST_GUARD_MOVE_FRONT;
                break;
            default:
                MotNo = nHuman::MOT_JOB05_GUARD_WALK_FRONT;
                break;
            }
        } else if (fabs(diffAngle) >= back) {
            switch (moveType) {
            case eTypeNormalGuard:
                MotNo = nHuman::MOT_JOB05_NORM_GUARD_MOVE_BACK;
                break;
            case eTypeJustGuard:
                MotNo = nHuman::MOT_JOB05_JUST_GUARD_MOVE_BACK;
                break;
            default:
                MotNo = nHuman::MOT_JOB05_GUARD_WALK_BACK;
                break;
            }
        } else if (diffAngle > 0.0f) {
            switch (moveType) {
            case eTypeNormalGuard:
                MotNo = nHuman::MOT_JOB05_NORM_GUARD_MOVE_RIGHT;
                break;
            case eTypeJustGuard:
                MotNo = nHuman::MOT_JOB05_JUST_GUARD_MOVE_RIGHT;
                break;
            default:
                MotNo = nHuman::MOT_JOB05_GUARD_WALK_RIGHT;
                break;
            }
        } else {
            switch (moveType) {
            case eTypeNormalGuard:
                MotNo = nHuman::MOT_JOB05_NORM_GUARD_MOVE_LEFT;
                break;
            case eTypeJustGuard:
                MotNo = nHuman::MOT_JOB05_JUST_GUARD_MOVE_LEFT;
                break;
            default:
                MotNo = nHuman::MOT_JOB05_GUARD_WALK_LEFT;
                break;
            }
        }
    
        if (mpHuman->isMaster()) {
            f32 speed = mpHuman->getJobAdjustParam(52u);
            mpModel->mVelocity = nDDOMath::calcVelocityXZ(speed, targetAngle);
        }
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
    
    if (MotNo != mpModel->getMotionNo(MOT_BASE)) {
        if (moveType != eTypeNone) {
            f32 frame = mpModel->getMotionFrame(MOT_BASE);
            mpModel->setDDOMotion(MotNo, false, 1u, -1.0f, frame, 1.0f);
        } else {
            mpModel->setDDOMotion(MotNo, false, 1u, -1.0f, 0.0f, 1.0f);
        }
    
        bool isBlendMotActive = mpHuman->isBlendMotionActive();
        if (isBlendMotActive) {
            u32 motNo;
            u32 attr;
            f32 frame;
            f32 speed;
            mpHuman->getBlendMotionParam(motNo, attr, frame, speed);
            switch (motNo) {
            case nHuman::MOT_JOB05_GUARD_MANUAL_REACTION:
                mpHuman->setBlendMotion(nHuman::MOT_JOB05_GUARD_MANUAL_REACTION_BLEND, true, attr, 0.0f, frame, speed, -1.0f);
                break;
            case nHuman::MOT_JOB05_GUARD_JUST_REACTION:
                mpHuman->setBlendMotion(nHuman::MOT_JOB05_GUARD_JUST_REACTION_BLEND, true, attr, 0.0f, frame, speed, -1.0f);
                break;
            default:
                break;
            }
        }
    }
    
    if (!mpHuman->isMaster()) {
        cpSlave* pSlave = mpHuman->getSlavePtr();
        if (pSlave != nullptr) {
            f32 targetAngle = pSlave->getRotTargetAngle();
            mpHuman->mpRotateCtrl->setFinalAngleY(targetAngle, 0.3490659f);
        }
    }
}

void cJob05Guard::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardAirStart::MyDTI::newInstance() const {
    return new (16u) cJob05GuardAirStart;
}

void cJob05GuardAirStart::init() {
    this->cHumanActBase::init();
}

void cJob05GuardAirStart::move() {
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    this->cHumanActBase::move();
    if (this->cAction::mRno0 != 1) {
        if (this->cAction::mRno0 == 0) {
            mpHuman->setDDOMotion(MOT_BASE, 1079u, false, 1u, -1.0f, 0.0f, 1.0f);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob05GuardAirStart::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardAir::MyDTI::newInstance() const {
    return new (16u) cJob05GuardAir;
}

void cJob05GuardAir::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
}

void cJob05GuardAir::move() {
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    this->cHumanActBase::move();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob05GuardAir::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardAirEnd::MyDTI::newInstance() const {
    return new (16u) cJob05GuardAirEnd;
}

void cJob05GuardAirEnd::init() {
    this->cHumanActBase::init();
}

void cJob05GuardAirEnd::move() {
    mpHuman->mObjStatus |= 2;
    cHumanActBase::move();
    mpHuman->onLandActJudge();
    switch (mRno0) {
    case 0:
        mpHuman->setDDOMotion(nHuman::MOT_JOB05_GUARD_AIR_END, false, 1, -1.0f, 0.0f, 1.0f);
        mRno0++;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->getActionRequestPtr()->reqFallAction();
        }
        break;
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob05GuardAirEnd::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardReaction::MyDTI::newInstance() const {
    return new (16u) cJob05GuardReaction;
}

void cJob05GuardReaction::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1077u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05GuardReaction::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 129ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05GuardReaction::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GuardAirReaction::MyDTI::newInstance() const {
    return new (16u) cJob05GuardAirReaction;
}

void cJob05GuardAirReaction::init() {
    this->cHumanActBase::init();
    mpHuman->mBlendMotionCtrl.cancelBlendMotion(*mpHuman);
    if (mpModel->mGuardComponent.mpActMgr != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            u32 t0 = pActParam->getParam0();
            u32 t1 = mpModel->getActMgrPtr()->getActionNo();
            if (t1 != 8208) {
                if (t1 == 8212) {
                    mpHuman->setDDOMotion(MOT_BASE, 1095u, false, 1u, -1.0f, 0.0f, 1.0f);
                } else {
                    if (t1 != 8210) {
                        mpHuman->setDDOMotion(MOT_BASE, 1092u, false, 1u, -1.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 1082u, false, 1u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1092u, false, 1u, -1.0f, 0.0f, 1.0f);
            }
            mJumpParamCtrl.initialize(mpHuman, 1u, t0, true);
        } else {
            u32 t1 = mpModel->getActMgrPtr()->getActionNo();
            if (t1 != 8208) {
                if (t1 == 8212) {
                    mpHuman->setDDOMotion(MOT_BASE, 1095u, false, 1u, -1.0f, 0.0f, 1.0f);
                } else {
                    if (t1 != 8210) {
                        mpHuman->setDDOMotion(MOT_BASE, 1092u, false, 1u, -1.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 1082u, false, 1u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1092u, false, 1u, -1.0f, 0.0f, 1.0f);
            }
            mJumpParamCtrl.initialize(mpHuman, 1u, 1u, true);
        }
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1082u, false, 1u, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initialize(mpHuman, 1u, 1u, true);
    }
}

void cJob05GuardAirReaction::move() {
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    this->cHumanActBase::move();
    mpHuman->getActionRequestPtr()->mLandAction = 8204;
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob05GuardAirReaction::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GCHateAttackPre::MyDTI::newInstance() const {
    return new (16u) cJob05GCHateAttackPre;
}

void cJob05GCHateAttackPre::init() {
    this->cHumanActBase::init();
    mpHuman->cancelBlendMotion();
    mpHuman->setDDOMotion(MOT_BASE, 1104u, true, 0u, -1.0f, 0.0f, 1.0f);
    mSeqCnt = 0;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob05GCHateAttackPre::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanActBase::move();
    if (mpHuman->isMaster()) {
        s32 t0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (mSeqCnt != static_cast<unsigned int>(t0)) {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mRequestActionReq = 8214;
            }
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

void cJob05GCHateAttackPre::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GCHateAttack::MyDTI::newInstance() const {
    return new (16u) cJob05GCHateAttack;
}

void cJob05GCHateAttack::init() {
    cJob05GuardBase::init();
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = mpModel->mPos;
    info.mDirection = mpModel->mQuat.getDirection().normalizeFast();
    info.mShotGroup = 4;
    switch (mpHuman->mpJob05->getElementType()) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        info.mShotIndex = 0;
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        info.mShotIndex = 1;
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        info.mShotIndex = 2;
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        info.mShotIndex = 3;
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        info.mShotIndex = 4;
        break;
    default:
        info.mShotIndex = 0;
        break;
    }
    if (mpHuman->mpJob05->checkGuardCharge()) {
        info.mShotIndex += 5;
    }
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    if (mpHuman->mpJob05->checkGuardCharge()) {
        mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
    }
}

void cJob05GCHateAttack::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05GCHateAttack::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05GCBackStep::MyDTI::newInstance() const {
    return new (16u) cJob05GCBackStep;
}

void cJob05GCBackStep::init() {
    this->cHumanActBase::init();
    mpHuman->mBlendMotionCtrl.cancelBlendMotion(*mpHuman);
    mpHuman->setDDOMotion(MOT_BASE, 1103u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->mpEquip != nullptr) {
        uDDOModel* pMod = mpHuman->mpEquip->getWeapon(0u);
        if (pMod != nullptr) {
            pMod->requestOutline(28u);
        }
    }
    f32 invincibleTime = mpHuman->getJobAdjustParam(68u);
    nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
    mAbilityRate = 1.0f;
    mPrevTransOld.x = MtVector3::Zero.x;
    mPrevTransOld.y = MtVector3::Zero.y;
    mPrevTransOld.z = MtVector3::Zero.z;
    mPrevTransOld.pad_ = 0.0f;
    if (mpHuman->getContextPlayerInfo() == nullptr) {
        return;
    }
    s32 level;
    s32 param;
    if (!mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0113, level, param, 0u)) {
        return;
    }
    mAbilityRate = static_cast<float>(param) / 100.0f;
}

void cJob05GCBackStep::move() {
    mpModel->mObjStatus |= 1;
    mpModel->mObjStatus |= 0x2000;
    mpHuman->mObjStatus |= 0x40000000;
    cHumanActBase::move();
    if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
        if (mAbilityRate > 1.0f) {
            MtVector3 trance = mpHuman->getMotion(MOT_BASE)->getPrevTrans();
            f32 speed = (trance - mPrevTransOld).length() * (mAbilityRate - 1.0f);
            mpHuman->mVelocity = mpHuman->getQuat().getDirection() * -speed;
            mPrevTransOld = trance;
        } else {
            mpHuman->mVelocity = MtVector3::Zero;
        }
    } else {
        mpHuman->mVelocity = MtVector3::Zero;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cJob05GCBackStep::final() {
    this->cHumanActBase::final();
}

MtObject* cJob5ElementAttackPre::MyDTI::newInstance() const {
    return new (16u) cJob5ElementAttackPre;
}

void cJob5ElementAttackPre::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1115u, true, 0u, -1.0f, 0.0f, 1.0f);
    mSeqCnt = 0;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob5ElementAttackPre::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanActBase::move();
    if (!mpHuman->isMaster()) {
        return;
    }
    s32 t0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
    if (mSeqCnt == static_cast<unsigned int>(t0)) {
        return;
    }
    if (mpHuman->getActionRequestPtr() == nullptr) {
        return;
    }
    mpHuman->getActionRequestPtr()->mRequestActionReq = 8217;
}

void cJob5ElementAttackPre::final() {
    this->cHumanActBase::final();
}

MtObject* cJob5ElementAttackAirPre::MyDTI::newInstance() const {
    return new (16u) cJob5ElementAttackAirPre;
}

void cJob5ElementAttackAirPre::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1116u, true, 0u, -1.0f, 0.0f, 1.0f);
    mSeqCnt = 0;
    mJumpParamCtrl.initialize(mpHuman, 1u, 3u, true);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
}

void cJob5ElementAttackAirPre::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    s32 t0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
    if (mSeqCnt == static_cast<unsigned int>(t0)) {
        return;
    }
    if (mpHuman->getActionRequestPtr() == nullptr) {
        return;
    }
    mpHuman->getActionRequestPtr()->mRequestActionReq = 8219;
}

void cJob5ElementAttackAirPre::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ElementAttackBase::MyDTI::newInstance() const {
    return new (16u) cJob05ElementAttackBase;
}

__attribute__((weak)) void cJob05ElementAttackBase::requestShot(uHuman& human) {
    DDON_STUB("cJob05ElementAttackBase::requestShot")
    /* stub */
}

MtObject* cJob5ElementAttack::MyDTI::newInstance() const {
    return new (16u) cJob5ElementAttack;
}

void cJob5ElementAttack::init() {
    this->cHumanActBase::init();
    requestShot(*mpHuman);
}

void cJob5ElementAttack::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob5ElementAttack::final() {
    this->cHumanActBase::final();
}

MtObject* cJob5ElementAttackAir::MyDTI::newInstance() const {
    return new (16u) cJob5ElementAttackAir;
}

void cJob5ElementAttackAir::init() {
    this->cHumanActBase::init();
    requestShot(*mpHuman);
    mJumpParamCtrl.initialize(mpHuman, 1u, 4u, true);
}

void cJob5ElementAttackAir::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    mpHuman->mIsLandActJudge = true;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
}

void cJob5ElementAttackAir::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ElementChangeLoop::MyDTI::newInstance() const {
    return new (16u) cJob05ElementChangeLoop;
}

void cJob05ElementChangeLoop::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1038u, false, 1u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno = 0;
}

void cJob05ElementChangeLoop::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
}

void cJob05ElementChangeLoop::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ElementChangeAirLoop::MyDTI::newInstance() const {
    return new (16u) cJob05ElementChangeAirLoop;
}

void cJob05ElementChangeAirLoop::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1050u, false, 1u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno = 0;
    mpHuman->getActionRequestPtr()->mEndAction = 25;
}

void cJob05ElementChangeAirLoop::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob05ElementChangeAirLoop::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ElementChangeEnd::MyDTI::newInstance() const {
    return new (16u) cJob05ElementChangeEnd;
}

void cJob05ElementChangeEnd::init() {
    this->cHumanActBase::init();
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if (actNo == 8226) {
        mpHuman->setDDOMotion(MOT_BASE, 1039u, false, 0u, -1.0f, 0.0f, 1.0f);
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
        nDDOGame::ELEMENT_TYPE t3 = mpHuman->mpJob05->getEnchantType();
        switch (static_cast<unsigned int>(t3 - 2)) {
            case 0:
            {
                mEffIndex = 3;
                mSEIndex = 201;
                this->cAction::mRno = 0;
                break;
            }
            case 1:
            {
                mEffIndex = 4;
                mSEIndex = 202;
                this->cAction::mRno = 0;
                break;
            }
            case 2:
            {
                mEffIndex = 5;
                mSEIndex = 203;
                this->cAction::mRno = 0;
                break;
            }
            case 3:
            {
                mEffIndex = 6;
                mSEIndex = 204;
                this->cAction::mRno = 0;
                break;
            }
            case 4:
            {
                mEffIndex = 7;
                mSEIndex = 205;
                this->cAction::mRno = 0;
                break;
            }
            default:
            {
                this->cAction::mRno = 0;
                break;
            }
        }
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1051u, true, 0u, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 8u);
        nDDOGame::ELEMENT_TYPE t3 = mpHuman->mpJob05->getEnchantType();
        switch (static_cast<unsigned int>(t3 - 2)) {
            case 0:
            {
                mEffIndex = 3;
                mSEIndex = 201;
                this->cAction::mRno = 0;
                break;
            }
            case 1:
            {
                mEffIndex = 4;
                mSEIndex = 202;
                this->cAction::mRno = 0;
                break;
            }
            case 2:
            {
                mEffIndex = 5;
                mSEIndex = 203;
                this->cAction::mRno = 0;
                break;
            }
            case 3:
            {
                mEffIndex = 6;
                mSEIndex = 204;
                this->cAction::mRno = 0;
                break;
            }
            case 4:
            {
                mEffIndex = 7;
                mSEIndex = 205;
                this->cAction::mRno = 0;
                break;
            }
            default:
            {
                this->cAction::mRno = 0;
                break;
            }
        }
    }
}

void cJob05ElementChangeEnd::move() {
    cHumanActBase::move();
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if (actNo == nHuman::ACT_JOB_05_ELEMENT_CHANGE_END) {
        mpHuman->mObjStatus |= 1;
    } else {
        mpHuman->mObjStatus |= 2;
    }
    if (mRno == 0) {
        if (mpHuman->getMotionFrame(MOT_BASE) >= 3.0f) {
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            sEffectExt::EfcParam param;
            param.setParent(mpHuman, 150);
            param.setPos(MtVector3(0.0f, 0.0f, 40.0f));
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 5, mEffIndex, param, mpHuman);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), mSEIndex, mpHuman, mpHuman, 150);
            mRno++;
        }
    }
    if (actNo == nHuman::ACT_JOB_05_ELEMENT_CHANGE_END) {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        mpHuman->onLandActJudge();
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_FALL);
        }
    }
}

void cJob05ElementChangeEnd::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05EelementEnchantPre::MyDTI::newInstance() const {
    return new (16u) cJob05EelementEnchantPre;
}

void cJob05EelementEnchantPre::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1117u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05EelementEnchantPre::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
            if (mpHuman->mpJob05->checkGuardCharge()) {
                requestAction(8228u);
            } else {
                requestAction(8229u);
            }
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob05EelementEnchantPre::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05EelementEnchantAirPre::MyDTI::newInstance() const {
    return new (16u) cJob05EelementEnchantAirPre;
}

void cJob05EelementEnchantAirPre::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1118u, true, 0u, -1.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initialize(mpHuman, 1u, 5u, true);
    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
}

void cJob05EelementEnchantAirPre::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
            if (mpHuman->mpJob05->checkGuardCharge()) {
                requestAction(8231u);
            } else {
                requestAction(8232u);
            }
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob05EelementEnchantAirPre::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ElementEnchantBase::MyDTI::newInstance() const {
    return new (16u) cJob05ElementEnchantBase;
}

__attribute__((weak)) void cJob05ElementEnchantBase::requestShot(uHuman& human) {
    DDON_STUB("cJob05ElementEnchantBase::requestShot")
    /* stub */
}

MtObject* cJob05EelementEnchant::MyDTI::newInstance() const {
    return new (16u) cJob05EelementEnchant;
}

void cJob05EelementEnchant::preInit() {
    cAction::preInit();
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    if (pHuman != nullptr) {
        requestShot(*pHuman);
        rEffectProvider* pEpv = pHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setParent(pHuman, nHuman::JOINT_RIGHT_CONST);
        param.setPos(MtVector3(0.0f, 0.0f, 40.0f));
        u32 effIndex = 8;
        if (mpActMgr->getActionNo_PreInit() == nHuman::ACT_JOB_05_ELEMENT_ENCHANT) {
            pHuman->mpJob05->subGuardChargeStockSize(1.0f);
            pEpv = pHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            switch (pHuman->mpJob05->getElementType()) {
            case nDDOGame::ELEMENT_TYPE_FIRE:
                effIndex = 8;
                break;
            case nDDOGame::ELEMENT_TYPE_ICE:
                effIndex = 9;
                break;
            case nDDOGame::ELEMENT_TYPE_THUNDER:
                effIndex = 10;
                break;
            case nDDOGame::ELEMENT_TYPE_HOLY:
                effIndex = 11;
                break;
            case nDDOGame::ELEMENT_TYPE_DARK:
                effIndex = 12;
                break;
            }
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 5, effIndex, param, pHuman);
        }
    }
}

void cJob05EelementEnchant::init() {
    this->cHumanActBase::init();
}

void cJob05EelementEnchant::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05EelementEnchant::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05EelementEnchantAir::MyDTI::newInstance() const {
    return new (16u) cJob05EelementEnchantAir;
}

void cJob05EelementEnchantAir::preInit() {
    cAction::preInit();
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    if (pHuman != nullptr) {
        requestShot(*pHuman);
        rEffectProvider* pEpv = pHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setParent(pHuman, nHuman::JOINT_RIGHT_CONST);
        param.setPos(MtVector3(0.0f, 0.0f, 40.0f));
        u32 effIndex = 8;
        if (mpActMgr->getActionNo_PreInit() == nHuman::ACT_JOB_05_ELEMENT_ENCHANT_AIR) {
            pHuman->mpJob05->subGuardChargeStockSize(1.0f);
            pEpv = pHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            switch (pHuman->mpJob05->getElementType()) {
            case nDDOGame::ELEMENT_TYPE_FIRE:
                effIndex = 8;
                break;
            case nDDOGame::ELEMENT_TYPE_ICE:
                effIndex = 9;
                break;
            case nDDOGame::ELEMENT_TYPE_THUNDER:
                effIndex = 10;
                break;
            case nDDOGame::ELEMENT_TYPE_HOLY:
                effIndex = 11;
                break;
            case nDDOGame::ELEMENT_TYPE_DARK:
                effIndex = 12;
                break;
            }
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 5, effIndex, param, pHuman);
        }
    }
}

void cJob05EelementEnchantAir::init() {
    this->cHumanActBase::init();
    mJumpParamCtrl.initialize(mpHuman, 1u, 6u, true);
}

void cJob05EelementEnchantAir::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpHuman->mIsLandActJudge = true;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
}

void cJob05EelementEnchantAir::final() {
    this->cHumanActBase::final();
}

MtObject* cJob05ClimbEnemyAttackStart::MyDTI::newInstance() const {
    return new (16u) cJob05ClimbEnemyAttackStart;
}

void cJob05ClimbEnemyAttackStart::init() {
    this->cHumanActEnemyClimbBase::init();
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mpHuman->setDDOMotion(MOT_BASE, 1064u, true, 0u, -1.0f, 0.0f, 1.0f);
    mSeqCnt = 0;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            nDDOUtility::requestOnTutorialFlg(84);
        }
    }
    if (mpHuman->isMaster()) {
        if (static_cast<int>(mpHuman->mpJob05->mForceGauge.mNowGauge_Gi / 1000.0f) != 0) {
            cContextInterface::setActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, 0u);
            u32 t1 = cContextInterface::getActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter);
            mpHuman->getActionRequestPtr()->mEndAction = static_cast<u32>((t1 <= 0u) ? 8236 : 8235);
        } else {
            cContextInterface::setActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, 1u);
            u32 t1 = cContextInterface::getActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter);
            mpHuman->getActionRequestPtr()->mEndAction = static_cast<u32>((t1 <= 0u) ? 8236 : 8235);
        }
    } else {
        u32 t1 = cContextInterface::getActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter);
        mpHuman->getActionRequestPtr()->mEndAction = static_cast<u32>((t1 <= 0u) ? 8236 : 8235);
    }
}

void cJob05ClimbEnemyAttackStart::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8224ul;
    if (checkEscape()) {
        return;
    }
    debugDispTargetPos(*mpHuman);
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        s32 t0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (mSeqCnt != static_cast<unsigned int>(t0)) {
            endActionNoSend();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob05ClimbEnemyAttackStart::final() {
    this->cHumanActEnemyClimbBase::final();
}

MtObject* cJob05ClimbEnemyAttackLoop::MyDTI::newInstance() const {
    return new (16u) cJob05ClimbEnemyAttackLoop;
}

void cJob05ClimbEnemyAttackLoop::init() {
    cHumanActEnemyClimbBase::init();
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mLoopTimeMinimum = mpHuman->getJobAdjustParam(34u);
    mDecForceGage = mpHuman->getJobAdjustParam(35u);
    mRno = 0;
    
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mDirection = mpModel->mQuat.getDirection().normalizeFast();
    info.mShotGroup = 8;
    
    s32 EffectElement = 27;
    switch (mpHuman->mpJob05->getElementType()) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        info.mShotIndex = 0;
        EffectElement = 27;
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        info.mShotIndex = 1;
        EffectElement = 28;
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        info.mShotIndex = 2;
        EffectElement = 29;
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        info.mShotIndex = 3;
        EffectElement = 30;
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        info.mShotIndex = 4;
        EffectElement = 31;
        break;
    default:
        info.mShotIndex = 0;
        EffectElement = 27;
        break;
    }
    
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, 150);
    
    u32 ActNo = mpActMgr->getActionNo();
    if (ActNo == 0x202c) {
        mIsForceGageRest = true;
        info.mShotIndex += 5;
        mpHuman->mpEffectStatusManager->setSynchronizeEffect(
            0x80000000000000ul,
            sEffectExt::EFC_END_TYPE_FINISH,
            pEpv,
            5,
            32,
            param,
            mpHuman);
        mpHuman->mpEffectStatusManager->onSyncFlag(0x80000000000000ul);
        mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
    } else {
        mIsForceGageRest = false;
    }
    
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(
        0x40000000000000ul,
        sEffectExt::EFC_END_TYPE_FINISH,
        pEpv,
        5,
        EffectElement,
        param,
        mpHuman);
    mpHuman->mpEffectStatusManager->onSyncFlag(0x40000000000000ul);
}

void cJob05ClimbEnemyAttackLoop::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8224ul;
    u32 ActNo = mpActMgr->getActionNo();
    u64 t0 = mpHuman->mpEffectStatusManager->mSyncFlag;
    if (ActNo == 8236) {
        mpHuman->mpEffectStatusManager->mSyncFlag = t0 | 0x80000000000000ul;
        mpHuman->mpEffectStatusManager->mSyncFlag = t0 | 0xC0000000000000ul;
    } else {
        mpHuman->mpEffectStatusManager->mSyncFlag = t0 | 0x40000000000000ul;
    }
    if (checkEscape()) {
        return;
    }
    debugDispTargetPos(*mpHuman);
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (this->cAction::mRno == 1) {
            actionWorkFlag_On();
        } else {
            if (this->cAction::mRno == 0) {
                mLoopTimeMinimum = mLoopTimeMinimum - mpHuman->mDeltaTime;
                if (0.0f >= mLoopTimeMinimum) {
                    this->cAction::mRno = 1;
                }
            }
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob05ClimbEnemyAttackLoop::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    mpModel->mShlDeleteBit = mpModel->mShlDeleteBit | 1u;
}

MtObject* cJob05ClimbEnemyAttackEnd::MyDTI::newInstance() const {
    return new (16u) cJob05ClimbEnemyAttackEnd;
}

void cJob05ClimbEnemyAttackEnd::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1065u, true, 0u, -1.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob05ClimbEnemyAttackEnd::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    if (checkEscape()) {
        return;
    }
    debugDispTargetPos(*mpHuman);
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob05ClimbEnemyAttackEnd::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob05ElementalGuard::MyDTI::newInstance() const {
    return new (16u) cJob05ElementalGuard;
}

void cJob05ElementalGuard::preInit() {
    this->cAction::preInit();
    mpHuman = static_cast<uHuman*>(mpModel);
    getCustomSkillIDAndLevelFromActNo(4096u);
    mpHuman->setCstmMotionList(mCustomSkillID);
    switch (static_cast<unsigned int>(mSkillLv - 2)) {
        case 0:
        {
            f32 second = mpHuman->getJobAdjustParam(16u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        case 1:
        {
            f32 second = mpHuman->getJobAdjustParam(17u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        case 2:
        {
            f32 second = mpHuman->getJobAdjustParam(18u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        case 3:
        {
            f32 second = mpHuman->getJobAdjustParam(19u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        case 4:
        {
            f32 second = mpHuman->getJobAdjustParam(20u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        case 5:
        {
            f32 second = mpHuman->getJobAdjustParam(21u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        case 6:
        {
            f32 second = mpHuman->getJobAdjustParam(22u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        case 7:
        {
            f32 second = mpHuman->getJobAdjustParam(23u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        case 8:
        {
            f32 second = mpHuman->getJobAdjustParam(24u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
        default:
        {
            f32 second = mpHuman->getJobAdjustParam(15u);
            cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 30.0f * second);
            break;
        }
    }
}

void cJob05ElementalGuard::init() {
    this->cHumanActBase::init();
    getCustomSkillIDAndLevelFromActNo(4096u);
    mpHuman->setCstmMotionList(mCustomSkillID);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1129u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05ElementalGuard::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!mpHuman->mMotion[0].isMotionEnd()) {
        return;
    }
    endActionNoSend();
}

void cJob05ElementalGuard::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom02_Pre::MyDTI::newInstance() const {
    return new (16u) cJob05Custom02_Pre;
}

void cJob05Custom02_Pre::init() {
    uHuman* j0;
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4098u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1159u, true, 0u, -1.0f, 0.0f, 1.0f);
    mIsForceGageRest = false;
    uHuman* t0 = mpHuman;
    cpJob05* pCpJob05 = t0->mpJob05;
    if (pCpJob05 != nullptr) {
        mIsForceGageRest = pCpJob05->checkGuardCharge();
        j0 = mpHuman;
    } else {
        j0 = t0;
    }
    j0->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob05Custom02_Pre::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (mpModel->isMaster()) {
                if (mIsForceGageRest) {
                    setEndAction(4101u);
                } else {
                    setEndAction(4100u);
                }
                endAction();
            }
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    endAction();
}

void cJob05Custom02_Pre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom02_Shot::MyDTI::newInstance() const {
    return new (16u) cJob05Custom02_Shot;
}

void cJob05Custom02_Shot::preInit() {
    cAction::preInit();
    if (!mpModel->isHuman()) {
        return;
    }
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    cpJob05* pCpJob05 = pHuman->mpJob05;
    if (pCpJob05 == nullptr) {
        return;
    }
    const u32 ActNo = nHuman::ACT_JOB05_CUSTOM02;
    getCustomSkillIDAndLevelFromActNo_PreInit(ActNo);
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam == nullptr) {
        return;
    }
    bool isForceGageRest = pActParam->getUParam0() != 0;
    bool isBuildUp = isCustomSKillBuildUp();
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 10;
    info.mPos = pHuman->mPos;
    if (isBuildUp && isForceGageRest) {
        info.mShotIndex = 3;
    } else if (isBuildUp && !isForceGageRest) {
        info.mShotIndex = 2;
    } else if (!isBuildUp && isForceGageRest) {
        info.mShotIndex = 1;
    } else {
        info.mShotIndex = 0;
    }
    nDDOGame::ELEMENT_TYPE elementType = pCpJob05->getElementType();
    uShlElementCover* pShl = static_cast<uShlElementCover*>(pHuman->getShlShotCtrlPtr()->requestShotShell(info, true));
    if (pShl != nullptr) {
        pShl->setElementTypeCover(elementType);
    }
    if (isForceGageRest) {
        pCpJob05->subGuardChargeStockSize(1.0f);
    }
}

void cJob05Custom02_Shot::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4098u);
    setCstmResource(mCustomSkillID);
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1159u, false, 0u, -1.0f, 0.0f, 1.0f);
    uHuman* t0 = mpHuman;
    t0->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    f32 initFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 1u, 16u, MOT_BASE, 1u);
    if (initFrame > t0->mMotion[0].mFrame) {
        t0->mMotion[0].mFrame = initFrame;
        t0->mMotion[0].mPrevFrame = initFrame;
    }
}

void cJob05Custom02_Shot::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    endAction();
}

void cJob05Custom02_Shot::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05LightBase::MyDTI::newInstance() const {
    return new (16u) cJob05LightBase;
}

void cJob05LightBase::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1139u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05LightBase::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    u32 ActNo = pActParam->getUParam1();
    if (mpHuman->mpJob05 != nullptr) {
        if (static_cast<float>(static_cast<int>(mpHuman->mpJob05->mForceGauge.mNowGauge_Gi / 1000.0f)) > 0.0f) {
            setEndAction(pActParam->getUParam2());
        } else {
            setEndAction(ActNo);
        }
    } else {
        setEndAction(ActNo);
    }
    endAction();
}

void cJob05LightBase::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05LightBase_Loop::MyDTI::newInstance() const {
    return new (16u) cJob05LightBase_Loop;
}

void cJob05LightBase_Loop::makeLightActionParam() {
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    s32 timeMinIndex = 0;
    s32 decGuageIndex = 0;
    u32 RootActNo = pActParam->getUParam0();
    switch (RootActNo) {
    case nHuman::ACT_JOB05_CUSTOM04:
        mStaminaIndex_Init = 6;
        mStaminaIndex_Loop = 7;
        mShlGroupNo = 9;
        if (mIsBuildUp) {
            mEffIndex = 1;
        } else {
            mEffIndex = 0;
        }
        mEffElement = 0;
        mEffElementFroce = 1;
        timeMinIndex = 32;
        decGuageIndex = 33;
        mEndActionNo = nHuman::ACT_JOB05_CUSTOM04_END;
        break;
    case nHuman::ACT_JOB05_CUSTOM09:
        mStaminaIndex_Init = 15;
        mStaminaIndex_Loop = 16;
        mShlGroupNo = 11;
        switch (mpHuman->mpJob05->getElementType()) {
        case nDDOGame::ELEMENT_TYPE_FIRE:
            mEffElement = 0;
            break;
        case nDDOGame::ELEMENT_TYPE_ICE:
            mEffElement = 1;
            break;
        case nDDOGame::ELEMENT_TYPE_THUNDER:
            mEffElement = 2;
            break;
        case nDDOGame::ELEMENT_TYPE_HOLY:
            mEffElement = 3;
            break;
        case nDDOGame::ELEMENT_TYPE_DARK:
            mEffElement = 4;
            break;
        default:
            mEffElement = 0;
            break;
        }
        if (mIsBuildUp) {
            mEffIndex = 1;
        } else {
            mEffIndex = 0;
        }
        mEffElementFroce = 5;
        timeMinIndex = 61;
        decGuageIndex = 62;
        mEndActionNo = nHuman::ACT_JOB05_CUSTOM09_END;
        break;
    case nHuman::ACT_JOB05_CUSTOM14:
        mStaminaIndex_Init = 24;
        mStaminaIndex_Loop = 25;
        mShlGroupNo = 14;
        if (mIsBuildUp) {
            mEffIndex = 1;
        } else {
            mEffIndex = 0;
        }
        mEffElement = 0;
        mEffElementFroce = 1;
        timeMinIndex = 90;
        decGuageIndex = 91;
        mEndActionNo = nHuman::ACT_JOB05_CUSTOM14_END;
        break;
    case nHuman::ACT_JOB05_CUSTOM03:
        mStaminaIndex_Init = 4;
        mStaminaIndex_Loop = 5;
        mShlGroupNo = 7;
        if (mIsBuildUp) {
            mEffIndex = 1;
        } else {
            mEffIndex = 0;
        }
        mEffElement = 0;
        mEffElementFroce = 1;
        timeMinIndex = 30;
        decGuageIndex = 31;
        mEndActionNo = nHuman::ACT_JOB05_CUSTOM03_END;
        break;
    default:
        mStaminaIndex_Init = 4;
        mStaminaIndex_Loop = 5;
        mShlGroupNo = 7;
        if (mIsBuildUp) {
            mEffIndex = 1;
        } else {
            mEffIndex = 0;
        }
        mEffElement = 0;
        mEffElementFroce = 1;
        timeMinIndex = 30;
        decGuageIndex = 31;
        mEndActionNo = nHuman::ACT_JOB05_CUSTOM03_END;
        break;
    }
    mLoopTimeMinimum = mpHuman->getJobAdjustParam(timeMinIndex);
    mDecForceGage = mpHuman->getJobAdjustParam(decGuageIndex);
    mEffJointNo = nHuman::JOINT_RIGHT_CONST;
}

void cJob05LightBase_Loop::makeShellIndex(s32& shellIndex) {
    if (mIsBuildUp) {
        if (mIsForceGageRest) {
            shellIndex = 3;
        } else {
            shellIndex = 2;
        }
    } else {
        if (mIsForceGageRest) {
            shellIndex = 1;
        } else {
            shellIndex = 0;
        }
    }
}

void cJob05LightBase_Loop::init() {
    cHumanCustomBase::init();
    mIsForceGageRest = false;
    mStaminaIndex_Init = -1;
    mStaminaIndex_Loop = -1;
    mLoopTimeMinimum = 0.0f;
    mDecForceGage = 0.0f;
    mShlGroupNo = -1;
    mEffIndex = 0;
    mEffJointNo = -1;
    if (mpHuman->mpJob05 == nullptr || mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    u32 RootActNo = pActParam->getUParam0();
    getCustomSkillIDAndLevelFromActNo(RootActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    u32 motionNo = 1140;
    f32 motSpeed = 1.0f;
    mpHuman->setDDOMotion(motionNo, true, 0, -1.0f, 0.0f, motSpeed);
    mIsForceGageRest = pActParam->getParam2() != 0;
    mIsBuildUp = isCustomSKillBuildUp();
    makeLightActionParam();
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = mpModel->getPos();
    info.mDirection = mpModel->getQuat().getDirection();
    info.mShotGroup = mShlGroupNo;
    makeShellIndex(info.mShotIndex);
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr) {
        mpHuman->mpJob05->storeLightShl(pShl);
    }
    rEffectProvider* pEPV = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    sEffectExt::EfcParam param;
    uWeapon* pWep = mpHuman->mpEquip->getWeapon(1);
    param.setParent(pWep, 2);
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x10000000000000ULL, sEffectExt::EFC_END_TYPE_FINISH, pEPV, mEffIndex, mEffElement, param, mpHuman);
    if (mIsForceGageRest) {
        rEffectProvider* pEPV = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
        sEffectExt::EfcParam param;
        uWeapon* pWep = mpHuman->mpEquip->getWeapon(1);
        param.setParent(pWep, 2);
        mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x10000000000000ULL, sEffectExt::EFC_END_TYPE_FINISH, pEPV, mEffIndex, mEffElementFroce, param, mpHuman);
        mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
    }
    staminaRequestExternalUpdate(1, mStaminaIndex_Init, false);
    mIsMove = false;
    mTurnResult = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    mpHuman->setTurnUpperEnable(true);
    mpHuman->setTurnUpperSpeed(mpHuman->getJobAdjustParam(98) * 0.0174532942f);
    mVibrationTime = 0.0f;
}

__attribute__((weak)) void cJob05LightBase_Loop::move() {
    DDON_STUB("cJob05LightBase_Loop::move")
    /* stub */
}

void cJob05LightBase_Loop::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpModel->mShlDeleteBit = mpModel->mShlDeleteBit | 1u;
    uHuman* t0 = mpHuman;
    t0->mpJob05->clearLightShl();
    t0->mCnsTurnUpper.mEnable = false;
    t0->mCnsTurnUpper.mRot.x = MtVector3::Zero.x;
    t0->mCnsTurnUpper.mRot.y = MtVector3::Zero.y;
    t0->mCnsTurnUpper.mRot.z = MtVector3::Zero.z;
    t0->mCnsTurnUpper.mRot.pad_ = 0.0f;
    t0->mCnsTurnUpper.mTurnSpeed = -1.0f;
    t0->setFinalDir(mTurnResult, -1.0f);
}

MtObject* cJob05LightBase_End::MyDTI::newInstance() const {
    return new (16u) cJob05LightBase_End;
}

void cJob05LightBase_End::init() {
    this->cHumanCustomBase::init();
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    u32 ActNo = pActParam->getUParam0();
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1141u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05LightBase_End::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    endAction();
}

void cJob05LightBase_End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom03::MyDTI::newInstance() const {
    return new (16u) cJob05Custom03;
}

MtObject* cJob05Custom03_Loop::MyDTI::newInstance() const {
    return new (16u) cJob05Custom03_Loop;
}

MtObject* cJob05Custom03_End::MyDTI::newInstance() const {
    return new (16u) cJob05Custom03_End;
}

MtObject* cJob05Custom04::MyDTI::newInstance() const {
    return new (16u) cJob05Custom04;
}

MtObject* cJob05Custom04_Loop::MyDTI::newInstance() const {
    return new (16u) cJob05Custom04_Loop;
}

MtObject* cJob05Custom04_End::MyDTI::newInstance() const {
    return new (16u) cJob05Custom04_End;
}

MtObject* cJob05Custom09::MyDTI::newInstance() const {
    return new (16u) cJob05Custom09;
}

MtObject* cJob05Custom09_Loop::MyDTI::newInstance() const {
    return new (16u) cJob05Custom09_Loop;
}

void cJob05Custom09_Loop::makeShellIndex(s32& shellIndex) {
    switch (mpHuman->mpJob05->getElementType()) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        shellIndex = 0;
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        shellIndex = 2;
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        shellIndex = 4;
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        shellIndex = 6;
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        shellIndex = 8;
        break;
    default:
        shellIndex = 0;
        break;
    }
    if (mIsBuildUp) {
        shellIndex += 10;
    }
    if (mIsForceGageRest) {
        shellIndex += 1;
    }
}

MtObject* cJob05Custom09_End::MyDTI::newInstance() const {
    return new (16u) cJob05Custom09_End;
}

MtObject* cJob05Custom14::MyDTI::newInstance() const {
    return new (16u) cJob05Custom14;
}

MtObject* cJob05Custom14_Loop::MyDTI::newInstance() const {
    return new (16u) cJob05Custom14_Loop;
}

MtObject* cJob05Custom14_End::MyDTI::newInstance() const {
    return new (16u) cJob05Custom14_End;
}

MtObject* cJob05Custom05::MyDTI::newInstance() const {
    return new (16u) cJob05Custom05;
}

void cJob05Custom05::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4110u);
    setCstmResource(mCustomSkillID);
    mMoveDis = 0.0f;
    mMoveDisMin = mpHuman->getJobAdjustParam(46u);
    if (isCustomSKillBuildUp()) {
        mMoveDisMax = mpHuman->getJobAdjustParam(47u);
        mIsForceGageRest = false;
        const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            const u32 t0 = pActParam->mParam0;
            mIsForceGageRest = t0 != 0;
            if (t0 != 0) {
                if (mpHuman->isMaster()) {
                    mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
                    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    bool t1 = mIsForceGageRest;
                    uHuman* t2 = mpHuman;
                    u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                    if (t1) {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                    } else {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                    }
                    staminaRequestExternalUpdate(1u, 8, false);
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    bool t1 = mIsForceGageRest;
                    uHuman* t2 = mpHuman;
                    u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                    if (t1) {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                    } else {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                    }
                    staminaRequestExternalUpdate(1u, 8, false);
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1149u, true, 0u, -1.0f, 0.0f, 1.0f);
                bool t1 = mIsForceGageRest;
                uHuman* t2 = mpHuman;
                u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                if (t1) {
                    nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                } else {
                    nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                }
                staminaRequestExternalUpdate(1u, 8, false);
            }
        } else {
            if (mIsForceGageRest) {
                if (mpHuman->isMaster()) {
                    mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
                    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    bool t1 = mIsForceGageRest;
                    uHuman* t2 = mpHuman;
                    u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                    if (t1) {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                    } else {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                    }
                    staminaRequestExternalUpdate(1u, 8, false);
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    bool t1 = mIsForceGageRest;
                    uHuman* t2 = mpHuman;
                    u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                    if (t1) {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                    } else {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                    }
                    staminaRequestExternalUpdate(1u, 8, false);
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1149u, true, 0u, -1.0f, 0.0f, 1.0f);
                bool t1 = mIsForceGageRest;
                uHuman* t2 = mpHuman;
                u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                if (t1) {
                    nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                } else {
                    nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                }
                staminaRequestExternalUpdate(1u, 8, false);
            }
        }
    } else {
        mMoveDisMax = mMoveDisMin;
        mIsForceGageRest = false;
        const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            const u32 t0 = pActParam->mParam0;
            mIsForceGageRest = t0 != 0;
            if (t0 != 0) {
                if (mpHuman->isMaster()) {
                    mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
                    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    bool t1 = mIsForceGageRest;
                    uHuman* t2 = mpHuman;
                    u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                    if (t1) {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                    } else {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                    }
                    staminaRequestExternalUpdate(1u, 8, false);
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    bool t1 = mIsForceGageRest;
                    uHuman* t2 = mpHuman;
                    u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                    if (t1) {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                    } else {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                    }
                    staminaRequestExternalUpdate(1u, 8, false);
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1149u, true, 0u, -1.0f, 0.0f, 1.0f);
                bool t1 = mIsForceGageRest;
                uHuman* t2 = mpHuman;
                u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                if (t1) {
                    nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                } else {
                    nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                }
                staminaRequestExternalUpdate(1u, 8, false);
            }
        } else {
            if (mIsForceGageRest) {
                if (mpHuman->isMaster()) {
                    mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
                    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    bool t1 = mIsForceGageRest;
                    uHuman* t2 = mpHuman;
                    u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                    if (t1) {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                    } else {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                    }
                    staminaRequestExternalUpdate(1u, 8, false);
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    bool t1 = mIsForceGageRest;
                    uHuman* t2 = mpHuman;
                    u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                    if (t1) {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                    } else {
                        nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                    }
                    staminaRequestExternalUpdate(1u, 8, false);
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1149u, true, 0u, -1.0f, 0.0f, 1.0f);
                bool t1 = mIsForceGageRest;
                uHuman* t2 = mpHuman;
                u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
                if (t1) {
                    nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 1, 0, -1, MtVector3::Zero);
                } else {
                    nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x10000000000000ul, 4u, 0, 0, -1, MtVector3::Zero);
                }
                staminaRequestExternalUpdate(1u, 8, false);
            }
        }
    }
    mIsHoming = false;
}

void cJob05Custom05::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000);
    mMoveDis += mpHuman->mMoveVelocity.length() * mpHuman->getDeltaTime();
    if (mpHuman->isMaster()) {
        if (!mIsHoming) {
            if (!mpHuman->mpRotateCtrl->isBusy()) {
                mIsHoming = true;
            }
        } else {
            f32 speed = mpHuman->getJobAdjustParam(48);
            f32 angle = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
            mpHuman->mpRotateCtrl->setFinalAngleY(angle, speed * 0.0174532942f);
        }
    }
    switch (mRno) {
    case 0:
        if (mMoveDis > mMoveDisMin) {
            actionWorkFlag_On();
            mRno++;
        }
        break;
    case 1:
        if (mMoveDis > mMoveDisMax) {
            if (mIsForceGageRest) {
                setEndAction(nHuman::ACT_JOB05_CUSTOM05_END_FORCE);
            } else {
                setEndAction(nHuman::ACT_JOB05_CUSTOM05_END);
            }
            endActionNoSend();
        }
        break;
    }
}

void cJob05Custom05::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom05_End::MyDTI::newInstance() const {
    return new (16u) cJob05Custom05_End;
}

void cJob05Custom05_End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4110u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mIsForceGageRest = false;
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam();
    if (pActParam != nullptr) {
        const u32 t0 = pActParam->mParam0;
        mIsForceGageRest = t0 != 0;
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>((t0 == 0) ? 1150 : 1152), true, 0u, -1.0f, 0.0f, 1.0f);
        bool t1 = mIsForceGageRest;
        uHuman* t2 = mpHuman;
        u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
        if (t1) {
            nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x20000000000000ul, 4u, 3, 0, -1, MtVector3::Zero);
        } else {
            nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x20000000000000ul, 4u, 2, 0, -1, MtVector3::Zero);
        }
    } else {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(!mIsForceGageRest ? 1150 : 1152), true, 0u, -1.0f, 0.0f, 1.0f);
        bool t1 = mIsForceGageRest;
        uHuman* t2 = mpHuman;
        u32 t3 = t2->getCustomEffectEpvIndex(mCustomSkillID);
        if (t1) {
            nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x20000000000000ul, 4u, 3, 0, -1, MtVector3::Zero);
        } else {
            nHumanActUtility::reqSetSynchronizeEffect(t2, t3, 0x20000000000000ul, 4u, 2, 0, -1, MtVector3::Zero);
        }
    }
}

void cJob05Custom05_End::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05Custom05_End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom06_Shot::MyDTI::newInstance() const {
    return new (16u) cJob05Custom06_Shot;
}

void cJob05Custom06_Shot::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4114u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    bool t0 = isCustomSKillBuildUp();
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(t0) | 1154), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05Custom06_Shot::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05Custom06_Shot::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom07_Shot::MyDTI::newInstance() const {
    return new (16u) cJob05Custom07_Shot;
}

void cJob05Custom07_Shot::init() {
    this->cHumanActBase::init();
    getCustomSkillIDAndLevelFromActNo(4116u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1134u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->mpJob05 == nullptr) {
        return;
    }
    if (!mpHuman->mpJob05->isActive()) {
        return;
    }
    f32 timer = mpHuman->getJobAdjustParam(static_cast<u32>(mSkillLv + 35));
    mpHuman->mpJob05->setupSaintWall(mSkillLv, timer);
}

void cJob05Custom07_Shot::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05Custom07_Shot::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Chant::MyDTI::newInstance() const {
    return new (16u) cJob05Chant;
}

void cJob05Chant::preInit() {
    this->cAction::preInit();
}

void cJob05Chant::init() {
    this->cHmMagicChantCustomBegin::init();
}

void cJob05Chant::move() {
    this->cHmMagicChantCustomBegin::move();
}

void cJob05Chant::final() {
    this->cHmMagicChantCustomBegin::final();
    resetCstmResource();
}

MtObject* cJob05CustomAnchorLoopBase::MyDTI::newInstance() const {
    return new (16u) cJob05CustomAnchorLoopBase;
}

void cJob05CustomAnchorLoopBase::updateSpeedAndQuat() {
    f32 angle = 0.0f;
    if (mpHuman->isMyPlayer()) {
        cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
        angle = moveInfo.relativeAngle;
        const u32 type = 15;
        updateFinalQuatAndVelocity(mWalkSpeed, type);
    } else if (mpModel->isMaster()) {
        cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
        angle = moveInfo.relativeAngle;
        uDDOModel* pTarget = mpModel->getTarget();
        if (pTarget == nullptr) {
            return;
        }
        MtVector3 moveDir = moveInfo.dir;
        mpModel->mVelocity = moveDir * mWalkSpeed;
    } else {
        uDDOModel* pTarget = nullptr;
        if (mCustomSkillID == nHuman::CUSTOM_SKILL_ID_08) {
            pTarget = mpModel->getTarget();
        } else if (mCustomSkillID == nHuman::CUSTOM_SKILL_ID_12) {
            pTarget = mpHuman->getClimbEnemy();
        }
        if (pTarget == nullptr) {
            return;
        }
        MtVector3 goalPos = mpHuman->getContextInterface().getNetPos();
        MtVector3 curDir = mpModel->getFinalQuat().getDirection();
        MtVector3 moveDir = (goalPos - mpHuman->mPos).normalize();
        angle = nDDOMath::calcAngleSign(curDir, moveDir, MtVector3::AxisY);
        mpModel->mVelocity = moveDir * mWalkSpeed;
    }
    u32 motNo = selectMoveMot(angle);
    if (motNo != mpModel->getMotionNo(MOT_BASE)) {
        mpModel->setDDOMotion(motNo, false, 1, -1.0f, 0.0f, 1.0f);
    }
}

MtObject* cJob05Custom08_Pre::MyDTI::newInstance() const {
    return new (16u) cJob05Custom08_Pre;
}

void cJob05Custom08_Pre::init() {
    this->cHmMagicChantCustomPreShot::init();
}

void cJob05Custom08_Pre::move() {
    this->cHmMagicChantCustomPreShot::move();
}

void cJob05Custom08_Pre::final() {
    this->cHmMagicChantCustomPreShot::final();
    resetCstmResource();
}

MtObject* cJob05Custom08_Shot::MyDTI::newInstance() const {
    return new (16u) cJob05Custom08_Shot;
}

void cJob05Custom08_Shot::init() {
    this->cHmMagicChantCustomShot::init();
    setEndAction(4123u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mStaminaStep = 0;
    bool t0 = isCustomSKillBuildUp();
    uHuman* t1 = mpHuman;
    u32 t2 = t1->getCustomEffectEpvIndex(mCustomSkillID);
    if (t0) {
        nHumanActUtility::reqSetSynchronizeEffect(t1, t2, 0x10000000000000ul, 4u, 2, 1, -1, MtVector3::Zero);
    } else {
        nHumanActUtility::reqSetSynchronizeEffect(t1, t2, 0x10000000000000ul, 4u, 1, 1, -1, MtVector3::Zero);
    }
}

void cJob05Custom08_Shot::move() {
    this->cHmMagicChantCustomShot::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
    if (mStaminaStep == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            staminaRequestExternalUpdate(1u, 11, true);
            mStaminaStep = mStaminaStep + 1u;
            uDDOModel* t0 = mpModel->getTarget();
            if (t0 != nullptr) {
                if (t0->isEnable()) {
                    if (mpModel->isMaster()) {
                        setEndAction(4121u);
                        endActionNoSend();
                    }
                }
            }
        } else {
            uDDOModel* t0 = mpModel->getTarget();
            if (t0 != nullptr) {
                if (t0->isEnable()) {
                    if (mpModel->isMaster()) {
                        setEndAction(4121u);
                        endActionNoSend();
                    }
                }
            }
        }
    } else {
        uDDOModel* t0 = mpModel->getTarget();
        if (t0 != nullptr) {
            if (t0->isEnable()) {
                if (mpModel->isMaster()) {
                    setEndAction(4121u);
                    endActionNoSend();
                }
            }
        }
    }
}

void cJob05Custom08_Shot::final() {
    this->cHmMagicChantCustomShot::final();
    resetCstmResource();
}

MtObject* cJob05Custom08_CatchWait::MyDTI::newInstance() const {
    return new (16u) cJob05Custom08_CatchWait;
}

void cJob05Custom08_CatchWait::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4118u);
    setCstmResource(mCustomSkillID);
    setEndAction(4123u);
    mSyncTimer = 60.0f;
}

void cJob05Custom08_CatchWait::move() {
    this->cHumanCustomBase::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
    if (!mpModel->isMaster()) {
        return;
    }
    mSyncTimer = mSyncTimer - mpModel->mDeltaTime;
    if (0.0f >= mSyncTimer) {
        mSyncTimer = 0.0f;
        endAction();
    }
}

void cJob05Custom08_CatchWait::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom08_CatchSuccess::MyDTI::newInstance() const {
    return new (16u) cJob05Custom08_CatchSuccess;
}

void cJob05Custom08_CatchSuccess::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB05_CUSTOM08;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    s32 motionNo = nHuman::MOT_JOB05_BIND_ANCHOR_CATCH_SUCCESS;
    mpHuman->setDDOMotion(motionNo, true, 0, -1.0f, 0.0f, 1.0f);
    setEndAction(nHuman::ACT_JOB05_CUSTOM08_CATCH_LOOP);
    uDDOModel* pTarget = mpModel->getTarget();
    if (isCustomSKillBuildUp()) {
        nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x20000000000000, sEffectExt::EFC_END_TYPE_NONE, 2, 2, -1, MtVector3::Zero);
        nHumanActUtility::reqSetSynchronizeEffectToTarget(mpHuman, pTarget, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x40000000000000, sEffectExt::EFC_END_TYPE_NONE, 2, 5, -1, MtVector3::Zero);
    } else {
        nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x20000000000000, sEffectExt::EFC_END_TYPE_NONE, 1, 2, -1, MtVector3::Zero);
        nHumanActUtility::reqSetSynchronizeEffectToTarget(mpHuman, pTarget, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x40000000000000, sEffectExt::EFC_END_TYPE_NONE, 1, 5, -1, MtVector3::Zero);
    }
    if (mpHuman->mpJob05 != nullptr) {
        mpHuman->mpJob05->reqestSe_CS08_12_Init(nHuman::CUSTOM_SKILL_ID_08);
    }
}

void cJob05Custom08_CatchSuccess::move() {
    cHumanCustomBase::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000);
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000);
    staminaRequestExternalUpdate(nHuman::STMN_BANK_JOB, 3, true);
    if (mpHuman->isMaster()) {
        cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
        if (pPlInfo != nullptr) {
            if (pPlInfo->isStaminaEmpty()) {
                mpHuman->getActionRequestPtr()->setEndAction(0);
                endAction();
                return;
            }
        }
    }
    if (mpHuman->mpJob05 != nullptr) {
        mpHuman->mpJob05->reqestSe_CS08_12_Loop();
    }
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    if (isActionMotionEnd(MOT_BASE) && mpModel->isMaster()) {
        endAction();
    }
}

void cJob05Custom08_CatchSuccess::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom08_CatchFailed::MyDTI::newInstance() const {
    return new (16u) cJob05Custom08_CatchFailed;
}

void cJob05Custom08_CatchFailed::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4118u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1172u, true, 0u, -1.0f, 0.0f, 1.0f);
    bool t0 = isCustomSKillBuildUp();
    uHuman* t1 = mpHuman;
    u32 t2 = t1->getCustomEffectEpvIndex(mCustomSkillID);
    if (t0) {
        nHumanActUtility::reqSetSynchronizeEffect(t1, t2, 0x20000000000000ul, 4u, 2, 4, -1, MtVector3::Zero);
    } else {
        nHumanActUtility::reqSetSynchronizeEffect(t1, t2, 0x20000000000000ul, 4u, 1, 4, -1, MtVector3::Zero);
    }
}

void cJob05Custom08_CatchFailed::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    endAction();
}

void cJob05Custom08_CatchFailed::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom08_CatchLoop::MyDTI::newInstance() const {
    return new (16u) cJob05Custom08_CatchLoop;
}

void cJob05Custom08_CatchLoop::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4118u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mWaitMotNo = 1171;
    mWalkSpeed = mpHuman->getJobAdjustParam(27u);
    mStaminaID = 3;
    if (isCustomSKillBuildUp()) {
        mEffectiveRange = mpHuman->getJobAdjustParam(29u);
    } else {
        mEffectiveRange = mpHuman->getJobAdjustParam(28u);
    }
    mpHuman->setDDOMotion(MOT_BASE, mWaitMotNo, true, 0u, -1.0f, 0.0f, 1.0f);
    setEndAction(4125u);
    mMotNoF = 1173;
    mMotNoB = 1174;
    mMotNoL = 1176;
    mMotNoR = 1175;
}

void cJob05Custom08_CatchLoop::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 0x2001;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ULL);
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ULL);
    if (mpHuman->mpJob05 != nullptr) {
        mpHuman->mpJob05->reqestSe_CS08_12_Loop();
    }
    staminaRequestExternalUpdate(nHuman::STMN_BANK_JOB, mStaminaID, true);
    if (mpHuman->isMaster()) {
        cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
        if (pPlInfo != nullptr) {
            if (pPlInfo->isStaminaEmpty()) {
                mpHuman->getActionRequestPtr()->setEndAction(0);
                endAction();
                return;
            }
        }
    }
    if (mpHuman->isMaster()) {
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr && pTgt->isEnable()) {
            bool isInSide = nDDOMath::isInSide(mpModel->getPos(), pTgt->getPos(), mEffectiveRange, -1.0f);
            if (!isInSide) {
                endAction();
                return;
            }
        }
    }
    if (isMove()) {
        updateSpeedAndQuat();
    } else {
        mpModel->mVelocity = MtVector3::Zero;
        if (mWaitMotNo != mpModel->getMotionNo(MOT_BASE)) {
            mpModel->setDDOMotion(mWaitMotNo, false, 1, -1.0f, 0.0f, 1.0f);
        }
    }
    uDDOModel* pTag = mpHuman->getTarget();
    if (pTag != nullptr) {
        MtVector3 vec = pTag->getWorldPos() - mpHuman->getWorldPos();
        vec.y = 0.0f;
        if (vec.length() > 0.001f) {
            vec = vec.normalizeFast();
            mpHuman->mpRotateCtrl->setFinalDir(vec, 0.17453295f);
        }
    }
}

void cJob05Custom08_CatchLoop::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom08_CatchEnd::MyDTI::newInstance() const {
    return new (16u) cJob05Custom08_CatchEnd;
}

void cJob05Custom08_CatchEnd::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4118u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1177u, true, 0u, -1.0f, 0.0f, 1.0f);
    bool t0 = isCustomSKillBuildUp();
    uHuman* t1 = mpHuman;
    u32 t2 = t1->getCustomEffectEpvIndex(mCustomSkillID);
    if (t0) {
        nHumanActUtility::reqSetSynchronizeEffect(t1, t2, 0x10000000000000ul, 4u, 2, 3, -1, MtVector3::Zero);
        rSoundRequest* pRes = mpHuman->getCstmMotionSe(mCustomSkillID);
        if (pRes != nullptr) {
            if (isCustomSKillBuildUp()) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 231u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 150);
            } else {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 131u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 150);
            }
        }
    } else {
        nHumanActUtility::reqSetSynchronizeEffect(t1, t2, 0x10000000000000ul, 4u, 1, 3, -1, MtVector3::Zero);
        rSoundRequest* pRes = mpHuman->getCstmMotionSe(mCustomSkillID);
        if (pRes != nullptr) {
            if (isCustomSKillBuildUp()) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 231u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 150);
            } else {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 131u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 150);
            }
        }
    }
}

void cJob05Custom08_CatchEnd::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    endAction();
}

void cJob05Custom08_CatchEnd::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom10::MyDTI::newInstance() const {
    return new (16u) cJob05Custom10;
}

void cJob05Custom10::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4130u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1164u, true, 0u, -1.0f, 0.0f, 1.0f);
    f32 t0 = mpHuman->getJobAdjustParam(63u);
    mWaitTimerMin = 30.0f * t0;
    if (static_cast<int>(mSkillLv) > 5) {
        f32 t1 = mpHuman->getJobAdjustParam(65u);
        mWaitTimer = 30.0f * t1;
        mJustTimer = mpHuman->getJobAdjustParam(66u);
        mpHuman->mpJob05->mIsCanStunShieldCounter = false;
        mIsForce = false;
        if (mpHuman->getActMgrPtr()->getActionNo() == 4131) {
            mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
            mIsForce = true;
            uHuman* t3 = mpHuman;
            nHumanActUtility::reqSetSynchronizeEffect(t3, t3->getCustomEffectEpvIndex(mCustomSkillID), 0x40000000000000ul, 1u, 1, 1, -1, MtVector3::Zero);
        } else {
            bool t2 = mIsForce;
            uHuman* t3 = mpHuman;
            nHumanActUtility::reqSetSynchronizeEffect(t3, t3->getCustomEffectEpvIndex(mCustomSkillID), 0x40000000000000ul, 1u, 1, t2, -1, MtVector3::Zero);
        }
    } else {
        f32 t1 = mpHuman->getJobAdjustParam(64u);
        mWaitTimer = 30.0f * t1;
        mJustTimer = mpHuman->getJobAdjustParam(66u);
        mpHuman->mpJob05->mIsCanStunShieldCounter = false;
        mIsForce = false;
        if (mpHuman->getActMgrPtr()->getActionNo() == 4131) {
            mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
            mIsForce = true;
            uHuman* t3 = mpHuman;
            nHumanActUtility::reqSetSynchronizeEffect(t3, t3->getCustomEffectEpvIndex(mCustomSkillID), 0x40000000000000ul, 1u, 1, 1, -1, MtVector3::Zero);
        } else {
            bool t2 = mIsForce;
            uHuman* t3 = mpHuman;
            nHumanActUtility::reqSetSynchronizeEffect(t3, t3->getCustomEffectEpvIndex(mCustomSkillID), 0x40000000000000ul, 1u, 1, t2, -1, MtVector3::Zero);
        }
    }
    nHumanActUtility::setInvincibleTime(*mpHuman, 0.0f, false);
}

void cJob05Custom10::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
    if (mpHuman->isMaster()) {
        if (mpHuman->mpJob05->isCanStunShieldCounter()) {
            if (mIsForce) {
                if (mJustTimer > 0.0f) {
                    requestAction(4136u);
                } else {
                    requestAction(4135u);
                }
            } else {
                if (mJustTimer > 0.0f) {
                    requestAction(4134u);
                } else {
                    requestAction(4133u);
                }
            }
        } else {
            if (0.0f >= mWaitTimerMin) {
                actionWorkFlag_On();
            }
            if (0.0f >= mWaitTimer) {
                requestAction(4132u);
                f32 t0 = mpHuman->getDeltaTime();
                mWaitTimerMin = mWaitTimerMin - t0;
                mWaitTimer = mWaitTimer - t0;
                mJustTimer = mJustTimer - t0;
            } else {
                f32 t0 = mpHuman->getDeltaTime();
                mWaitTimerMin = mWaitTimerMin - t0;
                mWaitTimer = mWaitTimer - t0;
                mJustTimer = mJustTimer - t0;
            }
        }
    } else {
        if (0.0f >= mWaitTimerMin) {
            actionWorkFlag_On();
        }
        if (0.0f >= mWaitTimer) {
            requestAction(4132u);
            f32 t0 = mpHuman->getDeltaTime();
            mWaitTimerMin = mWaitTimerMin - t0;
            mWaitTimer = mWaitTimer - t0;
            mJustTimer = mJustTimer - t0;
        } else {
            f32 t0 = mpHuman->getDeltaTime();
            mWaitTimerMin = mWaitTimerMin - t0;
            mWaitTimer = mWaitTimer - t0;
            mJustTimer = mJustTimer - t0;
        }
    }
}

void cJob05Custom10::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom10Failed::MyDTI::newInstance() const {
    return new (16u) cJob05Custom10Failed;
}

void cJob05Custom10Failed::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4130u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1165u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05Custom10Failed::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05Custom10Failed::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom10Success::MyDTI::newInstance() const {
    return new (16u) cJob05Custom10Success;
}

void cJob05Custom10Success::init() {
    this->cHumanCustomBase::init();
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        getCustomSkillIDAndLevelFromActNo(4130u);
        setCstmResource(mCustomSkillID);
        mpHuman->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
        u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
        if (ActNo != 4136) {
            if (ActNo != 4134) {
                sSound* t9 = sSound::getInstance();
                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
            } else {
                if (mpHuman->mpEquip == nullptr) {
                    mpHuman->requestJustEffect();
                    sSound* t9 = sSound::getInstance();
                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                } else {
                    uWeapon* t5 = mpHuman->mpEquip->getWeapon(0u);
                    if (t5 == nullptr) {
                        uWeapon* t6 = mpHuman->mpEquip->getWeapon(1u);
                        if (t6 == nullptr) {
                            uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                            if (t7 == nullptr) {
                                uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                if (t8 == nullptr) {
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t8->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t7->requestOutline(20u);
                                uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                if (t8 == nullptr) {
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t8->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        } else {
                            t6->requestOutline(20u);
                            uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                            if (t7 == nullptr) {
                                uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                if (t8 == nullptr) {
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t8->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t7->requestOutline(20u);
                                uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                if (t8 == nullptr) {
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t8->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        }
                    } else {
                        t5->requestOutline(20u);
                        uWeapon* t6 = mpHuman->mpEquip->getWeapon(1u);
                        if (t6 == nullptr) {
                            uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                            if (t7 == nullptr) {
                                uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                if (t8 == nullptr) {
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t8->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t7->requestOutline(20u);
                                uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                if (t8 == nullptr) {
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t8->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        } else {
                            t6->requestOutline(20u);
                            uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                            if (t7 == nullptr) {
                                uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                if (t8 == nullptr) {
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t8->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t7->requestOutline(20u);
                                uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                if (t8 == nullptr) {
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t8->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (mpHuman->mpEquip == nullptr) {
                mpHuman->requestOutline(20u);
                mpHuman->requestJustEffect();
                sSound* t9 = sSound::getInstance();
                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
            } else {
                uWeapon* t1 = mpHuman->mpEquip->getWeapon(0u);
                if (t1 == nullptr) {
                    uWeapon* t2 = mpHuman->mpEquip->getWeapon(1u);
                    if (t2 == nullptr) {
                        uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                        if (t3 == nullptr) {
                            uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                            if (t4 == nullptr) {
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            } else {
                                t4->requestOutline(20u);
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            }
                        } else {
                            t3->requestOutline(20u);
                            uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                            if (t4 == nullptr) {
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            } else {
                                t4->requestOutline(20u);
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            }
                        }
                    } else {
                        t2->requestOutline(20u);
                        uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                        if (t3 == nullptr) {
                            uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                            if (t4 == nullptr) {
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            } else {
                                t4->requestOutline(20u);
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            }
                        } else {
                            t3->requestOutline(20u);
                            uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                            if (t4 == nullptr) {
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            } else {
                                t4->requestOutline(20u);
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            }
                        }
                    }
                } else {
                    t1->requestOutline(20u);
                    uWeapon* t2 = mpHuman->mpEquip->getWeapon(1u);
                    if (t2 == nullptr) {
                        uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                        if (t3 == nullptr) {
                            uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                            if (t4 == nullptr) {
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            } else {
                                t4->requestOutline(20u);
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            }
                        } else {
                            t3->requestOutline(20u);
                            uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                            if (t4 == nullptr) {
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            } else {
                                t4->requestOutline(20u);
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            }
                        }
                    } else {
                        t2->requestOutline(20u);
                        uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                        if (t3 == nullptr) {
                            uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                            if (t4 == nullptr) {
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            } else {
                                t4->requestOutline(20u);
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            }
                        } else {
                            t3->requestOutline(20u);
                            uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                            if (t4 == nullptr) {
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            } else {
                                t4->requestOutline(20u);
                                mpHuman->requestOutline(20u);
                                mpHuman->requestJustEffect();
                                sSound* t9 = sSound::getInstance();
                                rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (!t0->uDDOModel::mIsPlayer) {
            getCustomSkillIDAndLevelFromActNo(4130u);
            setCstmResource(mCustomSkillID);
            mpHuman->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
            u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
            if (ActNo != 4136) {
                if (ActNo != 4134) {
                    sSound* t9 = sSound::getInstance();
                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                } else {
                    if (mpHuman->mpEquip == nullptr) {
                        mpHuman->requestJustEffect();
                        sSound* t9 = sSound::getInstance();
                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                    } else {
                        uWeapon* t5 = mpHuman->mpEquip->getWeapon(0u);
                        if (t5 == nullptr) {
                            uWeapon* t6 = mpHuman->mpEquip->getWeapon(1u);
                            if (t6 == nullptr) {
                                uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                                if (t7 == nullptr) {
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                } else {
                                    t7->requestOutline(20u);
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                }
                            } else {
                                t6->requestOutline(20u);
                                uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                                if (t7 == nullptr) {
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                } else {
                                    t7->requestOutline(20u);
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                }
                            }
                        } else {
                            t5->requestOutline(20u);
                            uWeapon* t6 = mpHuman->mpEquip->getWeapon(1u);
                            if (t6 == nullptr) {
                                uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                                if (t7 == nullptr) {
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                } else {
                                    t7->requestOutline(20u);
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                }
                            } else {
                                t6->requestOutline(20u);
                                uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                                if (t7 == nullptr) {
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                } else {
                                    t7->requestOutline(20u);
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpHuman->mpEquip == nullptr) {
                    mpHuman->requestOutline(20u);
                    mpHuman->requestJustEffect();
                    sSound* t9 = sSound::getInstance();
                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                } else {
                    uWeapon* t1 = mpHuman->mpEquip->getWeapon(0u);
                    if (t1 == nullptr) {
                        uWeapon* t2 = mpHuman->mpEquip->getWeapon(1u);
                        if (t2 == nullptr) {
                            uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                            if (t3 == nullptr) {
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t3->requestOutline(20u);
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        } else {
                            t2->requestOutline(20u);
                            uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                            if (t3 == nullptr) {
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t3->requestOutline(20u);
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        }
                    } else {
                        t1->requestOutline(20u);
                        uWeapon* t2 = mpHuman->mpEquip->getWeapon(1u);
                        if (t2 == nullptr) {
                            uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                            if (t3 == nullptr) {
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t3->requestOutline(20u);
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        } else {
                            t2->requestOutline(20u);
                            uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                            if (t3 == nullptr) {
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t3->requestOutline(20u);
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            mpHuman->requestOutline(29u);
            getCustomSkillIDAndLevelFromActNo(4130u);
            setCstmResource(mCustomSkillID);
            mpHuman->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
            u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
            if (ActNo != 4136) {
                if (ActNo != 4134) {
                    sSound* t9 = sSound::getInstance();
                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                } else {
                    if (mpHuman->mpEquip == nullptr) {
                        mpHuman->requestJustEffect();
                        sSound* t9 = sSound::getInstance();
                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                    } else {
                        uWeapon* t5 = mpHuman->mpEquip->getWeapon(0u);
                        if (t5 == nullptr) {
                            uWeapon* t6 = mpHuman->mpEquip->getWeapon(1u);
                            if (t6 == nullptr) {
                                uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                                if (t7 == nullptr) {
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                } else {
                                    t7->requestOutline(20u);
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                }
                            } else {
                                t6->requestOutline(20u);
                                uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                                if (t7 == nullptr) {
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                } else {
                                    t7->requestOutline(20u);
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                }
                            }
                        } else {
                            t5->requestOutline(20u);
                            uWeapon* t6 = mpHuman->mpEquip->getWeapon(1u);
                            if (t6 == nullptr) {
                                uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                                if (t7 == nullptr) {
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                } else {
                                    t7->requestOutline(20u);
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                }
                            } else {
                                t6->requestOutline(20u);
                                uWeapon* t7 = mpHuman->mpEquip->getWeapon(2u);
                                if (t7 == nullptr) {
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                } else {
                                    t7->requestOutline(20u);
                                    uWeapon* t8 = mpHuman->mpEquip->getWeapon(3u);
                                    if (t8 == nullptr) {
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    } else {
                                        t8->requestOutline(20u);
                                        mpHuman->requestJustEffect();
                                        sSound* t9 = sSound::getInstance();
                                        rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                        static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpHuman->mpEquip == nullptr) {
                    mpHuman->requestOutline(20u);
                    mpHuman->requestJustEffect();
                    sSound* t9 = sSound::getInstance();
                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                } else {
                    uWeapon* t1 = mpHuman->mpEquip->getWeapon(0u);
                    if (t1 == nullptr) {
                        uWeapon* t2 = mpHuman->mpEquip->getWeapon(1u);
                        if (t2 == nullptr) {
                            uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                            if (t3 == nullptr) {
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t3->requestOutline(20u);
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        } else {
                            t2->requestOutline(20u);
                            uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                            if (t3 == nullptr) {
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t3->requestOutline(20u);
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        }
                    } else {
                        t1->requestOutline(20u);
                        uWeapon* t2 = mpHuman->mpEquip->getWeapon(1u);
                        if (t2 == nullptr) {
                            uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                            if (t3 == nullptr) {
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t3->requestOutline(20u);
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        } else {
                            t2->requestOutline(20u);
                            uWeapon* t3 = mpHuman->mpEquip->getWeapon(2u);
                            if (t3 == nullptr) {
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            } else {
                                t3->requestOutline(20u);
                                uWeapon* t4 = mpHuman->mpEquip->getWeapon(3u);
                                if (t4 == nullptr) {
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                } else {
                                    t4->requestOutline(20u);
                                    mpHuman->requestOutline(20u);
                                    mpHuman->requestJustEffect();
                                    sSound* t9 = sSound::getInstance();
                                    rSoundRequest* t10 = mpHuman->mpMotionSe->getRequest(3u);
                                    static_cast<sSoundExt*>(t9)->requestSeEx(t10, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 151);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void cJob05Custom10Success::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05Custom10Success::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom11Pre::MyDTI::newInstance() const {
    return new (16u) cJob05Custom11Pre;
}

void cJob05Custom11Pre::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB05_CUSTOM11;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    rEffectProvider* pEPV = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, -1);
    s32 effectIndex = 0;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        effectIndex = 1;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEPV, effectIndex, 0, param, mpHuman);
    mpHuman->setDDOMotion(nHuman::MOT_JOB05_CS11_SHOT_LOOP, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
}

void cJob05Custom11Pre::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        requestAction(4139u);
    }
}

void cJob05Custom11Pre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom11Shot::MyDTI::newInstance() const {
    return new (16u) cJob05Custom11Shot;
}

void cJob05Custom11Shot::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB05_CUSTOM11;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mIsConst = true;
    info.mConstUId = mpHuman->getUnitParam();
    info.mConstJoint = 0;
    info.mDirection = mpHuman->mQuat.getDirection().normalizeFast();
    info.mShotGroup = 12;
    if (mSkillLv > nHuman::HM_SKILL_LV_05) {
        info.mShotIndex = 1;
    } else {
        info.mShotIndex = 0;
    }
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    uDDOModel* pWep = mpHuman->mpEquip->getWeapon(cpEquip::WEAPON_MAIN);
    s32 EffIndex = 0;
    s32 EffElement = 2;
    if (mSkillLv > nHuman::HM_SKILL_LV_05) {
        EffIndex = 1;
    }
    nHumanActUtility::reqSetSynchronizeEffectToTarget(
        mpHuman,
        pWep,
        mpHuman->getCustomEffectEpvIndex(mCustomSkillID),
        0x40000000000000ULL,
        1,
        EffIndex,
        EffElement,
        1,
        MtVector3::Zero);
    mTimer = mpHuman->getJobAdjustParam(72) * 30.0f;
    mStaminaRate = 1.0f;
    mpHuman->setDDOMotion(nHuman::MOT_JOB05_CS11_SHOT_LOOP, false, 0, -1.0f, 15.0f, 1.0f);
}

void cJob05Custom11Shot::move() {
    this->cHumanCustomBase::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (0.0f >= mTimer) {
        cContextPlayerInfo* pContext = mpHuman->getContextPlayerInfo();
        if (pContext != nullptr) {
            if (0.0f >= pContext->mBaseInfo.mStamina_pri) {
                requestAction(0u);
            } else {
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 21u, static_cast<u32>(mSkillLv), false);
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mStaminaRate;
                f32 t0 = mpHuman->getJobAdjustParam(73u);
                mStaminaRate = mStaminaRate + t0;
            }
        } else {
            requestAction(0u);
        }
    } else {
        mTimer = mTimer - mpHuman->mDeltaTime;
    }
}

void cJob05Custom11Shot::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom11End::MyDTI::newInstance() const {
    return new (16u) cJob05Custom11End;
}

void cJob05Custom11End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4137u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1145u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05Custom11End::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05Custom11End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom12Pre::MyDTI::newInstance() const {
    return new (16u) cJob05Custom12Pre;
}

void cJob05Custom12Pre::init() {
    this->cHmMagicChantCustomPreShot::init();
}

void cJob05Custom12Pre::move() {
    this->cHmMagicChantCustomPreShot::move();
}

void cJob05Custom12Pre::final() {
    this->cHmMagicChantCustomPreShot::final();
}

MtObject* cJob05Custom12Shot::MyDTI::newInstance() const {
    return new (16u) cJob05Custom12Shot;
}

void cJob05Custom12Shot::init() {
    cHmMagicChantCustomShot::init();
    setEndAction(nHuman::ACT_JOB05_CUSTOM12_FAILED);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mStaminaStep = 0;
    if (isCustomSKillBuildUp()) {
        nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x10000000000000, sEffectExt::EFC_END_TYPE_NONE, 1, 1, nHuman::JOINT_RIGHT_CONST, MtVector3(0.0f, 0.0f, 40.0f));
    } else {
        nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x10000000000000, sEffectExt::EFC_END_TYPE_NONE, 0, 1, nHuman::JOINT_RIGHT_CONST, MtVector3(0.0f, 0.0f, 40.0f));
    }
    mpHuman->mpJob05->clearForceAnchorSuccess();
}

void cJob05Custom12Shot::move() {
    this->cHmMagicChantCustomShot::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
    if (mStaminaStep == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            staminaRequestExternalUpdate(1u, 20, true);
            mStaminaStep = mStaminaStep + 1u;
        }
    }
    if (!mpHuman->mpJob05->isForceAnchorSuccess()) {
        return;
    }
    requestAction(4145u);
}

void cJob05Custom12Shot::final() {
    this->cHmMagicChantCustomShot::final();
    mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 1u;
}

MtObject* cJob05Custom12Failed::MyDTI::newInstance() const {
    return new (16u) cJob05Custom12Failed;
}

void cJob05Custom12Failed::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4141u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1172u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05Custom12Failed::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05Custom12Failed::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom12Success::MyDTI::newInstance() const {
    return new (16u) cJob05Custom12Success;
}

void cJob05Custom12Success::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB05_CUSTOM12;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB05_FORCE_ANCHOR_CATCH_SUCCESS, true, 0, -1.0f, 0.0f, 1.0f);
    uDDOModel* pTarget = mpHuman->getClimbEnemy();
    s32 TargetJntNo = mpHuman->getClimbJointNo();
    s32 CatchEffectIndex;
    s32 CatchEffectElement;
    s32 CaughtEffectIndex;
    s32 CaughtEffectElement;
    if (isCustomSKillBuildUp()) {
        CatchEffectIndex = 1;
        CatchEffectElement = 2;
        CaughtEffectIndex = 1;
        CaughtEffectElement = 5;
    } else {
        CatchEffectIndex = 0;
        CatchEffectElement = 2;
        CaughtEffectIndex = 0;
        CaughtEffectElement = 5;
    }
    nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x20000000000000, sEffectExt::EFC_END_TYPE_NONE, CatchEffectIndex, CatchEffectElement, nHuman::JOINT_RIGHT_CONST, MtVector3::Zero);
    nHumanActUtility::reqSetSynchronizeEffectToTarget(mpHuman, pTarget, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x40000000000000, sEffectExt::EFC_END_TYPE_NONE, CaughtEffectIndex, CaughtEffectElement, TargetJntNo, MtVector3::Zero);
    mpHuman->mpJob05->reqestSe_CS08_12_Init(nHuman::CUSTOM_SKILL_ID_12);
}

void cJob05Custom12Success::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000);
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000);
    staminaRequestExternalUpdate(nHuman::STMN_BANK_JOB, 19, true);
    if (mpHuman->isMaster()) {
        cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
        if (pPlInfo != nullptr) {
            if (pPlInfo->isStaminaEmpty()) {
                mpHuman->getActionRequestPtr()->setEndAction(0);
                endAction();
                return;
            }
        }
    }
    if (mpHuman->isMaster()) {
        f32 range;
        if (isCustomSKillBuildUp()) {
            range = mpHuman->getJobAdjustParam(71);
        } else {
            range = mpHuman->getJobAdjustParam(70);
        }
        uDDOModel* pTgt = mpHuman->getClimbEnemy();
        s32 TgtJntNo = mpHuman->getClimbJointNo();
        if (pTgt != nullptr && pTgt->isEnable()) {
            bool isInSide = nDDOMath::isInSide(mpModel->getPos(), pTgt->getWorldMatrix(TgtJntNo).pos(), range, -1.0f);
            if (!isInSide) {
                endAction();
                return;
            }
            if (pTgt->isDead()) {
                endAction();
                return;
            }
        }
    }
    if (mpHuman->mpJob05 != nullptr) {
        f32 value = mpHuman->getJobAdjustParam(69);
        mpHuman->mpJob05->addGuardCharge(value * mpHuman->getDeltaTime(), false);
    }
    mpHuman->mpJob05->reqestSe_CS08_12_Loop();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cJob05Custom12Success::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom12Loop::MyDTI::newInstance() const {
    return new (16u) cJob05Custom12Loop;
}

void cJob05Custom12Loop::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4141u);
    setCstmResource(mCustomSkillID);
    mWaitMotNo = 1171;
    mWalkSpeed = mpHuman->getJobAdjustParam(27u);
    mStaminaID = 19;
    if (isCustomSKillBuildUp()) {
        mEffectiveRange = mpHuman->getJobAdjustParam(71u);
    } else {
        mEffectiveRange = mpHuman->getJobAdjustParam(70u);
    }
    mpHuman->setDDOMotion(MOT_BASE, mWaitMotNo, true, 0u, -1.0f, 0.0f, 1.0f);
    setEndAction(4147u);
    mMotNoF = 1173;
    mMotNoB = 1174;
    mMotNoL = 1176;
    mMotNoR = 1175;
}

void cJob05Custom12Loop::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 0x2001ul;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
    staminaRequestExternalUpdate(nHuman::STMN_BANK_JOB, mStaminaID, true);
    if (mpHuman->isMaster()) {
        cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
        if (pPlInfo != nullptr) {
            if (pPlInfo->isStaminaEmpty()) {
                mpHuman->getActionRequestPtr()->setEndAction(0u);
                endAction();
                return;
            }
        }
    }
    if (mpHuman->isMaster()) {
        uDDOModel* pTgt = mpHuman->getClimbEnemy();
        s32 TgtJntNo = mpHuman->getClimbJointNo();
        if (pTgt != nullptr && pTgt->isEnable()) {
            bool isInSide = nDDOMath::isInSide(mpModel->getPos(), pTgt->getWorldMatrix(TgtJntNo).pos(), mEffectiveRange, -1.0f);
            if (!isInSide || pTgt->isDead()) {
                endAction();
                return;
            }
        }
    }
    if (mpHuman->mpJob05 != nullptr) {
        f32 value = mpHuman->getJobAdjustParam(0x45u);
        mpHuman->mpJob05->addGuardCharge(value * mpHuman->getDeltaTime(), false);
    }
    if (isMove()) {
        updateSpeedAndQuat();
    } else {
        mpModel->mVelocity = MtVector3::Zero;
        if (mWaitMotNo != mpModel->getMotionNo(MOT_BASE)) {
            mpModel->setDDOMotion(mWaitMotNo, false, 1u, -1.0f, 0.0f, 1.0f);
        }
    }
    mpHuman->mpJob05->reqestSe_CS08_12_Loop();
    uDDOModel* pTag = mpHuman->getClimbEnemy();
    if (pTag != nullptr) {
        MtVector3 vec = pTag->getWorldPos() - mpHuman->getWorldPos();
        vec.y = 0.0f;
        if (vec.length() > 0.001f) {
            vec = vec.normalizeFast();
            mpHuman->mpRotateCtrl->setFinalDir(vec, 0.17453295f);
        }
    }
}

void cJob05Custom12Loop::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom12End::MyDTI::newInstance() const {
    return new (16u) cJob05Custom12End;
}

void cJob05Custom12End::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB05_CUSTOM12;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB05_FORCE_ANCHOR_END, true, 0, -1.0f, 0.0f, 1.0f);
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, nHuman::JOINT_RIGHT_CONST);
    if (isCustomSKillBuildUp()) {
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 3, param, mpHuman);
    } else {
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 3, param, mpHuman);
    }
}

void cJob05Custom12End::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob05Custom12End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom13::MyDTI::newInstance() const {
    return new (16u) cJob05Custom13;
}

void cJob05Custom13::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4148u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1184u, true, 1u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
    mTurnAngle = 0.0f;
    mTurnSpeed = 0.0f;
    mTurnFrame = -1.0f;
}

__attribute__((weak)) void cJob05Custom13::move() {
    DDON_STUB("cJob05Custom13::move")
    /* stub */
}

void cJob05Custom13::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->mCnsTurnUpper.mEnable = false;
    mpHuman->mCnsTurnUpper.mRot.x = MtVector3::Zero.x;
    mpHuman->mCnsTurnUpper.mRot.y = MtVector3::Zero.y;
    mpHuman->mCnsTurnUpper.mRot.z = MtVector3::Zero.z;
    mpHuman->mCnsTurnUpper.mRot.pad_ = 0.0f;
    mpHuman->mCnsTurnUpper.mTurnSpeed = -1.0f;
}

MtObject* cJob05Custom13Attack::MyDTI::newInstance() const {
    return new (16u) cJob05Custom13Attack;
}

void cJob05Custom13Attack::preInit() {
    cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->isHuman()) {
        return;
    }
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    if (pHuman->mpJob05 == nullptr) {
        return;
    }
    f32 dist = pHuman->getComAdjustParam(4);
    f32 range = pHuman->getComAdjustParam(3);
    f32 limit = pHuman->getJobAdjustParam(87);
    bool use_sp_camera = pHuman->mpJob05->isCS13UseSpCamera();
    if (!mpModel->isPlayer()) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpModel->getInputPtr() == nullptr) {
        return;
    }
    range *= 0.0174532942f;
    limit *= 0.0174532942f;
    MtVector3 base_vec = nDDOMath::getVectorFromAngle(pHuman->getAngle().y);
    if (use_sp_camera) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            base_vec = pCamera->getTargetPos() - pCamera->getCameraPos();
        }
    }
    base_vec.y = 0.0f;
    MtVector3 now_angle = pHuman->getAngle();
    MtVector3 dir;
    if (use_sp_camera) {
        pHuman->setAngle(nDDOMath::calcXZAngle(MtVector3::Zero, base_vec));
    }
    if (mpModel->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
        cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpModel, cpLockOn::MODE_DEFAULT, dist, range, 0, 0.0f, nullptr);
        if (pLock != nullptr) {
            dir = pLock->mPos - mpModel->getWorldPos();
            if (use_sp_camera) {
                calcAngleLimit(dir, base_vec, limit);
            }
        } else {
            dir = mpModel->getInputPtr()->mMoveInfo.dir;
            if (use_sp_camera) {
                calcAngleLimit(dir, base_vec, limit);
            }
        }
    } else {
        cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpModel, cpLockOn::MODE_NEAREST, dist, -1.0f, 0, 0.0f, nullptr);
        if (pLock != nullptr) {
            dir = pLock->mPos - mpModel->getWorldPos();
            if (use_sp_camera) {
                calcAngleLimit(dir, base_vec, limit);
            }
        } else {
            dir = base_vec;
        }
    }
    if (use_sp_camera) {
        pHuman->setAngle(now_angle);
    }
    f32 ang_y = nDDOMath::getAngleFromVector(dir);
    pHuman->mpRotateCtrl->setFinalAngleY(ang_y, -1.0f);
}

void cJob05Custom13Attack::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB05_CUSTOM13;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mFlgAdv = false;
    u32 mot_no = nHuman::MOT_JOB05_CS13_ATTACK_FRONT;
    if (mpModel->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgAdv = pActParam->getParam1() == 1;
        }
    }
    if (mFlgAdv) {
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            mot_no = nHuman::MOT_JOB05_CS13_ATTACK_ALL_RANGE_LV_6;
        } else {
            mot_no = nHuman::MOT_JOB05_CS13_ATTACK_ALL_RANGE;
        }
    } else {
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            mot_no = nHuman::MOT_JOB05_CS13_ATTACK_FRONT_LV_6;
        } else {
            mot_no = nHuman::MOT_JOB05_CS13_ATTACK_FRONT;
        }
    }
    u32 act_no = mpActMgr->getActionNo();
    if (act_no == nHuman::ACT_JOB05_CUSTOM13_ATTACK_FRONT_FORCE || act_no == nHuman::ACT_JOB05_CUSTOM13_ATTACK_ALL_FORCE) {
        mpHuman->mpJob05->subGuardChargeStockSize(1.0f);
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x10000000000000, sEffectExt::EFC_END_TYPE_NONE, 1, 4, -1, MtVector3::Zero);
        } else {
            nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x10000000000000, sEffectExt::EFC_END_TYPE_NONE, 0, 4, -1, MtVector3::Zero);
        }
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(2), 101, mpHuman, mpHuman->getWorldPos());
    }
    mpHuman->setDDOMotion(mot_no, true, 0, -1.0f, 0.0f, 1.0f);
}

void cJob05Custom13Attack::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!mFlgAdv) {
        if (nHumanActUtility::cheakSequence(*mpHuman, 18u, 1u, MOT_BASE)) {
            mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob05Custom13Attack::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob05Custom13Cancel::MyDTI::newInstance() const {
    return new (16u) cJob05Custom13Cancel;
}

void cJob05Custom13Cancel::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4148u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1188u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob05Custom13Cancel::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob05Custom13Cancel::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

const MtDTI& cJob05GuardBase::getDTI() const {
    return cJob05GuardBase::DTI;
}

const MtDTI& cJob05GCBackStep::getDTI() const {
    return cJob05GCBackStep::DTI;
}

const MtDTI& cJob05Custom08_Shot::getDTI() const {
    return cJob05Custom08_Shot::DTI;
}

const MtDTI& cJob05Custom11Shot::getDTI() const {
    return cJob05Custom11Shot::DTI;
}

const MtDTI& cJob05Custom12Shot::getDTI() const {
    return cJob05Custom12Shot::DTI;
}

const MtDTI& cJob05AttackS::getDTI() const {
    return cJob05AttackS::DTI;
}

const MtDTI& cJob05AttackAirS::getDTI() const {
    return cJob05AttackAirS::DTI;
}

const MtDTI& cJob05ProvokeStart::getDTI() const {
    return cJob05ProvokeStart::DTI;
}

const MtDTI& cJob05ProvokeLoop00::getDTI() const {
    return cJob05ProvokeLoop00::DTI;
}

const MtDTI& cJob05ProvokeEnd00::getDTI() const {
    return cJob05ProvokeEnd00::DTI;
}

const MtDTI& cJob05ProvokeLoopAir::getDTI() const {
    return cJob05ProvokeLoopAir::DTI;
}

const MtDTI& cJob05ProvokeEndAir::getDTI() const {
    return cJob05ProvokeEndAir::DTI;
}

const MtDTI& cJob05GuardStart::getDTI() const {
    return cJob05GuardStart::DTI;
}

const MtDTI& cJob05GuardEnd::getDTI() const {
    return cJob05GuardEnd::DTI;
}

const MtDTI& cJob05GuardJump::getDTI() const {
    return cJob05GuardJump::DTI;
}

const MtDTI& cJob05GuardLand::getDTI() const {
    return cJob05GuardLand::DTI;
}

const MtDTI& cJob05Guard::getDTI() const {
    return cJob05Guard::DTI;
}

const MtDTI& cJob05GuardAirStart::getDTI() const {
    return cJob05GuardAirStart::DTI;
}

const MtDTI& cJob05GuardAir::getDTI() const {
    return cJob05GuardAir::DTI;
}

const MtDTI& cJob05GuardAirEnd::getDTI() const {
    return cJob05GuardAirEnd::DTI;
}

const MtDTI& cJob05GuardReaction::getDTI() const {
    return cJob05GuardReaction::DTI;
}

const MtDTI& cJob05GuardAirReaction::getDTI() const {
    return cJob05GuardAirReaction::DTI;
}

const MtDTI& cJob05GCHateAttackPre::getDTI() const {
    return cJob05GCHateAttackPre::DTI;
}

const MtDTI& cJob05GCHateAttack::getDTI() const {
    return cJob05GCHateAttack::DTI;
}

const MtDTI& cJob5ElementAttackPre::getDTI() const {
    return cJob5ElementAttackPre::DTI;
}

const MtDTI& cJob5ElementAttackAirPre::getDTI() const {
    return cJob5ElementAttackAirPre::DTI;
}

const MtDTI& cJob5ElementAttack::getDTI() const {
    return cJob5ElementAttack::DTI;
}

const MtDTI& cJob5ElementAttackAir::getDTI() const {
    return cJob5ElementAttackAir::DTI;
}

const MtDTI& cJob05ElementChangeLoop::getDTI() const {
    return cJob05ElementChangeLoop::DTI;
}

const MtDTI& cJob05ElementChangeAirLoop::getDTI() const {
    return cJob05ElementChangeAirLoop::DTI;
}

const MtDTI& cJob05ElementChangeEnd::getDTI() const {
    return cJob05ElementChangeEnd::DTI;
}

const MtDTI& cJob05EelementEnchantPre::getDTI() const {
    return cJob05EelementEnchantPre::DTI;
}

const MtDTI& cJob05EelementEnchantAirPre::getDTI() const {
    return cJob05EelementEnchantAirPre::DTI;
}

const MtDTI& cJob05EelementEnchant::getDTI() const {
    return cJob05EelementEnchant::DTI;
}

const MtDTI& cJob05EelementEnchantAir::getDTI() const {
    return cJob05EelementEnchantAir::DTI;
}

const MtDTI& cJob05ClimbEnemyAttackStart::getDTI() const {
    return cJob05ClimbEnemyAttackStart::DTI;
}

const MtDTI& cJob05ClimbEnemyAttackLoop::getDTI() const {
    return cJob05ClimbEnemyAttackLoop::DTI;
}

const MtDTI& cJob05ClimbEnemyAttackEnd::getDTI() const {
    return cJob05ClimbEnemyAttackEnd::DTI;
}

const MtDTI& cJob05ElementalGuard::getDTI() const {
    return cJob05ElementalGuard::DTI;
}

const MtDTI& cJob05Custom02_Pre::getDTI() const {
    return cJob05Custom02_Pre::DTI;
}

const MtDTI& cJob05Custom02_Shot::getDTI() const {
    return cJob05Custom02_Shot::DTI;
}

const MtDTI& cJob05LightBase::getDTI() const {
    return cJob05LightBase::DTI;
}

const MtDTI& cJob05LightBase_Loop::getDTI() const {
    return cJob05LightBase_Loop::DTI;
}

const MtDTI& cJob05LightBase_End::getDTI() const {
    return cJob05LightBase_End::DTI;
}

const MtDTI& cJob05Custom09_Loop::getDTI() const {
    return cJob05Custom09_Loop::DTI;
}

const MtDTI& cJob05Custom05::getDTI() const {
    return cJob05Custom05::DTI;
}

const MtDTI& cJob05Custom05_End::getDTI() const {
    return cJob05Custom05_End::DTI;
}

const MtDTI& cJob05Custom06_Shot::getDTI() const {
    return cJob05Custom06_Shot::DTI;
}

const MtDTI& cJob05Custom07_Shot::getDTI() const {
    return cJob05Custom07_Shot::DTI;
}

const MtDTI& cJob05Chant::getDTI() const {
    return cJob05Chant::DTI;
}

const MtDTI& cJob05Custom08_Pre::getDTI() const {
    return cJob05Custom08_Pre::DTI;
}

const MtDTI& cJob05Custom08_CatchWait::getDTI() const {
    return cJob05Custom08_CatchWait::DTI;
}

const MtDTI& cJob05Custom08_CatchSuccess::getDTI() const {
    return cJob05Custom08_CatchSuccess::DTI;
}

const MtDTI& cJob05Custom08_CatchFailed::getDTI() const {
    return cJob05Custom08_CatchFailed::DTI;
}

const MtDTI& cJob05Custom08_CatchLoop::getDTI() const {
    return cJob05Custom08_CatchLoop::DTI;
}

const MtDTI& cJob05Custom08_CatchEnd::getDTI() const {
    return cJob05Custom08_CatchEnd::DTI;
}

const MtDTI& cJob05Custom10::getDTI() const {
    return cJob05Custom10::DTI;
}

const MtDTI& cJob05Custom10Failed::getDTI() const {
    return cJob05Custom10Failed::DTI;
}

const MtDTI& cJob05Custom10Success::getDTI() const {
    return cJob05Custom10Success::DTI;
}

const MtDTI& cJob05Custom11Pre::getDTI() const {
    return cJob05Custom11Pre::DTI;
}

const MtDTI& cJob05Custom11End::getDTI() const {
    return cJob05Custom11End::DTI;
}

const MtDTI& cJob05Custom12Pre::getDTI() const {
    return cJob05Custom12Pre::DTI;
}

const MtDTI& cJob05Custom12Failed::getDTI() const {
    return cJob05Custom12Failed::DTI;
}

const MtDTI& cJob05Custom12Success::getDTI() const {
    return cJob05Custom12Success::DTI;
}

const MtDTI& cJob05Custom12Loop::getDTI() const {
    return cJob05Custom12Loop::DTI;
}

const MtDTI& cJob05Custom12End::getDTI() const {
    return cJob05Custom12End::DTI;
}

const MtDTI& cJob05Custom13::getDTI() const {
    return cJob05Custom13::DTI;
}

const MtDTI& cJob05Custom13Attack::getDTI() const {
    return cJob05Custom13Attack::DTI;
}

const MtDTI& cJob05Custom13Cancel::getDTI() const {
    return cJob05Custom13Cancel::DTI;
}

const MtDTI& cJob05CustomAnchorLoopBase::getDTI() const {
    return cJob05CustomAnchorLoopBase::DTI;
}

const MtDTI& cJob05Custom14_End::getDTI() const {
    return cJob05Custom14_End::DTI;
}

const MtDTI& cJob05Custom14_Loop::getDTI() const {
    return cJob05Custom14_Loop::DTI;
}

const MtDTI& cJob05Custom14::getDTI() const {
    return cJob05Custom14::DTI;
}

const MtDTI& cJob05Custom09_End::getDTI() const {
    return cJob05Custom09_End::DTI;
}

const MtDTI& cJob05Custom09::getDTI() const {
    return cJob05Custom09::DTI;
}

const MtDTI& cJob05Custom04_End::getDTI() const {
    return cJob05Custom04_End::DTI;
}

const MtDTI& cJob05Custom04_Loop::getDTI() const {
    return cJob05Custom04_Loop::DTI;
}

const MtDTI& cJob05Custom04::getDTI() const {
    return cJob05Custom04::DTI;
}

const MtDTI& cJob05Custom03_End::getDTI() const {
    return cJob05Custom03_End::DTI;
}

const MtDTI& cJob05Custom03_Loop::getDTI() const {
    return cJob05Custom03_Loop::DTI;
}

const MtDTI& cJob05Custom03::getDTI() const {
    return cJob05Custom03::DTI;
}

const MtDTI& cJob05ElementEnchantBase::getDTI() const {
    return cJob05ElementEnchantBase::DTI;
}

const MtDTI& cJob05ElementAttackBase::getDTI() const {
    return cJob05ElementAttackBase::DTI;
}

inline cJob05AttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05AttackS::MyDTI cJob05AttackS::DTI("cJob05AttackS", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05AttackAirS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05AttackAirS::MyDTI cJob05AttackAirS::DTI("cJob05AttackAirS", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob05ProvokeStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ProvokeStart::MyDTI cJob05ProvokeStart::DTI("cJob05ProvokeStart", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05ProvokeLoop00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ProvokeLoop00::MyDTI cJob05ProvokeLoop00::DTI("cJob05ProvokeLoop00", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05ProvokeEnd00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ProvokeEnd00::MyDTI cJob05ProvokeEnd00::DTI("cJob05ProvokeEnd00", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05ProvokeLoopAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ProvokeLoopAir::MyDTI cJob05ProvokeLoopAir::DTI("cJob05ProvokeLoopAir", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob05ProvokeEndAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ProvokeEndAir::MyDTI cJob05ProvokeEndAir::DTI("cJob05ProvokeEndAir", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob05GuardBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardBase::MyDTI cJob05GuardBase::DTI("cJob05GuardBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05GuardStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardStart::MyDTI cJob05GuardStart::DTI("cJob05GuardStart", &::cJob05GuardBase::DTI, 72ul, 0u, 0u);

inline cJob05GuardEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardEnd::MyDTI cJob05GuardEnd::DTI("cJob05GuardEnd", &::cJob05GuardBase::DTI, 72ul, 0u, 0u);

inline cJob05GuardJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardJump::MyDTI cJob05GuardJump::DTI("cJob05GuardJump", &::cJob05GuardBase::DTI, 80ul, 0u, 0u);

inline cJob05GuardLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardLand::MyDTI cJob05GuardLand::DTI("cJob05GuardLand", &::cJob05GuardBase::DTI, 72ul, 0u, 0u);

inline cJob05Guard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Guard::MyDTI cJob05Guard::DTI("cJob05Guard", &::cJob05GuardBase::DTI, 72ul, 0u, 0u);

inline cJob05GuardAirStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardAirStart::MyDTI cJob05GuardAirStart::DTI("cJob05GuardAirStart", &::cJob05GuardBase::DTI, 80ul, 0u, 0u);

inline cJob05GuardAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardAir::MyDTI cJob05GuardAir::DTI("cJob05GuardAir", &::cJob05GuardBase::DTI, 80ul, 0u, 0u);

inline cJob05GuardAirEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardAirEnd::MyDTI cJob05GuardAirEnd::DTI("cJob05GuardAirEnd", &::cJob05GuardBase::DTI, 80ul, 0u, 0u);

inline cJob05GuardReaction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardReaction::MyDTI cJob05GuardReaction::DTI("cJob05GuardReaction", &::cJob05GuardBase::DTI, 72ul, 0u, 0u);

inline cJob05GuardAirReaction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GuardAirReaction::MyDTI cJob05GuardAirReaction::DTI("cJob05GuardAirReaction", &::cJob05GuardBase::DTI, 80ul, 0u, 0u);

inline cJob05GCHateAttackPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GCHateAttackPre::MyDTI cJob05GCHateAttackPre::DTI("cJob05GCHateAttackPre", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05GCHateAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GCHateAttack::MyDTI cJob05GCHateAttack::DTI("cJob05GCHateAttack", &::cJob05GuardBase::DTI, 72ul, 0u, 0u);

inline cJob05GCBackStep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05GCBackStep::MyDTI cJob05GCBackStep::DTI("cJob05GCBackStep", &::cJob05GuardBase::DTI, 96ul, 0u, 0u);

inline cJob5ElementAttackPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob5ElementAttackPre::MyDTI cJob5ElementAttackPre::DTI("cJob5ElementAttackPre", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob5ElementAttackAirPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob5ElementAttackAirPre::MyDTI cJob5ElementAttackAirPre::DTI("cJob5ElementAttackAirPre", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob05ElementAttackBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ElementAttackBase::MyDTI cJob05ElementAttackBase::DTI("cJob05ElementAttackBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob5ElementAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob5ElementAttack::MyDTI cJob5ElementAttack::DTI("cJob5ElementAttack", &::cJob05ElementAttackBase::DTI, 72ul, 0u, 0u);

inline cJob5ElementAttackAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob5ElementAttackAir::MyDTI cJob5ElementAttackAir::DTI("cJob5ElementAttackAir", &::cJob05ElementAttackBase::DTI, 80ul, 0u, 0u);

inline cJob05ElementChangeLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ElementChangeLoop::MyDTI cJob05ElementChangeLoop::DTI("cJob05ElementChangeLoop", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05ElementChangeAirLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ElementChangeAirLoop::MyDTI cJob05ElementChangeAirLoop::DTI("cJob05ElementChangeAirLoop", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob05ElementChangeEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ElementChangeEnd::MyDTI cJob05ElementChangeEnd::DTI("cJob05ElementChangeEnd", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob05EelementEnchantPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05EelementEnchantPre::MyDTI cJob05EelementEnchantPre::DTI("cJob05EelementEnchantPre", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05EelementEnchantAirPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05EelementEnchantAirPre::MyDTI cJob05EelementEnchantAirPre::DTI("cJob05EelementEnchantAirPre", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob05ElementEnchantBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ElementEnchantBase::MyDTI cJob05ElementEnchantBase::DTI("cJob05ElementEnchantBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05EelementEnchant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05EelementEnchant::MyDTI cJob05EelementEnchant::DTI("cJob05EelementEnchant", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05EelementEnchantAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05EelementEnchantAir::MyDTI cJob05EelementEnchantAir::DTI("cJob05EelementEnchantAir", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob05ClimbEnemyAttackStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ClimbEnemyAttackStart::MyDTI cJob05ClimbEnemyAttackStart::DTI("cJob05ClimbEnemyAttackStart", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob05ClimbEnemyAttackLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ClimbEnemyAttackLoop::MyDTI cJob05ClimbEnemyAttackLoop::DTI("cJob05ClimbEnemyAttackLoop", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob05ClimbEnemyAttackEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ClimbEnemyAttackEnd::MyDTI cJob05ClimbEnemyAttackEnd::DTI("cJob05ClimbEnemyAttackEnd", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob05ElementalGuard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05ElementalGuard::MyDTI cJob05ElementalGuard::DTI("cJob05ElementalGuard", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom02_Pre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom02_Pre::MyDTI cJob05Custom02_Pre::DTI("cJob05Custom02_Pre", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom02_Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom02_Shot::MyDTI cJob05Custom02_Shot::DTI("cJob05Custom02_Shot", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05LightBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05LightBase::MyDTI cJob05LightBase::DTI("cJob05LightBase", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05LightBase_Loop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05LightBase_Loop::MyDTI cJob05LightBase_Loop::DTI("cJob05LightBase_Loop", &::cHumanCustomBase::DTI, 160ul, 0u, 0u);

inline cJob05LightBase_End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05LightBase_End::MyDTI cJob05LightBase_End::DTI("cJob05LightBase_End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom03::MyDTI cJob05Custom03::DTI("cJob05Custom03", &::cJob05LightBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom03_Loop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom03_Loop::MyDTI cJob05Custom03_Loop::DTI("cJob05Custom03_Loop", &::cJob05LightBase_Loop::DTI, 160ul, 0u, 0u);

inline cJob05Custom03_End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom03_End::MyDTI cJob05Custom03_End::DTI("cJob05Custom03_End", &::cJob05LightBase_End::DTI, 72ul, 0u, 0u);

inline cJob05Custom04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom04::MyDTI cJob05Custom04::DTI("cJob05Custom04", &::cJob05LightBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom04_Loop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom04_Loop::MyDTI cJob05Custom04_Loop::DTI("cJob05Custom04_Loop", &::cJob05LightBase_Loop::DTI, 160ul, 0u, 0u);

inline cJob05Custom04_End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom04_End::MyDTI cJob05Custom04_End::DTI("cJob05Custom04_End", &::cJob05LightBase_End::DTI, 72ul, 0u, 0u);

inline cJob05Custom09::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom09::MyDTI cJob05Custom09::DTI("cJob05Custom09", &::cJob05LightBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom09_Loop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom09_Loop::MyDTI cJob05Custom09_Loop::DTI("cJob05Custom09_Loop", &::cJob05LightBase_Loop::DTI, 160ul, 0u, 0u);

inline cJob05Custom09_End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom09_End::MyDTI cJob05Custom09_End::DTI("cJob05Custom09_End", &::cJob05LightBase_End::DTI, 72ul, 0u, 0u);

inline cJob05Custom14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom14::MyDTI cJob05Custom14::DTI("cJob05Custom14", &::cJob05LightBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom14_Loop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom14_Loop::MyDTI cJob05Custom14_Loop::DTI("cJob05Custom14_Loop", &::cJob05LightBase_Loop::DTI, 160ul, 0u, 0u);

inline cJob05Custom14_End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom14_End::MyDTI cJob05Custom14_End::DTI("cJob05Custom14_End", &::cJob05LightBase_End::DTI, 72ul, 0u, 0u);

inline cJob05Custom05::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom05::MyDTI cJob05Custom05::DTI("cJob05Custom05", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob05Custom05_End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom05_End::MyDTI cJob05Custom05_End::DTI("cJob05Custom05_End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom06_Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom06_Shot::MyDTI cJob05Custom06_Shot::DTI("cJob05Custom06_Shot", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom07_Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom07_Shot::MyDTI cJob05Custom07_Shot::DTI("cJob05Custom07_Shot", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob05Chant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Chant::MyDTI cJob05Chant::DTI("cJob05Chant", &::cHmMagicChantCustomBegin::DTI, 192ul, 0u, 0u);

inline cJob05CustomAnchorLoopBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05CustomAnchorLoopBase::MyDTI cJob05CustomAnchorLoopBase::DTI("cJob05CustomAnchorLoopBase", &::cHumanCustomBase::DTI, 104ul, 0u, 0u);

inline cJob05Custom08_Pre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom08_Pre::MyDTI cJob05Custom08_Pre::DTI("cJob05Custom08_Pre", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob05Custom08_Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom08_Shot::MyDTI cJob05Custom08_Shot::DTI("cJob05Custom08_Shot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob05Custom08_CatchWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom08_CatchWait::MyDTI cJob05Custom08_CatchWait::DTI("cJob05Custom08_CatchWait", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom08_CatchSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom08_CatchSuccess::MyDTI cJob05Custom08_CatchSuccess::DTI("cJob05Custom08_CatchSuccess", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom08_CatchFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom08_CatchFailed::MyDTI cJob05Custom08_CatchFailed::DTI("cJob05Custom08_CatchFailed", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom08_CatchLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom08_CatchLoop::MyDTI cJob05Custom08_CatchLoop::DTI("cJob05Custom08_CatchLoop", &::cHumanCustomBase::DTI, 104ul, 0u, 0u);

inline cJob05Custom08_CatchEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom08_CatchEnd::MyDTI cJob05Custom08_CatchEnd::DTI("cJob05Custom08_CatchEnd", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom10::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom10::MyDTI cJob05Custom10::DTI("cJob05Custom10", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob05Custom10Failed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom10Failed::MyDTI cJob05Custom10Failed::DTI("cJob05Custom10Failed", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom10Success::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom10Success::MyDTI cJob05Custom10Success::DTI("cJob05Custom10Success", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom11Pre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom11Pre::MyDTI cJob05Custom11Pre::DTI("cJob05Custom11Pre", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom11Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom11Shot::MyDTI cJob05Custom11Shot::DTI("cJob05Custom11Shot", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob05Custom11End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom11End::MyDTI cJob05Custom11End::DTI("cJob05Custom11End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom12Pre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom12Pre::MyDTI cJob05Custom12Pre::DTI("cJob05Custom12Pre", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob05Custom12Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom12Shot::MyDTI cJob05Custom12Shot::DTI("cJob05Custom12Shot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob05Custom12Failed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom12Failed::MyDTI cJob05Custom12Failed::DTI("cJob05Custom12Failed", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom12Success::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom12Success::MyDTI cJob05Custom12Success::DTI("cJob05Custom12Success", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom12Loop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom12Loop::MyDTI cJob05Custom12Loop::DTI("cJob05Custom12Loop", &::cHumanCustomBase::DTI, 104ul, 0u, 0u);

inline cJob05Custom12End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom12End::MyDTI cJob05Custom12End::DTI("cJob05Custom12End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom13::MyDTI cJob05Custom13::DTI("cJob05Custom13", &::cHumanCustomBase::DTI, 128ul, 0u, 0u);

inline cJob05Custom13Attack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom13Attack::MyDTI cJob05Custom13Attack::DTI("cJob05Custom13Attack", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob05Custom13Cancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob05Custom13Cancel::MyDTI cJob05Custom13Cancel::DTI("cJob05Custom13Cancel", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

