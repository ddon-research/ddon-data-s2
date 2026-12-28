// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomLineSegment.h"
#include "MtAllocator.h"
#include "MtCollision.h"
#include "MtDTI.h"
#include "MtDataReader.h"
#include "MtDataWriter.h"
#include "MtGeometry3D.h"
#include "MtMath.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtPrimitive3D.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline MtGeomLineSegment::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomLineSegment::MyDTI MtGeomLineSegment::DTI("MtGeomLineSegment", &::MtGeomConvex::DTI, 48ul, 0u, 0u);

MtObject* MtGeomLineSegment::MyDTI::newInstance() const {
    return new (16u) MtGeomLineSegment;
}

void* MtGeomLineSegment::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomLineSegment::DTI)->memAlloc(sz, align, MtGeomLineSegment::DTI.mID);
}

void MtGeomLineSegment::load(MtDataReader& fin) {
    mLineSegment.p0.x = fin.readF32();
    mLineSegment.p1.x = fin.readF32();
    mLineSegment.p0.y = fin.readF32();
    mLineSegment.p1.y = fin.readF32();
    mLineSegment.p0.z = fin.readF32();
    mLineSegment.p1.z = fin.readF32();
    mLineSegment.p0.pad_ = fin.readF32();
    mLineSegment.p1.pad_ = fin.readF32();
}

void MtGeomLineSegment::save(MtDataWriter& fout) {
    fout.writeF32(mLineSegment.p0.x);
    fout.writeF32(mLineSegment.p1.x);
    fout.writeF32(mLineSegment.p0.y);
    fout.writeF32(mLineSegment.p1.y);
    fout.writeF32(mLineSegment.p0.z);
    fout.writeF32(mLineSegment.p1.z);
    fout.writeF32(mLineSegment.p0.pad_);
    fout.writeF32(mLineSegment.p1.pad_);
}

void MtGeomLineSegment::createProperty(MtPropertyList& s) {
    this->MtGeomConvex::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLineSegment.p0", &mLineSegment.p0, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLineSegment.p1", &mLineSegment.p1, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLineSegment", &mLineSegment, 0u, 0u);
}

const MtDTI& MtGeomLineSegment::getDTI() const {
    return MtGeomLineSegment::DTI;
}

void MtGeomLineSegment::getBoundingAABB(MtAABB& aabb) const {
    mLineSegment.getBoundingAABB(aabb);
}

void MtGeomLineSegment::getBoundingSphere(MtSphere& sphere) const {
    const f32 t0 = mLineSegment.p1.x;
    const f32 t1 = mLineSegment.p0.x;
    const f32 t2 = mLineSegment.p0.y;
    const f32 t3 = mLineSegment.p1.y;
    const f32 t4 = mLineSegment.p1.z;
    const f32 t5 = mLineSegment.p0.z;
    sphere.pos.x = t1 + (0.5f * (t0 - t1));
    sphere.pos.y = t2 + (0.5f * (t3 - t2));
    sphere.pos.z = t5 + (0.5f * (t4 - t5));
    sphere.r = 0.5f * __builtin_sqrtf((((t0 - t1) * (t0 - t1)) + ((t3 - t2) * (t3 - t2))) + ((t4 - t5) * (t4 - t5)));
}

bool MtGeomLineSegment::isDegeneracy() const {
    return 1.1920929e-7f > ((((mLineSegment.p1.x - mLineSegment.p0.x) * (mLineSegment.p1.x - mLineSegment.p0.x)) + ((mLineSegment.p1.y - mLineSegment.p0.y) * (mLineSegment.p1.y - mLineSegment.p0.y))) + ((mLineSegment.p1.z - mLineSegment.p0.z) * (mLineSegment.p1.z - mLineSegment.p0.z)));
}

void MtGeomLineSegment::transform(const MtGeometry& input, const MtMatrix& transform_matrix) {
    const MtGeomLineSegment& t0 = static_cast<const MtGeomLineSegment&>(input);
    const MtMatrix& t1 = transform_matrix;
    const f32 t2 = t1.m[3].x + ((t0.mLineSegment.p0.x * t1.m[0].x + t0.mLineSegment.p0.y * t1.m[1].x) + t1.m[2].x * t0.mLineSegment.p0.z);
    const f32 t3 = t1.m[3].y + ((t0.mLineSegment.p0.x * t1.m[0].y + t0.mLineSegment.p0.y * t1.m[1].y) + t1.m[2].y * t0.mLineSegment.p0.z);
    const f32 t4 = t1.m[3].z + ((t0.mLineSegment.p0.x * t1.m[0].z + t0.mLineSegment.p0.y * t1.m[1].z) + t1.m[2].z * t0.mLineSegment.p0.z);
    const f32 t5 = t1.m[3].x + ((t0.mLineSegment.p1.x * t1.m[0].x + t0.mLineSegment.p1.y * t1.m[1].x) + t1.m[2].x * t0.mLineSegment.p1.z);
    const f32 t6 = t1.m[3].y + ((t0.mLineSegment.p1.x * t1.m[0].y + t0.mLineSegment.p1.y * t1.m[1].y) + t1.m[2].y * t0.mLineSegment.p1.z);
    const f32 t7 = t1.m[3].z + ((t0.mLineSegment.p1.x * t1.m[0].z + t0.mLineSegment.p1.y * t1.m[1].z) + t1.m[2].z * t0.mLineSegment.p1.z);
    mLineSegment.p0.x = t2;
    mLineSegment.p0.y = t3;
    mLineSegment.p0.z = t4;
    mLineSegment.p0.pad_ = 0.0f;
    mLineSegment.p1.x = t5;
    mLineSegment.p1.y = t6;
    mLineSegment.p1.z = t7;
    mLineSegment.p1.pad_ = 0.0f;
}

void MtGeomLineSegment::copy(const MtGeometry& input) {
    const MtGeomLineSegment& t1 = static_cast<const MtGeomLineSegment&>(input);
    mLineSegment.p0.x = t1.mLineSegment.p0.x;
    mLineSegment.p0.y = t1.mLineSegment.p0.y;
    mLineSegment.p0.z = t1.mLineSegment.p0.z;
    mLineSegment.p0.pad_ = 0.0f;
    mLineSegment.p1.x = t1.mLineSegment.p1.x;
    mLineSegment.p1.y = t1.mLineSegment.p1.y;
    mLineSegment.p1.z = t1.mLineSegment.p1.z;
    mLineSegment.p1.pad_ = 0.0f;
}

bool MtGeomLineSegment::isIntersect(const MtVector3& pos) const {
    return MtCollision::intersect(mLineSegment, pos, 1.1920929e-7f);
}

bool MtGeomLineSegment::isIntersect(const MtLine& line) const {
    return MtCollision::intersect(mLineSegment, line, 1.1920929e-7f);
}

bool MtGeomLineSegment::isIntersect(const MtRay& ray) const {
    return MtCollision::intersect(mLineSegment, ray, 1.1920929e-7f);
}

bool MtGeomLineSegment::isIntersect(const MtLineSegment& ls) const {
    return MtCollision::intersect(mLineSegment, ls, 1.1920929e-7f);
}

bool MtGeomLineSegment::isIntersect(const MtSphere& sphere) const {
    return MtCollision::intersect(sphere, mLineSegment);
}

bool MtGeomLineSegment::isIntersect(const MtCapsule& capsule) const {
    return MtCollision::intersect(capsule, mLineSegment);
}

bool MtGeomLineSegment::isIntersect(const MtAABB& aabb) const {
    return MtCollision::intersect(aabb, mLineSegment);
}

bool MtGeomLineSegment::isIntersect(const MtOBB& obb) const {
    return MtCollision::intersect(obb, mLineSegment);
}

bool MtGeomLineSegment::isIntersect(const MtPlane& plane) const {
    return MtCollision::intersect(mLineSegment, plane);
}

bool MtGeomLineSegment::isIntersect(const MtPlaneXZ& planeXZ) const {
    return false;
}

bool MtGeomLineSegment::isIntersect(const MtTriangle& tri) const {
    return MtCollision::intersect(tri, mLineSegment);
}

bool MtGeomLineSegment::isIntersect(const MtCylinder& cylinder) const {
    return MtCollision::intersect(cylinder, mLineSegment);
}

bool MtGeomLineSegment::getClosest(const MtVector3& pos, MtContact* pContact) const {
    f32 t;
    f32 t1 = MtCollision::sqrDistance(mLineSegment, pos, &t);
    if (pContact != nullptr) {
        float t2 = 1.1920929e-7f;
        f32 t3 = t;
        const f32 t4 = MtVector3::Zero.x;
        pContact->pos.x = t4;
        const f32 t5 = MtVector3::Zero.y;
        pContact->pos.y = t5;
        const f32 t6 = MtVector3::Zero.z;
        pContact->pos.z = t6;
        pContact->pos.pad_ = 0.0f;
        const f32 t7 = MtVector3::Zero.x;
        pContact->normal.x = t7;
        const f32 t8 = MtVector3::Zero.y;
        pContact->normal.y = t8;
        const f32 t9 = MtVector3::Zero.z;
        pContact->normal.z = t9;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t3;
        pContact->bFind = t2 > t1;
        return 1.1920929e-7f > t1;
    } else {
        return 1.1920929e-7f > t1;
    }
}

bool MtGeomLineSegment::getClosest(const MtLine& line, MtContact* pContact) const {
    float t0 = 0.001f;
    f32 t;
    f32 t2 = MtCollision::sqrDistance(mLineSegment, line, &t, static_cast<f32*>(nullptr), t0);
    if (pContact != nullptr) {
        float t3 = 1.1920929e-7f;
        f32 t4 = t;
        const f32 t5 = MtVector3::Zero.x;
        pContact->pos.x = t5;
        const f32 t6 = MtVector3::Zero.y;
        pContact->pos.y = t6;
        const f32 t7 = MtVector3::Zero.z;
        pContact->pos.z = t7;
        pContact->pos.pad_ = 0.0f;
        const f32 t8 = MtVector3::Zero.x;
        pContact->normal.x = t8;
        const f32 t9 = MtVector3::Zero.y;
        pContact->normal.y = t9;
        const f32 t10 = MtVector3::Zero.z;
        pContact->normal.z = t10;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t4;
        pContact->bFind = t3 > t2;
        return 1.1920929e-7f > t2;
    } else {
        return 1.1920929e-7f > t2;
    }
}

bool MtGeomLineSegment::getClosest(const MtRay& ray, MtContact* pContact) const {
    f32 t;
    const f32 t1 = MtCollision::sqrDistance(ray, mLineSegment, nullptr, &t, 0.001f);
    if (pContact != nullptr) {
        const bool ret = 1.1920929e-7f > t1;
        const f32 t2 = t;
        pContact->pos.x = MtVector3::Zero.x;
        pContact->pos.y = MtVector3::Zero.y;
        pContact->pos.z = MtVector3::Zero.z;
        pContact->pos.pad_ = 0.0f;
        pContact->normal.x = MtVector3::Zero.x;
        pContact->normal.y = MtVector3::Zero.y;
        pContact->normal.z = MtVector3::Zero.z;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t2;
        pContact->bFind = ret;
    }
    return 1.1920929e-7f > t1;
}

bool MtGeomLineSegment::getClosest(const MtLineSegment& ls, MtContact* pContact) const {
    float t0 = 0.001f;
    f32 t;
    f32 t2 = MtCollision::sqrDistance(mLineSegment, ls, &t, static_cast<f32*>(nullptr), t0);
    if (pContact != nullptr) {
        float t3 = 1.1920929e-7f;
        f32 t4 = t;
        const f32 t5 = MtVector3::Zero.x;
        pContact->pos.x = t5;
        const f32 t6 = MtVector3::Zero.y;
        pContact->pos.y = t6;
        const f32 t7 = MtVector3::Zero.z;
        pContact->pos.z = t7;
        pContact->pos.pad_ = 0.0f;
        const f32 t8 = MtVector3::Zero.x;
        pContact->normal.x = t8;
        const f32 t9 = MtVector3::Zero.y;
        pContact->normal.y = t9;
        const f32 t10 = MtVector3::Zero.z;
        pContact->normal.z = t10;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t4;
        pContact->bFind = t3 > t2;
        return 1.1920929e-7f > t2;
    } else {
        return 1.1920929e-7f > t2;
    }
}

bool MtGeomLineSegment::getClosest(const MtSphere& sphere, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(sphere, mLineSegment, static_cast<MtContact*>(nullptr), &t);
    if (pContact != nullptr) {
        const f32 t1 = t;
        pContact->pos.x = MtVector3::Zero.x;
        pContact->pos.y = MtVector3::Zero.y;
        pContact->pos.z = MtVector3::Zero.z;
        pContact->pos.pad_ = 0.0f;
        pContact->normal.x = MtVector3::Zero.x;
        pContact->normal.y = MtVector3::Zero.y;
        pContact->normal.z = MtVector3::Zero.z;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t1;
        pContact->bFind = ret;
    }
    return ret;
}

bool MtGeomLineSegment::getClosest(const MtCapsule& capsule, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(capsule, mLineSegment, static_cast<MtContact*>(nullptr), &t);
    if (pContact != nullptr) {
        const f32 t1 = t;
        pContact->pos.x = MtVector3::Zero.x;
        pContact->pos.y = MtVector3::Zero.y;
        pContact->pos.z = MtVector3::Zero.z;
        pContact->pos.pad_ = 0.0f;
        pContact->normal.x = MtVector3::Zero.x;
        pContact->normal.y = MtVector3::Zero.y;
        pContact->normal.z = MtVector3::Zero.z;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t1;
        pContact->bFind = ret;
    }
    return ret;
}

bool MtGeomLineSegment::getClosest(const MtAABB& aabb, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(aabb, mLineSegment, static_cast<MtContact*>(nullptr), &t);
    if (pContact != nullptr) {
        const f32 t1 = t;
        pContact->pos.x = MtVector3::Zero.x;
        pContact->pos.y = MtVector3::Zero.y;
        pContact->pos.z = MtVector3::Zero.z;
        pContact->pos.pad_ = 0.0f;
        pContact->normal.x = MtVector3::Zero.x;
        pContact->normal.y = MtVector3::Zero.y;
        pContact->normal.z = MtVector3::Zero.z;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t1;
        pContact->bFind = ret;
    }
    return ret;
}

bool MtGeomLineSegment::getClosest(const MtOBB& obb, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(obb, mLineSegment, nullptr, &t);
    if (pContact != nullptr) {
        f32 t1 = t;
        pContact->pos = MtVector3::Zero;
        pContact->normal = MtVector3::Zero;
        pContact->distance = 0.0f;
        pContact->toi = t1;
        pContact->bFind = ret;
    }
    return ret;
}

bool MtGeomLineSegment::getClosest(const MtPlane& plane, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(plane, mLineSegment, static_cast<MtContact*>(nullptr), &t);
    if (pContact != nullptr) {
        const f32 t1 = t;
        pContact->pos.x = MtVector3::Zero.x;
        pContact->pos.y = MtVector3::Zero.y;
        pContact->pos.z = MtVector3::Zero.z;
        pContact->pos.pad_ = 0.0f;
        pContact->normal.x = MtVector3::Zero.x;
        pContact->normal.y = MtVector3::Zero.y;
        pContact->normal.z = MtVector3::Zero.z;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t1;
        pContact->bFind = ret;
    }
    return ret;
}

bool MtGeomLineSegment::getClosest(const MtPlaneXZ& planeXZ, MtContact* pContact) const {
    f32 t;
    bool t0 = MtCollision::closest(mLineSegment, planeXZ, &t, static_cast<MtContact*>(nullptr));
    if (pContact != nullptr) {
        f32 t2 = t;
        const f32 t3 = MtVector3::Zero.x;
        pContact->pos.x = t3;
        const f32 t4 = MtVector3::Zero.y;
        pContact->pos.y = t4;
        const f32 t5 = MtVector3::Zero.z;
        pContact->pos.z = t5;
        pContact->pos.pad_ = 0.0f;
        const f32 t6 = MtVector3::Zero.x;
        pContact->normal.x = t6;
        const f32 t7 = MtVector3::Zero.y;
        pContact->normal.y = t7;
        const f32 t8 = MtVector3::Zero.z;
        pContact->normal.z = t8;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t2;
        pContact->bFind = t0;
        return pContact->bFind;
    } else {
        return t0;
    }
}

bool MtGeomLineSegment::getClosest(const MtTriangle& tri, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(tri, mLineSegment, static_cast<MtContact*>(nullptr), &t);
    if (pContact != nullptr) {
        f32 t1 = t;
        const f32 t2 = MtVector3::Zero.x;
        pContact->pos.x = t2;
        const f32 t3 = MtVector3::Zero.y;
        pContact->pos.y = t3;
        const f32 t4 = MtVector3::Zero.z;
        pContact->pos.z = t4;
        pContact->pos.pad_ = 0.0f;
        const f32 t5 = MtVector3::Zero.x;
        pContact->normal.x = t5;
        const f32 t6 = MtVector3::Zero.y;
        pContact->normal.y = t6;
        const f32 t7 = MtVector3::Zero.z;
        pContact->normal.z = t7;
        pContact->normal.pad_ = 0.0f;
        pContact->distance = 0.0f;
        pContact->toi = t1;
        pContact->bFind = ret;
    }
    return ret;
}

bool MtGeomLineSegment::isFind(const MtSphere& sphere, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLineSegment, sphere, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLineSegment::isFind(const MtCapsule& capsule, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLineSegment, capsule, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLineSegment::isFind(const MtAABB& aabb, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLineSegment, aabb, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLineSegment::isFind(const MtOBB& obb, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLineSegment, obb, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLineSegment::isFind(const MtPlane& plane, const MtVector3& v, MtContact* pContact) const {
    const f32 epsilon = 1e-5f;
    const MtVector3 LSDir = mLineSegment.p1 - mLineSegment.p0;
    const f32 LSLen = LSDir.length();
    const MtVector3& n = plane.getNormalFast();
    const f32 a = LSDir.innerProduct(n);
    if (a > -epsilon && a < epsilon) {
        return false;
    }
    const f32 dist = mLineSegment.p0.innerProduct(n) + plane.dist;
    f32 t = -dist / a;
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    const bool FlgFrontStart = dist >= 0.0f;
    const MtVector3 SetNormal = FlgFrontStart ? n : -n;
    if (pContact) {
        const MtVector3 hpos = mLineSegment.p0 + LSDir * t;
        const f32 SetToi = LSLen * t;
        pContact->initialize(hpos, -SetNormal, 0.0f, SetToi, true);
    }
    return true;
}

bool MtGeomLineSegment::isFind(const MtPlaneXZ& planeXZ, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLineSegment, planeXZ, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLineSegment::isFind(const MtTriangle& tri, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLineSegment, tri, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

MtVector3 MtGeomLineSegment::getSupportConst(const MtVector3& v) const {
    return mLineSegment.getSupport(v);
}

void MtGeomLineSegment::addPos(const MtVector3& pos) {
    mLineSegment.p0.x = pos.x + mLineSegment.p0.x;
    mLineSegment.p0.y = pos.y + mLineSegment.p0.y;
    mLineSegment.p0.z = pos.z + mLineSegment.p0.z;
    mLineSegment.p1.x = pos.x + mLineSegment.p1.x;
    mLineSegment.p1.y = pos.y + mLineSegment.p1.y;
    mLineSegment.p1.z = pos.z + mLineSegment.p1.z;
}

