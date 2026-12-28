// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include <string.h>
#include <ymath.h>
#include "nZone.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionEpa.h"
#include "../MT/MtCollisionGjk.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "cDynamicBVHCollision.h"
#include "cZoneContents.h"
#include "cZoneExtendObject.h"
#include "cZoneLayout.h"
#include "nCollision.h"
#include "rZone.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void* nZone::ShapeInfoLine::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoLine::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoLine::DTI.getID());
}
inline nZone::ShapeInfoLine::ShapeInfoLine() {
    mLineSegment.p0 = MtVector3(-50.0f, 0.0f, 0.0f);
    mLineSegment.p1 = MtVector3(50.0f, 0.0f, 0.0f);
}

inline void* nZone::ShapeInfoPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoPoint::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoPoint::DTI.getID());
}
inline nZone::ShapeInfoPoint::ShapeInfoPoint() {
    mPos = MtVector3::Zero;
}

inline void* nZone::cContentsPool::cContentsList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::cContentsPool::cContentsList::DTI)->memAlloc(sz, align, ::nZone::cContentsPool::cContentsList::DTI.getID());
}

using u32 = unsigned int;
namespace nCollision { MtObject* copyObject(MtObject* pSrcObj, MtObject* pDestObj, bool FlgFastDtiCheck, u32 SkipPropertyAttribute); }

MT_CTSTR nZone::cLayoutElement::PROP_TITLE_CONTENTS_GROUP_ID = "GNo";

MT_CTSTR nZone::cLayoutElement::PROP_TITLE_CONTENTS_GROUP_ID_DIRECT = "GNo(Direct)";

MT_CTSTR nZone::cLayoutElement::PROP_TITLE_SHAPE_TYPE = "mShapeType";

MtObject* nZone::ShapeInfoBase::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(nZone::ShapeInfoBase::DTI)->memAlloc(sizeof(nZone::ShapeInfoBase), 16u, nZone::ShapeInfoBase::DTI.getID())) nZone::ShapeInfoBase;
}

nZone::ShapeInfoBase::~ShapeInfoBase() {
}

void nZone::ShapeInfoBase::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsNativeData", &mIsNativeData, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "CenterPos", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoBase::getCenterPos), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoBase::setCenterPos), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mDecay", &mDecay, 0u, 0u);
}

bool nZone::ShapeInfoBase::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    return true;
}

void nZone::ShapeInfoBase::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
        } else {
            mIsNativeData = false;
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
    }
}

void nZone::ShapeInfoBase::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
}

void nZone::ShapeInfoBase::mulMatrixByRotTransXYZ(const MtVector3& RotateRadianXYZ, const MtVector3& Translate) {
    MtMatrix mat;
    mat.setRotTransXYZ(RotateRadianXYZ, Translate);
    mulMatrix(mat);
}

void nZone::ShapeInfoBase::mulMatrixByRotTransXYZ(nZone::ShapeInfoBase& OutputShape, const MtVector3& RotateRadianXYZ, const MtVector3& Translate) const {
    MtMatrix mat;
    mat.setRotTransXYZ(RotateRadianXYZ, Translate);
    mulMatrix(OutputShape, mat);
}

void nZone::ShapeInfoBase::mulMatrixByRotTransQuaternion(const MtQuaternion& qt, const MtVector3& Translate) {
    MtMatrix mat;
    mat.m[0].x = 1.0f - ((qt.y * (qt.y + qt.y)) + (qt.z * (qt.z + qt.z)));
    mat.m[0].y = (qt.x * (qt.y + qt.y)) + (qt.w * (qt.z + qt.z));
    mat.m[0].z = (qt.x * (qt.z + qt.z)) - (qt.w * (qt.y + qt.y));
    mat.m[0].w = 0.0f;
    mat.m[1].x = (qt.x * (qt.y + qt.y)) - (qt.w * (qt.z + qt.z));
    mat.m[1].y = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.z * (qt.z + qt.z)));
    mat.m[1].z = (qt.y * (qt.z + qt.z)) + (qt.w * (qt.x + qt.x));
    mat.m[1].w = 0.0f;
    mat.m[2].x = (qt.x * (qt.z + qt.z)) + (qt.w * (qt.y + qt.y));
    mat.m[2].y = (qt.y * (qt.z + qt.z)) - (qt.w * (qt.x + qt.x));
    mat.m[2].z = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.y * (qt.y + qt.y)));
    mat.m[2].w = 0.0f;
    mat.m[3].x = Translate.x;
    mat.m[3].y = Translate.y;
    mat.m[3].z = Translate.z;
    mat.m[3].w = 1.0f;
    mulMatrix(mat);
}

void nZone::ShapeInfoBase::mulMatrixByRotTransQuaternion(nZone::ShapeInfoBase& OutputShape, const MtQuaternion& qt, const MtVector3& Translate) const {
    MtMatrix mat;
    mat.m[0].x = 1.0f - ((qt.y * (qt.y + qt.y)) + (qt.z * (qt.z + qt.z)));
    mat.m[0].y = (qt.x * (qt.y + qt.y)) + (qt.w * (qt.z + qt.z));
    mat.m[0].z = (qt.x * (qt.z + qt.z)) - (qt.w * (qt.y + qt.y));
    mat.m[0].w = 0.0f;
    mat.m[1].x = (qt.x * (qt.y + qt.y)) - (qt.w * (qt.z + qt.z));
    mat.m[1].y = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.z * (qt.z + qt.z)));
    mat.m[1].z = (qt.y * (qt.z + qt.z)) + (qt.w * (qt.x + qt.x));
    mat.m[1].w = 0.0f;
    mat.m[2].x = (qt.x * (qt.z + qt.z)) + (qt.w * (qt.y + qt.y));
    mat.m[2].y = (qt.y * (qt.z + qt.z)) - (qt.w * (qt.x + qt.x));
    mat.m[2].z = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.y * (qt.y + qt.y)));
    mat.m[2].w = 0.0f;
    mat.m[3].x = Translate.x;
    mat.m[3].y = Translate.y;
    mat.m[3].z = Translate.z;
    mat.m[3].w = 1.0f;
    mulMatrix(OutputShape, mat);
}

f32 nZone::ShapeInfoBase::calcWeight(const MtVector3& pos) const {
    return 0.0f;
}

MtObject* nZone::ShapeInfoArea::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoArea;
}

void* nZone::ShapeInfoArea::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoArea::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoArea::DTI.mID);
}

void* nZone::ShapeInfoArea::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

nZone::ShapeInfoArea::ShapeInfoArea() {
    mDecay = 1.0f;
    mIsNativeData = false;
    mHeight = 100.0f;
    mBottom = 0.0f;
    mVertex[0].x = 50.0f;
    mVertex[0].y = 0.0f;
    mVertex[0].z = 50.0f;
    mVertex[0].pad_ = 0.0f;
    mVertex[1].x = 50.0f;
    mVertex[1].y = 0.0f;
    mVertex[1].z = -50.0f;
    mVertex[1].pad_ = 0.0f;
    mVertex[2].x = -50.0f;
    mVertex[2].y = 0.0f;
    mVertex[2].z = -50.0f;
    mVertex[2].pad_ = 0.0f;
    mVertex[3].x = -50.0f;
    mVertex[3].y = 0.0f;
    mVertex[3].z = 50.0f;
    mVertex[3].pad_ = 0.0f;
    mConcaveCrossPos.x = ::MtVector3::Zero.x;
    mConcaveCrossPos.y = ::MtVector3::Zero.y;
    mConcaveCrossPos.z = ::MtVector3::Zero.z;
    mConcaveCrossPos.pad_ = 0.0f;
    mFlgConvex = true;
    mConcaveStatus = 0;
}

nZone::ShapeInfoArea::~ShapeInfoArea() {
}

void nZone::ShapeInfoArea::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "mVertex", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoArea::getVertex), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoArea::setVertex), 160u, reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoArea::getVertexNumForProperty), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoArea::setDummyU32));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "mBottom", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoArea::getBottom), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoArea::setBottom), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "mHeight", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoArea::getHeight), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoArea::setHeight), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mConcaveCrossPos", &mConcaveCrossPos, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgConvex", &mFlgConvex, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mConcaveStatus", &mConcaveStatus, 1u, 0u);
}

MtVector3 nZone::ShapeInfoArea::getVertex(u32 index) const {
    return mVertex[index];
}

void nZone::ShapeInfoArea::setVertex(const MtVector3& v, u32 index) {
    mVertex[index].x = v.x;
    mVertex[index].y = v.y;
    mVertex[index].z = v.z;
    mVertex[index].pad_ = 0.0f;
    mVertex[index].y = mBottom;
    updateConcaveParam();
}

u32 nZone::ShapeInfoArea::getVertexNumForProperty() const {
    return 4;
}

void nZone::ShapeInfoArea::setDummyU32(u32) {
}

static auto ddon_emit_0x01b87770 __attribute__((used)) = &nZone::ShapeInfoArea::getBottom;

void nZone::ShapeInfoArea::setBottom(f32 bottom) {
    mBottom = bottom;
    mVertex[0].y = bottom;
    mVertex[1].y = bottom;
    mVertex[2].y = bottom;
    mVertex[3].y = bottom;
}

static auto ddon_emit_0x01b87780 __attribute__((used)) = &nZone::ShapeInfoArea::getHeight;

void nZone::ShapeInfoArea::setHeight(f32 height) {
    mHeight = height > 0.0625f ? height : 0.0625f;
    repairHeightAndBottom();
}

bool nZone::ShapeInfoArea::copy(const nZone::ShapeInfoBase& copyShape) {
    const nZone::ShapeInfoArea& area = static_cast<const nZone::ShapeInfoArea&>(copyShape);
    mDecay = area.mDecay;
    for (u32 i = 0; i < 4; i++) {
        mVertex[i] = area.mVertex[i];
    }
    mConcaveCrossPos = area.mConcaveCrossPos;
    mBottom = area.mBottom;
    mHeight = area.mHeight;
    mFlgConvex = area.mFlgConvex;
    mConcaveStatus = area.mConcaveStatus;
    return true;
}

void nZone::ShapeInfoArea::applyWorldOffset(const MtVector3& offset) {
    mVertex[0].x = offset.x + mVertex[0].x;
    mVertex[0].y = offset.y + mVertex[0].y;
    mVertex[0].z = offset.z + mVertex[0].z;
    mVertex[1].x = offset.x + mVertex[1].x;
    mVertex[1].y = offset.y + mVertex[1].y;
    mVertex[1].z = offset.z + mVertex[1].z;
    mVertex[2].x = offset.x + mVertex[2].x;
    mVertex[2].y = offset.y + mVertex[2].y;
    mVertex[2].z = offset.z + mVertex[2].z;
    mVertex[3].x = offset.x + mVertex[3].x;
    mVertex[3].y = offset.y + mVertex[3].y;
    mVertex[3].z = offset.z + mVertex[3].z;
    mConcaveCrossPos.x = offset.x + mConcaveCrossPos.x;
    mConcaveCrossPos.y = offset.y + mConcaveCrossPos.y;
    mConcaveCrossPos.z = offset.z + mConcaveCrossPos.z;
    mBottom = offset.y + mBottom;
}

bool nZone::ShapeInfoArea::isHit(const MtVector3& pos) const {
    if (!isInnerY(pos)) {
        return false;
    }
    const bool ret = isInnerXZ_Private(pos);
    return ret;
}

__attribute__((weak)) bool nZone::ShapeInfoArea::isHitLineSegment(const MtLineSegment& ls) const {
    DDON_STUB("nZone::ShapeInfoArea::isHitLineSegment")
    return {};
}

bool nZone::ShapeInfoArea::isHitConvex(const MtGeomConvex& convex) const {
    MtCollisionGjk gjk(MtCollisionGjk::DEFAULT_EPSILON, 64, 0.001f, 0.001f);
    if (mFlgConvex) {
        return gjk.closest(*this, convex, nullptr, nullptr);
    }
    const MtTriangle BottomTriangle0 = getBottomTriangle_Private(0);
    cTrianglePillar pillar0(BottomTriangle0, mHeight);
    if (gjk.closest(pillar0, convex, nullptr, nullptr)) {
        return true;
    }
    const MtTriangle BottomTriangle1 = getBottomTriangle_Private(1);
    cTrianglePillar pillar1(BottomTriangle1, mHeight);
    return gjk.closest(pillar1, convex, nullptr, nullptr);
}

MtTriangle nZone::ShapeInfoArea::getBottomTriangle_Private(u32 TriangleIndex) const {
    MtTriangle tri;
    if (mFlgConvex) {
        if (TriangleIndex) {
            tri.initialize(mVertex[0], mVertex[2], mVertex[1]);
        } else {
            tri.initialize(mVertex[0], mVertex[3], mVertex[2]);
        }
    } else {
        switch (mConcaveStatus) {
        case CONCAVE_DEFAULT:
            if (TriangleIndex) {
                tri.initialize(mVertex[0], mVertex[2], mVertex[1]);
            } else {
                tri.initialize(mVertex[0], mVertex[3], mVertex[2]);
            }
            break;
        case CONCAVE_VERTEX_ROLL_INVERSE:
            if (TriangleIndex) {
                tri.initialize(mVertex[0], mVertex[3], mVertex[1]);
            } else {
                tri.initialize(mVertex[1], mVertex[3], mVertex[2]);
            }
            break;
        case CONCAVE_CROSS_0312:
            if (TriangleIndex) {
                tri.initialize(mVertex[0], mVertex[1], mConcaveCrossPos);
            } else {
                tri.initialize(mConcaveCrossPos, mVertex[3], mVertex[2]);
            }
            break;
        case CONCAVE_CROSS_0123:
            if (TriangleIndex) {
                tri.initialize(mVertex[0], mConcaveCrossPos, mVertex[3]);
            } else {
                tri.initialize(mConcaveCrossPos, mVertex[2], mVertex[1]);
            }
            break;
        }
    }
    const MtVector3 triNormal = (tri.p1 - tri.p0).outerProduct(tri.p2 - tri.p0).normalizeFast();
    if (triNormal.y < 0.0f) {
        MtVector3 temp = tri.p1;
        tri.p1 = MtVector3(tri.p2.x, tri.p2.y, tri.p2.z);
        tri.p2 = temp;
    }
    return tri;
}

bool nZone::ShapeInfoArea::isIntersectAABB(const MtAABB& aabb) const {
    MtAABB areaAABB(getAABB());
    if (areaAABB.minpos.x > aabb.maxpos.x) {
        return false;
    } else {
        if (aabb.minpos.x > areaAABB.maxpos.x) {
            return false;
        } else {
            if (areaAABB.minpos.z > aabb.maxpos.z) {
                return false;
            } else {
                if (aabb.minpos.z > areaAABB.maxpos.z) {
                    return false;
                } else {
                    if (areaAABB.minpos.y > aabb.maxpos.y) {
                        return false;
                    } else {
                        return !(aabb.minpos.y > areaAABB.maxpos.y);
                    }
                }
            }
        }
    }
}

__attribute__((weak)) bool nZone::ShapeInfoArea::getClosest(const MtVector3& pos, MtContact& contact) const {
    DDON_STUB("nZone::ShapeInfoArea::getClosest")
    return {};
}

void nZone::ShapeInfoArea::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            f32 t7 = r.readF32();
            mHeight = t7;
            f32 t8 = r.readF32();
            mBottom = t8;
            r.read(static_cast<void*>(&mVertex[0]), 64u);
            r.read(static_cast<void*>(&mConcaveCrossPos), 16u);
            u32 t11 = r.mSeekPt;
            u32 t12 = r.mBufsiz;
            if (t11 >= t12) {
                if (r.refill()) {
                    u32 t14 = r.mSeekPt;
                    u8* t15 = r.mBuffer;
                    u8 t16 = t15[r.mSeekPt];
                    r.mSeekPt = t14 + 1u;
                    mFlgConvex = t16 != 0;
                    u32 t17 = r.readU32();
                    mConcaveStatus = t17;
                    f32 t18 = mHeight;
                    if (t18 >= 0.0f) {
                    } else {
                        f32 t19 = mBottom;
                        mBottom = t18 + t19;
                        mHeight = -t18;
                        mVertex[0].y = mBottom;
                        mVertex[1].y = mVertex[0].y;
                        mVertex[2].y = mVertex[1].y;
                        mVertex[3].y = mVertex[2].y;
                    }
                } else {
                    mFlgConvex = false;
                    u32 t17 = r.readU32();
                    mConcaveStatus = t17;
                    f32 t18 = mHeight;
                    if (t18 >= 0.0f) {
                    } else {
                        f32 t19 = mBottom;
                        mBottom = t18 + t19;
                        mHeight = -t18;
                        mVertex[0].y = mBottom;
                        mVertex[1].y = mVertex[0].y;
                        mVertex[2].y = mVertex[1].y;
                        mVertex[3].y = mVertex[2].y;
                    }
                }
            } else {
                u8* t15 = r.mBuffer;
                u8 t16 = t15[r.mSeekPt];
                r.mSeekPt = t11 + 1u;
                mFlgConvex = t16 != 0;
                u32 t17 = r.readU32();
                mConcaveStatus = t17;
                f32 t18 = mHeight;
                if (t18 >= 0.0f) {
                } else {
                    f32 t19 = mBottom;
                    mBottom = t18 + t19;
                    mHeight = -t18;
                    mVertex[0].y = mBottom;
                    mVertex[1].y = mVertex[0].y;
                    mVertex[2].y = mVertex[1].y;
                    mVertex[3].y = mVertex[2].y;
                }
            }
        } else {
            mIsNativeData = false;
            f32 t7 = r.readF32();
            mHeight = t7;
            f32 t8 = r.readF32();
            mBottom = t8;
            r.read(static_cast<void*>(&mVertex[0]), 64u);
            r.read(static_cast<void*>(&mConcaveCrossPos), 16u);
            u32 t11 = r.mSeekPt;
            u32 t12 = r.mBufsiz;
            if (t11 >= t12) {
                if (r.refill()) {
                    u32 t14 = r.mSeekPt;
                    u8* t15 = r.mBuffer;
                    u8 t16 = t15[r.mSeekPt];
                    r.mSeekPt = t14 + 1u;
                    mFlgConvex = t16 != 0;
                    u32 t17 = r.readU32();
                    mConcaveStatus = t17;
                    f32 t18 = mHeight;
                    if (t18 >= 0.0f) {
                    } else {
                        f32 t19 = mBottom;
                        mBottom = t18 + t19;
                        mHeight = -t18;
                        mVertex[0].y = mBottom;
                        mVertex[1].y = mVertex[0].y;
                        mVertex[2].y = mVertex[1].y;
                        mVertex[3].y = mVertex[2].y;
                    }
                } else {
                    mFlgConvex = false;
                    u32 t17 = r.readU32();
                    mConcaveStatus = t17;
                    f32 t18 = mHeight;
                    if (t18 >= 0.0f) {
                    } else {
                        f32 t19 = mBottom;
                        mBottom = t18 + t19;
                        mHeight = -t18;
                        mVertex[0].y = mBottom;
                        mVertex[1].y = mVertex[0].y;
                        mVertex[2].y = mVertex[1].y;
                        mVertex[3].y = mVertex[2].y;
                    }
                }
            } else {
                u8* t15 = r.mBuffer;
                u8 t16 = t15[r.mSeekPt];
                r.mSeekPt = t11 + 1u;
                mFlgConvex = t16 != 0;
                u32 t17 = r.readU32();
                mConcaveStatus = t17;
                f32 t18 = mHeight;
                if (t18 >= 0.0f) {
                } else {
                    f32 t19 = mBottom;
                    mBottom = t18 + t19;
                    mHeight = -t18;
                    mVertex[0].y = mBottom;
                    mVertex[1].y = mVertex[0].y;
                    mVertex[2].y = mVertex[1].y;
                    mVertex[3].y = mVertex[2].y;
                }
            }
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        f32 t7 = r.readF32();
        mHeight = t7;
        f32 t8 = r.readF32();
        mBottom = t8;
        r.read(static_cast<void*>(&mVertex[0]), 64u);
        r.read(static_cast<void*>(&mConcaveCrossPos), 16u);
        u32 t11 = r.mSeekPt;
        u32 t12 = r.mBufsiz;
        if (t11 >= t12) {
            if (r.refill()) {
                u32 t14 = r.mSeekPt;
                u8* t15 = r.mBuffer;
                u8 t16 = t15[r.mSeekPt];
                r.mSeekPt = t14 + 1u;
                mFlgConvex = t16 != 0;
                u32 t17 = r.readU32();
                mConcaveStatus = t17;
                f32 t18 = mHeight;
                if (t18 >= 0.0f) {
                } else {
                    f32 t19 = mBottom;
                    mBottom = t18 + t19;
                    mHeight = -t18;
                    mVertex[0].y = mBottom;
                    mVertex[1].y = mVertex[0].y;
                    mVertex[2].y = mVertex[1].y;
                    mVertex[3].y = mVertex[2].y;
                }
            } else {
                mFlgConvex = false;
                u32 t17 = r.readU32();
                mConcaveStatus = t17;
                f32 t18 = mHeight;
                if (t18 >= 0.0f) {
                } else {
                    f32 t19 = mBottom;
                    mBottom = t18 + t19;
                    mHeight = -t18;
                    mVertex[0].y = mBottom;
                    mVertex[1].y = mVertex[0].y;
                    mVertex[2].y = mVertex[1].y;
                    mVertex[3].y = mVertex[2].y;
                }
            }
        } else {
            u8* t15 = r.mBuffer;
            u8 t16 = t15[r.mSeekPt];
            r.mSeekPt = t11 + 1u;
            mFlgConvex = t16 != 0;
            u32 t17 = r.readU32();
            mConcaveStatus = t17;
            f32 t18 = mHeight;
            if (t18 >= 0.0f) {
            } else {
                f32 t19 = mBottom;
                mBottom = t18 + t19;
                mHeight = -t18;
                mVertex[0].y = mBottom;
                mVertex[1].y = mVertex[0].y;
                mVertex[2].y = mVertex[1].y;
                mVertex[3].y = mVertex[2].y;
            }
        }
    }
}

void nZone::ShapeInfoArea::saveBinary(MtDataWriter& w) {
    f32 t0 = mHeight;
    if (t0 >= 0.0f) {
        w.writeF32(mDecay);
        bool t2 = mIsNativeData;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t2);
            w.mSeekPt = w.mSeekPt + 1u;
            w.writeF32(mHeight);
            w.writeF32(mBottom);
            w.write(static_cast<const void*>(&mVertex[0]), 64u);
            w.write(static_cast<const void*>(&mConcaveCrossPos), 16u);
            bool t3 = mFlgConvex;
            if (w.mSeekPt >= w.mBufsiz) {
                w.flush();
            }
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t3);
            w.mSeekPt = w.mSeekPt + 1u;
            w.writeU32(mConcaveStatus);
        } else {
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t2);
            w.mSeekPt = w.mSeekPt + 1u;
            w.writeF32(mHeight);
            w.writeF32(mBottom);
            w.write(static_cast<const void*>(&mVertex[0]), 64u);
            w.write(static_cast<const void*>(&mConcaveCrossPos), 16u);
            bool t3 = mFlgConvex;
            if (w.mSeekPt >= w.mBufsiz) {
                w.flush();
            }
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t3);
            w.mSeekPt = w.mSeekPt + 1u;
            w.writeU32(mConcaveStatus);
        }
    } else {
        f32 t1 = mBottom;
        mBottom = t0 + t1;
        mHeight = -t0;
        mVertex[0].y = mBottom;
        mVertex[1].y = mVertex[0].y;
        mVertex[2].y = mVertex[1].y;
        mVertex[3].y = mVertex[2].y;
        w.writeF32(mDecay);
        bool t2 = mIsNativeData;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t2);
            w.mSeekPt = w.mSeekPt + 1u;
            w.writeF32(mHeight);
            w.writeF32(mBottom);
            w.write(static_cast<const void*>(&mVertex[0]), 64u);
            w.write(static_cast<const void*>(&mConcaveCrossPos), 16u);
            bool t3 = mFlgConvex;
            if (w.mSeekPt >= w.mBufsiz) {
                w.flush();
            }
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t3);
            w.mSeekPt = w.mSeekPt + 1u;
            w.writeU32(mConcaveStatus);
        } else {
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t2);
            w.mSeekPt = w.mSeekPt + 1u;
            w.writeF32(mHeight);
            w.writeF32(mBottom);
            w.write(static_cast<const void*>(&mVertex[0]), 64u);
            w.write(static_cast<const void*>(&mConcaveCrossPos), 16u);
            bool t3 = mFlgConvex;
            if (w.mSeekPt >= w.mBufsiz) {
                w.flush();
            }
            w.mBuffer[w.mSeekPt] = static_cast<u8>(t3);
            w.mSeekPt = w.mSeekPt + 1u;
            w.writeU32(mConcaveStatus);
        }
    }
}

bool nZone::ShapeInfoArea::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoArea::getAABB() const {
    MtAABB aabb = MtAABB::Empty;
    for (u32 i = 0; i < VERTEX_NUM; ++i) {
        aabb.inflate(mVertex[i]);
    }
    aabb.maxpos.y += mHeight;
    return aabb;
}

bool nZone::ShapeInfoArea::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoArea::getBoundingSphere() const {
    const MtVector3 center = getCenterPos();
    f32 DistanceMaxSq = 0.0f;
    for (u32 i = 0; i < 4; i++) {
        const MtVector3 DiffVector = mVertex[i] - center;
        const f32 DistanceNowSq = DiffVector.lengthSq();
        if (DistanceNowSq > DistanceMaxSq) {
            DistanceMaxSq = DistanceNowSq;
        }
    }
    return MtSphere(center, sqrtf(DistanceMaxSq));
}

MtVector3 nZone::ShapeInfoArea::getCenterPos() const {
    return ::MtVector3(0.0f + (0.25f * (mVertex[3].x + (mVertex[2].x + (mVertex[1].x + (::MtVector3::Zero.x + mVertex[0].x))))), (0.25f * (mVertex[3].y + (mVertex[2].y + (mVertex[1].y + (::MtVector3::Zero.y + mVertex[0].y))))) + (mHeight * 0.5f), 0.0f + (0.25f * (mVertex[3].z + (mVertex[2].z + (mVertex[1].z + (::MtVector3::Zero.z + mVertex[0].z))))));
}

MtVector3 nZone::ShapeInfoArea::calcCenter() const {
    return ::MtVector3(0.0f + (0.25f * (mVertex[3].x + (mVertex[2].x + (mVertex[1].x + (::MtVector3::Zero.x + mVertex[0].x))))), (0.25f * (mVertex[3].y + (mVertex[2].y + (mVertex[1].y + (::MtVector3::Zero.y + mVertex[0].y))))) + (mHeight * 0.5f), 0.0f + (0.25f * (mVertex[3].z + (mVertex[2].z + (mVertex[1].z + (::MtVector3::Zero.z + mVertex[0].z))))));
}

void nZone::ShapeInfoArea::setCenterPos(const MtVector3& pos) {
    const MtVector3 AddPos = pos - getCenterPos();
    movePosition(AddPos);
}

void nZone::ShapeInfoArea::movePosition(const MtVector3& AddPos) {
    mVertex[0].x = AddPos.x + mVertex[0].x;
    mVertex[0].y = AddPos.y + mVertex[0].y;
    mVertex[0].z = AddPos.z + mVertex[0].z;
    mVertex[1].x = AddPos.x + mVertex[1].x;
    mVertex[1].y = AddPos.y + mVertex[1].y;
    mVertex[1].z = AddPos.z + mVertex[1].z;
    mVertex[2].x = AddPos.x + mVertex[2].x;
    mVertex[2].y = AddPos.y + mVertex[2].y;
    mVertex[2].z = AddPos.z + mVertex[2].z;
    mVertex[3].x = AddPos.x + mVertex[3].x;
    mVertex[3].y = AddPos.y + mVertex[3].y;
    mVertex[3].z = AddPos.z + mVertex[3].z;
    mConcaveCrossPos.x = AddPos.x + mConcaveCrossPos.x;
    mConcaveCrossPos.y = AddPos.y + mConcaveCrossPos.y;
    mConcaveCrossPos.z = AddPos.z + mConcaveCrossPos.z;
    mBottom = AddPos.y + mBottom;
}

void nZone::ShapeInfoArea::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    nZone::ShapeInfoArea& MyOutputClass = static_cast<nZone::ShapeInfoArea&>(OutputShape);
    for (u32 i = 0; i < 4; i++) {
        MyOutputClass.mVertex[i] = mVertex[i] + AddPos;
    }
    MyOutputClass.mConcaveCrossPos = mConcaveCrossPos + AddPos;
    MyOutputClass.mBottom = mBottom + AddPos.y;
}

void nZone::ShapeInfoArea::rotation(const MtMatrix& RotateMatrix) {
    const MtVector3 CenterDown = calcCenterNoRepairY();
    for (u32 i = 0; i < VERTEX_NUM; ++i) {
        const MtVector3 CenterToPos = mVertex[i] - CenterDown;
        const MtVector3 CenterToPosT = CenterToPos.transformNormal(RotateMatrix);
        mVertex[i] = CenterDown + CenterToPosT;
    }
    updateConcaveCrossPos();
}

void nZone::ShapeInfoArea::updateConcaveCrossPos() {
    if (mFlgConvex) {
        return;
    }
    MtLine CrossLine0;
    MtLine CrossLine1;
    if (mConcaveStatus == 2) {
        CrossLine0.initialize(mVertex[0], mVertex[3]);
        CrossLine1.initialize(mVertex[1], mVertex[2]);
    } else if (mConcaveStatus == 3) {
        CrossLine0.initialize(mVertex[1], mVertex[2]);
    } else {
        return;
    }
    f32 toi;
    MtCollision::sqrDistance(CrossLine0, CrossLine1, &toi, nullptr, 0.001f);
    mConcaveCrossPos = CrossLine0.getPos(toi);
}

void nZone::ShapeInfoArea::rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const {
    nZone::ShapeInfoArea& MyOutputClass = static_cast<nZone::ShapeInfoArea&>(OutputShape);
    const MtVector3 CenterDown = calcCenterNoRepairY();
    for (u32 i = 0; i < VERTEX_NUM; ++i) {
        const MtVector3 CenterToPos = mVertex[i] - CenterDown;
        const MtVector3 CenterToPosT = CenterToPos.transformNormal(RotateMatrix);
        MyOutputClass.mVertex[i] = CenterDown + CenterToPosT;
        MyOutputClass.mVertex[i].y = mBottom;
    }
    MyOutputClass.updateConcaveCrossPos();
}

void nZone::ShapeInfoArea::mulMatrix(const MtMatrix& MulMatrix) {
    const MtVector3 CenterDown = calcCenterNoRepairY();
    const MtVector3 CenterUp = CenterDown + MtVector3(0.0f, mHeight, 0.0f);
    const MtVector3 CenterUpT = MtCollisionUtil::calcVec3MtxTransformPos(CenterUp, MulMatrix);
    const MtVector3 CenterDownT = MtCollisionUtil::calcVec3MtxTransformPos(CenterDown, MulMatrix);
    mHeight = CenterUpT.y - CenterDownT.y;
    mBottom = CenterDownT.y;
    for (u32 i = 0; i < VERTEX_NUM; ++i) {
        mVertex[i] = mVertex[i].transform(MulMatrix);
        mVertex[i].y = CenterDownT.y;
    }
    updateConcaveCrossPos();
}

void nZone::ShapeInfoArea::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    ShapeInfoArea& MyOutputClass = static_cast<ShapeInfoArea&>(OutputShape);
    const MtVector3 CenterDown = calcCenterNoRepairY();
    const MtVector3 CenterUp = CenterDown + MtVector3(0.0f, mHeight, 0.0f);
    const MtVector3 CenterUpT = MtCollisionUtil::calcVec3MtxTransformPos(CenterUp, MulMatrix);
    const MtVector3 CenterDownT = MtCollisionUtil::calcVec3MtxTransformPos(CenterDown, MulMatrix);
    MyOutputClass.mHeight = CenterUpT.y - CenterDownT.y;
    MyOutputClass.mBottom = CenterDownT.y;
    for (u32 i = 0; i < VERTEX_NUM; ++i) {
        MyOutputClass.mVertex[i] = mVertex[i].transform(MulMatrix);
        MyOutputClass.mVertex[i].y = CenterDownT.y;
    }
    MyOutputClass.updateConcaveCrossPos();
}

void nZone::ShapeInfoArea::mulMatrixByRotTransXYZ(const MtVector3& RotateRadianXYZ, const MtVector3& Translate) {
    MtMatrix mat;
    mat.setRotTransXYZ(MtVector3(0.0f, RotateRadianXYZ.y, 0.0f), Translate);
    mulMatrix(mat);
}

void nZone::ShapeInfoArea::mulMatrixByRotTransXYZ(nZone::ShapeInfoBase& OutputShape, const MtVector3& RotateRadianXYZ, const MtVector3& Translate) const {
    MtMatrix mat;
    mat.setRotTransXYZ(MtVector3(0.0f, RotateRadianXYZ.y, 0.0f), Translate);
    mulMatrix(OutputShape, mat);
}

__attribute__((weak)) f32 nZone::ShapeInfoArea::calcWeight(const MtVector3& pos) const {
    DDON_STUB("nZone::ShapeInfoArea::calcWeight")
    return {};
}

MtVector3 nZone::ShapeInfoArea::closestSub(const MtVector3& pos, const MtVector3& p0, const MtVector3& p0_, const MtVector3& p1, const MtVector3& p1_, f32& len) const {
    MtTriangle tri0(p0, p0_, p1_);
    MtTriangle tri1(p0, p1_, p1);
    MtContact contact0;
    MtContact contact1;
    MtCollision::closest(tri0, pos, &contact0);
    MtCollision::closest(tri1, pos, &contact1);
    MtVector3 ret;
    if (contact0.distance > contact1.distance) {
        len = contact1.distance;
        ret = contact1.pos;
    } else {
        len = contact0.distance;
        ret = contact0.pos;
    }
    return ret;
}

bool nZone::ShapeInfoArea::distanceSqSub(const MtRay& ray, const MtVector3& p0, const MtVector3& p0_, const MtVector3& p1, const MtVector3& p1_, MtVector3& pos) const {
    MtTriangle tri0(p0, p0_, p1_);
    MtTriangle tri1(p0, p1_, p1);
    MtContact contact0;
    MtContact contact1;
    bool b0 = MtCollision::closest(tri0, ray, &contact0, nullptr);
    bool b1 = MtCollision::closest(tri1, ray, &contact1, nullptr);
    if (b0 || b1) {
        if (b0) {
            pos = contact0.pos;
        } else {
            pos = contact1.pos;
        }
        return true;
    }
    return false;
}

bool nZone::ShapeInfoArea::isConvex_Private() const {
    const MtTriangle BottomTriangle[4] = {
        MtTriangle(mVertex[1], mVertex[3], mVertex[2]),
        MtTriangle(mVertex[0], mVertex[2], mVertex[3]),
        MtTriangle(mVertex[1], mVertex[3], mVertex[0]),
        MtTriangle(mVertex[0], mVertex[2], mVertex[1]),
    };
    for (s32 i = 0; i < 4; ++i) {
        const u32 vid = MtCollision::getCoGIdFast(BottomTriangle[i], mVertex[i]);
        if (vid != MtCollisionUtil::TRI_VORONOI_EDGE01) {
            return false;
        }
    }
    return true;
}

void nZone::ShapeInfoArea::updateConcaveParam() {
    mFlgConvex = isConvex_Private();
    mConcaveStatus = CONCAVE_DEFAULT;
    if (mFlgConvex) {
        return;
    }
    
    const MtLineSegment ls03(mVertex[0], mVertex[3]);
    const MtLineSegment ls12(mVertex[1], mVertex[2]);
    f32 toi03_12;
    const f32 distSq03_12 = MtCollision::sqrDistance(ls03, ls12, &toi03_12, nullptr, 0.001f);
    if (distSq03_12 < 1.1920929e-7f) {
        mConcaveStatus = CONCAVE_CROSS_0312;
        mConcaveCrossPos = ls03.getPos(toi03_12);
        return;
    }
    
    const MtLineSegment ls01(mVertex[0], mVertex[1]);
    const MtLineSegment ls23(mVertex[2], mVertex[3]);
    f32 toi01_23;
    const f32 distSq01_23 = MtCollision::sqrDistance(ls01, ls23, &toi01_23, nullptr, 0.001f);
    if (distSq01_23 < 1.1920929e-7f) {
        mConcaveStatus = CONCAVE_CROSS_0123;
        mConcaveCrossPos = ls01.getPos(toi01_23);
        return;
    }
    
    static const u32 CheckVertexIndex13[2] = {1, 3};
    static const u32 CheckVertexIndex02[2] = {0, 2};
    const MtTriangle BottomTriangle[VERTEX_NUM] = {
        MtTriangle(mVertex[1], mVertex[3], mVertex[2]),
        MtTriangle(mVertex[0], mVertex[2], mVertex[3]),
        MtTriangle(mVertex[1], mVertex[3], mVertex[0]),
        MtTriangle(mVertex[0], mVertex[2], mVertex[1]),
    };
    
    for (u32 i = 0; i < sizeof(CheckVertexIndex13) / sizeof(*CheckVertexIndex13); ++i) {
        const MtTriangle& CheckTriangle = BottomTriangle[CheckVertexIndex13[i]];
        const u32 vid = MtCollision::getCoGIdFast(CheckTriangle, mVertex[CheckVertexIndex13[i]]);
        if (vid != MtCollisionUtil::TRI_VORONOI_EDGE01) {
            mConcaveStatus = CONCAVE_VERTEX_ROLL_INVERSE;
            break;
        }
    }
    if (mConcaveStatus != CONCAVE_VERTEX_ROLL_INVERSE) {
        return;
    }
    
    for (u32 i = 0; i < sizeof(CheckVertexIndex02) / sizeof(*CheckVertexIndex02); ++i) {
        const MtTriangle& CheckTriangle = BottomTriangle[CheckVertexIndex02[i]];
        const u32 vid = MtCollision::getCoGIdFast(CheckTriangle, mVertex[CheckVertexIndex02[i]]);
        if (vid == MtCollisionUtil::TRI_VORONOI_V2) {
            mConcaveStatus = CONCAVE_DEFAULT;
            return;
        }
    }
}

MtVector3 nZone::ShapeInfoArea::getSupport(const MtVector3& v) const {
    MtVector3 ret = mVertex[0];
    f32 MaxDot = v.innerProduct(ret);
    for (u32 i = 1; i < 4; i++) {
        const MtVector3 NowPos = mVertex[i];
        const f32 NowDot = v.innerProduct(NowPos);
        if (NowDot > MaxDot) {
            ret = NowPos;
            MaxDot = NowDot;
        }
    }
    const MtVector3 offsetY(0.0f, mHeight, 0.0f);
    for (u32 i = 0; i < 4; i++) {
        const MtVector3 NowPos = mVertex[i] + offsetY;
        const f32 NowDot = v.innerProduct(NowPos);
        if (NowDot > MaxDot) {
            ret = NowPos;
            MaxDot = NowDot;
        }
    }
    return ret;
}

MtObject* nZone::ShapeInfoAABB::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoAABB;
}

void* nZone::ShapeInfoAABB::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoAABB::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoAABB::DTI.mID);
}

void* nZone::ShapeInfoAABB::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

nZone::ShapeInfoAABB::ShapeInfoAABB() {
    mAABB.minpos = MtVector3(-50.0f, 0.0f, -50.0f);
    mAABB.maxpos = MtVector3(50.0f, 100.0f, 50.0f);
    mDecayY = 1.0f;
    mDecayZ = 1.0f;
    mIsEnableExtendedDecay = false;
}

nZone::ShapeInfoAABB::~ShapeInfoAABB() {
}

void nZone::ShapeInfoAABB::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsEnableExtendedDecay", &mIsEnableExtendedDecay, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDecayX", &mDecay, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDecayY", &mDecayY, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDecayZ", &mDecayZ, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "std::minpos", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex000), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex000), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "std::maxpos", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex111), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex111), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "v000", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex000), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex000), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "v100", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex100), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex100), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "v010", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex010), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex010), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "v110", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex110), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex110), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "v001", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex001), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex001), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "v101", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex101), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex101), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "v011", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex011), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex011), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "v111", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::getVertex111), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoAABB::setVertex111), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mAABB", &mAABB, 0u, 0u);
}

static auto ddon_emit_0x01b88890 __attribute__((used)) = &nZone::ShapeInfoAABB::getVertex000;

void nZone::ShapeInfoAABB::setVertex000(const MtVector3& v) {
    if (v.x > mAABB.maxpos.x) {
        mAABB.minpos.x = mAABB.maxpos.x + -0.001f;
    } else {
        mAABB.minpos.x = v.x;
    }
    if (v.y > mAABB.maxpos.y) {
        mAABB.minpos.y = mAABB.maxpos.y + -0.001f;
    } else {
        mAABB.minpos.y = v.y;
    }
    if (v.z > mAABB.maxpos.z) {
        mAABB.minpos.z = mAABB.maxpos.z + -0.001f;
    } else {
        mAABB.minpos.z = v.z;
    }
}

static auto ddon_emit_0x01b88920 __attribute__((used)) = &nZone::ShapeInfoAABB::getVertex111;

void nZone::ShapeInfoAABB::setVertex111(const MtVector3& v) {
    if (mAABB.minpos.x > v.x) {
        mAABB.maxpos.x = mAABB.minpos.x + 0.001f;
    } else {
        mAABB.maxpos.x = v.x;
    }
    if (mAABB.minpos.y > v.y) {
        mAABB.maxpos.y = mAABB.minpos.y + 0.001f;
    } else {
        mAABB.maxpos.y = v.y;
    }
    if (mAABB.minpos.z > v.z) {
        mAABB.maxpos.z = mAABB.minpos.z + 0.001f;
    } else {
        mAABB.maxpos.z = v.z;
    }
}

MtVector3 nZone::ShapeInfoAABB::getVertex100() const {
    return ::MtVector3(mAABB.maxpos.x, mAABB.minpos.y, mAABB.minpos.z);
}

void nZone::ShapeInfoAABB::setVertex100(const MtVector3& v) {
    if (mAABB.minpos.x > v.x) {
        mAABB.maxpos.x = mAABB.minpos.x + 0.001f;
    } else {
        mAABB.maxpos.x = v.x;
    }
    if (v.y > mAABB.maxpos.y) {
        mAABB.minpos.y = mAABB.maxpos.y + -0.001f;
    } else {
        mAABB.minpos.y = v.y;
    }
    if (v.z > mAABB.maxpos.z) {
        mAABB.minpos.z = mAABB.maxpos.z + -0.001f;
    } else {
        mAABB.minpos.z = v.z;
    }
}

MtVector3 nZone::ShapeInfoAABB::getVertex010() const {
    return ::MtVector3(mAABB.minpos.x, mAABB.maxpos.y, mAABB.minpos.z);
}

void nZone::ShapeInfoAABB::setVertex010(const MtVector3& v) {
    if (v.x > mAABB.maxpos.x) {
        mAABB.minpos.x = mAABB.maxpos.x + -0.001f;
    } else {
        mAABB.minpos.x = v.x;
    }
    if (mAABB.minpos.y > v.y) {
        mAABB.maxpos.y = mAABB.minpos.y + 0.001f;
    } else {
        mAABB.maxpos.y = v.y;
    }
    if (v.z > mAABB.maxpos.z) {
        mAABB.minpos.z = mAABB.maxpos.z + -0.001f;
    } else {
        mAABB.minpos.z = v.z;
    }
}

MtVector3 nZone::ShapeInfoAABB::getVertex110() const {
    return ::MtVector3(mAABB.maxpos.x, mAABB.maxpos.y, mAABB.minpos.z);
}

void nZone::ShapeInfoAABB::setVertex110(const MtVector3& v) {
    if (mAABB.minpos.x > v.x) {
        mAABB.maxpos.x = mAABB.minpos.x + 0.001f;
    } else {
        mAABB.maxpos.x = v.x;
    }
    if (mAABB.minpos.y > v.y) {
        mAABB.maxpos.y = mAABB.minpos.y + 0.001f;
    } else {
        mAABB.maxpos.y = v.y;
    }
    if (v.z > mAABB.maxpos.z) {
        mAABB.minpos.z = mAABB.maxpos.z + -0.001f;
    } else {
        mAABB.minpos.z = v.z;
    }
}

MtVector3 nZone::ShapeInfoAABB::getVertex001() const {
    return ::MtVector3(mAABB.minpos.x, mAABB.minpos.y, mAABB.maxpos.z);
}

void nZone::ShapeInfoAABB::setVertex001(const MtVector3& v) {
    if (v.x > mAABB.maxpos.x) {
        mAABB.minpos.x = mAABB.maxpos.x + -0.001f;
    } else {
        mAABB.minpos.x = v.x;
    }
    if (v.y > mAABB.maxpos.y) {
        mAABB.minpos.y = mAABB.maxpos.y + -0.001f;
    } else {
        mAABB.minpos.y = v.y;
    }
    if (mAABB.minpos.z > v.z) {
        mAABB.maxpos.z = mAABB.minpos.z + 0.001f;
    } else {
        mAABB.maxpos.z = v.z;
    }
}

MtVector3 nZone::ShapeInfoAABB::getVertex101() const {
    return ::MtVector3(mAABB.maxpos.x, mAABB.minpos.y, mAABB.maxpos.z);
}

void nZone::ShapeInfoAABB::setVertex101(const MtVector3& v) {
    if (mAABB.minpos.x > v.x) {
        mAABB.maxpos.x = mAABB.minpos.x + 0.001f;
    } else {
        mAABB.maxpos.x = v.x;
    }
    if (v.y > mAABB.maxpos.y) {
        mAABB.minpos.y = mAABB.maxpos.y + -0.001f;
    } else {
        mAABB.minpos.y = v.y;
    }
    if (mAABB.minpos.z > v.z) {
        mAABB.maxpos.z = mAABB.minpos.z + 0.001f;
    } else {
        mAABB.maxpos.z = v.z;
    }
}

MtVector3 nZone::ShapeInfoAABB::getVertex011() const {
    return ::MtVector3(mAABB.minpos.x, mAABB.maxpos.y, mAABB.maxpos.z);
}

void nZone::ShapeInfoAABB::setVertex011(const MtVector3& v) {
    if (v.x > mAABB.maxpos.x) {
        mAABB.minpos.x = mAABB.maxpos.x + -0.001f;
    } else {
        mAABB.minpos.x = v.x;
    }
    if (mAABB.minpos.y > v.y) {
        mAABB.maxpos.y = mAABB.minpos.y + 0.001f;
    } else {
        mAABB.maxpos.y = v.y;
    }
    if (mAABB.minpos.z > v.z) {
        mAABB.maxpos.z = mAABB.minpos.z + 0.001f;
    } else {
        mAABB.maxpos.z = v.z;
    }
}

bool nZone::ShapeInfoAABB::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    const nZone::ShapeInfoAABB& aabb = static_cast<const nZone::ShapeInfoAABB&>(copyShape);
    mAABB = aabb.mAABB;
    mDecayY = aabb.mDecayY;
    mDecayZ = aabb.mDecayZ;
    mIsEnableExtendedDecay = aabb.mIsEnableExtendedDecay;
    return true;
}

bool nZone::ShapeInfoAABB::isHit(const MtVector3& pos) const {
    if (mAABB.minpos.x > pos.x) {
        return false;
    } else {
        if (mAABB.minpos.z > pos.z) {
            return false;
        } else {
            if (pos.x > mAABB.maxpos.x) {
                return false;
            } else {
                if (pos.z > mAABB.maxpos.z) {
                    return false;
                } else {
                    if (mAABB.minpos.y > pos.y) {
                        return false;
                    } else {
                        return !(pos.y > mAABB.maxpos.y);
                    }
                }
            }
        }
    }
}

bool nZone::ShapeInfoAABB::isHitLineSegment(const MtLineSegment& ls) const {
    return ::MtCollision::intersect(mAABB, ls);
}

bool nZone::ShapeInfoAABB::isHitConvex(const MtGeomConvex& convex) const {
    return convex.isIntersect(mAABB);
}

bool nZone::ShapeInfoAABB::isIntersectAABB(const MtAABB& aabb) const {
    if (mAABB.minpos.x > aabb.maxpos.x) {
        return false;
    } else {
        if (aabb.minpos.x > mAABB.maxpos.x) {
            return false;
        } else {
            if (mAABB.minpos.z > aabb.maxpos.z) {
                return false;
            } else {
                if (aabb.minpos.z > mAABB.maxpos.z) {
                    return false;
                } else {
                    if (mAABB.minpos.y > aabb.maxpos.y) {
                        return false;
                    } else {
                        return !(aabb.minpos.y > mAABB.maxpos.y);
                    }
                }
            }
        }
    }
}

bool nZone::ShapeInfoAABB::getClosest(const MtVector3& pos, MtContact& contact) const {
    return ::MtCollision::closest(mAABB, pos, &contact);
}

void nZone::ShapeInfoAABB::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            r.read(static_cast<void*>(&mAABB), 32u);
            f32 t8 = r.readF32();
            mDecayY = t8;
            f32 t9 = r.readF32();
            mDecayZ = t9;
            u32 t10 = r.mSeekPt;
            u32 t11 = r.mBufsiz;
            if (t10 >= t11) {
                if (r.refill()) {
                    u32 t13 = r.mSeekPt;
                    u8* t14 = r.mBuffer;
                    u8 t15 = t14[r.mSeekPt];
                    r.mSeekPt = t13 + 1u;
                    mIsEnableExtendedDecay = t15 == 1;
                } else {
                    mIsEnableExtendedDecay = false;
                }
            } else {
                u8* t14 = r.mBuffer;
                u8 t15 = t14[r.mSeekPt];
                r.mSeekPt = t10 + 1u;
                mIsEnableExtendedDecay = t15 == 1;
            }
        } else {
            mIsNativeData = false;
            r.read(static_cast<void*>(&mAABB), 32u);
            f32 t8 = r.readF32();
            mDecayY = t8;
            f32 t9 = r.readF32();
            mDecayZ = t9;
            u32 t10 = r.mSeekPt;
            u32 t11 = r.mBufsiz;
            if (t10 >= t11) {
                if (r.refill()) {
                    u32 t13 = r.mSeekPt;
                    u8* t14 = r.mBuffer;
                    u8 t15 = t14[r.mSeekPt];
                    r.mSeekPt = t13 + 1u;
                    mIsEnableExtendedDecay = t15 == 1;
                } else {
                    mIsEnableExtendedDecay = false;
                }
            } else {
                u8* t14 = r.mBuffer;
                u8 t15 = t14[r.mSeekPt];
                r.mSeekPt = t10 + 1u;
                mIsEnableExtendedDecay = t15 == 1;
            }
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        r.read(static_cast<void*>(&mAABB), 32u);
        f32 t8 = r.readF32();
        mDecayY = t8;
        f32 t9 = r.readF32();
        mDecayZ = t9;
        u32 t10 = r.mSeekPt;
        u32 t11 = r.mBufsiz;
        if (t10 >= t11) {
            if (r.refill()) {
                u32 t13 = r.mSeekPt;
                u8* t14 = r.mBuffer;
                u8 t15 = t14[r.mSeekPt];
                r.mSeekPt = t13 + 1u;
                mIsEnableExtendedDecay = t15 == 1;
            } else {
                mIsEnableExtendedDecay = false;
            }
        } else {
            u8* t14 = r.mBuffer;
            u8 t15 = t14[r.mSeekPt];
            r.mSeekPt = t10 + 1u;
            mIsEnableExtendedDecay = t15 == 1;
        }
    }
}

void nZone::ShapeInfoAABB::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
        w.mSeekPt = w.mSeekPt + 1u;
        w.write(static_cast<const void*>(&mAABB), 32u);
        w.writeF32(mDecayY);
        w.writeF32(mDecayZ);
        bool t1 = mIsEnableExtendedDecay;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
        }
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t1);
        w.mSeekPt = w.mSeekPt + 1u;
    } else {
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
        w.mSeekPt = w.mSeekPt + 1u;
        w.write(static_cast<const void*>(&mAABB), 32u);
        w.writeF32(mDecayY);
        w.writeF32(mDecayZ);
        bool t1 = mIsEnableExtendedDecay;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
        }
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t1);
        w.mSeekPt = w.mSeekPt + 1u;
    }
}

bool nZone::ShapeInfoAABB::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoAABB::getAABB() const {
    return mAABB;
}

bool nZone::ShapeInfoAABB::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoAABB::getBoundingSphere() const {
    MtSphere sphere;
    sphere.pos = (mAABB.minpos + mAABB.maxpos) * 0.5f;
    sphere.r = (mAABB.maxpos - sphere.pos).length();
    return sphere;
}

MtVector3 nZone::ShapeInfoAABB::getCenterPos() const {
    return ::MtVector3(0.5f * (mAABB.minpos.x + mAABB.maxpos.x), 0.5f * (mAABB.minpos.y + mAABB.maxpos.y), 0.5f * (mAABB.minpos.z + mAABB.maxpos.z));
}

void nZone::ShapeInfoAABB::setCenterPos(const MtVector3& pos) {
    MtVector3 frame56(getCenterPos());
    const f32 t0 = pos.x;
    const f32 t1 = pos.y;
    f32 t2 = frame56.x;
    f32 t3 = frame56.y;
    const f32 t4 = pos.z;
    f32 t5 = frame56.z;
    f32 t6 = mAABB.minpos.x;
    mAABB.minpos.x = t6 + (t0 - t2);
    f32 t7 = mAABB.minpos.y;
    mAABB.minpos.y = t7 + (t1 - t3);
    f32 t8 = mAABB.minpos.z;
    mAABB.minpos.z = t8 + (t4 - t5);
    f32 t9 = mAABB.maxpos.x;
    mAABB.maxpos.x = t9 + (t0 - t2);
    f32 t10 = mAABB.maxpos.y;
    mAABB.maxpos.y = t10 + (t1 - t3);
    f32 t11 = mAABB.maxpos.z;
    mAABB.maxpos.z = t11 + (t4 - t5);
}

void nZone::ShapeInfoAABB::movePosition(const MtVector3& AddPos) {
    mAABB.minpos.x = AddPos.x + mAABB.minpos.x;
    mAABB.minpos.y = AddPos.y + mAABB.minpos.y;
    mAABB.minpos.z = AddPos.z + mAABB.minpos.z;
    mAABB.maxpos.x = AddPos.x + mAABB.maxpos.x;
    mAABB.maxpos.y = AddPos.y + mAABB.maxpos.y;
    mAABB.maxpos.z = AddPos.z + mAABB.maxpos.z;
}

void nZone::ShapeInfoAABB::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    const f32 t0 = AddPos.x;
    const f32 t1 = AddPos.y;
    const f32 t2 = mAABB.minpos.y;
    const f32 t3 = AddPos.z;
    const f32 t4 = mAABB.minpos.z;
    const f32 t5 = mAABB.maxpos.x;
    const f32 t6 = mAABB.maxpos.y;
    const f32 t7 = mAABB.maxpos.z;
    nZone::ShapeInfoAABB& MyOutputClass = static_cast<nZone::ShapeInfoAABB&>(OutputShape);
    MyOutputClass.mAABB.minpos.x = t0 + mAABB.minpos.x;
    MyOutputClass.mAABB.minpos.y = t1 + t2;
    MyOutputClass.mAABB.minpos.z = t3 + t4;
    MyOutputClass.mAABB.minpos.pad_ = 0.0f;
    MyOutputClass.mAABB.maxpos.x = t0 + t5;
    MyOutputClass.mAABB.maxpos.y = t1 + t6;
    MyOutputClass.mAABB.maxpos.z = t3 + t7;
    MyOutputClass.mAABB.maxpos.pad_ = 0.0f;
}

void nZone::ShapeInfoAABB::mulMatrix(const MtMatrix& MulMatrix) {
    const f32 t0 = mAABB.maxpos.x, t9 = mAABB.maxpos.y, t10 = mAABB.maxpos.z;
    const f32 t1 = (t0 + mAABB.minpos.x) * 0.5f;
    const f32 t2 = (t9 + mAABB.minpos.y) * 0.5f;
    const f32 t3 = (t10 + mAABB.minpos.z) * 0.5f;
    const MtVector4 t4 = MulMatrix.m[0], t11 = MulMatrix.m[1], t12 = MulMatrix.m[2], t13 = MulMatrix.m[3];
    const f32 t5 = t1 * t4.x + t2 * t11.x + t3 * t12.x + t13.x;
    const f32 t6 = t1 * t4.y + t2 * t11.y + t3 * t12.y + t13.y;
    const f32 t7 = t1 * t4.z + t2 * t11.z + t3 * t12.z + t13.z;
    const f32 t8 = t0 - t1, t14 = t9 - t2, t15 = t10 - t3;
    mAABB.minpos.x = t5 - t8;
    mAABB.minpos.y = t6 - t14;
    mAABB.minpos.z = t7 - t15;
    mAABB.minpos.pad_ = 0.0f;
    mAABB.maxpos.x = t8 + t5;
    mAABB.maxpos.y = t14 + t6;
    mAABB.maxpos.z = t15 + t7;
    mAABB.maxpos.pad_ = 0.0f;
}

void nZone::ShapeInfoAABB::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    const MtVector3 CenterPos = mAABB.getCenter();
    const MtVector3 CenterPosTransform = CenterPos.transform(MulMatrix);
    const MtVector3 Extent = mAABB.maxpos - CenterPos;
    nZone::ShapeInfoAABB& MyOutputClass = static_cast<nZone::ShapeInfoAABB&>(OutputShape);
    MyOutputClass.mAABB.maxpos = CenterPosTransform - Extent;
    MyOutputClass.mAABB.minpos = CenterPosTransform + Extent;
}

__attribute__((weak)) f32 nZone::ShapeInfoAABB::calcWeight(const MtVector3& pos) const {
    DDON_STUB("nZone::ShapeInfoAABB::calcWeight")
    return {};
}

MtObject* nZone::ShapeInfoOBB::MyDTI::newInstance() const {
    return new (16u) nZone::ShapeInfoOBB;
}

void* nZone::ShapeInfoOBB::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoOBB::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoOBB::DTI.mID);
}

void* nZone::ShapeInfoOBB::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

nZone::ShapeInfoOBB::ShapeInfoOBB() {
    mIsEnableExtendedDecay = false;
    mDecayY = 1.0f;
    mDecayZ = 1.0f;
    MtMatrix mat;
    mat.setTranslate(MtVector3(0.0f, 50.0f, 0.0f));
    mOBB = MtOBB(MtVector3(50.0f, 50.0f, 50.0f), mat);
}

nZone::ShapeInfoOBB::~ShapeInfoOBB() {
}

void nZone::ShapeInfoOBB::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsEnableExtendedDecay", &mIsEnableExtendedDecay, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDecayX", &mDecay, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDecayY", &mDecayY, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDecayZ", &mDecayZ, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "Height", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoOBB::getHeight), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoOBB::setHeight), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mOBB.extent", &mOBB.extent, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mOBB.coord", &mOBB.coord, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mOBB", &mOBB, 2u, 0u);
}

static auto ddon_emit_0x01b88d20 __attribute__((used)) = &nZone::ShapeInfoOBB::getHeight;

void nZone::ShapeInfoOBB::setHeight(f32 height) {
    if (height >= 0.0f) {
        MtVector3 axisY(mOBB.coord.m[1]);
        MtVector3 move = axisY * (height - mOBB.extent.y * 2.0f) * 0.5f;
        MtMatrix m = mOBB.coord;
        m.m[3] += MtVector4(move, 0.0f);
        mOBB.coord = m;
        mOBB.extent.y = height > 0.0f ? height * 0.5f : 0.0f;
    }
}

bool nZone::ShapeInfoOBB::copy(const nZone::ShapeInfoBase& copyShape) {
    const nZone::ShapeInfoOBB& obb = static_cast<const nZone::ShapeInfoOBB&>(copyShape);
    mDecay = obb.mDecay;
    mOBB.extent = obb.mOBB.extent;
    mOBB.coord = obb.mOBB.coord;
    mDecayY = obb.mDecayY;
    mDecayZ = obb.mDecayZ;
    mIsEnableExtendedDecay = obb.mIsEnableExtendedDecay;
    return true;
}

bool nZone::ShapeInfoOBB::isHit(const MtVector3& pos) const {
    return ::MtCollision::intersect(mOBB, pos);
}

bool nZone::ShapeInfoOBB::isHitLineSegment(const MtLineSegment& ls) const {
    return ::MtCollision::intersect(mOBB, ls);
}

bool nZone::ShapeInfoOBB::isHitConvex(const MtGeomConvex& convex) const {
    return convex.isIntersect(mOBB);
}

bool nZone::ShapeInfoOBB::isIntersectAABB(const MtAABB& aabb) const {
    return ::MtCollision::intersect(mOBB, aabb);
}

bool nZone::ShapeInfoOBB::getClosest(const MtVector3& pos, MtContact& contact) const {
    return ::MtCollision::closest(mOBB, pos, &contact);
}

void nZone::ShapeInfoOBB::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            r.read(static_cast<void*>(&mOBB), 80u);
            f32 t8 = r.readF32();
            mDecayY = t8;
            f32 t9 = r.readF32();
            mDecayZ = t9;
            u32 t10 = r.mSeekPt;
            u32 t11 = r.mBufsiz;
            if (t10 >= t11) {
                if (r.refill()) {
                    u32 t13 = r.mSeekPt;
                    u8* t14 = r.mBuffer;
                    u8 t15 = t14[r.mSeekPt];
                    r.mSeekPt = t13 + 1u;
                    mIsEnableExtendedDecay = t15 == 1;
                } else {
                    mIsEnableExtendedDecay = false;
                }
            } else {
                u8* t14 = r.mBuffer;
                u8 t15 = t14[r.mSeekPt];
                r.mSeekPt = t10 + 1u;
                mIsEnableExtendedDecay = t15 == 1;
            }
        } else {
            mIsNativeData = false;
            r.read(static_cast<void*>(&mOBB), 80u);
            f32 t8 = r.readF32();
            mDecayY = t8;
            f32 t9 = r.readF32();
            mDecayZ = t9;
            u32 t10 = r.mSeekPt;
            u32 t11 = r.mBufsiz;
            if (t10 >= t11) {
                if (r.refill()) {
                    u32 t13 = r.mSeekPt;
                    u8* t14 = r.mBuffer;
                    u8 t15 = t14[r.mSeekPt];
                    r.mSeekPt = t13 + 1u;
                    mIsEnableExtendedDecay = t15 == 1;
                } else {
                    mIsEnableExtendedDecay = false;
                }
            } else {
                u8* t14 = r.mBuffer;
                u8 t15 = t14[r.mSeekPt];
                r.mSeekPt = t10 + 1u;
                mIsEnableExtendedDecay = t15 == 1;
            }
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        r.read(static_cast<void*>(&mOBB), 80u);
        f32 t8 = r.readF32();
        mDecayY = t8;
        f32 t9 = r.readF32();
        mDecayZ = t9;
        u32 t10 = r.mSeekPt;
        u32 t11 = r.mBufsiz;
        if (t10 >= t11) {
            if (r.refill()) {
                u32 t13 = r.mSeekPt;
                u8* t14 = r.mBuffer;
                u8 t15 = t14[r.mSeekPt];
                r.mSeekPt = t13 + 1u;
                mIsEnableExtendedDecay = t15 == 1;
            } else {
                mIsEnableExtendedDecay = false;
            }
        } else {
            u8* t14 = r.mBuffer;
            u8 t15 = t14[r.mSeekPt];
            r.mSeekPt = t10 + 1u;
            mIsEnableExtendedDecay = t15 == 1;
        }
    }
}

void nZone::ShapeInfoOBB::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
        w.mSeekPt = w.mSeekPt + 1u;
        w.write(static_cast<const void*>(&mOBB), 80u);
        w.writeF32(mDecayY);
        w.writeF32(mDecayZ);
        bool t1 = mIsEnableExtendedDecay;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
        }
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t1);
        w.mSeekPt = w.mSeekPt + 1u;
    } else {
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
        w.mSeekPt = w.mSeekPt + 1u;
        w.write(static_cast<const void*>(&mOBB), 80u);
        w.writeF32(mDecayY);
        w.writeF32(mDecayZ);
        bool t1 = mIsEnableExtendedDecay;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
        }
        w.mBuffer[w.mSeekPt] = static_cast<u8>(t1);
        w.mSeekPt = w.mSeekPt + 1u;
    }
}

bool nZone::ShapeInfoOBB::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoOBB::getAABB() const {
    MtAABB aabb;
    mOBB.getBoundingAABB(aabb);
    return aabb;
}

bool nZone::ShapeInfoOBB::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoOBB::getBoundingSphere() const {
    MtSphere sphere;
    mOBB.getBoundingSphere(sphere);
    return sphere;
}

MtVector3 nZone::ShapeInfoOBB::getCenterPos() const {
    MtVector3 result;
    result.x = mOBB.coord.m[3].x;
    result.y = mOBB.coord.m[3].y;
    result.z = mOBB.coord.m[3].z;
    result.pad_ = 0.0f;
    return result;
}

void nZone::ShapeInfoOBB::setCenterPos(const MtVector3& pos) {
    mOBB.coord.m[3] += MtVector4(pos - getCenterPos(), 0.0f);
}

void nZone::ShapeInfoOBB::movePosition(const MtVector3& AddPos) {
    mOBB.coord.m[3] += MtVector4(AddPos, 0.0f);
}

void nZone::ShapeInfoOBB::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    nZone::ShapeInfoOBB& MyOutputClass = static_cast<nZone::ShapeInfoOBB&>(OutputShape);
    MyOutputClass.mOBB = mOBB + AddPos;
}

void nZone::ShapeInfoOBB::rotation(const MtMatrix& RotateMatrix) {
    const MtVector4 pos = mOBB.coord.m[3];
    mOBB = mOBB.transformFast(RotateMatrix);
    mOBB.coord.m[3] = pos;
}

void nZone::ShapeInfoOBB::rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const {
    ShapeInfoOBB& MyOutputClass = static_cast<ShapeInfoOBB&>(OutputShape);
    MyOutputClass.mOBB = mOBB.transformFast(RotateMatrix);
    MyOutputClass.mOBB.coord.m[3] = mOBB.coord.m[3];
}

void nZone::ShapeInfoOBB::mulMatrix(const MtMatrix& MulMatrix) {
    MtOBB frame120(mOBB.transform(MulMatrix));
    mOBB.extent.x = frame120.extent.x;
    mOBB.extent.y = frame120.extent.y;
    mOBB.extent.z = frame120.extent.z;
    mOBB.extent.pad_ = 0.0f;
    mOBB.coord.m[0].x = frame120.coord.m[0].x;
    mOBB.coord.m[0].y = frame120.coord.m[0].y;
    mOBB.coord.m[0].z = frame120.coord.m[0].z;
    mOBB.coord.m[0].w = frame120.coord.m[0].w;
    mOBB.coord.m[1] = frame120.coord.m[1];
    mOBB.coord.m[2] = frame120.coord.m[2];
    mOBB.coord.m[3] = frame120.coord.m[3];
}

void nZone::ShapeInfoOBB::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    MtOBB frame120(mOBB.transform(MulMatrix));
    nZone::ShapeInfoOBB& MyOutputClass = static_cast<nZone::ShapeInfoOBB&>(OutputShape);
    MyOutputClass.mOBB.extent.x = frame120.extent.x;
    MyOutputClass.mOBB.extent.y = frame120.extent.y;
    MyOutputClass.mOBB.extent.z = frame120.extent.z;
    MyOutputClass.mOBB.extent.pad_ = 0.0f;
    MyOutputClass.mOBB.coord.m[0].x = frame120.coord.m[0].x;
    MyOutputClass.mOBB.coord.m[0].y = frame120.coord.m[0].y;
    MyOutputClass.mOBB.coord.m[0].z = frame120.coord.m[0].z;
    MyOutputClass.mOBB.coord.m[0].w = frame120.coord.m[0].w;
    MyOutputClass.mOBB.coord.m[1] = frame120.coord.m[1];
    MyOutputClass.mOBB.coord.m[2] = frame120.coord.m[2];
    MyOutputClass.mOBB.coord.m[3] = frame120.coord.m[3];
}

f32 nZone::ShapeInfoOBB::calcWeight(const MtVector3& pos) const {
    if (!mIsEnableExtendedDecay && mDecay >= 1.0f) {
        f32 ret = isHit(pos) ? 1.0f : 0.0f;
        return ret;
    }
    MtOBB decayOBB = mOBB;
    if (mIsEnableExtendedDecay) {
        decayOBB.extent.x *= mDecay;
        decayOBB.extent.y *= mDecayY;
        decayOBB.extent.z *= mDecayZ;
    } else {
        decayOBB.extent *= mDecay;
    }
    MtVector3 decayOBBNearPos = MtVector3::Zero;
    f32 lenSqFromDecayOBB = MtCollision::sqrDistance(decayOBB, pos, decayOBBNearPos);
    if (lenSqFromDecayOBB <= 0.0f) {
        return 1.0f;
    }
    MtRay ray(decayOBBNearPos, (decayOBBNearPos - pos).normalize());
    MtContact obbContact;
    MtCollision::closest(mOBB, ray, &obbContact, nullptr);
    f32 lenSq = (obbContact.pos - decayOBBNearPos).lengthSq();
    if (lenSqFromDecayOBB >= lenSq) {
        return 0.0f;
    }
    const f32 lenToOBB = __builtin_sqrtf(lenSq);
    const f32 lenFromDecayOBB = __builtin_sqrtf(lenSqFromDecayOBB);
    const f32 ret = lenToOBB > 0.0f ? 1.0f - lenFromDecayOBB / lenToOBB : 0.0f;
    return ret;
}

MtObject* nZone::ShapeInfoSphere::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoSphere;
}

void* nZone::ShapeInfoSphere::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoSphere::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoSphere::DTI.mID);
}

void* nZone::ShapeInfoSphere::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

nZone::ShapeInfoSphere::ShapeInfoSphere() {
    mSphere.pos = MtFloat3A(0.0f, 50.0f, 0.0f);
    mSphere.r = 50.0f;
}

nZone::ShapeInfoSphere::~ShapeInfoSphere() {
}

void nZone::ShapeInfoSphere::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSphere", &mSphere, 0u, 0u);
}

bool nZone::ShapeInfoSphere::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    const nZone::ShapeInfoSphere& sphere = static_cast<const nZone::ShapeInfoSphere&>(copyShape);
    mSphere = sphere.mSphere;
    return true;
}

bool nZone::ShapeInfoSphere::isHit(const MtVector3& pos) const {
    return ::MtCollision::intersect(mSphere, pos);
}

bool nZone::ShapeInfoSphere::isHitLineSegment(const MtLineSegment& ls) const {
    return ::MtCollision::intersect(mSphere, ls);
}

bool nZone::ShapeInfoSphere::isHitConvex(const MtGeomConvex& convex) const {
    return convex.isIntersect(mSphere);
}

bool nZone::ShapeInfoSphere::isIntersectAABB(const MtAABB& aabb) const {
    return ::MtCollision::intersect(aabb, mSphere);
}

bool nZone::ShapeInfoSphere::getClosest(const MtVector3& pos, MtContact& contact) const {
    return ::MtCollision::closest(mSphere, pos, &contact);
}

void nZone::ShapeInfoSphere::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            r.read(static_cast<void*>(&mSphere), 16u);
        } else {
            mIsNativeData = false;
            r.read(static_cast<void*>(&mSphere), 16u);
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        r.read(static_cast<void*>(&mSphere), 16u);
    }
}

void nZone::ShapeInfoSphere::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.write(static_cast<const void*>(&mSphere), 16u);
}

bool nZone::ShapeInfoSphere::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoSphere::getAABB() const {
    return ::MtAABB(::MtVector3(mSphere.pos.x - mSphere.r, mSphere.pos.y - mSphere.r, mSphere.pos.z - mSphere.r), ::MtVector3(mSphere.r + mSphere.pos.x, mSphere.r + mSphere.pos.y, mSphere.r + mSphere.pos.z));
}

bool nZone::ShapeInfoSphere::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoSphere::getBoundingSphere() const {
    return mSphere;
}

MtVector3 nZone::ShapeInfoSphere::getCenterPos() const {
    MtVector3 result;
    result.x = mSphere.pos.x;
    result.y = mSphere.pos.y;
    result.z = mSphere.pos.z;
    result.pad_ = 0.0f;
    return result;
}

void nZone::ShapeInfoSphere::setCenterPos(const MtVector3& pos) {
    mSphere.pos.x = pos.x;
    mSphere.pos.y = pos.y;
    mSphere.pos.z = pos.z;
}

void nZone::ShapeInfoSphere::movePosition(const MtVector3& AddPos) {
    const f32 t0 = AddPos.y;
    const f32 t1 = AddPos.z;
    mSphere.pos.x = mSphere.pos.x + AddPos.x;
    mSphere.pos.y = mSphere.pos.y + t0;
    mSphere.pos.z = mSphere.pos.z + t1;
}

void nZone::ShapeInfoSphere::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    ShapeInfoSphere& MyOutputClass = static_cast<ShapeInfoSphere&>(OutputShape);
    MyOutputClass.mSphere = mSphere + AddPos;
}

__attribute__((weak)) void nZone::ShapeInfoSphere::mulMatrix(const MtMatrix& MulMatrix) {
    DDON_STUB("nZone::ShapeInfoSphere::mulMatrix")
    /* stub */
}

__attribute__((weak)) void nZone::ShapeInfoSphere::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    DDON_STUB("nZone::ShapeInfoSphere::mulMatrix")
    /* stub */
}

f32 nZone::ShapeInfoSphere::calcWeight(const MtVector3& pos) const {
    if (mDecay >= 1.0f) {
        if (!isHit(pos)) {
            return 0.0f;
        } else {
            return 1.0f;
        }
    } else {
        if (((((pos.x - mSphere.pos.x) * (pos.x - mSphere.pos.x)) + ((pos.y - mSphere.pos.y) * (pos.y - mSphere.pos.y))) + ((pos.z - mSphere.pos.z) * (pos.z - mSphere.pos.z))) >= (mSphere.r * mSphere.r)) {
            return 0.0f;
        } else {
            if (((mDecay * mSphere.r) * (mDecay * mSphere.r)) >= ((((pos.x - mSphere.pos.x) * (pos.x - mSphere.pos.x)) + ((pos.y - mSphere.pos.y) * (pos.y - mSphere.pos.y))) + ((pos.z - mSphere.pos.z) * (pos.z - mSphere.pos.z)))) {
                return 1.0f;
            } else {
                return 1.0f - ((::__builtin_sqrtf((((pos.x - mSphere.pos.x) * (pos.x - mSphere.pos.x)) + ((pos.y - mSphere.pos.y) * (pos.y - mSphere.pos.y))) + ((pos.z - mSphere.pos.z) * (pos.z - mSphere.pos.z))) - ::__builtin_sqrtf((mDecay * mSphere.r) * (mDecay * mSphere.r))) / (::__builtin_sqrtf(mSphere.r * mSphere.r) - ::__builtin_sqrtf((mDecay * mSphere.r) * (mDecay * mSphere.r))));
            }
        }
    }
}

MtObject* nZone::ShapeInfoCapsule::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoCapsule;
}

void* nZone::ShapeInfoCapsule::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoCapsule::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoCapsule::DTI.mID);
}

nZone::ShapeInfoCapsule::ShapeInfoCapsule() {
    mCapsule.p0 = MtVector3(-50.0f, 50.0f, 0.0f);
    mCapsule.p1 = MtVector3(50.0f, 50.0f, 0.0f);
    mCapsule.r = 50.0f;
}

nZone::ShapeInfoCapsule::~ShapeInfoCapsule() {
}

void nZone::ShapeInfoCapsule::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Position0", &mCapsule.p0, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Position1", &mCapsule.p1, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Radius", &mCapsule.r, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mCapsule", &mCapsule, 0u, 0u);
}

bool nZone::ShapeInfoCapsule::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    const nZone::ShapeInfoCapsule& capsule = static_cast<const nZone::ShapeInfoCapsule&>(copyShape);
    mCapsule.p0.x = capsule.mCapsule.p0.x;
    mCapsule.p0.y = capsule.mCapsule.p0.y;
    mCapsule.p0.z = capsule.mCapsule.p0.z;
    mCapsule.p0.pad_ = 0.0f;
    mCapsule.p1.x = capsule.mCapsule.p1.x;
    mCapsule.p1.y = capsule.mCapsule.p1.y;
    mCapsule.p1.z = capsule.mCapsule.p1.z;
    mCapsule.p1.pad_ = 0.0f;
    mCapsule.r = capsule.mCapsule.r;
    return true;
}

bool nZone::ShapeInfoCapsule::isHit(const MtVector3& pos) const {
    return ::MtCollision::intersect(mCapsule, pos);
}

bool nZone::ShapeInfoCapsule::isHitLineSegment(const MtLineSegment& ls) const {
    return ::MtCollision::intersect(mCapsule, ls);
}

bool nZone::ShapeInfoCapsule::isHitConvex(const MtGeomConvex& convex) const {
    return convex.isIntersect(mCapsule);
}

bool nZone::ShapeInfoCapsule::isIntersectAABB(const MtAABB& aabb) const {
    return ::MtCollision::intersect(mCapsule, aabb);
}

bool nZone::ShapeInfoCapsule::getClosest(const MtVector3& pos, MtContact& contact) const {
    return ::MtCollision::closest(mCapsule, pos, &contact);
}

void nZone::ShapeInfoCapsule::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            r.read(static_cast<void*>(&mCapsule), 48u);
        } else {
            mIsNativeData = false;
            r.read(static_cast<void*>(&mCapsule), 48u);
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        r.read(static_cast<void*>(&mCapsule), 48u);
    }
}

void nZone::ShapeInfoCapsule::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.write(static_cast<const void*>(&mCapsule), 48u);
}

bool nZone::ShapeInfoCapsule::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoCapsule::getAABB() const {
    MtAABB aabb;
    mCapsule.getBoundingAABB(aabb);
    return aabb;
}

bool nZone::ShapeInfoCapsule::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoCapsule::getBoundingSphere() const {
    MtSphere sphere;
    mCapsule.getBoundingSphere(sphere);
    return sphere;
}

MtVector3 nZone::ShapeInfoCapsule::getCenterPos() const {
    const MtVector3 CapsuleAxisVector = mCapsule.p1 - mCapsule.p0;
    const MtVector3 Half4(0.5f, 0.5f, 0.5f);
    const MtVector3 CapsuleCenter = MtCollisionUtil::calcVec3MAdd(CapsuleAxisVector, Half4, mCapsule.p0);
    return CapsuleCenter;
}

void nZone::ShapeInfoCapsule::setCenterPos(const MtVector3& pos) {
    const MtVector3 CapsuleCenter = ShapeInfoCapsule::getCenterPos();
    const MtVector3 MoveVec = pos - CapsuleCenter;
    mCapsule += MoveVec;
}

void nZone::ShapeInfoCapsule::movePosition(const MtVector3& AddPos) {
    mCapsule.p0.x = AddPos.x + mCapsule.p0.x;
    mCapsule.p0.y = AddPos.y + mCapsule.p0.y;
    mCapsule.p0.z = AddPos.z + mCapsule.p0.z;
    mCapsule.p1.x = AddPos.x + mCapsule.p1.x;
    mCapsule.p1.y = AddPos.y + mCapsule.p1.y;
    mCapsule.p1.z = AddPos.z + mCapsule.p1.z;
}

void nZone::ShapeInfoCapsule::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    const f32 t0 = AddPos.x;
    const f32 t1 = AddPos.y;
    const f32 t2 = mCapsule.p0.y;
    const f32 t3 = AddPos.z;
    const f32 t4 = mCapsule.p0.z;
    const f32 t5 = mCapsule.p1.x;
    const f32 t6 = mCapsule.p1.y;
    const f32 t7 = mCapsule.p1.z;
    const f32 t8 = mCapsule.r;
    nZone::ShapeInfoCapsule& MyOutputClass = static_cast<nZone::ShapeInfoCapsule&>(OutputShape);
    MyOutputClass.mCapsule.p0.x = t0 + mCapsule.p0.x;
    MyOutputClass.mCapsule.p0.y = t1 + t2;
    MyOutputClass.mCapsule.p0.z = t3 + t4;
    MyOutputClass.mCapsule.p0.pad_ = 0.0f;
    MyOutputClass.mCapsule.p1.x = t0 + t5;
    MyOutputClass.mCapsule.p1.y = t1 + t6;
    MyOutputClass.mCapsule.p1.z = t3 + t7;
    MyOutputClass.mCapsule.p1.pad_ = 0.0f;
    MyOutputClass.mCapsule.r = t8;
}

void nZone::ShapeInfoCapsule::rotation(const MtMatrix& RotateMatrix) {
    const MtVector3 center(getCenterPos());
    f32 t0 = mCapsule.p0.x;
    f32 t1 = mCapsule.p0.y;
    const f32 t2 = center.x;
    const f32 t3 = center.y;
    f32 t4 = mCapsule.p0.z;
    const f32 t5 = center.z;
    const f32 t6 = RotateMatrix.m[0].x;
    const f32 t7 = RotateMatrix.m[1].x;
    const f32 t8 = RotateMatrix.m[2].x;
    const f32 t9 = RotateMatrix.m[0].y;
    const f32 t10 = RotateMatrix.m[1].y;
    const f32 t11 = RotateMatrix.m[2].y;
    const f32 t12 = RotateMatrix.m[0].z;
    const f32 t13 = RotateMatrix.m[1].z;
    const f32 t14 = RotateMatrix.m[2].z;
    mCapsule.p0.x = t2 + (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    mCapsule.p0.y = t3 + (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    mCapsule.p0.z = t5 + (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    mCapsule.p0.pad_ = 0.0f;
    mCapsule.p1.x = t2 - (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    mCapsule.p1.y = t3 - (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    mCapsule.p1.z = t5 - (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    mCapsule.p1.pad_ = 0.0f;
}

void nZone::ShapeInfoCapsule::rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const {
    const MtVector3 center(getCenterPos());
    const f32 t0 = mCapsule.p0.x;
    const f32 t1 = mCapsule.p0.y;
    const f32 t2 = center.x;
    const f32 t3 = center.y;
    const f32 t4 = mCapsule.p0.z;
    const f32 t5 = center.z;
    const f32 t6 = RotateMatrix.m[0].x;
    const f32 t7 = RotateMatrix.m[1].x;
    const f32 t8 = RotateMatrix.m[2].x;
    const f32 t9 = RotateMatrix.m[0].y;
    const f32 t10 = RotateMatrix.m[1].y;
    const f32 t11 = RotateMatrix.m[2].y;
    const f32 t12 = RotateMatrix.m[0].z;
    const f32 t13 = RotateMatrix.m[1].z;
    const f32 t14 = RotateMatrix.m[2].z;
    nZone::ShapeInfoCapsule& MyOutputClass = static_cast<nZone::ShapeInfoCapsule&>(OutputShape);
    MyOutputClass.mCapsule.p0.x = t2 + (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    MyOutputClass.mCapsule.p0.y = t3 + (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    MyOutputClass.mCapsule.p0.z = t5 + (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    MyOutputClass.mCapsule.p0.pad_ = 0.0f;
    MyOutputClass.mCapsule.p1.x = t2 - (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    MyOutputClass.mCapsule.p1.y = t3 - (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    MyOutputClass.mCapsule.p1.z = t5 - (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    MyOutputClass.mCapsule.p1.pad_ = 0.0f;
    const f32 t15 = mCapsule.r;
    MyOutputClass.mCapsule.r = t15;
}

void nZone::ShapeInfoCapsule::mulMatrix(const MtMatrix& MulMatrix) {
    MtCapsule frame88(mCapsule.transform(MulMatrix));
    mCapsule.p0.x = frame88.p0.x;
    mCapsule.p0.y = frame88.p0.y;
    mCapsule.p0.z = frame88.p0.z;
    mCapsule.p0.pad_ = 0.0f;
    mCapsule.p1.x = frame88.p1.x;
    mCapsule.p1.y = frame88.p1.y;
    mCapsule.p1.z = frame88.p1.z;
    mCapsule.p1.pad_ = 0.0f;
    mCapsule.r = frame88.r;
}

void nZone::ShapeInfoCapsule::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    MtCapsule frame88(mCapsule.transform(MulMatrix));
    nZone::ShapeInfoCapsule& MyOutputClass = static_cast<nZone::ShapeInfoCapsule&>(OutputShape);
    MyOutputClass.mCapsule.p0.x = frame88.p0.x;
    MyOutputClass.mCapsule.p0.y = frame88.p0.y;
    MyOutputClass.mCapsule.p0.z = frame88.p0.z;
    MyOutputClass.mCapsule.p0.pad_ = 0.0f;
    MyOutputClass.mCapsule.p1.x = frame88.p1.x;
    MyOutputClass.mCapsule.p1.y = frame88.p1.y;
    MyOutputClass.mCapsule.p1.z = frame88.p1.z;
    MyOutputClass.mCapsule.p1.pad_ = 0.0f;
    MyOutputClass.mCapsule.r = frame88.r;
}

f32 nZone::ShapeInfoCapsule::calcWeight(const MtVector3& pos) const {
    if (mDecay >= 1.0f) {
        if (!isHit(pos)) {
            return 0.0f;
        } else {
            return 1.0f;
        }
    } else {
        const f32 lenSq = ::MtCollision::sqrDistance(reinterpret_cast<const MtLineSegment&>(mCapsule), pos, static_cast<f32*>(nullptr));
        const f32 radius = mCapsule.r;
        if (lenSq >= (radius * radius)) {
            return 0.0f;
        } else {
            if (((radius * mDecay) * (radius * mDecay)) >= lenSq) {
                return 1.0f;
            } else {
                return 1.0f - ((::__builtin_sqrtf(lenSq) - (radius * mDecay)) / (radius - (radius * mDecay)));
            }
        }
    }
}

MtObject* nZone::ShapeInfoCylinder::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoCylinder;
}

void* nZone::ShapeInfoCylinder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoCylinder::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoCylinder::DTI.mID);
}

void* nZone::ShapeInfoCylinder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

nZone::ShapeInfoCylinder::ShapeInfoCylinder() {
    mCylinder.p0.x = 0.0f;
    mCylinder.p0.y = 100.0f;
    memset(&mCylinder.p1, 0, sizeof(mCylinder.p1));
    mCylinder.p0.z = 0.0f;
    mCylinder.p0.pad_ = 0.0f;
    mCylinder.r = 50.0f;
}

nZone::ShapeInfoCylinder::~ShapeInfoCylinder() {
}

void nZone::ShapeInfoCylinder::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Position0", &mCylinder.p0, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Position1", &mCylinder.p1, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Radius", &mCylinder.r, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mCylinder", &mCylinder, 0u, 0u);
}

bool nZone::ShapeInfoCylinder::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    const nZone::ShapeInfoCylinder& cylinder = static_cast<const nZone::ShapeInfoCylinder&>(copyShape);
    mCylinder.p0.x = cylinder.mCylinder.p0.x;
    mCylinder.p0.y = cylinder.mCylinder.p0.y;
    mCylinder.p0.z = cylinder.mCylinder.p0.z;
    mCylinder.p0.pad_ = 0.0f;
    mCylinder.p1.x = cylinder.mCylinder.p1.x;
    mCylinder.p1.y = cylinder.mCylinder.p1.y;
    mCylinder.p1.z = cylinder.mCylinder.p1.z;
    mCylinder.p1.pad_ = 0.0f;
    mCylinder.r = cylinder.mCylinder.r;
    return true;
}

bool nZone::ShapeInfoCylinder::isHit(const MtVector3& pos) const {
    return ::MtCollision::intersect(mCylinder, pos);
}

bool nZone::ShapeInfoCylinder::isHitLineSegment(const MtLineSegment& ls) const {
    return ::MtCollision::intersect(mCylinder, ls);
}

bool nZone::ShapeInfoCylinder::isHitConvex(const MtGeomConvex& convex) const {
    return convex.isIntersect(mCylinder);
}

bool nZone::ShapeInfoCylinder::isIntersectAABB(const MtAABB& aabb) const {
    return ::MtCollision::intersect(mCylinder, aabb);
}

bool nZone::ShapeInfoCylinder::getClosest(const MtVector3& pos, MtContact& contact) const {
    const MtCylinder* t0 = &mCylinder;
    alignas(MtContact) unsigned char t1[sizeof(MtContact)];
    MtContact& t2 = *reinterpret_cast<MtContact*>(t1);
    new (&t2.pos) MtVector3();
    new (&t2.normal) MtVector3();
    t2.distance = 3.40282347e+38f;
    t2.toi = 0.0f;
    t2.bFind = false;
    const bool ret = MtCollision::closest(*t0, pos, t2);
    contact = t2;
    return ret;
}

void nZone::ShapeInfoCylinder::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            r.read(static_cast<void*>(&mCylinder), 48u);
        } else {
            mIsNativeData = false;
            r.read(static_cast<void*>(&mCylinder), 48u);
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        r.read(static_cast<void*>(&mCylinder), 48u);
    }
}

void nZone::ShapeInfoCylinder::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.write(static_cast<const void*>(&mCylinder), 48u);
}

bool nZone::ShapeInfoCylinder::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoCylinder::getAABB() const {
    MtAABB aabb;
    mCylinder.getBoundingAABB(aabb);
    return aabb;
}

bool nZone::ShapeInfoCylinder::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoCylinder::getBoundingSphere() const {
    MtSphere sphere;
    mCylinder.getBoundingSphere(sphere);
    return sphere;
}

MtVector3 nZone::ShapeInfoCylinder::getCenterPos() const {
    const MtVector3 CylinderAxisVector = mCylinder.p1 - mCylinder.p0;
    const MtVector3 Half4(0.5f, 0.5f, 0.5f);
    const MtVector3 CylinderCenter = MtCollisionUtil::calcVec3MAdd(CylinderAxisVector, Half4, mCylinder.p0);
    return CylinderCenter;
}

void nZone::ShapeInfoCylinder::setCenterPos(const MtVector3& pos) {
    const MtVector3 CylinderCenter = ShapeInfoCylinder::getCenterPos();
    const MtVector3 MoveVec = pos - CylinderCenter;
    mCylinder += MoveVec;
}

void nZone::ShapeInfoCylinder::movePosition(const MtVector3& AddPos) {
    const f32 t0 = AddPos.y;
    const f32 t1 = AddPos.z;
    mCylinder.p0.x = AddPos.x + mCylinder.p0.x;
    mCylinder.p0.y = t0 + mCylinder.p0.y;
    mCylinder.p0.z = t1 + mCylinder.p0.z;
    mCylinder.p0.pad_ = 0.0f;
    const f32 t2 = AddPos.y;
    const f32 t3 = AddPos.z;
    mCylinder.p1.x = AddPos.x + mCylinder.p1.x;
    mCylinder.p1.y = t2 + mCylinder.p1.y;
    mCylinder.p1.z = t3 + mCylinder.p1.z;
    mCylinder.p1.pad_ = 0.0f;
}

void nZone::ShapeInfoCylinder::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    const f32 t0 = AddPos.x;
    const f32 t1 = AddPos.y;
    const f32 t2 = mCylinder.p0.y;
    const f32 t3 = AddPos.z;
    const f32 t4 = mCylinder.p0.z;
    const f32 t5 = mCylinder.p1.x;
    const f32 t6 = mCylinder.p1.y;
    const f32 t7 = mCylinder.p1.z;
    const f32 t8 = mCylinder.r;
    nZone::ShapeInfoCylinder& MyOutputClass = static_cast<nZone::ShapeInfoCylinder&>(OutputShape);
    MyOutputClass.mCylinder.p0.x = t0 + mCylinder.p0.x;
    MyOutputClass.mCylinder.p0.y = t1 + t2;
    MyOutputClass.mCylinder.p0.z = t3 + t4;
    MyOutputClass.mCylinder.p0.pad_ = 0.0f;
    MyOutputClass.mCylinder.p1.x = t0 + t5;
    MyOutputClass.mCylinder.p1.y = t1 + t6;
    MyOutputClass.mCylinder.p1.z = t3 + t7;
    MyOutputClass.mCylinder.p1.pad_ = 0.0f;
    MyOutputClass.mCylinder.r = t8;
}

void nZone::ShapeInfoCylinder::rotation(const MtMatrix& RotateMatrix) {
    const MtVector3 center(getCenterPos());
    f32 t0 = mCylinder.p0.x;
    f32 t1 = mCylinder.p0.y;
    const f32 t2 = center.x;
    const f32 t3 = center.y;
    f32 t4 = mCylinder.p0.z;
    const f32 t5 = center.z;
    const f32 t6 = RotateMatrix.m[0].x;
    const f32 t7 = RotateMatrix.m[1].x;
    const f32 t8 = RotateMatrix.m[2].x;
    const f32 t9 = RotateMatrix.m[0].y;
    const f32 t10 = RotateMatrix.m[1].y;
    const f32 t11 = RotateMatrix.m[2].y;
    const f32 t12 = RotateMatrix.m[0].z;
    const f32 t13 = RotateMatrix.m[1].z;
    const f32 t14 = RotateMatrix.m[2].z;
    mCylinder.p0.x = t2 + (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    mCylinder.p0.y = t3 + (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    mCylinder.p0.z = t5 + (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    mCylinder.p0.pad_ = 0.0f;
    mCylinder.p1.x = t2 - (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    mCylinder.p1.y = t3 - (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    mCylinder.p1.z = t5 - (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    mCylinder.p1.pad_ = 0.0f;
}

void nZone::ShapeInfoCylinder::rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const {
    const MtVector3 center(getCenterPos());
    const f32 t0 = mCylinder.p0.x;
    const f32 t1 = mCylinder.p0.y;
    const f32 t2 = center.x;
    const f32 t3 = center.y;
    const f32 t4 = mCylinder.p0.z;
    const f32 t5 = center.z;
    const f32 t6 = RotateMatrix.m[0].x;
    const f32 t7 = RotateMatrix.m[1].x;
    const f32 t8 = RotateMatrix.m[2].x;
    const f32 t9 = RotateMatrix.m[0].y;
    const f32 t10 = RotateMatrix.m[1].y;
    const f32 t11 = RotateMatrix.m[2].y;
    const f32 t12 = RotateMatrix.m[0].z;
    const f32 t13 = RotateMatrix.m[1].z;
    const f32 t14 = RotateMatrix.m[2].z;
    nZone::ShapeInfoCylinder& MyOutputClass = static_cast<nZone::ShapeInfoCylinder&>(OutputShape);
    MyOutputClass.mCylinder.p0.x = t2 + (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    MyOutputClass.mCylinder.p0.y = t3 + (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    MyOutputClass.mCylinder.p0.z = t5 + (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    MyOutputClass.mCylinder.p0.pad_ = 0.0f;
    MyOutputClass.mCylinder.p1.x = t2 - (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    MyOutputClass.mCylinder.p1.y = t3 - (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    MyOutputClass.mCylinder.p1.z = t5 - (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    MyOutputClass.mCylinder.p1.pad_ = 0.0f;
    const f32 t15 = mCylinder.r;
    MyOutputClass.mCylinder.r = t15;
}

__attribute__((weak)) void nZone::ShapeInfoCylinder::mulMatrix(const MtMatrix& MulMatrix) {
    DDON_STUB("nZone::ShapeInfoCylinder::mulMatrix")
    /* stub */
}

__attribute__((weak)) void nZone::ShapeInfoCylinder::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    DDON_STUB("nZone::ShapeInfoCylinder::mulMatrix")
    /* stub */
}

f32 nZone::ShapeInfoCylinder::calcWeight(const MtVector3& pos) const {
    if (!(mDecay >= 1.0f)) {
        MtLineSegment ls(mCylinder.p0, mCylinder.p1);
        f32 lenSq = MtCollision::sqrDistance(ls, pos, nullptr);
        f32 radiusSq = mCylinder.r * mCylinder.r;
        if (!(lenSq >= radiusSq)) {
            f32 decayRadiusSq = mCylinder.r * mDecay;
            decayRadiusSq *= decayRadiusSq;
            if (lenSq <= decayRadiusSq) {
                return 1.0f;
            }
            lenSq = __builtin_sqrtf(lenSq);
            decayRadiusSq = __builtin_sqrtf(decayRadiusSq);
            radiusSq = __builtin_sqrtf(radiusSq);
            const f32 ret = 1.0f - (lenSq - decayRadiusSq) / (radiusSq - decayRadiusSq);
            return ret;
        }
        return 0.0f;
    }
    f32 ret = isHit(pos) ? 1.0f : 0.0f;
    return ret;
}

MtObject* nZone::ShapeInfoCone::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoCone;
}

void* nZone::ShapeInfoCone::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoCone::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoCone::DTI.mID);
}

void* nZone::ShapeInfoCone::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

nZone::ShapeInfoCone::ShapeInfoCone() {
    mDecay = 1.0f;
    mIsNativeData = false;
    mPos.x = ::MtVector3::Zero.x;
    mPos.y = ::MtVector3::Zero.y;
    mPos.z = ::MtVector3::Zero.z;
    mPos.pad_ = 0.0f;
    mHeight = 100.0f;
    mTopRadius = 100.0f;
    mBottomRadius = 50.0f;
}

nZone::ShapeInfoCone::~ShapeInfoCone() {
}

void nZone::ShapeInfoCone::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "mHeight", reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoCone::getHeight), reinterpret_cast<MT_MFUNC>(&::nZone::ShapeInfoCone::setHeight), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mTopRadius", &mTopRadius, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBottomRadius", &mBottomRadius, 0u, 0u);
}

static auto ddon_emit_0x01b88d70 __attribute__((used)) = &nZone::ShapeInfoCone::getHeight;

static auto ddon_emit_0x01b88d80 __attribute__((used)) = &nZone::ShapeInfoCone::setHeight;

bool nZone::ShapeInfoCone::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    mPos.x = static_cast<const nZone::ShapeInfoCone&>(copyShape).mPos.x;
    mPos.y = static_cast<const nZone::ShapeInfoCone&>(copyShape).mPos.y;
    mPos.z = static_cast<const nZone::ShapeInfoCone&>(copyShape).mPos.z;
    mPos.pad_ = 0.0f;
    mHeight = static_cast<const nZone::ShapeInfoCone&>(copyShape).mHeight;
    mTopRadius = static_cast<const nZone::ShapeInfoCone&>(copyShape).mTopRadius;
    mBottomRadius = static_cast<const nZone::ShapeInfoCone&>(copyShape).mBottomRadius;
    return true;
}

void nZone::ShapeInfoCone::applyWorldOffset(const MtVector3& offset) {
    mPos.x = offset.x + mPos.x;
    mPos.y = offset.y + mPos.y;
    mPos.z = offset.z + mPos.z;
}

bool nZone::ShapeInfoCone::isHit(const MtVector3& pos) const {
    if (mPos.y > pos.y) {
        return false;
    } else {
        if (pos.y > (mPos.y + mHeight)) {
            return false;
        } else {
            if (((0.0f + ((pos.x - mPos.x) * (pos.x - mPos.x))) + ((pos.z - mPos.z) * (pos.z - mPos.z))) > ((!(mBottomRadius > mTopRadius) ? mTopRadius : mBottomRadius) * (!(mBottomRadius > mTopRadius) ? mTopRadius : mBottomRadius))) {
                return false;
            } else {
                if (1.1920929e-7f >= mHeight) {
                    return true;
                } else {
                    return ((mBottomRadius + ((mTopRadius - mBottomRadius) * ((pos.y - mPos.y) / mHeight))) * (mBottomRadius + ((mTopRadius - mBottomRadius) * ((pos.y - mPos.y) / mHeight)))) >= ((0.0f + ((pos.x - mPos.x) * (pos.x - mPos.x))) + ((pos.z - mPos.z) * (pos.z - mPos.z)));
                }
            }
        }
    }
}

bool nZone::ShapeInfoCone::isHitLineSegment(const MtLineSegment& ls) const {
    return false;
}

bool nZone::ShapeInfoCone::isHitConvex(const MtGeomConvex& convex) const {
    return false;
}

bool nZone::ShapeInfoCone::isIntersectAABB(const MtAABB& aabb) const {
    MtAABB myAABB(getAABB());
    if (myAABB.minpos.x > aabb.maxpos.x) {
        return false;
    } else {
        if (aabb.minpos.x > myAABB.maxpos.x) {
            return false;
        } else {
            if (myAABB.minpos.z > aabb.maxpos.z) {
                return false;
            } else {
                if (aabb.minpos.z > myAABB.maxpos.z) {
                    return false;
                } else {
                    if (myAABB.minpos.y > aabb.maxpos.y) {
                        return false;
                    } else {
                        return !(aabb.minpos.y > myAABB.maxpos.y);
                    }
                }
            }
        }
    }
}

bool nZone::ShapeInfoCone::getClosest(const MtVector3& pos, MtContact& contact) const {
    const f32 MinY = mPos.y;
    const f32 MaxY = mPos.y + mHeight;
    const bool FlgOnTop = pos.y > MaxY;
    const bool FlgUnderBottom = pos.y < MinY;
    if (!FlgOnTop && !FlgUnderBottom) {
        const MtVector3 DirBottom2Pos = pos - mPos;
        const MtVector3 DirAxis2PosXZ(DirBottom2Pos.x, 0.0f, DirBottom2Pos.z);
        const MtVector3 DirAxis2PosXZ_N = DirAxis2PosXZ.normalize();
        const f32 DirAxis2PosXZ_Len = DirAxis2PosXZ.length();
        const f32 RateAxis = DirBottom2Pos.y / mHeight;
        const f32 PosFlatRadius = mBottomRadius + RateAxis * (mTopRadius - mBottomRadius);
        const f32 Pos2SideSurfaceDistance = DirAxis2PosXZ_Len - PosFlatRadius;
        const MtVector3 SideSurfacePos = pos - DirAxis2PosXZ_N * Pos2SideSurfaceDistance;
        if (DirAxis2PosXZ_Len > PosFlatRadius) {
            const MtVector3 normal = pos - SideSurfacePos;
            const MtVector3 normalN = normal.normalize();
            contact.initialize(SideSurfacePos, normalN, Pos2SideSurfaceDistance, 0.0f, false);
            return false;
        }
        const f32 MinRadius = std::min(mBottomRadius, mTopRadius);
        f32 DistUpDown;
        MtVector3 UpDownSurfacePos;
        MtVector3 NearestPos;
        f32 Distance;
        if (DirAxis2PosXZ_Len > MinRadius) {
            MtLine CheckPosLine;
            CheckPosLine.initialize2(pos, -MtVector3::AxisY);
            MtLine CheckConeLine;
            CheckConeLine.initialize(mPos + DirAxis2PosXZ_N * mBottomRadius, SideSurfacePos);
            f32 t0;
            MtCollision::sqrDistance(CheckPosLine, CheckConeLine, &t0, nullptr, 0.001f);
            if (t0 > 0.0f) {
                const f32 DistUp = MaxY - pos.y;
                if (DistUp > t0) {
                    DistUpDown = -t0;
                    UpDownSurfacePos = CheckPosLine.from + CheckPosLine.dir * t0;
                } else {
                    DistUpDown = -DistUp;
                    UpDownSurfacePos = MtVector3(pos.x, MaxY, pos.z);
                }
            } else {
                const f32 DistDown = MinY - pos.y;
                if (t0 > DistDown) {
                    DistUpDown = t0;
                    UpDownSurfacePos = CheckPosLine.from + CheckPosLine.dir * t0;
                } else {
                    DistUpDown = DistDown;
                    UpDownSurfacePos = MtVector3(pos.x, MinY, pos.z);
                }
            }
            if (DistUpDown > Pos2SideSurfaceDistance) {
                NearestPos = UpDownSurfacePos;
                Distance = DistUpDown;
            } else {
                NearestPos = SideSurfacePos;
                Distance = Pos2SideSurfaceDistance;
            }
        } else if (RateAxis > 0.5f) {
            const f32 DistUp = -(MaxY - pos.y);
            if (DistUp > Pos2SideSurfaceDistance) {
                NearestPos = MtVector3(pos.x, MaxY, pos.z);
                Distance = DistUp;
            } else {
                NearestPos = SideSurfacePos;
                Distance = Pos2SideSurfaceDistance;
            }
        } else {
            const f32 DistDown = MinY - pos.y;
            if (DistDown > Pos2SideSurfaceDistance) {
                NearestPos = MtVector3(pos.x, MinY, pos.z);
                Distance = DistDown;
            } else {
                NearestPos = SideSurfacePos;
                Distance = Pos2SideSurfaceDistance;
            }
        }
        const MtVector3 normal = pos - NearestPos;
        const MtVector3 normalN = normal.normalize();
        contact.initialize(NearestPos, normalN, Distance, 0.0f, true);
        return true;
    }
    const MtVector2 AxisPosXZ(mPos.x, mPos.z);
    const MtVector2 PosXZ(pos.x, pos.z);
    const f32 CircleRadius = FlgOnTop ? mTopRadius : mBottomRadius;
    const MtVector2 DirAxis2Pos = PosXZ - AxisPosXZ;
    const f32 Axis2PosLen = DirAxis2Pos.length();
    MtVector2 NearestPosXZ = PosXZ;
    if (Axis2PosLen > CircleRadius) {
        NearestPosXZ = AxisPosXZ + DirAxis2Pos.normalize() * CircleRadius;
    }
    MtVector3 NearestPos(NearestPosXZ.x, FlgOnTop ? MaxY : MinY, NearestPosXZ.y);
    const MtVector3 normal = pos - NearestPos;
    const MtVector3 normalN = normal.normalize();
    const f32 normalLen = normal.length();
    contact.initialize(NearestPos, normalN, normalLen, 0.0f, false);
    return false;
}

void nZone::ShapeInfoCone::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            f32 t7 = r.readF32();
            mHeight = t7;
            f32 t8 = r.readF32();
            mTopRadius = t8;
            r.read(static_cast<void*>(&mPos), 16u);
            f32 t11 = r.readF32();
            mBottomRadius = t11;
        } else {
            mIsNativeData = false;
            f32 t7 = r.readF32();
            mHeight = t7;
            f32 t8 = r.readF32();
            mTopRadius = t8;
            r.read(static_cast<void*>(&mPos), 16u);
            f32 t11 = r.readF32();
            mBottomRadius = t11;
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        f32 t7 = r.readF32();
        mHeight = t7;
        f32 t8 = r.readF32();
        mTopRadius = t8;
        r.read(static_cast<void*>(&mPos), 16u);
        f32 t11 = r.readF32();
        mBottomRadius = t11;
    }
}

void nZone::ShapeInfoCone::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.writeF32(mHeight);
    w.writeF32(mTopRadius);
    w.write(static_cast<const void*>(&mPos), 16u);
    w.writeF32(mBottomRadius);
}

bool nZone::ShapeInfoCone::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoCone::getAABB() const {
    return ::MtAABB(::MtVector3(mPos.x - (!(mBottomRadius > mTopRadius) ? mTopRadius : mBottomRadius), mPos.y, mPos.z - (!(mBottomRadius > mTopRadius) ? mTopRadius : mBottomRadius)), ::MtVector3(mPos.x + (!(mBottomRadius > mTopRadius) ? mTopRadius : mBottomRadius), mPos.y + mHeight, mPos.z + (!(mBottomRadius > mTopRadius) ? mTopRadius : mBottomRadius)));
}

bool nZone::ShapeInfoCone::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoCone::getBoundingSphere() const {
    const f32 RadiusMax = mBottomRadius > mTopRadius ? mBottomRadius : mTopRadius;
    const MtVector3 CenterPos = getCenterPos();
    return MtSphere(CenterPos, RadiusMax + mHeight * 0.5f);
}

MtVector3 nZone::ShapeInfoCone::getCenterPos() const {
    return ::MtVector3(0.0f + mPos.x, mPos.y + (mHeight * 0.5f), 0.0f + mPos.z);
}

void nZone::ShapeInfoCone::setCenterPos(const MtVector3& pos) {
    MtVector3 frame56(getCenterPos());
    const f32 t0 = pos.x;
    const f32 t1 = pos.y;
    f32 t2 = frame56.x;
    f32 t3 = frame56.y;
    const f32 t4 = pos.z;
    f32 t5 = frame56.z;
    f32 t6 = mPos.x;
    mPos.x = t6 + (t0 - t2);
    f32 t7 = mPos.y;
    mPos.y = t7 + (t1 - t3);
    f32 t8 = mPos.z;
    mPos.z = t8 + (t4 - t5);
}

void nZone::ShapeInfoCone::movePosition(const MtVector3& AddPos) {
    mPos.x = AddPos.x + mPos.x;
    mPos.y = AddPos.y + mPos.y;
    mPos.z = AddPos.z + mPos.z;
}

void nZone::ShapeInfoCone::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    const f32 t0 = mPos.y;
    const f32 t1 = AddPos.y;
    const f32 t2 = mPos.z;
    const f32 t3 = AddPos.z;
    nZone::ShapeInfoCone& MyOutputClass = static_cast<nZone::ShapeInfoCone&>(OutputShape);
    MyOutputClass.mPos.x = mPos.x + AddPos.x;
    MyOutputClass.mPos.y = t0 + t1;
    MyOutputClass.mPos.z = t2 + t3;
    MyOutputClass.mPos.pad_ = 0.0f;
}

void nZone::ShapeInfoCone::mulMatrix(const MtMatrix& MulMatrix) {
    const MtVector3 PosTop = mPos + MtVector3(0.0f, mHeight, 0.0f);
    const MtVector3& PosDown = mPos;
    const MtVector3 PosTopTransform = PosTop.transform(MulMatrix);
    const MtVector3 PosDownTransform = PosDown.transform(MulMatrix);
    const f32 ScaleMax = MtCollisionUtil::getMatrixScaleMaxScalar(MulMatrix);
    mPos = PosDownTransform;
    mHeight = fabsf(PosTopTransform.y - PosDownTransform.y);
    mTopRadius = ScaleMax * mTopRadius;
    mBottomRadius = ScaleMax * mBottomRadius;
}

void nZone::ShapeInfoCone::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    ShapeInfoCone& MyOutputClass = static_cast<ShapeInfoCone&>(OutputShape);
    const MtVector3 PosTop = mPos + MtVector3(0.0f, mHeight, 0.0f);
    const MtVector3& PosDown = mPos;
    const MtVector3 PosTopTransform = PosTop.transform(MulMatrix);
    const MtVector3 PosDownTransform = PosDown.transform(MulMatrix);
    const f32 ScaleMax = MtCollisionUtil::getMatrixScaleMaxScalar(MulMatrix);
    MyOutputClass.mPos = PosDownTransform;
    MyOutputClass.mHeight = fabsf(PosTopTransform.y - PosDownTransform.y);
    MyOutputClass.mTopRadius = ScaleMax * mTopRadius;
    MyOutputClass.mBottomRadius = ScaleMax * mBottomRadius;
}

f32 nZone::ShapeInfoCone::calcWeight(const MtVector3& pos) const {
    if (mDecay >= 1.0f) {
        f32 ret = isHit(pos) ? 1.0f : 0.0f;
        return ret;
    }
    f32 height = pos.y - mPos.y;
    f32 rate = height / mHeight;
    f32 r = (1.0f - rate) * mBottomRadius + rate * mTopRadius;
    f32 dr = (1.0f - rate) * (mDecay * mBottomRadius) + rate * (mDecay * mTopRadius);
    MtVector3 topPos(mPos.x, mPos.y + mHeight, mPos.z);
    MtLineSegment ls(mPos, topPos);
    f32 lenSq = MtCollision::sqrDistance(ls, pos, nullptr);
    if (lenSq <= dr * dr) {
        return 1.0f;
    }
    const f32 ret = 1.0f - (__builtin_sqrtf(lenSq) - dr) / (r - dr);
    return 0.0f > ret ? 0.0f : ret;
}

MtObject* nZone::ShapeInfoPoint::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoPoint;
}

nZone::ShapeInfoPoint::~ShapeInfoPoint() {
}

void nZone::ShapeInfoPoint::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
}

bool nZone::ShapeInfoPoint::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    const nZone::ShapeInfoPoint& point = static_cast<const nZone::ShapeInfoPoint&>(copyShape);
    mPos.x = point.mPos.x;
    mPos.y = point.mPos.y;
    mPos.z = point.mPos.z;
    mPos.pad_ = 0.0f;
    return true;
}

bool nZone::ShapeInfoPoint::isHit(const MtVector3& pos) const {
    return 1.1920929e-7f > ((((mPos.x - pos.x) * (mPos.x - pos.x)) + ((mPos.y - pos.y) * (mPos.y - pos.y))) + ((mPos.z - pos.z) * (mPos.z - pos.z)));
}

bool nZone::ShapeInfoPoint::isHitLineSegment(const MtLineSegment& ls) const {
    return ::MtCollision::intersect(ls, mPos, 1.1920929e-7f);
}

bool nZone::ShapeInfoPoint::isHitConvex(const MtGeomConvex& convex) const {
    return convex.isIntersect(mPos);
}

bool nZone::ShapeInfoPoint::isIntersectAABB(const MtAABB& aabb) const {
    if (aabb.minpos.x > mPos.x) {
        return false;
    } else {
        if (aabb.minpos.z > mPos.z) {
            return false;
        } else {
            if (mPos.x > aabb.maxpos.x) {
                return false;
            } else {
                if (mPos.z > aabb.maxpos.z) {
                    return false;
                } else {
                    if (aabb.minpos.y > mPos.y) {
                        return false;
                    } else {
                        return !(mPos.y > aabb.maxpos.y);
                    }
                }
            }
        }
    }
}

bool nZone::ShapeInfoPoint::getClosest(const MtVector3& pos, MtContact& contact) const {
    const f32 t0 = mPos.x;
    const f32 t1 = mPos.y;
    const f32 t2 = pos.x;
    const f32 t3 = pos.y;
    const f32 t4 = pos.z;
    const f32 t5 = mPos.z;
    if (1.1920929e-7f > ::__builtin_sqrtf((((t2 - t0) * (t2 - t0)) + ((t3 - t1) * (t3 - t1))) + ((t4 - t5) * (t4 - t5)))) {
        contact.pos.x = t0;
        contact.pos.y = t1;
        contact.pos.z = t5;
        contact.pos.pad_ = 0.0f;
        contact.normal.x = t2 - t0;
        contact.normal.y = t3 - t1;
        contact.normal.z = t4 - t5;
    } else {
        contact.pos.x = t0;
        contact.pos.y = t1;
        contact.pos.z = t5;
        contact.pos.pad_ = 0.0f;
        contact.normal.x = (t2 - t0) * (1.0f / ::__builtin_sqrtf((((t2 - t0) * (t2 - t0)) + ((t3 - t1) * (t3 - t1))) + ((t4 - t5) * (t4 - t5))));
        contact.normal.y = (t3 - t1) * (1.0f / ::__builtin_sqrtf((((t2 - t0) * (t2 - t0)) + ((t3 - t1) * (t3 - t1))) + ((t4 - t5) * (t4 - t5))));
        contact.normal.z = (t4 - t5) * (1.0f / ::__builtin_sqrtf((((t2 - t0) * (t2 - t0)) + ((t3 - t1) * (t3 - t1))) + ((t4 - t5) * (t4 - t5))));
    }
    contact.normal.pad_ = 0.0f;
    contact.distance = ::__builtin_sqrtf((((t2 - t0) * (t2 - t0)) + ((t3 - t1) * (t3 - t1))) + ((t4 - t5) * (t4 - t5)));
    contact.toi = 0.0f;
    contact.bFind = 1.1920929e-7f > ::__builtin_sqrtf((((t2 - t0) * (t2 - t0)) + ((t3 - t1) * (t3 - t1))) + ((t4 - t5) * (t4 - t5)));
    return contact.bFind;
}

void nZone::ShapeInfoPoint::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            r.read(static_cast<void*>(&mPos), 16u);
        } else {
            mIsNativeData = false;
            r.read(static_cast<void*>(&mPos), 16u);
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        r.read(static_cast<void*>(&mPos), 16u);
    }
}

void nZone::ShapeInfoPoint::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.write(static_cast<const void*>(&mPos), 16u);
}

void nZone::ShapeInfoPoint::movePosition(const MtVector3& AddPos) {
    mPos.x = AddPos.x + mPos.x;
    mPos.y = AddPos.y + mPos.y;
    mPos.z = AddPos.z + mPos.z;
}

void nZone::ShapeInfoPoint::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    const f32 t0 = mPos.y;
    const f32 t1 = AddPos.y;
    const f32 t2 = mPos.z;
    const f32 t3 = AddPos.z;
    nZone::ShapeInfoPoint& MyOutputClass = static_cast<nZone::ShapeInfoPoint&>(OutputShape);
    MyOutputClass.mPos.x = mPos.x + AddPos.x;
    MyOutputClass.mPos.y = t0 + t1;
    MyOutputClass.mPos.z = t2 + t3;
    MyOutputClass.mPos.pad_ = 0.0f;
}

void nZone::ShapeInfoPoint::mulMatrix(const MtMatrix& MulMatrix) {
    const MtVector4 t0 = MulMatrix.m[0], t2 = MulMatrix.m[1], t3 = MulMatrix.m[2], t4 = MulMatrix.m[3];
    const f32 t1 = mPos.x, t5 = mPos.y, t6 = mPos.z;
    mPos.x = t1 * t0.x + t5 * t2.x + t6 * t3.x + t4.x;
    mPos.y = t1 * t0.y + t5 * t2.y + t6 * t3.y + t4.y;
    mPos.z = t1 * t0.z + t5 * t2.z + t6 * t3.z + t4.z;
    mPos.pad_ = 0.0f;
}

void nZone::ShapeInfoPoint::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    ShapeInfoPoint& MyOutputClass = static_cast<ShapeInfoPoint&>(OutputShape);
    MyOutputClass.mPos = mPos.transform(MulMatrix);
}

MtObject* nZone::ShapeInfoLine::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoLine;
}

nZone::ShapeInfoLine::~ShapeInfoLine() {
}

void nZone::ShapeInfoLine::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Position0", &mLineSegment.p0, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Position1", &mLineSegment.p1, 0u, 0u);
}

bool nZone::ShapeInfoLine::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    const nZone::ShapeInfoLine& SrcLineSegment = static_cast<const nZone::ShapeInfoLine&>(copyShape);
    mLineSegment.p0.x = SrcLineSegment.mLineSegment.p0.x;
    mLineSegment.p0.y = SrcLineSegment.mLineSegment.p0.y;
    mLineSegment.p0.z = SrcLineSegment.mLineSegment.p0.z;
    mLineSegment.p0.pad_ = 0.0f;
    mLineSegment.p1.x = SrcLineSegment.mLineSegment.p1.x;
    mLineSegment.p1.y = SrcLineSegment.mLineSegment.p1.y;
    mLineSegment.p1.z = SrcLineSegment.mLineSegment.p1.z;
    mLineSegment.p1.pad_ = 0.0f;
    return true;
}

bool nZone::ShapeInfoLine::isHit(const MtVector3& pos) const {
    return ::MtCollision::intersect(mLineSegment, pos, 1.1920929e-7f);
}

bool nZone::ShapeInfoLine::isHitLineSegment(const MtLineSegment& ls) const {
    return ::MtCollision::intersect(mLineSegment, ls, 1.1920929e-7f);
}

bool nZone::ShapeInfoLine::isHitConvex(const MtGeomConvex& convex) const {
    return convex.isIntersect(mLineSegment);
}

bool nZone::ShapeInfoLine::isIntersectAABB(const MtAABB& aabb) const {
    return ::MtCollision::intersect(aabb, mLineSegment);
}

bool nZone::ShapeInfoLine::getClosest(const MtVector3& pos, MtContact& contact) const {
    MtVector3 NearestPos;
    MtVector3 NearestVec;
    f32 DistanceFromP0;
    const f32 DistanceSq = MtCollision::sqrDistance(mLineSegment, pos, NearestVec, NearestPos, DistanceFromP0);
    contact.initialize(NearestPos, NearestVec.normalize(), __builtin_sqrtf(DistanceSq), 0.0f, DistanceSq < 1.1920929e-07f);
    return contact.bFind;
}

void nZone::ShapeInfoLine::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            r.read(static_cast<void*>(&mLineSegment), 32u);
        } else {
            mIsNativeData = false;
            r.read(static_cast<void*>(&mLineSegment), 32u);
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        r.read(static_cast<void*>(&mLineSegment), 32u);
    }
}

void nZone::ShapeInfoLine::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.write(static_cast<const void*>(&mLineSegment), 32u);
}

bool nZone::ShapeInfoLine::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoLine::getAABB() const {
    return ::MtAABB(::MtVector3(!(mLineSegment.p1.x > mLineSegment.p0.x) ? mLineSegment.p1.x : mLineSegment.p0.x, !(mLineSegment.p1.y > mLineSegment.p0.y) ? mLineSegment.p1.y : mLineSegment.p0.y, !(mLineSegment.p1.z > mLineSegment.p0.z) ? mLineSegment.p1.z : mLineSegment.p0.z), ::MtVector3(!(mLineSegment.p0.x > mLineSegment.p1.x) ? mLineSegment.p1.x : mLineSegment.p0.x, !(mLineSegment.p0.y > mLineSegment.p1.y) ? mLineSegment.p1.y : mLineSegment.p0.y, !(mLineSegment.p0.z > mLineSegment.p1.z) ? mLineSegment.p1.z : mLineSegment.p0.z));
}

bool nZone::ShapeInfoLine::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoLine::getBoundingSphere() const {
    MtSphere sphere;
    sphere.pos = mLineSegment.p0 + (mLineSegment.p1 - mLineSegment.p0) * 0.5f;
    sphere.r = (mLineSegment.p1 - mLineSegment.p0).length() * 0.5f;
    return sphere;
}

MtVector3 nZone::ShapeInfoLine::getCenterPos() const {
    MtVector3 result;
    result.pad_ = 0.0f;
    result.x = (0.5f * mLineSegment.p0.x) + (0.5f * mLineSegment.p1.x);
    result.y = (0.5f * mLineSegment.p0.y) + (0.5f * mLineSegment.p1.y);
    result.z = (0.5f * mLineSegment.p0.z) + (0.5f * mLineSegment.p1.z);
    return result;
}

void nZone::ShapeInfoLine::setCenterPos(const MtVector3& pos) {
    MtVector3 frame56(getCenterPos());
    const f32 t0 = pos.x;
    const f32 t1 = pos.y;
    f32 t2 = frame56.x;
    f32 t3 = frame56.y;
    const f32 t4 = pos.z;
    f32 t5 = frame56.z;
    f32 t6 = mLineSegment.p0.x;
    mLineSegment.p0.x = t6 + (t0 - t2);
    f32 t7 = mLineSegment.p0.y;
    mLineSegment.p0.y = t7 + (t1 - t3);
    f32 t8 = mLineSegment.p0.z;
    mLineSegment.p0.z = t8 + (t4 - t5);
    f32 t9 = mLineSegment.p1.x;
    mLineSegment.p1.x = t9 + (t0 - t2);
    f32 t10 = mLineSegment.p1.y;
    mLineSegment.p1.y = t10 + (t1 - t3);
    f32 t11 = mLineSegment.p1.z;
    mLineSegment.p1.z = t11 + (t4 - t5);
}

void nZone::ShapeInfoLine::movePosition(const MtVector3& AddPos) {
    mLineSegment.p0.x = AddPos.x + mLineSegment.p0.x;
    mLineSegment.p0.y = AddPos.y + mLineSegment.p0.y;
    mLineSegment.p0.z = AddPos.z + mLineSegment.p0.z;
    mLineSegment.p1.x = AddPos.x + mLineSegment.p1.x;
    mLineSegment.p1.y = AddPos.y + mLineSegment.p1.y;
    mLineSegment.p1.z = AddPos.z + mLineSegment.p1.z;
}

void nZone::ShapeInfoLine::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    const f32 t0 = AddPos.x;
    const f32 t1 = AddPos.y;
    const f32 t2 = mLineSegment.p0.y;
    const f32 t3 = AddPos.z;
    const f32 t4 = mLineSegment.p0.z;
    const f32 t5 = mLineSegment.p1.x;
    const f32 t6 = mLineSegment.p1.y;
    const f32 t7 = mLineSegment.p1.z;
    nZone::ShapeInfoLine& MyOutputClass = static_cast<nZone::ShapeInfoLine&>(OutputShape);
    MyOutputClass.mLineSegment.p0.x = t0 + mLineSegment.p0.x;
    MyOutputClass.mLineSegment.p0.y = t1 + t2;
    MyOutputClass.mLineSegment.p0.z = t3 + t4;
    MyOutputClass.mLineSegment.p0.pad_ = 0.0f;
    MyOutputClass.mLineSegment.p1.x = t0 + t5;
    MyOutputClass.mLineSegment.p1.y = t1 + t6;
    MyOutputClass.mLineSegment.p1.z = t3 + t7;
    MyOutputClass.mLineSegment.p1.pad_ = 0.0f;
}

void nZone::ShapeInfoLine::rotation(const MtMatrix& RotateMatrix) {
    const MtVector3 center(getCenterPos());
    f32 t0 = mLineSegment.p0.x;
    f32 t1 = mLineSegment.p0.y;
    const f32 t2 = center.x;
    const f32 t3 = center.y;
    f32 t4 = mLineSegment.p0.z;
    const f32 t5 = center.z;
    const f32 t6 = RotateMatrix.m[0].x;
    const f32 t7 = RotateMatrix.m[1].x;
    const f32 t8 = RotateMatrix.m[2].x;
    const f32 t9 = RotateMatrix.m[0].y;
    const f32 t10 = RotateMatrix.m[1].y;
    const f32 t11 = RotateMatrix.m[2].y;
    const f32 t12 = RotateMatrix.m[0].z;
    const f32 t13 = RotateMatrix.m[1].z;
    const f32 t14 = RotateMatrix.m[2].z;
    mLineSegment.p0.x = t2 + (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    mLineSegment.p0.y = t3 + (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    mLineSegment.p0.z = t5 + (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    mLineSegment.p0.pad_ = 0.0f;
    mLineSegment.p1.x = t2 - (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    mLineSegment.p1.y = t3 - (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    mLineSegment.p1.z = t5 - (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    mLineSegment.p1.pad_ = 0.0f;
}

void nZone::ShapeInfoLine::rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const {
    const MtVector3 center(getCenterPos());
    const f32 t0 = mLineSegment.p0.x;
    const f32 t1 = mLineSegment.p0.y;
    const f32 t2 = center.x;
    const f32 t3 = center.y;
    const f32 t4 = mLineSegment.p0.z;
    const f32 t5 = center.z;
    const f32 t6 = RotateMatrix.m[0].x;
    const f32 t7 = RotateMatrix.m[1].x;
    const f32 t8 = RotateMatrix.m[2].x;
    const f32 t9 = RotateMatrix.m[0].y;
    const f32 t10 = RotateMatrix.m[1].y;
    const f32 t11 = RotateMatrix.m[2].y;
    const f32 t12 = RotateMatrix.m[0].z;
    const f32 t13 = RotateMatrix.m[1].z;
    const f32 t14 = RotateMatrix.m[2].z;
    nZone::ShapeInfoLine& MyOutputClass = static_cast<nZone::ShapeInfoLine&>(OutputShape);
    MyOutputClass.mLineSegment.p0.x = t2 + (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    MyOutputClass.mLineSegment.p0.y = t3 + (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    MyOutputClass.mLineSegment.p0.z = t5 + (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    MyOutputClass.mLineSegment.p0.pad_ = 0.0f;
    MyOutputClass.mLineSegment.p1.x = t2 - (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)));
    MyOutputClass.mLineSegment.p1.y = t3 - (((t9 * (t0 - t2)) + (t10 * (t1 - t3))) + (t11 * (t4 - t5)));
    MyOutputClass.mLineSegment.p1.z = t5 - (((t12 * (t0 - t2)) + (t13 * (t1 - t3))) + (t14 * (t4 - t5)));
    MyOutputClass.mLineSegment.p1.pad_ = 0.0f;
}

void nZone::ShapeInfoLine::mulMatrix(const MtMatrix& MulMatrix) {
    f32 t0 = mLineSegment.p0.x;
    f32 t1 = mLineSegment.p0.y;
    const f32 t2 = MulMatrix.m[0].x;
    const f32 t3 = MulMatrix.m[0].y;
    const f32 t4 = MulMatrix.m[1].x;
    const f32 t5 = MulMatrix.m[2].x;
    const f32 t6 = MulMatrix.m[1].y;
    const f32 t7 = MulMatrix.m[2].y;
    const f32 t8 = MulMatrix.m[0].z;
    const f32 t9 = MulMatrix.m[1].z;
    const f32 t10 = MulMatrix.m[2].z;
    f32 t11 = mLineSegment.p1.x;
    f32 t12 = mLineSegment.p1.y;
    const f32 t13 = MulMatrix.m[3].x;
    const f32 t14 = MulMatrix.m[3].y;
    const f32 t15 = MulMatrix.m[3].z;
    mLineSegment.p0.x = t13 + (((t0 * t2) + (t1 * t4)) + (t5 * mLineSegment.p0.z));
    mLineSegment.p0.y = t14 + (((t0 * t3) + (t1 * t6)) + (mLineSegment.p0.z * t7));
    mLineSegment.p0.z = t15 + (((t0 * t8) + (t1 * t9)) + (mLineSegment.p0.z * t10));
    mLineSegment.p0.pad_ = 0.0f;
    mLineSegment.p1.x = t13 + (((t2 * t11) + (t4 * t12)) + (t5 * mLineSegment.p1.z));
    mLineSegment.p1.y = t14 + (((t3 * t11) + (t6 * t12)) + (t7 * mLineSegment.p1.z));
    mLineSegment.p1.z = t15 + (((t8 * t11) + (t9 * t12)) + (t10 * mLineSegment.p1.z));
    mLineSegment.p1.pad_ = 0.0f;
}

void nZone::ShapeInfoLine::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    const f32 t0 = mLineSegment.p0.x;
    const f32 t1 = mLineSegment.p0.y;
    const f32 t2 = MulMatrix.m[0].x;
    const f32 t3 = MulMatrix.m[0].y;
    const f32 t4 = MulMatrix.m[1].x;
    const f32 t5 = MulMatrix.m[2].x;
    const f32 t6 = mLineSegment.p0.z;
    const f32 t7 = MulMatrix.m[1].y;
    const f32 t8 = MulMatrix.m[2].y;
    const f32 t9 = MulMatrix.m[0].z;
    const f32 t10 = MulMatrix.m[1].z;
    const f32 t11 = MulMatrix.m[2].z;
    const f32 t12 = mLineSegment.p1.x;
    const f32 t13 = mLineSegment.p1.y;
    const f32 t14 = mLineSegment.p1.z;
    const f32 t15 = MulMatrix.m[3].x;
    const f32 t16 = MulMatrix.m[3].y;
    const f32 t17 = MulMatrix.m[3].z;
    nZone::ShapeInfoLine& MyOutputClass = static_cast<nZone::ShapeInfoLine&>(OutputShape);
    MyOutputClass.mLineSegment.p0.x = t15 + (((t0 * t2) + (t1 * t4)) + (t5 * t6));
    MyOutputClass.mLineSegment.p0.y = t16 + (((t0 * t3) + (t1 * t7)) + (t6 * t8));
    MyOutputClass.mLineSegment.p0.z = t17 + (((t0 * t9) + (t1 * t10)) + (t6 * t11));
    MyOutputClass.mLineSegment.p0.pad_ = 0.0f;
    MyOutputClass.mLineSegment.p1.x = t15 + (((t2 * t12) + (t4 * t13)) + (t5 * t14));
    MyOutputClass.mLineSegment.p1.y = t16 + (((t3 * t12) + (t7 * t13)) + (t8 * t14));
    MyOutputClass.mLineSegment.p1.z = t17 + (((t9 * t12) + (t10 * t13)) + (t11 * t14));
    MyOutputClass.mLineSegment.p1.pad_ = 0.0f;
}

MtObject* nZone::ShapeInfoPanel::MyDTI::newInstance() const {
    return new (16u) ::nZone::ShapeInfoPanel;
}

void* nZone::ShapeInfoPanel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoPanel::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoPanel::DTI.mID);
}

nZone::ShapeInfoPanel::ShapeInfoPanel() {
    mDecay = 1.0f;
    mIsNativeData = false;
    mVertex[0].x = 50.0f;
    mVertex[0].y = 0.0f;
    mVertex[0].z = 50.0f;
    mVertex[0].pad_ = 0.0f;
    mVertex[1].x = 50.0f;
    mVertex[1].y = 0.0f;
    mVertex[1].z = -50.0f;
    mVertex[1].pad_ = 0.0f;
    mVertex[2].x = -50.0f;
    mVertex[2].y = 0.0f;
    mVertex[2].z = -50.0f;
    mVertex[2].pad_ = 0.0f;
    mVertex[3].x = -50.0f;
    mVertex[3].y = 0.0f;
    mVertex[3].z = 50.0f;
    mVertex[3].pad_ = 0.0f;
}

nZone::ShapeInfoPanel::~ShapeInfoPanel() {
}

void nZone::ShapeInfoPanel::createProperty(MtPropertyList& s) {
    this->::nZone::ShapeInfoBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Direction reversal", static_cast<MT_MFUNC>(&::nZone::ShapeInfoPanel::reversePanelDirection), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mVertex", &mVertex[0], 32u, 4u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Shift Diagonal", static_cast<MT_MFUNC>(&::nZone::ShapeInfoPanel::shiftDiagonal), 0u);
}

void nZone::ShapeInfoPanel::reversePanelDirection() {
    f32 t0 = mVertex[1].x;
    f32 t1 = mVertex[1].y;
    f32 t2 = mVertex[1].z;
    mVertex[1].x = mVertex[3].x;
    mVertex[1].y = mVertex[3].y;
    mVertex[1].z = mVertex[3].z;
    mVertex[1].pad_ = 0.0f;
    mVertex[3].x = t0;
    mVertex[3].y = t1;
    mVertex[3].z = t2;
    mVertex[3].pad_ = 0.0f;
}

void nZone::ShapeInfoPanel::shiftDiagonal() {
    f32 t0 = mVertex[1].x;
    f32 t1 = mVertex[1].y;
    f32 t2 = mVertex[1].z;
    mVertex[1].x = mVertex[0].x;
    mVertex[1].y = mVertex[0].y;
    mVertex[1].z = mVertex[0].z;
    mVertex[1].pad_ = 0.0f;
    f32 t3 = mVertex[2].x;
    f32 t4 = mVertex[2].y;
    f32 t5 = mVertex[2].z;
    mVertex[2].x = t0;
    mVertex[2].y = t1;
    mVertex[2].z = t2;
    mVertex[2].pad_ = 0.0f;
    f32 t6 = mVertex[3].x;
    f32 t7 = mVertex[3].y;
    f32 t8 = mVertex[3].z;
    mVertex[3].x = t3;
    mVertex[3].y = t4;
    mVertex[3].z = t5;
    mVertex[3].pad_ = 0.0f;
    mVertex[0].x = t6;
    mVertex[0].y = t7;
    mVertex[0].z = t8;
    mVertex[0].pad_ = 0.0f;
}

bool nZone::ShapeInfoPanel::copy(const nZone::ShapeInfoBase& copyShape) {
    mDecay = copyShape.mDecay;
    const nZone::ShapeInfoPanel& panel = static_cast<const nZone::ShapeInfoPanel&>(copyShape);
    mVertex[0].x = panel.mVertex[0].x;
    mVertex[0].y = panel.mVertex[0].y;
    mVertex[0].z = panel.mVertex[0].z;
    mVertex[0].pad_ = 0.0f;
    mVertex[1].x = panel.mVertex[1].x;
    mVertex[1].y = panel.mVertex[1].y;
    mVertex[1].z = panel.mVertex[1].z;
    mVertex[1].pad_ = 0.0f;
    mVertex[2].x = panel.mVertex[2].x;
    mVertex[2].y = panel.mVertex[2].y;
    mVertex[2].z = panel.mVertex[2].z;
    mVertex[2].pad_ = 0.0f;
    mVertex[3].x = panel.mVertex[3].x;
    mVertex[3].y = panel.mVertex[3].y;
    mVertex[3].z = panel.mVertex[3].z;
    mVertex[3].pad_ = 0.0f;
    return true;
}

bool nZone::ShapeInfoPanel::isHit(const MtVector3& pos) const {
    const MtTriangle triangle[2] = {
        MtTriangle(mVertex[3], mVertex[0], mVertex[1]),
        MtTriangle(mVertex[2], mVertex[3], mVertex[1]),
        };
    const bool ret = MtCollision::intersect(triangle[0], pos, true, 0.001f)
        || MtCollision::intersect(triangle[1], pos, true, 0.001f);
    return ret;
}

MtTriangle nZone::ShapeInfoPanel::getTriangle(u32 index) const {
    MtTriangle tri;
    switch (index) {
    case 0:
        tri.initialize(mVertex[3], mVertex[0], mVertex[1]);
        break;
    case 1:
        tri.initialize(mVertex[2], mVertex[3], mVertex[1]);
        break;
    default:
        tri.initialize(MtVector3::AxisX, MtVector3::AxisY, MtVector3::AxisZ);
        break;
    }
    return tri;
}

bool nZone::ShapeInfoPanel::isHitLineSegment(const MtLineSegment& ls) const {
    const MtTriangle triangle[2] = {
        MtTriangle(mVertex[3], mVertex[0], mVertex[1]),
        MtTriangle(mVertex[2], mVertex[3], mVertex[1]),
    };
    return MtCollision::intersect(triangle[0], ls) || MtCollision::intersect(triangle[1], ls);
}

bool nZone::ShapeInfoPanel::isHitConvex(const MtGeomConvex& convex) const {
    const MtTriangle triangle[2] = {
        MtTriangle(mVertex[3], mVertex[0], mVertex[1]),
        MtTriangle(mVertex[2], mVertex[3], mVertex[1]),
        };
    return convex.isIntersect(triangle[0]) || convex.isIntersect(triangle[1]);
}

bool nZone::ShapeInfoPanel::isIntersectAABB(const MtAABB& aabb) const {
    MtAABB myAABB(getAABB());
    if (myAABB.minpos.x > aabb.maxpos.x) {
        return false;
    } else {
        if (aabb.minpos.x > myAABB.maxpos.x) {
            return false;
        } else {
            if (myAABB.minpos.z > aabb.maxpos.z) {
                return false;
            } else {
                if (aabb.minpos.z > myAABB.maxpos.z) {
                    return false;
                } else {
                    if (myAABB.minpos.y > aabb.maxpos.y) {
                        return false;
                    } else {
                        return !(aabb.minpos.y > myAABB.maxpos.y);
                    }
                }
            }
        }
    }
}

bool nZone::ShapeInfoPanel::getClosest(const MtVector3& pos, MtContact& contact) const {
    const MtTriangle tri0(mVertex[3], mVertex[0], mVertex[1]);
    bool ret = MtCollision::closest(tri0, pos, &contact);
    MtContact contact1;
    const MtTriangle tri1(mVertex[2], mVertex[3], mVertex[1]);
    ret |= MtCollision::closest(tri1, pos, &contact1);
    if (contact.distance > contact1.distance) {
        contact = contact1;
    }
    return ret;
}

void nZone::ShapeInfoPanel::loadBinary(MtDataReader& r) {
    f32 t0 = r.readF32();
    mDecay = t0;
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            mIsNativeData = t6 == 1;
            r.read(static_cast<void*>(&mVertex[0]), 64u);
        } else {
            mIsNativeData = false;
            r.read(static_cast<void*>(&mVertex[0]), 64u);
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        mIsNativeData = t6 == 1;
        r.read(static_cast<void*>(&mVertex[0]), 64u);
    }
}

void nZone::ShapeInfoPanel::saveBinary(MtDataWriter& w) {
    w.writeF32(mDecay);
    bool t0 = mIsNativeData;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    w.write(static_cast<const void*>(&mVertex[0]), 64u);
}

void nZone::ShapeInfoPanel::applyWorldOffset(const MtVector3& offset) {
    mVertex[0].x = offset.x + mVertex[0].x;
    mVertex[0].y = offset.y + mVertex[0].y;
    mVertex[0].z = offset.z + mVertex[0].z;
    mVertex[1].x = offset.x + mVertex[1].x;
    mVertex[1].y = offset.y + mVertex[1].y;
    mVertex[1].z = offset.z + mVertex[1].z;
    mVertex[2].x = offset.x + mVertex[2].x;
    mVertex[2].y = offset.y + mVertex[2].y;
    mVertex[2].z = offset.z + mVertex[2].z;
    mVertex[3].x = offset.x + mVertex[3].x;
    mVertex[3].y = offset.y + mVertex[3].y;
    mVertex[3].z = offset.z + mVertex[3].z;
}

bool nZone::ShapeInfoPanel::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoPanel::getAABB() const {
    MtAABB aabb(mVertex[0], mVertex[0]);
    for (u32 i = 1; i < 4; ++i) {
        aabb.inflate(mVertex[i]);
    }
    return aabb;
}

bool nZone::ShapeInfoPanel::isGetBoundingSphere() const {
    return true;
}

MtSphere nZone::ShapeInfoPanel::getBoundingSphere() const {
    const MtVector3 center = getCenterPos();
    f32 DistanceMaxSq = 0.0f;
    for (u32 i = 0; i < 4; i++) {
        const MtVector3 DiffVector = mVertex[i] - center;
        const f32 DistanceNowSq = DiffVector.lengthSq();
        if (DistanceNowSq > DistanceMaxSq) {
            DistanceMaxSq = DistanceNowSq;
        }
    }
    return MtSphere(center, sqrtf(DistanceMaxSq));
}

MtVector3 nZone::ShapeInfoPanel::getCenterPos() const {
    MtVector3 result;
    result.pad_ = 0.0f;
    result.x = (0.5f * mVertex[1].x) + (0.5f * mVertex[3].x);
    result.y = (0.5f * mVertex[1].y) + (0.5f * mVertex[3].y);
    result.z = (0.5f * mVertex[1].z) + (0.5f * mVertex[3].z);
    return result;
}

void nZone::ShapeInfoPanel::setCenterPos(const MtVector3& pos) {
    MtVector3 div = pos - getCenterPos();
    MtMatrix matTrans;
    matTrans.setTranslate(div);
    for (u32 i = 0; i < 4; ++i) {
        mVertex[i] = mVertex[i].transformCoord(matTrans);
    }
}

void nZone::ShapeInfoPanel::movePosition(const MtVector3& AddPos) {
    const f32 t0 = AddPos.y;
    const f32 t1 = AddPos.z;
    mVertex[0].x = mVertex[0].x + AddPos.x;
    mVertex[0].y = mVertex[0].y + t0;
    mVertex[0].z = mVertex[0].z + t1;
    mVertex[0].pad_ = 0.0f;
    const f32 t2 = AddPos.y;
    const f32 t3 = AddPos.z;
    mVertex[1].x = mVertex[1].x + AddPos.x;
    mVertex[1].y = mVertex[1].y + t2;
    mVertex[1].z = mVertex[1].z + t3;
    mVertex[1].pad_ = 0.0f;
    const f32 t4 = AddPos.y;
    const f32 t5 = AddPos.z;
    mVertex[2].x = mVertex[2].x + AddPos.x;
    mVertex[2].y = mVertex[2].y + t4;
    mVertex[2].z = mVertex[2].z + t5;
    mVertex[2].pad_ = 0.0f;
    const f32 t6 = AddPos.y;
    const f32 t7 = AddPos.z;
    mVertex[3].x = mVertex[3].x + AddPos.x;
    mVertex[3].y = mVertex[3].y + t6;
    mVertex[3].z = mVertex[3].z + t7;
    mVertex[3].pad_ = 0.0f;
}

void nZone::ShapeInfoPanel::movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {
    const f32 t0 = mVertex[0].y;
    const f32 t1 = AddPos.y;
    const f32 t2 = mVertex[0].z;
    const f32 t3 = AddPos.z;
    nZone::ShapeInfoPanel& MyOutputClass = static_cast<nZone::ShapeInfoPanel&>(OutputShape);
    MyOutputClass.mVertex[0].x = mVertex[0].x + AddPos.x;
    MyOutputClass.mVertex[0].y = t0 + t1;
    MyOutputClass.mVertex[0].z = t2 + t3;
    MyOutputClass.mVertex[0].pad_ = 0.0f;
    const f32 t4 = mVertex[1].y;
    const f32 t5 = AddPos.y;
    const f32 t6 = mVertex[1].z;
    const f32 t7 = AddPos.z;
    MyOutputClass.mVertex[1].x = mVertex[1].x + AddPos.x;
    MyOutputClass.mVertex[1].y = t4 + t5;
    MyOutputClass.mVertex[1].z = t6 + t7;
    MyOutputClass.mVertex[1].pad_ = 0.0f;
    const f32 t8 = mVertex[2].y;
    const f32 t9 = AddPos.y;
    const f32 t10 = mVertex[2].z;
    const f32 t11 = AddPos.z;
    MyOutputClass.mVertex[2].x = mVertex[2].x + AddPos.x;
    MyOutputClass.mVertex[2].y = t8 + t9;
    MyOutputClass.mVertex[2].z = t10 + t11;
    MyOutputClass.mVertex[2].pad_ = 0.0f;
    const f32 t12 = mVertex[3].y;
    const f32 t13 = AddPos.y;
    const f32 t14 = mVertex[3].z;
    const f32 t15 = AddPos.z;
    MyOutputClass.mVertex[3].x = mVertex[3].x + AddPos.x;
    MyOutputClass.mVertex[3].y = t12 + t13;
    MyOutputClass.mVertex[3].z = t14 + t15;
    MyOutputClass.mVertex[3].pad_ = 0.0f;
}

void nZone::ShapeInfoPanel::rotation(const MtMatrix& RotateMatrix) {
    const MtVector3 center = getCenterPos();
    for (u32 i = 0; i < VERTEX_NUM; i++) {
        const MtVector3 CenterToPos = mVertex[i] - center;
        const MtVector3 CenterToPosT = CenterToPos.transformNormal(RotateMatrix);
        mVertex[i] = center + CenterToPosT;
    }
}

void nZone::ShapeInfoPanel::rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const {
    ShapeInfoPanel& MyOutputClass = static_cast<ShapeInfoPanel&>(OutputShape);
    const MtVector3 center = getCenterPos();
    for (u32 i = 0; i < VERTEX_NUM; i++) {
        const MtVector3 CenterToPos = mVertex[i] - center;
        const MtVector3 CenterToPosT = CenterToPos.transformNormal(RotateMatrix);
        MyOutputClass.mVertex[i] = center + CenterToPosT;
    }
}

void nZone::ShapeInfoPanel::mulMatrix(const MtMatrix& MulMatrix) {
    for (u32 i = 0; i < 4; i++) {
        mVertex[i] = mVertex[i].transform(MulMatrix);
    }
}

void nZone::ShapeInfoPanel::mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {
    ShapeInfoPanel& MyOutputClass = static_cast<ShapeInfoPanel&>(OutputShape);
    for (u32 i = 0; i < 4; i++) {
        MyOutputClass.mVertex[i] = mVertex[i].transform(MulMatrix);
    }
}

MtObject* nZone::ShapeInfoGlobal::MyDTI::newInstance() const {
    return new (16u) nZone::ShapeInfoGlobal;
}

nZone::ShapeInfoGlobal::~ShapeInfoGlobal() {
}

bool nZone::ShapeInfoGlobal::isHit(const MtVector3& pos) const {
    return true;
}

bool nZone::ShapeInfoGlobal::isHitLineSegment(const MtLineSegment& ls) const {
    return true;
}

bool nZone::ShapeInfoGlobal::isHitConvex(const MtGeomConvex& convex) const {
    return true;
}

bool nZone::ShapeInfoGlobal::isIntersectAABB(const MtAABB& aabb) const {
    return true;
}

bool nZone::ShapeInfoGlobal::getClosest(const MtVector3& pos, MtContact& contact) const {
    contact.pos.x = pos.x;
    contact.pos.y = pos.y;
    contact.pos.z = pos.z;
    contact.pos.pad_ = 0.0f;
    contact.normal.x = ::MtVector3::Zero.x;
    contact.normal.y = ::MtVector3::Zero.y;
    contact.normal.z = ::MtVector3::Zero.z;
    contact.normal.pad_ = 0.0f;
    contact.distance = 0.0f;
    contact.toi = 0.0f;
    contact.bFind = true;
    return true;
}

MtObject* nZone::cContentsPool::cContentsList::MyDTI::newInstance() const {
    return new (16u) ::nZone::cContentsPool::cContentsList(-1);
}

nZone::cContentsPool::cContentsList::~cContentsList() {
    mZoneContentsArray.deleteAll(true);
}

void nZone::cContentsPool::cContentsList::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mZoneContentsArray", static_cast<MtObject*>(&mZoneContentsArray), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mGroupID", &mGroupID, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "ZoneContentsNum", reinterpret_cast<MT_MFUNC>(&::nZone::cContentsPool::cContentsList::getZoneContentsNum), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgNativeData", &mFlgNativeData, 1u, 0u);
}

static auto ddon_emit_0x01b88de0 __attribute__((used)) = &nZone::cContentsPool::cContentsList::getZoneContentsNum;

MtObject* nZone::cContentsPool::MyDTI::newInstance() const {
    return new (16u) ::nZone::cContentsPool;
}

void* nZone::cContentsPool::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::cContentsPool::DTI)->memAlloc(sz, align, ::nZone::cContentsPool::DTI.mID);
}

nZone::cContentsPool::cContentsPool() {
    mContentsListArray.setAutoDelete(true);
    mFlgNativeData = false;
}

nZone::cContentsPool::~cContentsPool() {
    clearContents();
}

__attribute__((weak)) void nZone::cContentsPool::clearContents() {
    u32 v0_8 = mContentsListArray.mLength;
    if (mFlgNativeData) {
        if (v0_8 != 0) {
            for (u32 i = 0;;) {
                if (mContentsListArray.mpArray[i] != nullptr) {
                    mContentsListArray.mpArray[i]->~MtObject();
                }
                if (v0_8 != (i + 1u)) {
                    i = i + 1u;
                } else {
                    break;
                }
            }
        }
    } else {
        if (v0_8 != 0) {
            unsigned int i3_3 = 0;
            u32 v3_8 = v0_8;
            u32 v4_7;
            for (;;) {
                if (mContentsListArray.mpArray[i3_3] == nullptr) {
                    v4_7 = v3_8;
                } else {
                    delete mContentsListArray.mpArray[i3_3];
                    v4_7 = mContentsListArray.mLength;
                }
                if ((i3_3 + 1u) < v4_7) {
                    i3_3 += 1u;
                    v3_8 = v4_7;
                } else {
                    break;
                }
            }
        }
    }
    if (mContentsListArray.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mContentsListArray.mpArray));
    }
    mContentsListArray.mpArray = nullptr;
    mContentsListArray.mBufsiz = 0;
    mContentsListArray.mLength = 0;
}

void nZone::cContentsPool::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mContentsListArray", static_cast<MtObject*>(&mContentsListArray), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgNativeData", &mFlgNativeData, 0u, 0u);
}

const nZone::cContentsPool& nZone::cContentsPool::operator=(const nZone::cContentsPool& src) {
    const u32 ContentsListNum = src.getContentsListNum();
    mContentsListArray.resize(ContentsListNum);
    for (u32 i = 0; i < ContentsListNum; ++i) {
        cContentsList* pSrcContentsList = src.getContentsList(i);
        if (pSrcContentsList == nullptr) {
            continue;
        }
        cContentsList* pDestContentsList = getContentsList(i);
        if (pDestContentsList == nullptr) {
            pDestContentsList = new (16u) cContentsList(pSrcContentsList->mGroupID);
            mContentsListArray[i] = pDestContentsList;
        } else {
            pDestContentsList->copyGroupID(*pSrcContentsList);
        }
        const u32 ContentsNum = pSrcContentsList->getZoneContentsNum();
        pDestContentsList->mZoneContentsArray.resize(ContentsNum);
        for (u32 j = 0; j < ContentsNum; ++j) {
            cZoneContents* pSrcContents = pSrcContentsList->getZoneContents(j);
            if (pSrcContents == nullptr) {
                continue;
            }
            cZoneContents* pDestContents = pDestContentsList->getZoneContents(j);
            if (pDestContents == nullptr) {
                pDestContents = static_cast<cZoneContents*>(pSrcContents->getDTI().newInstance());
                pDestContentsList->mZoneContentsArray[j] = pDestContents;
            }
            pDestContents->copyMainFromGame(pSrcContents);
        }
    }
    return *this;
}

bool nZone::cContentsPool::loadBeforeAllocateAlign4(nCollisionUtil::LoadBuffer& buffer, u32 ContentsListNum) {
    clearContents();
    mContentsListArray.reserve(ContentsListNum);
    for (u32 i = 0; i < ContentsListNum; i++) {
        nZone::cContentsPool::cContentsList* pNewContentsList = new (static_cast<void*>(buffer.pBuffer + buffer.Position)) nZone::cContentsPool::cContentsList(-1);
        buffer.Position += sizeof(nZone::cContentsPool::cContentsList);
        if (pNewContentsList == nullptr) {
            mContentsListArray.clear(true);
            return false;
        }
        mContentsListArray.add(pNewContentsList);
    }
    mFlgNativeData = true;
    return true;
}

bool nZone::cContentsPool::load(MtDataReader& r) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(r, static_cast<u16>(0), static_cast<MtObject*>(&mContentsListArray), ::MtSerializer::MODE_STATE) != nullptr;
}

bool nZone::cContentsPool::save(MtDataWriter& w) {
    MtSerializer sz(65536);
    bool t0 = mContentsListArray.mAutoDelete;
    mContentsListArray.mAutoDelete = false;
    bool t1 = sz.serializeBinary(w, static_cast<u16>(0), static_cast<MtObject*>(&mContentsListArray), ::MtSerializer::MODE_STATE, static_cast<const MtDTI*>(nullptr));
    mContentsListArray.mAutoDelete = t0;
    return t1;
}

void nZone::cContentsPool::copyObjectProperty(MtObject* pDest, MtObject* pSrc) {
    ::nCollision::copyObject(pSrc, pDest, false, 0u);
}

MtObject* nZone::cLayoutElement::MyDTI::newInstance() const {
    return new (16u) ::nZone::cLayoutElement;
}

void* nZone::cLayoutElement::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::cLayoutElement::DTI)->memAlloc(sz, align, ::nZone::cLayoutElement::DTI.mID);
}

void* nZone::cLayoutElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

void nZone::cLayoutElement::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::cLayoutElement::DTI)->memFree(p_addr);
}

nZone::cLayoutElement::cLayoutElement() {
    mpOwner = nullptr;
    mpShapeInfo = nullptr;
    mPriority = 512;
    mContentsPoolID = -1;
    mContentsPoolGroupID = -1;
    mpContentsPool = nullptr;
    mIsEnable = true;
    mIsDynamic = false;
    mIndex = 0;
    mLayoutGroupIndex = 0;
    mIndexOfLayoutGroup = 0;
    mpExtendObj = nullptr;
    mUniqueID = 4294967295;
    mGroupID = -1;
    mFlgShallowCopyShape = false;
    mpDynamicBVHNode = nullptr;
}

nZone::cLayoutElement::~cLayoutElement() {
    if (!mFlgShallowCopyShape) {
        if (mpShapeInfo != nullptr) {
            delete mpShapeInfo;
            mpShapeInfo = nullptr;
        }
    }
    mpShapeInfo = nullptr;
    mFlgShallowCopyShape = false;
    if (mpExtendObj == nullptr) {
        return;
    }
    delete mpExtendObj;
    mpExtendObj = nullptr;
}

void nZone::cLayoutElement::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mpOwner", reinterpret_cast<MtObject* *>(&mpOwner), 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpContentsPool", reinterpret_cast<MtObject* *>(&mpContentsPool), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_S32, "mContentsPoolID", reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::getContentsPoolID), reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::setContentsPoolID), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mLayoutGroupIndex", &mLayoutGroupIndex, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIndexOfLayoutGroup", &mIndexOfLayoutGroup, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mUniqueID", &mUniqueID, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mGroupID", &mGroupID, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_S32, ::nZone::cLayoutElement::PROP_TITLE_CONTENTS_GROUP_ID, reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::getContentsPoolGroupIDForUI), reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::setContentsPoolGroupIDForUI), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_S32, ::nZone::cLayoutElement::PROP_TITLE_CONTENTS_GROUP_ID_DIRECT, reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::getContentsPoolGroupIDForUI), reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::setContentsPoolGroupIDForUI), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsEnable", &mIsEnable, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsDynamic", &mIsDynamic, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpExtendObj", &mpExtendObj, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, ::nZone::cLayoutElement::PROP_TITLE_SHAPE_TYPE, reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::getShapeTypeInterface), reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::setShapeTypeInterface), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_CLASSREF, "mpShapeInfo", reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::getShapeInfo), reinterpret_cast<MT_MFUNC>(&::nZone::cLayoutElement::setShapeInfo), 132u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
}

static auto ddon_emit_0x01b88e20 __attribute__((used)) = &nZone::cLayoutElement::getContentsPoolID;

void nZone::cLayoutElement::setContentsPoolID(s32 id) {
    if (mpContentsPool != nullptr) {
        if (id > -1) {
            if (id < static_cast<int>(mpContentsPool->mContentsListArray.mLength)) {
                mContentsPoolID = id;
            }
        }
    } else {
        mContentsPoolID = id;
    }
}

s32 nZone::cLayoutElement::getContentsPoolGroupIDForUI() const {
    return mContentsPoolGroupID;
}

void nZone::cLayoutElement::setContentsPoolGroupIDForUI(s32 groupID) {
    if (mpContentsPool == nullptr) {
        mContentsPoolGroupID = groupID;
    } else if (mContentsPoolGroupID != groupID) {
        const u32 t0 = mpContentsPool->mContentsListArray.length();
        for (u32 t1 = 0; t1 < t0; t1++) {
            const nZone::cContentsPool::cContentsList* t2 = static_cast<const nZone::cContentsPool::cContentsList*>(mpContentsPool->mContentsListArray.MtArray::operator[](t1));
            if (t2 != nullptr && t2->mGroupID == groupID) {
                mContentsPoolGroupID = groupID;
                if (static_cast<s32>(t1) >= 0 && static_cast<s32>(t0) > static_cast<s32>(t1)) {
                    mContentsPoolID = t1;
                }
                return;
            }
        }
    }
}

u32 nZone::cLayoutElement::getShapeTypeInterface() const {
    if (mpShapeInfo != nullptr) {
        return static_cast<u32>(mpShapeInfo->getShapeType());
    } else {
        return 0;
    }
}

void nZone::cLayoutElement::setShapeTypeInterface(u32 type) {
    createShape(type);
}

static auto ddon_emit_0x01b88e60 __attribute__((used)) = &nZone::cLayoutElement::getShapeInfo;

void nZone::cLayoutElement::setShapeInfo(nZone::ShapeInfoBase* pShape) {
    if (pShape == mpShapeInfo) {
        return;
    }
    if (mpShapeInfo != nullptr) {
        delete mpShapeInfo;
    }
    mpShapeInfo = pShape;
}

u32 nZone::cLayoutElement::getShapeType() const {
    if (mpShapeInfo != nullptr) {
        return static_cast<u32>(mpShapeInfo->getShapeType());
    } else {
        return 0;
    }
}

__attribute__((weak)) void nZone::cLayoutElement::createShape(u32 NewShapeType) {
    DDON_STUB("nZone::cLayoutElement::createShape")
    /* stub */
}

s32 nZone::cLayoutElement::getContentsPoolGroupID() const {
    return mContentsPoolGroupID;
}

const nZone::ShapeInfoBase* nZone::cLayoutElement::getShapeInfoResource() const {
    if (mpOwner != nullptr) {
        if (mpOwner->mpNativeResource != nullptr) {
            if (mIndex < mpOwner->mpNativeResource->mLayoutElementsNum) {
                if ((&mpOwner->mpNativeResource->mpLayoutElements[mIndex]) != nullptr) {
                    return mpOwner->mpNativeResource->mpLayoutElements[mIndex].mpShapeInfo;
                }
            }
        }
    }
    return nullptr;
}

cZoneContents* nZone::cLayoutElement::getContents(u32 index) const {
    if (mContentsPoolID > -1) {
        if (mpContentsPool != nullptr) {
            nZone::cContentsPool::cContentsList* pContentsList = static_cast<nZone::cContentsPool::cContentsList*>(mpContentsPool->mContentsListArray.mpArray[static_cast<unsigned int>(mContentsPoolID)]);
            if (pContentsList != nullptr) {
                if (index < pContentsList->mZoneContentsArray.mLength) {
                    return static_cast<cZoneContents*>(pContentsList->mZoneContentsArray.mpArray[index]);
                }
            }
            return nullptr;
        }
    }
    return nullptr;
}

nZone::cContentsPool::cContentsList* nZone::cLayoutElement::getContentsList() const {
    if (mContentsPoolID > -1) {
        if (mpContentsPool != nullptr) {
            return static_cast<nZone::cContentsPool::cContentsList*>(mpContentsPool->mContentsListArray.mpArray[static_cast<unsigned int>(mContentsPoolID)]);
        }
    }
    return nullptr;
}

u32 nZone::cLayoutElement::getContentsNum() const {
    if (mContentsPoolID > -1) {
        if (mpContentsPool != nullptr) {
            nZone::cContentsPool::cContentsList* pContentsList = static_cast<nZone::cContentsPool::cContentsList*>(mpContentsPool->mContentsListArray.mpArray[static_cast<unsigned int>(mContentsPoolID)]);
            if (pContentsList != nullptr) {
                return pContentsList->mZoneContentsArray.mLength;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

cZoneContents* nZone::cLayoutElement::getContents(const MtDTI& contentsDti, u32 SearchStartIndex) const {
    const u32 TargetIndex = getContentsIndex(contentsDti, SearchStartIndex);
    return getContents(TargetIndex);
}

u32 nZone::cLayoutElement::getContentsIndex(const MtDTI& contentsDti, u32 SearchStartIndex) const {
    const u32 ContentsNum = getContentsNum();
    for (u32 i = SearchStartIndex; i < ContentsNum; ++i) {
        cZoneContents* pContents = getContents(i);
        if (pContents == nullptr) {
            continue;
        }
        if (pContents->getDTI().getID() == contentsDti.getID()) {
            return i;
        }
    }
    return static_cast<u32>(-1);
}

void nZone::cLayoutElement::setEnable(bool flag) {
    mIsEnable = flag;
    if (mpExtendObj == nullptr) {
        return;
    }
    if (!mpExtendObj->isKindOf(cZoneExtendObject::DTI)) {
        return;
    }
    static_cast<cZoneExtendObject*>(mpExtendObj)->evChangeEnable(flag);
}

bool nZone::cLayoutElement::isEnable() const {
    if (mIsEnable) {
        if (mpOwner != nullptr) {
            const cZoneLayout::cInGameGroupManager* pGroupManager = mpOwner->getGroupManagerFromLayoutConst(*this);
            if (pGroupManager != nullptr) {
                return pGroupManager->mFlgEnable;
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void nZone::cLayoutElement::setDynamic(bool flag) {
    if (mpShapeInfo != nullptr) {
        if (!mpShapeInfo->mIsNativeData) {
            if (!flag) {
                if (mIsDynamic) {
                    mIsDynamic = flag;
                    if (mpOwner != nullptr) {
                        mpOwner->requestUpdateDBVT(*this);
                    }
                }
            } else {
                mIsDynamic = flag;
                if (mpOwner != nullptr) {
                    mpOwner->requestUpdateDBVT(*this);
                }
            }
        }
    } else {
        if (!flag) {
            if (mIsDynamic) {
                mIsDynamic = flag;
                if (mpOwner != nullptr) {
                    mpOwner->requestUpdateDBVT(*this);
                }
            }
        } else {
            mIsDynamic = flag;
            if (mpOwner != nullptr) {
                mpOwner->requestUpdateDBVT(*this);
            }
        }
    }
}

void nZone::cLayoutElement::copy(nZone::cLayoutElement* pE) {
    if (pE == nullptr) {
        return;
    }
    mPriority = pE->mPriority;
    mIsEnable = pE->mIsEnable;
    nZone::ShapeInfoBase* t0 = pE->mpShapeInfo;
    if (t0 != nullptr) {
        createShape(static_cast<u32>(t0->getShapeType()));
        if (mpShapeInfo != nullptr) {
            mpShapeInfo->copy(*t0);
        }
    } else {
        if (!mFlgShallowCopyShape) {
            if (mpShapeInfo != nullptr) {
                delete mpShapeInfo;
                mpShapeInfo = nullptr;
            }
        } else {
            mpShapeInfo = nullptr;
        }
    }
    mFlgShallowCopyShape = false;
    copyContents(pE);
}

void nZone::cLayoutElement::copyContents(nZone::cLayoutElement* pSrcElement) {
    if (pSrcElement == nullptr) {
        return;
    }
    cContentsPool::cContentsList* pSrcContentsList = pSrcElement->getUseContentsList();
    copyContents(pSrcContentsList);
}

__attribute__((weak)) void nZone::cLayoutElement::copyFromSystem(cZoneLayout* pOwner, nZone::cLayoutElement& src, nZone::cContentsPool& ContentsPool, u32 LayoutIndex, bool FlgCopyShallow) {
    DDON_STUB("nZone::cLayoutElement::copyFromSystem")
    /* stub */
}

bool nZone::cLayoutElement::loadBeforeAllocateAlign16(nCollisionUtil::LoadBuffer& buffer, u32 ShapeType) {
    deleteShape();
    bool FlgAllocate = true;
    switch (ShapeType) {
    case nZone::ShapeInfoBase::SHAPE_TYPE_NONE:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoBase>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_AREA:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoArea>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_AABB:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoAABB>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_OBB:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoOBB>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_SPHERE:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoSphere>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_CAPSULE:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoCapsule>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_CYLINDER:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoCylinder>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_POINT:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoPoint>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_LINE:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoLine>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_PANEL:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoPanel>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_CONE:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoCone>(1);
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_GLOBAL:
        mpShapeInfo = buffer.allocateNewBy<nZone::ShapeInfoGlobal>(1);
        break;
    default:
        FlgAllocate = false;
        break;
    }
    if (FlgAllocate && mpShapeInfo == nullptr) {
        return false;
    }
    mFlgShallowCopyShape = true;
    return true;
}

bool nZone::cLayoutElement::loadBinary(MtDataReader& r) {
    mPriority = r.readS32();
    if (mpShapeInfo != nullptr) {
        mpShapeInfo->loadBinary(r);
    }
    mContentsPoolID = r.readS32();
    mContentsPoolGroupID = r.readS32();
    mIsEnable = r.readU8() == 1;
    mIndex = r.readU32();
    mLayoutGroupIndex = r.readU32();
    mIndexOfLayoutGroup = r.readU32();
    mUniqueID = r.readU32();
    mGroupID = r.readS32();
    const u8 EnableExtend = r.readU8();
    if (EnableExtend == 1) {
        ::MtSerializer sz(65536);
        mpExtendObj = sz.deserializeBinary(r, static_cast<u16>(0), nullptr, ::MtSerializer::MODE_STATE);
        if (mpExtendObj == nullptr) {
            return false;
        }
        if (mpExtendObj->isKindOf(::cZoneExtendObject::DTI)) {
            static_cast< ::cZoneExtendObject*>(mpExtendObj)->registerOwner(this);
        }
    }
    return true;
}

bool nZone::cLayoutElement::saveBinary(MtDataWriter& w) {
    w.writeS32(mPriority);
    if (mpShapeInfo != nullptr) {
        mpShapeInfo->saveBinary(w);
    }
    w.writeS32(mContentsPoolID);
    w.writeS32(mContentsPoolGroupID);
    w.writeU8(mIsEnable);
    w.writeU32(mIndex);
    w.writeU32(mLayoutGroupIndex);
    w.writeU32(mIndexOfLayoutGroup);
    w.writeU32(mUniqueID);
    w.writeS32(mGroupID);
    if (mpExtendObj != nullptr) {
        w.writeU8(1);
        MtSerializer sz(65536);
        if (!sz.serializeBinary(w, static_cast<u16>(0), mpExtendObj, ::MtSerializer::MODE_STATE, static_cast<const MtDTI*>(nullptr))) {
            return false;
        }
    } else {
        w.writeU8(0);
    }
    return true;
}

void nZone::cLayoutElement::repairShapeByResource() {
    if (mpShapeInfo == nullptr) {
        return;
    }
    if (mpOwner != nullptr) {
        if (mpOwner->mpNativeResource != nullptr) {
            if (mIndex < mpOwner->mpNativeResource->mLayoutElementsNum) {
                if ((&mpOwner->mpNativeResource->mpLayoutElements[mIndex]) != nullptr) {
                    const nZone::ShapeInfoBase* pOrignalShape = mpOwner->mpNativeResource->mpLayoutElements[mIndex].mpShapeInfo;
                    if (pOrignalShape != nullptr) {
                        createShape(static_cast<u32>(pOrignalShape->getShapeType()));
                        if (mpShapeInfo != nullptr) {
                            mpShapeInfo->copy(*pOrignalShape);
                        }
                    } else {
                        delete mpShapeInfo;
                        mpShapeInfo = nullptr;
                    }
                } else {
                    delete mpShapeInfo;
                    mpShapeInfo = nullptr;
                }
            } else {
                delete mpShapeInfo;
                mpShapeInfo = nullptr;
            }
        } else {
            delete mpShapeInfo;
            mpShapeInfo = nullptr;
        }
    } else {
        delete mpShapeInfo;
        mpShapeInfo = nullptr;
    }
}

MtObject* nZone::cAllocaterIntermediate::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& nZone::ShapeInfoBase::getDTI() const {
    return nZone::ShapeInfoBase::DTI;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoBase::getShapeType() const {
    return SHAPE_TYPE_NONE;
}

bool nZone::ShapeInfoBase::isHit(const MtVector3& pos) const {
    return false;
}

bool nZone::ShapeInfoBase::isHitLineSegment(const MtLineSegment& ls) const {
    return false;
}

bool nZone::ShapeInfoBase::isHitConvex(const MtGeomConvex& convex) const {
    return false;
}

bool nZone::ShapeInfoBase::isIntersectAABB(const MtAABB& aabb) const {
    return false;
}

bool nZone::ShapeInfoBase::getClosest(const MtVector3& pos, MtContact& contact) const {
    return false;
}

bool nZone::ShapeInfoBase::isGetAABB() const {
    return false;
}

MtAABB nZone::ShapeInfoBase::getAABB() const {
    return ::MtAABB::Zero;
}

bool nZone::ShapeInfoBase::isGetBoundingSphere() const {
    return false;
}

MtSphere nZone::ShapeInfoBase::getBoundingSphere() const {
    return MtSphere(MtVector3(0.0f, 50.0f, 0.0f), 50.0f);
}

MtVector3 nZone::ShapeInfoBase::getCenterPos() const {
    return ::MtVector3(0.0f, 50.0f, 0.0f);
}

void nZone::ShapeInfoBase::rotationAngle(const MtVector3& RotateRadian) {
    MtMatrix m;
    m.setRotateXYZ(RotateRadian);
    rotation(m);
}

void nZone::ShapeInfoBase::rotationAngle(nZone::ShapeInfoBase& OutputShape, const MtVector3& RotateRadian) const {
    MtMatrix m;
    m.setRotateXYZ(RotateRadian);
    rotation(OutputShape, m);
}

const MtDTI& nZone::ShapeInfoArea::getDTI() const {
    return nZone::ShapeInfoArea::DTI;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoArea::getShapeType() const {
    return SHAPE_TYPE_AREA;
}

void nZone::ShapeInfoArea::rotationAngle(const MtVector3& RotateRadian) {
    MtMatrix m;
    m.setRotateY(RotateRadian.y);
    rotation(m);
}

void nZone::ShapeInfoArea::rotationAngle(nZone::ShapeInfoBase& OutputShape, const MtVector3& RotateRadian) const {
    MtMatrix m;
    m.setRotateY(RotateRadian.y);
    rotation(OutputShape, m);
}

const MtDTI& nZone::ShapeInfoAABB::getDTI() const {
    return nZone::ShapeInfoAABB::DTI;
}

void nZone::ShapeInfoAABB::applyWorldOffset(const MtVector3& offset) {
    mAABB.minpos.x = offset.x + mAABB.minpos.x;
    mAABB.minpos.y = offset.y + mAABB.minpos.y;
    mAABB.minpos.z = offset.z + mAABB.minpos.z;
    mAABB.maxpos.x = offset.x + mAABB.maxpos.x;
    mAABB.maxpos.y = offset.y + mAABB.maxpos.y;
    mAABB.maxpos.z = offset.z + mAABB.maxpos.z;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoAABB::getShapeType() const {
    return SHAPE_TYPE_AABB;
}

const MtDTI& nZone::ShapeInfoOBB::getDTI() const {
    return nZone::ShapeInfoOBB::DTI;
}

void nZone::ShapeInfoOBB::applyWorldOffset(const MtVector3& offset) {
    mOBB.coord.m[3] += MtVector4(offset, 0.0f);
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoOBB::getShapeType() const {
    return SHAPE_TYPE_OBB;
}

const MtDTI& nZone::ShapeInfoSphere::getDTI() const {
    return nZone::ShapeInfoSphere::DTI;
}

void nZone::ShapeInfoSphere::applyWorldOffset(const MtVector3& offset) {
    const f32 t0 = offset.y;
    const f32 t1 = offset.z;
    mSphere.pos.x = mSphere.pos.x + offset.x;
    mSphere.pos.y = mSphere.pos.y + t0;
    mSphere.pos.z = mSphere.pos.z + t1;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoSphere::getShapeType() const {
    return SHAPE_TYPE_SPHERE;
}

const MtDTI& nZone::ShapeInfoCapsule::getDTI() const {
    return nZone::ShapeInfoCapsule::DTI;
}

void nZone::ShapeInfoCapsule::applyWorldOffset(const MtVector3& offset) {
    mCapsule.p0.x = offset.x + mCapsule.p0.x;
    mCapsule.p0.y = offset.y + mCapsule.p0.y;
    mCapsule.p0.z = offset.z + mCapsule.p0.z;
    mCapsule.p1.x = offset.x + mCapsule.p1.x;
    mCapsule.p1.y = offset.y + mCapsule.p1.y;
    mCapsule.p1.z = offset.z + mCapsule.p1.z;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoCapsule::getShapeType() const {
    return SHAPE_TYPE_CAPSULE;
}

const MtDTI& nZone::ShapeInfoCylinder::getDTI() const {
    return nZone::ShapeInfoCylinder::DTI;
}

void nZone::ShapeInfoCylinder::applyWorldOffset(const MtVector3& offset) {
    const f32 t0 = offset.y;
    const f32 t1 = offset.z;
    mCylinder.p0.x = offset.x + mCylinder.p0.x;
    mCylinder.p0.y = t0 + mCylinder.p0.y;
    mCylinder.p0.z = t1 + mCylinder.p0.z;
    mCylinder.p0.pad_ = 0.0f;
    const f32 t2 = offset.y;
    const f32 t3 = offset.z;
    mCylinder.p1.x = offset.x + mCylinder.p1.x;
    mCylinder.p1.y = t2 + mCylinder.p1.y;
    mCylinder.p1.z = t3 + mCylinder.p1.z;
    mCylinder.p1.pad_ = 0.0f;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoCylinder::getShapeType() const {
    return SHAPE_TYPE_CYLINDER;
}

const MtDTI& nZone::ShapeInfoCone::getDTI() const {
    return nZone::ShapeInfoCone::DTI;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoCone::getShapeType() const {
    return SHAPE_TYPE_CONE;
}

const MtDTI& nZone::ShapeInfoPoint::getDTI() const {
    return nZone::ShapeInfoPoint::DTI;
}

void nZone::ShapeInfoPoint::applyWorldOffset(const MtVector3& offset) {
    mPos.x = offset.x + mPos.x;
    mPos.y = offset.y + mPos.y;
    mPos.z = offset.z + mPos.z;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoPoint::getShapeType() const {
    return SHAPE_TYPE_POINT;
}

bool nZone::ShapeInfoPoint::isGetAABB() const {
    return true;
}

MtAABB nZone::ShapeInfoPoint::getAABB() const {
    return ::MtAABB(::MtVector3(mPos.x + -1.0f, mPos.y + -1.0f, -1.0f + mPos.z), ::MtVector3(mPos.x + 1.0f, mPos.y + 1.0f, mPos.z + 1.0f));
}

MtVector3 nZone::ShapeInfoPoint::getCenterPos() const {
    return mPos;
}

void nZone::ShapeInfoPoint::setCenterPos(const MtVector3& pos) {
    mPos.x = pos.x;
    mPos.y = pos.y;
    mPos.z = pos.z;
    mPos.pad_ = 0.0f;
}

const MtDTI& nZone::ShapeInfoLine::getDTI() const {
    return nZone::ShapeInfoLine::DTI;
}

void nZone::ShapeInfoLine::applyWorldOffset(const MtVector3& offset) {
    mLineSegment.p0.x = offset.x + mLineSegment.p0.x;
    mLineSegment.p0.y = offset.y + mLineSegment.p0.y;
    mLineSegment.p0.z = offset.z + mLineSegment.p0.z;
    mLineSegment.p1.x = offset.x + mLineSegment.p1.x;
    mLineSegment.p1.y = offset.y + mLineSegment.p1.y;
    mLineSegment.p1.z = offset.z + mLineSegment.p1.z;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoLine::getShapeType() const {
    return SHAPE_TYPE_LINE;
}

const MtDTI& nZone::ShapeInfoPanel::getDTI() const {
    return nZone::ShapeInfoPanel::DTI;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoPanel::getShapeType() const {
    return SHAPE_TYPE_PANEL;
}

const MtDTI& nZone::ShapeInfoGlobal::getDTI() const {
    return nZone::ShapeInfoGlobal::DTI;
}

nZone::ShapeInfoBase::SHAPE_TYPE nZone::ShapeInfoGlobal::getShapeType() const {
    return SHAPE_TYPE_GLOBAL;
}

MtVector3 nZone::ShapeInfoGlobal::getCenterPos() const {
    return ::MtVector3::Zero;
}

const MtDTI& nZone::cContentsPool::cContentsList::getDTI() const {
    return nZone::cContentsPool::cContentsList::DTI;
}

const MtDTI& nZone::cContentsPool::getDTI() const {
    return nZone::cContentsPool::DTI;
}

const MtDTI& nZone::cLayoutElement::getDTI() const {
    return nZone::cLayoutElement::DTI;
}

inline nZone::ShapeInfoBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoBase::MyDTI nZone::ShapeInfoBase::DTI("nZone::ShapeInfoBase", &::MtObject::DTI, 16ul, 0u, 0u);

inline nZone::ShapeInfoArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoArea::MyDTI nZone::ShapeInfoArea::DTI("nZone::ShapeInfoArea", &::nZone::ShapeInfoBase::DTI, 112ul, 0u, 0u);

inline nZone::ShapeInfoAABB::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoAABB::MyDTI nZone::ShapeInfoAABB::DTI("nZone::ShapeInfoAABB", &::nZone::ShapeInfoBase::DTI, 64ul, 0u, 0u);

inline nZone::ShapeInfoOBB::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoOBB::MyDTI nZone::ShapeInfoOBB::DTI("nZone::ShapeInfoOBB", &::nZone::ShapeInfoBase::DTI, 112ul, 0u, 0u);

inline nZone::ShapeInfoSphere::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoSphere::MyDTI nZone::ShapeInfoSphere::DTI("nZone::ShapeInfoSphere", &::nZone::ShapeInfoBase::DTI, 32ul, 0u, 0u);

inline nZone::ShapeInfoCapsule::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoCapsule::MyDTI nZone::ShapeInfoCapsule::DTI("nZone::ShapeInfoCapsule", &::nZone::ShapeInfoBase::DTI, 64ul, 0u, 0u);

inline nZone::ShapeInfoCylinder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoCylinder::MyDTI nZone::ShapeInfoCylinder::DTI("nZone::ShapeInfoCylinder", &::nZone::ShapeInfoBase::DTI, 64ul, 0u, 0u);

inline nZone::ShapeInfoCone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoCone::MyDTI nZone::ShapeInfoCone::DTI("nZone::ShapeInfoCone", &::nZone::ShapeInfoBase::DTI, 64ul, 0u, 0u);

inline nZone::ShapeInfoPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoPoint::MyDTI nZone::ShapeInfoPoint::DTI("nZone::ShapeInfoPoint", &::nZone::ShapeInfoBase::DTI, 32ul, 0u, 0u);

inline nZone::ShapeInfoLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoLine::MyDTI nZone::ShapeInfoLine::DTI("nZone::ShapeInfoLine", &::nZone::ShapeInfoBase::DTI, 48ul, 0u, 0u);

inline nZone::ShapeInfoPanel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoPanel::MyDTI nZone::ShapeInfoPanel::DTI("nZone::ShapeInfoPanel", &::nZone::ShapeInfoBase::DTI, 80ul, 0u, 0u);

inline nZone::ShapeInfoGlobal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::ShapeInfoGlobal::MyDTI nZone::ShapeInfoGlobal::DTI("nZone::ShapeInfoGlobal", &::nZone::ShapeInfoBase::DTI, 16ul, 0u, 0u);

inline nZone::cContentsPool::cContentsList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::cContentsPool::cContentsList::MyDTI nZone::cContentsPool::cContentsList::DTI("nZone::cContentsPool::cContentsList", &::MtObject::DTI, 128ul, 0u, 0u);

inline nZone::cContentsPool::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::cContentsPool::MyDTI nZone::cContentsPool::DTI("nZone::cContentsPool", &::MtObject::DTI, 48ul, 0u, 0u);

inline nZone::cLayoutElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::cLayoutElement::MyDTI nZone::cLayoutElement::DTI("nZone::cLayoutElement", &::MtObject::DTI, 88ul, 0u, 0u);

inline nZone::cAllocaterIntermediate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nZone::cAllocaterIntermediate::MyDTI nZone::cAllocaterIntermediate::DTI("nZone::cAllocaterIntermediate", &::MtObject::DTI, 8ul, 0u, 1u);

inline MtVector3 nZone::ShapeInfoArea::calcCenterNoRepairY() const {
    MtVector3 center = MtVector3::Zero;
    for (u32 i = 0; i < VERTEX_NUM; ++i) {
        center += mVertex[i];
    }
    return center * 0.25f;
}

inline bool nZone::ShapeInfoArea::isInnerY(const MtVector3& pos) const {
    const f32 Top = mBottom + mHeight;
    const f32 Bottom = mBottom;
    if (pos.y < Bottom || pos.y > Top) {
        return false;
    }
    return true;
}

inline nZone::ShapeInfoArea::cTrianglePillar::cTrianglePillar(const MtTriangle& BottomTriangle, f32 Height) : mBottomTriangle(BottomTriangle), mHeightOffset(0.0f, Height, 0.0f) {
    // unproven
}

inline void* nZone::ShapeInfoGlobal::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoGlobal::DTI)->memAlloc(sz, align, ::nZone::ShapeInfoGlobal::DTI.getID());
}

inline void nZone::cContentsPool::cContentsList::copyGroupID(nZone::cContentsPool::cContentsList& source) {
    mGroupID = source.mGroupID;
}

inline void nZone::cLayoutElement::copyContents(nZone::cContentsPool::cContentsList* pSrcContentsList) {
    cContentsPool::cContentsList* pDestContentsList = getUseContentsList();
    if (pSrcContentsList == nullptr || pDestContentsList == nullptr) {
        return;
    }
    const u32 ContentsNum = pSrcContentsList->getZoneContentsNum();
    pDestContentsList->mZoneContentsArray.resize(ContentsNum);
    for (u32 j = 0; j < ContentsNum; ++j) {
        cZoneContents* pSrcContents = pSrcContentsList->getZoneContents(j);
        if (pSrcContents == nullptr) {
            continue;
        }
        cZoneContents* pDestContents = pDestContentsList->getZoneContents(j);
        if (pDestContents == nullptr) {
            pDestContents = static_cast<cZoneContents*>(pSrcContents->getDTI().newInstance());
            pDestContentsList->mZoneContentsArray[j] = pDestContents;
        }
        pDestContents->copyMainFromGame(pSrcContents);
    }
}

template MtTypedArray<nZone::cContentsPool::cContentsList>::~MtTypedArray();

template MtCollisionUtil::EpaFace* MtCollisionEpa<nZone::ShapeInfoArea::cTrianglePillar, MtGeomConvex>::addFace(unsigned short, unsigned short, unsigned short);

template MtCollisionUtil::EpaFace* MtCollisionEpa<nZone::ShapeInfoArea, MtGeomConvex>::addFace(unsigned short, unsigned short, unsigned short);

template bool MtCollisionEpa<nZone::ShapeInfoArea::cTrianglePillar, MtGeomConvex>::getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<nZone::ShapeInfoArea::cTrianglePillar, MtGeomConvex>&, MtCollisionUtil::MtSimplexSolver&, MtContact&, MtContact&);

template bool MtCollisionEpa<nZone::ShapeInfoArea, MtGeomConvex>::getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<nZone::ShapeInfoArea, MtGeomConvex>&, MtCollisionUtil::MtSimplexSolver&, MtContact&, MtContact&);

template bool MtCollisionEpa<nZone::ShapeInfoArea::cTrianglePillar, MtGeomConvex>::isInsideOriginInTetrahedron(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&);

template bool MtCollisionEpa<nZone::ShapeInfoArea, MtGeomConvex>::isInsideOriginInTetrahedron(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&);

template bool MtCollisionEpa<nZone::ShapeInfoArea::cTrianglePillar, MtGeomConvex>::makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<nZone::ShapeInfoArea::cTrianglePillar, MtGeomConvex>&, MtCollisionUtil::MtSimplexSolver&);

template bool MtCollisionEpa<nZone::ShapeInfoArea, MtGeomConvex>::makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<nZone::ShapeInfoArea, MtGeomConvex>&, MtCollisionUtil::MtSimplexSolver&);

template void MtCollisionEpa<nZone::ShapeInfoArea::cTrianglePillar, MtGeomConvex>::searchExpandEdge(MtCollisionUtil::EpaFace&, unsigned int, const MtVector3&, unsigned int);

template void MtCollisionEpa<nZone::ShapeInfoArea, MtGeomConvex>::searchExpandEdge(MtCollisionUtil::EpaFace&, unsigned int, const MtVector3&, unsigned int);

template <typename CONVEX0, typename CONVEX1>
bool MtCollisionGjk::closest(const CONVEX0& Geom0, const CONVEX1& Geom1, MtContact* pContact0, MtContact* pContact1) {
    MtCollisionUtil::MtMinkowskiDiffBase<CONVEX0, CONVEX1> cso(&Geom0, &Geom1);
    mSolver.init();
    const MtVector3 pos0 = Geom0.getInternalPos();
    const MtVector3 pos1 = Geom1.getInternalPos();
    const MtVector3 csoCenter = -(pos1 - pos0);
    MtVector3 SeparateAxisN = csoCenter.normalize();
    MtVector3 SeparateAxis = csoCenter;
    MtVector3 w = cso.getSupportMargin(-SeparateAxisN);
    MtVector3 v0 = cso.getLastSupportA();
    MtVector3 v1 = cso.getLastSupportB();
    for (u32 i = 0; i < mIteration; i++) {
        if (isEndGjkLoop(SeparateAxis, w, 0.0001f)) {
            if (i == 0) {
                mSolver.addVertex(w, v0, v1);
            }
            break;
        }
        if (!mSolver.addVertex(w, v0, v1)) {
            break;
        }
        testDrawSolverVertex(mSolver, i, MtVector3::Zero);
        if (!mSolver.update(SeparateAxis, i)) {
            return false;
        }
        if (mEpsilon > SeparateAxis.lengthSq()) {
            break;
        }
        SeparateAxisN = SeparateAxis.normalizeFast();
        w = cso.getSupportMargin(-SeparateAxisN);
        v0 = cso.getLastSupportA();
        v1 = cso.getLastSupportB();
    }
    bool FlgHit = false;
    if (mEpsilon > SeparateAxis.lengthSq()) {
        FlgHit = true;
    }
    if (FlgHit) {
        if (pContact0 != nullptr || pContact1 != nullptr) {
            MtCollisionEpa<CONVEX0, CONVEX1> epa(mEpaEpsilon);
            MtContact contactA;
            MtContact contactB;
            const bool FlgRet = epa.getPenetrateDepth(cso, mSolver, contactA, contactB);
            if (pContact0 != nullptr) {
                *pContact0 = contactA;
            }
            if (pContact1 != nullptr) {
                *pContact1 = contactB;
            }
            return FlgRet;
        }
        return true;
    }
    if (pContact0 != nullptr || pContact1 != nullptr) {
        MtVector3 posA;
        MtVector3 posB;
        MtVector3 normalA;
        MtVector3 normalB;
        mSolver.getClosestPosRegistedSimplex(posA, posB, normalA, normalB, MtVector3::Zero, MtVector3::Zero);
        if (pContact0 != nullptr) {
            pContact0->initialize(posA, normalA.normalize(), normalA.length(), 0.0f, false);
        }
        if (pContact1 != nullptr) {
            pContact1->initialize(posB, normalB.normalize(), normalB.length(), 0.0f, false);
        }
    }
    return false;
}

template bool MtCollisionGjk::closest(const nZone::ShapeInfoArea&, const MtGeomConvex&, MtContact*, MtContact*);

