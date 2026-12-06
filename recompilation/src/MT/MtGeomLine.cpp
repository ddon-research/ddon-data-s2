// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomLine.h"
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
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& MtGeomLine::getDTI() const {
    return MtGeomLine::DTI;
}

void* MtGeomLine::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomLine::DTI)->memAlloc(sz, align, MtGeomLine::DTI.mID);
}

void MtGeomLine::load(MtDataReader& fin) {
    mLine.from.x = fin.readF32();
    mLine.dir.x = fin.readF32();
    mLine.from.y = fin.readF32();
    mLine.dir.y = fin.readF32();
    mLine.from.z = fin.readF32();
    mLine.dir.z = fin.readF32();
    mLine.from.pad_ = fin.readF32();
    mLine.dir.pad_ = fin.readF32();
}

void MtGeomLine::save(MtDataWriter& fout) {
    fout.writeF32(mLine.from.x);
    fout.writeF32(mLine.dir.x);
    fout.writeF32(mLine.from.y);
    fout.writeF32(mLine.dir.y);
    fout.writeF32(mLine.from.z);
    fout.writeF32(mLine.dir.z);
    fout.writeF32(mLine.from.pad_);
    fout.writeF32(mLine.dir.pad_);
}

__attribute__((weak)) void MtGeomLine::createProperty(MtPropertyList& s) {
    DDON_STUB("MtGeomLine::createProperty")
    /* stub */
}

__attribute__((weak)) void MtGeomLine::copy(const MtGeometry& input) {
    mLine = static_cast<const MtGeomLine&>(input).mLine;
}

bool MtGeomLine::isIntersect(const MtVector3& pos) const {
    return MtCollision::intersect(mLine, pos, 1.1920929e-7f);
}

bool MtGeomLine::isIntersect(const MtLine& line) const {
    return MtCollision::intersect(mLine, line, 1.1920929e-7f);
}

bool MtGeomLine::isIntersect(const MtRay& ray) const {
    return MtCollision::intersect(mLine, ray, 1.1920929e-7f);
}

bool MtGeomLine::isIntersect(const MtLineSegment& ls) const {
    return MtCollision::intersect(mLine, ls, 1.1920929e-7f);
}

bool MtGeomLine::isIntersect(const MtSphere& sphere) const {
    return MtCollision::intersect(sphere, mLine);
}

bool MtGeomLine::isIntersect(const MtCapsule& capsule) const {
    return MtCollision::intersect(capsule, mLine);
}

bool MtGeomLine::isIntersect(const MtAABB& aabb) const {
    return MtCollision::intersect(aabb, mLine);
}

bool MtGeomLine::isIntersect(const MtOBB& obb) const {
    return MtCollision::intersect(obb, mLine);
}

bool MtGeomLine::isIntersect(const MtPlane& plane) const {
    return MtCollision::intersect(mLine, plane);
}

bool MtGeomLine::isIntersect(const MtPlaneXZ& planeXZ) const {
    return false;
}

bool MtGeomLine::isIntersect(const MtTriangle& tri) const {
    return MtCollision::intersect(tri, mLine);
}

bool MtGeomLine::isIntersect(const MtCylinder& cylinder) const {
    return MtCollision::intersect(cylinder, mLine);
}

bool MtGeomLine::getClosest(const MtVector3& pos, MtContact* pContact) const {
    // Approximate from the ELF
    f32 t;
    f32 t1 = MtCollision::sqrDistance(mLine, pos, &t);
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

bool MtGeomLine::getClosest(const MtLine& line, MtContact* pContact) const {
    // Approximate from the ELF
    float t0 = 0.001f;
    f32 t;
    f32 t2 = MtCollision::sqrDistance(mLine, line, &t, static_cast<f32*>(nullptr), t0);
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

__attribute__((weak)) bool MtGeomLine::getClosest(const MtRay& ray, MtContact* pContact) const {
    f32 t;
    const f32 t1 = MtCollision::sqrDistance(ray, mLine, nullptr, &t, 0.001f);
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

__attribute__((weak)) bool MtGeomLine::getClosest(const MtLineSegment& ls, MtContact* pContact) const {
    f32 t;
    const f32 t1 = MtCollision::sqrDistance(ls, mLine, nullptr, &t, 0.001f);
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

__attribute__((weak)) bool MtGeomLine::getClosest(const MtSphere& sphere, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(sphere, mLine, nullptr, &t);
    if (pContact) {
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

__attribute__((weak)) bool MtGeomLine::getClosest(const MtCapsule& capsule, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(capsule, mLine, static_cast<MtContact*>(nullptr), &t);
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

__attribute__((weak)) bool MtGeomLine::getClosest(const MtAABB& aabb, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(aabb, mLine, static_cast<MtContact*>(nullptr), &t);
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

__attribute__((weak)) bool MtGeomLine::getClosest(const MtOBB& obb, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(obb, mLine, static_cast<MtContact*>(nullptr), &t);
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

bool MtGeomLine::getClosest(const MtPlane& plane, MtContact* pContact) const {
    // Approximate from the ELF
    f32 t;
    bool t0 = MtCollision::closest(mLine, plane, &t, static_cast<MtContact*>(nullptr));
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

bool MtGeomLine::getClosest(const MtPlaneXZ& planeXZ, MtContact* pContact) const {
    return false;
}

__attribute__((weak)) bool MtGeomLine::getClosest(const MtTriangle& tri, MtContact* pContact) const {
    f32 t;
    bool ret = MtCollision::closest(tri, mLine, static_cast<MtContact*>(nullptr), &t);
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

bool MtGeomLine::isFind(const MtSphere& sphere, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLine, sphere, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLine::isFind(const MtCapsule& capsule, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLine, capsule, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLine::isFind(const MtAABB& aabb, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLine, aabb, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLine::isFind(const MtOBB& obb, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLine, obb, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLine::isFind(const MtPlane& plane, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLine, plane, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomLine::isFind(const MtPlaneXZ& planeXZ, const MtVector3& v, MtContact* pContact) const {
    return false;
}

bool MtGeomLine::isFind(const MtTriangle& tri, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mLine, tri, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

inline MtGeomLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomLine::MyDTI MtGeomLine::DTI("MtGeomLine", &::MtGeometry::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* MtGeomLine::MyDTI::newInstance() const {
    DDON_STUB("MtGeomLine::MyDTI::newInstance")
    return nullptr;
}

