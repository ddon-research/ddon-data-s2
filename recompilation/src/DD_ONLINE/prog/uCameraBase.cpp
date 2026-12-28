// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "uCameraBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../XFramework/cDraw.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uCameraBase::MyDTI::newInstance() const {
    return new (16u) uCameraBase;
}

uCameraBase::uCameraBase() {
    mCameraAim = mCameraPos;
    mTargetAim = mTargetPos;
    mCamUpAim = mCameraUp;
    mFovAim = mFov;
    mbInitial = false;
    mbFinal = false;
    mRoll = 0.0f;
    mRollAim = 0.0f;
    mFovType = FOV_V;
    for (u32 i = 0; i < 6; i++) {
        mFrustum[i] = MtVector4::Zero;
    }
    calcFrustum(false);
}

void uCameraBase::calcFrustum(bool bDisp) {
    MtMatrix projMat = getProjMat();
    MtMatrix viewMat = getViewMat();
    MtMatrix viewprojInv = (viewMat * projMat).inverse();
    MtVector4 v[8] = {
        MtVector4(1.0f, 1.0f, 1.0f, 1.0f),
        MtVector4(1.0f, 1.0f, 0.0f, 1.0f),
        MtVector4(-1.0f, 1.0f, 1.0f, 1.0f),
        MtVector4(-1.0f, 1.0f, 0.0f, 1.0f),
        MtVector4(1.0f, -1.0f, 1.0f, 1.0f),
        MtVector4(1.0f, -1.0f, 0.0f, 1.0f),
        MtVector4(-1.0f, -1.0f, 1.0f, 1.0f),
        MtVector4(-1.0f, -1.0f, 0.0f, 1.0f),
    };
    MtVector4 dv[8];
    for (s32 k = 0; k < 8; k++) {
        dv[k] = v[k].transform(viewprojInv);
        dv[k] *= 1.0f / dv[k].w;
    }
    mFrustum[0] = MtPlane(MtVector3(dv[4]), MtVector3(dv[1]), MtVector3(dv[0]));
    mFrustum[1] = MtPlane(MtVector3(dv[2]), MtVector3(dv[3]), MtVector3(dv[6]));
    mFrustum[2] = MtPlane(MtVector3(dv[0]), MtVector3(dv[1]), MtVector3(dv[2]));
    mFrustum[3] = MtPlane(MtVector3(dv[6]), MtVector3(dv[5]), MtVector3(dv[4]));
    mFrustum[4] = MtPlane(MtVector3(dv[0]), MtVector3(dv[2]), MtVector3(dv[4]));
    mFrustum[5] = MtPlane(MtVector3(dv[5]), MtVector3(dv[3]), MtVector3(dv[1]));
}

uCameraBase::~uCameraBase() {
}

void uCameraBase::createProperty(MtPropertyList& s) {
    this->uCamera::createProperty(s);
}

MtUI* uCameraBase::createUI(MtProperty& prop) {
    return this->uCamera::createUI(prop);
}

MtMatrix uCameraBase::getViewMat() {
    MtMatrix vm;
    vm.setLookAtRH(mCameraPos, mTargetPos, mCameraUp);
    return vm;
}

MtMatrix uCameraBase::getProjMat() {
    MtMatrix pj;
    pj.setPerspectiveFovRH(mNearPlane, mFarPlane, mFov * 0.017453294f, mAspect);
    if (mFovType != FOV_V) {
        f32 t0 = mAspect;
        pj.m[0].x = pj.m[0].x / (1.0f / t0);
        pj.m[1].y = t0 * pj.m[1].y;
        return pj;
    } else {
        return pj;
    }
}

void uCameraBase::draw(cDraw* pdraw) {
}

void uCameraBase::init() {
    mbInitial = true;
}

void uCameraBase::update(const f32 deltaTime, const f32 deltaSec) {
    calcFrustum(false);
}

bool uCameraBase::calcCameraUp(const MtVector3& cameraPos, const MtVector3& targetPos, const f32 roll, MtVector3& cameraUp) {
    MtVector3 tmpX;
    MtVector3 tmpY;
    MtVector3 tmpZ;
    tmpZ = targetPos - cameraPos;
    if (tmpZ.lengthSq() <= 1.1920929e-07f) {
        return false;
    }
    tmpZ = tmpZ.normalizeFast();
    tmpX = MtVector3::AxisY.outerProduct(tmpZ);
    if (tmpX.lengthSq() <= 1.1920929e-07f) {
        MtVector3 up = MtVector3::AxisY;
        if (tmpZ.x > 0.0f) {
            up.x = -0.1f;
        } else {
            up.x = 0.1f;
        }
        up = up.normalizeFast();
        tmpX = up.outerProduct(tmpZ);
    }
    tmpX = tmpX.normalizeFast();
    tmpY = tmpZ.outerProduct(tmpX);
    tmpY = tmpY.normalizeFast();
    MtMatrix mat;
    mat.setRotateAxis(tmpZ, roll);
    MtVector3 _y = tmpY.transformNormal(mat);
    cameraUp = _y;
    return true;
}

void uCameraBase::calcAngle(f32& outX, f32& outY, const MtVector3& pos1, const MtVector3& pos2) {
    const f32 t0 = pos1.x;
    const f32 t1 = pos2.x;
    const f32 t2 = pos1.z;
    const f32 t3 = pos2.z;
    if (1.1920929e-7f >= __builtin_sqrtf((((t0 - t1) * (t0 - t1)) + ((pos1.y - pos2.y) * (pos1.y - pos2.y))) + ((t2 - t3) * (t2 - t3)))) {
        outX = 0.0f;
        outY = nDDOMath::clampRadian(atan2f(t0 - t1, t2 - t3));
    } else {
        if (-1.0f >= ((pos1.y - pos2.y) / __builtin_sqrtf((((t0 - t1) * (t0 - t1)) + ((pos1.y - pos2.y) * (pos1.y - pos2.y))) + ((t2 - t3) * (t2 - t3))))) {
            outX = 1.5707964f;
            outY = nDDOMath::clampRadian(atan2f(t0 - t1, t2 - t3));
        } else {
            if (((pos1.y - pos2.y) / __builtin_sqrtf((((t0 - t1) * (t0 - t1)) + ((pos1.y - pos2.y) * (pos1.y - pos2.y))) + ((t2 - t3) * (t2 - t3)))) >= 1.0f) {
                outX = -1.5707964f;
                outY = nDDOMath::clampRadian(atan2f(t0 - t1, t2 - t3));
            } else {
                float t4 = acosf((pos1.y - pos2.y) / __builtin_sqrtf((((t0 - t1) * (t0 - t1)) + ((pos1.y - pos2.y) * (pos1.y - pos2.y))) + ((t2 - t3) * (t2 - t3))));
                outX = nDDOMath::clampRadian(-1.5707964f + t4);
                outY = nDDOMath::clampRadian(atan2f(t0 - t1, t2 - t3));
            }
        }
    }
}

void uCameraBase::calcAngle(f32& outX, f32& outY, const MtVector3& vec) {
    outX = calcAngleX(vec);
    outY = calcAngleY(vec);
}

f32 uCameraBase::calcAngleX(const MtVector3& vec) {
    f32 length = vec.length();
    if (length <= 1.1920929e-07f) {
        return 0.0f;
    }
    f32 f = vec.y / length;
    if (f <= -1.0f) {
        return 1.57079637f;
    }
    if (f >= 1.0f) {
        return -1.57079637f;
    }
    return nDDOMath::clampRadian(acosf(f) - 1.57079637f);
}

f32 uCameraBase::calcAngleY(const MtVector3& vec) {
    return nDDOMath::clampRadian(atan2f(vec.x, vec.z));
}

f32 uCameraBase::getDeltaTime() {
    return sMain::getInstance()->mDeltaTime;
}

f32 uCameraBase::getDeltaSec() {
    return sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps;
}

MtObject* cCameraInfo::MyDTI::newInstance() const {
    return new (16u) cCameraInfo;
}

void cCameraInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCameraPos", &mCameraPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRoll", &mRoll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFov", &mFov, 0u, 0u);
}

MtObject* cCameraSeqInfo::MyDTI::newInstance() const {
    return new (16u) cCameraSeqInfo;
}

void* cCameraSeqInfo::operator new(size_t sz, u32 align) {
    return cCameraSeqInfo::getAllocator()->memAlloc(sz, align, cCameraSeqInfo::DTI.getID());
}

cCameraSeqInfo::cCameraSeqInfo() {
    mTime = 0.0f;
    mType = static_cast<CAMSEQ_TYPE>(0);
    mRate = 100;
    mQuake = -1;
    mNearBlurLimit = -1.0f;
    mFarBlurLimit = -1.0f;
    mNear = -1.0f;
    mFar = -1.0f;
    mFocal = -1.0f;
    mMotionBlur = false;
    mInvalidAdjust = false;
    mInvAdjCam = false;
    mInvAdjTar = false;
}

void cCameraSeqInfo::createProperty(MtPropertyList& s) {
    this->cCameraInfo::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTime", &mTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", reinterpret_cast<s32*>(&mType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRate", &mRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuake", &mQuake, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNearBlurLimit", &mNearBlurLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFarBlurLimit", &mFarBlurLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNear", &mNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFar", &mFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFocal", &mFocal, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMotionBlur", &mMotionBlur, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInvalidAdjust", &mInvalidAdjust, 0u, 0u);
}

MtUI* cCameraSeqInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

cCameraSeqInfo& cCameraSeqInfo::operator=(const cCameraSeqInfo& info) {
    mCameraPos = info.mCameraPos;
    mTargetPos = info.mTargetPos;
    mRoll = info.mRoll;
    mFov = info.mFov;
    mTime = info.mTime;
    mType = info.mType;
    mRate = info.mRate;
    mQuake = info.mQuake;
    mNearBlurLimit = info.mNearBlurLimit;
    mFarBlurLimit = info.mFarBlurLimit;
    mNear = info.mNear;
    mFar = info.mFar;
    mFocal = info.mFocal;
    mMotionBlur = info.mMotionBlur;
    mInvalidAdjust = info.mInvalidAdjust;
    mInvAdjCam = info.mInvAdjCam;
    mInvAdjTar = info.mInvAdjTar;
    return *this;
}

MtObject* cCameraSeqInfo2::MyDTI::newInstance() const {
    return new (16u) cCameraSeqInfo2;
}

void* cCameraSeqInfo2::operator new(size_t sz, u32 align) {
    return cCameraSeqInfo2::getAllocator()->memAlloc(sz, align, cCameraSeqInfo2::DTI.getID());
}

cCameraSeqInfo2::cCameraSeqInfo2() {
}

void cCameraSeqInfo2::createProperty(MtPropertyList& s) {
    this->cCameraSeqInfo::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mInvAdjCam", &mInvAdjCam, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInvAdjTar", &mInvAdjTar, 0u, 0u);
}

MtUI* cCameraSeqInfo2::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* cCameraQuake::MyDTI::newInstance() const {
    return new (16u) cCameraQuake;
}

void cCameraQuake::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mState", reinterpret_cast<s32*>(&mTask[0].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mNo", &mTask[0].mNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mTime", &mTask[0].mTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mHeadTime", &mTask[0].mHeadTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mMainTime", &mTask[0].mMainTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mTailTime", &mTask[0].mTailTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mMagnitude", &mTask[0].mMagnitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mPos", &mTask[0].mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mRadius", &mTask[0].mRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mSpread", &mTask[0].mSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mDamping", &mTask[0].mDamping, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mPeriod", &mTask[0].mPeriod, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mCamera1QuakeTime", &mTask[0].mCamera1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mTarget1QuakeTime", &mTask[0].mTarget1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mRoll1QuakeTime", &mTask[0].mRoll1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mRndDrop", &mTask[0].mRndDrop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mHeadCurve", reinterpret_cast<s32*>(&mTask[0].mHeadCurve), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mTailCurve", reinterpret_cast<s32*>(&mTask[0].mTailCurve), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mRoll", &mTask[0].mRoll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mBalance", &mTask[0].mBalance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[0].mbAsync", &mTask[0].mbAsync, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mState", reinterpret_cast<s32*>(&mTask[1].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mNo", &mTask[1].mNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mTime", &mTask[1].mTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mHeadTime", &mTask[1].mHeadTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mMainTime", &mTask[1].mMainTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mTailTime", &mTask[1].mTailTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mMagnitude", &mTask[1].mMagnitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mPos", &mTask[1].mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mRadius", &mTask[1].mRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mSpread", &mTask[1].mSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mDamping", &mTask[1].mDamping, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mPeriod", &mTask[1].mPeriod, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mCamera1QuakeTime", &mTask[1].mCamera1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mTarget1QuakeTime", &mTask[1].mTarget1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mRoll1QuakeTime", &mTask[1].mRoll1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mRndDrop", &mTask[1].mRndDrop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mHeadCurve", reinterpret_cast<s32*>(&mTask[1].mHeadCurve), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mTailCurve", reinterpret_cast<s32*>(&mTask[1].mTailCurve), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mRoll", &mTask[1].mRoll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mBalance", &mTask[1].mBalance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[1].mbAsync", &mTask[1].mbAsync, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mState", reinterpret_cast<s32*>(&mTask[2].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mNo", &mTask[2].mNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mTime", &mTask[2].mTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mHeadTime", &mTask[2].mHeadTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mMainTime", &mTask[2].mMainTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mTailTime", &mTask[2].mTailTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mMagnitude", &mTask[2].mMagnitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mPos", &mTask[2].mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mRadius", &mTask[2].mRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mSpread", &mTask[2].mSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mDamping", &mTask[2].mDamping, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mPeriod", &mTask[2].mPeriod, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mCamera1QuakeTime", &mTask[2].mCamera1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mTarget1QuakeTime", &mTask[2].mTarget1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mRoll1QuakeTime", &mTask[2].mRoll1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mRndDrop", &mTask[2].mRndDrop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mHeadCurve", reinterpret_cast<s32*>(&mTask[2].mHeadCurve), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mTailCurve", reinterpret_cast<s32*>(&mTask[2].mTailCurve), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mRoll", &mTask[2].mRoll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mBalance", &mTask[2].mBalance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[2].mbAsync", &mTask[2].mbAsync, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[3].mState", reinterpret_cast<s32*>(&mTask[3].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[4].mState", reinterpret_cast<s32*>(&mTask[4].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[5].mState", reinterpret_cast<s32*>(&mTask[5].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[6].mState", reinterpret_cast<s32*>(&mTask[6].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[7].mState", reinterpret_cast<s32*>(&mTask[7].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[8].mState", reinterpret_cast<s32*>(&mTask[8].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTask[9].mState", reinterpret_cast<s32*>(&mTask[9].mState), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMagnitude", &mMagnitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRollMag", &mRollMag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBalance", &mBalance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbAsync", &mbAsync, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCamera1QuakeTime", &mCamera1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTarget1QuakeTime", &mTarget1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRoll1QuakeTime", &mRoll1QuakeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraTimer", &mCameraTimer[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetTimer", &mTargetTimer[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mRollTimer", &mRollTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraAmp", &mCameraAmp[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetAmp", &mTargetAmp[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mRollAmp", &mRollAmp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraCycle", &mCameraCycle[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetCycle", &mTargetCycle[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mRollCycle", &mRollCycle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbCameraInit", &mbCameraInit[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mbTargetInit", &mbTargetInit[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mbRollInit", &mbRollInit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRndDrop", &mRndDrop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbQuakeActive", &mbQuakeActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbSleep", &mbSleep, 0u, 0u);
}

MtUI* cCameraQuake::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cCameraQuake::init() {
    for (s32 i = 0; i < QUAKE_TASK_MAX; ++i) {
        mTask[i].mState = STATE_EMPTY;
        mTask[i].mNo = 0;
        mTask[i].mTime = 0.0f;
        mTask[i].mHeadTime = 0.0f;
        mTask[i].mMainTime = 0.0f;
        mTask[i].mTailTime = 0.0f;
        mTask[i].mMagnitude = MtVector3::Zero;
        mTask[i].mPos = MtVector3::Zero;
        mTask[i].mRadius = 0.0f;
        mTask[i].mSpread = 0.0f;
        mTask[i].mDamping = 0.0f;
        mTask[i].mPeriod = 0.0f;
        mTask[i].mCamera1QuakeTime = 0.1f;
        mTask[i].mTarget1QuakeTime = 0.1f;
        mTask[i].mRoll1QuakeTime = 0.1f;
        mTask[i].mRndDrop = 0.5f;
        mTask[i].mHeadCurve = EASE_LINER;
        mTask[i].mTailCurve = EASE_LINER;
        mTask[i].mRoll = 0.0f;
        mTask[i].mBalance = 0.0f;
        mTask[i].mbAsync = false;
    }
    for (s32 i = 0; i < 3; ++i) {
        mCameraTimer[i] = 0.0f;
        mTargetTimer[i] = 0.0f;
        mCameraAmp[i] = 0.0f;
        mTargetAmp[i] = 0.0f;
        mCameraCycle[i] = 0.0f;
        mTargetCycle[i] = 0.0f;
        mbCameraInit[i] = true;
        mbTargetInit[i] = true;
    }
    mMagnitude = 0.0f;
    mGain = 0.0f;
    mRollMag = 0.0f;
    mBalance = 0.0f;
    mbAsync = false;
    mbSleep = false;
    mRollTimer = 0.0f;
    mRollAmp = 0.0f;
    mRollCycle = 0.0f;
    mbRollInit = false;
    mRndDrop = 0.5f;
    mCamera1QuakeTime = 0.1f;
    mTarget1QuakeTime = 0.1f;
    mRoll1QuakeTime = 0.1f;
    mRoll = 0.0f;
    mFovAim = 0.0f;
    mbQuakeActive = false;
    mQuakeNo = -1;
}

void cCameraQuake::update(const f32 deltaTime, const f32 deltaSec) {
    scheduler(deltaSec);
    execute(deltaSec);
}

void cCameraQuake::scheduler(f32 deltaSec) {
    f32 rate = 1.0f;
    if (static_cast<sCameraExt*>(sCamera::getInstance())->mDefaultPreset == 3) {
        if (static_cast<sCameraExt*>(sCamera::getInstance())->isPlayerTargetCamera()) {
            rate = 0.7f;
        } else {
            rate = 1.0f;
        }
    }
    
    QUAKE_TASK* pQ = mTask;
    for (s32 i = 0; i < 16; i++) {
        if (pQ->mState == STATE_SET) {
            MtVector3 diff = pQ->mPos - mCameraPos;
            f32 dist = diff.length();
            if (pQ->mRadius > FLT_EPSILON && dist <= pQ->mRadius) {
                pQ->mState = STATE_ACTIVE;
                pQ->mTime = 0.0f;
                pQ->mMagnitude *= 1.0f - (1.0f - pQ->mDamping * 0.01f) * (dist / pQ->mRadius);
                pQ->mMagnitude *= rate;
                continue;
            } else {
                pQ->mRadius += pQ->mSpread * deltaSec;
                pQ->mPeriod -= deltaSec;
                if (pQ->mPeriod <= 0.0f) {
                    pQ->mState = STATE_EMPTY;
                }
            }
        }
        pQ++;
    }
    
    bool bActive = false;
    mMagnitude = MtVector3::Zero;
    mGain = 1.0f;
    mRollMag = 0.0f;
    mBalance = 0.0f;
    mbAsync = false;
    
    bool prioLow = true;
    bool registFirst = true;
    s32 quakeNo = -1;
    
    pQ = mTask;
    for (s32 i = 0; i < 16; i++, pQ++) {
        if (pQ->mState == STATE_ACTIVE) {
            f32 gain = 0.0f;
            if (pQ->mHeadTime > FLT_EPSILON && pQ->mTime <= pQ->mHeadTime) {
                gain = pQ->mTime / pQ->mHeadTime;
                switch (pQ->mHeadCurve) {
                case EASE_SMOOTH:
                    gain = MtEaseCurve::Smooth.easeIn(gain);
                    break;
                case EASE_LINER:
                    gain = MtEaseCurve::Linear.easeIn(gain);
                    break;
                case EASE_EXPONENT:
                    gain = MtEaseCurve::Exponent.easeIn(gain);
                    break;
                }
            } else if (pQ->mTime <= pQ->mHeadTime + pQ->mMainTime) {
                gain = 1.0f;
            } else if (pQ->mTailTime > FLT_EPSILON && pQ->mTime <= pQ->mHeadTime + pQ->mMainTime + pQ->mTailTime) {
                gain = (pQ->mHeadTime + pQ->mMainTime + pQ->mTailTime - pQ->mTime) / pQ->mTailTime;
                switch (pQ->mTailCurve) {
                case EASE_SMOOTH:
                    gain = MtEaseCurve::Smooth.easeIn(gain);
                    break;
                case EASE_LINER:
                    gain = MtEaseCurve::Linear.easeIn(gain);
                    break;
                case EASE_EXPONENT:
                    gain = MtEaseCurve::Exponent.easeIn(gain);
                    break;
                }
            } else {
                pQ->mState = STATE_EMPTY;
                gain = 0.0f;
            }
    
            bool regist = false;
            MtVector3 mag = pQ->mMagnitude * gain;
            if (registFirst) {
                if (mag.lengthSq() > mMagnitude.lengthSq()) {
                    regist = true;
                }
            } else if (prioLow) {
                if (1.0f > pQ->mMainTime) {
                    regist = true;
                } else if (mag.lengthSq() > mMagnitude.lengthSq()) {
                    regist = true;
                }
            } else {
                if (1.0f > pQ->mMainTime) {
                    if (mag.lengthSq() > mMagnitude.lengthSq()) {
                        regist = true;
                    }
                }
            }
    
            if (regist) {
                mMagnitude = pQ->mMagnitude;
                mGain = gain;
                mCamera1QuakeTime = pQ->mCamera1QuakeTime;
                mTarget1QuakeTime = pQ->mTarget1QuakeTime;
                mRoll1QuakeTime = pQ->mRoll1QuakeTime;
                mRndDrop = pQ->mRndDrop;
                mRollMag = pQ->mRoll;
                mBalance = pQ->mBalance;
                mbAsync = pQ->mbAsync;
    
                if (1.0f > pQ->mMainTime) {
                    prioLow = false;
                } else {
                    prioLow = true;
                }
                bActive = true;
                registFirst = false;
                quakeNo = i;
            }
    
            pQ->mTime += deltaSec;
        }
    }
    
    if (bActive) {
        if (quakeNo != mQuakeNo) {
            mQuakeNo = quakeNo;
            mbQuakeActive = false;
        }
        if (!mbQuakeActive) {
            for (s32 i = 0; i < 3; i++) {
                mCameraTimer[i] = 0.0f;
                mTargetTimer[i] = 0.0f;
                mbCameraInit[i] = true;
                mbTargetInit[i] = true;
            }
            mRollTimer = 0.0f;
            mbRollInit = true;
        }
    } else {
        mQuakeNo = -1;
    }
    mbQuakeActive = bActive;
}

__attribute__((weak)) void cCameraQuake::execute(f32 deltaSec) {
    DDON_STUB("cCameraQuake::execute")
    /* stub */
}

void cCameraQuake::set(uintptr taskNo, f32 headTime, f32 mainTime, f32 tailTime, const MtVector3& magnitude, const MtVector3& pos, f32 radius, f32 spread, f32 damping, f32 period, f32 cam1QuakeTime, f32 tar1QuakeTime, f32 roll1QuakeTime, f32 randDrop, cCameraQuake::EASE_TYPE headCurve, cCameraQuake::EASE_TYPE tailCurve, f32 roll, f32 balance, bool bAsync) {
    for (s32 i = 0; i < 16; i++) {
        if (mTask[i].mState == STATE_EMPTY) {
            mTask[i].mState = STATE_SET;
            mTask[i].mNo = taskNo;
            mTask[i].mHeadTime = headTime;
            mTask[i].mMainTime = mainTime;
            mTask[i].mTailTime = tailTime;
            mTask[i].mMagnitude = magnitude;
            mTask[i].mPos = pos;
            mTask[i].mRadius = radius;
            mTask[i].mSpread = spread;
            mTask[i].mDamping = damping;
            mTask[i].mPeriod = period;
            mTask[i].mCamera1QuakeTime = cam1QuakeTime;
            mTask[i].mTarget1QuakeTime = tar1QuakeTime;
            mTask[i].mRoll1QuakeTime = roll1QuakeTime;
            mTask[i].mRndDrop = randDrop;
            mTask[i].mHeadCurve = headCurve;
            mTask[i].mTailCurve = tailCurve;
            mTask[i].mRoll = roll;
            mTask[i].mBalance = balance;
            mTask[i].mbAsync = bAsync;
            break;
        }
    }
}

void cCameraQuake::del(uintptr taskNo, bool foceDel) {
    for (s32 i = 0; i < QUAKE_TASK_MAX; i++) {
        if (mTask[i].mState == STATE_EMPTY) {
            continue;
        }
        if (mTask[i].mNo == taskNo) {
            mTask[i].mMainTime = 0.1f;
            if (foceDel) {
                mTask[i].mTime = 0.2f;
                mTask[i].mHeadTime = 0.1f;
                mTask[i].mTailTime = 0.1f;
            } else {
                mTask[i].mTime = 0.1f;
                mTask[i].mTailTime += 0.1f;
            }
            mTask[i].mNo = -1;
        }
    }
}

const MtDTI& cCameraQuake::getDTI() const {
    return cCameraQuake::DTI;
}

const MtDTI& uCameraBase::getDTI() const {
    return uCameraBase::DTI;
}

const MtDTI& cCameraInfo::getDTI() const {
    return cCameraInfo::DTI;
}

const MtDTI& cCameraSeqInfo::getDTI() const {
    return cCameraSeqInfo::DTI;
}

const MtDTI& cCameraSeqInfo2::getDTI() const {
    return cCameraSeqInfo2::DTI;
}

inline uCameraBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCameraBase::MyDTI uCameraBase::DTI("uCameraBase", &::uCamera::DTI, 2704ul, 0u, 0u);

inline cCameraInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCameraInfo::MyDTI cCameraInfo::DTI("cCameraInfo", &::MtObject::DTI, 64ul, 0u, 0u);

inline cCameraSeqInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCameraSeqInfo::MyDTI cCameraSeqInfo::DTI("cCameraSeqInfo", &::cCameraInfo::DTI, 96ul, 0u, 0u);

inline cCameraSeqInfo2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCameraSeqInfo2::MyDTI cCameraSeqInfo2::DTI("cCameraSeqInfo2", &::cCameraSeqInfo::DTI, 96ul, 0u, 0u);

inline cCameraQuake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCameraQuake::MyDTI cCameraQuake::DTI("cCameraQuake", &::MtObject::DTI, 2352ul, 0u, 0u);

