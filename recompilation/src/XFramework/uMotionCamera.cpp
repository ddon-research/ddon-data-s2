// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "uMotionCamera.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "nMotion.h"
#include "rCameraList.h"
#include "uCamera.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uMotionCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMotionCamera::MyDTI uMotionCamera::DTI("uMotionCamera", &::uCamera::DTI, 416ul, 0u, 0u);

MtObject* uMotionCamera::MyDTI::newInstance() const {
    return new (16u) uMotionCamera;
}

void uMotionCamera::usage() {
}

uMotionCamera::uMotionCamera() {
    mpCameraList = nullptr;
    mCut = 0;
    mFrame = 0.0f;
    mSpeed = 1.0f;
    mShowLineOfSight = false;
    mFovType = 0;
    mTrackLink = false;
    mRepeat = false;
    mCutRepeat = false;
    mShowPath = false;
    mOffsetPos.x = MtVector3::Zero.x;
    mOffsetPos.y = MtVector3::Zero.y;
    mOffsetPos.z = MtVector3::Zero.z;
    mOffsetPos.pad_ = 0.0f;
    mTrackPos.x = MtVector3::Zero.x;
    mTrackPos.y = MtVector3::Zero.y;
    mTrackPos.z = MtVector3::Zero.z;
    mTrackPos.pad_ = 0.0f;
    mTrackTarget.x = MtVector3::Zero.x;
    mTrackTarget.y = MtVector3::Zero.y;
    mTrackTarget.z = MtVector3::Zero.z;
    mTrackTarget.pad_ = 0.0f;
    mRoll = 0.0f;
    mZoom = 0.0f;
    mpParent = nullptr;
    mParentNo = -1;
    mPrevCut = 0xFFFFFFFF;
}

uMotionCamera::~uMotionCamera() {
    if (mpCameraList == nullptr) {
        return;
    }
    mpCameraList->release();
    mpCameraList = nullptr;
}

void uMotionCamera::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpParent != nullptr) {
        return;
    }
    mCameraPos.x = offset.x + mCameraPos.x;
    mCameraPos.y = offset.y + mCameraPos.y;
    mCameraPos.z = offset.z + mCameraPos.z;
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
}

void uMotionCamera::setCameraList(rCameraList* pcam) {
    if (mpCameraList != nullptr) {
        mpCameraList->release();
        mpCameraList = nullptr;
    }
    mpCameraList = pcam;
    if (pcam != nullptr) {
        pcam->addRef();
    }
    mPrevCut = 0xFFFFFFFF;
}

MtMatrix uMotionCamera::getViewMat() {
    MtVector3 pos = mCameraPos + mOffsetPos;
    MtVector3 tgt = mTargetPos + mOffsetPos;
    MtVector3 up = mCameraUp;
    if (mpParent != nullptr) {
        MtMatrix wmat = mpParent->getWorldMatrix(mParentNo);
        pos = pos.transform(wmat);
        tgt = tgt.transform(wmat);
        up = up.transformNormal(wmat);
    }
    MtMatrix mv;
    mv.setLookAtRH(pos, tgt, up);
    mv = mv.inverseFast();
    pos += MtVector3(mv.m[0] * mTrackPos.x);
    pos += MtVector3(mv.m[1] * mTrackPos.y);
    pos += MtVector3(mv.m[2] * mTrackPos.z);
    tgt += MtVector3(mv.m[0] * mTrackTarget.x);
    tgt += MtVector3(mv.m[1] * mTrackTarget.y);
    tgt += MtVector3(mv.m[2] * mTrackTarget.z);
    mv.setLookAtRH(pos, tgt, up);
    mv = mv.inverseFast();
    MtQuaternion q;
    q.setRotationAxis(MtVector3(mv.m[2]), mRoll * 0.017453294f);
    MtMatrix rm;
    rm.setRotateQuaternion(q);
    MtVector4 trans = mv.m[3];
    mv *= rm;
    mv.m[3] = trans;
    mv = mv.inverseFast();
    return mv;
}

MtMatrix uMotionCamera::getProjMat() {
    f32 fov = mFov + mZoom;
    if (fov < 0.01f) {
        fov = 0.01f;
    }
    if (fov > 179.99f) {
        fov = 179.99f;
    }
    MtMatrix pj;
    pj.setPerspectiveFovRH(mNearPlane, mFarPlane, fov * 0.017453294f, mAspect);
    if (mFovType != FOV_VERT) {
        pj.m[0].x /= 1.0f / mAspect;
        pj.m[1].y *= mAspect;
    }
    return pj;
}

MtUI* uMotionCamera::createUI(MtProperty& prop) {
    return this->uCamera::createUI(prop);
}

void uMotionCamera::createProperty(MtPropertyList& s) {
    this->uCamera::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFovType", &mFovType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetPos", &mOffsetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrackPos", &mTrackPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrackTarget", &mTrackTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrackLink", &mTrackLink, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoom", &mZoom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRoll", &mRoll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCameraList", "resource", reinterpret_cast<MT_MFUNC>(&::uMotionCamera::getCameraList), reinterpret_cast<MT_MFUNC>(&::uMotionCamera::setCameraList), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCut", &mCut, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrame", &mFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRepeat", &mRepeat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCutRepeat", &mCutRepeat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShowPath", &mShowPath, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShowLineOfSight", &mShowLineOfSight, 0u, 0u);
}

static auto ddon_emit_0x01b63880 __attribute__((used)) = &uMotionCamera::getCameraList;

f32 uMotionCamera::getFrameMax() {
    if (mpCameraList == nullptr) {
        return 0.0f;
    }
    const u32 t0 = mCut;
    const rCameraList::CAMERA_LIST_HDR* t1 = mpCameraList->mpHdr;
    const rCameraList::CAMERA_INFO* pcam = t1 != nullptr && t0 < t1->camera_num ? t1->pcamera[t0] : nullptr;
    if (pcam == nullptr) {
        return 0.0f;
    }
    return pcam->frame_num;
}

void uMotionCamera::move() {
    if (mpParent != nullptr) {
        if (mpParent->getBeFlag() != 1 && mpParent->getBeFlag() != 2) {
            mpParent = nullptr;
        }
    }
    if (mpCameraList != nullptr && (mUnitAttr & 16) != 0) {
        const rCameraList::CAMERA_INFO* pcam = mpCameraList->getCameraInfo(mCut);
        if (pcam == nullptr) {
            return;
        }
        const u32 frame_max = pcam->frame_num - 1;
        if (frame_max == 0) {
            return;
        }
        if (0.0f > mFrame) {
            mFrame = 0.0f;
        }
        if (!mRepeat && mFrame > frame_max) {
            mFrame = static_cast<f32>(frame_max);
        }
        if (mPrevCut != mCut) {
            nMotion::setupParam(&mMot_work_pos, &pcam->mot_pos);
            nMotion::setupParam(&mMot_work_target, &pcam->mot_target);
            nMotion::setupParam(&mMot_work_quat, &pcam->mot_quat);
            nMotion::setupCurveParam(&mMot_work_fov, &pcam->mot_fov);
            mPrevCut = mCut;
        }
        const f32 frame = mFrame <= frame_max ? mFrame : static_cast<f32>(frame_max);
        mCameraPos = nMotion::calcMotionKey(&mMot_work_pos, frame);
        mTargetPos = nMotion::calcMotionKey(&mMot_work_target, frame);
        const MtQuaternion quat = nMotion::calcMotionKey(&mMot_work_quat, frame);
        const MtMatrix mat(quat);
        mCameraUp = mat.m[1];
        mFov = nMotion::calcCurveKey(&mMot_work_fov, frame);
        mFovType = pcam->fovtype;
        mFrame += mSpeed * getDeltaTime();
        if (mFrame >= frame_max) {
            if (mRepeat) {
                mFrame = 0.0f;
                if (mpCameraList != nullptr && !mCutRepeat) {
                    if (mpCameraList->getCameraInfo(mCut + 1) != nullptr) {
                        ++mCut;
                    } else {
                        mCut = 0;
                    }
                }
            } else {
                mFrame = static_cast<f32>(frame_max);
            }
        }
    }
    if (mTrackLink) {
        mTrackTarget = mTrackPos;
    }
    uCamera::move();
}

const MtDTI& uMotionCamera::getDTI() const {
    return uMotionCamera::DTI;
}

