// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uGrassWind.h"
#include "../MT/MtDTI.h"
#include "../MT/MtLogisticMap.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cResource.h"
#include "cUnit.h"
#include "rGrassWind.h"
#include "sMain.h"
#include "sScene.h"
#include "uCoord.h"
#include "uGrassEffect.h"
#include "uWind.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGrassWind::MyDTI::newInstance() const {
    return nullptr;
}

void uGrassWind::usage() {
}

MtObject* uGrassWind::cSwingParameters::MyDTI::newInstance() const {
    return new (16u) uGrassWind::cSwingParameters;
}

__attribute__((weak)) MtObject* uGrassWindDirection::MyDTI::newInstance() const {
    DDON_STUB("uGrassWindDirection::MyDTI::newInstance")
    return nullptr;
}

MtObject* uGrassWindPoint::MyDTI::newInstance() const {
    return new (16u) uGrassWindPoint(MtFloat3(0.0f, 0.0f, 0.0f), 100.0f);
}

MtObject* uGrassWindLine::MyDTI::newInstance() const {
    return new (16u) uGrassWindLine(MtFloat3(0.0f, 0.0f, 0.0f), MtFloat3(0.0f, 0.0f, 0.0f), 100.0f);
}

MtObject* uGrassWindGlobal::MyDTI::newInstance() const {
    return new (16u) uGrassWindGlobal;
}

uGrassWind::cSwingParameters::cSwingParameters() {
    mElapsed = 1.0f;
    mElapsed2 = 0.0f;
    mElapsed3 = 0.0f;
    mModelAmp = 0.1f;
    mModelPhaseCoeff = 1.0f;
    mBias = 0.0f;
    mCurrentPhaseSpeed = 0.0f;
    mCurrentPhaseSpeed2 = 0.0f;
    mBasePhaseSpeed = 0.5f;
    mBasePhaseSpeed2 = 0.5f;
    mPhaseSpeed = 0.0f;
    mPhaseSpeed2 = 0.0f;
    mUpdateInterval = 1.0f;
    mDirectionalLogistic.setAmpValue(0.49f);
    mNoiseRate = 0.5f;
    mNoiseRate2 = 0.5f;
    mUseLogistic = false;
    mUseInterpolateSpeed = true;
    mInterpolateSpeed = 1.0f;
    mWindMatrix = MtMatrix(
        1.1743f, 1.4711f, 1.6447f, 0.0f,
        1.4711f, 1.6447f, 1.1743f, 0.0f,
        1.6447f, 1.1743f, 1.4711f, 0.0f,
        mElapsed2, mElapsed3, mElapsed4, 0.0f);
}

uGrassWind::cSwingParameters::~cSwingParameters() {
}

void uGrassWind::cSwingParameters::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mUseInterpolateSpeed", &mUseInterpolateSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterpolateSpeed", &mInterpolateSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseLogistic", &mUseLogistic, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdateInterval", &mUpdateInterval, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBias", &mBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mModelAmp", &mModelAmp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mModelPhaseCoeff", &mModelPhaseCoeff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBasePhaseSpeed", &mBasePhaseSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNoiseRate", &mNoiseRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPhaseSpeed", &mPhaseSpeed, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCurrentPhaseSpeed", &mCurrentPhaseSpeed, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBasePhaseSpeed2", &mBasePhaseSpeed2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNoiseRate2", &mNoiseRate2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPhaseSpeed2", &mPhaseSpeed2, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCurrentPhaseSpeed2", &mCurrentPhaseSpeed2, 1u, 0u);
}

MtUI* uGrassWind::cSwingParameters::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uGrassWind::cSwingParameters::updateSpeed() {
    if (mElapsed > mUpdateInterval) {
        if (mUseLogistic) {
            mPhaseSpeed = mBasePhaseSpeed + (mDirectionalLogistic.updateAmpValue() * 2.0f - 1.0f) * mNoiseRate;
            mPhaseSpeed2 = mBasePhaseSpeed2 + (mTurblanceLogistic.updateAmpValue() * 2.0f - 1.0f) * mNoiseRate2;
        } else {
            mPhaseSpeed = mBasePhaseSpeed + (MtRandom::getInstance().randomF32() * 2.0f - 1.0f) * mNoiseRate;
            mPhaseSpeed2 = mBasePhaseSpeed2 + (MtRandom::getInstance().randomF32() * 2.0f - 1.0f) * mNoiseRate2;
        }
        mPhaseSpeed = mPhaseSpeed < 1.0f ? mPhaseSpeed : 1.0f;
        mPhaseSpeed2 = mPhaseSpeed2 < 1.0f ? mPhaseSpeed2 : 1.0f;
        mPhaseSpeed = mPhaseSpeed > 0.0f ? mPhaseSpeed : 0.0f;
        mPhaseSpeed2 = mPhaseSpeed2 > 0.0f ? mPhaseSpeed2 : 0.0f;
        mElapsed -= mUpdateInterval;
    }
}

void uGrassWind::cSwingParameters::update(f32 frequency, f32 phase) {
    const MtVector3 UP(0.0f, 1.0f, 0.0f);
    bool interpolate = mUseInterpolateSpeed;
    f32 dt = sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
    if (dt > 0.1) {
        interpolate = false;
    }
    mElapsed += dt;
    updateSpeed();
    if (interpolate) {
        f32 idt = dt * mInterpolateSpeed;
        mCurrentPhaseSpeed += mPhaseSpeed > mCurrentPhaseSpeed ? idt * 0.6f : idt * -0.05f;
        mCurrentPhaseSpeed2 += mPhaseSpeed2 > mCurrentPhaseSpeed2 ? idt * 0.6f : idt * -0.05f;
    } else {
        mCurrentPhaseSpeed = mPhaseSpeed;
        mCurrentPhaseSpeed2 = mPhaseSpeed2;
    }
    f32 tmp_phase = dt * phase * mModelPhaseCoeff;
    mElapsed2 += tmp_phase * mCurrentPhaseSpeed;
    mElapsed3 += tmp_phase * mCurrentPhaseSpeed2;
    mElapsed4 += tmp_phase * (mPhaseSpeed + mPhaseSpeed2) * 0.5f;
    mElapsed2 = fmodf(mElapsed2, 6.28318548f);
    mElapsed3 = fmodf(mElapsed3, 6.28318548f);
    mElapsed4 = fmodf(mElapsed4, 6.28318548f);
    mWindMatrix.m[0] = MtVector4(1.1743f, 1.4711f, 1.6447f, 0.0f) * frequency;
    mWindMatrix.m[1] = MtVector4(1.4711f, 1.6447f, 1.1743f, 0.0f) * frequency;
    mWindMatrix.m[2] = MtVector4(1.6447f, 1.1743f, 1.4711f, 0.0f) * frequency;
    mWindMatrix.m[3] = MtVector4(mElapsed2, mElapsed3, mElapsed4, 0.0f);
}

__attribute__((weak)) MtVector4 uGrassWind::cSwingParameters::getRotationAngle(const MtVector3& pos, const f32 user_phase) {
        MtVector4 angle;
    angle = pos.transform(mWindMatrix);
        angle.x = cosf(fmodf(angle.x + user_phase, 6.28318548f)) * mModelAmp - mBias;
        angle.y = sinf(angle.x) * mModelAmp;
        angle.z = cosf(angle.z) * mModelAmp;
        return angle;
}

uGrassWind::uGrassWind(f32 Amplification, f32 Frequency, f32 Phase, u32 Priority) : uGrassEffect(Priority) {
    mAmplification = Amplification;
    mFrequency = Frequency;
    mPhase = Phase;
    mElapsedPhase = 0.0f;
    mWindGroup = 1;
    mpResource = nullptr;
    mSpeed = 1.0f;
    (sScene::mpInstance)->sScene::attach(static_cast<cUnit*>(this));
    mType = 0;
}

uGrassWind::~uGrassWind() {
    (sScene::mpInstance)->sScene::detach(static_cast<cUnit*>(this));
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void uGrassWind::createProperty(MtPropertyList& s) {
    this->uGrassEffect::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mAmplification", &mAmplification, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrequency", &mFrequency, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPhase", &mPhase, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElapsedPhase", &mElapsedPhase, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindGroup", &mWindGroup, 2048u, 0u);
}

MtUI* uGrassWind::createUI(MtProperty& prop) {
    return this->uGrassEffect::createUI(prop);
}

void uGrassWindDirection::createProperty(MtPropertyList& s) {
    this->uGrassWind::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDirection", &mDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParam", static_cast<MtObject*>(&mParam), 0u, 0u);
}

MtUI* uGrassWindDirection::createUI(MtProperty& prop) {
    return this->uGrassEffect::createUI(prop);
}

void uGrassWindDirection::getAABB(MtAABB& aabb) {
    aabb.maxpos.z = 0.0f;
    aabb.maxpos.pad_ = 0.0f;
    aabb.maxpos.x = 0.0f;
    aabb.maxpos.y = 0.0f;
    aabb.minpos.z = 0.0f;
    aabb.minpos.pad_ = 0.0f;
    aabb.minpos.x = 0.0f;
    aabb.minpos.y = 0.0f;
    aabb.minpos.x = -10000.0f;
    aabb.minpos.y = -10000.0f;
    aabb.minpos.z = -10000.0f;
    aabb.maxpos.x = 10000.0f;
    aabb.maxpos.y = 10000.0f;
    aabb.maxpos.z = 10000.0f;
}

MtVector3 uGrassWindDirection::getForce(const MtVector3& pos) {
    float t0 = _FSin(mElapsedPhase + (mFrequency * (((mDirection.x * pos.x) + (mDirection.y * pos.y)) + (mDirection.z * pos.z))), 0u, 0);
    f32 t1 = mAmplification;
    f32 t2 = mDirection.y;
    f32 t3 = mDirection.z;
    return MtVector3(mDirection.x * (t1 * (1.0f + t0)), t2 * (t1 * (1.0f + t0)), t3 * (t1 * (1.0f + t0)));
}

void uGrassWindDirection::move() {
    mParam.uGrassWind::cSwingParameters::update(mFrequency, mPhase);
    mElapsedPhase = fmodf(mElapsedPhase + (mParam.mCurrentPhaseSpeed * ((mPhase * mDeltaTime) / (sMain::mpInstance)->mFps)), 6.2831855f);
    play();
}

void uGrassWindDirection::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mElapsedPhase = fmodf(mElapsedPhase - (mFrequency * (((mDirection.x * offset.x) + (mDirection.y * offset.y)) + (mDirection.z * offset.z))), 6.2831855f);
}

uGrassWindPoint::~uGrassWindPoint() {
    sScene::getInstance()->detachNode(mNode);
}

void uGrassWindPoint::createProperty(MtPropertyList& s) {
    this->uGrassWind::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPoint", &mPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuation", &mAttenuation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParam", static_cast<MtObject*>(&mParam), 0u, 0u);
}

MtUI* uGrassWindPoint::createUI(MtProperty& prop) {
    return this->uGrassEffect::createUI(prop);
}

void uGrassWindPoint::getAABB(MtAABB& aabb) {
    aabb.minpos.x = mAABB.minpos.x;
    aabb.minpos.y = mAABB.minpos.y;
    aabb.minpos.z = mAABB.minpos.z;
    aabb.minpos.pad_ = 0.0f;
    aabb.maxpos.x = mAABB.maxpos.x;
    aabb.maxpos.y = mAABB.maxpos.y;
    aabb.maxpos.z = mAABB.maxpos.z;
    aabb.maxpos.pad_ = 0.0f;
}

bool uGrassWindPoint::getBoundary(MtSphere* sphere) {
    f32 t0 = mAABB.maxpos.x;
    f32 t1 = mAABB.maxpos.y;
    f32 t2 = mAABB.minpos.x;
    f32 t3 = mAABB.minpos.y;
    f32 t4 = mAABB.maxpos.z;
    f32 t5 = mAABB.minpos.z;
    sphere->pos.x = 0.5f * (t0 + t2);
    sphere->pos.y = 0.5f * (t1 + t3);
    sphere->pos.z = 0.5f * (t4 + t5);
    sphere->r = __builtin_sqrtf((((t0 - (0.5f * (t0 + t2))) * (t0 - (0.5f * (t0 + t2)))) + ((t1 - (0.5f * (t1 + t3))) * (t1 - (0.5f * (t1 + t3))))) + ((t4 - (0.5f * (t4 + t5))) * (t4 - (0.5f * (t4 + t5)))));
    return true;
}

MtVector3 uGrassWindPoint::getForce(const MtVector3& pos) {
    MtVector3 dir = pos - mWorldPos;
    f32 len = dir.length();
    f32 angle = len * mFrequency + mElapsedPhase;
    f32 sine = sinf(angle) + 1.0f;
    f32 att = 1.0f - len / mAttenuation;
    att = att < 1.0f ? att : 1.0f;
    att = att > 0.0f ? att : 0.0f;
    dir *= 1.0f / len;
    return dir * (sine * (att * mAmplification));
}

void uGrassWindPoint::move() {
    mParam.uGrassWind::cSwingParameters::update(mFrequency, mPhase);
    mElapsedPhase = fmodf(mElapsedPhase + (mParam.mCurrentPhaseSpeed * ((mPhase * mDeltaTime) / (sMain::mpInstance)->mFps)), 6.2831855f);
    play();
}

void uGrassWindPoint::moveAfter() {
    mWorldPos = mPoint;
    if (mpParent != nullptr && !mpParent->isEnable()) {
        mpParent = nullptr;
        kill();
    }
    if (mpParent != nullptr) {
        mWorldPos = MtVector3(mWorldPos.transform(mpParent->getWorldMatrix(mParentNo)));
    }
    mAABB.minpos = mAABB.maxpos = mWorldPos;
    mAABB.minpos -= mAttenuation;
    mAABB.maxpos += mAttenuation;
}

void uGrassWindPoint::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpParent != nullptr) {
        return;
    }
    mPoint.x = offset.x + mPoint.x;
    mPoint.y = offset.y + mPoint.y;
    mPoint.z = offset.z + mPoint.z;
}

__attribute__((weak)) MtVector4 uGrassWindPoint::getAngle(const MtVector3& pos, const f32& phase) {
    DDON_STUB("uGrassWindPoint::getAngle")
    __builtin_unreachable();
}

uGrassWindLine::uGrassWindLine(MtFloat3 Tail, MtFloat3 Head, f32 Attenuation) : uGrassWind(100.0f, 1.0f, 1.0f, 127), mHeadPoint(Head), mTailPoint(Tail), mHeadAttenuation(Attenuation), mTailAttenuation(Attenuation), mpParent(nullptr), mHeadParentNo(-1), mTailParentNo(-1) {
    mType = GWT_LINE;
}

uGrassWindLine::~uGrassWindLine() {
    sScene::getInstance()->detachNode(mNode);
}

void uGrassWindLine::createProperty(MtPropertyList& s) {
    this->uGrassWind::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadPoint", &mHeadPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadAttenuation", &mHeadAttenuation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTailPoint", &mTailPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTailAttenuation", &mTailAttenuation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadParentNo", &mHeadParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTailParentNo", &mTailParentNo, 0u, 0u);
}

MtUI* uGrassWindLine::createUI(MtProperty& prop) {
    return this->uGrassEffect::createUI(prop);
}

void uGrassWindLine::getAABB(MtAABB& aabb) {
    aabb.minpos.x = mAABB.minpos.x;
    aabb.minpos.y = mAABB.minpos.y;
    aabb.minpos.z = mAABB.minpos.z;
    aabb.minpos.pad_ = 0.0f;
    aabb.maxpos.x = mAABB.maxpos.x;
    aabb.maxpos.y = mAABB.maxpos.y;
    aabb.maxpos.z = mAABB.maxpos.z;
    aabb.maxpos.pad_ = 0.0f;
}

bool uGrassWindLine::getBoundary(MtSphere* sphere) {
    f32 t0 = mAABB.maxpos.x;
    f32 t1 = mAABB.maxpos.y;
    f32 t2 = mAABB.minpos.x;
    f32 t3 = mAABB.minpos.y;
    f32 t4 = mAABB.maxpos.z;
    f32 t5 = mAABB.minpos.z;
    sphere->pos.x = 0.5f * (t0 + t2);
    sphere->pos.y = 0.5f * (t1 + t3);
    sphere->pos.z = 0.5f * (t4 + t5);
    sphere->r = __builtin_sqrtf((((t0 - (0.5f * (t0 + t2))) * (t0 - (0.5f * (t0 + t2)))) + ((t1 - (0.5f * (t1 + t3))) * (t1 - (0.5f * (t1 + t3))))) + ((t4 - (0.5f * (t4 + t5))) * (t4 - (0.5f * (t4 + t5)))));
    return true;
}

__attribute__((weak)) MtVector3 uGrassWindLine::getForce(const MtVector3& pos) {
    DDON_STUB("uGrassWindLine::getForce")
    __builtin_unreachable();
}

void uGrassWindLine::move() {
    mElapsedPhase = fmodf(mElapsedPhase + ((mPhase * mDeltaTime) / (sMain::mpInstance)->mFps), 6.2831855f);
    play();
}

void uGrassWindLine::moveAfter() {
    MtVector3 head = mHeadPoint;
    MtVector3 tail = mTailPoint;
    if (mpParent != nullptr && !mpParent->isEnable()) {
        mpParent = nullptr;
        kill();
    }
    if (mpParent != nullptr) {
        head = MtVector3(head.transform(mpParent->getWorldMatrix(mHeadParentNo)));
        tail = MtVector3(tail.transform(mpParent->getWorldMatrix(mTailParentNo)));
    }
    mOrigin = tail;
    mAxis = head - tail;
    MtAABB tail_aabb(tail - mTailAttenuation, tail + mTailAttenuation);
    MtAABB head_aabb(head - mHeadAttenuation, head + mHeadAttenuation);
    mAABB.minpos = MtVector3(
        tail_aabb.minpos.x < head_aabb.minpos.x ? tail_aabb.minpos.x : head_aabb.minpos.x,
        tail_aabb.minpos.y < head_aabb.minpos.y ? tail_aabb.minpos.y : head_aabb.minpos.y,
        tail_aabb.minpos.z < head_aabb.minpos.z ? tail_aabb.minpos.z : head_aabb.minpos.z);
    mAABB.maxpos = MtVector3(
        head_aabb.maxpos.x < tail_aabb.maxpos.x ? tail_aabb.maxpos.x : head_aabb.maxpos.x,
        head_aabb.maxpos.y < tail_aabb.maxpos.y ? tail_aabb.maxpos.y : head_aabb.maxpos.y,
        head_aabb.maxpos.z < tail_aabb.maxpos.z ? tail_aabb.maxpos.z : head_aabb.maxpos.z);
}

void uGrassWindLine::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpParent != nullptr) {
        return;
    }
    mHeadPoint.x = offset.x + mHeadPoint.x;
    mHeadPoint.y = offset.y + mHeadPoint.y;
    mHeadPoint.z = offset.z + mHeadPoint.z;
    mTailPoint.x = offset.x + mTailPoint.x;
    mTailPoint.y = offset.y + mTailPoint.y;
    mTailPoint.z = offset.z + mTailPoint.z;
}

void uGrassWindGlobal::createProperty(MtPropertyList& s) {
    this->uGrassWind::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpWind", reinterpret_cast<MtObject* *>(&mpWind), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStiffness", &mStiffness, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDamper", &mDamper, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPhaseCoefficient", &mPhaseCoefficient, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPhaseAttenuation", &mPhaseAttenuation, 0u, 0u);
}

MtUI* uGrassWindGlobal::createUI(MtProperty& prop) {
    return this->uGrassEffect::createUI(prop);
}

void uGrassWindGlobal::move() {
    if (mpWind != nullptr) {
        if ((mpWind->mBeFlag - 1u) > 1u) {
            mpWind = nullptr;
        }
    } else {
        mpWind = nullptr;
    }
}

MtVector3 uGrassWindGlobal::getForce(const MtVector3& pos) {
    if (mpWind != nullptr) {
        return mpWind->getWindForce(pos);
    } else {
        return MtVector3::Zero;
    }
}

const MtDTI& uGrassWind::cSwingParameters::getDTI() const {
    return uGrassWind::cSwingParameters::DTI;
}

const MtDTI& uGrassWind::getDTI() const {
    return uGrassWind::DTI;
}

void uGrassWind::getDrawUnitState(u32& type, u32& priority) const {
    type = 7;
    priority = (~getPriority()) & 255u;
}

MtVector4 uGrassWind::getInfo() {
    return MtVector4::Zero;
}

MtVector4 uGrassWind::getInfo2() {
    return MtVector4::Zero;
}

MtVector3 uGrassWind::getDirection(const MtVector3& pos) {
    return MtVector3::Zero;
}

MtVector4 uGrassWind::getAngle(const MtVector3& pos, const f32& phase) {
    return MtVector4::Zero;
}

MtVector3 uGrassWind::getForce(const MtVector3& pos) {
    return MtVector3::Zero;
}

sScene::Node* uGrassWind::getSceneNode() {
    return nullptr;
}

const MtDTI& uGrassWindPoint::getDTI() const {
    return uGrassWindPoint::DTI;
}

MtVector4 uGrassWindPoint::getInfo() {
    MtVector4 result;
    f32 t0 = mAttenuation;
    result.x = mWorldPos.x;
    result.y = mWorldPos.y;
    result.z = mWorldPos.z;
    result.w = t0;
    return result;
}

MtVector3 uGrassWindPoint::getDirection(const MtVector3& pos) {
    if (1.1920929e-7f > __builtin_sqrtf((((pos.x - mWorldPos.x) * (pos.x - mWorldPos.x)) + ((pos.y - mWorldPos.y) * (pos.y - mWorldPos.y))) + ((pos.z - mWorldPos.z) * (pos.z - mWorldPos.z)))) {
        return MtVector3(pos.x - mWorldPos.x, pos.y - mWorldPos.y, pos.z - mWorldPos.z);
    } else {
        return MtVector3((pos.x - mWorldPos.x) * (1.0f / __builtin_sqrtf((((pos.x - mWorldPos.x) * (pos.x - mWorldPos.x)) + ((pos.y - mWorldPos.y) * (pos.y - mWorldPos.y))) + ((pos.z - mWorldPos.z) * (pos.z - mWorldPos.z)))), (pos.y - mWorldPos.y) * (1.0f / __builtin_sqrtf((((pos.x - mWorldPos.x) * (pos.x - mWorldPos.x)) + ((pos.y - mWorldPos.y) * (pos.y - mWorldPos.y))) + ((pos.z - mWorldPos.z) * (pos.z - mWorldPos.z)))), (pos.z - mWorldPos.z) * (1.0f / __builtin_sqrtf((((pos.x - mWorldPos.x) * (pos.x - mWorldPos.x)) + ((pos.y - mWorldPos.y) * (pos.y - mWorldPos.y))) + ((pos.z - mWorldPos.z) * (pos.z - mWorldPos.z)))));
    }
}

sScene::Node* uGrassWindPoint::getSceneNode() {
    return &mNode;
}

const MtDTI& uGrassWindGlobal::getDTI() const {
    return uGrassWindGlobal::DTI;
}

MtVector3 uGrassWindGlobal::getDirection(const MtVector3& pos) {
    MtVector3 frame56(getForce(pos));
    if (1.1920929e-7f > __builtin_sqrtf(((frame56.x * frame56.x) + (frame56.y * frame56.y)) + (frame56.z * frame56.z))) {
        return MtVector3(frame56.x, frame56.y, frame56.z);
    } else {
        return MtVector3(frame56.x * (1.0f / __builtin_sqrtf(((frame56.x * frame56.x) + (frame56.y * frame56.y)) + (frame56.z * frame56.z))), frame56.y * (1.0f / __builtin_sqrtf(((frame56.x * frame56.x) + (frame56.y * frame56.y)) + (frame56.z * frame56.z))), frame56.z * (1.0f / __builtin_sqrtf(((frame56.x * frame56.x) + (frame56.y * frame56.y)) + (frame56.z * frame56.z))));
    }
}

MtVector4 uGrassWindGlobal::getAngle(const MtVector3& pos, const f32& phase) {
    return MtVector4::Zero;
}

const MtDTI& uGrassWindDirection::getDTI() const {
    return uGrassWindDirection::DTI;
}

void uGrassWindDirection::getDrawUnitState(u32& type, u32& priority) const {
    type = 8;
    priority = (~getPriority()) & 255u;
}

MtVector4 uGrassWindDirection::getInfo() {
    MtVector4 result;
    result.x = mDirection.x;
    result.y = mDirection.y;
    result.z = mDirection.z;
    result.w = 0.0f;
    return result;
}

MtVector3 uGrassWindDirection::getDirection(const MtVector3& pos) {
    MtVector3 result;
    result.x = mDirection.x;
    result.y = mDirection.y;
    result.z = mDirection.z;
    result.pad_ = 0.0f;
    return result;
}

MtVector4 uGrassWindDirection::getAngle(const MtVector3& pos, const f32& phase) {
    return mParam.uGrassWind::cSwingParameters::getRotationAngle(pos, phase);
}

const MtDTI& uGrassWindLine::getDTI() const {
    return uGrassWindLine::DTI;
}

MtVector4 uGrassWindLine::getInfo() {
    MtVector4 result;
    f32 t0 = mTailAttenuation;
    result.x = mOrigin.x;
    result.y = mOrigin.y;
    result.z = mOrigin.z;
    result.w = t0;
    return result;
}

MtVector4 uGrassWindLine::getInfo2() {
    MtVector4 result;
    f32 t0 = mHeadAttenuation;
    f32 t1 = mTailAttenuation;
    result.x = mAxis.x;
    result.y = mAxis.y;
    result.z = mAxis.z;
    result.w = t0 - t1;
    return result;
}

sScene::Node* uGrassWindLine::getSceneNode() {
    return &mNode;
}

inline uGrassWind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassWind::MyDTI uGrassWind::DTI("uGrassWind", &::uGrassEffect::DTI, 3992ul, 0u, 1u);

inline uGrassWind::cSwingParameters::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassWind::cSwingParameters::MyDTI uGrassWind::cSwingParameters::DTI("uGrassWind::cSwingParameters", &::MtObject::DTI, 176ul, 0u, 0u);

inline uGrassWindDirection::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassWindDirection::MyDTI uGrassWindDirection::DTI("uGrassWindDirection", &::uGrassWind::DTI, 4176ul, 0u, 0u);

inline uGrassWindPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassWindPoint::MyDTI uGrassWindPoint::DTI("uGrassWindPoint", &::uGrassWind::DTI, 4288ul, 0u, 0u);

inline uGrassWindLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassWindLine::MyDTI uGrassWindLine::DTI("uGrassWindLine", &::uGrassWind::DTI, 4144ul, 0u, 0u);

inline uGrassWindGlobal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassWindGlobal::MyDTI uGrassWindGlobal::DTI("uGrassWindGlobal", &::uGrassWind::DTI, 4016ul, 0u, 0u);

inline void* uGrassWind::cSwingParameters::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(uGrassWind::cSwingParameters::DTI)->memAlloc(sz, align, uGrassWind::cSwingParameters::DTI.getID());
}

inline void* uGrassWindGlobal::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uGrassWindGlobal::DTI.::MtDTI::getID());
}

inline uGrassWindGlobal::uGrassWindGlobal() : uGrassWind(100.0f, 1.0f, 1.0f, 127), mpWind(nullptr), mStiffness(1.0f), mDamper(0.5f), mPhaseCoefficient(2.0f), mPhaseAttenuation(0.4f) {
    // unproven
}

inline void* uGrassWindLine::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uGrassWindLine::DTI.::MtDTI::getID());
}

inline void* uGrassWindPoint::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(uGrassWindPoint::DTI)->memAlloc(sz, align, uGrassWindPoint::DTI.getID());
}

