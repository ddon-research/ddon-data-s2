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

void uCapsuleShadowRegion::usage() {
}

const MtDTI& uCapsuleShadowRegion::getDTI() const {
    return uCapsuleShadowRegion::DTI;
}

__attribute__((weak)) void uCapsuleShadowRegion::moveAfter() {
    DDON_STUB("uCapsuleShadowRegion::moveAfter")
    /* stub */
}

void uCapsuleShadowRegion::createProperty(MtPropertyList& s) {
    this->uShadowRegion::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPosA", &mPosA, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosB", &mPosB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
}

MtUI* uCapsuleShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) f32 uCapsuleShadowRegion::calcIntensity(const MtSphere& sphere) const {
    DDON_STUB("uCapsuleShadowRegion::calcIntensity")
    return {};
}

__attribute__((weak)) MtObject* uCapsuleShadowRegion::MyDTI::newInstance() const {
    DDON_STUB("uCapsuleShadowRegion::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uCuboidShadowRegion::getDTI() const {
    return uCuboidShadowRegion::DTI;
}

__attribute__((weak)) void uCuboidShadowRegion::moveAfter() {
    DDON_STUB("uCuboidShadowRegion::moveAfter")
    /* stub */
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
    s << MtProperty(static_cast<MtObject*>(this), "Adjust center", static_cast<MT_MFUNC>(&::uCuboidShadowRegion::adjustCenter), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mDecayStart", &mDecayStart, 0u, 0u);
}

MtUI* uCuboidShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) f32 uCuboidShadowRegion::calcIntensity(const MtSphere& sphere) const {
    DDON_STUB("uCuboidShadowRegion::calcIntensity")
    return {};
}

__attribute__((weak)) void uCuboidShadowRegion::adjustCenter() {
    DDON_STUB("uCuboidShadowRegion::adjustCenter")
    /* stub */
}

__attribute__((weak)) MtVector3 uCuboidShadowRegion::getAngle() const {
    DDON_STUB("uCuboidShadowRegion::getAngle")
    __builtin_unreachable();
}

void uCuboidShadowRegion::setAngle(const MtVector3& ang) {
    MtMatrix mat;
    mat.setRotateZXY(ang);
    mQuat.setRotationMatrix(mat);
    if (mQuat.w < 0.0f) {
        mQuat *= -1.0f;
    }
}

MtObject* uCuboidShadowRegion::MyDTI::newInstance() const {
    return new (16u) uCuboidShadowRegion;
}

void uPointShadowRegion::usage() {
}

const MtDTI& uPointShadowRegion::getDTI() const {
    return uPointShadowRegion::DTI;
}

__attribute__((weak)) void uPointShadowRegion::moveAfter() {
    DDON_STUB("uPointShadowRegion::moveAfter")
    /* stub */
}

void uPointShadowRegion::createProperty(MtPropertyList& s) {
    this->uShadowRegion::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
}

MtUI* uPointShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) f32 uPointShadowRegion::calcIntensity(const MtSphere& sphere) const {
    DDON_STUB("uPointShadowRegion::calcIntensity")
    return {};
}

__attribute__((weak)) MtObject* uPointShadowRegion::MyDTI::newInstance() const {
    DDON_STUB("uPointShadowRegion::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uShadowRegion::getDTI() const {
    return uShadowRegion::DTI;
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

f32 uShadowRegion::calcIntensity(const MtSphere& sphere) const {
    return 0.0f;
}

static auto ddon_emit_0x01b64590 __attribute__((used)) = &uShadowRegion::getShadowGroup;

static auto ddon_emit_0x01b645a0 __attribute__((used)) = &uShadowRegion::setShadowGroup;

static auto ddon_emit_0x01b645b0 __attribute__((used)) = &uShadowRegion::getAttr;

static auto ddon_emit_0x01b645c0 __attribute__((used)) = &uShadowRegion::setAttr;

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

MtObject* uShadowRegion::MyDTI::newInstance() const {
    return nullptr;
}

uCapsuleShadowRegion::~uCapsuleShadowRegion() {
}

uCuboidShadowRegion::~uCuboidShadowRegion() {
}

uPointShadowRegion::~uPointShadowRegion() {
}

void uSpotShadowRegion::usage() {
}

const MtDTI& uSpotShadowRegion::getDTI() const {
    return uSpotShadowRegion::DTI;
}

uSpotShadowRegion::~uSpotShadowRegion() {
}

__attribute__((weak)) void uSpotShadowRegion::moveAfter() {
    DDON_STUB("uSpotShadowRegion::moveAfter")
    /* stub */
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

MtUI* uSpotShadowRegion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

f32 uSpotShadowRegion::calcIntensity(const MtSphere& sphere) const {
    // Approximate from the ELF
    const f32 t0 = sphere.pos.x;
    const f32 t1 = sphere.pos.y;
    const f32 t2 = sphere.pos.z;
    const f32 t3 = mWPos.x;
    const f32 t4 = mWPos.y;
    const f32 t5 = mWPos.z;
    float t6 = 1.1920929e-7f;
    if (t6 > __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))) {
        const f32 t8 = sphere.r;
        const f32 t9 = mEnd;
        if ((__builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))) - t8) > t9) {
            return 0.0f;
        } else {
            const f32 t10 = mWDir.x;
            const f32 t11 = mWDir.y;
            const f32 t12 = mWDir.z;
            const f32 t13 = mCone;
            const f32 t14 = mSpread;
            float t15 = 180.0f;
            float t16 = 3.1415927f;
            float t17 = 0.5f;
            f32 astart = _FSin(t17 * (t16 * ((t13 - t14) / t15)), 1u, 0);
            float t18 = 180.0f;
            float t19 = 3.1415927f;
            float t20 = 0.5f;
            f32 aend = _FSin(t20 * (t19 * (t13 / t18)), 1u, 0);
            if (aend > (((t10 * (t0 - t3)) + (t11 * (t1 - t4))) + (t12 * (t2 - t5)))) {
                return 0.0f;
            } else {
                if (mStart > (__builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))) - t8)) {
                    f32 atn = 1.0f;
                    if (astart > (((t10 * (t0 - t3)) + (t11 * (t1 - t4))) + (t12 * (t2 - t5)))) {
                        return mIntensity * (atn * (1.0f - (((((t10 * (t0 - t3)) + (t11 * (t1 - t4))) + (t12 * (t2 - t5))) - astart) / (aend - astart))));
                    } else {
                        return atn * mIntensity;
                    }
                } else {
                    if (astart > (((t10 * (t0 - t3)) + (t11 * (t1 - t4))) + (t12 * (t2 - t5)))) {
                        return mIntensity * ((1.0f - (((__builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))) - t8) - mStart) / (mEnd - mStart))) * (1.0f - (((((t10 * (t0 - t3)) + (t11 * (t1 - t4))) + (t12 * (t2 - t5))) - astart) / (aend - astart))));
                    } else {
                        return mIntensity * (1.0f - (((__builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))) - t8) - mStart) / (mEnd - mStart)));
                    }
                }
            }
        }
    } else {
        float t7 = 1.0f;
        const f32 t8 = sphere.r;
        const f32 t9 = mEnd;
        if ((__builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))) - t8) > t9) {
            return 0.0f;
        } else {
            const f32 t10 = mWDir.x;
            const f32 t11 = mWDir.y;
            const f32 t12 = mWDir.z;
            const f32 t13 = mCone;
            const f32 t14 = mSpread;
            float t15 = 180.0f;
            float t16 = 3.1415927f;
            float t17 = 0.5f;
            f32 astart = _FSin(t17 * (t16 * ((t13 - t14) / t15)), 1u, 0);
            float t18 = 180.0f;
            float t19 = 3.1415927f;
            float t20 = 0.5f;
            f32 aend = _FSin(t20 * (t19 * (t13 / t18)), 1u, 0);
            if (aend > (((t10 * ((t0 - t3) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))))) + (t11 * ((t1 - t4) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))))))) + (t12 * ((t2 - t5) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))))))) {
                return 0.0f;
            } else {
                if (mStart > (__builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))) - t8)) {
                    f32 atn = 1.0f;
                    if (astart > (((t10 * ((t0 - t3) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))))) + (t11 * ((t1 - t4) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))))))) + (t12 * ((t2 - t5) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))))))) {
                        return mIntensity * (atn * (1.0f - (((((t10 * ((t0 - t3) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))))) + (t11 * ((t1 - t4) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))))))) + (t12 * ((t2 - t5) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))))))) - astart) / (aend - astart))));
                    } else {
                        return atn * mIntensity;
                    }
                } else {
                    if (astart > (((t10 * ((t0 - t3) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))))) + (t11 * ((t1 - t4) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))))))) + (t12 * ((t2 - t5) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))))))) {
                        return mIntensity * ((1.0f - (((__builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))) - t8) - mStart) / (mEnd - mStart))) * (1.0f - (((((t10 * ((t0 - t3) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5)))))) + (t11 * ((t1 - t4) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))))))) + (t12 * ((t2 - t5) * (t7 / __builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))))))) - astart) / (aend - astart))));
                    } else {
                        return mIntensity * (1.0f - (((__builtin_sqrtf((((t0 - t3) * (t0 - t3)) + ((t1 - t4) * (t1 - t4))) + ((t2 - t5) * (t2 - t5))) - t8) - mStart) / (mEnd - mStart)));
                    }
                }
            }
        }
    }
}

__attribute__((weak)) MtObject* uSpotShadowRegion::MyDTI::newInstance() const {
    DDON_STUB("uSpotShadowRegion::MyDTI::newInstance")
    return nullptr;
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

inline uShadowRegion::uShadowRegion() {
    // unproven
    sScene::getInstance()->attach(this);
    mIntensity = 1.0f;
    mAttr = 0;
    mGroup = 0;
    mpParent = nullptr;
    mParentNo = -1;
}

