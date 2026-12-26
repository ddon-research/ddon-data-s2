// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nShlStick.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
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
    mShape = 0;
    mJoint0 = 0;
    mJoint1 = 0;
    mOffset0 = MtVector3::Zero;
    mOffset1 = MtVector3::Zero;
    mStickPos = MtVector3::Zero;
    mTgtQuat = MtQuaternion::Identity;
    mpStickModel = nullptr;
    mCapsule.p0 = MtVector3::Zero;
    mCapsule.p1 = MtVector3::Zero;
    mCapsule.r = 0.0f;
    mTargetUID = 0;
    mIsCalcOnce = false;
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

bool nShlStick::cStickObjectCtrl::findStickCapsule(uDDOModel* pMod, const MtVector3& pos) {
    if (pMod != nullptr) {
        mTargetUID = pMod->getUnitParam();
        MtVector3 resultHitPos;
        MtVector3 resultHitNormal;
        const cHitGeom* pGeom = pMod->getObjCollisionPtr()->findClosest(pos, 4u, resultHitPos, resultHitNormal);
        if (pGeom != nullptr) {
            storeStickInfo(pGeom, pMod);
            if (mShape == 1) {
                f32 t0 = mCapsule.p0.x;
                f32 t1 = mCapsule.p0.y;
                f32 t2 = mCapsule.p0.z;
                if (::__builtin_sqrtf((((mCapsule.p1.x - t0) * (mCapsule.p1.x - t0)) + ((mCapsule.p1.y - t1) * (mCapsule.p1.y - t1))) + ((mCapsule.p1.z - t2) * (mCapsule.p1.z - t2))) > 0.01f) {
                    if (((((pos.x - t0) * ((mCapsule.p1.x - t0) * (1.0f / ::__builtin_sqrtf((((mCapsule.p1.x - t0) * (mCapsule.p1.x - t0)) + ((mCapsule.p1.y - t1) * (mCapsule.p1.y - t1))) + ((mCapsule.p1.z - t2) * (mCapsule.p1.z - t2)))))) + ((pos.y - t1) * ((mCapsule.p1.y - t1) * (1.0f / ::__builtin_sqrtf((((mCapsule.p1.x - t0) * (mCapsule.p1.x - t0)) + ((mCapsule.p1.y - t1) * (mCapsule.p1.y - t1))) + ((mCapsule.p1.z - t2) * (mCapsule.p1.z - t2))))))) + ((pos.z - t2) * ((mCapsule.p1.z - t2) * (1.0f / ::__builtin_sqrtf((((mCapsule.p1.x - t0) * (mCapsule.p1.x - t0)) + ((mCapsule.p1.y - t1) * (mCapsule.p1.y - t1))) + ((mCapsule.p1.z - t2) * (mCapsule.p1.z - t2))))))) > (0.5f * ::__builtin_sqrtf((((mCapsule.p1.x - t0) * (mCapsule.p1.x - t0)) + ((mCapsule.p1.y - t1) * (mCapsule.p1.y - t1))) + ((mCapsule.p1.z - t2) * (mCapsule.p1.z - t2))))) {
                        mCapsule.p0.x = mCapsule.p1.x;
                        mCapsule.p0.y = mCapsule.p1.y;
                        mCapsule.p0.z = mCapsule.p1.z;
                        mCapsule.p0.pad_ = 0.0f;
                        mCapsule.p1.x = t0;
                        mCapsule.p1.y = t1;
                        mCapsule.p1.z = t2;
                        mCapsule.p1.pad_ = 0.0f;
                        s32 tmp_jnt = mJoint0;
                        mJoint0 = mJoint1;
                        mJoint1 = tmp_jnt;
                        f32 t3 = mOffset0.x;
                        f32 t4 = mOffset0.y;
                        f32 t5 = mOffset0.z;
                        mOffset0.x = mOffset1.x;
                        mOffset0.y = mOffset1.y;
                        mOffset0.z = mOffset1.z;
                        mOffset0.pad_ = 0.0f;
                        mOffset1.x = t3;
                        mOffset1.y = t4;
                        mOffset1.z = t5;
                        mOffset1.pad_ = 0.0f;
                    }
                }
            }
        }
    }
    return true;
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

bool nShlStick::cStickObjectCtrl::calcHitPos(const MtCapsule& cap, const MtVector3& pos, MtVector3* pPos, MtVector3* pNormal, f32 offset) {
    bool ret = true;
    if (cap.r < 0.01f) {
        return false;
    }
    MtVector3 HitCenterPos;
    MtVector3 normal;
    MtVector3 hit_pos;
    if ((cap.p1 - cap.p0).length() > 0.01f) {
        const MtVector3 n = (cap.p1 - cap.p0).normalizeFast();
        const MtVector3 Dir = pos - cap.p0;
        const f32 ip = n.innerProduct(Dir);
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
    f32 r = cap.r + offset;
    if (r < 1.0f) {
        r = 1.0f;
    }
    if ((pos - HitCenterPos).lengthSq() > 0.01f) {
        normal = (pos - HitCenterPos).normalizeFast();
    } else {
        normal = MtVector3::AxisZ;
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

inline nShlStick::cStickObjectCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nShlStick::cStickObjectCtrl::MyDTI nShlStick::cStickObjectCtrl::DTI("nShlStick::cStickObjectCtrl", &::MtObject::DTI, 176ul, 0u, 0u);

MtObject* nShlStick::cStickObjectCtrl::MyDTI::newInstance() const {
    return new (16u) nShlStick::cStickObjectCtrl;
}

