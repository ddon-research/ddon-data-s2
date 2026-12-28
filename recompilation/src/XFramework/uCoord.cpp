// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "uCoord.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCoord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCoord::MyDTI uCoord::DTI("uCoord", &::cUnit::DTI, 272ul, 0u, 1u);

MtObject* uCoord::MyDTI::newInstance() const {
    return nullptr;
}

uCoord::uCoord() {
    mPos = MtVector3::Zero;
    mQuat = MtQuaternion::Identity;
    mScale = MtVector3(1.0f, 1.0f, 1.0f);
    mpParent = nullptr;
    mParentNo = -1;
    mOrder = ORDER_ZXY;
    mParentFlags = PARENT_ANGLE | PARENT_SCALE;
}

uCoord::~uCoord() {
}

MtUI* uCoord::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uCoord::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mAngle", reinterpret_cast<MT_MFUNC>(&::uCoord::getAngle), reinterpret_cast<MT_MFUNC>(&::uCoord::setAngleZXY), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mParentFlags", reinterpret_cast<MT_MFUNC>(&::uCoord::getParentFlags), reinterpret_cast<MT_MFUNC>(&::uCoord::setParentFlags), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mOrder", reinterpret_cast<MT_MFUNC>(&::uCoord::getOrder), reinterpret_cast<MT_MFUNC>(&::uCoord::setOrder), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
}

MtVector3 uCoord::getAngle() const {
    MtMatrix mat;
    mat.setRotateQuaternion(mQuat);
    switch (mOrder) {
        case 0:
            return mat.eulerAngleXYZ();
        case 1:
            return mat.eulerAngleXZY();
        case 2:
            return mat.eulerAngleYXZ();
        case 3:
            return mat.eulerAngleYZX();
        case 4:
            return mat.eulerAngleZXY();
        case 5:
            return mat.eulerAngleZYX();
    }
    return MtVector3::Zero;
}

static auto ddon_emit_0x01b5e600 __attribute__((used)) = &uCoord::getParentFlags;

static auto ddon_emit_0x01b5e610 __attribute__((used)) = &uCoord::setParentFlags;

static auto ddon_emit_0x01b5e620 __attribute__((used)) = &uCoord::getOrder;

static auto ddon_emit_0x01b5e630 __attribute__((used)) = &uCoord::setOrder;

void uCoord::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWmat.m[3] += MtVector4(offset, 0.0f);
    if (mpParent == nullptr) {
        mPos += offset;
    }
}

void uCoord::setAngle(const MtVector3& agl) {
    MtMatrix mat;
    switch (mOrder) {
    case ORDER_XYZ: mat.setRotateXYZ(agl); break;
    case ORDER_XZY: mat.setRotateXZY(agl); break;
    case ORDER_YXZ: mat.setRotateYXZ(agl); break;
    case ORDER_YZX: mat.setRotateYZX(agl); break;
    case ORDER_ZXY: mat.setRotateZXY(agl); break;
    case ORDER_ZYX: mat.setRotateZYX(agl); break;
    default: mat = MtMatrix::Identity; break;
    }
    mQuat.setRotationMatrix(mat);
    if (mQuat.w < 0.0f) {
        mQuat = -mQuat;
    }
}

void uCoord::setAngle(f32 a) {
    MtVector3 agl = getAngle();
    agl.y = a;
    setAngle(agl);
}

bool uCoord::getBoundary(MtSphere* pdst) {
    return false;
}

void uCoord::updateLocalMatrix() {
    mLmat.setRotateQuaternion(mQuat);
    mLmat.setPos(mPos);
}

void uCoord::updateWorldMatrix() {
    if (mpParent != nullptr && (mpParent->getBeFlag() == cUnit::BEFLAG_PRE_MOVE || mpParent->getBeFlag() == cUnit::BEFLAG_MOVE)) {
        if (mParentNo < 0) {
            mWmat = mLmat * mpParent->mWmat;
        } else {
            mWmat = mLmat * mpParent->getWorldMatrix(mParentNo);
        }
        switch (mParentFlags) {
        case 0:
            mWmat.m[0] = MtVector4::AxisX;
            mWmat.m[1] = MtVector4::AxisY;
            mWmat.m[2] = MtVector4::AxisZ;
            break;
        case 1:
            mWmat.m[0] = mWmat.m[0].normalize();
            mWmat.m[1] = mWmat.m[1].normalize();
            mWmat.m[2] = mWmat.m[2].normalize();
            break;
        case 2: {
            f32 sx = mWmat.m[0].length();
            f32 sy = mWmat.m[1].length();
            f32 sz = mWmat.m[2].length();
            mWmat.m[0] = MtVector4(sx, 0.0f, 0.0f, 0.0f);
            mWmat.m[1] = MtVector4(0.0f, sy, 0.0f, 0.0f);
            mWmat.m[2] = MtVector4(0.0f, 0.0f, sz, 0.0f);
            break;
        }
        }
    } else {
        mpParent = nullptr;
        mWmat = mLmat;
    }
    mWmat.m[0] *= mScale.x;
    mWmat.m[1] *= mScale.y;
    mWmat.m[2] *= mScale.z;
}

const MtDTI& uCoord::getDTI() const {
    return uCoord::DTI;
}

void uCoord::setParent(uCoord* pparent, s32 parent_no) {
    mpParent = pparent;
    mParentNo = parent_no;
}

static auto ddon_emit_0x01b659d0 __attribute__((used)) = &uCoord::getParent;

