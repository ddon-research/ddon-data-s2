// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpSlave.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionSelect.h"
#include "cpComponent.h"
#include "cpThinkBase.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpSlave::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpSlave::MyDTI cpSlave::DTI("cpSlave", &::cpThinkBase::DTI, 320ul, 0u, 0u);

MtObject* cpSlave::MyDTI::newInstance() const {
    return new (16u) cpSlave;
}

void* cpSlave::operator new(size_t sz, u32 align) {
    return cpSlave::getAllocator()->memAlloc(sz, align, cpSlave::DTI.getID());
}

cpSlave::cpSlave() {
    mMoveTargetPos = MtVector3::Zero;
    mRotTargetAngle = 0.0f;
    mWalkBorder = 50.0f;
    mRunBorder = 200.0f;
    mDashBorder = 440.0f;
    mInterpolateType = 0;
    mDefInterpolatePosTimer = 10.0f;
    mDefInterpolateAngleTimer = 10.0f;
    mInterpolatePosTimer = 0.0f;
    mInterpolateAngleTimer = 0.0f;
    minterpolateForMoveTime = 0.0f;
    mBeginMyDir = MtVector3::Zero;
    mFirstReceivePos = true;
    mForceSetPos = false;
    mFirstReceiveAngle = true;
    mForceSetAngle = false;
    mIsFirstMove = true;
    mIsMove = false;
    mPositionInterValRate = 1.0f;
    mMoveMaxSpeed = 0.0f;
    mMoveMinSpeed = 0.0f;
    mMoveLength = 0.0f;
    mOldMoveLength = 0.0f;
    mClogTimer = 0.0f;
    mTargetLength = 0.0f;
}

cpSlave::~cpSlave() {
}

void cpSlave::setup() {
    cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    if (mpModel != nullptr && mpModel->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
        if (pModel != nullptr && pModel->getActionSelectPtr() != nullptr) {
            pModel->getActionSelectPtr()->callbackGetAction.add(this, &cpSlave::callbackGetAction, "");
        }
    }
    mMoveTargetPos = mpModel->mPos;
    mBeginMyPos = mpModel->mPos;
    mRotTargetAngle = mpModel->getFinalAngleY();
    mMoveAngle = mpModel->getFinalAngleY();
}

u32 cpSlave::callbackGetAction() {
    u32 ActNo = checkCommand();
    if (ActNo == 0xffffffff) {
        if (mpModel->isHuman()) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                ActNo = getMoveAction();
            }
        }
    }
    ActNo = checkCsChange(ActNo);
    return ActNo;
}

void cpSlave::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

u32 cpSlave::getMoveAction() {
    u32 ActNo = 0xffffffff;
    if (mpModel == nullptr) {
        return ActNo;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return ActNo;
    }
    MtVector3 goal = getMoveTargetPos();
    f32 lengthSq = (goal - mpModel->getPos()).lengthSq();
    u32 NowActNo = mpModel->getActMgrPtr()->getActionNo();
    bool updateDir = false;
    cContextInterface& pInterface = mpModel->getContextInterface();
    f32 distRate = 1.0f;
    if (pInterface.getPosReceiveInterval() > 0) {
        distRate = pInterface.getPosReceiveInterval() / 333.0f;
    }
    f32 MoveSpeed = 0.0f;
    switch (NowActNo) {
    case nHuman::ACT_FOOTWORK:
    case nHuman::ACT_FOOTWORK_WARP:
    case nHuman::ACT_FOOTWORK_LOBBY:
        if (lengthSq >= nDDOMath::Sq(mWalkBorder + (mDashBorder - mWalkBorder) * distRate)) {
            ActNo = nHuman::ACT_DASH;
        } else if (lengthSq >= nDDOMath::Sq(mWalkBorder + (mRunBorder - mWalkBorder) * distRate)) {
            ActNo = nHuman::ACT_RUN;
        } else if (lengthSq >= nDDOMath::Sq(mWalkBorder)) {
            ActNo = nHuman::ACT_WALK;
        }
        break;
    case nHuman::ACT_WALK:
        if (lengthSq >= nDDOMath::Sq(mWalkBorder + (mDashBorder - mWalkBorder) * distRate)) {
            ActNo = nHuman::ACT_DASH;
        } else if (lengthSq >= nDDOMath::Sq(mWalkBorder + (mRunBorder - mWalkBorder) * distRate)) {
            ActNo = nHuman::ACT_RUN;
        }
        if (lengthSq < nDDOMath::Sq(mWalkBorder)) {
            ActNo = nHuman::ACT_FOOTWORK;
        }
        updateDir = true;
        if (mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            MoveSpeed = pHm->getComAdjustParam(29) * 0.9f;
        }
        break;
    case nHuman::ACT_RUN:
        if (lengthSq >= nDDOMath::Sq(mWalkBorder + (mDashBorder - mWalkBorder) * distRate)) {
            ActNo = nHuman::ACT_DASH;
        } else if (lengthSq < nDDOMath::Sq(mWalkBorder)) {
            ActNo = nHuman::ACT_FOOTWORK;
        }
        updateDir = true;
        if (mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            MoveSpeed = pHm->getComAdjustParam(26) * 0.9f;
        }
        break;
    case nHuman::ACT_DASH:
        if (lengthSq < nDDOMath::Sq(mWalkBorder + (mRunBorder - 200.0f - mWalkBorder) * distRate)) {
            ActNo = nHuman::ACT_DASH_STOP;
        }
        updateDir = true;
        if (mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            MoveSpeed = pHm->getComAdjustParam(5) * 0.9f;
        }
        break;
    default:
        mClogTimer = 0.0f;
        break;
    }
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (!pHm->isFootWork()) {
            MoveSpeed *= sMain::getInstance()->getDeltaTime();
            mMoveLength = (mpModel->getWorldPos() - mMoveTargetPos).length();
            if (MoveSpeed > MtMath::absf(mMoveLength - mOldMoveLength)) {
                mClogTimer += sMain::getInstance()->getDeltaTime();
            } else {
                mClogTimer = 0.0f;
            }
            if (mClogTimer > 90.0f) {
                mClogTimer = 0.0f;
                mForceSetPos = true;
                ActNo = nHuman::ACT_FOOTWORK;
                setPos();
                return ActNo;
            }
        }
        mOldMoveLength = mMoveLength;
    }
    if (mForceSetPos) {
        setPos();
    }
    if (updateDir) {
        const cActParam* pActParam;
        if (ActNo != 0xffffffff) {
            pActParam = mpModel->getActMgrPtr()->getActParam(ActNo);
        } else {
            pActParam = mpModel->getActMgrPtr()->getActParam();
        }
        if (pActParam != nullptr) {
            if (pActParam->getTurnType() != 0) {
                MtQuaternion quat;
                setRotTargetAngle(nDDOMath::calcXZAngle(mpModel->getPos(), mMoveTargetPos));
                quat = nDDOMath::getQuatAngleY(mRotTargetAngle);
                mpModel->setFinalQuat(quat, -1.0f);
            }
        }
    }
    return ActNo;
}

f32 cpSlave::getMoveTargetAngle() {
    return mRotTargetAngle;
}

void cpSlave::setInterpolateType(u32 interpolate) {
    mInterpolateType = interpolate;
    if (mInterpolateType == 0 || mInterpolateType == 6) {
        mInterpolateType = 1;
        if (mpModel == nullptr) {
            return;
        }
        if (mpModel->getActMgrPtr() != nullptr) {
            const cActNetParam* pParam = mpModel->getActMgrPtr()->getActNetParam();
            if (pParam != nullptr && pParam->mMsg == 128) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                    mInterpolateType = 4;
                    return;
                }
                mInterpolateType = interpolate;
            }
        }
    }
    if (mInterpolateType == 5) {
        mForceSetPos = true;
        mForceSetAngle = true;
    } else if (mInterpolateType == 3) {
        mForceSetPos = true;
    } else if (mInterpolateType == 2) {
        mForceSetAngle = true;
    }
}

void cpSlave::setForceSet(u32 interpolate) {
    if (interpolate != 5) {
        if (interpolate == 3) {
            mForceSetPos = true;
        } else {
            if (interpolate == 2) {
                mForceSetAngle = true;
            }
        }
    } else {
        mForceSetPos = true;
        mForceSetAngle = true;
    }
}

void cpSlave::moveInterpolate() {
    if (!isActive()) {
        return;
    }
    interpolate();
}

void cpSlave::interpolate() {
    u32 type = getInterpolateType();
    switch (type) {
    case 1:
        interpolatePos();
        if (mForceSetAngle) {
            setAngle();
        } else {
            interpolateAngle();
        }
        break;
    case 2:
        interpolatePos();
        setAngle();
        break;
    case 3:
        if (mForceSetPos) {
            setPos();
        }
        interpolateAngle();
        break;
    case 5:
        if (mForceSetPos) {
            setPos();
        }
        setAngle();
        break;
    case 6:
        if (mpModel->isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(mpModel);
            if (pHu->checkZoneState(nHuman::HUMAN_ZONE_STATE_RASEN_KAIDAN)) {
                interpolatePos();
                interpolateAngle();
                break;
            }
        }
        if (interpolatePosForMove()) {
            interpolateAngleForMove();
        }
        break;
    case 7:
        interpolatePosForSpecialMove();
        break;
    default:
        break;
    }
}

void cpSlave::updateInterpolatePos(const MtVector3& pos, bool forceSet) {
    mInterpolateVec = pos - mpModel->getPos();
    mInterpolatePosTimer = mDefInterpolatePosTimer;
    setMoveTragetPos(pos);
    mMoveLength = (mpModel->getWorldPos() - pos).length();
    mOldMoveLength = mMoveLength;
    mTargetLength = mMoveLength * 0.4f;
    mBeginMyPos = mpModel->getPos();
    mBeginMyDir = mpModel->getQuat().getDirection();
    cContextInterface& pInterface = mpModel->mContextInterface;
    mPositionInterValRate = 1.0f;
    if (pInterface.getPosReceiveInterval() > 0) {
        mPositionInterValRate = static_cast<f32>(pInterface.getPosReceiveInterval()) / 1000.0f;
    }
    if (forceSet || mFirstReceivePos) {
        mForceSetPos = true;
        mFirstReceivePos = false;
    } else {
        f32 warpLength = 1000000.0f;
        f32 warpHeight = 150.0f;
        if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            warpLength = 4000000.0f;
            warpHeight = 600.0f;
        }
        if (mInterpolateVec.lengthSq() > warpLength) {
            mForceSetPos = true;
        } else {
            if (fabsf(mInterpolateVec.y) > warpHeight) {
                mForceSetPos = true;
            }
            mInterpolateVec.y = 0.0f;
        }
    }
    if (mpModel->isHuman()) {
        if (mpModel->getActMgrPtr() != nullptr) {
            u32 actNo = mpModel->getActMgrPtr()->getActionNo();
            if (actNo == 3 || actNo == 4) {
                mIsFirstMove = false;
            }
        }
    }
}

void cpSlave::updateInterpolateAngle(f32 angle) {
    mInterpolateAngle = mpModel->getFinalAngleY() - angle;
    mInterpolateAngleTimer = mDefInterpolateAngleTimer;
    mRotTargetAngle = angle;
    if (!mFirstReceiveAngle) {
        return;
    }
    mForceSetAngle = true;
    mFirstReceiveAngle = false;
}

void cpSlave::interpolatePos() {
    if (mForceSetPos) {
        setPos();
    } else if (0.0f >= mInterpolatePosTimer) {
    } else {
        f32 deltaTime = sMain::getInstance()->getDeltaTime();
        if (mInterpolatePosTimer - deltaTime <= 0.2f) {
            if (mpModel != nullptr) {
                MtVector3 pos(mpModel->getPos());
                mpModel->setPos(pos + mInterpolateVec);
            }
            mInterpolatePosTimer = 0.0f;
        } else {
            MtVector3 add = mInterpolateVec * (deltaTime / mInterpolatePosTimer);
            if (mpModel != nullptr) {
                MtVector3 pos(mpModel->getPos());
                mpModel->setPos(pos + add);
            }
            mInterpolateVec -= add;
            mInterpolatePosTimer -= deltaTime;
        }
    }
}

bool cpSlave::interpolatePosForMove() {
    if (mForceSetPos) {
        setPos();
        return false;
    }
    if (mInterpolatePosTimer <= 0.0f) {
        return false;
    }
    if (mpModel == nullptr) {
        return false;
    }
    if (mpModel->getActMgrPtr() == nullptr || !mpModel->isHuman()) {
        return false;
    }
    f32 deltaTime = sMain::getInstance()->getDeltaTime();
    MtVector3 targetPos = getMoveTargetPos();
    MtVector3 myPos = mpModel->getWorldPos();
    f32 targetAngle;
    f32 nowAngle = mpModel->getAngle().y;
    MtVector3 distanceVec = targetPos - mBeginMyPos;
    f32 distance = distanceVec.length();
    f32 speedHosei = 22.0f;
    minterpolateForMoveTime -= deltaTime;
    if (minterpolateForMoveTime <= 0.0f) {
        minterpolateForMoveTime = 0.0f;
    }
    if (distance < 1.0f) {
        targetPos += nDDOMath::calcVelocityXZ(speedHosei * 30.0f, getRotTargetAngle());
        targetAngle = getRotTargetAngle();
    } else {
        targetPos += distanceVec.normalize() * speedHosei * 30.0f;
        targetAngle = nDDOMath::getTargetRadianY(targetPos, myPos);
    }
    MtVector3 myPosNoY = myPos, targetPosNoY = targetPos;
    myPosNoY.y = targetPosNoY.y = 0.0f;
    if (MtMath::absf((myPosNoY - targetPosNoY).length()) < speedHosei) {
        mpModel->mVelocity = MtVector3::Zero;
        return false;
    }
    f32 rad = nDDOMath::getRadianDifference(nowAngle, targetAngle);
    f32 speed = getMyMoveSpeed(distance);
    mMoveLength = (mpModel->getWorldPos() - mMoveTargetPos).length();
    if (mMoveLength > mTargetLength) {
        mClogTimer += sMain::getInstance()->getDeltaTime();
    } else {
        mClogTimer = 0.0f;
    }
    if (mClogTimer > 90.0f) {
        mClogTimer = 0.0f;
        mForceSetPos = true;
        setPos();
        return false;
    }
    if (!nDDOMath::isFront(mBeginMyPos, mMoveTargetPos, nowAngle, 1.57079649f) && distance > 1.0f) {
        if (MtMath::absf(nDDOMath::getRadianDifference(nowAngle, getRotTargetAngle())) < 0.9f) {
            mpModel->mVelocity = nDDOMath::calcVelocityXZ(speed, nowAngle) * 0.4f;
            return false;
        }
    }
    mpModel->mVelocity = nDDOMath::calcVelocityXZ(speed, targetAngle);
    mMoveAngle = targetAngle;
    return true;
}

void cpSlave::interpolatePosForSpecialMove() {
    if (mForceSetPos) {
        setPos();
        return;
    }
    if (mInterpolatePosTimer <= 0.0f) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr || !mpModel->isHuman()) {
        return;
    }
    f32 deltaTime = sMain::getInstance()->getDeltaTime();
    MtVector3 targetPos = getMoveTargetPos();
    MtVector3 myPos = mpModel->getWorldPos();
    f32 targetAngle;
    f32 nowAngle = mpModel->getAngle().y;
    MtVector3 distanceVec = targetPos - mBeginMyPos;
    f32 distance = distanceVec.length();
    mIsMove = true;
    minterpolateForMoveTime -= deltaTime;
    if (minterpolateForMoveTime <= 0.0f) {
        minterpolateForMoveTime = 0.0f;
    }
    if (distance < 20.0f || (targetPos - myPos).length() < 5.0f) {
        targetPos += nDDOMath::calcVelocityXZ(22.0f * 30.0f, getRotTargetAngle());
        mpModel->mVelocity = MtVector3::Zero;
        targetAngle = getRotTargetAngle();
        mIsMove = false;
    } else {
        targetPos += distanceVec.normalize() * 22.0f * 30.0f;
        targetAngle = nDDOMath::getTargetRadianY(targetPos, myPos);
    }
    f32 rad = nDDOMath::getRadianDifference(nowAngle, targetAngle);
    f32 speed = getMyMoveSpeed(distance);
    if (mIsMove) {
        mpModel->mVelocity = nDDOMath::calcVelocityXZ(speed, targetAngle);
    }
    mMoveAngle = targetAngle;
}

const MtVector3& cpSlave::getTargetPos() {
    if (mpModel != nullptr) {
        MtVector3 frame56(cContextInterface::getTargetPos(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter));
        mTargetPos.x = frame56.x;
        mTargetPos.y = frame56.y;
        mTargetPos.z = frame56.z;
        mTargetPos.pad_ = 0.0f;
        return mTargetPos;
    } else {
        return MtVector3::Zero;
    }
}

u32 cpSlave::getTargetUID() {
    if (mpModel != nullptr) {
        return cContextInterface::getTargetUid(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter);
    } else {
        return 0;
    }
}

void cpSlave::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mMoveTargetPos.x = offset.x + mMoveTargetPos.x;
    mMoveTargetPos.y = offset.y + mMoveTargetPos.y;
    mMoveTargetPos.z = offset.z + mMoveTargetPos.z;
    mBeginMyPos.x = offset.x + mBeginMyPos.x;
    mBeginMyPos.y = offset.y + mBeginMyPos.y;
    mBeginMyPos.z = offset.z + mBeginMyPos.z;
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
}

f32 cpSlave::getMoveAngle() {
    return mMoveAngle;
}

const MtDTI& cpSlave::getDTI() const {
    return cpSlave::DTI;
}

void cpSlave::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

