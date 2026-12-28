// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "cCamInterporate.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cCamInterporate<MtVector3>::MyDTI::newInstance() const {
    return new (16u) ::cCamInterporate<MtVector3>;
}

void cCamInterporate<float>::operator delete(void* p_addr) {
    ::cCamInterporate<float>::getAllocator()->memFree(p_addr);
}

MtObject* cCamInterporate<float>::MyDTI::newInstance() const {
    return new (16u) ::cCamInterporate<float>;
}

MtObject* cCamInterporateTime<MtVector3>::MyDTI::newInstance() const {
    return new (16u) ::cCamInterporateTime<MtVector3>;
}

MtObject* cCamInterporateTime<float>::MyDTI::newInstance() const {
    return new (16u) ::cCamInterporateTime<float>;
}

MtObject* cCamInterporateVec3::MyDTI::newInstance() const {
    return new (16u) cCamInterporateVec3;
}

void cCamInterporateVec3::operator delete(void* p_addr) {
    cCamInterporateVec3::getAllocator()->memFree(p_addr);
}

MtObject* cCamInterporateAng3Time::MyDTI::newInstance() const {
    return new (16u) cCamInterporateAng3Time;
}

MtObject* cCamInterporateRange::MyDTI::newInstance() const {
    return new (16u) cCamInterporateRange;
}

void cCamInterporateRange::operator delete(void* p_addr) {
    cCamInterporateRange::getAllocator()->memFree(p_addr);
}

MtObject* cCamInterporateRangeF32::MyDTI::newInstance() const {
    return new (16u) cCamInterporateRangeF32;
}

MtObject* cCamInterporateAng::MyDTI::newInstance() const {
    return new (16u) cCamInterporateAng;
}

MtObject* cCamInterporateRangeAng::MyDTI::newInstance() const {
    return new (16u) cCamInterporateRangeAng;
}

void cCamInterporateRangeAng::operator delete(void* p_addr) {
    cCamInterporateRangeAng::getAllocator()->memFree(p_addr);
}

const MtVector3& cCamInterporateVec3::interporateRot(const MtVector3& targetPos, const MtVector3& center, f32 rate) {
    const f32 MAX_RATE = 1.1f;
    if (mSpring > 1.0f) {
        mSpring = 1.0f;
    }
    mDamping = 2.0f * sqrt(mSpring);
    if (mDamping > 1.0f) {
        mDamping = 1.0f;
    }
    if (rate < 0.0f) {
        mNow = targetPos;
    } else {
        while (rate > 0.0f) {
            f32 t = rate < MAX_RATE ? rate : MAX_RATE;
            MtVector3 camVecI = targetPos - center;
            f32 iX = 0.0f, iY = 0.0f, nX = 0.0f, nY = 0.0f;
            if (camVecI.lengthSq() <= 1.1920929e-07f) {
                camVecI = MtVector3::One;
            }
            calcAngle(iX, iY, camVecI);
            MtVector3 camVecN = mNow - center;
            if (camVecN.lengthSq() <= 1.1920929e-07f) {
                camVecN = MtVector3::One;
            }
            calcAngle(nX, nY, camVecN);
            f32 dslX = nDDOMath::getRadianDifference(nX, iX);
            f32 dslY = nDDOMath::getRadianDifference(nY, iY);
            f32 accelX = nDDOMath::getRadianDifference(nDDOMath::clampRadian(-mSpring * dslX), nDDOMath::clampRadian(mVelocity.x * mDamping));
            f32 accelY = nDDOMath::getRadianDifference(nDDOMath::clampRadian(-mSpring * dslY), nDDOMath::clampRadian(mVelocity.y * mDamping));
            mVelocity.x = nDDOMath::clampRadian(mVelocity.x + accelX * t);
            mVelocity.y = nDDOMath::clampRadian(mVelocity.y + accelY * t);
            nX = nDDOMath::clampRadian(nX + mVelocity.x * t);
            nY = nDDOMath::clampRadian(nY + mVelocity.y * t);
            f32 displace = camVecN.length() - camVecI.length();
            f32 accel = -mSpring * displace - mDamping * mVelocity.z;
            mVelocity.z += accel * t;
            MtMatrix mat;
            mat.setRotateX(nX);
            mat.mulRotateY(nY);
            MtVector3 vec = mat.m[2];
            vec.setLength(camVecN.length() + mVelocity.z * t);
            mNow = vec + center;
            rate -= MAX_RATE;
        }
    }
    return mNow;
}

bool cCamInterporateTime<MtVector3>::endCheck() {
    if (this->mNearlyZero > ::__builtin_fabsf(this->mDisplace.x)) {
        if (this->mNearlyZero > ::__builtin_fabsf(this->mDisplace.y)) {
            if (this->mNearlyZero > ::__builtin_fabsf(this->mDisplace.z)) {
                return true;
            }
        }
    }
    return false;
}

MtObject* cCamInterAll::MyDTI::newInstance() const {
    return new (16u) cCamInterAll;
}

MtUI* cCamInterporate<float>::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void cCamInterporate<float>::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mNow", &this->mNow, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mVelocity", &this->mVelocity, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSpring", &this->mSpring, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDamping", &this->mDamping, 1u, 0u);
}

const MtDTI& cCamInterporateTime<float>::getDTI() const {
    return cCamInterporateTime<float>::DTI;
}

void cCamInterporateTime<float>::copy(const cCamInterporate<float>* pParam) {
    cCamInterporate<f32>::copy(pParam);
    const cCamInterporateTime<f32>* pParamT = static_cast<const cCamInterporateTime<f32>*>(pParam);
    mIsEnd = pParamT->mIsEnd;
    mTime = pParamT->mTime;
    mTimeMax = pParamT->mTimeMax;
    mStartSpring = pParamT->mStartSpring;
    mNearlyZero = pParamT->mNearlyZero;
    mDisplace = pParamT->mDisplace;
}

float cCamInterporate<float>::calcDisplace(const float& now, const float& end) {
    return (now) - (end);
}

float cCamInterporate<float>::calcAccel(const float& displace, const float& velocity) {
    return (-((displace) * this->mSpring)) - ((velocity) * this->mDamping);
}

void cCamInterporate<float>::updateVelocity(const float& accel) {
    this->mVelocity = (accel) + this->mVelocity;
}

void cCamInterporate<float>::updatePosition(const float& velocity) {
    this->mNow = this->mVelocity + this->mNow;
}

void cCamInterporate<float>::copy(const cCamInterporate<float>* pParam) {
    this->mNow = pParam->mNow;
    this->mVelocity = pParam->mVelocity;
    this->mSpring = pParam->mSpring;
    this->mDamping = pParam->mDamping;
}

const MtDTI& cCamInterporate<float>::getDTI() const {
    return cCamInterporate<float>::DTI;
}

MtUI* cCamInterporate<MtVector3>::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void cCamInterporate<MtVector3>::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mNow", &this->mNow, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mVelocity", &this->mVelocity, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSpring", &this->mSpring, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDamping", &this->mDamping, 1u, 0u);
}

const MtDTI& cCamInterporateTime<MtVector3>::getDTI() const {
    return cCamInterporateTime<MtVector3>::DTI;
}

void cCamInterporateTime<MtVector3>::copy(const cCamInterporate<MtVector3>* pParam) {
    this->cCamInterporateTime::cCamInterporate::copy(pParam);
    const cCamInterporateTime* pParamT = static_cast<const cCamInterporateTime*>(pParam);
    mIsEnd = pParamT->mIsEnd;
    mTime = pParamT->mTime;
    mTimeMax = pParamT->mTimeMax;
    mStartSpring = pParamT->mStartSpring;
    mNearlyZero = pParamT->mNearlyZero;
    mDisplace = pParamT->mDisplace;
}

MtVector3 cCamInterporate<MtVector3>::calcDisplace(const MtVector3& now, const MtVector3& end) {
    return ::MtVector3(now.x - end.x, now.y - end.y, now.z - end.z);
}

MtVector3 cCamInterporate<MtVector3>::calcAccel(const MtVector3& displace, const MtVector3& velocity) {
    return displace * -mSpring - velocity * mDamping;
}

void cCamInterporate<MtVector3>::updateVelocity(const MtVector3& accel) {
    this->mVelocity.x = accel.x + this->mVelocity.x;
    this->mVelocity.y = accel.y + this->mVelocity.y;
    this->mVelocity.z = accel.z + this->mVelocity.z;
}

void cCamInterporate<MtVector3>::updatePosition(const MtVector3& velocity) {
    this->mNow.x = this->mVelocity.x + this->mNow.x;
    this->mNow.y = this->mVelocity.y + this->mNow.y;
    this->mNow.z = this->mVelocity.z + this->mNow.z;
}

void cCamInterporate<MtVector3>::copy(const cCamInterporate<MtVector3>* pParam) {
    this->mNow = pParam->mNow;
    this->mVelocity = pParam->mVelocity;
    this->mSpring = pParam->mSpring;
    this->mDamping = pParam->mDamping;
}

const MtDTI& cCamInterporate<MtVector3>::getDTI() const {
    return cCamInterporate<MtVector3>::DTI;
}

void cCamInterAll::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsEnd", &mIsEnd, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterFrameNow", &mInterFrameNow, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterFrame", &mInterFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterC", static_cast<MtObject*>(&mInterC), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterT", static_cast<MtObject*>(&mInterT), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterU", static_cast<MtObject*>(&mInterU), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterF", &mInterF, 0u, 0u);
}

const MtDTI& cCamInterAll::getDTI() const {
    return cCamInterAll::DTI;
}

const MtDTI& cCamInterporateRangeAng::getDTI() const {
    return cCamInterporateRangeAng::DTI;
}

f32 cCamInterporateAng::calcDisplace(const f32& now, const f32& end) {
    return nDDOMath::getRadianDifference(now, end);
}

f32 cCamInterporateAng::calcAccel(const f32& displace, const f32& velocity) {
    const f32 t0 = velocity;
    f32 t1 = mDamping;
    f32 t2 = nDDOMath::clampRadian(-((displace) * mSpring));
    f32 f2 = nDDOMath::clampRadian(t0 * t1);
    return nDDOMath::getRadianDifference(t2, f2);
}

void cCamInterporateAng::updateVelocity(const f32& accel) {
    const f32 t0 = accel;
    float t1 = mVelocity;
    mVelocity = t0 + t1;
    mVelocity = nDDOMath::clampRadian(t0 + t1);
}

void cCamInterporateAng::updatePosition(const f32& velocity) {
    float t0 = mNow;
    mNow = mVelocity + t0;
    mNow = nDDOMath::clampRadian(mVelocity + t0);
}

const MtDTI& cCamInterporateAng::getDTI() const {
    return cCamInterporateAng::DTI;
}

const MtDTI& cCamInterporateRangeF32::getDTI() const {
    return cCamInterporateRangeF32::DTI;
}

const MtDTI& cCamInterporateRange::getDTI() const {
    return cCamInterporateRange::DTI;
}

const MtDTI& cCamInterporateAng3Time::getDTI() const {
    return cCamInterporateAng3Time::DTI;
}

MtVector3 cCamInterporateAng3Time::calcDisplace(const MtVector3& now, const MtVector3& end) {
    MtVector3 result;
    result.pad_ = 0.0f;
    result.x = nDDOMath::getRadianDifference(now.x, end.x);
    result.y = nDDOMath::getRadianDifference(now.y, end.y);
    result.z = nDDOMath::getRadianDifference(now.z, end.z);
    return result;
}

MtVector3 cCamInterporateAng3Time::calcAccel(const MtVector3& displace, const MtVector3& velocity) {
    MtVector3 v1 = displace * -mSpring;
    MtVector3 v2 = velocity * mDamping;
    clampRadianVec3(v1);
    clampRadianVec3(v2);
    return getRadianDifferenceVec3(v1, v2);
}

void cCamInterporateAng3Time::updateVelocity(const MtVector3& accel) {
    const f32 t0 = accel.x;
    f32 t1 = mVelocity.x;
    mVelocity.x = t0 + t1;
    mVelocity.y = accel.y + mVelocity.y;
    mVelocity.z = accel.z + mVelocity.z;
    mVelocity.x = nDDOMath::clampRadian(t0 + t1);
    mVelocity.y = nDDOMath::clampRadian(mVelocity.y);
    mVelocity.z = nDDOMath::clampRadian(mVelocity.z);
}

void cCamInterporateAng3Time::updatePosition(const MtVector3& velocity) {
    f32 t0 = mNow.x;
    mNow.x = mVelocity.x + t0;
    mNow.y = mVelocity.y + mNow.y;
    mNow.z = mVelocity.z + mNow.z;
    mNow.x = nDDOMath::clampRadian(mVelocity.x + t0);
    mNow.y = nDDOMath::clampRadian(mNow.y);
    mNow.z = nDDOMath::clampRadian(mNow.z);
}

const MtDTI& cCamInterporateVec3::getDTI() const {
    return cCamInterporateVec3::DTI;
}

const MtVector3& cCamInterporateRange::interporateTransform(const MtVector3& targetPos, const MtMatrix& m, const MtVector3& vec, f32 rate) {
    MtVector3 vecTar;
    MtVector3 vecNow;
    MtMatrix mat = m;
    mat.mulScale(MtVector3(1.0f, 1.0f, -1.0f));
    vecTar = targetPos.transform(mat);
    vecNow = mNow.transform(mat);
    calcAdjustElem(vecTar.x, vecNow.x, vec.x);
    calcAdjustElem(vecTar.y, vecNow.y, vec.y);
    calcAdjustElem(vecTar.z, vecNow.z, vec.z);
    vecTar = vecTar.transform(mat.inverse());
    return interporate(vecTar, rate);
}

f32 cCamInterporateRangeAng::interporateRangeAng(f32 targetPos, f32 radius, f32 rate) {
    f32 dist = nDDOMath::getRadianDifference(targetPos, mNow);
    if (fabs(dist) > radius) {
        if (dist < 0.0f) {
            radius = -radius;
        }
        dist = nDDOMath::clampRadian(mNow + radius);
        dist = nDDOMath::getRadianDifference(targetPos, dist);
        targetPos = nDDOMath::clampRadian(mNow + dist);
    } else {
        targetPos = mNow;
    }
    return interporate(targetPos, rate);
}

const MtVector3& cCamInterporate<MtVector3>::interporate(const MtVector3& targetPos, f32 rate) {
    const f32 MAX_RATE = 1.1f;
    if (mSpring > 1.0f) {
        mSpring = 1.0f;
    }
    mDamping = sqrt(mSpring) * 2.0f;
    if (mDamping > 1.0f) {
        mDamping = 1.0f;
    }
    if (rate < 0.0f) {
        mNow = targetPos;
    } else {
        while (rate > 0.0f) {
            f32 t = rate < MAX_RATE ? rate : MAX_RATE;
            MtVector3 vDisplace = calcDisplace(mNow, targetPos);
            MtVector3 vAccel = calcAccel(vDisplace, mVelocity);
            vAccel *= t;
            mVelocity *= t;
            updateVelocity(vAccel);
            updatePosition(mVelocity);
            rate -= MAX_RATE;
        }
    }
    return mNow;
}

const MtVector3& cCamInterporateTime<MtVector3>::interporateTime(const MtVector3& targetPos, f32 time) {
    // Approximate from the ELF
    const f32 t0 = targetPos.y;
    const f32 t1 = targetPos.z;
    this->mDisplace.x = this->::cCamInterporate<MtVector3>::mNow.x - targetPos.x;
    this->mDisplace.y = this->::cCamInterporate<MtVector3>::mNow.y - t0;
    this->mDisplace.z = this->::cCamInterporate<MtVector3>::mNow.z - t1;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 92) = 0;
    f32 t2 = this->mTime;
    this->mTime = t2 + time;
    if (this->mTime >= this->mTimeMax) {
        this->mTime = this->mTimeMax;
        this->::cCamInterporate<MtVector3>::mNow.x = targetPos.x;
        this->::cCamInterporate<MtVector3>::mNow.y = targetPos.y;
        this->::cCamInterporate<MtVector3>::mNow.z = targetPos.z;
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 28) = 0;
        this->mIsEnd = this->mTimeMax >= this->mTimeMax;
        if (this->::cCamInterporateTime<MtVector3>::endCheck()) {
            this->mIsEnd = true;
        }
        return this->::cCamInterporate<MtVector3>::mNow;
    } else {
        f32 rate = ::MtEaseCurve::Smooth.::MtEaseCurve::easeIn((t2 + time) / this->mTimeMax);
        this->::cCamInterporate<MtVector3>::mSpring = this->mStartSpring + (rate * (1.0f - this->mStartSpring));
        this->::cCamInterporate<MtVector3>::interporate(targetPos, time);
        this->mIsEnd = this->mTime >= this->mTimeMax;
        if (this->::cCamInterporateTime<MtVector3>::endCheck()) {
            this->mIsEnd = true;
        }
        return this->::cCamInterporate<MtVector3>::mNow;
    }
}

void cCamInterAll::initializeAll(const MtVector3& eye, const MtVector3& look, const MtVector3& up, f32 fov, f32 frame, f32 startSpring) {
    if (0.0f >= frame) {
    } else {
        mInterC.mNow.x = eye.x;
        mInterC.mNow.y = eye.y;
        mInterC.mNow.z = eye.z;
        mInterC.mNow.pad_ = 0.0f;
        mInterC.mVelocity.x = MtVector3::Zero.x;
        mInterC.mVelocity.y = MtVector3::Zero.y;
        mInterC.mVelocity.z = MtVector3::Zero.z;
        mInterC.mVelocity.pad_ = 0.0f;
        mInterC.mSpring = startSpring;
        mInterT.mNow.x = look.x;
        mInterT.mNow.y = look.y;
        mInterT.mNow.z = look.z;
        mInterT.mNow.pad_ = 0.0f;
        mInterT.mVelocity.x = MtVector3::Zero.x;
        mInterT.mVelocity.y = MtVector3::Zero.y;
        mInterT.mVelocity.z = MtVector3::Zero.z;
        mInterT.mVelocity.pad_ = 0.0f;
        mInterT.mSpring = mInterC.mSpring;
        mInterU.mNow.x = up.x;
        mInterU.mNow.y = up.y;
        mInterU.mNow.z = up.z;
        mInterU.mNow.pad_ = 0.0f;
        mInterU.mVelocity.x = MtVector3::Zero.x;
        mInterU.mVelocity.y = MtVector3::Zero.y;
        mInterU.mVelocity.z = MtVector3::Zero.z;
        mInterU.mVelocity.pad_ = 0.0f;
        mInterU.mSpring = mInterT.mSpring;
        mInterF.mNow = fov;
        mInterF.mVelocity = 0.0f;
        mInterF.mSpring = mInterU.mSpring;
        mInterFrameNow = 0.0f;
        mInterFrame = frame;
        mIsEnd = false;
        mInitC.x = eye.x;
        mInitC.y = eye.y;
        mInitC.z = eye.z;
        mInitC.pad_ = 0.0f;
        mInitT.x = look.x;
        mInitT.y = look.y;
        mInitT.z = look.z;
        mInitT.pad_ = 0.0f;
        mInitU.x = up.x;
        mInitU.y = up.y;
        mInitU.z = up.z;
        mInitU.pad_ = 0.0f;
        mInitF = mInterF.mNow;
    }
}

bool cCamInterAll::interporateAllXX(const MtVector3& eye, const MtVector3& look, const MtVector3& up, f32 fov, f32 time) {
    if (!mIsEnd) {
        interporateAllInit(time);
        mInterC.interporate(eye, time);
        mInterT.interporate(look, time);
        mInterU.interporate(up, time);
        mInterF.interporate(fov, time);
    }
    return mIsEnd;
}

bool cCamInterAll::interporateAllXR(const MtVector3& eye, const MtVector3& look, const MtVector3& lookCenter, const MtVector3& up, f32 fov, f32 time) {
    if (!mIsEnd) {
        interporateAllInit(time);
        mInterC.interporate(eye, time);
        mInterT.interporateRot(look, lookCenter, time);
        mInterU.interporate(up, time);
        mInterF.interporate(fov, time);
    }
    return mIsEnd;
}

inline cCamInterporateRangeAng::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamInterporateRangeAng::MyDTI cCamInterporateRangeAng::DTI("cCamInterporateRangeAng", &::cCamInterporateAng::DTI, 24ul, 0u, 0u);

inline cCamInterAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamInterAll::MyDTI cCamInterAll::DTI("cCamInterAll", &::MtObject::DTI, 320ul, 0u, 0u);

