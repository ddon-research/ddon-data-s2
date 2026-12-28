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

bool nEnemyClimbUtility::calcHitPos(const MtCapsule& cap, const MtVector3& pos, MtVector3* pPos, MtVector3* pNormal, f32 offset) {
    bool ret = false;
    MtVector3 HitCenterPos;
    MtVector3 normal;
    MtVector3 hit_pos;
    if ((cap.p1 - cap.p0).length() > 0.01f) {
        MtVector3 n = (cap.p1 - cap.p0).normalizeFast();
        MtVector3 Dir = pos - cap.p0;
        f32 ip = n.innerProduct(Dir);
        if (ip >= 0.0f && ip < (cap.p1 - cap.p0).length()) {
            HitCenterPos = cap.p0 + n * ip;
        } else if (ip < 0.0f) {
            HitCenterPos = cap.p0;
        } else {
            HitCenterPos = cap.p1;
        }
    } else {
        HitCenterPos = cap.p0;
    }
    f32 r = offset + cap.r;
    r = r < 1.0f ? 1.0f : r;
    if ((pos - HitCenterPos).lengthSq() > 0.01f) {
        normal = (pos - HitCenterPos).normalizeFast();
        ret = true;
    } else {
        normal = MtVector3::Zero;
    }
    hit_pos = HitCenterPos + normal * r;
    if (pNormal != nullptr) {
        *pNormal = normal;
    }
    if (pPos != nullptr) {
        *pPos = hit_pos;
    }
    return ret;
}

MtObject* cHumanActEnemyClimbBase::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbBase;
}

cHumanActEnemyClimbBase::cHumanActEnemyClimbBase() : mBeginPivotOffset(0.0f, 160.0f, 120.0f), mClimbPivotOffset(0.0f, 100.0f, -20.0f), mIsInterpolateActive(false), mInterpolateVec(MtVector3::Zero), mInterpolateTimer(0.0f), mTimer(0.0f), mMoveTargetPos(MtVector3::Zero), mMoveTargetOffset(MtVector3::Zero) {
}

void cHumanActEnemyClimbBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mpHuman->mEnemyClimbInfo.mStableWMat.m[3].x = offset.x + mpHuman->mEnemyClimbInfo.mStableWMat.m[3].x;
    mpHuman->mEnemyClimbInfo.mStableWMat.m[3].y = offset.y + mpHuman->mEnemyClimbInfo.mStableWMat.m[3].y;
    mpHuman->mEnemyClimbInfo.mStableWMat.m[3].z = offset.z + mpHuman->mEnemyClimbInfo.mStableWMat.m[3].z;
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

__attribute__((weak)) void cHumanActEnemyClimbBase::initFollowCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman) {
    DDON_STUB("cHumanActEnemyClimbBase::initFollowCapsule")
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

__attribute__((weak)) bool cHumanActEnemyClimbBase::findClimbCapsule2(uDDOModel* pObjModel, uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman, MtVector3& ret_pos, MtQuaternion& ret_quat, MtVector3& ret_push_pos) {
    DDON_STUB("cHumanActEnemyClimbBase::findClimbCapsule2")
    return {};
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

void cHumanActEnemyClimbBase::updateFollowCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman) {
    if (climbInfo->mpModel != nullptr) {
        MtMatrix PlWMat;
        PlWMat.setRotateQuaternion(pHuman->getQuat());
        PlWMat.m[3] = MtVector4(pHuman->getPivotPos(), 1.0f);
        climbInfo->mStableLMat = PlWMat * climbInfo->mOrgCapMat.inverseFast();
    }
}

__attribute__((weak)) void cHumanActEnemyClimbBase::followCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman) {
    DDON_STUB("cHumanActEnemyClimbBase::followCapsule")
    /* stub */
}

void cHumanActEnemyClimbBase::keepHeadUp(f32 rotSpeed) {
    MtQuaternion q, normal_q;
    q = mpHuman->mQuat;
    MtMatrix wmat;
    MtMatrix NormalMat;
    wmat.setRotateQuaternion(q);
    nDDOMath::calcRotateVectorZYPos(NormalMat, wmat.m[2], MtVector3::AxisY, mpHuman->getPivotPos());
    normal_q.setRotationMatrix(NormalMat);
    q = nDDOMath::lerpConstant(q, normal_q, rotSpeed * 0.0174532942f * mpHuman->getDeltaTime());
    mpHuman->setQuat(q);
    mpHuman->setFinalQuat(q, -1.0f);
}

void cHumanActEnemyClimbBase::updateInterpolatePos(MtVector3& pos, f32 deltaTime) {
    if (!mIsInterpolateActive) {
        return;
    }
    s32 jointNo = mpHuman->getClimbJointNo();
    uDDOModel* pEnemy = mpHuman->getClimbEnemy();
    if (pEnemy == nullptr) {
        mIsInterpolateActive = false;
        return;
    }
    MtMatrix worldmat = pEnemy->getWorldMatrix(jointNo);
    MtVector3 targetPos = mMoveTargetOffset.transformCoord(worldmat);
    f32 rate = mTimer / mInterpolateTimer;
    if (rate <= 0.2f) {
        pos = targetPos;
        mIsInterpolateActive = false;
        mInterpolateTimer = 0.0f;
    } else {
        pos = MtVector3::lerp(targetPos, pos, rate);
    }
    mTimer -= deltaTime;
}

__attribute__((weak)) void cHumanActEnemyClimbBase::updateClimbInterpolatePos(uHuman& human) {
    DDON_STUB("cHumanActEnemyClimbBase::updateClimbInterpolatePos")
    /* stub */
}

void cHumanActEnemyClimbBase::setInterpolatePos4AtkAct(uHuman& human, f32 length) {
    if (human.isMaster()) {
        return;
    }
    uDDOModel* pClimbEnemy = human.getClimbEnemy();
    if (!pClimbEnemy || !pClimbEnemy->isEnable()) {
        return;
    }
    MtVector3 offset = human.getClimbJointOffset();
    s32 jointNo = human.getClimbJointNo();
    uHuman::cEnemyClimbInfo* climbInfo = human.getEnemyClimbInfo();
    MtMatrix worldmat = pClimbEnemy->getWorldMatrix(jointNo);
    MtVector3 targetPos = offset.transformCoord(worldmat);
    MtVector3 movevec = targetPos - human.getPivotPos();
    f32 lengthSq = movevec.lengthSq();
    if (jointNo != climbInfo->mJoint0) {
        setInterpolatePos(human.getPivotPos(), targetPos, offset, 10.0f);
        cpObjCollisionBase* pObjColl = pClimbEnemy->getObjCollisionPtr();
        const cHitGeom* pGeom = pObjColl->getGeom(human.getClimbNodeIndex(), human.getClimbGeomIndex());
        if (pGeom) {
            storeClimbInfo(climbInfo, pGeom, pClimbEnemy);
        }
    } else if (lengthSq >= nDDOMath::Sq(length)) {
        setInterpolatePos(human.getPivotPos(), targetPos, offset, 10.0f);
    }
}

void cHumanActEnemyClimbBase::debugDispTargetPos(uHuman& human) {
}

MtObject* cHumanActEnemyClimbBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbBegin;
}

void cHumanActEnemyClimbBegin::init() {
    cHumanActEnemyClimbBase::init();
    mpHuman->initEnemyClimbInfo();
    mTgtQuat = MtQuaternion::Identity;
    mOrgQuat = MtQuaternion::Identity;
    mTgtPos = MtVector3::Zero;
    mOrgPos = MtVector3::Zero;
    mpHuman->mVelocity = MtVector3::Zero;
    mpHuman->mAcceleration = MtVector3::Zero;
    mRno0 = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActParam() != nullptr) {
            mRno0 = mpHuman->getActMgrPtr()->getActParam()->getParam0();
        }
    }
    mpHuman->setDrawingSword(false);
}

__attribute__((weak)) void cHumanActEnemyClimbBegin::move() {
    DDON_STUB("cHumanActEnemyClimbBegin::move")
    /* stub */
}

void cHumanActEnemyClimbBegin::final() {
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimb::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimb;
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

__attribute__((weak)) void cHumanActEnemyClimb::moveBeforSlave() {
    DDON_STUB("cHumanActEnemyClimb::moveBeforSlave")
    /* stub */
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

__attribute__((weak)) void cHumanActEnemyClimb::moveClimbVert() {
    DDON_STUB("cHumanActEnemyClimb::moveClimbVert")
    /* stub */
}

bool cHumanActEnemyClimb::checkEscape() {
    return this->cHumanActEnemyClimbBase::checkEscape();
}

MtObject* cHumanActEnemyClimbStep::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbStep;
}

void cHumanActEnemyClimbStep::init() {
    cHumanActEnemyClimbBase::init();
    const MtVector3 vecTbl[4] = { MtVector3::AxisY, -MtVector3::AxisY, -MtVector3::AxisX, MtVector3::AxisX };
    s32 motNo = 614;
    if (mpHuman->getActMgrPtr() != nullptr && mpHuman->getActMgrPtr()->getActParam() != nullptr) {
        motNo = mpHuman->getActMgrPtr()->getActParam()->getParam0();
    }
    switch (motNo) {
    default:
        mMoveLVec = vecTbl[0];
        break;
    case 617:
        mMoveLVec = vecTbl[3];
        break;
    case 616:
        mMoveLVec = vecTbl[2];
        break;
    case 615:
        mMoveLVec = vecTbl[1];
        break;
    }
    mpHuman->setDDOMotion(motNo, true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

__attribute__((weak)) void cHumanActEnemyClimbStep::move() {
    DDON_STUB("cHumanActEnemyClimbStep::move")
    /* stub */
}

void cHumanActEnemyClimbStep::final() {
    this->cHumanActBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cHumanActEnemyClimbEndure::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbEndure;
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

MtObject* cHumanActEnemyClimbEndureEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbEndureEnd;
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

MtObject* cHumanActEnemyClimbJolt::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbJolt;
}

void cHumanActEnemyClimbJolt::init() {
    cHumanActEnemyClimbBase::init();
    mRno = 0;
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    u32 motNo = 50;
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActParam() != nullptr) {
            motNo = mpHuman->getActMgrPtr()->getActParam()->getParam0();
        }
    }
    mpHuman->setDDOMotion(motNo, true, uModel::Motion::A_NULL_TRANS_OFF, -1.0f, 0.0f, 1.0f);
    if (motNo == 50) {
        mIsSmallJolt = true;
    } else {
        mIsSmallJolt = false;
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

MtObject* cHumanActEnemyClimbLargeJolt::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbLargeJolt;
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

MtObject* cHumanActEnemyClimbJoltEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbJoltEnd;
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

MtObject* cHumanActEnemyClimbEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbEnd;
}

void cHumanActEnemyClimbEnd::init() {
    cHumanActBase::init();
    mNotFoundNodeTime = 0.0f;
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if ((actNo & 0xFFFFFFFEu) != 36) {
        mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    }
    s32 motNo = 605;
    mJumpParamIndex = 8;
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActParam() != nullptr) {
            motNo = mpHuman->getActMgrPtr()->getActParam()->getParam0();
        }
    }
    if (motNo == 605) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->setLandAction(16);
        }
    } else if (motNo == 604) {
        mJumpParamIndex = 10;
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->setLandAction(15);
        }
        if (mpHuman->isMyPlayer()) {
            uDDOModel* pMod = mpHuman->getClimbEnemy();
            if (pMod != nullptr && pMod->isEnemy()) {
                uEnemy* pEm = static_cast<uEnemy*>(pMod);
                if (pEm->isResetSign()) {
                    switch (mpHuman->getJob()) {
                    case nHuman::JOB_ID_01:
                        nDDOUtility::requestOnTutorialFlg(56);
                        break;
                    case nHuman::JOB_ID_03:
                        nDDOUtility::requestOnTutorialFlg(64);
                        break;
                    case nHuman::JOB_ID_04:
                        nDDOUtility::requestOnTutorialFlg(74);
                        break;
                    case nHuman::JOB_ID_05:
                        nDDOUtility::requestOnTutorialFlg(83);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    } else if (motNo == 629) {
        mJumpParamIndex = 24;
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->setLandAction(146);
        }
    }
    mpHuman->setDDOMotion(motNo, false, uModel::Motion::A_NULL_TRANS_OFF, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mRno0 = 0;
    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    mpModel->getScrCollisionPtr()->onNoAngleCapsule();
    if (mpModel->isPawn()) {
        mpHuman->setInvincibleTime(30.0f);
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

MtObject* cHumanActEnemyClimbShakeDamageS::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbShakeDamageS;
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

MtObject* cHumanActEnemyClimbShakeDamageL::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbShakeDamageL;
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

void cHumanActEnemyClimbShakeDamageL::callLeverGacha() {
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

MtObject* cHumanActEnemyClimbShakeDamageLEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbShakeDamageLEnd;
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

MtObject* cHumanActEnemyClimbShrink::MyDTI::newInstance() const {
    return new (16u) cHumanActEnemyClimbShrink;
}

void cHumanActEnemyClimbShrink::init() {
    cHumanActEnemyClimbBase::init();
    u32 motNo = mpActMgr->getActParam()->getParam0();
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if (actNo == nHuman::ACT_HAJIKARE_CLIMB_S || actNo == nHuman::ACT_HAJIKARE_CLIMB_L) {
        if (mpHuman->getJob() == nHuman::JOB_ID_03) {
            motNo += 8;
        }
    }
    mpHuman->setDDOMotion(motNo, false, uModel::Motion::A_NULL_TRANS_OFF, -1.0f, 0.0f, 1.0f);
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

MtObject* cHumanActCliffHang::MyDTI::newInstance() const {
    return new (16u) cHumanActCliffHang;
}

void cHumanActCliffHang::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mTurn90EndPos.x = offset.x + mTurn90EndPos.x;
    mTurn90EndPos.y = offset.y + mTurn90EndPos.y;
    mTurn90EndPos.z = offset.z + mTurn90EndPos.z;
}

void cHumanActCliffHang::init() {
    cHumanActBase::init();
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    mpHuman->setDDOMotion(583, true, 0, -1.0f, 0.0f, 1.0f);
    cContextInterface& pCon = mpHuman->getContextInterface();
    if (!mpHuman->isMaster()) {
        mpHuman->resetPos(pCon.getCliffStartPos());
    }
    MtMatrix CliffMat;
    MtVector3 wallNormal = pCon.getCliffNormal();
    nDDOMath::calcRotateVectorZY(CliffMat, -wallNormal, MtVector3::AxisY);
    MtQuaternion quat;
    quat.setRotationMatrix(CliffMat);
    mpModel->setQuat(quat);
    mpModel->setFinalQuat(quat, -1.0f);
    mCliffQuat = quat;
    mpHuman->setPivotActive(true);
    mpModel->updateLocalMatrix();
    mpModel->updateWorldMatrix();
    mpHuman->setPivotOffset(MtVector3(0.0f, mpHuman->getCliffPivotOffsetY(), 0.0f));
    mpHuman->setPivotPos(pCon.getCliffPos());
    mIsMove = false;
    mIsMoveStop = false;
    mIsRightMove = false;
    mIsTurn90 = false;
    mIsClimbNone = false;
    mIsCalledWaterSe = false;
    mTurnFrame = 5.0f;
    mpHuman->setDefaultRotateSpeed(0.087266475f);
    mpHuman->getScrCollisionPtr()->offFlag(cpScrCollision::FLAG_HIT_LAND_PRECHECK);
    mAkusokuRate = 1.0f;
    mCliffTime = 0.0f;
}

void cHumanActCliffHang::move() {
    cHumanActBase::move();
    if (!mIsCalledWaterSe) {
        if (mpHuman->getMotion(MOT_BASE)->getMotionNo() == 583 && mpHuman->getMotion(MOT_BASE)->getFrame() >= 1.0f && mpHuman->mpHugeble && mpHuman->mpHugeble->isWaterCheck()) {
            f32 depth = mpHuman->mpHugeble->getWaterDepth();
            if (depth >= 110.0f) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(0), 293, mpHuman, mpHuman, 2);
                mIsCalledWaterSe = true;
            }
        }
    }
    cContextInterface& pCon = mpHuman->getContextInterface();
    mpHuman->setIsPhotoModeDisable(true);
    mpModel->mObjStatus |= 0x10;
    MtLineSegment sg;
    sg.p0 = pCon.getCliffPos();
    sg.p1 = sg.p0;
    sg.p0.y += 25.0f;
    sg.p1.y += -25.0f;
    sCollision::TriangleInfo info;
    sCollision::Param Param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    if (!static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, Param)) {
        mpHuman->getActionRequestPtr()->setEndAction(25);
        endAction();
    }
    if (mpHuman->getScrCollisionPtr() && mpHuman->isMaster() && mRno0 && mpHuman->getScrCollisionPtr()->isHitLand()) {
        mpHuman->getActionRequestPtr()->setEndAction(25);
        MtVector3 pos = mpHuman->getJointFromNo(0)->getWorldPos();
        pos -= mpHuman->getQuat().getDirection() * 100.0f;
        mpHuman->mOldPos = pos;
        mpModel->getScrCollisionPtr()->setCapsule(MtCapsule(uHuman::mScrCapsuleUnder, uHuman::mScrCapsuleTop, uHuman::mScrCapsuleRad));
        endAction();
    } else if (!mRno0) {
        if (isActionMotionEnd(MOT_BASE)) {
            ++mRno0;
            mpModel->setDDOMotion(585, true, 0, -1.0f, 0.0f, 1.0f);
        }
    } else {
        mIsMove = false;
        mIsMoveStop = false;
        mIsRightMove = false;
        mIsClimbNone = false;
        pCon.setCliffStartPos(mpHuman->getPos());
        mpHuman->setIsCliffClimb(false);
        if (mIsTurn90) {
            moveTurn90();
        } else {
            pCon.setCliffStartOldPos(mpHuman->getWorldPos());
            moveCliffCheck();
            if (mIsMove) {
                checkSideWall();
                if (!mIsMoveStop) {
                    MtVector3 vec = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
                    MtVector3 result;
                    if (calcPivotPos(mpHuman->getPivotPos(), vec, result, true) && calcCliffQuat(result, true)) {
                        mpHuman->setPivotPos(result);
                    } else {
                        mIsClimbNone = true;
                    }
                } else {
                    mIsClimbNone = true;
                }
            }
            if (!mIsTurn90 && !mIsClimbNone) {
                mpHuman->setIsCliffClimb(true);
            }
            if (mpHuman->isNpc() && mCliffTime >= 150.0f) {
                mpHuman->getActionRequestPtr()->requestAction(25);
            }
            mCliffTime += mpHuman->getDeltaTime();
        }
    }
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

void cHumanActCliffHang::moveCliffCheck() {
    f32 padX;
    if (mpHuman->isMaster()) {
        padX = mpHuman->getActionSelectPtr()->getMoveLvLX();
        if (fabsf(padX) < 0.65f) {
            mpModel->setDDOMotion(nHuman::MOT_CLIFF_HANG_LOOP, false, 0, -1.0f, 0.0f, 1.0f);
            return;
        }
        mIsMove = true;
        if (padX > 0.0f) {
            mIsRightMove = true;
            mpModel->setDDOMotion(nHuman::MOT_CLIFF_HANG_MOVE_RIGHT, false, 0, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(nHuman::MOT_CLIFF_HANG_MOVE_LEFT, false, 0, -1.0f, 0.0f, 1.0f);
        }
    } else {
        MtVector3 pos = mpHuman->getSlavePtr()->getMoveTargetPos();
        MtVector3 targetVec = pos - mpHuman->getWorldPos();
        MtVector3 vecX = mpHuman->getWorldMatrix(-1).m[0].normalizeFast();
        targetVec.y = 0.0f;
        vecX.y = 0.0f;
        f32 length = targetVec.length();
        if (length < 10.0f) {
            mpModel->setDDOMotion(nHuman::MOT_CLIFF_HANG_LOOP, false, 0, -1.0f, 0.0f, 1.0f);
            return;
        }
        targetVec.x /= length;
        targetVec.z /= length;
        padX = vecX.innerProduct(targetVec);
        mIsMove = true;
        if (padX < 0.0f) {
            mIsRightMove = true;
            mpModel->setDDOMotion(nHuman::MOT_CLIFF_HANG_MOVE_RIGHT, false, 0, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(nHuman::MOT_CLIFF_HANG_MOVE_LEFT, false, 0, -1.0f, 0.0f, 1.0f);
        }
    }
    u32 attr = mpHuman->getMotion(MOT_BASE)->getAttr();
    attr |= uModel::Motion::A_NULL_TRANS_OFF;
    mpHuman->getMotion(MOT_BASE)->setAttr(attr);
    mpHuman->setMotionSpeed(0, mAkusokuRate);
}

void cHumanActCliffHang::checkSideWall() {
    enum {
        WALL_SIDE_LEFT,
        WALL_SIDE_RIGHT,
        WALL_SIDE_MAX
    };
    MtLineSegment sg[WALL_SIDE_MAX];
    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, sCollisionExt::SCR_TARGET_FILTER_PL, 1, true);
    
    sg[WALL_SIDE_LEFT].p0 = MtVector3(0.0f, 20.0f, -30.0f);
    sg[WALL_SIDE_LEFT].p1 = MtVector3(40.0f, 20.0f, -30.0f);
    sg[WALL_SIDE_RIGHT].p0 = MtVector3(0.0f, 20.0f, -30.0f);
    sg[WALL_SIDE_RIGHT].p1 = MtVector3(-40.0f, 20.0f, -30.0f);
    MtMatrix feetMat;
    feetMat.setRotateQuaternion(mpHuman->getQuat());
    feetMat.m[3] = MtVector4(mpHuman->getWorldPos(), 1.0f);
    for (u32 i = 0; i < WALL_SIDE_MAX; ++i) {
        sg[i].p0 = sg[i].p0.transformCoord(feetMat);
        sg[i].p1 = sg[i].p1.transformCoord(feetMat);
    }
    sCollision::TriangleInfo feetSide;
    if (!mIsRightMove) {
        u32 con = sCollision::getInstance()->findIntersection(sg[WALL_SIDE_LEFT], false, &feetSide, param);
        if (con && !(con & sCollision::CONTACT_GROUND)) {
            mIsMoveStop = true;
        }
    } else {
        u32 con = sCollision::getInstance()->findIntersection(sg[WALL_SIDE_RIGHT], false, &feetSide, param);
        if (con && !(con & sCollision::CONTACT_GROUND)) {
            mIsMoveStop = true;
        }
    }
    
    bool isNoTurn90Oku = false;
    if (!mIsMoveStop) {
        sg[WALL_SIDE_LEFT].p0 = MtVector3(40.0f, 20.0f, -60.0f);
        sg[WALL_SIDE_LEFT].p1 = MtVector3(40.0f, 20.0f, 100.0f);
        sg[WALL_SIDE_RIGHT].p0 = MtVector3(-40.0f, 20.0f, -60.0f);
        sg[WALL_SIDE_RIGHT].p1 = MtVector3(-40.0f, 20.0f, 100.0f);
        feetMat.setRotateQuaternion(mpHuman->getQuat());
        feetMat.m[3] = MtVector4(mpHuman->getWorldPos(), 1.0f);
        for (u32 i = 0; i < WALL_SIDE_MAX; ++i) {
            sg[i].p0 = sg[i].p0.transformCoord(feetMat);
            sg[i].p1 = sg[i].p1.transformCoord(feetMat);
        }
        if (!mIsRightMove) {
            if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg[WALL_SIDE_LEFT], false, &feetSide, param)) {
                return;
            }
        } else {
            if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg[WALL_SIDE_RIGHT], false, &feetSide, param)) {
                return;
            }
        }
    } else {
        isNoTurn90Oku = true;
    }
    
    sg[WALL_SIDE_LEFT].p0 = MtVector3(0.0f, -30.0f, -30.0f);
    sg[WALL_SIDE_LEFT].p1 = MtVector3(40.0f, -30.0f, -30.0f);
    sg[WALL_SIDE_RIGHT].p0 = MtVector3(0.0f, -30.0f, -30.0f);
    sg[WALL_SIDE_RIGHT].p1 = MtVector3(-40.0f, -30.0f, -30.0f);
    MtMatrix mat;
    mat.setRotateQuaternion(mpHuman->getQuat());
    mat.m[3] = MtVector4(mpHuman->getPivotPos(), 1.0f);
    for (u32 i = 0; i < WALL_SIDE_MAX; ++i) {
        sg[i].p0 = sg[i].p0.transformCoord(mat);
        sg[i].p1 = sg[i].p1.transformCoord(mat);
    }
    bool isHit[WALL_SIDE_MAX] = {};
    MtVector3 wallNormal[WALL_SIDE_MAX];
    MtVector3 wallHitPos[WALL_SIDE_MAX];
    sCollision::TriangleInfo info[WALL_SIDE_MAX];
    bool isNoSideWall = true;
    if (!mIsRightMove) {
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg[WALL_SIDE_LEFT], false, &info[WALL_SIDE_LEFT], param)) {
            if (!(info[WALL_SIDE_LEFT].getAttribute() & sCollisionExt::SCR_FILTER_CLIMB_IGNORE)) {
                isHit[WALL_SIDE_LEFT] = true;
                wallNormal[WALL_SIDE_LEFT] = info[WALL_SIDE_LEFT].hit_plane.getNormal().normalizeFast();
            }
        }
    } else {
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg[WALL_SIDE_RIGHT], false, &info[WALL_SIDE_RIGHT], param)) {
            if (!(info[WALL_SIDE_RIGHT].getAttribute() & sCollisionExt::SCR_FILTER_CLIMB_IGNORE)) {
                isHit[WALL_SIDE_RIGHT] = true;
                wallNormal[WALL_SIDE_RIGHT] = info[WALL_SIDE_RIGHT].hit_plane.getNormal().normalizeFast();
            }
        }
    }
    
    if (isHit[WALL_SIDE_LEFT] || isHit[WALL_SIDE_RIGHT]) {
        isNoSideWall = false;
        MtMatrix CliffMat;
        u32 index = WALL_SIDE_LEFT;
        if (isHit[WALL_SIDE_RIGHT]) {
            index = WALL_SIDE_RIGHT;
        }
        if (wallNormal[index].y < 0.0f) {
            wallNormal[index].y = 0.0f;
            if (wallNormal[index].length() < 0.001f) {
                mIsMoveStop = true;
                return;
            }
        }
        MtVector3 myVecZ = mpHuman->getWorldMatrix(-1).m[2];
        myVecZ.y = 0.0f;
        f32 radian = nDDOMath::calcAngle(myVecZ, -wallNormal[index]);
        if (!(radian <= 1.74532938f)) {
            mIsMoveStop = true;
            return;
        }
        nDDOMath::calcRotateVectorZY(CliffMat, -wallNormal[index], MtVector3::AxisY);
        MtVector3 result;
        if (calcPivotPos(info[index].hit_pos, -wallNormal[index], result, false)) {
            MtQuaternion quat;
            quat.setRotationMatrix(CliffMat);
            mpHuman->setFinalQuat(quat, 0.17453295f);
            mIsMoveStop = true;
            mIsTurn90 = true;
            mTurn90EndPos = result;
            mLarpSpeed = __builtin_fabsf((mpHuman->getPivotPos() - mTurn90EndPos).length() / mTurnFrame);
            mpHuman->getContextInterface().setCliffNormal(wallNormal[index]);
        } else {
            mIsMoveStop = true;
        }
    }
    
    bool checkOkuKabe = true;
    if (isNoSideWall && !isNoTurn90Oku) {
        sg[WALL_SIDE_LEFT].p0 = MtVector3(40.0f, -30.0f, -60.0f);
        sg[WALL_SIDE_LEFT].p1 = MtVector3(40.0f, -30.0f, 30.0f);
        sg[WALL_SIDE_RIGHT].p0 = MtVector3(-40.0f, -30.0f, -60.0f);
        sg[WALL_SIDE_RIGHT].p1 = MtVector3(-40.0f, -30.0f, 30.0f);
        MtMatrix mat;
        mat.setRotateQuaternion(mpHuman->getQuat());
        mat.m[3] = MtVector4(mpHuman->getPivotPos(), 1.0f);
        for (u32 i = 0; i < WALL_SIDE_MAX; ++i) {
            info[i].clearHitInfo();
            isHit[i] = false;
            sg[i].p0 = sg[i].p0.transformCoord(mat);
            sg[i].p1 = sg[i].p1.transformCoord(mat);
        }
        if (!mIsRightMove) {
            if (sCollision::getInstance()->findIntersection(sg[WALL_SIDE_LEFT], false, &info[WALL_SIDE_LEFT], param)) {
                checkOkuKabe = false;
            }
        } else {
            if (sCollision::getInstance()->findIntersection(sg[WALL_SIDE_RIGHT], false, &info[WALL_SIDE_RIGHT], param)) {
                checkOkuKabe = false;
            }
        }
    } else {
        checkOkuKabe = false;
    }
    
    if (checkOkuKabe) {
        sg[WALL_SIDE_LEFT].p0 = MtVector3(40.0f, -30.0f, 30.0f);
        sg[WALL_SIDE_LEFT].p1 = MtVector3(0.0f, -30.0f, 30.0f);
        sg[WALL_SIDE_RIGHT].p0 = MtVector3(-40.0f, -30.0f, 30.0f);
        sg[WALL_SIDE_RIGHT].p1 = MtVector3(0.0f, -30.0f, 30.0f);
        MtMatrix mat;
        mat.setRotateQuaternion(mpHuman->getQuat());
        mat.m[3] = MtVector4(mpHuman->getPivotPos(), 1.0f);
        for (u32 i = 0; i < WALL_SIDE_MAX; ++i) {
            info[i].clearHitInfo();
            isHit[i] = false;
            sg[i].p0 = sg[i].p0.transformCoord(mat);
            sg[i].p1 = sg[i].p1.transformCoord(mat);
        }
        if (!mIsRightMove) {
            if (sCollision::getInstance()->findIntersection(sg[WALL_SIDE_LEFT], false, &info[WALL_SIDE_LEFT], param)) {
                if (!(info[WALL_SIDE_LEFT].getAttribute() & sCollisionExt::SCR_FILTER_CLIMB_IGNORE)) {
                    isHit[WALL_SIDE_LEFT] = true;
                    wallNormal[WALL_SIDE_LEFT] = info[WALL_SIDE_LEFT].hit_plane.getNormal().normalizeFast();
                }
            }
        } else {
            if (sCollision::getInstance()->findIntersection(sg[WALL_SIDE_RIGHT], false, &info[WALL_SIDE_RIGHT], param)) {
                if (!(info[WALL_SIDE_RIGHT].getAttribute() & sCollisionExt::SCR_FILTER_CLIMB_IGNORE)) {
                    isHit[WALL_SIDE_RIGHT] = true;
                    wallNormal[WALL_SIDE_RIGHT] = info[WALL_SIDE_RIGHT].hit_plane.getNormal().normalizeFast();
                }
            }
        }
        if (isHit[WALL_SIDE_LEFT] || isHit[WALL_SIDE_RIGHT]) {
            MtMatrix CliffMat;
            u32 index = WALL_SIDE_LEFT;
            if (isHit[WALL_SIDE_RIGHT]) {
                index = WALL_SIDE_RIGHT;
            }
            if (wallNormal[index].y < 0.0f) {
                wallNormal[index].y = 0.0f;
                if (wallNormal[index].length() < 0.001f) {
                    mIsMoveStop = true;
                    return;
                }
            }
            nDDOMath::calcRotateVectorZY(CliffMat, -wallNormal[index], MtVector3::AxisY);
            MtVector3 result;
            if (calcPivotPos(info[index].hit_pos, -wallNormal[index], result, false)) {
                MtQuaternion quat;
                quat.setRotationMatrix(CliffMat);
                wallHitPos[index] = result;
                MtVector3 newPos = wallHitPos[index];
                MtVector3 backVec = -CliffMat.m[2].normalizeFast();
                newPos += backVec * 30.0f;
                MtVector3 old = newPos;
                if (mIsRightMove) {
                    old += CliffMat.m[0].normalizeFast() * 100.0f;
                } else {
                    old -= CliffMat.m[0].normalizeFast() * 100.0f;
                }
                newPos.y -= 100.0f;
                old.y -= 100.0f;
                if (!mpHuman->checkScrSafePos(newPos, old, true)) {
                    mIsClimbNone = true;
                    mIsMoveStop = true;
                    return;
                }
                mpHuman->setFinalQuat(quat, 0.17453295f);
                mIsMoveStop = true;
                mIsTurn90 = true;
                mTurn90EndPos = wallHitPos[index];
                mLarpSpeed = __builtin_fabsf((mpHuman->getPivotPos() - mTurn90EndPos).length() / mTurnFrame);
                mpHuman->getContextInterface().setCliffNormal(wallNormal[index]);
            } else {
                mIsMoveStop = true;
            }
        }
    }
}

__attribute__((weak)) bool cHumanActCliffHang::calcPivotPos(const MtVector3& checkStartPos, const MtVector3& dir, MtVector3& result, bool isSideMove) {
    DDON_STUB("cHumanActCliffHang::calcPivotPos")
    return {};
}

__attribute__((weak)) bool cHumanActCliffHang::calcCliffQuat(const MtVector3& checkEndPos, bool isWallCheck) {
    DDON_STUB("cHumanActCliffHang::calcCliffQuat")
    return {};
}

void cHumanActCliffHang::final() {
    cHumanActBase::final();
    if (mpActMgr->getRequestActionNo() == 25) {
        mpHuman->setCliffDisableTimer(30.0f);
    }
    if (mpActMgr->getRequestActionNo() != 118) {
        MtVector3 pos = mpHuman->getWorldPos();
        MtLineSegment sg;
        sg.p0 = pos;
        sg.p1 = pos;
        sg.p1 -= mpHuman->getQuat().getDirection() * 100.0f;
        sCollision::TriangleInfo info;
        sCollision::Param Param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
        Param.setCollisionTarget(1, 0x20070101, 1, true);
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, Param)) {
            sg.p1 = info.hit_pos + (sg.p0 - sg.p1).normalizeFast() * 5.0f;
        }
        mpHuman->mOldPos = sg.p1;
        mpModel->getScrCollisionPtr()->setCapsule(MtCapsule(uHuman::mScrCapsuleUnder, uHuman::mScrCapsuleTop, uHuman::mScrCapsuleRad));
    } else {
        cContextInterface& pCon = mpHuman->getContextInterface();
        mpHuman->mOldPos = pCon.getCliffStartOldPos();
    }
    mpModel->getScrCollisionPtr()->setSleep(false);
    mpHuman->getScrCollisionPtr()->onFlag(1);
}

MtObject* cHumanActCliffClimb::MyDTI::newInstance() const {
    return new (16u) cHumanActCliffClimb;
}

void cHumanActCliffClimb::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mStartPos.x = offset.x + mStartPos.x;
    mStartPos.y = offset.y + mStartPos.y;
    mStartPos.z = offset.z + mStartPos.z;
    mEndPos.x = offset.x + mEndPos.x;
    mEndPos.y = offset.y + mEndPos.y;
    mEndPos.z = offset.z + mEndPos.z;
}

void cHumanActCliffClimb::init() {
    cHumanActBase::init();
    mIsShortClimb = false;
    mIsClimbIKOff = false;
    mStartFrame = 0.0f;
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    cContextInterface& pCon = mpHuman->getContextInterface();
    MtMatrix CliffMat;
    MtVector3 wallNormal = pCon.getCliffNormal();
    nDDOMath::calcRotateVectorZY(CliffMat, -wallNormal, MtVector3::AxisY);
    MtQuaternion quat;
    quat.setRotationMatrix(CliffMat);
    mpModel->setQuat(quat);
    mpModel->setFinalQuat(quat, -1.0f);
    u32 actNoOld = mpActMgr->getActionNoOld();
    bool isIk = false;
    mClimbMoveFrame = 30.0f;
    if (actNoOld == nHuman::ACT_CLIFF_HANG) {
        mpModel->setDDOMotion(nHuman::MOT_CLIFF_CLIMB_WALL, true, 0, -1.0f, 0.0f, 1.0f);
        isIk = true;
    } else if (actNoOld == nHuman::ACT_WALL_CLIMB_BEGIN || actNoOld == nHuman::ACT_WALL_CLIMB_BEGIN_AIR || actNoOld == nHuman::ACT_WALL_CLIMB_BEGIN_TOP || actNoOld == nHuman::ACT_WALL_CLIMB || actNoOld == nHuman::ACT_WALL_CLIMB_BEGIN_DOWN || actNoOld == nHuman::ACT_WALL_FASTMOVE_UP || actNoOld == nHuman::ACT_WALL_FASTMOVE_DOWN || actNoOld == nHuman::ACT_WALL_FASTMOVE_LEFT || actNoOld == nHuman::ACT_WALL_FASTMOVE_RIGHT) {
        mStartFrame = 6.0f;
        mpHuman->setPivotActive(true);
        mpHuman->setPivotOffset(MtVector3(0.0f, mpHuman->getCliffPivotOffsetY(), 0.0f));
        mpHuman->setPivotPos(pCon.getCliffPos());
        mpModel->setDDOMotion(nHuman::MOT_CLIFF_CLIMB_WALL, true, 0, 10.0f, mStartFrame, 1.0f);
        mClimbMoveFrame = 24.0f;
        mIsClimbIKOff = true;
        mpHuman->mpIKCtrl->setActive(false);
    } else {
        mpModel->updateLocalMatrix();
        mpModel->updateWorldMatrix();
        mpHuman->setPivotActive(true);
        mpHuman->setPivotOffset(MtVector3(0.0f, mpHuman->getCliffPivotOffsetY(), 0.0f));
        mpHuman->setPivotPos(pCon.getCliffPos());
        mpModel->setDDOMotion(nHuman::MOT_CLIFF_CLIMB, true, 0, -1.0f, 0.0f, 1.0f);
        mIsShortClimb = true;
    }
    mStartPos = pCon.getCliffStartPos();
    mEndPos = pCon.getCliffPos();
    if (mIsShortClimb) {
        mStartPos = mEndPos;
        MtVector3 vec(wallNormal.x, 0.0f, wallNormal.z);
        vec.setLength(1.0f);
        f32 move = mpParam->getParam0() == 1 ? 65.0f : 50.0f;
        mStartPos += vec * move;
        f32 downY = 150.0f + mpHuman->getHeightScaleValue();
        mStartPos.y -= downY;
        mClimbMoveFrame = 30.0f;
    }
    mpHuman->resetPos(pCon.getCliffStartOldPos());
    mIsRotate = false;
    if (isIk && mpHuman->getStateActionPtr()->getStateNo() == cState::STATE_CLIFF) {
        cStateActCliff* pState = static_cast<cStateActCliff*>(mpHuman->getStateActionPtr()->mpCurrentState);
        pState->calcIKPos();
        mIKPos[0] = pState->mIKPos[0];
        mIKPos[1] = pState->mIKPos[1];
    }
}

void cHumanActCliffClimb::move() {
    mpModel->mObjStatus = 16;
    cHumanActBase::move();
    f32 now = mpModel->getMotion(MOT_BASE)->getFrame() - mStartFrame;
    f32 base = 1.0f / mClimbMoveFrame;
    f32 rate = now * base;
    rate = 1.0f < rate ? 1.0f : rate;
    f32 rotate = 16.0f;
    if (!mIsRotate && now >= rotate) {
        mIsRotate = true;
        cContextInterface& pCon = mpHuman->getContextInterface();
        f32 frame = mpModel->getMotion(MOT_BASE)->getFrameMax() - rotate;
        MtVector3 wallNormal = pCon.getCliffNormal() * -1.0f;
        wallNormal.y = 0.0f;
        wallNormal = wallNormal.normalizeFast();
        mpHuman->mpRotateCtrl->setFinalDirByFrame(wallNormal, frame);
    }
    MtVector3 moveVec = mEndPos - mStartPos;
    MtVector3 nowPos = mStartPos + moveVec * rate;
    MtLineSegment sg;
    sg.p1 = nowPos;
    sg.p0 = nowPos;
    MtVector3 vec = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    vec.y = 0.0f;
    if (vec.length() < 0.001f) {
        vec = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    }
    vec.setLength(1.0f);
    sg.p0 += vec * -100.0f;
    sCollision::Param Param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    alignas(sCollision::TriangleInfo) char storage[sizeof(sCollision::TriangleInfo)];
    sCollision::TriangleInfo& HitInfo = *new (storage) sCollision::TriangleInfo;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        nowPos = HitInfo.hit_pos;
        nowPos += vec * -2.5f;
    }
    mpModel->setPos(nowPos);
    if (!mIsShortClimb) {
        mpHuman->requestIK(nIKCtrl::R_ARM, mIKPos[0], 0.0f);
        mpHuman->requestIK(nIKCtrl::L_ARM, mIKPos[1], 0.0f);
    }
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->setPivotActive(false);
        mpModel->mOldPos = mEndPos;
        mpModel->setPos(mEndPos);
        cContextInterface& pCon = mpHuman->getContextInterface();
        MtVector3 wallNormal = pCon.getCliffNormal() * -1.0f;
        wallNormal.y = 0.0f;
        wallNormal = wallNormal.normalizeFast();
        mpHuman->mpRotateCtrl->setFinalDir(wallNormal, -1.0f);
        endAction();
    }
    static_cast<sCollision::SbcLockInfo&>(static_cast<sCollision::SbcInfo&>(HitInfo)).sCollision::SbcLockInfo::~SbcLockInfo();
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

MtObject* cHumanActWallClimbBase::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbBase;
}

void cHumanActWallClimbBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mTurn90EndPos.x = offset.x + mTurn90EndPos.x;
    mTurn90EndPos.y = offset.y + mTurn90EndPos.y;
    mTurn90EndPos.z = offset.z + mTurn90EndPos.z;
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

void cHumanActWallClimbBase::calcSetSafePos(uHuman* pHm) {
    if (!pHm) {
        return;
    }
    MtLineSegment sg;
    MtVector3 safePos = pHm->getPivotPos();
    sg.p1 = safePos;
    sg.p0 = safePos;
    MtVector3 vec = pHm->getWorldMatrix(-1).m[2].normalizeFast();
    vec.y = 0.0f;
    if (vec.length() < 0.001f) {
        vec = pHm->getWorldMatrix(-1).m[2].normalizeFast();
    }
    sg.p1 -= vec * 100.0f;
    safePos = sg.p1;
    sCollision::Param Param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    sCollision::TriangleInfo info;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, Param)) {
        safePos = info.hit_pos;
        safePos += vec * 5.0f;
    }
    f32 safeHeight = 185.0f;
    sg.p0 = safePos;
    sg.p1 = safePos;
    sg.p1.y += safeHeight;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, Param)) {
        safePos = info.hit_pos;
        safePos.y -= safeHeight;
        sg.p0 = info.hit_pos;
        sg.p1 = safePos;
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, Param)) {
            safePos = info.hit_pos;
            safePos.y += 5.0f;
        }
    }
    pHm->mOldPos = safePos;
    pHm->getScrCollisionPtr()->setCapsule(MtCapsule(uHuman::mScrCapsuleUnder, uHuman::mScrCapsuleTop, uHuman::mScrCapsuleRad));
    pHm->mpRotateCtrl->setFinalAngleY(pHm->getFinalAngleY(), 3.14159274f);
    pHm->resetRotationY();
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

bool cHumanActWallClimbBase::findClimbWall(s32 jntNo) {
    if (!mIsDownRayHit && mIsUpRayHitCeiling) {
        mpHuman->setPivotPos(mUpHitAdjustPos);
    }
    MtVector3 p1 = mpHuman->getPivotPos() + -(mpHuman->getWorldMatrix(-1).m[2].normalizeFast() * 50.0f);
    MtVector3 p2 = p1 + mpHuman->getWorldMatrix(-1).m[2].normalizeFast() * 150.0f;
    sCollision::Param ParamWall(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    ParamWall.setCollisionTarget(1, 0x20070101, 1, true);
    MtLineSegment ls(p1, p2);
    sCollision::TriangleInfo info;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, ParamWall)) {
        u32 attr = info.getAttribute();
        if (info.getAttribute() & sCollisionExt::SCR_FILTER_CLIMB) {
            mFindWallNormal = info.hit_plane.getNormal();
            MtMatrix CliffMat;
            nDDOMath::calcRotateVectorZY(CliffMat, -mFindWallNormal, MtVector3::AxisY);
            MtQuaternion quat;
            quat.setRotationMatrix(CliffMat);
            mClimbQuat = quat;
            return true;
        }
    }
    return false;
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

void cHumanActWallClimbBase::moveTurn90() {
    mpHuman->setDefaultRotateSpeed(0.17453295f);
    MtVector3 pivot = nDDOMath::lerpConstant(mpHuman->getPivotPos(), mTurn90EndPos, 5.0f);
    if ((pivot - mTurn90EndPos).lengthSq() < 25.0f && !mpHuman->mpRotateCtrl->isBusy()) {
        mIsTurn90 = false;
        pivot = mTurn90EndPos;
        mpHuman->setDefaultRotateSpeed(0.087266475f);
    }
    mpHuman->setPivotPos(pivot);
    u32 attr = mpHuman->getMotion(MOT_BASE)->getAttr();
    attr |= uModel::Motion::A_NULL_TRANS_OFF;
    mpHuman->getMotion(MOT_BASE)->setAttr(attr);
    attr = mpHuman->getMotion(MOT_BLEND1)->getAttr();
    attr |= uModel::Motion::A_NULL_TRANS_OFF;
    mpHuman->getMotion(MOT_BLEND1)->setAttr(attr);
}

MtObject* cHumanActWallClimbBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbBegin;
}

void cHumanActWallClimbBegin::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mStartPos.x = offset.x + mStartPos.x;
    mStartPos.y = offset.y + mStartPos.y;
    mStartPos.z = offset.z + mStartPos.z;
    mClimbPos.x = offset.x + mClimbPos.x;
    mClimbPos.y = offset.y + mClimbPos.y;
    mClimbPos.z = offset.z + mClimbPos.z;
}

void cHumanActWallClimbBegin::init() {
    cHumanActBase::init();
    
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    
    MtMatrix mat;
    MtVector3 wallNormal = mpHuman->getContextInterface().getWallClimbNormal();
    nDDOMath::calcRotateVectorZY(mat, -wallNormal, MtVector3::AxisY);
    MtQuaternion quat;
    quat.setRotationMatrix(mat);
    
    mpHuman->setPivotActive(true);
    mpHuman->setPivotOffset(MtVector3(0.0f, mpHuman->getWallClimbPivotOffsetY(), 0.0f));
    
    mStartPos = mpHuman->getPivotPos();
    mClimbPos = mpHuman->getContextInterface().getWallClimbPos();
    
    if (mpParam->getParam0() == 0) {
        mpHuman->setDDOMotion(712, true, 1, -1.0f, 0.0f, 1.0f);
        mpHuman->mpRotateCtrl->setFinalQuat(quat, 0.087266475f);
    } else {
        mpHuman->setDDOMotion(724, true, 1, -1.0f, 0.0f, 1.0f);
        mpHuman->mpRotateCtrl->setFinalQuat(quat, 3.14159274f);
    }
    
    mpHuman->resetPos(mClimbPos);
    mpHuman->setScrCapsuleWallClimb();
    
    if (mpHuman->isMaster()) {
        if (mpHuman->isOldCustomWork(1)) {
            mpHuman->setDrawingSword(false);
        }
    }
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

MtObject* cHumanActWallClimbBeginTop::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbBeginTop;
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

void cHumanActWallClimbBeginTop::init() {
    cHumanActBase::init();
    mIsFind = false;
    mWalkEndPos = MtVector3::Zero;
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    mWalkStartPos = mpHuman->getPos();
    MtMatrix mat;
    MtVector3 wallNormal = mpHuman->getContextInterface().getWallClimbNormal();
    nDDOMath::calcRotateVectorZY(mat, -wallNormal, MtVector3::AxisY);
    MtMatrix mat2;
    nDDOMath::calcRotateVectorZY(mat2, wallNormal, MtVector3::AxisY);
    MtVector3 vec = mat2.m[1].normalizeFast();
    if (fabsf(vec.y) > 0.9f) {
        vec = -wallNormal;
        vec.y = 0.0f;
        vec.setLength(1.0f);
    }
    MtLineSegment sg;
    sCollision::Param Param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    sCollision::TriangleInfo info;
    sg.p0 = sg.p1 = mpHuman->getContextInterface().getWallClimbPos();
    sg.p0.y += 200.0f;
    sg.p1.y += -50.0f;
    if (wallNormal.y >= 0.0f) {
        for (u32 i = 0; i < 20; i++) {
            u32 contact = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, Param);
            if (contact) {
                mWalkEndPos = info.hit_pos;
                if (contact & 1) {
                    mIsFind = true;
                    break;
                }
            }
            sg.p0 += vec * 10.0f;
            sg.p1 += vec * 10.0f;
        }
    }
    if (mIsFind) {
        mpHuman->setDDOMotion(637, true, 1, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(637, true, 0, -1.0f, 0.0f, 1.0f);
    }
    uModel::Motion* pMot = mpModel->getMotion(MOT_BASE);
    u32 cnt = 0;
    for (u32 i = 0; i < pMot->getFrameMax(); i++) {
        u32 seq = pMot->calcSequence(1, i, i + 1);
        if (seq & 0x10000) {
            if (cnt == 0) {
                mHokanStartFrame = i;
                cnt++;
            } else {
                mHokanEndFrame = i;
                mHokanFrame = mHokanEndFrame - mHokanStartFrame;
                break;
            }
            i++;
        }
    }
    MtQuaternion quat;
    quat.setRotationMatrix(mat);
    mpHuman->mpRotateCtrl->setFinalQuatByFrame(quat, 15.0f);
    if (mpHuman->isMaster()) {
        if (mpHuman->isOldCustomWork(1)) {
            mpHuman->setDrawingSword(false);
        }
    }
}

void cHumanActWallClimbBeginTop::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 0x8000;
    if (!checkClimbWallError()) {
        mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_FALL);
        endAction();
        return;
    }
    switch (mRno0) {
    case 0:
        if (mpHuman->getMotion(MOT_BASE)->getFrame() >= mHokanStartFrame) {
            mRno0++;
            mpHuman->getScrCollisionPtr()->setSleep(true);
            mpHuman->setPivotOffset(MtVector3(0.0f, mpHuman->getWallClimbPivotOffsetY(), 0.0f));
            mpHuman->setPivotActive(true);
            mStartPos = mpHuman->getPivotPos();
            mClimbPos = mpHuman->getContextInterface().getWallClimbPos();
            mpHuman->setDDOMotion(nHuman::MOT_WALL_CLIMB_BEGIN_TOP, true, 1, 5.0f, mpHuman->getMotion(MOT_BASE)->getFrame(), 1.0f);
        } else {
            if (mIsFind) {
                MtVector3 pos;
                f32 frame = mHokanStartFrame;
                MtVector3 frameMove = mWalkEndPos - mWalkStartPos;
                frameMove.x /= frame;
                frameMove.y /= frame;
                frameMove.z /= frame;
                f32 now = mpHuman->getMotion(MOT_BASE)->getFrame();
                pos = mWalkStartPos + frameMove * now;
                mpHuman->setPos(pos);
            }
            break;
        }
    case 1: {
        MtVector3 pos;
        f32 frame = mHokanFrame;
        MtVector3 frameMove = mClimbPos - mStartPos;
        frameMove.x /= frame;
        frameMove.y /= frame;
        frameMove.z /= frame;
        f32 now = mpHuman->getMotion(MOT_BASE)->getFrame();
        if (now >= mHokanEndFrame) {
            now = mHokanEndFrame;
            mRno0++;
            mpHuman->getScrCollisionPtr()->setSleep(false);
            mpHuman->setScrCapsuleWallClimb();
        }
        pos = mStartPos + frameMove * (now - mHokanStartFrame);
        mpHuman->setPivotPos(pos);
        break;
    }
    case 2:
        if (mpHuman->isMaster()) {
            if (mpHuman->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
                uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
                u32 seq = pMot->getSequence(1);
                if (seq & 0x1) {
                    mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_WALL_CLIMB);
                }
            }
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_WALL_CLIMB);
        }
        break;
    default:
        break;
    }
}

bool cHumanActWallClimbBeginTop::checkClimbWallError() {
    sCollision::Param ParamWall(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
    ParamWall.setCollisionTarget(1, 0x20070101, 1, true);
    
    MtLineSegment sg;
    sg.p0 = mpHuman->getContextInterface().getWallClimbPos();
    sg.p1 = sg.p0;
    
    MtVector3 vecZ = -mpHuman->getContextInterface().getWallClimbNormal();
    vecZ.y = 0.0f;
    if (vecZ.lengthSq() <= 0.001f) {
        return false;
    }
    vecZ.setLength(1.0f);
    sg.p0 -= vecZ * 20.0f;
    sg.p1 += vecZ * 100.0f;
    
    sCollision::TriangleInfo info;
    return static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, ParamWall) != 0;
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

MtObject* cHumanActWallClimb::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimb;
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

void cHumanActWallClimb::move() {
    cHumanActWallClimbBase::move();
    
    if (mpHuman->getActionRequestPtr() == nullptr) {
        endAction();
        return;
    }
    
    if (mIsEndClimb) {
        mpHuman->getActionRequestPtr()->setEndAction(25);
        endAction();
        return;
    }
    
    if (!checkClimbWallError()) {
        mpHuman->getActionRequestPtr()->setEndAction(25);
        endAction();
        return;
    }
    
    mIsMove = false;
    
    if (mIsTurn90) {
        mpHuman->getScrCollisionPtr()->setSleep(true);
        moveTurn90();
        return;
    } else {
        mpHuman->getScrCollisionPtr()->setSleep(false);
    }
    
    moveClimbVert();
    
    if (checkCliffWall() && mUpDown == 1) {
        cContextInterface& pCon = mpHuman->getContextInterface();
        pCon.setCliffNormal(MtVector3(mpHuman->getWorldMatrix(-1).m[2].normalizeFast() * -1.0f));
        mpHuman->getActionRequestPtr()->setEndAction(119);
        endAction();
        return;
    }
    
    if (mIsMove) {
        if (!findClimbWall(0)) {
            mIsMoveStopUpDown = true;
            mIsMoveStopSide = true;
        }
        calcClimbQuat();
        checkSideWall();
    }
    
    if (mIsMoveStopUpDown) {
        u32 attr = mpHuman->mMotion[0].getAttr();
        attr |= 1;
        mpHuman->mMotion[0].setAttr(attr);
    } else {
        u32 attr = mpHuman->mMotion[0].getAttr();
        attr &= ~1u;
        mpHuman->mMotion[0].setAttr(attr);
    }
    
    if (mIsMoveStopSide) {
        u32 attr = mpHuman->mMotion[1].getAttr();
        attr |= 1;
        mpHuman->mMotion[1].setAttr(attr);
    } else {
        u32 attr = mpHuman->mMotion[1].getAttr();
        attr &= ~1u;
        mpHuman->mMotion[1].setAttr(attr);
    }
    
    adjustWall();
}

void cHumanActWallClimb::moveClimbVert() {
    const u32 MotNo[5] = { 0, nHuman::MOT_WALL_CLIMB_UP_90, nHuman::MOT_WALL_CLIMB_DOWN_90, nHuman::MOT_WALL_CLIMB_RIGHT_90, nHuman::MOT_WALL_CLIMB_LEFT_90 };
    MtVector3 LMoveVec(MtVector3::Zero);
    f32 speed = 0.0f;
    const f32 PadMin = 0.63f;
    const f32 PadMax = 0.94f;
    const f32 PadRange = 1.0f - PadMin;
    if (mpHuman->isMaster()) {
        cpInput* pInput = mpHuman->getInputPtr();
        MtVector3 pad;
        pad.x = pInput->mMoveInfo.lvLX;
        pad.y = pInput->mMoveInfo.lvLY;
        pad.z = 0.0f;
        f32 PadLevel = pad.length();
        if (PadLevel >= PadMax) {
            PadLevel = 1.0f;
        }
        if (PadLevel < PadMin) {
            PadLevel = 0.0f;
        }
        f32 PadRate = 0.0f;
        if (PadLevel >= PadMin) {
            PadRate = (PadLevel - PadMin) / PadRange;
        }
        speed = PadRate;
        if (PadLevel > 0.01f) {
            pad.setLength(PadLevel);
            MtVector3 v(-pad.x, pad.y, 0.0f);
            LMoveVec = v;
        } else {
            LMoveVec = MtVector3(0.0f, 0.0f, 0.0f);
        }
    } else {
        MtVector3 tagPos = mpHuman->getSlavePtr()->getMoveTargetPos();
        MtVector3 pos = mpHuman->getPos();
        MtVector3 dir = tagPos - pos;
        f32 length = dir.length();
        MtVector3 lengthpos = dir;
        if (length > 10.0f) {
            dir = dir.normalizeFast();
            bool isRight = true;
            bool isUp = true;
            if (dir.y > 0.0f) {
                isUp = true;
            } else {
                isUp = false;
            }
            dir.y = 0.0f;
            MtVector3 vecX = mpHuman->getWorldMatrix(-1).m[0].normalizeFast();
            f32 naiseki = dir.innerProduct(vecX);
            LMoveVec.x = fabsf(naiseki);
            LMoveVec.y = 1.0f - naiseki;
            if (naiseki < 0.0f) {
                isRight = false;
                LMoveVec.x = -LMoveVec.x;
            }
            if (!isUp) {
                LMoveVec.y = -LMoveVec.y;
            }
            speed = 1.0f;
        }
    }
    mUpDown = 0;
    mRightLeft = 0;
    if (LMoveVec.y >= 0.1f) {
        mUpDown = 1;
    } else if (LMoveVec.y <= -0.1f) {
        mUpDown = 2;
    }
    if (LMoveVec.x <= -0.1f) {
        mRightLeft = 3;
    } else if (LMoveVec.x >= 0.1f) {
        mRightLeft = 4;
    }
    switch (mUpDown) {
    case 1:
        mIsMove = true;
        if (mpHuman->getMotionNo(MOT_BASE) != MotNo[1]) {
            mpHuman->setDDOMotion(MOT_BASE, MotNo[1], false, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 2:
        mIsMove = true;
        if (mpHuman->getMotionNo(MOT_BASE) != MotNo[2]) {
            mpHuman->setDDOMotion(MOT_BASE, MotNo[2], false, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 0:
        mIsMoveStopUpDown = true;
        break;
    }
    switch (mRightLeft) {
    case 3:
        mIsMove = true;
        if (mpHuman->getMotionNo(MOT_BLEND1) != MotNo[3]) {
            mpHuman->setDDOMotion(MOT_BLEND1, MotNo[3], false, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 4:
        mIsMove = true;
        if (mpHuman->getMotionNo(MOT_BLEND1) != MotNo[4]) {
            mpHuman->setDDOMotion(MOT_BLEND1, MotNo[4], false, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 0:
        mIsMoveStopSide = true;
        break;
    }
    if (mpHuman->isAwakeningActive(nDDOModel::AWAKE_TYPE_CLIMB_EM)) {
        speed *= mpHuman->getComAdjustParam(0x8c);
    }
    mpHuman->setMotionSpeed(MOT_BASE, speed);
    mpHuman->setMotionSpeed(MOT_BLEND1, speed);
    f32 blend = sqrt(LMoveVec.x * LMoveVec.x);
    if (mUpDown != 0 || mRightLeft != 0) {
        mpHuman->setMotionBlendRate(MOT_BLEND1, blend);
    }
    if (!checkMoveUp() && mUpDown == 1) {
        mIsMoveStopUpDown = true;
    }
    if (!checkMoveDown() && mUpDown == 2) {
        mIsMoveStopUpDown = true;
    }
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

void cHumanActWallClimb::final() {
    mpHuman->mStaminaCtrl.mSleepDecrease = false;
    this->cHumanActWallClimbBase::final();
}

MtObject* cHumanActWallClimbLand::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbLand;
}

void cHumanActWallClimbLand::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mStartPos.x = offset.x + mStartPos.x;
    mStartPos.y = offset.y + mStartPos.y;
    mStartPos.z = offset.z + mStartPos.z;
    mLandPos.x = offset.x + mLandPos.x;
    mLandPos.y = offset.y + mLandPos.y;
    mLandPos.z = offset.z + mLandPos.z;
}

void cHumanActWallClimbLand::init() {
    cHumanActBase::init();
    mIsMoveEnd = false;
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    MtMatrix mat;
    MtVector3 normal = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    normal.y = 0.0f;
    if (normal.length() < 0.001f) {
        normal = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    }
    nDDOMath::calcRotateVectorZY(mat, normal, MtVector3::AxisY);
    MtQuaternion quat;
    quat.setRotationMatrix(mat);
    mpHuman->setFinalQuatByFrame(quat, 8.0f);
    mStartPos = mpHuman->mPos;
    mLandPos = mpHuman->getContextInterface().getWallClimbLandPos();
    mpHuman->setPivotActive(true);
    MtVector3 offset = mStartPos - mLandPos;
    mpHuman->setPivotOffset(offset);
    if (mpParam->getParam0() != 0) {
        mpHuman->setDDOMotion(608, true, 1, 0.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(607, true, 1, 0.0f, 0.0f, 1.0f);
    }
    mpHuman->setDDOMotion(MOT_BLEND1, 0xffff, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1, 0.0f);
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

MtObject* cHumanActWallClimbJump::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbJump;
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

MtObject* cHumanActWallClimbDetach::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbDetach;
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

MtObject* cHumanActWallClimbFastMove::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbFastMove;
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

MtObject* cHumanActWallClimbShrink::MyDTI::newInstance() const {
    return new (16u) cHumanActWallClimbShrink;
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

const MtDTI& cHumanActEnemyClimbBase::getDTI() const {
    return cHumanActEnemyClimbBase::DTI;
}

const MtDTI& cHumanActEnemyClimbBegin::getDTI() const {
    return cHumanActEnemyClimbBegin::DTI;
}

const MtDTI& cHumanActEnemyClimb::getDTI() const {
    return cHumanActEnemyClimb::DTI;
}

const MtDTI& cHumanActEnemyClimbStep::getDTI() const {
    return cHumanActEnemyClimbStep::DTI;
}

const MtDTI& cHumanActEnemyClimbEndure::getDTI() const {
    return cHumanActEnemyClimbEndure::DTI;
}

const MtDTI& cHumanActEnemyClimbEndureEnd::getDTI() const {
    return cHumanActEnemyClimbEndureEnd::DTI;
}

const MtDTI& cHumanActEnemyClimbJolt::getDTI() const {
    return cHumanActEnemyClimbJolt::DTI;
}

const MtDTI& cHumanActEnemyClimbLargeJolt::getDTI() const {
    return cHumanActEnemyClimbLargeJolt::DTI;
}

const MtDTI& cHumanActEnemyClimbJoltEnd::getDTI() const {
    return cHumanActEnemyClimbJoltEnd::DTI;
}

const MtDTI& cHumanActEnemyClimbEnd::getDTI() const {
    return cHumanActEnemyClimbEnd::DTI;
}

const MtDTI& cHumanActEnemyClimbShakeDamageS::getDTI() const {
    return cHumanActEnemyClimbShakeDamageS::DTI;
}

const MtDTI& cHumanActEnemyClimbShakeDamageL::getDTI() const {
    return cHumanActEnemyClimbShakeDamageL::DTI;
}

const MtDTI& cHumanActEnemyClimbShakeDamageLEnd::getDTI() const {
    return cHumanActEnemyClimbShakeDamageLEnd::DTI;
}

const MtDTI& cHumanActEnemyClimbShrink::getDTI() const {
    return cHumanActEnemyClimbShrink::DTI;
}

const MtDTI& cHumanActCliffHang::getDTI() const {
    return cHumanActCliffHang::DTI;
}

const MtDTI& cHumanActCliffClimb::getDTI() const {
    return cHumanActCliffClimb::DTI;
}

const MtDTI& cHumanActWallClimbBase::getDTI() const {
    return cHumanActWallClimbBase::DTI;
}

const MtDTI& cHumanActWallClimbBegin::getDTI() const {
    return cHumanActWallClimbBegin::DTI;
}

const MtDTI& cHumanActWallClimbBeginTop::getDTI() const {
    return cHumanActWallClimbBeginTop::DTI;
}

const MtDTI& cHumanActWallClimb::getDTI() const {
    return cHumanActWallClimb::DTI;
}

const MtDTI& cHumanActWallClimbLand::getDTI() const {
    return cHumanActWallClimbLand::DTI;
}

const MtDTI& cHumanActWallClimbJump::getDTI() const {
    return cHumanActWallClimbJump::DTI;
}

const MtDTI& cHumanActWallClimbDetach::getDTI() const {
    return cHumanActWallClimbDetach::DTI;
}

const MtDTI& cHumanActWallClimbFastMove::getDTI() const {
    return cHumanActWallClimbFastMove::DTI;
}

const MtDTI& cHumanActWallClimbShrink::getDTI() const {
    return cHumanActWallClimbShrink::DTI;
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

