// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomCylinder.h"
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

inline MtGeomCylinder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomCylinder::MyDTI MtGeomCylinder::DTI("MtGeomCylinder", &::MtGeomConvex::DTI, 64ul, 0u, 0u);

MtObject* MtGeomCylinder::MyDTI::newInstance() const {
    return new (16) MtGeomCylinder;
}

void* MtGeomCylinder::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomCylinder::DTI)->memAlloc(sz, align, MtGeomCylinder::DTI.mID);
}

void MtGeomCylinder::load(MtDataReader& fin) {
    mCylinder.p0.x = fin.readF32();
    mCylinder.p1.x = fin.readF32();
    mCylinder.p0.y = fin.readF32();
    mCylinder.p1.y = fin.readF32();
    mCylinder.p0.z = fin.readF32();
    mCylinder.p1.z = fin.readF32();
    mCylinder.p0.pad_ = fin.readF32();
    mCylinder.p1.pad_ = fin.readF32();
    mCylinder.r = fin.readF32();
}

void MtGeomCylinder::save(MtDataWriter& fout) {
    fout.writeF32(mCylinder.p0.x);
    fout.writeF32(mCylinder.p1.x);
    fout.writeF32(mCylinder.p0.y);
    fout.writeF32(mCylinder.p1.y);
    fout.writeF32(mCylinder.p0.z);
    fout.writeF32(mCylinder.p1.z);
    fout.writeF32(mCylinder.p0.pad_);
    fout.writeF32(mCylinder.p1.pad_);
    fout.writeF32(mCylinder.r);
}

void MtGeomCylinder::createProperty(MtPropertyList& s) {
    this->MtGeomConvex::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCylinder", &mCylinder, 0u, 0u);
}

const MtDTI& MtGeomCylinder::getDTI() const {
    return MtGeomCylinder::DTI;
}

void MtGeomCylinder::getBoundingAABB(MtAABB& aabb) const {
    static_cast<const MtCylinder&>(mCylinder).getBoundingAABB(aabb);
}

void MtGeomCylinder::getBoundingSphere(MtSphere& sphere) const {
    mCylinder.getBoundingSphere(sphere);
}

__attribute__((weak)) void MtGeomCylinder::transform(const MtGeometry& input, const MtMatrix& transform_matrix) {
    DDON_STUB("MtGeomCylinder::transform")
    /* stub */
}

void MtGeomCylinder::copy(const MtGeometry& input) {
    this->mCylinder = static_cast<const MtGeomCylinder&>(input).mCylinder;
}

bool MtGeomCylinder::isIntersect(const MtVector3& pos) const {
    return MtCollision::intersect(mCylinder, pos);
}

bool MtGeomCylinder::isIntersect(const MtLine& line) const {
    return MtCollision::intersect(mCylinder, line);
}

bool MtGeomCylinder::isIntersect(const MtRay& ray) const {
    return MtCollision::intersect(mCylinder, ray);
}

bool MtGeomCylinder::isIntersect(const MtLineSegment& ls) const {
    return MtCollision::intersect(mCylinder, ls);
}

bool MtGeomCylinder::isIntersect(const MtSphere& sphere) const {
    return MtCollision::intersect(mCylinder, sphere);
}

bool MtGeomCylinder::isIntersect(const MtCapsule& capsule) const {
    return MtCollision::intersect(mCylinder, capsule);
}

bool MtGeomCylinder::isIntersect(const MtAABB& aabb) const {
    return MtCollision::intersect(mCylinder, aabb);
}

bool MtGeomCylinder::isIntersect(const MtOBB& obb) const {
    return MtCollision::intersect(mCylinder, obb);
}

bool MtGeomCylinder::isIntersect(const MtPlane& plane) const {
    return MtCollision::intersect(mCylinder, plane);
}

bool MtGeomCylinder::isIntersect(const MtPlaneXZ& planeXZ) const {
    return false;
}

bool MtGeomCylinder::isIntersect(const MtTriangle& tri) const {
    return MtCollision::intersect(mCylinder, tri);
}

bool MtGeomCylinder::isIntersect(const MtCylinder& cylinder) const {
    return MtCollision::intersect(mCylinder, cylinder);
}

bool MtGeomCylinder::getClosest(const MtVector3& pos, MtContact* pContact) const {
    const MtCylinder& t1 = mCylinder;
    // workaround
    alignas(MtContact) unsigned char t2[sizeof(MtContact)];
    MtContact& t3 = *reinterpret_cast<MtContact*>(t2);
    t3.pos.pad_ = 0.0f;
    t3.normal.pad_ = 0.0f;
    t3.distance = 0x1.fffffep127f;
    t3.toi = 0.0f;
    t3.bFind = false;
    const bool t4 = MtCollision::closest(t1, pos, t3);
    if (pContact) {
        *pContact = t3;
    }
    return t4;
}

bool MtGeomCylinder::getClosest(const MtLine& line, MtContact* pContact) const {
    return MtCollision::closest(mCylinder, line, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomCylinder::getClosest(const MtRay& ray, MtContact* pContact) const {
    return MtCollision::closest(mCylinder, ray, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomCylinder::getClosest(const MtLineSegment& ls, MtContact* pContact) const {
    return MtCollision::closest(mCylinder, ls, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomCylinder::getClosest(const MtSphere& sphere, MtContact* pContact) const {
    return MtCollision::closest(mCylinder, sphere, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomCylinder::getClosest(const MtCapsule& capsule, MtContact* pContact) const {
    return MtCollision::closest(mCylinder, capsule, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomCylinder::getClosest(const MtAABB& aabb, MtContact* pContact) const {
    return false;
}

bool MtGeomCylinder::getClosest(const MtOBB& obb, MtContact* pContact) const {
    return false;
}

bool MtGeomCylinder::getClosest(const MtPlane& plane, MtContact* pContact) const {
    return false;
}

bool MtGeomCylinder::getClosest(const MtPlaneXZ& planeXZ, MtContact* pContact) const {
    return false;
}

bool MtGeomCylinder::getClosest(const MtTriangle& tri, MtContact* pContact) const {
    return false;
}

MtVector3 MtGeomCylinder::getSupportConst(const MtVector3& v) const {
    const f32 distance0 = v.innerProduct(mCylinder.p0);
    const f32 distance1 = v.innerProduct(mCylinder.p1);
    MtVector3 side = v;
    MtVector3 pos;
    if (distance0 > distance1) {
        pos = mCylinder.p0;
    } else {
        pos = mCylinder.p1;
    }
    MtVector3 dir = (mCylinder.p1 - mCylinder.p0).normalize();
    side = (side - dir * side.innerProduct(dir)).normalize();
    return pos + side * mCylinder.r;
}

MtVector3 MtGeomCylinder::getInternalPos() const {
    return MtVector3(mCylinder.p0.x + (0.5f * (mCylinder.p1.x - mCylinder.p0.x)), mCylinder.p0.y + (0.5f * (mCylinder.p1.y - mCylinder.p0.y)), mCylinder.p0.z + (0.5f * (mCylinder.p1.z - mCylinder.p0.z)));
}

void MtGeomCylinder::setScale(f32 scale) {
    mCylinder.p0.x = mCylinder.p0.x * scale;
    mCylinder.p0.y = mCylinder.p0.y * scale;
    mCylinder.p0.z = mCylinder.p0.z * scale;
    mCylinder.p1.x = mCylinder.p1.x * scale;
    mCylinder.p1.y = mCylinder.p1.y * scale;
    mCylinder.p1.z = mCylinder.p1.z * scale;
    mCylinder.r = mCylinder.r * scale;
}

void MtGeomCylinder::addPos(const MtVector3& pos) {
    const f32 t0 = pos.y;
    const f32 t1 = pos.z;
    mCylinder.p0.x = pos.x + mCylinder.p0.x;
    mCylinder.p0.y = t0 + mCylinder.p0.y;
    mCylinder.p0.z = t1 + mCylinder.p0.z;
    mCylinder.p0.pad_ = 0.0f;
    const f32 t2 = pos.y;
    const f32 t3 = pos.z;
    mCylinder.p1.x = pos.x + mCylinder.p1.x;
    mCylinder.p1.y = t2 + mCylinder.p1.y;
    mCylinder.p1.z = t3 + mCylinder.p1.z;
    mCylinder.p1.pad_ = 0.0f;
}

