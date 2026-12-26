// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmActFly.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cEnemyAction.h"
#include "cpRotateCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEmActFlyMove::getDTI() const {
    return cEmActFlyMove::DTI;
}

__attribute__((weak)) void cEmActFlyMove::init() {
    DDON_STUB("cEmActFlyMove::init")
    /* stub */
}

void cEmActFlyMove::move() {
    cEmActFlyBase::move();
    mpEnemy->setFinalAimPos(mpEnemy->getPos(), mGoalPos, mRotateSpeed);
    MtVector3 vel = nDDOMath::calcVelocityXZ(mMoveSpeed, mpEnemy->getAngle().y);
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE) || !mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
            mRno = 1;
            if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                setMotion(mpParam->getMotNo1(), false, 0, -1.0f, 0.0f, 1.0f);
            }
        }
    case 1:
        mpEnemy->mVelocity = vel;
        endAction();
        break;
    }
}

void cEmActFlyMove::final() {
    this->cEmActFlyBase::final();
}

void cEmActFlyMove::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->cEmActBase::applyWorldOffset(offset, absolute_offset);
    mGoalPos.x = offset.x + mGoalPos.x;
    mGoalPos.y = offset.y + mGoalPos.y;
    mGoalPos.z = offset.z + mGoalPos.z;
}

MtObject* cEmActFlyMove::MyDTI::newInstance() const {
    return new (16u) cEmActFlyMove;
}

const MtDTI& cEmActFlyToHover::getDTI() const {
    return cEmActFlyToHover::DTI;
}

void cEmActFlyToHover::init() {
    this->cEmActFlyBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActFlyToHover::move() {
    this->cEmActFlyBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActFlyToHover::final() {
    this->cEmActFlyBase::final();
}

MtObject* cEmActFlyToHover::MyDTI::newInstance() const {
    return new (16u) cEmActFlyToHover;
}

const MtDTI& cEmActFlyTraceMove::getDTI() const {
    return cEmActFlyTraceMove::DTI;
}

void cEmActFlyTraceMove::init() {
    this->cEmActFlyMove::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActFlyTraceMove::move() {
    mGoalPos = mpEnemy->getTargetPos();
    this->cEmActFlyMove::move();
}

void cEmActFlyTraceMove::final() {
    this->cEmActFlyBase::final();
}

MtObject* cEmActFlyTraceMove::MyDTI::newInstance() const {
    return new (16u) cEmActFlyTraceMove;
}

const MtDTI& cEmActHoverLoop::getDTI() const {
    return cEmActHoverLoop::DTI;
}

void cEmActHoverLoop::init() {
    this->cEmActHoverBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActHoverLoop::move() {
    this->cEmActHoverBase::move();
    endAction();
}

void cEmActHoverLoop::final() {
    this->cEmActHoverBase::final();
}

MtObject* cEmActHoverLoop::MyDTI::newInstance() const {
    return new (16u) cEmActHoverLoop;
}

const MtDTI& cEmActHoverMotion::getDTI() const {
    return cEmActHoverMotion::DTI;
}

void cEmActHoverMotion::init() {
    this->cEmActHoverBase::init();
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
        if (mpEnemy->mMotion[0].mMotionNo != mpParam->getMotNo0()) {
            setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        if (mpEnemy->mMotion[0].mMotionNo != mpParam->getMotNo1()) {
            setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cEmActHoverMotion::move() {
    this->cEmActHoverBase::move();
    if (this->cAction::mRno != 1) {
        if (this->cAction::mRno == 0) {
            if (!isActionMotionEnd(MOT_BASE)) {
                if (!mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
                    this->cAction::mRno = 1;
                    if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                        if (mpEnemy->mMotion[0].mMotionNo != mpParam->getMotNo1()) {
                            setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    }
                }
            } else {
                this->cAction::mRno = 1;
                if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                    if (mpEnemy->mMotion[0].mMotionNo != mpParam->getMotNo1()) {
                        setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                    }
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

void cEmActHoverMotion::final() {
    this->cEmActHoverBase::final();
}

MtObject* cEmActHoverMotion::MyDTI::newInstance() const {
    return new (16u) cEmActHoverMotion;
}

const MtDTI& cEmActHoverMotionStop::getDTI() const {
    return cEmActHoverMotionStop::DTI;
}

void cEmActHoverMotionStop::init() {
    this->cEmActHoverBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActHoverMotionStop::move() {
    this->cEmActHoverBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActHoverMotionStop::final() {
    this->cEmActHoverBase::final();
}

MtObject* cEmActHoverMotionStop::MyDTI::newInstance() const {
    return new (16u) cEmActHoverMotionStop;
}

const MtDTI& cEmActHoverMove::getDTI() const {
    return cEmActHoverMove::DTI;
}

void cEmActHoverMove::init() {
    this->cEmActHoverBase::init();
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
        if (mpEnemy->mMotion[0].mMotionNo != mpParam->getMotNo0()) {
            setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        if (mpEnemy->mMotion[0].mMotionNo != mpParam->getMotNo1()) {
            setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
    if (mpParam->getFParam1() == 0.0f) {
        mMoveSpeed = 15.0f;
    } else {
        mMoveSpeed = mpParam->getFParam0();
    }
}

void cEmActHoverMove::move() {
    cEmActHoverBase::move();
    MtVector3 vel = nDDOMath::calcVelocityXZ(mMoveSpeed, mpEnemy->getAngle().y);
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE) || !mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
            mRno = 1;
            if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                if (mpEnemy->mMotion[MOT_BASE].getMotionNo() != mpParam->getMotNo1()) {
                    setMotion(mpParam->getMotNo1(), false, 0, -1.0f, 0.0f, 1.0f);
                }
            }
        }
    case 1:
        mpEnemy->mVelocity = vel;
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cEmActHoverMove::final() {
    this->cEmActHoverBase::final();
}

MtObject* cEmActHoverMove::MyDTI::newInstance() const {
    return new (16u) cEmActHoverMove;
}

const MtDTI& cEmActHoverToFly::getDTI() const {
    return cEmActHoverToFly::DTI;
}

void cEmActHoverToFly::init() {
    this->cEmActFlyBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActHoverToFly::move() {
    this->cEmActFlyBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActHoverToFly::final() {
    this->cEmActFlyBase::final();
}

MtObject* cEmActHoverToFly::MyDTI::newInstance() const {
    return new (16u) cEmActHoverToFly;
}

const MtDTI& cEmActHoverTraceMove::getDTI() const {
    return cEmActHoverTraceMove::DTI;
}

__attribute__((weak)) void cEmActHoverTraceMove::init() {
    DDON_STUB("cEmActHoverTraceMove::init")
    /* stub */
}

void cEmActHoverTraceMove::move() {
    cEmActHoverBase::move();
    mGoalPos = mpEnemy->getTargetPos();
    mpEnemy->setFinalAimPos(mpEnemy->getPos(), mGoalPos, mRotateSpeed);
    MtVector3 vel = nDDOMath::calcVelocityXZ(mMoveSpeed, mpEnemy->getAngle().y);
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE) || !mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
            mRno = 1;
            if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                if (mpEnemy->mMotion[MOT_BASE].getMotionNo() != mpParam->getMotNo1()) {
                    setMotion(mpParam->getMotNo1(), false, 0, -1.0f, 0.0f, 1.0f);
                }
            }
        }
    case 1:
        mpEnemy->mVelocity = vel;
        endAction();
        break;
    }
}

void cEmActHoverTraceMove::final() {
    this->cEmActHoverBase::final();
}

void cEmActHoverTraceMove::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->cEmActBase::applyWorldOffset(offset, absolute_offset);
    mGoalPos.x = offset.x + mGoalPos.x;
    mGoalPos.y = offset.y + mGoalPos.y;
    mGoalPos.z = offset.z + mGoalPos.z;
}

MtObject* cEmActHoverTraceMove::MyDTI::newInstance() const {
    return new (16u) cEmActHoverTraceMove;
}

const MtDTI& cEmActHoverTurn::getDTI() const {
    return cEmActHoverTurn::DTI;
}

__attribute__((weak)) void cEmActHoverTurn::init() {
    DDON_STUB("cEmActHoverTurn::init")
    /* stub */
}

__attribute__((weak)) void cEmActHoverTurn::move() {
    DDON_STUB("cEmActHoverTurn::move")
    /* stub */
}

void cEmActHoverTurn::final() {
    this->cEmActHoverBase::final();
}

MtObject* cEmActHoverTurn::MyDTI::newInstance() const {
    return new (16u) cEmActHoverTurn;
}

const MtDTI& cEmActLanding::getDTI() const {
    return cEmActLanding::DTI;
}

void cEmActLanding::init() {
    this->cEmActFlyBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActLanding::move() {
    this->cEmActFlyBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x20000000ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActLanding::final() {
    this->cEmActFlyBase::final();
}

MtObject* cEmActLanding::MyDTI::newInstance() const {
    return new (16u) cEmActLanding;
}

const MtDTI& cEmActLandingApproach::getDTI() const {
    return cEmActLandingApproach::DTI;
}

void cEmActLandingApproach::init() {
    cEmActHoverBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
            setEndAction(mpParam->getNextAction());
        }
    }
}

void cEmActLandingApproach::move() {
    this->cEmActHoverBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x20000000ul;
}

void cEmActLandingApproach::final() {
    this->cEmActHoverBase::final();
}

MtObject* cEmActLandingApproach::MyDTI::newInstance() const {
    return new (16u) cEmActLandingApproach;
}

const MtDTI& cEmActTakeoff::getDTI() const {
    return cEmActTakeoff::DTI;
}

void cEmActTakeoff::init() {
    this->cEmActHoverBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActTakeoff::move() {
    this->cEmActHoverBase::move();
    uDDOModel* t0 = mpModel;
    if (mpEnemy->isEnemyGroup(nEnemy::EM_GRP_HARPY)) {
        if (t0->mMotion[0].getFrame() >= 17.0f) {
            mpModel->mObjStatus = (mpModel->mObjStatus & 0xFFFFFFFFFFFFF7FCul) | 2050ul;
        }
    }
    if (mpEnemy->isEnemyGroup(nEnemy::EM_GRP_DRAKE)) {
        if (t0->mMotion[0].getFrame() >= 42.0f) {
            mpModel->mObjStatus = (mpModel->mObjStatus & 0xFFFFFFFFFFFFF7FCul) | 2050ul;
        }
    }
    if (mpEnemy->isEnemyGroup(nEnemy::EM_GRP_GRIFFIN)) {
        if (t0->mMotion[0].getFrame() >= 34.0f) {
            mpModel->mObjStatus = (mpModel->mObjStatus & 0xFFFFFFFFFFFFF7FCul) | 2050ul;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActTakeoff::final() {
    this->cEmActHoverBase::final();
}

MtObject* cEmActTakeoff::MyDTI::newInstance() const {
    return new (16u) cEmActTakeoff;
}

inline cEmActTakeoff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActTakeoff::MyDTI cEmActTakeoff::DTI("cEmActTakeoff", &::cEmActHoverBase::DTI, 80ul, 0u, 0u);

inline cEmActHoverLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActHoverLoop::MyDTI cEmActHoverLoop::DTI("cEmActHoverLoop", &::cEmActHoverBase::DTI, 80ul, 0u, 0u);

inline cEmActHoverMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActHoverMove::MyDTI cEmActHoverMove::DTI("cEmActHoverMove", &::cEmActHoverBase::DTI, 96ul, 0u, 0u);

inline cEmActHoverMotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActHoverMotion::MyDTI cEmActHoverMotion::DTI("cEmActHoverMotion", &::cEmActHoverBase::DTI, 80ul, 0u, 0u);

inline cEmActHoverMotionStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActHoverMotionStop::MyDTI cEmActHoverMotionStop::DTI("cEmActHoverMotionStop", &::cEmActHoverBase::DTI, 80ul, 0u, 0u);

inline cEmActHoverTraceMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActHoverTraceMove::MyDTI cEmActHoverTraceMove::DTI("cEmActHoverTraceMove", &::cEmActHoverBase::DTI, 112ul, 0u, 0u);

inline cEmActHoverTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActHoverTurn::MyDTI cEmActHoverTurn::DTI("cEmActHoverTurn", &::cEmActHoverBase::DTI, 96ul, 0u, 0u);

inline cEmActFlyMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActFlyMove::MyDTI cEmActFlyMove::DTI("cEmActFlyMove", &::cEmActFlyBase::DTI, 112ul, 0u, 0u);

inline cEmActFlyTraceMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActFlyTraceMove::MyDTI cEmActFlyTraceMove::DTI("cEmActFlyTraceMove", &::cEmActFlyMove::DTI, 112ul, 0u, 0u);

inline cEmActHoverToFly::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActHoverToFly::MyDTI cEmActHoverToFly::DTI("cEmActHoverToFly", &::cEmActFlyBase::DTI, 80ul, 0u, 0u);

inline cEmActFlyToHover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActFlyToHover::MyDTI cEmActFlyToHover::DTI("cEmActFlyToHover", &::cEmActFlyBase::DTI, 80ul, 0u, 0u);

inline cEmActLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActLanding::MyDTI cEmActLanding::DTI("cEmActLanding", &::cEmActFlyBase::DTI, 80ul, 0u, 0u);

inline cEmActLandingApproach::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActLandingApproach::MyDTI cEmActLandingApproach::DTI("cEmActLandingApproach", &::cEmActHoverBase::DTI, 80ul, 0u, 0u);

