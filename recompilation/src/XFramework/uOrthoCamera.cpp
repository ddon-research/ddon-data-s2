// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uOrthoCamera.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cUnit.h"
#include "uCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uOrthoCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOrthoCamera::MyDTI uOrthoCamera::DTI("uOrthoCamera", &::uCamera::DTI, 192ul, 0u, 0u);

MtObject* uOrthoCamera::MyDTI::newInstance() const {
    return new (16u) uOrthoCamera;
}

void uOrthoCamera::usage() {
}

uOrthoCamera::~uOrthoCamera() {
}

void uOrthoCamera::move() {
    this->uCamera::move();
}

void uOrthoCamera::createProperty(MtPropertyList& prop_list) {
    this->cUnit::createProperty(prop_list);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mCameraPos", &mCameraPos, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mCameraUp", &mCameraUp, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNearPlane", &mNearPlane, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFarPlane", &mFarPlane, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mViewHeight", &mViewHeight, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mAspect", &mAspect, 0u, 0u);
}

MtUI* uOrthoCamera::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

MtMatrix uOrthoCamera::getViewMat() {
    MtMatrix vm;
    MtVector3 pos;
    pos.x = mCameraPos.x;
    pos.y = mCameraPos.y;
    pos.z = mCameraPos.z;
    MtVector3 tgt;
    tgt.x = mTargetPos.x;
    tgt.y = mTargetPos.y;
    tgt.z = mTargetPos.z;
    vm.setLookAtRH(pos, tgt, mCameraUp);
    return vm;
}

MtMatrix uOrthoCamera::getProjMat() {
    MtMatrix proj;
    proj.setOrthoRH((mViewHeight * mAspect) * (1.0f / mScale), mViewHeight * (1.0f / mScale), mNearPlane, mFarPlane);
    return proj;
}

const MtDTI& uOrthoCamera::getDTI() const {
    return uOrthoCamera::DTI;
}

