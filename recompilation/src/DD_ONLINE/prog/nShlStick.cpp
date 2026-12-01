// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nShlStick.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cHitGeom.h"
#include "../../XFramework/cUnit.h"
#include "cpObjCollision.h"
#include "rCollGeom.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nShlStick::cStickObjectCtrl::getDTI() const {
    return nShlStick::cStickObjectCtrl::DTI;
}

nShlStick::cStickObjectCtrl::cStickObjectCtrl() {
    DDON_STUB("nShlStick::cStickObjectCtrl::cStickObjectCtrl")
    /* stub */
}

nShlStick::cStickObjectCtrl::~cStickObjectCtrl() {
    DDON_STUB("nShlStick::cStickObjectCtrl::~cStickObjectCtrl")
    /* stub */
}

void nShlStick::cStickObjectCtrl::updatePtr() {
    if (mpStickModel == nullptr) {
        return;
    }
    if (mpStickModel->isEnable()) {
        return;
    }
    mpStickModel = nullptr;
}

__attribute__((weak)) bool nShlStick::cStickObjectCtrl::findStickCapsule(uDDOModel* pMod, const MtVector3& pos) {
    DDON_STUB("nShlStick::cStickObjectCtrl::findStickCapsule")
    return {};
}

void nShlStick::cStickObjectCtrl::storeStickInfo(const cHitGeom* pGeom, uDDOModel* pDDOModel) {
    // Approximate from the ELF
    const u8 t0 = pGeom->mpSrcGeom->mShape;
    mShape = t0;
    mpStickModel = pDDOModel;
    if (t0 == 0) {
        const MtSphere* t1 = pGeom->getSphere();
        mCapsule.p0.x = t1->pos.x;
        mCapsule.p0.y = t1->pos.y;
        mCapsule.p0.z = t1->pos.z;
        mCapsule.p0.pad_ = 0.0f;
        const MtSphere* t2 = pGeom->getSphere();
        mCapsule.p1.x = t2->pos.x;
        mCapsule.p1.y = t2->pos.y;
        mCapsule.p1.z = t2->pos.z;
        mCapsule.p1.pad_ = 0.0f;
        mCapsule.r = pGeom->getSphere()->r;
        mJoint0 = pGeom->mpSrcGeom->mJnt0;
        mJoint1 = mJoint0;
        mOffset0.x = pGeom->mpSrcGeom->mOffset0.x;
        mOffset0.y = pGeom->mpSrcGeom->mOffset0.y;
        mOffset0.z = pGeom->mpSrcGeom->mOffset0.z;
        mOffset0.pad_ = 0.0f;
        mOffset1.x = pGeom->mpSrcGeom->mOffset0.x;
        mOffset1.y = pGeom->mpSrcGeom->mOffset0.y;
        mOffset1.z = pGeom->mpSrcGeom->mOffset0.z;
        mOffset1.pad_ = 0.0f;
    } else {
        if (t0 == 1) {
            const MtCapsule* t3 = pGeom->getCapsule();
            mCapsule.p0.x = t3->p0.x;
            mCapsule.p0.y = t3->p0.y;
            mCapsule.p0.z = t3->p0.z;
            mCapsule.p0.pad_ = 0.0f;
            const MtCapsule* t4 = pGeom->getCapsule();
            mCapsule.p1.x = t4->p1.x;
            mCapsule.p1.y = t4->p1.y;
            mCapsule.p1.z = t4->p1.z;
            mCapsule.p1.pad_ = 0.0f;
            mCapsule.r = pGeom->getCapsule()->r;
            mJoint0 = pGeom->mpSrcGeom->mJnt0;
            mJoint1 = pGeom->mpSrcGeom->mJnt1;
            mOffset0.x = pGeom->mpSrcGeom->mOffset0.x;
            mOffset0.y = pGeom->mpSrcGeom->mOffset0.y;
            mOffset0.z = pGeom->mpSrcGeom->mOffset0.z;
            mOffset0.pad_ = 0.0f;
            mOffset1.x = pGeom->mpSrcGeom->mOffset1.x;
            mOffset1.y = pGeom->mpSrcGeom->mOffset1.y;
            mOffset1.z = pGeom->mpSrcGeom->mOffset1.z;
            mOffset1.pad_ = 0.0f;
        } else {
            mShape = 0;
            mJoint0 = 0;
            mCapsule.r = 1.0f;
        }
    }
}

__attribute__((weak)) bool nShlStick::cStickObjectCtrl::calcHitPos(const MtCapsule& cap, const MtVector3& pos, MtVector3* pPos, MtVector3* pNormal, f32 offset) {
    DDON_STUB("nShlStick::cStickObjectCtrl::calcHitPos")
    return {};
}

void nShlStick::cStickObjectCtrl::copy(const nShlStick::cStickObjectCtrl& ctrl) {
    // Approximate from the ELF
    mTargetUID = ctrl.mTargetUID;
    mShape = ctrl.mShape;
    mJoint0 = ctrl.mJoint0;
    mJoint1 = ctrl.mJoint1;
    mOffset0 = ctrl.mOffset0;
    mOffset1 = ctrl.mOffset1;
    mStickPos = ctrl.mStickPos;
    mTgtQuat.x = ctrl.mTgtQuat.x;
    mTgtQuat.y = ctrl.mTgtQuat.y;
    mTgtQuat.z = ctrl.mTgtQuat.z;
    mTgtQuat.w = ctrl.mTgtQuat.w;
    mpStickModel = ctrl.mpStickModel;
    mCapsule.p0.x = ctrl.mCapsule.p0.x;
    mCapsule.p0.y = ctrl.mCapsule.p0.y;
    mCapsule.p0.z = ctrl.mCapsule.p0.z;
    mCapsule.p0.pad_ = 0.0f;
    mCapsule.p1.x = ctrl.mCapsule.p1.x;
    mCapsule.p1.y = ctrl.mCapsule.p1.y;
    mCapsule.p1.z = ctrl.mCapsule.p1.z;
    mCapsule.p1.pad_ = 0.0f;
    mCapsule.r = ctrl.mCapsule.r;
}

inline nShlStick::cStickObjectCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nShlStick::cStickObjectCtrl::MyDTI nShlStick::cStickObjectCtrl::DTI("nShlStick::cStickObjectCtrl", &::MtObject::DTI, 176ul, 0u, 0u);

__attribute__((weak)) MtObject* nShlStick::cStickObjectCtrl::MyDTI::newInstance() const {
    DDON_STUB("nShlStick::cStickObjectCtrl::MyDTI::newInstance")
    return nullptr;
}

