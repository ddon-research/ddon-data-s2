// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmActNormal.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cEnemyAction.h"
#include "cParabolicMoveCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpEmWarpCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpInvincibleCtrl.h"
#include "cpMotionHistory.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpPathFinding.h"
#include "cpReturnTerritory.h"
#include "cpRotateCtrl.h"
#include "cpStateManager.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sQuestManagerExt.h"
#include "uCharacter.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cEmActNmlWait::MyDTI::newInstance() const {
    return new (16u) cEmActNmlWait;
}

void cEmActNmlWait::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActNmlWait::move() {
    this->cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        if (mpParam != nullptr) {
            setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
    endAction();
}

void cEmActNmlWait::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActNmlMove::MyDTI::newInstance() const {
    return new (16u) cEmActNmlMove;
}

void cEmActNmlMove::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cEmActNmlMove::move() {
    this->cEmActNormalBase::move();
    if (this->cAction::mRno != 1) {
        if (this->cAction::mRno == 0) {
            if (!isActionMotionEnd(MOT_BASE)) {
                if (!mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
                    this->cAction::mRno = 1;
                    if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                        setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                this->cAction::mRno = 1;
                if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                    setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                }
            }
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

void cEmActNmlMove::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActNmlTraceMove::MyDTI::newInstance() const {
    return new (16u) cEmActNmlTraceMove;
}

void cEmActNmlTraceMove::init() {
    cEmActNormalBase::init();
    mRotateSpeed = 5.0f;
    mEndLength = 50.0f;
    mGoalPos = mpEnemy->getWorldPos();
    if (mpParam != nullptr) {
        if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
            setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
        } else {
            setMotion(mpParam->getMotNo1(), false, 0, -1.0f, 0.0f, 1.0f);
        }
        mIntervalTime = 30.0f;
        if (mpEnemy->isMaster()) {
            if (mpEnemy->getPathFindingPtr() != nullptr) {
                mEndLength = mpEnemy->getPathFindingPtr()->getTraceRange();
            } else {
                mEndLength = (mpParam->getFParam1() != 0.0f) ? mpParam->getFParam1() : 50.0f;
            }
            mpEnemy->getContextInterface().setActFreeWork(static_cast<u32>(mEndLength));
        } else {
            mEndLength = static_cast<f32>(mpEnemy->getContextInterface().getActFreeWork());
            if (mpEnemy->getPathFindingPtr() != nullptr) {
                mpEnemy->getPathFindingPtr()->setTraceRange(mEndLength);
            }
        }
        mRotateSpeed = (mpParam->getFParam0() != 0.0f) ? mpParam->getFParam0() * 0.017453294f : 5.0f * 0.017453294f;
        mGoalPos = mpEnemy->getTargetPos();
        mpEnemy->setFinalAimPos(mpEnemy->getPos(), mGoalPos, mRotateSpeed);
    }
    if (!mpEnemy->isMaster()) {
        setFallAction(0xFFFFFFFF);
    }
}

void cEmActNmlTraceMove::move() {
    this->cEmActNormalBase::move();
    if (!mpEnemy->isMaster()) {
        const MtVector3& t0 = mpEnemy->getTargetPos();
        mGoalPos.x = t0.x;
        mGoalPos.y = t0.y;
        mGoalPos.z = t0.z;
        mGoalPos.pad_ = 0.0f;
        bool t1 = mpEnemy->isMaster();
        uEnemy* t2 = mpEnemy;
        if (t1) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624)) & 254;
            t2->setFinalAimPos(t2->mPos, mGoalPos, mRotateSpeed);
            if (0.0f > mIntervalTime) {
                mIntervalTime = 30.0f;
                if (mpEnemy->getCtrl() != nullptr) {
                    mpEnemy->getCtrl()->mForcePeriodic = nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_TARGET;
                }
            } else {
                mIntervalTime = mIntervalTime - mpEnemy->mDeltaTime;
            }
        } else {
            if (((((mGoalPos.x - t2->getWorldPos().x) * (mGoalPos.x - t2->getWorldPos().x)) + ((mGoalPos.y - t2->getWorldPos().y) * (mGoalPos.y - t2->getWorldPos().y))) + ((mGoalPos.z - t2->getWorldPos().z) * (mGoalPos.z - t2->getWorldPos().z))) > (mEndLength * mEndLength)) {
                t2->setFinalAimPos(t2->mPos, mGoalPos, mRotateSpeed);
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624)) & 254;
            } else {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624)) | 1;
            }
        }
        if (this->cAction::mRno != 1) {
            if (this->cAction::mRno == 0) {
                if (!isActionMotionEnd(MOT_BASE)) {
                    if (!mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
                        this->cAction::mRno = 1;
                        if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                            setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    }
                } else {
                    this->cAction::mRno = 1;
                    if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                        setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
                endAction();
            }
        } else {
            endAction();
        }
    } else {
        mpEnemy->getActionRequestPtr()->mFallActionNoSend = false;
        const MtVector3& t0 = mpEnemy->getTargetPos();
        mGoalPos.x = t0.x;
        mGoalPos.y = t0.y;
        mGoalPos.z = t0.z;
        mGoalPos.pad_ = 0.0f;
        bool t1 = mpEnemy->isMaster();
        uEnemy* t2 = mpEnemy;
        if (t1) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624)) & 254;
            t2->setFinalAimPos(t2->mPos, mGoalPos, mRotateSpeed);
            if (0.0f > mIntervalTime) {
                mIntervalTime = 30.0f;
                if (mpEnemy->getCtrl() != nullptr) {
                    mpEnemy->getCtrl()->mForcePeriodic = nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_TARGET;
                }
            } else {
                mIntervalTime = mIntervalTime - mpEnemy->mDeltaTime;
            }
        } else {
            if (((((mGoalPos.x - t2->getWorldPos().x) * (mGoalPos.x - t2->getWorldPos().x)) + ((mGoalPos.y - t2->getWorldPos().y) * (mGoalPos.y - t2->getWorldPos().y))) + ((mGoalPos.z - t2->getWorldPos().z) * (mGoalPos.z - t2->getWorldPos().z))) > (mEndLength * mEndLength)) {
                t2->setFinalAimPos(t2->mPos, mGoalPos, mRotateSpeed);
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624)) & 254;
            } else {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 4624)) | 1;
            }
        }
        if (this->cAction::mRno != 1) {
            if (this->cAction::mRno == 0) {
                if (!isActionMotionEnd(MOT_BASE)) {
                    if (!mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
                        this->cAction::mRno = 1;
                        if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                            setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    }
                } else {
                    this->cAction::mRno = 1;
                    if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                        setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
                endAction();
            }
        } else {
            endAction();
        }
    }
}

void cEmActNmlTraceMove::final() {
    this->cEmActNormalBase::final();
}

void cEmActNmlTraceMove::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->cEmActBase::applyWorldOffset(offset, absolute_offset);
    mGoalPos.x = offset.x + mGoalPos.x;
    mGoalPos.y = offset.y + mGoalPos.y;
    mGoalPos.z = offset.z + mGoalPos.z;
}

MtObject* cEmActNmlMoveStop::MyDTI::newInstance() const {
    return new (16u) cEmActNmlMoveStop;
}

void cEmActNmlMoveStop::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActNmlMoveStop::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActNmlMoveStop::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActNmlTurn::MyDTI::newInstance() const {
    return new (16u) cEmActNmlTurn;
}

void cEmActNmlTurn::init() {
    cEmActNormalBase::init();
    if (mpParam != nullptr) {
        mTurnType = mpParam->getTurnType();
        mBasePos = mpEnemy->getWorldPos();
        mTargetPos = mpEnemy->getTargetPos();
        switch (mTurnType) {
        case 2:
            setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
            return;
        case 1:
            mBasePos = mpEnemy->getTargetPos();
            mTargetPos = mpEnemy->getWorldPos();
        case 0: {
            f32 angle = nDDOMath::calcXZAngle(mBasePos, mTargetPos);
            angle -= mpEnemy->getAngle().y;
            angle = nDDOMath::calcAngLimit(angle);
            if (angle < 0.0f) {
                if (abs(angle) < mpParam->getFParam1() * 0.017453294f) {
                    setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
                } else {
                    setMotion(mpParam->getUParam2(), true, 0, -1.0f, 0.0f, 1.0f);
                }
            } else {
                if (abs(angle) < mpParam->getFParam1() * 0.017453294f) {
                    setMotion(mpParam->getMotNo1(), true, 0, -1.0f, 0.0f, 1.0f);
                } else {
                    setMotion(mpParam->getUParam3(), true, 0, -1.0f, 0.0f, 1.0f);
                }
            }
            break;
        }
        }
    }
}

void cEmActNmlTurn::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActNmlTurn::final() {
    this->cEmActNormalBase::final();
}

void cEmActNmlTurn::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->cEmActBase::applyWorldOffset(offset, absolute_offset);
    mBasePos.x = offset.x + mBasePos.x;
    mBasePos.y = offset.y + mBasePos.y;
    mBasePos.z = offset.z + mBasePos.z;
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
}

MtObject* cEmActNmlJump::MyDTI::newInstance() const {
    return new (16u) cEmActNmlJump;
}

void cEmActNmlJump::init() {
    cEmActNormalBase::init();
    if (mpParam != nullptr) {
        if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
            setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
        } else {
            mRno = 1;
            setMotion(mpParam->getMotNo1(), true, 0, -1.0f, 0.0f, 1.0f);
            mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
            mpEnemy->mVelocity.y = mpParam->getFParam1();
            mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        }
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
}

void cEmActNmlJump::move() {
    cEmActNormalBase::move();
    if (mRno == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mRno = 1;
            setMotion(mpParam->getMotNo1(), true, 0, -1.0f, 0.0f, 1.0f);
            mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
            mpEnemy->mVelocity.y = mpParam->getFParam1();
            mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        }
    }
}

void cEmActNmlJump::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActPointJump::MyDTI::newInstance() const {
    return new (16u) cEmActPointJump;
}

void cEmActPointJump::init() {
    cEmActNormalBase::init();
    mpEnemy->mVelocity = mpEnemy->mAcceleration = MtVector3::Zero;
    if (mpParam != nullptr) {
        if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
            setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
        } else {
            mRno = 1;
            setMotion(mpParam->getMotNo1(), true, uModel::Motion::A_NULL_TRANS_OFF, -1.0f, 0.0f, 1.0f);
            setJumpParam();
        }
        if (mpParam->getNextAction() != 0xFFFFFFFF) {
            setLandAction(mpParam->getNextAction());
            setEndAction(mpParam->getNextAction());
        }
    }
}

void cEmActPointJump::move() {
    cEmActNormalBase::move();
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno = 1;
            setMotion(mpParam->getMotNo1(), true, uModel::Motion::A_NULL_TRANS_OFF, -1.0f, 0.0f, 1.0f);
            setJumpParam();
        }
        break;
    case 1: {
        updateJumpParam();
        uModel::Motion* pMot = mpEnemy->getMotion(MOT_BASE);
        u32 seq = pMot->getSequence(1);
        if ((seq & 0x40000000) != 0) {
            seq &= ~0x60000000;
            seq |= 0x20000000;
            pMot->setSequence(1, seq);
        }
        if (mParabolicMoveCtrl.isEnd()) {
            endAction();
        }
        break;
    }
    }
}

void cEmActPointJump::final() {
    this->cEmActNormalBase::final();
}

void cEmActPointJump::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->cEmActBase::applyWorldOffset(offset, absolute_offset);
    mStartPos.x = offset.x + mStartPos.x;
    mStartPos.y = offset.y + mStartPos.y;
    mStartPos.z = offset.z + mStartPos.z;
    mGoalPos.x = offset.x + mGoalPos.x;
    mGoalPos.y = offset.y + mGoalPos.y;
    mGoalPos.z = offset.z + mGoalPos.z;
}

MtObject* cEmActNmlFall::MyDTI::newInstance() const {
    return new (16u) cEmActNmlFall;
}

void cEmActNmlFall::init() {
    cEmActNormalBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
}

void cEmActNmlFall::move() {
    this->cEmActNormalBase::move();
}

void cEmActNmlFall::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActNmlLanding::MyDTI::newInstance() const {
    return new (16u) cEmActNmlLanding;
}

void cEmActNmlLanding::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActNmlLanding::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActNmlLanding::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActReturnTerritoryWarp::MyDTI::newInstance() const {
    return new (16u) cEmActReturnTerritoryWarp;
}

void cEmActReturnTerritoryWarp::preInit() {
    cAction::preInit();
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isCharacter()) {
        if (mpModel->getObjCollisionPtr() != nullptr) {
            mpModel->getObjCollisionPtr()->allHangedRemove();
        }
        uCharacter* pChar = static_cast<uCharacter*>(mpModel);
        if (pChar != nullptr) {
            MtVector3 HomePos(MtVector3::Zero);
            if (pChar->mpReturnTerritory != nullptr) {
                HomePos = pChar->mpReturnTerritory->getHomePoint();
            } else {
                HomePos = pChar->getWorldPos();
            }
            pChar->resetPos(HomePos);
        }
    }
}

void cEmActReturnTerritoryWarp::init() {
    cEmActNormalBase::init();
    if (mpParam != nullptr) {
        bool keepHis = false;
        cpMotionHistory* pMotHis = mpEnemy->mpMotionHistory;
        if (pMotHis != nullptr) {
            if (pMotHis->isSetHistory()) {
                keepHis = true;
                pMotHis->setIsSetHistory(false);
            }
        }
        setMotion(mpParam->getMotNo0(), true, 0, 0.0f, 0.0f, 1.0f);
        if (pMotHis != nullptr && keepHis) {
            pMotHis->setIsSetHistory(true);
        }
    }
}

void cEmActReturnTerritoryWarp::move() {
    this->cEmActNormalBase::move();
    if (mpEnemy->getStateLivePtr() == nullptr) {
        return;
    }
    if (mpEnemy->getStateLivePtr()->getStateNo() != 516) {
        if (mpActMgr != nullptr) {
            mpActMgr->mReqPrio = nAction::PRIO_DMG_LOWEST;
            mpActMgr->mPrio = nAction::PRIO_DMG_LOWEST;
        }
        if (mpEnemy->getOcdCtrlPtr() != nullptr) {
            mpEnemy->getOcdCtrlPtr()->mReactionStartTiming = 3;
            mpEnemy->getOcdCtrlPtr()->mTimerStartTiming = 3;
        }
        endDamageAction();
    }
}

void cEmActReturnTerritoryWarp::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActBackMove::MyDTI::newInstance() const {
    return new (16u) cEmActBackMove;
}

void cEmActBackMove::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActBackMove::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActBackMove::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActStepMove::MyDTI::newInstance() const {
    return new (16u) cEmActStepMove;
}

void cEmActStepMove::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActStepMove::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActStepMove::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActAroundMove::MyDTI::newInstance() const {
    return new (16u) cEmActAroundMove;
}

void cEmActAroundMove::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cEmActAroundMove::move() {
    this->cEmActNormalBase::move();
    if (this->cAction::mRno != 1) {
        if (this->cAction::mRno == 0) {
            if (!isActionMotionEnd(MOT_BASE)) {
                if (!mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
                    this->cAction::mRno = 1;
                    if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                        setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                this->cAction::mRno = 1;
                if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                    setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                }
            }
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

void cEmActAroundMove::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActAroundMoveStop::MyDTI::newInstance() const {
    return new (16u) cEmActAroundMoveStop;
}

void cEmActAroundMoveStop::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAroundMoveStop::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAroundMoveStop::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActBackTurn::MyDTI::newInstance() const {
    return new (16u) cEmActBackTurn;
}

void cEmActBackTurn::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActBackTurn::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActBackTurn::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActAngryStart::MyDTI::newInstance() const {
    return new (16u) cEmActAngryStart;
}

void cEmActAngryStart::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAngryStart::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAngryStart::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActAppear::MyDTI::newInstance() const {
    return new (16u) cEmActAppear;
}

void cEmActAppear::init() {
    this->cEmActNormalBase::init();
    mPhase = 0;
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        endAction();
    }
}

void cEmActAppear::move() {
    cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        u32 setMotNo;
        mPhase = (mPhase + 1) % 6;
        switch ((mPhase + mpEnemy->getUnitParam()) % 6) {
        case 1:
            setMotNo = mpParam->getUParam1();
            break;
        case 3:
            setMotNo = mpParam->getUParam2();
            break;
        case 5:
            setMotNo = mpParam->getUParam3();
            break;
        default:
            setMotNo = mpParam->getUParam0();
            break;
        }
        if (mpEnemy->isExistMotionNo(setMotNo)) {
            setMotion(setMotNo, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            setMotion(mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
        }
        endAction();
    }
}

void cEmActAppear::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActAppearEnd::MyDTI::newInstance() const {
    return new (16u) cEmActAppearEnd;
}

void cEmActAppearEnd::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAppearEnd::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAppearEnd::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActGuardStart::MyDTI::newInstance() const {
    return new (16u) cEmActGuardStart;
}

void cEmActGuardStart::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActGuardStart::move() {
    this->cEmActNormalBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActGuardStart::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActGuardWait::MyDTI::newInstance() const {
    return new (16u) cEmActGuardWait;
}

void cEmActGuardWait::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActGuardWait::move() {
    this->cEmActNormalBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    endAction();
}

void cEmActGuardWait::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActGuardEnd::MyDTI::newInstance() const {
    return new (16u) cEmActGuardEnd;
}

void cEmActGuardEnd::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActGuardEnd::move() {
    this->cEmActNormalBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActGuardEnd::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActNmlSummonWait::MyDTI::newInstance() const {
    return new (16u) cEmActNmlSummonWait;
}

void cEmActNmlSummonWait::preInit() {
    this->cAction::preInit();
}

void cEmActNmlSummonWait::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActNmlSummonWait::move() {
    this->cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        if (mpParam != nullptr) {
            setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
    endAction();
    mpEnemy->lockOnTarget_off();
    mpEnemy->requesutPartsAllOff();
}

void cEmActNmlSummonWait::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActNmlSummonAppear::MyDTI::newInstance() const {
    return new (16u) cEmActNmlSummonAppear;
}

void cEmActNmlSummonAppear::preInit() {
    this->cAction::preInit();
}

void cEmActNmlSummonAppear::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
}

MtObject* cEmActNmlOmWait::MyDTI::newInstance() const {
    return new (16u) cEmActNmlOmWait;
}

MtObject* cEmActRegenerateStart::MyDTI::newInstance() const {
    return new (16u) cEmActRegenerateStart;
}

void cEmActRegenerateStart::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActRegenerateStart::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActRegenerateStart::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActRegenerateSet::MyDTI::newInstance() const {
    return new (16u) cEmActRegenerateSet;
}

void cEmActRegenerateSet::preInit() {
    this->cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        if (mpModel->mIsEnemy) {
            mpModel->getHpDamageCtrlPtr()->regionRegenerateAll();
        }
    }
}

void cEmActRegenerateSet::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActRegenerateSet::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActRegenerateSet::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActWarpStart::MyDTI::newInstance() const {
    return new (16u) cEmActWarpStart;
}

void cEmActWarpStart::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    mpEnemy->mMotion[0].mAttr = mpEnemy->mMotion[0].mAttr | 4u;
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActWarpStart::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    mpEnemy->lockOnTarget_off();
    if (!mpEnemy->isMaster()) {
        return;
    }
    endAction();
}

void cEmActWarpStart::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActWarpEnd::MyDTI::newInstance() const {
    return new (16u) cEmActWarpEnd;
}

void cEmActWarpEnd::preInit() {
    cAction::preInit();
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster()) {
        if (mpModel->isEnemy()) {
            uEnemy* pEm = static_cast<uEnemy*>(mpModel);
            MtVector3 pos = pEm->getWorldPos();
            if (pEm->mpEmWarpCtrl != nullptr) {
                const cActParam* pActParam = pEm->getActMgrPtr()->getActParam_PreInit();
                u32 range = (pActParam != nullptr) ? pActParam->getParam2() : 0;
                pos = pEm->mpEmWarpCtrl->searchWarpPoint(0, range);
            }
            pEm->resetPos(pos);
            MtVector3 vec = (pEm->getTarget() != nullptr) ? pEm->getTarget()->getWorldPos() : pEm->getTargetPos();
            f32 angle = nDDOMath::getTargetRadianY(vec, pos);
            pEm->mpRotateCtrl->setFinalAngleY(angle, 3.141593f);
            cContextInterface& pInterface = pEm->getContextInterface();
            pInterface.setNetPos(pos);
            pInterface.setNetDir(pEm->getAngle().y);
        }
    }
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isCharacter()) {
        if (mpModel->getObjCollisionPtr() != nullptr) {
            mpModel->getObjCollisionPtr()->allHangedRemove();
        }
    }
}

void cEmActWarpEnd::init() {
    cEmActNormalBase::init();
    if (mpParam != nullptr) {
        bool keepHis = false;
        cpMotionHistory* pMotHis = mpEnemy->mpMotionHistory;
        if (pMotHis != nullptr) {
            if (pMotHis->isSetHistory()) {
                keepHis = true;
                pMotHis->setIsSetHistory(false);
            }
        }
        setMotion(mpParam->getMotNo0(), true, 0, 0.0f, 0.0f, 1.0f);
        if (pMotHis != nullptr && keepHis) {
            pMotHis->setIsSetHistory(true);
        }
    }
}

void cEmActWarpEnd::move() {
    this->cEmActNormalBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActWarpEnd::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActErosionRegenerateAll::MyDTI::newInstance() const {
    return new (16u) cEmActErosionRegenerateAll;
}

void cEmActErosionRegenerateAll::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActErosionRegenerateAll::move() {
    this->cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (mpEnemy->getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    mpEnemy->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_INIT);
}

void cEmActErosionRegenerateAll::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActErosionRegenerateInit::MyDTI::newInstance() const {
    return new (16u) cEmActErosionRegenerateInit;
}

void cEmActErosionRegenerateInit::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActErosionRegenerateInit::move() {
    this->cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (mpEnemy->getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    mpEnemy->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_INIT);
}

void cEmActErosionRegenerateInit::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActErosionRegeneratePriority::MyDTI::newInstance() const {
    return new (16u) cEmActErosionRegeneratePriority;
}

void cEmActErosionRegeneratePriority::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActErosionRegeneratePriority::move() {
    this->cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (mpEnemy->getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    mpEnemy->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_INIT);
}

void cEmActErosionRegeneratePriority::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActErosionRegenerateSetAll::MyDTI::newInstance() const {
    return new (16u) cEmActErosionRegenerateSetAll;
}

void cEmActErosionRegenerateSetAll::preInit() {
    this->cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        if (mpModel->mIsEnemy) {
            mpModel->getHpDamageCtrlPtr()->regionErosionRegenerateCateAll();
        }
    }
}

void cEmActErosionRegenerateSetAll::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActErosionRegenerateSetAll::move() {
    this->cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (mpEnemy->getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    mpEnemy->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_INIT);
}

void cEmActErosionRegenerateSetAll::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActErosionRegenerateSetInit::MyDTI::newInstance() const {
    return new (16u) cEmActErosionRegenerateSetInit;
}

void cEmActErosionRegenerateSetInit::preInit() {
    this->cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        if (mpModel->mIsEnemy) {
            mpModel->getHpDamageCtrlPtr()->regionErosionRegenerateCateInit();
        }
    }
}

void cEmActErosionRegenerateSetInit::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActErosionRegenerateSetInit::move() {
    this->cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (mpEnemy->getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    mpEnemy->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_INIT);
}

void cEmActErosionRegenerateSetInit::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActErosionRegenerateSetPriority::MyDTI::newInstance() const {
    return new (16u) cEmActErosionRegenerateSetPriority;
}

void cEmActErosionRegenerateSetPriority::preInit() {
    this->cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        if (mpModel->mIsEnemy) {
            mpModel->getHpDamageCtrlPtr()->regionErosionRegeneratePriority();
        }
    }
}

void cEmActErosionRegenerateSetPriority::init() {
    this->cEmActNormalBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActErosionRegenerateSetPriority::move() {
    this->cEmActNormalBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (mpEnemy->getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    mpEnemy->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_INIT);
}

void cEmActErosionRegenerateSetPriority::final() {
    this->cEmActNormalBase::final();
}

MtObject* cEmActBaphoFoundationStart::MyDTI::newInstance() const {
    return new (16u) cEmActBaphoFoundationStart;
}

void cEmActBaphoFoundationStart::init() {
    this->cEmActNormalBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    }
    this->cAction::mRno = 0;
}

void cEmActBaphoFoundationStart::move() {
    this->cEmActNormalBase::move();
    if (mpEnemy->isMaster()) {
        if (this->cAction::mRno == 0) {
            if (180.0f >= mpModel->mMotion[0].mFrame) {
            } else {
                sQuestManagerExt::getInstance()->finishEnemyDivideAction();
                this->cAction::mRno = this->cAction::mRno + 1u;
            }
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActBaphoFoundationStart::final() {
    this->cEmActNormalBase::final();
}

const MtDTI& cEmActNmlTurn::getDTI() const {
    return cEmActNmlTurn::DTI;
}

const MtDTI& cEmActPointJump::getDTI() const {
    return cEmActPointJump::DTI;
}

const MtDTI& cEmActAppear::getDTI() const {
    return cEmActAppear::DTI;
}

const MtDTI& cEmActNmlWait::getDTI() const {
    return cEmActNmlWait::DTI;
}

const MtDTI& cEmActNmlMove::getDTI() const {
    return cEmActNmlMove::DTI;
}

const MtDTI& cEmActNmlTraceMove::getDTI() const {
    return cEmActNmlTraceMove::DTI;
}

const MtDTI& cEmActNmlMoveStop::getDTI() const {
    return cEmActNmlMoveStop::DTI;
}

const MtDTI& cEmActNmlJump::getDTI() const {
    return cEmActNmlJump::DTI;
}

const MtDTI& cEmActNmlFall::getDTI() const {
    return cEmActNmlFall::DTI;
}

const MtDTI& cEmActNmlLanding::getDTI() const {
    return cEmActNmlLanding::DTI;
}

const MtDTI& cEmActReturnTerritoryWarp::getDTI() const {
    return cEmActReturnTerritoryWarp::DTI;
}

const MtDTI& cEmActBackMove::getDTI() const {
    return cEmActBackMove::DTI;
}

const MtDTI& cEmActStepMove::getDTI() const {
    return cEmActStepMove::DTI;
}

const MtDTI& cEmActAroundMove::getDTI() const {
    return cEmActAroundMove::DTI;
}

const MtDTI& cEmActAroundMoveStop::getDTI() const {
    return cEmActAroundMoveStop::DTI;
}

const MtDTI& cEmActBackTurn::getDTI() const {
    return cEmActBackTurn::DTI;
}

const MtDTI& cEmActAngryStart::getDTI() const {
    return cEmActAngryStart::DTI;
}

const MtDTI& cEmActAppearEnd::getDTI() const {
    return cEmActAppearEnd::DTI;
}

const MtDTI& cEmActGuardStart::getDTI() const {
    return cEmActGuardStart::DTI;
}

const MtDTI& cEmActGuardWait::getDTI() const {
    return cEmActGuardWait::DTI;
}

const MtDTI& cEmActGuardEnd::getDTI() const {
    return cEmActGuardEnd::DTI;
}

const MtDTI& cEmActNmlSummonWait::getDTI() const {
    return cEmActNmlSummonWait::DTI;
}

const MtDTI& cEmActNmlSummonAppear::getDTI() const {
    return cEmActNmlSummonAppear::DTI;
}

const MtDTI& cEmActRegenerateStart::getDTI() const {
    return cEmActRegenerateStart::DTI;
}

const MtDTI& cEmActRegenerateSet::getDTI() const {
    return cEmActRegenerateSet::DTI;
}

const MtDTI& cEmActWarpStart::getDTI() const {
    return cEmActWarpStart::DTI;
}

const MtDTI& cEmActWarpEnd::getDTI() const {
    return cEmActWarpEnd::DTI;
}

const MtDTI& cEmActErosionRegenerateAll::getDTI() const {
    return cEmActErosionRegenerateAll::DTI;
}

const MtDTI& cEmActErosionRegenerateInit::getDTI() const {
    return cEmActErosionRegenerateInit::DTI;
}

const MtDTI& cEmActErosionRegeneratePriority::getDTI() const {
    return cEmActErosionRegeneratePriority::DTI;
}

const MtDTI& cEmActErosionRegenerateSetAll::getDTI() const {
    return cEmActErosionRegenerateSetAll::DTI;
}

const MtDTI& cEmActErosionRegenerateSetInit::getDTI() const {
    return cEmActErosionRegenerateSetInit::DTI;
}

const MtDTI& cEmActErosionRegenerateSetPriority::getDTI() const {
    return cEmActErosionRegenerateSetPriority::DTI;
}

const MtDTI& cEmActBaphoFoundationStart::getDTI() const {
    return cEmActBaphoFoundationStart::DTI;
}

const MtDTI& cEmActNmlOmWait::getDTI() const {
    return cEmActNmlOmWait::DTI;
}

inline cEmActNmlWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlWait::MyDTI cEmActNmlWait::DTI("cEmActNmlWait", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActNmlMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlMove::MyDTI cEmActNmlMove::DTI("cEmActNmlMove", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActNmlTraceMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlTraceMove::MyDTI cEmActNmlTraceMove::DTI("cEmActNmlTraceMove", &::cEmActNormalBase::DTI, 112ul, 0u, 0u);

inline cEmActNmlMoveStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlMoveStop::MyDTI cEmActNmlMoveStop::DTI("cEmActNmlMoveStop", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActNmlTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlTurn::MyDTI cEmActNmlTurn::DTI("cEmActNmlTurn", &::cEmActNormalBase::DTI, 128ul, 0u, 0u);

inline cEmActNmlJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlJump::MyDTI cEmActNmlJump::DTI("cEmActNmlJump", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActPointJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActPointJump::MyDTI cEmActPointJump::DTI("cEmActPointJump", &::cEmActNormalBase::DTI, 192ul, 0u, 0u);

inline cEmActNmlFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlFall::MyDTI cEmActNmlFall::DTI("cEmActNmlFall", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActNmlLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlLanding::MyDTI cEmActNmlLanding::DTI("cEmActNmlLanding", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActReturnTerritoryWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActReturnTerritoryWarp::MyDTI cEmActReturnTerritoryWarp::DTI("cEmActReturnTerritoryWarp", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActBackMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActBackMove::MyDTI cEmActBackMove::DTI("cEmActBackMove", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActStepMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActStepMove::MyDTI cEmActStepMove::DTI("cEmActStepMove", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActAroundMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAroundMove::MyDTI cEmActAroundMove::DTI("cEmActAroundMove", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActAroundMoveStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAroundMoveStop::MyDTI cEmActAroundMoveStop::DTI("cEmActAroundMoveStop", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActBackTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActBackTurn::MyDTI cEmActBackTurn::DTI("cEmActBackTurn", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActAngryStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAngryStart::MyDTI cEmActAngryStart::DTI("cEmActAngryStart", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActAppear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAppear::MyDTI cEmActAppear::DTI("cEmActAppear", &::cEmActNormalBase::DTI, 96ul, 0u, 0u);

inline cEmActAppearEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAppearEnd::MyDTI cEmActAppearEnd::DTI("cEmActAppearEnd", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActGuardStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActGuardStart::MyDTI cEmActGuardStart::DTI("cEmActGuardStart", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActGuardWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActGuardWait::MyDTI cEmActGuardWait::DTI("cEmActGuardWait", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActGuardEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActGuardEnd::MyDTI cEmActGuardEnd::DTI("cEmActGuardEnd", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActNmlSummonWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlSummonWait::MyDTI cEmActNmlSummonWait::DTI("cEmActNmlSummonWait", &::cEmActNmlWait::DTI, 80ul, 0u, 0u);

inline cEmActNmlSummonAppear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlSummonAppear::MyDTI cEmActNmlSummonAppear::DTI("cEmActNmlSummonAppear", &::cEmActNmlWait::DTI, 80ul, 0u, 0u);

inline cEmActNmlOmWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNmlOmWait::MyDTI cEmActNmlOmWait::DTI("cEmActNmlOmWait", &::cEmActNmlWait::DTI, 80ul, 0u, 0u);

inline cEmActRegenerateStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActRegenerateStart::MyDTI cEmActRegenerateStart::DTI("cEmActRegenerateStart", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActRegenerateSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActRegenerateSet::MyDTI cEmActRegenerateSet::DTI("cEmActRegenerateSet", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActWarpStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActWarpStart::MyDTI cEmActWarpStart::DTI("cEmActWarpStart", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActWarpEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActWarpEnd::MyDTI cEmActWarpEnd::DTI("cEmActWarpEnd", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActErosionRegenerateAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActErosionRegenerateAll::MyDTI cEmActErosionRegenerateAll::DTI("cEmActErosionRegenerateAll", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActErosionRegenerateInit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActErosionRegenerateInit::MyDTI cEmActErosionRegenerateInit::DTI("cEmActErosionRegenerateInit", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActErosionRegeneratePriority::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActErosionRegeneratePriority::MyDTI cEmActErosionRegeneratePriority::DTI("cEmActErosionRegeneratePriority", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActErosionRegenerateSetAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActErosionRegenerateSetAll::MyDTI cEmActErosionRegenerateSetAll::DTI("cEmActErosionRegenerateSetAll", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActErosionRegenerateSetInit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActErosionRegenerateSetInit::MyDTI cEmActErosionRegenerateSetInit::DTI("cEmActErosionRegenerateSetInit", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActErosionRegenerateSetPriority::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActErosionRegenerateSetPriority::MyDTI cEmActErosionRegenerateSetPriority::DTI("cEmActErosionRegenerateSetPriority", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

inline cEmActBaphoFoundationStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActBaphoFoundationStart::MyDTI cEmActBaphoFoundationStart::DTI("cEmActBaphoFoundationStart", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

