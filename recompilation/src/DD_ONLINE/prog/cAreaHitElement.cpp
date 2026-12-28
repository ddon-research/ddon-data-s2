// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <ymath.h>
#include "cAreaHitElement.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cAreaHit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* AHShapeBox::MyDTI::newInstance() const {
    return new (16u) AHShapeBox;
}

MtObject* AHShapeBoxRotate::MyDTI::newInstance() const {
    return new (16u) AHShapeBoxRotate;
}

MtObject* AHShapeCylinder::MyDTI::newInstance() const {
    return new (16u) AHShapeCylinder;
}

MtObject* AHShapeSphere::MyDTI::newInstance() const {
    return new (16u) AHShapeSphere;
}

MtObject* AHShapeCone::MyDTI::newInstance() const {
    return new (16u) AHShapeCone;
}

MtObject* AHShapePolygon::MyDTI::newInstance() const {
    return new (16u) AHShapePolygon;
}

MtObject* AHShapePolygon::PosUnit::MyDTI::newInstance() const {
    void* t1 = MtMemoryAllocator::getAllocator(AHShapePolygon::PosUnit::DTI)->memAlloc(sizeof(AHShapePolygon::PosUnit), 16u, AHShapePolygon::PosUnit::DTI.getID());
    // workaround
    AHShapePolygon::PosUnit* t2 = new (t1) AHShapePolygon::PosUnit(*static_cast<AHShapePolygon::PosUnit*>(t1));
    t2->mpOwner = nullptr;
    t2->mPos = MtVector3::Zero;
    t2->mChildPosIndex[0] = 0;
    t2->mChildPosIndex[1] = 0;
    return t2;
}

MtObject* AHShapeTriangle::MyDTI::newInstance() const {
    return new (16u) AHShapeTriangle;
}

void AHShapeBox::createProperty(MtPropertyList& s) {
    this->AreaHitShape::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Box.mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Box.mPosY", &mPosY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Box.mSetPos0", &mPos[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Box.mSetPos1", &mPos[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Box.mSetPos2", &mPos[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Box.mSetPos3", &mPos[3], 0u, 0u);
}

MtUI* AHShapeBox::createUI(MtProperty& prop) {
    return this->AreaHitShape::createUI(prop);
}

AreaHitShape& AHShapeBox::operator=(const AreaHitShape& shape) {
    if (shape.getShapeType() == AREAHIT_SHAPE_TYPE_BOX) {
        const AHShapeBox& box = static_cast<const AHShapeBox&>(shape);
        mAngleFlag = box.mAngleFlag;
        mCheckAngle = box.mCheckAngle;
        mCheckRange = box.mCheckRange;
        mHeight = box.mHeight;
        mName = box.mName;
        mPos[0] = box.mPos[0];
        mPos[1] = box.mPos[1];
        mPos[2] = box.mPos[2];
        mPos[3] = box.mPos[3];
        mPosY = box.mPosY;
    }
    return *this;
}

bool AHShapeBox::hitCheck(const MtVector3& pos) const {
    if (((((pos.x - mCircleCenter.x) * (pos.x - mCircleCenter.x)) + ((pos.y - mCircleCenter.y) * (pos.y - mCircleCenter.y))) + ((pos.z - mCircleCenter.z) * (pos.z - mCircleCenter.z))) > mCircleRadSq) {
        return false;
    } else {
        if (mPosY > pos.y) {
            return false;
        } else {
            if (pos.y > (mPosY + mHeight)) {
                return false;
            } else {
                if (((pos.z - mPos[0].z) * (mPos[1].x - mPos[0].x)) > ((pos.x - mPos[0].x) * (mPos[1].z - mPos[0].z))) {
                    return false;
                } else {
                    if (((pos.x - mPos[0].x) * (mPos[3].z - mPos[0].z)) > ((pos.z - mPos[0].z) * (mPos[3].x - mPos[0].x))) {
                        return false;
                    } else {
                        if (((pos.x - mPos[2].x) * (mPos[1].z - mPos[2].z)) > ((pos.z - mPos[2].z) * (mPos[1].x - mPos[2].x))) {
                            return false;
                        } else {
                            if (((pos.z - mPos[2].z) * (mPos[3].x - mPos[2].x)) > ((pos.x - mPos[2].x) * (mPos[3].z - mPos[2].z))) {
                                return false;
                            } else {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
}

bool AHShapeBox::calcIntersectionLine(cAreaHit* pArea, const MtVector3& pos0, const MtVector3& pos1, MtVector3& pos_out) const {
    MtVector3 pos[4];
    for (s32 i = 0; i < 4; ++i) {
        pos[i] = mPos[i];
    }
    if (calcIntersectionLine2Line2D(pos0, pos1, pos[0], pos[1], pos_out)) {
        return true;
    }
    if (calcIntersectionLine2Line2D(pos0, pos1, pos[1], pos[2], pos_out)) {
        return true;
    }
    if (calcIntersectionLine2Line2D(pos0, pos1, pos[2], pos[3], pos_out)) {
        return true;
    }
    if (calcIntersectionLine2Line2D(pos0, pos1, pos[3], pos[0], pos_out)) {
        return true;
    }
    return false;
}

void AHShapeBox::setCenter(const MtVector3& pos) {
    MtVector3 frame56(getCenter());
    f32 t0 = frame56.x;
    f32 t1 = frame56.y;
    f32 t2 = frame56.z;
    const f32 t3 = pos.x;
    const f32 t4 = pos.y;
    const f32 t5 = pos.z;
    f32 t6 = mPos[0].x;
    mPos[0].x = t6 - (t0 - t3);
    f32 t7 = mPos[0].z;
    mPos[0].z = t7 - (t2 - t5);
    f32 t8 = mPos[1].x;
    mPos[1].x = t8 - (t0 - t3);
    f32 t9 = mPos[1].z;
    mPos[1].z = t9 - (t2 - t5);
    f32 t10 = mPos[2].x;
    mPos[2].x = t10 - (t0 - t3);
    f32 t11 = mPos[2].z;
    mPos[2].z = t11 - (t2 - t5);
    f32 t12 = mPos[3].x;
    mPos[3].x = t12 - (t0 - t3);
    f32 t13 = mPos[3].z;
    mPos[3].z = t13 - (t2 - t5);
    f32 t14 = mPosY;
    mPosY = t14 - (t1 - t4);
    mPos[0].y = mPosY;
    mPos[1].y = mPos[0].y;
    mPos[2].y = mPos[1].y;
    mPos[3].y = mPos[2].y;
    makeCircle();
}

MtVector3 AHShapeBox::getCenter() const {
    MtVector3 buf;
    const f32 t0 = MtVector3::Zero.x;
    const f32 t1 = MtVector3::Zero.z;
    buf.pad_ = 0.0f;
    const f32 t2 = mPos[0].z;
    const f32 t3 = mPos[1].z;
    const f32 t4 = mPos[2].z;
    const f32 t5 = mPos[3].z;
    buf.x = 0.25f * (mPos[3].x + (mPos[2].x + (mPos[1].x + (t0 + mPos[0].x))));
    buf.y = mPosY;
    buf.z = 0.25f * (t5 + (t4 + (t3 + (t1 + t2))));
    return buf;
}

void AHShapeBox::makeCircle() {
    MtVector3 frame56(getCenter());
    f32 t0 = frame56.x;
    mCircleCenter.x = t0;
    f32 t1 = frame56.y;
    f32 t2 = frame56.z;
    mCircleCenter.z = t2;
    mCircleCenter.pad_ = 0.0f;
    f32 t3 = mHeight;
    float t4 = 0.5f;
    mCircleCenter.y = t1 + (t3 * t4);
    mCircleRadSq = 0.0f;
    f32 t5 = mPos[0].x;
    f32 t6 = mPos[0].y;
    f32 t7 = mPos[0].z;
    if (((((t5 - t0) * (t5 - t0)) + ((t6 - (t1 + (t3 * t4))) * (t6 - (t1 + (t3 * t4))))) + ((t7 - t2) * (t7 - t2))) > 0.0f) {
        mCircleRadSq = (((t5 - t0) * (t5 - t0)) + ((t6 - (t1 + (t3 * t4))) * (t6 - (t1 + (t3 * t4))))) + ((t7 - t2) * (t7 - t2));
        f32 t8 = mPos[1].x;
        f32 t9 = mPos[1].y;
        f32 t10 = mPos[1].z;
        if (((((t8 - t0) * (t8 - t0)) + ((t9 - (t1 + (t3 * t4))) * (t9 - (t1 + (t3 * t4))))) + ((t10 - t2) * (t10 - t2))) > mCircleRadSq) {
            mCircleRadSq = (((t8 - t0) * (t8 - t0)) + ((t9 - (t1 + (t3 * t4))) * (t9 - (t1 + (t3 * t4))))) + ((t10 - t2) * (t10 - t2));
            f32 t11 = mPos[2].x;
            f32 t12 = mPos[2].y;
            f32 t13 = mPos[2].z;
            if (((((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2))) > mCircleRadSq) {
                mCircleRadSq = (((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2));
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            } else {
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            }
        } else {
            f32 t11 = mPos[2].x;
            f32 t12 = mPos[2].y;
            f32 t13 = mPos[2].z;
            if (((((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2))) > mCircleRadSq) {
                mCircleRadSq = (((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2));
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            } else {
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            }
        }
    } else {
        f32 t8 = mPos[1].x;
        f32 t9 = mPos[1].y;
        f32 t10 = mPos[1].z;
        if (((((t8 - t0) * (t8 - t0)) + ((t9 - (t1 + (t3 * t4))) * (t9 - (t1 + (t3 * t4))))) + ((t10 - t2) * (t10 - t2))) > 0.0f) {
            mCircleRadSq = (((t8 - t0) * (t8 - t0)) + ((t9 - (t1 + (t3 * t4))) * (t9 - (t1 + (t3 * t4))))) + ((t10 - t2) * (t10 - t2));
            f32 t11 = mPos[2].x;
            f32 t12 = mPos[2].y;
            f32 t13 = mPos[2].z;
            if (((((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2))) > mCircleRadSq) {
                mCircleRadSq = (((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2));
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            } else {
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            }
        } else {
            f32 t11 = mPos[2].x;
            f32 t12 = mPos[2].y;
            f32 t13 = mPos[2].z;
            if (((((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2))) > 0.0f) {
                mCircleRadSq = (((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2));
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            } else {
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > 0.0f) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            }
        }
    }
}

void AHShapeBoxRotate::createProperty(MtPropertyList& s) {
    this->AreaHitShape::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "BoxRotate.mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "BoxRotate.mAngle", reinterpret_cast<MT_MFUNC>(&::AHShapeBoxRotate::getAngle), reinterpret_cast<MT_MFUNC>(&::AHShapeBoxRotate::setAngle), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "BoxRotate.mCtr", &mCtr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "BoxRotate.mSetPos0", &mPos[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "BoxRotate.mSetPos1", &mPos[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "BoxRotate.mSetPos2", &mPos[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "BoxRotate.mSetPos3", &mPos[3], 0u, 0u);
}

MtUI* AHShapeBoxRotate::createUI(MtProperty& prop) {
    return this->AreaHitShape::createUI(prop);
}

AreaHitShape& AHShapeBoxRotate::operator=(const AreaHitShape& shape) {
    if (shape.getShapeType() == AREAHIT_SHAPE_TYPE_DUMMY_05) {
        const AHShapeBoxRotate& box = static_cast<const AHShapeBoxRotate&>(shape);
        mAngleFlag = box.mAngleFlag;
        mCheckAngle = box.mCheckAngle;
        mCheckRange = box.mCheckRange;
        mHeight = box.mHeight;
        mName = box.mName;
        mPos[0] = box.mPos[0];
        mPos[1] = box.mPos[1];
        mPos[2] = box.mPos[2];
        mPos[3] = box.mPos[3];
        mCtr = box.mCtr;
        mAngle = box.mAngle;
    }
    return *this;
}

void AHShapeBoxRotate::setCenter(const MtVector3& pos) {
    mCtr = pos;
    makeCircle();
}

MtVector3 AHShapeBoxRotate::getCenter() const {
    return mCtr;
}

void AHShapeBoxRotate::setAngle(const MtVector3& ang) {
    MtVector3 angle = ang;
    for (u32 i = 0; i < 3; i++) {
        while ((&angle.x)[i] > 3.14159274f) {
            if ((&angle.x)[i] == (&angle.x)[i] - 6.28318548f) {
                break;
            }
            (&angle.x)[i] -= 6.28318548f;
        }
        while ((&angle.x)[i] < -3.14159274f) {
            if ((&angle.x)[i] == (&angle.x)[i] + 6.28318548f) {
                break;
            }
            (&angle.x)[i] += 6.28318548f;
        }
    }
    mAngle = angle;
}

void AHShapeBoxRotate::makeCircle() {
    MtVector3 frame56(getCenter());
    f32 t0 = frame56.x;
    mCircleCenter.x = t0;
    f32 t1 = frame56.y;
    f32 t2 = frame56.z;
    mCircleCenter.z = t2;
    mCircleCenter.pad_ = 0.0f;
    f32 t3 = mHeight;
    float t4 = 0.5f;
    mCircleCenter.y = t1 + (t3 * t4);
    mCircleRadSq = 0.0f;
    f32 t5 = mPos[0].x;
    f32 t6 = mPos[0].y;
    f32 t7 = mPos[0].z;
    if (((((t5 - t0) * (t5 - t0)) + ((t6 - (t1 + (t3 * t4))) * (t6 - (t1 + (t3 * t4))))) + ((t7 - t2) * (t7 - t2))) > 0.0f) {
        mCircleRadSq = (((t5 - t0) * (t5 - t0)) + ((t6 - (t1 + (t3 * t4))) * (t6 - (t1 + (t3 * t4))))) + ((t7 - t2) * (t7 - t2));
        f32 t8 = mPos[1].x;
        f32 t9 = mPos[1].y;
        f32 t10 = mPos[1].z;
        if (((((t8 - t0) * (t8 - t0)) + ((t9 - (t1 + (t3 * t4))) * (t9 - (t1 + (t3 * t4))))) + ((t10 - t2) * (t10 - t2))) > mCircleRadSq) {
            mCircleRadSq = (((t8 - t0) * (t8 - t0)) + ((t9 - (t1 + (t3 * t4))) * (t9 - (t1 + (t3 * t4))))) + ((t10 - t2) * (t10 - t2));
            f32 t11 = mPos[2].x;
            f32 t12 = mPos[2].y;
            f32 t13 = mPos[2].z;
            if (((((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2))) > mCircleRadSq) {
                mCircleRadSq = (((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2));
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            } else {
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            }
        } else {
            f32 t11 = mPos[2].x;
            f32 t12 = mPos[2].y;
            f32 t13 = mPos[2].z;
            if (((((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2))) > mCircleRadSq) {
                mCircleRadSq = (((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2));
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            } else {
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            }
        }
    } else {
        f32 t8 = mPos[1].x;
        f32 t9 = mPos[1].y;
        f32 t10 = mPos[1].z;
        if (((((t8 - t0) * (t8 - t0)) + ((t9 - (t1 + (t3 * t4))) * (t9 - (t1 + (t3 * t4))))) + ((t10 - t2) * (t10 - t2))) > 0.0f) {
            mCircleRadSq = (((t8 - t0) * (t8 - t0)) + ((t9 - (t1 + (t3 * t4))) * (t9 - (t1 + (t3 * t4))))) + ((t10 - t2) * (t10 - t2));
            f32 t11 = mPos[2].x;
            f32 t12 = mPos[2].y;
            f32 t13 = mPos[2].z;
            if (((((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2))) > mCircleRadSq) {
                mCircleRadSq = (((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2));
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            } else {
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            }
        } else {
            f32 t11 = mPos[2].x;
            f32 t12 = mPos[2].y;
            f32 t13 = mPos[2].z;
            if (((((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2))) > 0.0f) {
                mCircleRadSq = (((t11 - t0) * (t11 - t0)) + ((t12 - (t1 + (t3 * t4))) * (t12 - (t1 + (t3 * t4))))) + ((t13 - t2) * (t13 - t2));
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > mCircleRadSq) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            } else {
                f32 t14 = mPos[3].x;
                f32 t15 = mPos[3].y;
                f32 t16 = mPos[3].z;
                if (((((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2))) > 0.0f) {
                    mCircleRadSq = (((t14 - t0) * (t14 - t0)) + ((t15 - (t1 + (t3 * t4))) * (t15 - (t1 + (t3 * t4))))) + ((t16 - t2) * (t16 - t2));
                }
            }
        }
    }
}

bool AHShapeBoxRotate::hitCheck(const MtVector3& _pos) const {
    MtVector3 tpos;
    tpos = _pos - mCircleCenter;
    if (tpos.lengthSq() > mCircleRadSq) {
        return false;
    }
    MtVector3 pos = _pos;
    MtMatrix rot;
    rot.setRotateZXY(mAngle);
    rot = rot.inverse();
    pos -= mCtr;
    pos = pos.transformCoord(rot);
    if (pos.y < 0.0f) {
        return false;
    }
    if (pos.y > mHeight) {
        return false;
    }
    f32 a, b, c, d, e, f, x, y;
    e = mPos[0].x;
    f = mPos[0].z;
    x = pos.x - e;
    y = pos.z - f;
    a = mPos[1].x - e;
    b = mPos[1].z - f;
    c = mPos[3].x - e;
    d = mPos[3].z - f;
    if (y * a > x * b || y * c < x * d) {
        return false;
    }
    e = mPos[2].x - e;
    x -= e;
    f = mPos[2].z - f;
    y -= f;
    a -= e;
    b -= f;
    c -= e;
    d -= f;
    if (y * a < x * b || y * c > x * d) {
        return false;
    }
    return true;
}

void AHShapeCylinder::createProperty(MtPropertyList& s) {
    this->AreaHitShape::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Cylinder.mCenterPos", &mCenterPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Cylinder.mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Cylinder.mRadius", &mRadius, 0u, 0u);
}

MtUI* AHShapeCylinder::createUI(MtProperty& prop) {
    return this->AreaHitShape::createUI(prop);
}

AreaHitShape& AHShapeCylinder::operator=(const AreaHitShape& shape) {
    if (shape.getShapeType() == AREAHIT_SHAPE_TYPE_CYLINDER) {
        const AHShapeCylinder& cyl = static_cast<const AHShapeCylinder&>(shape);
        mAngleFlag = cyl.mAngleFlag;
        mCheckAngle = cyl.mCheckAngle;
        mCheckRange = cyl.mCheckRange;
        mCenterPos = cyl.mCenterPos;
        mHeight = cyl.mHeight;
        mName = cyl.mName;
        mRadius = cyl.mRadius;
    }
    return *this;
}

bool AHShapeCylinder::hitCheck(const MtVector3& pos) const {
    if (mCenterPos.y > pos.y) {
        return false;
    } else {
        if (pos.y > (mCenterPos.y + mHeight)) {
            return false;
        } else {
            return !(((0.0f + ((pos.x - mCenterPos.x) * (pos.x - mCenterPos.x))) + ((pos.z - mCenterPos.z) * (pos.z - mCenterPos.z))) > (mRadius * mRadius));
        }
    }
}

void AHShapeSphere::createProperty(MtPropertyList& s) {
    this->AreaHitShape::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Sphere.mCenterPos", &mCenterPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Sphere.mRadius", &mRadius, 0u, 0u);
}

MtUI* AHShapeSphere::createUI(MtProperty& prop) {
    return this->AreaHitShape::createUI(prop);
}

AreaHitShape& AHShapeSphere::operator=(const AreaHitShape& shape) {
    if (shape.getShapeType() == AREAHIT_SHAPE_TYPE_SPHERE) {
        const AHShapeSphere& sph = static_cast<const AHShapeSphere&>(shape);
        mAngleFlag = sph.mAngleFlag;
        mCheckAngle = sph.mCheckAngle;
        mCheckRange = sph.mCheckRange;
        mName = sph.mName;
        mCenterPos = sph.mCenterPos;
        mRadius = sph.mRadius;
    }
    return *this;
}

bool AHShapeSphere::hitCheck(const MtVector3& pos) const {
    return !(((((pos.x - mCenterPos.x) * (pos.x - mCenterPos.x)) + ((pos.y - mCenterPos.y) * (pos.y - mCenterPos.y))) + ((pos.z - mCenterPos.z) * (pos.z - mCenterPos.z))) > (mRadius * mRadius));
}

void AHShapeSphere::setCenter(const MtVector3& pos) {
    MtVector3 buf = getCenter();
    buf -= pos;
    this->mCenterPos -= buf;
}

MtVector3 AHShapeSphere::getCenter() const {
    return mCenterPos;
}

void AHShapeCone::createProperty(MtPropertyList& s) {
    this->AreaHitShape::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Cone.mCenterPos", &mCenterPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Cone.mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Cone.mTopRadius", &mTopRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Cone.mBottomRadius", &mBottomRadius, 0u, 0u);
}

MtUI* AHShapeCone::createUI(MtProperty& prop) {
    return this->AreaHitShape::createUI(prop);
}

AreaHitShape& AHShapeCone::operator=(const AreaHitShape& shape) {
    if (shape.getShapeType() == AREAHIT_SHAPE_TYPE_CONE) {
        const AHShapeCone& cone = static_cast<const AHShapeCone&>(shape);
        mAngleFlag = cone.mAngleFlag;
        mCheckAngle = cone.mCheckAngle;
        mCheckRange = cone.mCheckRange;
        mCenterPos = cone.mCenterPos;
        mHeight = cone.mHeight;
        mName = cone.mName;
        mTopRadius = cone.mTopRadius;
        mBottomRadius = cone.mBottomRadius;
    }
    return *this;
}

bool AHShapeCone::hitCheck(const MtVector3& pos) const {
    if (mCenterPos.y > pos.y) {
        return false;
    } else {
        if (pos.y > (mCenterPos.y + mHeight)) {
            return false;
        } else {
            if (((0.0f + ((pos.x - mCenterPos.x) * (pos.x - mCenterPos.x))) + ((pos.z - mCenterPos.z) * (pos.z - mCenterPos.z))) > ((!(mTopRadius > mBottomRadius) ? mBottomRadius : mTopRadius) * (!(mTopRadius > mBottomRadius) ? mBottomRadius : mTopRadius))) {
                return false;
            } else {
                if (mTopRadius != mBottomRadius) {
                    if (mHeight != 0.0f) {
                        if (((0.0f + ((pos.x - mCenterPos.x) * (pos.x - mCenterPos.x))) + ((pos.z - mCenterPos.z) * (pos.z - mCenterPos.z))) > (((mTopRadius * ((pos.y - mCenterPos.y) / mHeight)) + (mBottomRadius * (1.0f - ((pos.y - mCenterPos.y) / mHeight)))) * ((mTopRadius * ((pos.y - mCenterPos.y) / mHeight)) + (mBottomRadius * (1.0f - ((pos.y - mCenterPos.y) / mHeight)))))) {
                            return false;
                        }
                    }
                }
                return true;
            }
        }
    }
}

AHShapePolygon::AHShapePolygon() {
    mbCreate = false;
    mbDelete = false;
    mDelIndex = -1;
    mHeight = 99.0f;
    mPosY = 0.0f;
    mCircleCenter = MtVector3::Zero;
    mCircleRadSq = 0.0f;
    mPosList.setAutoDelete(true);
    mShapeList.setAutoDelete(true);
    PosUnit* pu0 = new (16u) PosUnit(MtVector3(0.0f, mPosY, 0.0f), 0, 0);
    PosUnit* pu1 = new (16u) PosUnit(MtVector3(0.0f, mPosY, 111.0f), 0, 0);
    PosUnit* pu2 = new (16u) PosUnit(MtVector3(111.0f, mPosY, 0.0f), 0, 1);
    mPosList.add(pu0);
    mPosList.add(pu1);
    mPosList.add(pu2);
    AHShapeTriangle* pTri = new (16u) AHShapeTriangle;
    pTri->setCorePos(pu2->getPosPtr(), 2);
    pTri->setSubPos(0, pu0->getPosPtr());
    pTri->setSubPos(1, pu1->getPosPtr());
    pTri->setHeight(mHeight);
    mShapeList.add(pTri);
}

AHShapePolygon::~AHShapePolygon() {
    if (mPosList.mLength != 0) {
        u32 v0_0 = mPosList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mPosList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mPosList.mpArray[i0_3];
                v1_0 = mPosList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPosList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPosList.mpArray));
    }
    mPosList.mpArray = nullptr;
    mPosList.mBufsiz = 0;
    mPosList.mLength = 0;
    if (mShapeList.mLength != 0) {
        u32 v3_0 = mShapeList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mShapeList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mShapeList.mpArray[i3_3];
                v4_0 = mShapeList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mShapeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mShapeList.mpArray));
    }
    mShapeList.mpArray = nullptr;
    mShapeList.mBufsiz = 0;
    mShapeList.mLength = 0;
}

void AHShapePolygon::createProperty(MtPropertyList& s) {
    this->AreaHitShape::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosList", static_cast<MtObject*>(&mPosList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShapeList", static_cast<MtObject*>(&mShapeList), 0u, 0u);
}

MtUI* AHShapePolygon::createUI(MtProperty& prop) {
    return this->AreaHitShape::createUI(prop);
}

__attribute__((weak)) AreaHitShape& AHShapePolygon::operator=(const AreaHitShape& shape) {
    DDON_STUB("AHShapePolygon::operator=")
    __builtin_unreachable();
}

MtVector3 AHShapePolygon::getCenter() const {
    if (mPosList.length() == 0) {
        return MtVector3::Zero;
    }
    MtVector3 buf = MtVector3::Zero;
    for (u32 i = 0; i < mPosList.length(); i++) {
        buf += getPos(i);
    }
    f32 len = 1.0f / mPosList.length();
    buf.x *= len;
    buf.z *= len;
    buf.y = mPosY;
    return buf;
}

void AHShapePolygon::setCenter(const MtVector3& pos) {
    MtVector3 buf;
    buf = getCenter();
    buf -= pos;
    mPosY -= buf.y;
    for (u32 i = 0; i < mPosList.length(); i++) {
        MtVector3 tmp = getPos(i);
        tmp -= buf;
        tmp.y = mPosY;
        setPos(i, tmp);
    }
    makeCircle();
}

bool AHShapePolygon::hitCheck(const MtVector3& tarPos) const {
    MtVector3 tpos = tarPos - mCircleCenter;
    if (tpos.lengthSq() > mCircleRadSq) {
        return false;
    }
    if (mPosY > tarPos.y) {
        return false;
    }
    if (tarPos.y > mPosY + mHeight) {
        return false;
    }
    for (u32 i = 0; i < mShapeList.length(); i++) {
        AHShapeTriangle* pTri = static_cast<AHShapeTriangle*>(mShapeList[i]);
        if (pTri != nullptr && pTri->hitCheck(tarPos)) {
            return true;
        }
    }
    return false;
}

void AHShapePolygon::makeCircle() {
    mCircleCenter = getCenter();
    mCircleCenter.y += mHeight * 0.5f;
    mCircleRadSq = 0.0f;
    MtVector3 rad;
    for (u32 i = 0; i < mPosList.length(); i++) {
        rad = getPos(i) - mCircleCenter;
        if (rad.lengthSq() > mCircleRadSq) {
            mCircleRadSq = rad.lengthSq();
        }
    }
}

void AHShapePolygon::PosUnit::createProperty(MtPropertyList& s) {
}

AHShapePolygon::PosUnit& AHShapePolygon::PosUnit::operator=(const AHShapePolygon::PosUnit& unit) {
    mPos = unit.mPos;
    mChildPosIndex[0] = unit.mChildPosIndex[0];
    mChildPosIndex[1] = unit.mChildPosIndex[1];
    return *this;
}

void AHShapeTriangle::createProperty(MtPropertyList& s) {
    this->AreaHitShape::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Triangle.mCorePos", &mCorePos->x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Triangle.mSubPos[0]", &mSubPos[0]->x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Triangle.mSubPos[1]", &mSubPos[1]->x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Triangle.mHeight", &mHeight, 0u, 0u);
}

MtUI* AHShapeTriangle::createUI(MtProperty& prop) {
    return this->AreaHitShape::createUI(prop);
}

AreaHitShape& AHShapeTriangle::operator=(const AreaHitShape& shape) {
    if (shape.getShapeType() == AREAHIT_SHAPE_TYPE_DUMMY_07) {
        const AHShapeTriangle& tri = static_cast<const AHShapeTriangle&>(shape);
        mAngleFlag = tri.mAngleFlag;
        mCheckAngle = tri.mCheckAngle;
        mCheckRange = tri.mCheckRange;
        mName = tri.mName;
        mCorePos = tri.mCorePos;
        mSubPos[0] = tri.mSubPos[0];
        mSubPos[1] = tri.mSubPos[1];
        mHeight = tri.mHeight;
    }
    return *this;
}

bool AHShapeTriangle::hitCheck(const MtVector3& pos) const {
    if (mCorePos != nullptr) {
        if (mSubPos[0] != nullptr) {
            if (mSubPos[1] != nullptr) {
                if (((pos.z - mCorePos->z) * (mSubPos[0]->x - mCorePos->x)) > ((pos.x - mCorePos->x) * (mSubPos[0]->z - mCorePos->z))) {
                    return false;
                } else {
                    if (((pos.x - mCorePos->x) * (mSubPos[1]->z - mCorePos->z)) > ((pos.z - mCorePos->z) * (mSubPos[1]->x - mCorePos->x))) {
                        return false;
                    } else {
                        return !(((pos.x - mSubPos[1]->x) * (mSubPos[0]->z - mSubPos[1]->z)) > ((pos.z - mSubPos[1]->z) * (mSubPos[0]->x - mSubPos[1]->x)));
                    }
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

MtUI* AHShapePolygon::PosUnit::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const MtDTI& AHShapePolygon::PosUnit::getDTI() const {
    return AHShapePolygon::PosUnit::DTI;
}

const MtDTI& AHShapeBox::getDTI() const {
    return AHShapeBox::DTI;
}

f32 AHShapeBox::getHeight() {
    return mHeight;
}

AREAHIT_SHAPE_TYPE_ENUM AHShapeBox::getShapeType() const {
    return AREAHIT_SHAPE_TYPE_BOX;
}

const MtDTI& AHShapeBoxRotate::getDTI() const {
    return AHShapeBoxRotate::DTI;
}

f32 AHShapeBoxRotate::getHeight() {
    return mHeight;
}

AREAHIT_SHAPE_TYPE_ENUM AHShapeBoxRotate::getShapeType() const {
    return AREAHIT_SHAPE_TYPE_DUMMY_05;
}

MtVector3 AHShapeBoxRotate::getAngle() const {
    return mAngle;
}

const MtDTI& AHShapeCylinder::getDTI() const {
    return AHShapeCylinder::DTI;
}

MtVector3 AHShapeCylinder::getCenter() const {
    return mCenterPos;
}

void AHShapeCylinder::setCenter(const MtVector3& pos) {
    mCenterPos = pos;
}

f32 AHShapeCylinder::getHeight() {
    return mHeight;
}

AREAHIT_SHAPE_TYPE_ENUM AHShapeCylinder::getShapeType() const {
    return AREAHIT_SHAPE_TYPE_CYLINDER;
}

const MtDTI& AHShapeSphere::getDTI() const {
    return AHShapeSphere::DTI;
}

AREAHIT_SHAPE_TYPE_ENUM AHShapeSphere::getShapeType() const {
    return AREAHIT_SHAPE_TYPE_SPHERE;
}

const MtDTI& AHShapeCone::getDTI() const {
    return AHShapeCone::DTI;
}

void AHShapeCone::setCenter(const MtVector3& pos) {
    mCenterPos = pos;
}

MtVector3 AHShapeCone::getCenter() const {
    return mCenterPos;
}

f32 AHShapeCone::getHeight() {
    return mHeight;
}

AREAHIT_SHAPE_TYPE_ENUM AHShapeCone::getShapeType() const {
    return AREAHIT_SHAPE_TYPE_CONE;
}

const MtDTI& AHShapePolygon::getDTI() const {
    return AHShapePolygon::DTI;
}

AREAHIT_SHAPE_TYPE_ENUM AHShapePolygon::getShapeType() const {
    return AREAHIT_SHAPE_TYPE_DUMMY_04;
}

const MtDTI& AHShapeTriangle::getDTI() const {
    return AHShapeTriangle::DTI;
}

inline AHShapeBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AHShapeBox::MyDTI AHShapeBox::DTI("AHShapeBox", &::AreaHitShape::DTI, 192ul, 0u, 0u);

inline AHShapeBoxRotate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AHShapeBoxRotate::MyDTI AHShapeBoxRotate::DTI("AHShapeBoxRotate", &::AreaHitShape::DTI, 224ul, 0u, 0u);

inline AHShapeCylinder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AHShapeCylinder::MyDTI AHShapeCylinder::DTI("AHShapeCylinder", &::AreaHitShape::DTI, 112ul, 0u, 0u);

inline AHShapeSphere::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AHShapeSphere::MyDTI AHShapeSphere::DTI("AHShapeSphere", &::AreaHitShape::DTI, 112ul, 0u, 0u);

inline AHShapeCone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AHShapeCone::MyDTI AHShapeCone::DTI("AHShapeCone", &::AreaHitShape::DTI, 112ul, 0u, 0u);

inline AHShapePolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AHShapePolygon::MyDTI AHShapePolygon::DTI("AHShapePolygon", &::AreaHitShape::DTI, 192ul, 0u, 0u);

inline AHShapePolygon::PosUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AHShapePolygon::PosUnit::MyDTI AHShapePolygon::PosUnit::DTI("AHShapePolygon::PosUnit", &::MtObject::DTI, 48ul, 0u, 0u);

inline AHShapeTriangle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AHShapeTriangle::MyDTI AHShapeTriangle::DTI("AHShapeTriangle", &::AreaHitShape::DTI, 112ul, 0u, 0u);

