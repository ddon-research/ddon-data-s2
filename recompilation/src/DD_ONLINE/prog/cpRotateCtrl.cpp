// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cpRotateCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sWorkRate.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpRotateCtrl::getDTI() const {
    return cpRotateCtrl::DTI;
}

void* cpRotateCtrl::operator new(size_t sz, u32 align) {
    return cpRotateCtrl::getAllocator()->memAlloc(sz, align, cpRotateCtrl::DTI.getID());
}

cpRotateCtrl::cpRotateCtrl() {
    mpModel = nullptr;
    mDefaultInterFrame = 10.0f;
    mDefaultInterSpeed = 0.087266475f;
    mFinalQuat = MtQuaternion::Identity;
    mLastQuat = MtQuaternion::Identity;
    mInterSpeed = 0.087266475f;
    mIsBusy = false;
    mDisableReset = false;
    mInterMode = INTER_MODE_NORMAL;
    mAngleDiffThreshold = 0.1f;
}

cpRotateCtrl::~cpRotateCtrl() {
}

void cpRotateCtrl::setup() {
    this->cpComponent::setup();
}

void cpRotateCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpRotateCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
    mFinalQuat = static_cast<uDDOModel*>(pOwner)->mQuat;
}

__attribute__((weak)) void cpRotateCtrl::update() {
    DDON_STUB("cpRotateCtrl::update")
    /* stub */
}

void cpRotateCtrl::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsBusy", &mIsBusy, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFinalQuat", &mFinalQuat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterSpeed", &mInterSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultInterSpeed", &mDefaultInterSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultInterFrame", &mDefaultInterFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAngleDiffThreshold", &mAngleDiffThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableReset", &mDisableReset, 0u, 0u);
}

void cpRotateCtrl::setFinalQuat(const MtQuaternion& FinalQuat, f32 speed) {
    if (mpModel == nullptr) {
        return;
    }
    if (0.0f > speed) {
        mInterSpeed = mDefaultInterSpeed;
    } else {
        mInterSpeed = speed;
    }
    mIsBusy = true;
    mFinalQuat = FinalQuat;
    mLastQuat = mpModel->mQuat;
}

void cpRotateCtrl::setFinalQuatByFrame(const MtQuaternion& FinalQuat, f32 frame) {
    f32 speed = convertFrameToSpeed(FinalQuat, frame);
    if (mpModel == nullptr) {
        return;
    }
    if (0.0f > speed) {
        mInterSpeed = mDefaultInterSpeed;
    } else {
        mInterSpeed = speed;
    }
    mIsBusy = true;
    mFinalQuat = FinalQuat;
    mLastQuat = mpModel->mQuat;
}

void cpRotateCtrl::setFinalAngleY(f32 AngleY, f32 speed) {
    MtQuaternion frame56(nDDOMath::calcQuaternionFromRotationY(AngleY));
    if (mpModel == nullptr) {
        return;
    }
    if (0.0f > speed) {
        mInterSpeed = mDefaultInterSpeed;
    } else {
        mInterSpeed = speed;
    }
    mIsBusy = true;
    mFinalQuat = frame56;
    mLastQuat = mpModel->mQuat;
}

void cpRotateCtrl::setFinalAngleYByFrame(f32 AngleY, f32 frame) {
    MtQuaternion frame56(nDDOMath::calcQuaternionFromRotationY(AngleY));
    f32 speed = convertFrameToSpeed(frame56, frame);
    if (mpModel == nullptr) {
        return;
    }
    if (0.0f > speed) {
        mInterSpeed = mDefaultInterSpeed;
    } else {
        mInterSpeed = speed;
    }
    mIsBusy = true;
    mFinalQuat = frame56;
    mLastQuat = mpModel->mQuat;
}

__attribute__((weak)) void cpRotateCtrl::setFinalDir(const MtVector3& dir, f32 speed) {
    DDON_STUB("cpRotateCtrl::setFinalDir")
    /* stub */
}

__attribute__((weak)) void cpRotateCtrl::setFinalDirByFrame(const MtVector3& dir, f32 frame) {
    DDON_STUB("cpRotateCtrl::setFinalDirByFrame")
    /* stub */
}

__attribute__((weak)) void cpRotateCtrl::setFinalAimPos(const MtVector3& from, const MtVector3& to, f32 speed) {
    DDON_STUB("cpRotateCtrl::setFinalAimPos")
    /* stub */
}

__attribute__((weak)) void cpRotateCtrl::setFinalAimPosByFrame(const MtVector3& from, const MtVector3& to, f32 frame) {
    DDON_STUB("cpRotateCtrl::setFinalAimPosByFrame")
    /* stub */
}

const MtQuaternion& cpRotateCtrl::getFinalQuat() {
    return mFinalQuat;
}

__attribute__((weak)) f32 cpRotateCtrl::getFinalAngleY() {
    DDON_STUB("cpRotateCtrl::getFinalAngleY")
    return {};
}

f32 cpRotateCtrl::convertFrameToSpeed(const MtQuaternion& FinalQuat, f32 frame) {
    if (mpModel == nullptr) {
        return 3.141593f;
    }
    f32 frm = frame;
    if (frm < 0.0f) {
        frm = mDefaultInterFrame;
    }
    if (frm <= 0.0f) {
        return 180.0f;
    }
    const MtQuaternion qd = FinalQuat * mpModel->mQuat.inverse();
    MtVector3 axis;
    f32 rot;
    qd.getRotationAxis(axis, rot);
    const f32 speed = rot / frm;
    return speed;
}

inline cpRotateCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpRotateCtrl::MyDTI cpRotateCtrl::DTI("cpRotateCtrl", &::cpComponent::DTI, 160ul, 0u, 0u);

MtObject* cpRotateCtrl::MyDTI::newInstance() const {
    return new (16u) cpRotateCtrl;
}

