// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cHumanActionClimb.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtRandom.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cHitGeom.h"
#include "cHumanAction.h"
#include "cJumpParamCtrl.h"
#include "cOcdBadStatusHuman.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpActionSelect.h"
#include "cpComponent.h"
#include "cpHugeble.h"
#include "cpIKCtrl.h"
#include "cpInput.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpPivotCtrl.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpSlave.h"
#include "cpStateManager.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
namespace nEnemyClimbUtility { bool calcHitPos(const MtCapsule& cap, const MtVector3& pos, MtVector3* pPos, MtVector3* pNormal, f32 offset); }

const MtDTI& cHumanActCliffClimb::getDTI() const {
    return cHumanActCliffClimb::DTI;
}

__attribute__((weak)) void cHumanActCliffClimb::init() {
    DDON_STUB("cHumanActCliffClimb::init")
    /* stub */
}

__attribute__((weak)) void cHumanActCliffClimb::move() {
    DDON_STUB("cHumanActCliffClimb::move")
    /* stub */
}

void cHumanActCliffClimb::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    if (!mIsClimbIKOff) {
        return;
    }
    mpHuman->mpIKCtrl->setActive(true);
}

void cHumanActCliffClimb::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mStartPos.x = offset.x + mStartPos.x;
    mStartPos.y = offset.y + mStartPos.y;
    mStartPos.z = offset.z + mStartPos.z;
    mEndPos.x = offset.x + mEndPos.x;
    mEndPos.y = offset.y + mEndPos.y;
    mEndPos.z = offset.z + mEndPos.z;
}

__attribute__((weak)) MtObject* cHumanActCliffClimb::MyDTI::newInstance() const {
    DDON_STUB("cHumanActCliffClimb::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cHumanActCliffHang::getDTI() const {
    return cHumanActCliffHang::DTI;
}

__attribute__((weak)) void cHumanActCliffHang::init() {
    DDON_STUB("cHumanActCliffHang::init")
    /* stub */
}

__attribute__((weak)) void cHumanActCliffHang::move() {
    DDON_STUB("cHumanActCliffHang::move")
    /* stub */
}

__attribute__((weak)) void cHumanActCliffHang::final() {
    DDON_STUB("cHumanActCliffHang::final")
    /* stub */
}

void cHumanActCliffHang::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mTurn90EndPos.x = offset.x + mTurn90EndPos.x;
    mTurn90EndPos.y = offset.y + mTurn90EndPos.y;
    mTurn90EndPos.z = offset.z + mTurn90EndPos.z;
}

__attribute__((weak)) void cHumanActCliffHang::moveCliffCheck() {
    DDON_STUB("cHumanActCliffHang::moveCliffCheck")
    /* stub */
}

__attribute__((weak)) bool cHumanActCliffHang::calcCliffQuat(const MtVector3& checkEndPos, bool isWallCheck) {
    DDON_STUB("cHumanActCliffHang::calcCliffQuat")
    return {};
}

__attribute__((weak)) bool cHumanActCliffHang::calcPivotPos(const MtVector3& checkStartPos, const MtVector3& dir, MtVector3& result, bool isSideMove) {
    DDON_STUB("cHumanActCliffHang::calcPivotPos")
    return {};
}

__attribute__((weak)) void cHumanActCliffHang::checkSideWall() {
    DDON_STUB("cHumanActCliffHang::checkSideWall")
    /* stub */
}

void cHumanActCliffHang::moveTurn90() {
    MtVector3 pivot = nDDOMath::lerpConstant(mpHuman->getPivotPos(), mTurn90EndPos, mLarpSpeed);
    if ((pivot - mTurn90EndPos).lengthSq() < 25.0f && !mpHuman->mpRotateCtrl->isBusy()) {
        mIsTurn90 = false;
        pivot = mTurn90EndPos;
        mpHuman->setDefaultRotateSpeed(0.087266475f);
        mpModel->getScrCollisionPtr()->setSleep(false);
    }
    mpHuman->setPivotPos(pivot);
    u32 attr = mpHuman->mMotion[0].mAttr;
    mpHuman->mMotion[0].setAttr(attr | 1);
    attr = mpHuman->mMotion[1].mAttr;
    mpHuman->mMotion[1].setAttr(attr | 1);
}

MtObject* cHumanActCliffHang::MyDTI::newInstance() const {
    return new (16u) cHumanActCliffHang;
}

const MtDTI& cHumanActEnemyClimb::getDTI() const {
    return cHumanActEnemyClimb::DTI;
}

void cHumanActEnemyClimb::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    mUpdateFollowCapsule = false;
    mUpDown = 0;
    mRightLeft = 0;
    mPhaseClimbVert = 0;
    mIsEnd = 0;
    mIsVertical = true;
    mCapMissingTimer = 0.0f;
    mMoveDir.x = MtVector3::Zero.x;
    mMoveDir.y = MtVector3::Zero.y;
    mMoveDir.z = MtVector3::Zero.z;
    mMoveDir.pad_ = 0.0f;
    mKeepDir = false;
    mpHuman->setDDOMotion(MOT_BASE, 603u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setDDOMotion(MOT_BLEND1, 603u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(0u, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->setDrawingSword(false);
}

__attribute__((weak)) void cHumanActEnemyClimb::move() {
    DDON_STUB("cHumanActEnemyClimb::move")
    /* stub */
}

void cHumanActEnemyClimb::final() {
    this->cHumanActBase::final();
    mpHuman->setMotionBlendRate(0u, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    uDDOModel* t1 = mpModel;
    MtVector3 frame56(mpHuman->getAngle());
    t1->setFinalAngleY(frame56.y, -1.0f);
    mpHuman->setPivotActive(false);
}

void cHumanActEnemyClimb::moveAfter() {
    this->cAction::moveAfter();
    if (mUpdateFollowCapsule) {
        if (!mpHuman->mEnemyClimbInfo.mChainBusy) {
            updateFollowCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
        }
    }
    mUpdateFollowCapsule = false;
}

bool cHumanActEnemyClimb::checkEscape() {
    return this->cHumanActEnemyClimbBase::checkEscape();
}

__attribute__((weak)) void cHumanActEnemyClimb::moveClimbVert() {
    DDON_STUB("cHumanActEnemyClimb::moveClimbVert")
    /* stub */
}

__attribute__((weak)) void cHumanActEnemyClimb::moveBeforSlave() {
    DDON_STUB("cHumanActEnemyClimb::moveBeforSlave")
    /* stub */
}

MtObject* cHumanActEnemyClimb::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimb;
}

const MtDTI& cHumanActEnemyClimbBase::getDTI() const {
    return cHumanActEnemyClimbBase::DTI;
}

cHumanActEnemyClimbBase::cHumanActEnemyClimbBase() : mBeginPivotOffset(0.0f, 160.0f, 120.0f), mClimbPivotOffset(0.0f, 100.0f, -20.0f), mIsInterpolateActive(false), mInterpolateVec(MtVector3::Zero), mInterpolateTimer(0.0f), mTimer(0.0f), mMoveTargetPos(MtVector3::Zero), mMoveTargetOffset(MtVector3::Zero) {
}

void cHumanActEnemyClimbBase::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
}

void cHumanActEnemyClimbBase::final() {
    this->cHumanActBase::final();
}

bool cHumanActEnemyClimbBase::checkEscape() {
    if (mpHuman->getActionRequestPtr() == nullptr) {
        return false;
    }
    bool result = false;
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    if (mpHuman->isMaster()) {
        cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
        if (pPlInfo != nullptr) {
            if (pPlInfo->isStaminaEmpty()) {
                mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_ENEMY_CLIMB_STAMINA_END);
                result = true;
            }
        }
        if (mpHuman->isObjStatusOld(32)) {
            f32 LimitDistLenSq = (MtVector3(climbInfo->mStableWMat.m[3]) - mpHuman->mpPivotCtrl->getPivotPos()).lengthSq();
            f32 LimitDist = mpHuman->getComAdjustParam(130);
            if (LimitDistLenSq >= nDDOMath::Sq(LimitDist)) {
                mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_ENEMY_CLIMB_END);
                result = true;
            }
        }
    }
    if (climbInfo->mpModel != nullptr && climbInfo->mpModel->isEnable()) {
        if (climbInfo->mpModel->isDead()) {
            if (mpHuman->isMaster()) {
                mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_ENEMY_CLIMB_END);
            }
            result = true;
        }
    } else {
        uDDOModel* pModel = mpHuman->getClimbEnemy();
        if (pModel != nullptr && pModel->isEnable()) {
            if (pModel->isDead()) {
                if (mpHuman->isMaster()) {
                    mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_ENEMY_CLIMB_END);
                }
                result = true;
            }
        } else {
            mpHuman->getActionRequestPtr()->reqFallAction();
            mpHuman->initEnemyClimbInfo();
            result = true;
        }
    }
    return result;
}

__attribute__((weak)) bool cHumanActEnemyClimbBase::findClimbCapsule2(uDDOModel* pObjModel, uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman, MtVector3& ret_pos, MtQuaternion& ret_quat, MtVector3& ret_push_pos) {
    DDON_STUB("cHumanActEnemyClimbBase::findClimbCapsule2")
    return {};
}

bool cHumanActEnemyClimbBase::findClimbCapsuleError() {
    if (!mpHuman->isMaster()) {
        return true;
    }
    enum {
        CENTER = 0,
        UP = 1,
        DOWN = 2,
        RIGHT = 3,
        LEFT = 4,
        SEARCH_MAX = 5,
    };
    bool Found[SEARCH_MAX];
    MtLineSegment sg[SEARCH_MAX];
    const cHitGeom* Rslt[SEARCH_MAX];
    MtVector3 ResultHitPos[SEARCH_MAX];
    MtVector3 ResultHitNormal[SEARCH_MAX];
    cpObjCollisionBase* pObjColl;
    MtMatrix PlWMat;
    PlWMat.setRotateQuaternion(mpHuman->mQuat);
    PlWMat.m[3] = MtVector4(mpHuman->getPivotPos(), 1.0f);
    MtVector3 push_pos;
    uHuman::cEnemyClimbInfo* pClimbInfo = &mpHuman->mEnemyClimbInfo;
    uDDOModel* pObjModel = pClimbInfo->mpModel;
    if (pObjModel != nullptr) {
        MtVector3 pos = mpHuman->getPivotPos();
        sg[CENTER].p0 = MtVector3(0.0f, 0.0f, -30.0f);
        sg[CENTER].p1 = MtVector3(0.0f, 0.0f, 100.0f);
        sg[UP].p0 = MtVector3(0.0f, 20.0f, -30.0f);
        sg[UP].p1 = MtVector3(0.0f, 20.0f, 0.0f);
        sg[DOWN].p0 = MtVector3(0.0f, -20.0f, -30.0f);
        sg[DOWN].p1 = MtVector3(0.0f, -20.0f, 0.0f);
        sg[RIGHT].p0 = MtVector3(-20.0f, 0.0f, -30.0f);
        sg[RIGHT].p1 = MtVector3(-20.0f, 0.0f, 0.0f);
        sg[LEFT].p0 = MtVector3(20.0f, 0.0f, -30.0f);
        sg[LEFT].p1 = MtVector3(20.0f, 0.0f, 0.0f);
        for (u32 i = 0; i < SEARCH_MAX; i++) {
            sg[i].p0 = sg[i].p0.transformCoord(PlWMat);
            sg[i].p1 = sg[i].p1.transformCoord(PlWMat);
        }
        for (u32 i = 0; i < SEARCH_MAX; i++) {
            pObjColl = pObjModel->getObjCollisionPtr();
            Rslt[i] = pObjColl->findIntersect(sg[i], 64, ResultHitPos[i], ResultHitNormal[i]);
            if (Rslt[i] != nullptr) {
                mNotFoundNodeTime = 0.0f;
                return true;
            }
        }
    }
    mNotFoundNodeTime += mpHuman->getDeltaTime();
    if (mNotFoundNodeTime >= 3.0f) {
        return false;
    }
    return true;
}

void cHumanActEnemyClimbBase::calcCapsuleHitPos(const MtCapsule& cap, const MtVector3& pos, MtVector3& hit_pos, MtVector3& normal) {
    MtVector3 Dir, p, center;
    Dir = cap.p1 - cap.p0;
    if (Dir.length() >= 1.0f) {
        f32 len, ip;
        len = Dir.length();
        Dir = Dir.normalizeFast();
        p = pos - cap.p0;
        ip = Dir.innerProduct(p);
        if (ip <= 0.0f) {
            center = cap.p0;
        } else if (ip > 0.0f && ip < len) {
            center = cap.p0 + Dir * ip;
        } else {
            center = cap.p1;
        }
        normal = pos - center;
    } else {
        normal = pos - cap.p0;
        center = cap.p0;
    }
    normal.setLength(1.0f);
    hit_pos = center + normal * cap.r;
}

__attribute__((weak)) void cHumanActEnemyClimbBase::initFollowCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman) {
    DDON_STUB("cHumanActEnemyClimbBase::initFollowCapsule")
    /* stub */
}

__attribute__((weak)) void cHumanActEnemyClimbBase::updateFollowCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman) {
    DDON_STUB("cHumanActEnemyClimbBase::updateFollowCapsule")
    /* stub */
}

__attribute__((weak)) void cHumanActEnemyClimbBase::followCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman) {
    DDON_STUB("cHumanActEnemyClimbBase::followCapsule")
    /* stub */
}

void cHumanActEnemyClimbBase::storeClimbInfo(uHuman::cEnemyClimbInfo* pClimbInfo, const cHitGeom* pGeom, uDDOModel* pDDOModel) {
    pClimbInfo->mGroupNo = pGeom->mpSrcNode->mIndex;
    pClimbInfo->mNodeNo = pGeom->mpSrcGeom->mIndex;
    pClimbInfo->mShape = pGeom->mpSrcGeom->mShape;
    pClimbInfo->mpModel = pDDOModel;
    switch (pClimbInfo->mShape) {
    case 1:
        pClimbInfo->copyCapsule(pGeom->getCapsule());
        pClimbInfo->mJoint0 = pGeom->mpSrcGeom->mJnt0;
        pClimbInfo->mJoint1 = pGeom->mpSrcGeom->mJnt1;
        pClimbInfo->mOffset0 = pGeom->mpSrcGeom->mOffset0;
        pClimbInfo->mOffset1 = pGeom->mpSrcGeom->mOffset1;
        pClimbInfo->mFlgUseFit = (pGeom->mpSrcGeom->mOption & 1) != 0;
        pClimbInfo->mGeomRadius = pGeom->mpSrcGeom->mRadius;
        break;
    case 0:
        pClimbInfo->copyCapsulefromSphere(pGeom->getSphere());
        pClimbInfo->mJoint0 = pGeom->mpSrcGeom->mJnt0;
        pClimbInfo->mJoint1 = pGeom->mpSrcGeom->mJnt0;
        pClimbInfo->mOffset0 = pGeom->mpSrcGeom->mOffset0;
        pClimbInfo->mOffset1 = pGeom->mpSrcGeom->mOffset0;
        pClimbInfo->mFlgUseFit = false;
        pClimbInfo->mGeomRadius = pGeom->mpSrcGeom->mRadius;
        break;
    default:
        break;
    }
}

__attribute__((weak)) void cHumanActEnemyClimbBase::keepHeadUp(f32 rotSpeed) {
    DDON_STUB("cHumanActEnemyClimbBase::keepHeadUp")
    /* stub */
}

void cHumanActEnemyClimbBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mpHuman->mEnemyClimbInfo.mStableWMat.m[3].x = offset.x + mpHuman->mEnemyClimbInfo.mStableWMat.m[3].x;
    mpHuman->mEnemyClimbInfo.mStableWMat.m[3].y = offset.y + mpHuman->mEnemyClimbInfo.mStableWMat.m[3].y;
    mpHuman->mEnemyClimbInfo.mStableWMat.m[3].z = offset.z + mpHuman->mEnemyClimbInfo.mStableWMat.m[3].z;
}

__attribute__((weak)) void cHumanActEnemyClimbBase::updateInterpolatePos(MtVector3& pos, f32 deltaTime) {
    DDON_STUB("cHumanActEnemyClimbBase::updateInterpolatePos")
    /* stub */
}

__attribute__((weak)) void cHumanActEnemyClimbBase::updateClimbInterpolatePos(uHuman& human) {
    DDON_STUB("cHumanActEnemyClimbBase::updateClimbInterpolatePos")
    /* stub */
}

__attribute__((weak)) void cHumanActEnemyClimbBase::setInterpolatePos4AtkAct(uHuman& human, f32 length) {
    DDON_STUB("cHumanActEnemyClimbBase::setInterpolatePos4AtkAct")
    /* stub */
}

void cHumanActEnemyClimbBase::debugDispTargetPos(uHuman& human) {
}

MtObject* cHumanActEnemyClimbBase::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbBase;
}

const MtDTI& cHumanActEnemyClimbBegin::getDTI() const {
    return cHumanActEnemyClimbBegin::DTI;
}

__attribute__((weak)) void cHumanActEnemyClimbBegin::init() {
    DDON_STUB("cHumanActEnemyClimbBegin::init")
    /* stub */
}

__attribute__((weak)) void cHumanActEnemyClimbBegin::move() {
    DDON_STUB("cHumanActEnemyClimbBegin::move")
    /* stub */
}

void cHumanActEnemyClimbBegin::final() {
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbBegin;
}

const MtDTI& cHumanActEnemyClimbEnd::getDTI() const {
    return cHumanActEnemyClimbEnd::DTI;
}

void cHumanActEnemyClimbEnd::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) == 36) {
        mJumpParamIndex = 8;
        if (mpHuman->getActMgrPtr() != nullptr) {
            if (mpHuman->getActMgrPtr()->getActParam() != nullptr) {
                s32 motNo = mpHuman->getActMgrPtr()->getActParam()->getParam0();
                if (motNo != 604) {
                    if (motNo == 629) {
                        mJumpParamIndex = 24;
                        if (mpHuman->getActionRequestPtr() != nullptr) {
                            mpHuman->getActionRequestPtr()->mLandAction = 146;
                        }
                        mpHuman->setDDOMotion(MOT_BASE, 629u, false, 1u, -1.0f, 0.0f, 1.0f);
                    } else {
                        if (motNo != 605) {
                            mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(motNo), false, 1u, -1.0f, 0.0f, 1.0f);
                        } else {
                            if (mpHuman->getActionRequestPtr() != nullptr) {
                                mpHuman->getActionRequestPtr()->mLandAction = 16;
                            }
                            mpHuman->setDDOMotion(MOT_BASE, 605u, false, 1u, -1.0f, 0.0f, 1.0f);
                        }
                    }
                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                    this->cAction::mRno0 = 0;
                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                    if (mpModel->mIsPawn) {
                        mpHuman->mInvincibleTime = 30.0f;
                    }
                } else {
                    mJumpParamIndex = 10;
                    uHuman* t0 = mpHuman;
                    if (t0->getActionRequestPtr() != nullptr) {
                        t0->getActionRequestPtr()->mLandAction = 15;
                    }
                    if (!t0->isMaster()) {
                        mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        this->cAction::mRno0 = 0;
                        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                        mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                        if (mpModel->mIsPawn) {
                            mpHuman->mInvincibleTime = 30.0f;
                        }
                    } else {
                        if (!t0->uDDOModel::mIsPlayer) {
                            mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            this->cAction::mRno0 = 0;
                            mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                            mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                            if (mpModel->mIsPawn) {
                                mpHuman->mInvincibleTime = 30.0f;
                            }
                        } else {
                            uDDOModel* t1 = mpHuman->getClimbEnemy();
                            if (t1 == nullptr) {
                                mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                this->cAction::mRno0 = 0;
                                mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                if (mpModel->mIsPawn) {
                                    mpHuman->mInvincibleTime = 30.0f;
                                }
                            } else {
                                if (!t1->mIsEnemy) {
                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    this->cAction::mRno0 = 0;
                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                    if (mpModel->mIsPawn) {
                                        mpHuman->mInvincibleTime = 30.0f;
                                    }
                                } else {
                                    uEnemy* pEm = static_cast<uEnemy*>(t1);
                                    if (!pEm->isResetSign()) {
                                        mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        this->cAction::mRno0 = 0;
                                        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                        mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                        if (mpModel->mIsPawn) {
                                            mpHuman->mInvincibleTime = 30.0f;
                                        }
                                    } else {
                                        if (mpHuman->mpContextPlayerInfo == nullptr) {
                                            mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                            this->cAction::mRno0 = 0;
                                            mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                            mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                            if (mpModel->mIsPawn) {
                                                mpHuman->mInvincibleTime = 30.0f;
                                            }
                                        } else {
                                            switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                                case 0:
                                                {
                                                    nDDOUtility::requestOnTutorialFlg(56);
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
                                                    break;
                                                }
                                                case 2:
                                                {
                                                    nDDOUtility::requestOnTutorialFlg(64);
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
                                                    break;
                                                }
                                                case 3:
                                                {
                                                    nDDOUtility::requestOnTutorialFlg(74);
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
                                                    break;
                                                }
                                                case 4:
                                                {
                                                    nDDOUtility::requestOnTutorialFlg(83);
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
                                                    break;
                                                }
                                                default:
                                                {
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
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
            } else {
                if (mpHuman->getActionRequestPtr() != nullptr) {
                    mpHuman->getActionRequestPtr()->mLandAction = 16;
                }
                mpHuman->setDDOMotion(MOT_BASE, 605u, false, 1u, -1.0f, 0.0f, 1.0f);
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                this->cAction::mRno0 = 0;
                mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                if (mpModel->mIsPawn) {
                    mpHuman->mInvincibleTime = 30.0f;
                }
            }
        } else {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mLandAction = 16;
            }
            mpHuman->setDDOMotion(MOT_BASE, 605u, false, 1u, -1.0f, 0.0f, 1.0f);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            this->cAction::mRno0 = 0;
            mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
            mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
            if (mpModel->mIsPawn) {
                mpHuman->mInvincibleTime = 30.0f;
            }
        }
    } else {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
        mJumpParamIndex = 8;
        if (mpHuman->getActMgrPtr() != nullptr) {
            if (mpHuman->getActMgrPtr()->getActParam() == nullptr) {
                if (mpHuman->getActionRequestPtr() != nullptr) {
                    mpHuman->getActionRequestPtr()->mLandAction = 16;
                }
                mpHuman->setDDOMotion(MOT_BASE, 605u, false, 1u, -1.0f, 0.0f, 1.0f);
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                this->cAction::mRno0 = 0;
                mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                if (mpModel->mIsPawn) {
                    mpHuman->mInvincibleTime = 30.0f;
                }
            } else {
                s32 motNo = mpHuman->getActMgrPtr()->getActParam()->getParam0();
                if (motNo != 604) {
                    if (motNo == 629) {
                        mJumpParamIndex = 24;
                        if (mpHuman->getActionRequestPtr() != nullptr) {
                            mpHuman->getActionRequestPtr()->mLandAction = 146;
                        }
                        mpHuman->setDDOMotion(MOT_BASE, 629u, false, 1u, -1.0f, 0.0f, 1.0f);
                    } else {
                        if (motNo != 605) {
                            mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(motNo), false, 1u, -1.0f, 0.0f, 1.0f);
                        } else {
                            if (mpHuman->getActionRequestPtr() != nullptr) {
                                mpHuman->getActionRequestPtr()->mLandAction = 16;
                            }
                            mpHuman->setDDOMotion(MOT_BASE, 605u, false, 1u, -1.0f, 0.0f, 1.0f);
                        }
                    }
                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                    this->cAction::mRno0 = 0;
                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                    if (mpModel->mIsPawn) {
                        mpHuman->mInvincibleTime = 30.0f;
                    }
                } else {
                    mJumpParamIndex = 10;
                    uHuman* t0 = mpHuman;
                    if (t0->getActionRequestPtr() != nullptr) {
                        t0->getActionRequestPtr()->mLandAction = 15;
                    }
                    if (!t0->isMaster()) {
                        mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        this->cAction::mRno0 = 0;
                        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                        mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                        if (mpModel->mIsPawn) {
                            mpHuman->mInvincibleTime = 30.0f;
                        }
                    } else {
                        if (!t0->uDDOModel::mIsPlayer) {
                            mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            this->cAction::mRno0 = 0;
                            mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                            mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                            if (mpModel->mIsPawn) {
                                mpHuman->mInvincibleTime = 30.0f;
                            }
                        } else {
                            uDDOModel* t1 = mpHuman->getClimbEnemy();
                            if (t1 == nullptr) {
                                mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                this->cAction::mRno0 = 0;
                                mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                if (mpModel->mIsPawn) {
                                    mpHuman->mInvincibleTime = 30.0f;
                                }
                            } else {
                                if (!t1->mIsEnemy) {
                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    this->cAction::mRno0 = 0;
                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                    if (mpModel->mIsPawn) {
                                        mpHuman->mInvincibleTime = 30.0f;
                                    }
                                } else {
                                    uEnemy* pEm = static_cast<uEnemy*>(t1);
                                    if (!pEm->isResetSign()) {
                                        mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        this->cAction::mRno0 = 0;
                                        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                        mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                        if (mpModel->mIsPawn) {
                                            mpHuman->mInvincibleTime = 30.0f;
                                        }
                                    } else {
                                        if (mpHuman->mpContextPlayerInfo == nullptr) {
                                            mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                            this->cAction::mRno0 = 0;
                                            mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                            mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                            if (mpModel->mIsPawn) {
                                                mpHuman->mInvincibleTime = 30.0f;
                                            }
                                        } else {
                                            switch (static_cast<unsigned int>(mpHuman->mpContextPlayerInfo->mCurrentJob_pri - 1)) {
                                                case 0:
                                                {
                                                    nDDOUtility::requestOnTutorialFlg(56);
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
                                                    break;
                                                }
                                                case 2:
                                                {
                                                    nDDOUtility::requestOnTutorialFlg(64);
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
                                                    break;
                                                }
                                                case 3:
                                                {
                                                    nDDOUtility::requestOnTutorialFlg(74);
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
                                                    break;
                                                }
                                                case 4:
                                                {
                                                    nDDOUtility::requestOnTutorialFlg(83);
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
                                                    break;
                                                }
                                                default:
                                                {
                                                    mpHuman->setDDOMotion(MOT_BASE, 604u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                                    this->cAction::mRno0 = 0;
                                                    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
                                                    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
                                                    if (mpModel->mIsPawn) {
                                                        mpHuman->mInvincibleTime = 30.0f;
                                                    }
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
        } else {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mLandAction = 16;
            }
            mpHuman->setDDOMotion(MOT_BASE, 605u, false, 1u, -1.0f, 0.0f, 1.0f);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            this->cAction::mRno0 = 0;
            mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
            mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = true;
            if (mpModel->mIsPawn) {
                mpHuman->mInvincibleTime = 30.0f;
            }
        }
    }
}

__attribute__((weak)) void cHumanActEnemyClimbEnd::move() {
    DDON_STUB("cHumanActEnemyClimbEnd::move")
    /* stub */
}

void cHumanActEnemyClimbEnd::final() {
    this->cHumanActBase::final();
    u32 actNo = mpActMgr->getRequestActionNo();
    const cActList* pactList = mpActMgr->mpActList[(actNo >> 12) & 15u];
    if (pactList == nullptr) {
        return;
    }
    if (pactList[actNo & 0xFFFF0FFFu].mState == 260) {
        return;
    }
    mpHuman->initEnemyClimbInfo();
    mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = false;
    MtVector3 frame56(mpHuman->getAngle());
    f32 angleY = frame56.y;
    MtQuaternion frame72(nDDOMath::calcQuaternionFromRotationY(angleY));
    uDDOModel* t1 = mpModel;
    t1->mQuat = frame72;
    t1->updateLocalMatrix();
    mpModel->updateWorldMatrix();
}

MtObject* cHumanActEnemyClimbEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbEnd;
}

const MtDTI& cHumanActEnemyClimbEndure::getDTI() const {
    return cHumanActEnemyClimbEndure::DTI;
}

void cHumanActEnemyClimbEndure::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    mpHuman->setDDOMotion(MOT_BASE, 642u, true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->setDrawingSword(false);
    mpHuman->mIsEnableClimbEndureCancel = false;
    mpHuman->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_ACT);
    mCancelTime = 0.0f;
}

void cHumanActEnemyClimbEndure::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    if (checkEscape()) {
        mpHuman->getActionRequestPtr()->mEndAction = 25;
        endActionNoSend();
    } else {
        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
            mpHuman->mIsEnableClimbEndureCancel = true;
        }
        followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
        if (findClimbCapsuleError()) {
            if (mCancelTime >= 45.0f) {
                mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
            }
            mCancelTime = mCancelTime + mpHuman->mDeltaTime;
        } else {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
            }
        }
    }
}

void cHumanActEnemyClimbEndure::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
    mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
}

MtObject* cHumanActEnemyClimbEndure::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbEndure;
}

const MtDTI& cHumanActEnemyClimbEndureEnd::getDTI() const {
    return cHumanActEnemyClimbEndureEnd::DTI;
}

void cHumanActEnemyClimbEndureEnd::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    mpHuman->setDDOMotion(MOT_BASE, 643u, false, 1u, -1.0f, 0.0f, 1.0f);
}

void cHumanActEnemyClimbEndureEnd::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    if (checkEscape()) {
        return;
    }
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cHumanActEnemyClimbEndureEnd::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbEndureEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbEndureEnd;
}

const MtDTI& cHumanActEnemyClimbJolt::getDTI() const {
    return cHumanActEnemyClimbJolt::DTI;
}

void cHumanActEnemyClimbJolt::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    this->cAction::mRno = 0;
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActParam() != nullptr) {
            u32 t0 = mpHuman->getActMgrPtr()->getActParam()->getParam0();
            mpHuman->setDDOMotion(MOT_BASE, t0, true, 1u, -1.0f, 0.0f, 1.0f);
            mIsSmallJolt = t0 == 50;
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 50u, true, 1u, -1.0f, 0.0f, 1.0f);
            mIsSmallJolt = true;
        }
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 50u, true, 1u, -1.0f, 0.0f, 1.0f);
        mIsSmallJolt = true;
    }
    mIsLoop = false;
}

__attribute__((weak)) void cHumanActEnemyClimbJolt::move() {
    DDON_STUB("cHumanActEnemyClimbJolt::move")
    /* stub */
}

void cHumanActEnemyClimbJolt::final() {
    this->cHumanActBase::final();
    if (mpModel->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbJolt::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbJolt;
}

const MtDTI& cHumanActEnemyClimbJoltEnd::getDTI() const {
    return cHumanActEnemyClimbJoltEnd::DTI;
}

void cHumanActEnemyClimbJoltEnd::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    this->cAction::mRno = 0;
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

__attribute__((weak)) void cHumanActEnemyClimbJoltEnd::move() {
    DDON_STUB("cHumanActEnemyClimbJoltEnd::move")
    /* stub */
}

void cHumanActEnemyClimbJoltEnd::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbJoltEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbJoltEnd;
}

const MtDTI& cHumanActEnemyClimbLargeJolt::getDTI() const {
    return cHumanActEnemyClimbLargeJolt::DTI;
}

void cHumanActEnemyClimbLargeJolt::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
        this->cAction::mRno = 0;
        mActType = 0;
        setInterpolatePos4AtkAct(*mpHuman, 20.0f);
        u32 actno = mpHuman->getActMgrPtr()->getActionNo();
        if (actno != 48) {
            if (actno == 52) {
                mpHuman->setDDOMotion(MOT_BASE, 644u, true, 1u, -1.0f, 0.0f, 1.0f);
                mActType = 1;
            } else {
                if (actno == 50) {
                    mpHuman->setDDOMotion(MOT_BASE, 644u, true, 1u, -1.0f, 0.0f, 1.0f);
                    mActType = 0;
                }
            }
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 644u, true, 1u, -1.0f, 0.0f, 1.0f);
            mActType = 2;
        }
        mIsLoop = false;
        mCancelTime = 0.0f;
        mSeqCountNum = 0;
        mSeqCount = 0;
        mOldMotNo = 0;
        mSameMotCount = 0;
        if (mpHuman->uDDOModel::mIsPlayer) {
            mpHuman->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_ACT);
        }
    } else {
        this->cAction::mRno = 0;
        mActType = 0;
        setInterpolatePos4AtkAct(*mpHuman, 20.0f);
        u32 actno = mpHuman->getActMgrPtr()->getActionNo();
        if (actno != 48) {
            if (actno == 52) {
                mpHuman->setDDOMotion(MOT_BASE, 644u, true, 1u, -1.0f, 0.0f, 1.0f);
                mActType = 1;
            } else {
                if (actno == 50) {
                    mpHuman->setDDOMotion(MOT_BASE, 644u, true, 1u, -1.0f, 0.0f, 1.0f);
                    mActType = 0;
                }
            }
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 644u, true, 1u, -1.0f, 0.0f, 1.0f);
            mActType = 2;
        }
        mIsLoop = false;
        mCancelTime = 0.0f;
        mSeqCountNum = 0;
        mSeqCount = 0;
        mOldMotNo = 0;
        mSameMotCount = 0;
        if (mpHuman->uDDOModel::mIsPlayer) {
            mpHuman->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_ACT);
        }
    }
}

__attribute__((weak)) void cHumanActEnemyClimbLargeJolt::move() {
    DDON_STUB("cHumanActEnemyClimbLargeJolt::move")
    /* stub */
}

void cHumanActEnemyClimbLargeJolt::final() {
    this->cHumanActBase::final();
    if (mpModel->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    mpHuman->setPivotActive(false);
    mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
}

MtObject* cHumanActEnemyClimbLargeJolt::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbLargeJolt;
}

const MtDTI& cHumanActEnemyClimbShakeDamageL::getDTI() const {
    return cHumanActEnemyClimbShakeDamageL::DTI;
}

void cHumanActEnemyClimbShakeDamageL::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    this->cAction::mRno = 0;
    mpHuman->setDDOMotion(MOT_BASE, 627u, false, 1u, -1.0f, 0.0f, 1.0f);
    if (!mpHuman->isMaster()) {
        return;
    }
    mLeverGachaChecker.startupLeverGacha(static_cast<int>(mpHuman->getComAdjustParam(80u)), *mpModel);
    mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
    mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cHumanActEnemyClimbShakeDamageL::callLeverGacha);
}

void cHumanActEnemyClimbShakeDamageL::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 36ul;
    if (checkEscape()) {
        return;
    }
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (!mLeverGachaChecker.checkSuccess(*mpModel)) {
        return;
    }
    mpHuman->getActionRequestPtr()->mRequestActionReq = 153;
    this->cAction::mRno = this->cAction::mRno + 1u;
}

void cHumanActEnemyClimbShakeDamageL::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
}

void cHumanActEnemyClimbShakeDamageL::callLeverGacha() {
}

__attribute__((weak)) MtObject* cHumanActEnemyClimbShakeDamageL::MyDTI::newInstance() const {
    DDON_STUB("cHumanActEnemyClimbShakeDamageL::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cHumanActEnemyClimbShakeDamageLEnd::getDTI() const {
    return cHumanActEnemyClimbShakeDamageLEnd::DTI;
}

void cHumanActEnemyClimbShakeDamageLEnd::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    mpHuman->setDDOMotion(MOT_BASE, 628u, false, 1u, -1.0f, 0.0f, 1.0f);
}

void cHumanActEnemyClimbShakeDamageLEnd::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 36ul;
    if (checkEscape()) {
        return;
    }
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cHumanActEnemyClimbShakeDamageLEnd::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbShakeDamageLEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbShakeDamageLEnd;
}

const MtDTI& cHumanActEnemyClimbShakeDamageS::getDTI() const {
    return cHumanActEnemyClimbShakeDamageS::DTI;
}

void cHumanActEnemyClimbShakeDamageS::init() {
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    if ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    mpHuman->setDDOMotion(MOT_BASE, 626u, false, 1u, -1.0f, 0.0f, 1.0f);
}

void cHumanActEnemyClimbShakeDamageS::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 36ul;
    if (checkEscape()) {
        return;
    }
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cHumanActEnemyClimbShakeDamageS::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbShakeDamageS::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbShakeDamageS;
}

const MtDTI& cHumanActEnemyClimbShrink::getDTI() const {
    return cHumanActEnemyClimbShrink::DTI;
}

__attribute__((weak)) void cHumanActEnemyClimbShrink::init() {
    DDON_STUB("cHumanActEnemyClimbShrink::init")
    /* stub */
}

void cHumanActEnemyClimbShrink::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x1000024ul;
    if (checkEscape()) {
        return;
    }
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cHumanActEnemyClimbShrink::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbShrink::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbShrink;
}

const MtDTI& cHumanActEnemyClimbStep::getDTI() const {
    return cHumanActEnemyClimbStep::DTI;
}

void cHumanActEnemyClimbStep::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    uHuman* t1 = mpHuman;
    cpActionManager* t2 = t1->getActMgrPtr();
    if ((t2->getActionNo() & 0xFFFFFFFEu) != 36) {
        uHuman* t4 = mpHuman;
        t4->setEnemyClimbPivot(mClimbPivotOffset);
        const f32 t5 = MtVector3::AxisY.x;
        const f32 t6 = MtVector3::AxisY.y;
        const f32 t7 = MtVector3::AxisY.z;
        uHuman* t8 = mpHuman;
        cpActionManager* t9 = t8->getActMgrPtr();
        if (t9 != nullptr) {
            const f32 t10 = MtVector3::AxisX.x;
            const f32 t11 = MtVector3::AxisX.y;
            const f32 t12 = MtVector3::AxisX.z;
            if (t9->getActParam() != nullptr) {
                uHuman* t14 = mpHuman;
                cpActionManager* t15 = t14->getActMgrPtr();
                const cActParam* t16 = t15->getActParam();
                s32 motNo = t16->getParam0();
                if (motNo != 615) {
                    float t17 = -0.0f;
                    if (motNo == 616) {
                        mMoveLVec.x = -t10;
                        mMoveLVec.y = -t11;
                        mMoveLVec.z = -t12;
                        mMoveLVec.pad_ = 0.0f;
                        uHuman* t19 = mpHuman;
                        float t20 = -1.0f;
                        float t21 = 1.0f;
                        t19->setDDOMotion(MOT_BASE, 616u, true, 1u, t20, 0.0f, t21);
                        uHuman* t23 = mpHuman;
                        cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                        t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                    } else {
                        if (motNo == 617) {
                            mMoveLVec.x = t10;
                            mMoveLVec.y = t11;
                            mMoveLVec.z = t12;
                            mMoveLVec.pad_ = 0.0f;
                            uHuman* t19 = mpHuman;
                            float t20 = -1.0f;
                            float t21 = 1.0f;
                            t19->setDDOMotion(MOT_BASE, 617u, true, 1u, t20, 0.0f, t21);
                            uHuman* t23 = mpHuman;
                            cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                            t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        } else {
                            mMoveLVec.x = t5;
                            mMoveLVec.y = t6;
                            mMoveLVec.z = t7;
                            mMoveLVec.pad_ = 0.0f;
                            uHuman* t19 = mpHuman;
                            float t20 = -1.0f;
                            float t21 = 1.0f;
                            t19->setDDOMotion(MOT_BASE, static_cast<u32>(motNo), true, 1u, t20, 0.0f, t21);
                            uHuman* t23 = mpHuman;
                            cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                            t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        }
                    }
                } else {
                    float t18 = -0.0f;
                    mMoveLVec.x = -t5;
                    mMoveLVec.y = -t6;
                    mMoveLVec.z = -t7;
                    mMoveLVec.pad_ = 0.0f;
                    uHuman* t19 = mpHuman;
                    float t20 = -1.0f;
                    float t21 = 1.0f;
                    t19->setDDOMotion(MOT_BASE, 615u, true, 1u, t20, 0.0f, t21);
                    uHuman* t23 = mpHuman;
                    cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                    t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                }
            } else {
                mMoveLVec.x = t5;
                mMoveLVec.y = t6;
                mMoveLVec.z = t7;
                mMoveLVec.pad_ = 0.0f;
                uHuman* t19 = mpHuman;
                float t20 = -1.0f;
                float t21 = 1.0f;
                t19->setDDOMotion(MOT_BASE, 614u, true, 1u, t20, 0.0f, t21);
                uHuman* t23 = mpHuman;
                cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            }
        } else {
            mMoveLVec.x = t5;
            mMoveLVec.y = t6;
            mMoveLVec.z = t7;
            mMoveLVec.pad_ = 0.0f;
            uHuman* t19 = mpHuman;
            float t20 = -1.0f;
            float t21 = 1.0f;
            t19->setDDOMotion(MOT_BASE, 614u, true, 1u, t20, 0.0f, t21);
            uHuman* t23 = mpHuman;
            cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
            t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        }
    } else {
        const f32 t5 = MtVector3::AxisY.x;
        const f32 t6 = MtVector3::AxisY.y;
        const f32 t7 = MtVector3::AxisY.z;
        uHuman* t8 = mpHuman;
        cpActionManager* t9 = t8->getActMgrPtr();
        if (t9 != nullptr) {
            const f32 t10 = MtVector3::AxisX.x;
            const f32 t11 = MtVector3::AxisX.y;
            const f32 t12 = MtVector3::AxisX.z;
            if (t9->getActParam() != nullptr) {
                uHuman* t14 = mpHuman;
                cpActionManager* t15 = t14->getActMgrPtr();
                const cActParam* t16 = t15->getActParam();
                s32 motNo = t16->getParam0();
                if (motNo != 615) {
                    float t17 = -0.0f;
                    if (motNo == 616) {
                        mMoveLVec.x = -t10;
                        mMoveLVec.y = -t11;
                        mMoveLVec.z = -t12;
                        mMoveLVec.pad_ = 0.0f;
                        uHuman* t19 = mpHuman;
                        float t20 = -1.0f;
                        float t21 = 1.0f;
                        t19->setDDOMotion(MOT_BASE, 616u, true, 1u, t20, 0.0f, t21);
                        uHuman* t23 = mpHuman;
                        cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                        t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                    } else {
                        if (motNo == 617) {
                            mMoveLVec.x = t10;
                            mMoveLVec.y = t11;
                            mMoveLVec.z = t12;
                            mMoveLVec.pad_ = 0.0f;
                            uHuman* t19 = mpHuman;
                            float t20 = -1.0f;
                            float t21 = 1.0f;
                            t19->setDDOMotion(MOT_BASE, 617u, true, 1u, t20, 0.0f, t21);
                            uHuman* t23 = mpHuman;
                            cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                            t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        } else {
                            mMoveLVec.x = t5;
                            mMoveLVec.y = t6;
                            mMoveLVec.z = t7;
                            mMoveLVec.pad_ = 0.0f;
                            uHuman* t19 = mpHuman;
                            float t20 = -1.0f;
                            float t21 = 1.0f;
                            t19->setDDOMotion(MOT_BASE, static_cast<u32>(motNo), true, 1u, t20, 0.0f, t21);
                            uHuman* t23 = mpHuman;
                            cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                            t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        }
                    }
                } else {
                    float t18 = -0.0f;
                    mMoveLVec.x = -t5;
                    mMoveLVec.y = -t6;
                    mMoveLVec.z = -t7;
                    mMoveLVec.pad_ = 0.0f;
                    uHuman* t19 = mpHuman;
                    float t20 = -1.0f;
                    float t21 = 1.0f;
                    t19->setDDOMotion(MOT_BASE, 615u, true, 1u, t20, 0.0f, t21);
                    uHuman* t23 = mpHuman;
                    cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                    t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                }
            } else {
                mMoveLVec.x = t5;
                mMoveLVec.y = t6;
                mMoveLVec.z = t7;
                mMoveLVec.pad_ = 0.0f;
                uHuman* t19 = mpHuman;
                float t20 = -1.0f;
                float t21 = 1.0f;
                t19->setDDOMotion(MOT_BASE, 614u, true, 1u, t20, 0.0f, t21);
                uHuman* t23 = mpHuman;
                cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
                t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            }
        } else {
            mMoveLVec.x = t5;
            mMoveLVec.y = t6;
            mMoveLVec.z = t7;
            mMoveLVec.pad_ = 0.0f;
            uHuman* t19 = mpHuman;
            float t20 = -1.0f;
            float t21 = 1.0f;
            t19->setDDOMotion(MOT_BASE, 614u, true, 1u, t20, 0.0f, t21);
            uHuman* t23 = mpHuman;
            cpSequenceCtrl* t24 = t23->getSequenceCtrlPtr();
            t24->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        }
    }
}

__attribute__((weak)) void cHumanActEnemyClimbStep::move() {
    DDON_STUB("cHumanActEnemyClimbStep::move")
    /* stub */
}

void cHumanActEnemyClimbStep::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbStep::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbStep;
}

const MtDTI& cHumanActWallClimb::getDTI() const {
    return cHumanActWallClimb::DTI;
}

void cHumanActWallClimb::init() {
    mClimbQuat = mpModel->mQuat;
    this->cHumanActBase::init();
    mIsMoveStopSide = false;
    mIsTurn90 = false;
    mIsUpRayHit = false;
    mIsUpRayHitCeiling = false;
    mIsDownRayHit = false;
    mIsMoveStopUpDown = false;
    mFindWallNormal.x = MtVector3::AxisZ.x;
    mFindWallNormal.y = MtVector3::AxisZ.y;
    mFindWallNormal.z = MtVector3::AxisZ.z;
    mFindWallNormal.pad_ = 0.0f;
    mUpDown = 0;
    mRightLeft = 0;
    mIsFastMove = false;
    mIsUpMoveWallFind = false;
    f32 _y = mpHuman->getWallClimbPivotOffsetY();
    MtVector3 offset;
    offset.x = 0.0f;
    offset.y = _y;
    offset.z = 0.0f;
    mpHuman->mpPivotCtrl->setPivotOffset(offset);
    mpHuman->mpPivotCtrl->setActive(true);
    mIsEndClimb = false;
    if (!findClimbWall(s32())) {
        mIsEndClimb = true;
    }
    mpHuman->setDefaultRotateSpeed(0.17453295f);
    mpActMgr->getActionNoOld();
    mpHuman->mStaminaCtrl.mSleepDecrease = true;
    calcClimbQuat();
    if (!mpHuman->isMaster()) {
        return;
    }
    if ((mpHuman->mOldCustomWork & 1) == 0) {
        return;
    }
    mpHuman->setDrawingSword(false);
}

__attribute__((weak)) void cHumanActWallClimb::move() {
    DDON_STUB("cHumanActWallClimb::move")
    /* stub */
}

void cHumanActWallClimb::final() {
    mpHuman->mStaminaCtrl.mSleepDecrease = false;
    this->cHumanActWallClimbBase::final();
}

__attribute__((weak)) void cHumanActWallClimb::moveClimbVert() {
    DDON_STUB("cHumanActWallClimb::moveClimbVert")
    /* stub */
}

MtObject* cHumanActWallClimb::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimb;
}

const MtDTI& cHumanActWallClimbBase::getDTI() const {
    return cHumanActWallClimbBase::DTI;
}

void cHumanActWallClimbBase::init() {
    mClimbQuat = mpModel->mQuat;
    this->cHumanActBase::init();
    mIsMoveStopSide = false;
    mIsTurn90 = false;
    mIsUpRayHit = false;
    mIsUpRayHitCeiling = false;
    mIsDownRayHit = false;
    mIsMoveStopUpDown = false;
    mFindWallNormal = MtVector3::AxisZ;
    mUpDown = 0;
    mRightLeft = 0;
    mIsFastMove = false;
    mIsUpMoveWallFind = false;
}

void cHumanActWallClimbBase::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 32768ul;
    mpHuman->setScrCapsuleWallClimb();
    this->cHumanActBase::move();
    mIsUpMoveWallFind = false;
    mIsMoveStopSide = false;
    mIsUpRayHit = false;
    mIsUpRayHitCeiling = false;
    mIsDownRayHit = false;
    mIsMoveStopUpDown = false;
}

void cHumanActWallClimbBase::final() {
    this->cHumanActBase::final();
    if (mpActMgr->mpActList[(mpActMgr->getRequestActionNo() >> 12) & 15u] != nullptr) {
        if (mpActMgr->mpActList[(mpActMgr->getRequestActionNo() >> 12) & 15u][mpActMgr->getRequestActionNo() & 0xFFFF0FFFu].mState != 274) {
            if (mpActMgr->getRequestActionNo() != 61) {
                if (mpActMgr->getRequestActionNo() != 119) {
                    cHumanActWallClimbBase::calcSetSafePos(mpHuman);
                }
            }
        }
    }
    mpHuman->setMotionBlendRate(0u, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getScrCollisionPtr()->mIsSleep = false;
}

void cHumanActWallClimbBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mTurn90EndPos.x = offset.x + mTurn90EndPos.x;
    mTurn90EndPos.y = offset.y + mTurn90EndPos.y;
    mTurn90EndPos.z = offset.z + mTurn90EndPos.z;
}

__attribute__((weak)) bool cHumanActWallClimbBase::findClimbWall(s32 jntNo) {
    DDON_STUB("cHumanActWallClimbBase::findClimbWall")
    return {};
}

__attribute__((weak)) void cHumanActWallClimbBase::calcClimbQuat() {
    DDON_STUB("cHumanActWallClimbBase::calcClimbQuat")
    /* stub */
}

__attribute__((weak)) void cHumanActWallClimbBase::checkSideWall() {
    DDON_STUB("cHumanActWallClimbBase::checkSideWall")
    /* stub */
}

bool cHumanActWallClimbBase::checkMoveUp() {
    MtLineSegment sg;
    MtMatrix mat;
    mat.setRotateQuaternion(mClimbQuat);
    mat.m[3] = MtVector4(mpHuman->getPivotPos(), 1.0f);
    sg.p0 = MtVector3(0.0f, 0.0f, -30.0f).transformCoord(mat);
    sg.p1 = MtVector3(0.0f, 100.0f, -30.0f).transformCoord(mat);
    mCliffCheckStartPos = sg.p1 - (sg.p1 - sg.p0).normalizeFast() * 5.0f;
    sCollision::Param ParamWall(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    ParamWall.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, sCollisionExt::SCR_TARGET_FILTER_PL, 1, true);
    sCollision::TriangleInfo info;
    u32 contact = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, ParamWall);
    if (contact != 0) {
        mIsUpRayHit = true;
        if ((info.getAttribute() & sCollisionExt::SCR_FILTER_CLIMB) != 0) {
            mIsUpMoveWallFind = true;
        } else {
            mIsUpRayHitCeiling = true;
            mUpHitAdjustPos = mpHuman->getPivotPos();
            return false;
        }
    }
    return true;
}

__attribute__((weak)) bool cHumanActWallClimbBase::checkMoveDown() {
    DDON_STUB("cHumanActWallClimbBase::checkMoveDown")
    return {};
}

__attribute__((weak)) bool cHumanActWallClimbBase::checkCliffWall() {
    DDON_STUB("cHumanActWallClimbBase::checkCliffWall")
    return {};
}

__attribute__((weak)) void cHumanActWallClimbBase::moveTurn90() {
    DDON_STUB("cHumanActWallClimbBase::moveTurn90")
    /* stub */
}

void cHumanActWallClimbBase::adjustWall() {
    MtVector3 pos = mpHuman->getPivotPos();
    MtLineSegment sg;
    MtMatrix mat;
    mat.setRotateQuaternion(mpModel->getQuat());
    mat.m[3] = MtVector4(mpHuman->getPivotPos(), 1.0f);
    sg.p0 = MtVector3(0.0f, 0.0f, -100.0f).transformCoord(mat);
    sg.p1 = MtVector3(0.0f, 0.0f, 100.0f).transformCoord(mat);
    sCollision::Param Param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    Param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, sCollisionExt::SCR_TARGET_FILTER_PL, 1, true);
    sCollision::TriangleInfo info;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, Param) != 0) {
        if ((info.getAttribute() & sCollisionExt::SCR_FILTER_WALL) != 0) {
            mpHuman->setPivotPos(info.hit_pos);
        }
    }
}

__attribute__((weak)) void cHumanActWallClimbBase::calcSetSafePos(uHuman* pHm) {
    DDON_STUB("cHumanActWallClimbBase::calcSetSafePos")
    /* stub */
}

bool cHumanActWallClimbBase::checkClimbWallError() {
    sCollision::Param ParamWall(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    ParamWall.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, sCollisionExt::SCR_TARGET_FILTER_PL, 1, true);
    MtLineSegment sg;
    uModel::Joint* pjnt = mpHuman->getJointFromNo(0);
    if (pjnt == nullptr) {
        return false;
    }
    MtMatrix mat;
    mat.setRotateQuaternion(mClimbQuat);
    mat.m[3] = MtVector4(mpHuman->getPivotPos(), 1.0f);
    sg.p0 = MtVector3(0.0f, 0.0f, -50.0f).transformCoord(mat);
    sg.p1 = MtVector3(0.0f, 0.0f, 100.0f).transformCoord(mat);
    sCollision::TriangleInfo info;
    u32 contact = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, ParamWall);
    return contact != 0;
}

MtObject* cHumanActWallClimbBase::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbBase;
}

const MtDTI& cHumanActWallClimbBegin::getDTI() const {
    return cHumanActWallClimbBegin::DTI;
}

__attribute__((weak)) void cHumanActWallClimbBegin::init() {
    DDON_STUB("cHumanActWallClimbBegin::init")
    /* stub */
}

void cHumanActWallClimbBegin::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 0x8000;
    MtVector3 pos;
    if (mpParam->getParam0() == 0) {
        f32 frame = 8.0f;
        MtVector3 frameMove = mClimbPos - mStartPos;
        frameMove.x /= frame;
        frameMove.y /= frame;
        frameMove.z /= frame;
        f32 moveTime = mpModel->getMotionFrame(MOT_BASE);
        if (moveTime > frame) {
            moveTime = frame;
        }
        pos = frameMove * moveTime + mStartPos;
    } else {
        pos = mClimbPos;
    }
    mpHuman->setPivotPos(pos);
    if (mpHuman->isMaster() && mpHuman->getInputPtr()->mMoveInfo.type != 0) {
        const uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
        u32 seq = pMot->getSequence(nHuman::SEQ_PAGE_CANCEL_SEQ);
        if (seq & (1 << nHuman::SEQ_C_MOVE)) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_WALL_CLIMB);
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_WALL_CLIMB);
    }
}

void cHumanActWallClimbBegin::final() {
    this->cHumanActBase::final();
    if (mpActMgr->mpActList[(mpActMgr->getRequestActionNo() >> 12) & 15u] == nullptr) {
        return;
    }
    if (mpActMgr->mpActList[(mpActMgr->getRequestActionNo() >> 12) & 15u][mpActMgr->getRequestActionNo() & 0xFFFF0FFFu].mState != 274) {
        cHumanActWallClimbBase::calcSetSafePos(mpHuman);
    }
}

void cHumanActWallClimbBegin::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mStartPos.x = offset.x + mStartPos.x;
    mStartPos.y = offset.y + mStartPos.y;
    mStartPos.z = offset.z + mStartPos.z;
    mClimbPos.x = offset.x + mClimbPos.x;
    mClimbPos.y = offset.y + mClimbPos.y;
    mClimbPos.z = offset.z + mClimbPos.z;
}

MtObject* cHumanActWallClimbBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbBegin;
}

const MtDTI& cHumanActWallClimbBeginTop::getDTI() const {
    return cHumanActWallClimbBeginTop::DTI;
}

__attribute__((weak)) void cHumanActWallClimbBeginTop::init() {
    DDON_STUB("cHumanActWallClimbBeginTop::init")
    /* stub */
}

__attribute__((weak)) void cHumanActWallClimbBeginTop::move() {
    DDON_STUB("cHumanActWallClimbBeginTop::move")
    /* stub */
}

void cHumanActWallClimbBeginTop::final() {
    this->cHumanActBase::final();
    if (mpActMgr->mpActList[(mpActMgr->getRequestActionNo() >> 12) & 15u] != nullptr) {
        if (mpActMgr->mpActList[(mpActMgr->getRequestActionNo() >> 12) & 15u][mpActMgr->getRequestActionNo() & 0xFFFF0FFFu].mState != 274) {
            cHumanActWallClimbBase::calcSetSafePos(mpHuman);
        }
    }
    mpHuman->getScrCollisionPtr()->mIsSleep = false;
}

void cHumanActWallClimbBeginTop::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mStartPos.x = offset.x + mStartPos.x;
    mStartPos.y = offset.y + mStartPos.y;
    mStartPos.z = offset.z + mStartPos.z;
    mClimbPos.x = offset.x + mClimbPos.x;
    mClimbPos.y = offset.y + mClimbPos.y;
    mClimbPos.z = offset.z + mClimbPos.z;
    mWalkStartPos.x = offset.x + mWalkStartPos.x;
    mWalkStartPos.y = offset.y + mWalkStartPos.y;
    mWalkStartPos.z = offset.z + mWalkStartPos.z;
    mWalkEndPos.x = offset.x + mWalkEndPos.x;
    mWalkEndPos.y = offset.y + mWalkEndPos.y;
    mWalkEndPos.z = offset.z + mWalkEndPos.z;
}

__attribute__((weak)) bool cHumanActWallClimbBeginTop::checkClimbWallError() {
    DDON_STUB("cHumanActWallClimbBeginTop::checkClimbWallError")
    return {};
}

MtObject* cHumanActWallClimbBeginTop::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbBeginTop;
}

const MtDTI& cHumanActWallClimbDetach::getDTI() const {
    return cHumanActWallClimbDetach::DTI;
}

void cHumanActWallClimbDetach::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 714u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    cpScrCollision* t0 = mpModel->getScrCollisionPtr();
    t0->mCap.p0.x = 0.0f;
    t0->mCap.p0.y = 80.0f;
    t0->mCap.p0.z = 0.0f;
    t0->mCap.p0.pad_ = 0.0f;
    t0->mCap.p1.x = 0.0f;
    t0->mCap.p1.y = 140.0f;
    t0->mCap.p1.z = 0.0f;
    t0->mCap.p1.pad_ = 0.0f;
    t0->mCap.r = 2.0f;
}

void cHumanActWallClimbDetach::move() {
    this->cHumanActBase::move();
    if (this->cAction::mRno0 == 1) {
        mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        mpHuman->mIsLandActJudge = true;
    } else {
        if (this->cAction::mRno0 == 0) {
            mpHuman->mObjStatus = mpHuman->mObjStatus | 32768ul;
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mpHuman->setPivotActive(false);
                mpHuman->setPivotOffset(MtVector3::Zero);
                mJumpParamCtrl.initialize(mpHuman, 0u, 10u, false);
                const f32 t0 = uHuman::mScrCapsuleRad;
                const f32 t1 = uHuman::mScrCapsuleUnder.y;
                const f32 t2 = uHuman::mScrCapsuleUnder.z;
                const f32 t3 = uHuman::mScrCapsuleTop.x;
                const f32 t4 = uHuman::mScrCapsuleTop.y;
                const f32 t5 = uHuman::mScrCapsuleTop.z;
                mpModel->getScrCollisionPtr()->mCap.p0.x = uHuman::mScrCapsuleUnder.x;
                mpModel->getScrCollisionPtr()->mCap.p0.y = t1;
                mpModel->getScrCollisionPtr()->mCap.p0.z = t2;
                mpModel->getScrCollisionPtr()->mCap.p0.pad_ = 0.0f;
                mpModel->getScrCollisionPtr()->mCap.p1.x = t3;
                mpModel->getScrCollisionPtr()->mCap.p1.y = t4;
                mpModel->getScrCollisionPtr()->mCap.p1.z = t5;
                mpModel->getScrCollisionPtr()->mCap.p1.pad_ = 0.0f;
                mpModel->getScrCollisionPtr()->mCap.r = t0;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cHumanActWallClimbDetach::final() {
    this->cHumanActBase::final();
}

MtObject* cHumanActWallClimbDetach::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbDetach;
}

const MtDTI& cHumanActWallClimbFastMove::getDTI() const {
    return cHumanActWallClimbFastMove::DTI;
}

void cHumanActWallClimbFastMove::init() {
    mClimbQuat = mpModel->mQuat;
    this->cHumanActBase::init();
    mIsMoveStopSide = false;
    mIsTurn90 = false;
    mIsUpRayHit = false;
    mIsUpRayHitCeiling = false;
    mIsDownRayHit = false;
    mIsMoveStopUpDown = false;
    mFindWallNormal.x = MtVector3::AxisZ.x;
    mFindWallNormal.y = MtVector3::AxisZ.y;
    mFindWallNormal.z = MtVector3::AxisZ.z;
    mFindWallNormal.pad_ = 0.0f;
    mUpDown = 0;
    mRightLeft = 0;
    mIsFastMove = false;
    mIsUpMoveWallFind = false;
    mpHuman->mpPivotCtrl->setActive(true);
    mpHuman->setDefaultRotateSpeed(3.1415927f);
    mpHuman->getActionRequestPtr()->mEndAction = 57;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mIsSlant = false;
    switch (mpParam->mParam0) {
        case 0:
        {
            mpHuman->setDDOMotion(MOT_BASE, 720u, true, 0u, -1.0f, 0.0f, 1.0f);
            mUpDown = 1;
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
        case 1:
        {
            mpHuman->setDDOMotion(MOT_BASE, 721u, true, 0u, -1.0f, 0.0f, 1.0f);
            mUpDown = 2;
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
        case 2:
        {
            mpHuman->setDDOMotion(MOT_BASE, 723u, true, 0u, -1.0f, 0.0f, 1.0f);
            mRightLeft = 4;
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
        case 3:
        {
            mpHuman->setDDOMotion(MOT_BASE, 722u, true, 0u, -1.0f, 0.0f, 1.0f);
            mRightLeft = 3;
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
        case 4:
        {
            mIsSlant = true;
            mpHuman->setDDOMotion(MOT_BASE, 722u, true, 0u, -1.0f, 0.0f, 1.0f);
            mUpDown = 1;
            mRightLeft = 3;
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
        case 5:
        {
            mIsSlant = true;
            mpHuman->setDDOMotion(MOT_BASE, 723u, true, 0u, -1.0f, 0.0f, 1.0f);
            mUpDown = 1;
            mRightLeft = 4;
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
        case 6:
        {
            mIsSlant = true;
            mpHuman->setDDOMotion(MOT_BASE, 722u, true, 0u, -1.0f, 0.0f, 1.0f);
            mUpDown = 2;
            mRightLeft = 3;
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
        case 7:
        {
            mIsSlant = true;
            mpHuman->setDDOMotion(MOT_BASE, 723u, true, 0u, -1.0f, 0.0f, 1.0f);
            mUpDown = 2;
            mRightLeft = 4;
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
        default:
        {
            mSpeed = mpHuman->getComAdjustParam(79u);
            break;
        }
    }
    mIsFastMove = true;
}

__attribute__((weak)) void cHumanActWallClimbFastMove::move() {
    DDON_STUB("cHumanActWallClimbFastMove::move")
    /* stub */
}

void cHumanActWallClimbFastMove::final() {
    mpHuman->mStaminaCtrl.mSleepDecrease = false;
    this->cHumanActWallClimbBase::final();
}

MtObject* cHumanActWallClimbFastMove::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbFastMove;
}

const MtDTI& cHumanActWallClimbJump::getDTI() const {
    return cHumanActWallClimbJump::DTI;
}

void cHumanActWallClimbJump::init() {
    cHumanActBase::init();
    MtQuaternion quat = mpHuman->getQuat();
    mpHuman->setFinalQuat(quat, -1.0f);
    mpHuman->setDDOMotion(nHuman::MOT_CLIMB_JUMP, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mpHuman->setScrCapsuleWallClimb();
    mpHuman->setPivotActive(true);
    mpHuman->setPivotOffset(MtVector3(0.0f, mpHuman->getWallClimbPivotOffsetY(), 0.0f));
}

void cHumanActWallClimbJump::move() {
    this->cHumanActBase::move();
    if (this->cAction::mRno0 == 1) {
        mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno0 == 0) {
            mpHuman->mObjStatus = mpHuman->mObjStatus | 32768ul;
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mJumpParamCtrl.initialize(mpHuman, 0u, 8u, false);
                cHumanActWallClimbBase::calcSetSafePos(mpHuman);
                mpHuman->setPivotActive(false);
                mpHuman->setPivotOffset(MtVector3::Zero);
                mpHuman->getActionRequestPtr()->mLandAction = 16;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cHumanActWallClimbJump::final() {
    this->cHumanActBase::final();
    if (this->cAction::mRno0 == 0) {
        cHumanActWallClimbBase::calcSetSafePos(mpHuman);
    }
    mpHuman->resetScrCapsule();
}

MtObject* cHumanActWallClimbJump::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbJump;
}

const MtDTI& cHumanActWallClimbLand::getDTI() const {
    return cHumanActWallClimbLand::DTI;
}

__attribute__((weak)) void cHumanActWallClimbLand::init() {
    DDON_STUB("cHumanActWallClimbLand::init")
    /* stub */
}

void cHumanActWallClimbLand::move() {
    float j0;
    this->cHumanActBase::move();
    if (mIsMoveEnd) {
        mpHuman->mAcceleration.y = -2.0f;
        mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    } else {
        mpHuman->mObjStatus = mpHuman->mObjStatus | 32768ul;
        f32 t0 = mLandPos.x;
        f32 t1 = mStartPos.x;
        f32 t2 = mLandPos.y;
        f32 t3 = mStartPos.y;
        f32 t4 = mLandPos.z;
        f32 t5 = mStartPos.z;
        f32 t6 = mpModel->getMotionFrame(0u);
        if ((mpHuman->mDeltaTime + t6) > 8.0f) {
            mIsMoveEnd = true;
            j0 = 8.0f;
        } else {
            j0 = mpHuman->mDeltaTime + t6;
        }
        f32 t7 = mStartPos.y;
        f32 t8 = mStartPos.z;
        mpHuman->mPos.x = mStartPos.x + (j0 * (0.125f * (t0 - t1)));
        mpHuman->mPos.y = t7 + (j0 * (0.125f * (t2 - t3)));
        mpHuman->mPos.z = t8 + (j0 * (0.125f * (t4 - t5)));
        mpHuman->mPos.pad_ = 0.0f;
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cHumanActWallClimbLand::final() {
    this->cHumanActBase::final();
}

void cHumanActWallClimbLand::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mStartPos.x = offset.x + mStartPos.x;
    mStartPos.y = offset.y + mStartPos.y;
    mStartPos.z = offset.z + mStartPos.z;
    mLandPos.x = offset.x + mLandPos.x;
    mLandPos.y = offset.y + mLandPos.y;
    mLandPos.z = offset.z + mLandPos.z;
}

MtObject* cHumanActWallClimbLand::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbLand;
}

const MtDTI& cHumanActWallClimbShrink::getDTI() const {
    return cHumanActWallClimbShrink::DTI;
}

void cHumanActWallClimbShrink::init() {
    mClimbQuat = mpModel->mQuat;
    this->cHumanActBase::init();
    mIsMoveStopSide = false;
    mIsTurn90 = false;
    mIsUpRayHit = false;
    mIsUpRayHitCeiling = false;
    mIsDownRayHit = false;
    mIsMoveStopUpDown = false;
    mFindWallNormal.x = MtVector3::AxisZ.x;
    mFindWallNormal.y = MtVector3::AxisZ.y;
    mFindWallNormal.z = MtVector3::AxisZ.z;
    mFindWallNormal.pad_ = 0.0f;
    mUpDown = 0;
    mRightLeft = 0;
    mIsFastMove = false;
    mIsUpMoveWallFind = false;
    mpHuman->mpPivotCtrl->setActive(true);
    mpHuman->getActionRequestPtr()->mEndAction = 57;
    mpHuman->setDDOMotion(MOT_BASE, mpParam->getParam1(), true, 0u, -1.0f, 0.0f, 1.0f);
    findClimbWall(s32());
    calcClimbQuat();
}

void cHumanActWallClimbShrink::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 32768ul;
    mpHuman->setScrCapsuleWallClimb();
    this->cHumanActBase::move();
    mIsUpMoveWallFind = false;
    mIsMoveStopSide = false;
    mIsUpRayHit = false;
    mIsUpRayHitCeiling = false;
    mIsDownRayHit = false;
    mIsMoveStopUpDown = false;
    mpModel->mObjStatus = mpModel->mObjStatus | 32768ul;
    if (checkClimbWallError()) {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        mpHuman->getActionRequestPtr()->mEndAction = 25;
        endAction();
    }
}

void cHumanActWallClimbShrink::final() {
    mpHuman->mStaminaCtrl.mSleepDecrease = false;
    this->cHumanActWallClimbBase::final();
}

MtObject* cHumanActWallClimbShrink::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbShrink;
}

__attribute__((weak)) bool nEnemyClimbUtility::calcHitPos(const MtCapsule& cap, const MtVector3& pos, MtVector3* pPos, MtVector3* pNormal, f32 offset) {
    DDON_STUB("nEnemyClimbUtility::calcHitPos")
    return {};
}

inline cHumanActEnemyClimbBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbBase::MyDTI cHumanActEnemyClimbBase::DTI("cHumanActEnemyClimbBase", &::cHumanActBase::DTI, 192ul, 0u, 0u);

inline cHumanActEnemyClimbBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbBegin::MyDTI cHumanActEnemyClimbBegin::DTI("cHumanActEnemyClimbBegin", &::cHumanActEnemyClimbBase::DTI, 336ul, 0u, 0u);

inline cHumanActEnemyClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimb::MyDTI cHumanActEnemyClimb::DTI("cHumanActEnemyClimb", &::cHumanActEnemyClimbBase::DTI, 304ul, 0u, 0u);

inline cHumanActEnemyClimbStep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbStep::MyDTI cHumanActEnemyClimbStep::DTI("cHumanActEnemyClimbStep", &::cHumanActEnemyClimbBase::DTI, 240ul, 0u, 0u);

inline cHumanActEnemyClimbEndure::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbEndure::MyDTI cHumanActEnemyClimbEndure::DTI("cHumanActEnemyClimbEndure", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cHumanActEnemyClimbEndureEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbEndureEnd::MyDTI cHumanActEnemyClimbEndureEnd::DTI("cHumanActEnemyClimbEndureEnd", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cHumanActEnemyClimbJolt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbJolt::MyDTI cHumanActEnemyClimbJolt::DTI("cHumanActEnemyClimbJolt", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cHumanActEnemyClimbLargeJolt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbLargeJolt::MyDTI cHumanActEnemyClimbLargeJolt::DTI("cHumanActEnemyClimbLargeJolt", &::cHumanActEnemyClimbBase::DTI, 224ul, 0u, 0u);

inline cHumanActEnemyClimbJoltEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbJoltEnd::MyDTI cHumanActEnemyClimbJoltEnd::DTI("cHumanActEnemyClimbJoltEnd", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cHumanActEnemyClimbEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbEnd::MyDTI cHumanActEnemyClimbEnd::DTI("cHumanActEnemyClimbEnd", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cHumanActEnemyClimbShakeDamageS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbShakeDamageS::MyDTI cHumanActEnemyClimbShakeDamageS::DTI("cHumanActEnemyClimbShakeDamageS", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cHumanActEnemyClimbShakeDamageL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbShakeDamageL::MyDTI cHumanActEnemyClimbShakeDamageL::DTI("cHumanActEnemyClimbShakeDamageL", &::cHumanActEnemyClimbBase::DTI, 224ul, 0u, 0u);

inline cHumanActEnemyClimbShakeDamageLEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbShakeDamageLEnd::MyDTI cHumanActEnemyClimbShakeDamageLEnd::DTI("cHumanActEnemyClimbShakeDamageLEnd", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cHumanActEnemyClimbShrink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEnemyClimbShrink::MyDTI cHumanActEnemyClimbShrink::DTI("cHumanActEnemyClimbShrink", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cHumanActCliffHang::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCliffHang::MyDTI cHumanActCliffHang::DTI("cHumanActCliffHang", &::cHumanActBase::DTI, 144ul, 0u, 0u);

inline cHumanActCliffClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCliffClimb::MyDTI cHumanActCliffClimb::DTI("cHumanActCliffClimb", &::cHumanActBase::DTI, 160ul, 0u, 0u);

inline cHumanActWallClimbBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimbBase::MyDTI cHumanActWallClimbBase::DTI("cHumanActWallClimbBase", &::cHumanActBase::DTI, 224ul, 0u, 0u);

inline cHumanActWallClimbBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimbBegin::MyDTI cHumanActWallClimbBegin::DTI("cHumanActWallClimbBegin", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanActWallClimbBeginTop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimbBeginTop::MyDTI cHumanActWallClimbBeginTop::DTI("cHumanActWallClimbBeginTop", &::cHumanActBase::DTI, 160ul, 0u, 0u);

inline cHumanActWallClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimb::MyDTI cHumanActWallClimb::DTI("cHumanActWallClimb", &::cHumanActWallClimbBase::DTI, 240ul, 0u, 0u);

inline cHumanActWallClimbLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimbLand::MyDTI cHumanActWallClimbLand::DTI("cHumanActWallClimbLand", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActWallClimbJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimbJump::MyDTI cHumanActWallClimbJump::DTI("cHumanActWallClimbJump", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActWallClimbDetach::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimbDetach::MyDTI cHumanActWallClimbDetach::DTI("cHumanActWallClimbDetach", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActWallClimbFastMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimbFastMove::MyDTI cHumanActWallClimbFastMove::DTI("cHumanActWallClimbFastMove", &::cHumanActWallClimbBase::DTI, 240ul, 0u, 0u);

inline cHumanActWallClimbShrink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallClimbShrink::MyDTI cHumanActWallClimbShrink::DTI("cHumanActWallClimbShrink", &::cHumanActWallClimbBase::DTI, 240ul, 0u, 0u);

