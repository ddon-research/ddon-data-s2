// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uShadowRegion.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cUnit.h"
#include "sScene.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uShadowRegion::MyDTI::newInstance() const {
    return nullptr;
}

uShadowRegion::~uShadowRegion() {
    (sScene::mpInstance)->sScene::detach(static_cast<cUnit*>(this));
}

void uShadowRegion::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mShadowGroup", reinterpret_cast<MT_MFUNC>(&::uShadowRegion::getShadowGroup), reinterpret_cast<MT_MFUNC>(&::uShadowRegion::setShadowGroup), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAttr", reinterpret_cast<MT_MFUNC>(&::uShadowRegion::getAttr), reinterpret_cast<MT_MFUNC>(&::uShadowRegion::setAttr), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mIntensity", &mIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
}

static auto ddon_emit_0x01b64590 __attribute__((used)) = &uShadowRegion::getShadowGroup;

static auto ddon_emit_0x01b645a0 __attribute__((used)) = &uShadowRegion::setShadowGroup;

static auto ddon_emit_0x01b645b0 __attribute__((used)) = &uShadowRegion::getAttr;

static auto ddon_emit_0x01b645c0 __attribute__((used)) = &uShadowRegion::setAttr;

MtUI* uShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uShadowRegion::moveAfter() {
    if (mpParent == nullptr) {
        return;
    }
    if ((mpParent->mBeFlag - 1u) > 1u) {
        mpParent = nullptr;
    }
}

MtObject* uPointShadowRegion::MyDTI::newInstance() const {
    return new (16u) uPointShadowRegion;
}

void uPointShadowRegion::usage() {
}

uPointShadowRegion::~uPointShadowRegion() {
}

void uPointShadowRegion::createProperty(MtPropertyList& s) {
    this->uShadowRegion::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
}

void uPointShadowRegion::moveAfter() {
    mWPos = mPos;
    if (mpParent != nullptr) {
        mWPos = mWPos.transform(mpParent->getWorldMatrix(mParentNo));
    }
    mBoundingBox = MtAABB(mWPos - MtVector3(mEnd, mEnd, mEnd), mWPos + MtVector3(mEnd, mEnd, mEnd));
    mBoundingSphere = MtSphere(mWPos, mEnd);
    uShadowRegion::moveAfter();
}

MtUI* uPointShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

f32 uPointShadowRegion::calcIntensity(const MtSphere& sphere) const {
    MtVector3 dir = mWPos - sphere.pos;
    f32 dist = dir.length();
    dist -= sphere.r;
    if (dist > mEnd) {
        return 0.0f;
    }
    f32 atn = (dist < mStart) ? 1.0f : 1.0f - (dist - mStart) / (mEnd - mStart);
    atn = (0.0f > atn) ? 0.0f : atn;
    atn = (1.0f < atn) ? 1.0f : atn;
    return atn * mIntensity;
}

MtObject* uSpotShadowRegion::MyDTI::newInstance() const {
    return new (16u) uSpotShadowRegion;
}

void uSpotShadowRegion::usage() {
}

uSpotShadowRegion::~uSpotShadowRegion() {
}

void uSpotShadowRegion::createProperty(MtPropertyList& s) {
    this->uShadowRegion::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetMode", &mTargetMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTarget", reinterpret_cast<MtObject* *>(&mpTarget), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetNo", &mTargetNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCone", &mCone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpread", &mSpread, 0u, 0u);
}

void uSpotShadowRegion::moveAfter() {
    if (mpTarget != nullptr && (mpTarget->getBeFlag() - 1u) > 1u) {
        mpTarget = nullptr;
    }
    mWPos = mPos;
    if (mpParent != nullptr) {
        mWPos = mWPos.transform(mpParent->getWorldMatrix(mParentNo));
    }
    MtVector3 tgt = mWPos;
    if (mTargetMode) {
        MtVector3 pos = mTargetPos;
        if (mpTarget != nullptr) {
            pos = pos.transform(mpTarget->getWorldMatrix(mTargetNo));
        }
        mWDir = (pos - tgt).normalize();
    } else {
        mWDir = mDir;
        if (mpParent != nullptr) {
            mWDir = mWDir.transformNormal(mpParent->getWorldMatrix(mParentNo));
        }
    }
    f32 tt = tanf(mCone * 0.5f * 0.0174532942f);
    f32 r = sqrtf(tt * tt + 0.25f) * mEnd;
    mBoundingSphere = MtSphere(mWPos + mWDir * (mEnd * 0.5f), r);
    mBoundingBox = MtAABB(MtVector3(mBoundingSphere.pos) - MtVector3(r, r, r), MtVector3(mBoundingSphere.pos) + MtVector3(r, r, r));
    uShadowRegion::moveAfter();
}

MtUI* uSpotShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

f32 uSpotShadowRegion::calcIntensity(const MtSphere& sphere) const {
    MtVector3 dir(sphere.pos);
    dir -= mWPos;
    f32 dist = __builtin_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    if (!(dist < 1.1920929e-7f)) {
        f32 inv = 1.0f / dist;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }
    dist -= sphere.r;
    if (dist > mEnd) {
        return 0.0f;
    }
    f32 a = dir.x * mWDir.x + dir.y * mWDir.y + dir.z * mWDir.z;
    f32 astart = cosf((((mCone - mSpread) / 180.0f) * 3.1415927f) * 0.5f);
    f32 aend = _FSin(((mCone / 180.0f) * 3.1415927f) * 0.5f, 1u, 0);
    if (a < aend) {
        return 0.0f;
    }
    f32 atn;
    if (dist < mStart) {
        atn = 1.0f;
    } else {
        atn = 1.0f - (dist - mStart) / (mEnd - mStart);
    }
    if (a < astart) {
        atn *= 1.0f - (a - astart) / (aend - astart);
    }
    return atn * mIntensity;
}

MtObject* uCapsuleShadowRegion::MyDTI::newInstance() const {
    return new (16u) uCapsuleShadowRegion;
}

void uCapsuleShadowRegion::usage() {
}

uCapsuleShadowRegion::~uCapsuleShadowRegion() {
}

void uCapsuleShadowRegion::createProperty(MtPropertyList& s) {
    this->uShadowRegion::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPosA", &mPosA, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosB", &mPosB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
}

void uCapsuleShadowRegion::moveAfter() {
    uShadowRegion::moveAfter();
    mWPosA = mPosA;
    mWPosB = mPosB;
    if (mpParent != nullptr) {
        mWPosA = mWPosA.transform(mpParent->getWorldMatrix(mParentNo));
        mWPosB = mWPosB.transform(mpParent->getWorldMatrix(mParentNo));
    }
    mBoundingBox = MtAABB(mPosA.minimize(mPosB) - MtVector3(mEnd, mEnd, mEnd), mPosA.maximize(mPosB) + MtVector3(mEnd, mEnd, mEnd));
    MtVector3 center = (mBoundingBox.minpos + mBoundingBox.maxpos) * 0.5f;
    mBoundingSphere = MtSphere(center, (center - mBoundingBox.minpos).length());
    uShadowRegion::moveAfter();
}

MtUI* uCapsuleShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

f32 uCapsuleShadowRegion::calcIntensity(const MtSphere& sphere) const {
    MtLineSegment line_seg(mWPosA, mWPosB);
    f32 dist = sqrtf(MtCollision::sqrDistance(sphere.pos, line_seg, nullptr));
    dist -= sphere.r;
    if (dist > mEnd) {
        return 0.0f;
    }
    f32 atn = (dist < mStart) ? 1.0f : 1.0f - (dist - mStart) / (mEnd - mStart);
    atn = (0.0f > atn) ? 0.0f : atn;
    atn = (1.0f < atn) ? 1.0f : atn;
    return atn * mIntensity;
}

MtObject* uCuboidShadowRegion::MyDTI::newInstance() const {
    return new (16u) uCuboidShadowRegion;
}

uCuboidShadowRegion::~uCuboidShadowRegion() {
}

void uCuboidShadowRegion::createProperty(MtPropertyList& s) {
    this->uShadowRegion::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCenter", &mCenter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mAngle", reinterpret_cast<MT_MFUNC>(&::uCuboidShadowRegion::getAngle), reinterpret_cast<MT_MFUNC>(&::uCuboidShadowRegion::setAngle), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTopFace", &mTopFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBottomFace", &mBottomFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrontFace", &mFrontFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBackFace", &mBackFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLeftFace", &mLeftFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRightFace", &mRightFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Adjust center", static_cast<MT_MFUNC>(&::uCuboidShadowRegion::adjustCenter), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDecayStart", &mDecayStart, 0u, 0u);
}

MtVector3 uCuboidShadowRegion::getAngle() const {
    MtMatrix mat;
    mat.setRotateQuaternion(mQuat);
    return mat.eulerAngleZXY();
}

void uCuboidShadowRegion::setAngle(const MtVector3& ang) {
    MtMatrix mat;
    mat.setRotateZXY(ang);
    mQuat.setRotationMatrix(mat);
    if (mQuat.w < 0.0f) {
        mQuat *= -1.0f;
    }
}

void uCuboidShadowRegion::adjustCenter() {
    MtVector3 scale((mLeftFace + mRightFace) * 0.5f, (mTopFace + mBottomFace) * 0.5f, (mFrontFace + mBackFace) * 0.5f);
    const MtMatrix& rot = MtMatrix(mQuat);
    f32 shift[3] = { (mRightFace - mLeftFace) * 0.5f, (mTopFace - mBottomFace) * 0.5f, (mBackFace - mFrontFace) * 0.5f };
    for (int i = 0; i < 3; ++i) {
        mCenter = mCenter + MtVector3(rot.m[i] * shift[i]);
    }
    mTopFace = mBottomFace = scale.y;
    mFrontFace = mBackFace = scale.z;
    mRightFace = mLeftFace = scale.x;
}

MtUI* uCuboidShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uCuboidShadowRegion::moveAfter() {
    DDON_STUB("uCuboidShadowRegion::moveAfter")
    /* stub */
}

f32 uCuboidShadowRegion::calcIntensity(const MtSphere& sphere) const {
    MtVector3 pos = MtVector3(sphere.pos).transform(this->mIWmat);
    pos.x = fabsf(pos.x);
    pos.y = fabsf(pos.y);
    pos.z = fabsf(pos.z);
    pos = pos.minimize(MtVector3::One);
    MtVector3 atn_v = pos - this->mDecayStart;
    atn_v = MtVector3::One - atn_v.maximize(MtVector3::Zero) * this->mInvDecay;
    return this->mIntensity * atn_v.x * atn_v.y * atn_v.z;
}

const MtDTI& uShadowRegion::getDTI() const {
    return uShadowRegion::DTI;
}

bool uShadowRegion::getBoundary(MtSphere* pdst) {
    pdst->pos.x = mBoundingSphere.pos.x;
    pdst->pos.y = mBoundingSphere.pos.y;
    pdst->pos.z = mBoundingSphere.pos.z;
    pdst->r = mBoundingSphere.r;
    return true;
}

void uShadowRegion::getDrawUnitState(u32& type, u32& priority) const {
    type = 2;
    priority = 0;
}

f32 uShadowRegion::calcIntensity(const MtSphere& sphere) const {
    return 0.0f;
}

const MtDTI& uPointShadowRegion::getDTI() const {
    return uPointShadowRegion::DTI;
}

const MtDTI& uSpotShadowRegion::getDTI() const {
    return uSpotShadowRegion::DTI;
}

const MtDTI& uCapsuleShadowRegion::getDTI() const {
    return uCapsuleShadowRegion::DTI;
}

const MtDTI& uCuboidShadowRegion::getDTI() const {
    return uCuboidShadowRegion::DTI;
}

inline uShadowRegion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShadowRegion::MyDTI uShadowRegion::DTI("uShadowRegion", &::cUnit::DTI, 144ul, 0u, 1u);

inline uPointShadowRegion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPointShadowRegion::MyDTI uPointShadowRegion::DTI("uPointShadowRegion", &::uShadowRegion::DTI, 192ul, 0u, 0u);

inline uSpotShadowRegion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSpotShadowRegion::MyDTI uSpotShadowRegion::DTI("uSpotShadowRegion", &::uShadowRegion::DTI, 272ul, 0u, 0u);

inline uCapsuleShadowRegion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCapsuleShadowRegion::MyDTI uCapsuleShadowRegion::DTI("uCapsuleShadowRegion", &::uShadowRegion::DTI, 224ul, 0u, 0u);

inline uCuboidShadowRegion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCuboidShadowRegion::MyDTI uCuboidShadowRegion::DTI("uCuboidShadowRegion", &::uShadowRegion::DTI, 432ul, 0u, 0u);

inline void* uCapsuleShadowRegion::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCapsuleShadowRegion::DTI.::MtDTI::getID());
}

inline uCapsuleShadowRegion::uCapsuleShadowRegion() {
    mPosA = MtVector3::Zero;
    mWPosB = MtVector3::Zero;
    mPosB = MtVector3::Zero;
    mWPosB = MtVector3::Zero;
    mStart = 100.0f;
    mEnd = 3000.0f;
}

inline void* uCuboidShadowRegion::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCuboidShadowRegion::DTI)->memAlloc(sz, align, ::uCuboidShadowRegion::DTI.getID());
}

inline uCuboidShadowRegion::uCuboidShadowRegion() {
    // unproven
    mWmat = MtMatrix::Identity;
    mWmat.setScale(MtVector3(500.0f, 500.0f, 500.0f));
    mGlobalMat = mWmat;
    mIWmat = MtMatrix::Identity;
    mDecayStart = MtVector3(0.8f, 0.8f, 0.8f);
    mCenter = MtVector3::Zero;
    mQuat = MtQuaternion::Identity;
    mTopFace = mBottomFace = mFrontFace = mBackFace = mLeftFace = mRightFace = 500.0f;
}

inline void* uPointShadowRegion::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uPointShadowRegion::DTI.::MtDTI::getID());
}

inline uPointShadowRegion::uPointShadowRegion() {
    mPos = MtVector3::Zero;
    mWPos = MtVector3::Zero;
    mStart = 100.0f;
    mEnd = 3000.0f;
}

inline uShadowRegion::uShadowRegion() {
    // unproven
    sScene::getInstance()->attach(this);
    mIntensity = 1.0f;
    mAttr = 0;
    mGroup = 0;
    mpParent = nullptr;
    mParentNo = -1;
}

inline void* uSpotShadowRegion::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uSpotShadowRegion::DTI.::MtDTI::getID());
}

inline uSpotShadowRegion::uSpotShadowRegion() {
    mPos = MtVector3::Zero;
    mDir = MtVector3::AxisZ;
    mStart = 100.0f;
    mEnd = 3000.0f;
    mCone = 30.0f;
    mSpread = 10.0f;
    mWPos = MtVector3::Zero;
    mWDir = MtVector3::AxisZ;
    mTargetPos = MtVector3::AxisZ;
    mTargetMode = false;
    mpTarget = nullptr;
    mTargetNo = -1;
}

