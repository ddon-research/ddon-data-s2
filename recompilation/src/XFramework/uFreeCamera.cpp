// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "uFreeCamera.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "sPad.h"
#include "uCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void uFreeCamera::usage() {
}

const MtDTI& uFreeCamera::getDTI() const {
    return uFreeCamera::DTI;
}

void* uFreeCamera::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uFreeCamera::DTI)->memAlloc(sz, align, uFreeCamera::DTI.mID);
}

uFreeCamera::uFreeCamera() {
    // Approximate from the ELF
    mpParent = nullptr;
    mParentNo = -1;
    mpTarget = nullptr;
    mTargetNo = -1;
    mControlSpeed.x = MtVector3::One.x;
    mControlSpeed.y = MtVector3::One.y;
    mControlSpeed.z = MtVector3::One.z;
    mControlSpeed.pad_ = 0.0f;
    mPadControl = false;
    mControlPad = -1;
}

uFreeCamera::~uFreeCamera() {
}

__attribute__((weak)) void uFreeCamera::move() {
    DDON_STUB("uFreeCamera::move")
    /* stub */
}

void uFreeCamera::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpParent == nullptr) {
        mCameraPos.x = offset.x + mCameraPos.x;
        mCameraPos.y = offset.y + mCameraPos.y;
        mCameraPos.z = offset.z + mCameraPos.z;
    }
    if (mpTarget != nullptr) {
        return;
    }
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
}

MtUI* uFreeCamera::createUI(MtProperty& prop) {
    return this->uCamera::createUI(prop);
}

void uFreeCamera::createProperty(MtPropertyList& s) {
    this->uCamera::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTarget", reinterpret_cast<MtObject* *>(&mpTarget), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetNo", &mTargetNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mControlPad", &mControlPad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mControlSpeed", &mControlSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPadControl", &mPadControl, 0u, 0u);
}

__attribute__((weak)) MtMatrix uFreeCamera::getViewMat() {
    DDON_STUB("uFreeCamera::getViewMat")
    __builtin_unreachable();
}

MtMatrix uFreeCamera::getProjMat() {
    MtMatrix pj;
    pj.setPerspectiveFovRH(mNearPlane, mFarPlane, mFov * 0.017453294f, mAspect);
    return pj;
}

__attribute__((weak)) MtVector3 uFreeCamera::getWorldTargetPos() {
    DDON_STUB("uFreeCamera::getWorldTargetPos")
    __builtin_unreachable();
}

inline uFreeCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFreeCamera::MyDTI uFreeCamera::DTI("uFreeCamera", &::uCamera::DTI, 240ul, 0u, 0u);

MtObject* uFreeCamera::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uFreeCamera;
}

