// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeometry3D.h"
#include "MtCollision.h"
#include "MtCollisionGjk.h"
#include "MtDTI.h"
#include "MtDataReader.h"
#include "MtDataWriter.h"
#include "MtMath.h"
#include "MtObject.h"
#include "MtPrimitive3D.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void MtGeomConvex::load(MtDataReader& fin) {
}

__attribute__((weak)) void MtGeomConvex::save(MtDataWriter& fout) {
}

void MtGeomConvex::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 8193u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMargin", &mMargin, 8192u, 0u);
}

__attribute__((weak)) MtVector3 MtGeomConvex::getSupportMarginConst(const MtVector3& v) const {
    DDON_STUB("MtGeomConvex::getSupportMarginConst")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 MtGeomConvex::getSupportMargin(const MtVector3& v) {
    DDON_STUB("MtGeomConvex::getSupportMargin")
    __builtin_unreachable();
}

MtVector3 MtGeomConvex::getSupport(const MtVector3& v) {
    return getSupportConst(v);
}

MtVector3 MtGeomConvex::getInternalPos() const {
    return MtVector3::Zero;
}

void MtGeomConvex::setMargin(f32 margin) {
    mMargin = margin;
}

f32 MtGeomConvex::getMargin() const {
    return mMargin;
}

__attribute__((weak)) void MtGeomConvex::setScale(f32 scale) {
}

__attribute__((weak)) void MtGeomConvex::addPos(const MtVector3& pos) {
}

inline MtGeomConvex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomConvex::MyDTI MtGeomConvex::DTI("MtGeomConvex", &::MtGeometry::DTI, 16ul, 0u, 1u);

f32 MtGeomConvex::DISTANCE_DEFAULT_MARGIN = 0x1.47ae14p-5f;

MtObject* MtGeomConvex::MyDTI::newInstance() const {
    return nullptr;
}

void MtGeometry::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 8193u, 0u);
}

void MtGeometry::getBoundingAABB(MtAABB& aabb) const {
    // Approximate from the ELF
    const f32 t0 = MtVector3::One.y;
    const f32 t1 = MtVector3::One.z;
    aabb.minpos.x = -MtVector3::One.x;
    aabb.minpos.y = -t0;
    aabb.minpos.z = -t1;
    aabb.minpos.pad_ = 0.0f;
    aabb.maxpos.x = MtVector3::One.x;
    aabb.maxpos.y = MtVector3::One.y;
    aabb.maxpos.z = MtVector3::One.z;
    aabb.maxpos.pad_ = 0.0f;
}

void MtGeometry::getBoundingSphere(MtSphere& sphere) const {
    sphere.pos.x = MtVector3::Zero.x;
    sphere.pos.y = MtVector3::Zero.y;
    sphere.pos.z = MtVector3::Zero.z;
    sphere.r = 1.0f;
}

bool MtGeometry::isDegeneracy() const {
    return false;
}

__attribute__((weak)) void MtGeometry::transform(const MtGeometry& input, const MtMatrix& transform_matrix) {
}

bool MtGeometry::isIntersect(const MtVector3& pos) const {
    return false;
}

bool MtGeometry::isIntersect(const MtLine& line) const {
    return false;
}

bool MtGeometry::isIntersect(const MtRay& ray) const {
    return false;
}

bool MtGeometry::isIntersect(const MtLineSegment& ls) const {
    return false;
}

bool MtGeometry::isIntersect(const MtSphere& sphere) const {
    return false;
}

bool MtGeometry::isIntersect(const MtCapsule& capsule) const {
    return false;
}

bool MtGeometry::isIntersect(const MtAABB& aabb) const {
    return false;
}

bool MtGeometry::isIntersect(const MtOBB& obb) const {
    return false;
}

bool MtGeometry::isIntersect(const MtPlane& plane) const {
    return false;
}

bool MtGeometry::isIntersect(const MtPlaneXZ& planeXZ) const {
    return false;
}

bool MtGeometry::isIntersect(const MtTriangle& tri) const {
    return false;
}

bool MtGeometry::isIntersect(const MtCylinder& tri) const {
    return false;
}

bool MtGeometry::getClosest(const MtVector3& pos, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtLine& line, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtRay& ray, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtLineSegment& ls, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtSphere& sphere, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtCapsule& capsule, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtAABB& aabb, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtOBB& obb, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtPlane& plane, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtPlaneXZ& planeXZ, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosest(const MtTriangle& tri, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosestXZ(const MtSphere& sphere, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosestXZ(const MtCapsule& capsule, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosestXZ(const MtAABB& aabb, MtContact* pContact) const {
    return false;
}

bool MtGeometry::getClosestXZ(const MtOBB& obb, MtContact* pContact) const {
    return false;
}

bool MtGeometry::isFind(const MtSphere& sphere, const MtVector3& v, MtContact* pContact) const {
    return false;
}

bool MtGeometry::isFind(const MtCapsule& capsule, const MtVector3& v, MtContact* pContact) const {
    return false;
}

bool MtGeometry::isFind(const MtAABB& aabb, const MtVector3& v, MtContact* pContact) const {
    return false;
}

bool MtGeometry::isFind(const MtOBB& obb, const MtVector3& v, MtContact* pContact) const {
    return false;
}

bool MtGeometry::isFind(const MtPlane& plane, const MtVector3& v, MtContact* pContact) const {
    return false;
}

bool MtGeometry::isFind(const MtPlaneXZ& planeXZ, const MtVector3& v, MtContact* pContact) const {
    return false;
}

bool MtGeometry::isFind(const MtTriangle& tri, const MtVector3& v, MtContact* pContact) const {
    return false;
}

bool MtGeometry::isContact(const MtSphere& sphere, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1) const {
    return false;
}

bool MtGeometry::isContact(const MtCapsule& capsule, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1) const {
    return false;
}

__attribute__((weak)) bool MtGeometry::isIntersect(const MtGeometry& g) const {
    DDON_STUB("MtGeometry::isIntersect")
    return {};
}

__attribute__((weak)) bool MtGeometry::getClosest(const MtGeometry& g, MtContact* pContact) const {
    DDON_STUB("MtGeometry::getClosest")
    return {};
}

__attribute__((weak)) bool MtGeometry::getClosestXZ(const MtGeometry& g, MtContact* pContact) const {
    DDON_STUB("MtGeometry::getClosestXZ")
    return {};
}

__attribute__((weak)) bool MtGeometry::isFind(const MtGeometry& g, const MtVector3& v, MtContact* pContact) const {
    DDON_STUB("MtGeometry::isFind")
    return {};
}

__attribute__((weak)) bool MtGeometry::isContact(const MtGeometry& g, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1) const {
    DDON_STUB("MtGeometry::isContact")
    return {};
}

inline MtGeometry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeometry::MyDTI MtGeometry::DTI("MtGeometry", &::MtObject::DTI, 16ul, 0u, 1u);

MtObject* MtGeometry::MyDTI::newInstance() const {
    return nullptr;
}

