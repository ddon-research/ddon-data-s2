// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpSlave::getDTI() const {
    return cpSlave::DTI;
}

void* cpSlave::operator new(size_t sz, u32 align) {
    return cpSlave::getAllocator()->memAlloc(sz, align, cpSlave::DTI.getID());
}

cpSlave::cpSlave() {
    // Approximate from the ELF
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

void cpSlave::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpSlave::setup() {
    DDON_STUB("cpSlave::setup")
    /* stub */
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

__attribute__((weak)) u32 cpSlave::callbackGetAction() {
    DDON_STUB("cpSlave::callbackGetAction")
    return {};
}

__attribute__((weak)) void cpSlave::setInterpolateType(u32 interpolate) {
    DDON_STUB("cpSlave::setInterpolateType")
    /* stub */
}

void cpSlave::moveInterpolate() {
    if (!isActive()) {
        return;
    }
    interpolate();
}

__attribute__((weak)) void cpSlave::updateInterpolatePos(const MtVector3& pos, bool forceSet) {
    DDON_STUB("cpSlave::updateInterpolatePos")
    /* stub */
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

__attribute__((weak)) void cpSlave::interpolate() {
    DDON_STUB("cpSlave::interpolate")
    /* stub */
}

__attribute__((weak)) u32 cpSlave::getMoveAction() {
    DDON_STUB("cpSlave::getMoveAction")
    return {};
}

void cpSlave::interpolatePos() {
    // Approximate from the ELF
    if (mForceSetPos) {
        mpModel->resetPos(mMoveTargetPos);
        mForceSetPos = false;
        mInterpolatePosTimer = 0.0f;
    } else {
        f32 t0 = mInterpolatePosTimer;
        if (0.0f >= t0) {
        } else {
            f32 deltaTime = sMain::getInstance()->mDeltaTime;
            if (0.2f >= (t0 - deltaTime)) {
                if (mpModel != nullptr) {
                    f32 t4 = mInterpolateVec.y;
                    f32 t5 = mInterpolateVec.z;
                    mpModel->mPos.x = mpModel->mPos.x + mInterpolateVec.x;
                    mpModel->mPos.y = mpModel->mPos.y + t4;
                    mpModel->mPos.z = mpModel->mPos.z + t5;
                    mpModel->mPos.pad_ = 0.0f;
                    mInterpolatePosTimer = 0.0f;
                } else {
                    mInterpolatePosTimer = 0.0f;
                }
            } else {
                f32 t1 = mInterpolateVec.x;
                f32 t2 = mInterpolateVec.y;
                f32 t3 = mInterpolateVec.z;
                if (mpModel != nullptr) {
                    mpModel->mPos.x = mpModel->mPos.x + (t1 * (deltaTime / t0));
                    mpModel->mPos.y = mpModel->mPos.y + (t2 * (deltaTime / t0));
                    mpModel->mPos.z = mpModel->mPos.z + (t3 * (deltaTime / t0));
                    mpModel->mPos.pad_ = 0.0f;
                    mInterpolateVec.x = mInterpolateVec.x - (t1 * (deltaTime / t0));
                    mInterpolateVec.y = mInterpolateVec.y - (t2 * (deltaTime / t0));
                    mInterpolateVec.z = mInterpolateVec.z - (t3 * (deltaTime / t0));
                } else {
                    mInterpolateVec.x = t1 - (t1 * (deltaTime / t0));
                    mInterpolateVec.y = t2 - (t2 * (deltaTime / t0));
                    mInterpolateVec.z = t3 - (t3 * (deltaTime / t0));
                }
                mInterpolatePosTimer = t0 - deltaTime;
            }
        }
    }
}

__attribute__((weak)) bool cpSlave::interpolatePosForMove() {
    DDON_STUB("cpSlave::interpolatePosForMove")
    return {};
}

__attribute__((weak)) void cpSlave::interpolatePosForSpecialMove() {
    DDON_STUB("cpSlave::interpolatePosForSpecialMove")
    /* stub */
}

f32 cpSlave::getMoveTargetAngle() {
    return mRotTargetAngle;
}

f32 cpSlave::getMoveAngle() {
    return mMoveAngle;
}

const MtVector3& cpSlave::getTargetPos() {
    // Approximate from the ELF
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

inline cpSlave::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpSlave::MyDTI cpSlave::DTI("cpSlave", &::cpThinkBase::DTI, 320ul, 0u, 0u);

MtObject* cpSlave::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cpSlave;
}

