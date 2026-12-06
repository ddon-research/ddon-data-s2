// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomSphere.h"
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

const MtDTI& MtGeomSphere::getDTI() const {
    return MtGeomSphere::DTI;
}

void* MtGeomSphere::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomSphere::DTI)->memAlloc(sz, align, MtGeomSphere::DTI.mID);
}

void MtGeomSphere::load(MtDataReader& fin) {
    mSphere.pos.x = fin.readF32();
    mSphere.pos.y = fin.readF32();
    mSphere.pos.z = fin.readF32();
    mSphere.r = fin.readF32();
}

void MtGeomSphere::save(MtDataWriter& fout) {
    fout.writeF32(mSphere.pos.x);
    fout.writeF32(mSphere.pos.y);
    fout.writeF32(mSphere.pos.z);
    fout.writeF32(mSphere.r);
}

__attribute__((weak)) void MtGeomSphere::createProperty(MtPropertyList& s) {
    DDON_STUB("MtGeomSphere::createProperty")
    /* stub */
}

void MtGeomSphere::getBoundingAABB(MtAABB& aabb) const {
    // Approximate from the ELF
    const f32 t0 = mSphere.r;
    const f32 t1 = mSphere.pos.y;
    const f32 t2 = mSphere.pos.z;
    aabb.minpos.x = mSphere.pos.x - t0;
    aabb.minpos.y = t1 - t0;
    aabb.minpos.z = t2 - t0;
    aabb.minpos.pad_ = 0.0f;
    const f32 t3 = mSphere.pos.y;
    const f32 t4 = mSphere.pos.z;
    aabb.maxpos.x = t0 + mSphere.pos.x;
    aabb.maxpos.y = t0 + t3;
    aabb.maxpos.z = t0 + t4;
    aabb.maxpos.pad_ = 0.0f;
}

void MtGeomSphere::getBoundingSphere(MtSphere& sphere) const {
    // Approximate from the ELF
    sphere.pos.x = mSphere.pos.x;
    sphere.pos.y = mSphere.pos.y;
    sphere.pos.z = mSphere.pos.z;
    sphere.r = mSphere.r;
}

bool MtGeomSphere::isDegeneracy() const {
    return 1.1920929e-7f > mSphere.r;
}

__attribute__((weak)) void MtGeomSphere::transform(const MtGeometry& input, const MtMatrix& transform_matrix) {
    DDON_STUB("MtGeomSphere::transform")
    /* stub */
}

__attribute__((weak)) void MtGeomSphere::copy(const MtGeometry& input) {
    DDON_STUB("MtGeomSphere::copy")
    /* stub */
}

bool MtGeomSphere::isIntersect(const MtVector3& pos) const {
    return MtCollision::intersect(mSphere, pos);
}

bool MtGeomSphere::isIntersect(const MtLine& line) const {
    return MtCollision::intersect(mSphere, line);
}

bool MtGeomSphere::isIntersect(const MtRay& ray) const {
    return MtCollision::intersect(mSphere, ray);
}

bool MtGeomSphere::isIntersect(const MtLineSegment& ls) const {
    return MtCollision::intersect(mSphere, ls);
}

bool MtGeomSphere::isIntersect(const MtSphere& sphere) const {
    return MtCollision::intersect(mSphere, sphere);
}

bool MtGeomSphere::isIntersect(const MtCapsule& capsule) const {
    return MtCollision::intersect(capsule, mSphere);
}

bool MtGeomSphere::isIntersect(const MtAABB& aabb) const {
    return MtCollision::intersect(aabb, mSphere);
}

bool MtGeomSphere::isIntersect(const MtOBB& obb) const {
    return MtCollision::intersect(mSphere, obb);
}

bool MtGeomSphere::isIntersect(const MtPlane& plane) const {
    return mSphere.r >= __builtin_fabsf(plane.dist + (((mSphere.pos.x * plane.normal.x) + (mSphere.pos.y * plane.normal.y)) + (mSphere.pos.z * plane.normal.z)));
}

bool MtGeomSphere::isIntersect(const MtPlaneXZ& planeXZ) const {
    return mSphere.r >= __builtin_fabsf(mSphere.pos.y + planeXZ.dist);
}

bool MtGeomSphere::isIntersect(const MtTriangle& tri) const {
    return MtCollision::intersect(tri, mSphere);
}

bool MtGeomSphere::isIntersect(const MtCylinder& cylinder) const {
    return MtCollision::intersect(cylinder, mSphere);
}

bool MtGeomSphere::getClosest(const MtVector3& pos, MtContact* pContact) const {
    return MtCollision::closest(mSphere, pos, pContact);
}

bool MtGeomSphere::getClosest(const MtLine& line, MtContact* pContact) const {
    return MtCollision::closest(mSphere, line, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomSphere::getClosest(const MtRay& ray, MtContact* pContact) const {
    return MtCollision::closest(mSphere, ray, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomSphere::getClosest(const MtLineSegment& ls, MtContact* pContact) const {
    return MtCollision::closest(mSphere, ls, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomSphere::getClosest(const MtSphere& sphere, MtContact* pContact) const {
    return MtCollision::closest(mSphere, sphere, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::getClosest(const MtCapsule& capsule, MtContact* pContact) const {
    return MtCollision::closest(capsule, mSphere, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomSphere::getClosest(const MtAABB& aabb, MtContact* pContact) const {
    return MtCollision::closest(mSphere, aabb, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::getClosest(const MtOBB& obb, MtContact* pContact) const {
    return MtCollision::closest(obb, mSphere, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomSphere::getClosest(const MtPlane& plane, MtContact* pContact) const {
    return MtCollision::closest(mSphere, plane, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::getClosest(const MtPlaneXZ& planeXZ, MtContact* pContact) const {
    return MtCollision::closest(mSphere, planeXZ, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::getClosest(const MtTriangle& tri, MtContact* pContact) const {
    return MtCollision::closest(tri, mSphere, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomSphere::getClosestXZ(const MtSphere& sphere, MtContact* pContact) const {
    return MtCollision::closestXZ(mSphere, sphere, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::getClosestXZ(const MtCapsule& capsule, MtContact* pContact) const {
    return MtCollision::closestXZ(capsule, mSphere, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomSphere::getClosestXZ(const MtAABB& aabb, MtContact* pContact) const {
    return MtCollision::closestXZ(aabb, mSphere, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomSphere::getClosestXZ(const MtOBB& obb, MtContact* pContact) const {
    return MtCollision::closestXZ(obb, mSphere, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomSphere::isFind(const MtSphere& sphere, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mSphere, sphere, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::isFind(const MtCapsule& capsule, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mSphere, capsule, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::isFind(const MtAABB& aabb, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mSphere, aabb, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::isFind(const MtOBB& obb, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mSphere, obb, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::isFind(const MtPlane& plane, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mSphere, plane, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::isFind(const MtPlaneXZ& planeXZ, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mSphere, planeXZ, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::isFind(const MtTriangle& tri, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mSphere, tri, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomSphere::isContact(const MtSphere& sphere, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1) const {
    return MtCollision::contact(mSphere, sphere, v0, v1, static_cast<f32*>(nullptr), pContact0, pContact1);
}

bool MtGeomSphere::isContact(const MtCapsule& capsule, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1) const {
    return MtCollision::contact(mSphere, capsule, v0, v1, static_cast<f32*>(nullptr), pContact0, pContact1);
}

__attribute__((weak)) MtVector3 MtGeomSphere::getSupportConst(const MtVector3& v) const {
    DDON_STUB("MtGeomSphere::getSupportConst")
    __builtin_unreachable();
}

MtVector3 MtGeomSphere::getInternalPos() const {
    MtVector3 result;
    result.x = mSphere.pos.x;
    result.y = mSphere.pos.y;
    result.z = mSphere.pos.z;
    result.pad_ = 0.0f;
    return result;
}

__attribute__((weak)) void MtGeomSphere::setScale(f32 scale) {
    DDON_STUB("MtGeomSphere::setScale")
    /* stub */
}

void MtGeomSphere::addPos(const MtVector3& pos) {
    const f32 t0 = pos.y;
    const f32 t1 = pos.z;
    mSphere.pos.x = mSphere.pos.x + pos.x;
    mSphere.pos.y = mSphere.pos.y + t0;
    mSphere.pos.z = mSphere.pos.z + t1;
}

inline MtGeomSphere::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomSphere::MyDTI MtGeomSphere::DTI("MtGeomSphere", &::MtGeomConvex::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* MtGeomSphere::MyDTI::newInstance() const {
    DDON_STUB("MtGeomSphere::MyDTI::newInstance")
    return nullptr;
}

