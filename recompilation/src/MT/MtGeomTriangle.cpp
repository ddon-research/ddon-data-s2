// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomTriangle.h"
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

const MtDTI& MtGeomTriangle::getDTI() const {
    return MtGeomTriangle::DTI;
}

void* MtGeomTriangle::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomTriangle::DTI)->memAlloc(sz, align, MtGeomTriangle::DTI.mID);
}

void MtGeomTriangle::load(MtDataReader& fin) {
    mTriangle.p0.x = fin.readF32();
    mTriangle.p1.x = fin.readF32();
    mTriangle.p2.x = fin.readF32();
    mTriangle.p0.y = fin.readF32();
    mTriangle.p1.y = fin.readF32();
    mTriangle.p2.y = fin.readF32();
    mTriangle.p0.z = fin.readF32();
    mTriangle.p1.z = fin.readF32();
    mTriangle.p2.z = fin.readF32();
    mTriangle.p0.pad_ = fin.readF32();
    mTriangle.p1.pad_ = fin.readF32();
    mTriangle.p2.pad_ = fin.readF32();
}

void MtGeomTriangle::save(MtDataWriter& fout) {
    fout.writeF32(mTriangle.p0.x);
    fout.writeF32(mTriangle.p1.x);
    fout.writeF32(mTriangle.p2.x);
    fout.writeF32(mTriangle.p0.y);
    fout.writeF32(mTriangle.p1.y);
    fout.writeF32(mTriangle.p2.y);
    fout.writeF32(mTriangle.p0.z);
    fout.writeF32(mTriangle.p1.z);
    fout.writeF32(mTriangle.p2.z);
    fout.writeF32(mTriangle.p0.pad_);
    fout.writeF32(mTriangle.p1.pad_);
    fout.writeF32(mTriangle.p2.pad_);
}

__attribute__((weak)) void MtGeomTriangle::createProperty(MtPropertyList& s) {
    DDON_STUB("MtGeomTriangle::createProperty")
    /* stub */
}

void MtGeomTriangle::getBoundingAABB(MtAABB& aabb) const {
    // Approximate from the ELF
    const f32 t0 = mTriangle.p0.x;
    const f32 t1 = mTriangle.p0.y;
    const f32 t2 = mTriangle.p1.x;
    const f32 t3 = mTriangle.p1.y;
    const f32 t4 = mTriangle.p0.z;
    const f32 t5 = mTriangle.p1.z;
    aabb.minpos.x = !(t2 > t0) ? t2 : t0;
    aabb.minpos.y = !(t3 > t1) ? t3 : t1;
    aabb.minpos.z = !(t5 > t4) ? t5 : t4;
    const f32 t6 = mTriangle.p0.x;
    const f32 t7 = mTriangle.p0.y;
    const f32 t8 = mTriangle.p1.x;
    const f32 t9 = mTriangle.p1.y;
    const f32 t10 = mTriangle.p0.z;
    const f32 t11 = mTriangle.p1.z;
    aabb.maxpos.x = !(t6 > t8) ? t8 : t6;
    aabb.maxpos.y = !(t7 > t9) ? t9 : t7;
    aabb.maxpos.z = !(t10 > t11) ? t11 : t10;
    const f32 t12 = mTriangle.p2.y;
    const f32 t13 = mTriangle.p2.z;
    aabb.minpos.x = !(mTriangle.p2.x > (!(t2 > t0) ? t2 : t0)) ? mTriangle.p2.x : (!(t2 > t0) ? t2 : t0);
    aabb.minpos.y = !(t12 > (!(t3 > t1) ? t3 : t1)) ? t12 : (!(t3 > t1) ? t3 : t1);
    aabb.minpos.z = !(t13 > (!(t5 > t4) ? t5 : t4)) ? t13 : (!(t5 > t4) ? t5 : t4);
    aabb.minpos.pad_ = 0.0f;
    const f32 t14 = mTriangle.p2.y;
    const f32 t15 = mTriangle.p2.z;
    aabb.maxpos.x = !((!(t6 > t8) ? t8 : t6) > mTriangle.p2.x) ? mTriangle.p2.x : (!(t6 > t8) ? t8 : t6);
    aabb.maxpos.y = !((!(t7 > t9) ? t9 : t7) > t14) ? t14 : (!(t7 > t9) ? t9 : t7);
    aabb.maxpos.z = !((!(t10 > t11) ? t11 : t10) > t15) ? t15 : (!(t10 > t11) ? t11 : t10);
    aabb.maxpos.pad_ = 0.0f;
}

void MtGeomTriangle::getBoundingSphere(MtSphere& sphere) const {
    static_cast<const MtTriangle&>(mTriangle).getBoundingSphere(sphere);
}

bool MtGeomTriangle::isDegeneracy() const {
    return static_cast<const MtTriangle&>(mTriangle).isDegeneracy();
}

__attribute__((weak)) void MtGeomTriangle::transform(const MtGeometry& input, const MtMatrix& transform_matrix) {
    DDON_STUB("MtGeomTriangle::transform")
    /* stub */
}

__attribute__((weak)) void MtGeomTriangle::copy(const MtGeometry& input) {
    mTriangle = static_cast<const MtGeomTriangle&>(input).mTriangle;
}

bool MtGeomTriangle::isIntersect(const MtVector3& pos) const {
    return MtCollision::intersect(mTriangle, pos, true, 0.001f);
}

bool MtGeomTriangle::isIntersect(const MtLine& line) const {
    return MtCollision::intersect(mTriangle, line);
}

bool MtGeomTriangle::isIntersect(const MtRay& ray) const {
    return MtCollision::intersect(mTriangle, ray);
}

bool MtGeomTriangle::isIntersect(const MtLineSegment& ls) const {
    return MtCollision::intersect(mTriangle, ls);
}

bool MtGeomTriangle::isIntersect(const MtSphere& sphere) const {
    return MtCollision::intersect(mTriangle, sphere);
}

bool MtGeomTriangle::isIntersect(const MtCapsule& capsule) const {
    return MtCollision::intersect(mTriangle, capsule);
}

bool MtGeomTriangle::isIntersect(const MtAABB& aabb) const {
    return MtCollision::intersect(mTriangle, aabb);
}

bool MtGeomTriangle::isIntersect(const MtOBB& obb) const {
    return MtCollision::intersect(mTriangle, obb);
}

bool MtGeomTriangle::isIntersect(const MtPlane& plane) const {
    return false;
}

bool MtGeomTriangle::isIntersect(const MtPlaneXZ& planeXZ) const {
    return false;
}

bool MtGeomTriangle::isIntersect(const MtTriangle& tri) const {
    return MtCollision::intersect(mTriangle, tri);
}

bool MtGeomTriangle::isIntersect(const MtCylinder& cylinder) const {
    return MtCollision::intersect(cylinder, mTriangle);
}

bool MtGeomTriangle::getClosest(const MtVector3& pos, MtContact* pContact) const {
    return MtCollision::closest(mTriangle, pos, pContact);
}

bool MtGeomTriangle::getClosest(const MtLine& line, MtContact* pContact) const {
    return MtCollision::closest(mTriangle, line, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomTriangle::getClosest(const MtRay& ray, MtContact* pContact) const {
    return MtCollision::closest(mTriangle, ray, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomTriangle::getClosest(const MtLineSegment& ls, MtContact* pContact) const {
    return MtCollision::closest(mTriangle, ls, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomTriangle::getClosest(const MtSphere& sphere, MtContact* pContact) const {
    return MtCollision::closest(mTriangle, sphere, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomTriangle::getClosest(const MtCapsule& capsule, MtContact* pContact) const {
    return MtCollision::closest(mTriangle, capsule, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomTriangle::getClosest(const MtAABB& aabb, MtContact* pContact) const {
    return MtCollision::closest(mTriangle, aabb, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomTriangle::getClosest(const MtOBB& obb, MtContact* pContact) const {
    return MtCollision::closest(mTriangle, obb, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomTriangle::getClosest(const MtPlane& plane, MtContact* pContact) const {
    return false;
}

bool MtGeomTriangle::getClosest(const MtPlaneXZ& planeXZ, MtContact* pContact) const {
    return false;
}

bool MtGeomTriangle::getClosest(const MtTriangle& tri, MtContact* pContact) const {
    return false;
}

__attribute__((weak)) MtVector3 MtGeomTriangle::getSupportConst(const MtVector3& v) const {
    DDON_STUB("MtGeomTriangle::getSupportConst")
    __builtin_unreachable();
}

MtVector3 MtGeomTriangle::getInternalPos() const {
    return mTriangle.getInternalPos();
}

void MtGeomTriangle::setScale(f32 scale) {
    mTriangle.p0.x = mTriangle.p0.x * scale;
    mTriangle.p0.y = mTriangle.p0.y * scale;
    mTriangle.p0.z = mTriangle.p0.z * scale;
    mTriangle.p1.x = mTriangle.p1.x * scale;
    mTriangle.p1.y = mTriangle.p1.y * scale;
    mTriangle.p1.z = mTriangle.p1.z * scale;
    mTriangle.p2.x = mTriangle.p2.x * scale;
    mTriangle.p2.y = mTriangle.p2.y * scale;
    mTriangle.p2.z = mTriangle.p2.z * scale;
}

void MtGeomTriangle::addPos(const MtVector3& pos) {
    mTriangle.p0.x = pos.x + mTriangle.p0.x;
    mTriangle.p0.y = pos.y + mTriangle.p0.y;
    mTriangle.p0.z = pos.z + mTriangle.p0.z;
    mTriangle.p1.x = pos.x + mTriangle.p1.x;
    mTriangle.p1.y = pos.y + mTriangle.p1.y;
    mTriangle.p1.z = pos.z + mTriangle.p1.z;
    mTriangle.p2.x = pos.x + mTriangle.p2.x;
    mTriangle.p2.y = pos.y + mTriangle.p2.y;
    mTriangle.p2.z = pos.z + mTriangle.p2.z;
}

inline MtGeomTriangle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomTriangle::MyDTI MtGeomTriangle::DTI("MtGeomTriangle", &::MtGeomConvex::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* MtGeomTriangle::MyDTI::newInstance() const {
    DDON_STUB("MtGeomTriangle::MyDTI::newInstance")
    return nullptr;
}

