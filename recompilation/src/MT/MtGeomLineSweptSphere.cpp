// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomLineSweptSphere.h"
#include "MtAllocator.h"
#include "MtCollision.h"
#include "MtDTI.h"
#include "MtGeomCapsule.h"
#include "MtGeometry3D.h"
#include "MtMath.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& MtGeomLineSweptSphere::getDTI() const {
    return MtGeomLineSweptSphere::DTI;
}

void* MtGeomLineSweptSphere::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomLineSweptSphere::DTI)->memAlloc(sz, align, MtGeomLineSweptSphere::DTI.mID);
}

MtGeomLineSweptSphere::~MtGeomLineSweptSphere() {
}

void MtGeomLineSweptSphere::createPropertyList(MtPropertyList& s) {
    this->MtGeomCapsule::createProperty(s);
}

bool MtGeomLineSweptSphere::isFind(const MtSphere& sphere, const MtVector3& v, MtContact* pContact) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::find(s0, sphere, v0, nullptr, pContact, nullptr);
}

bool MtGeomLineSweptSphere::isFind(const MtCapsule& capsule, const MtVector3& v, MtContact* pContact) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::find(s0, capsule, v0, nullptr, pContact, nullptr);
}

bool MtGeomLineSweptSphere::isFind(const MtAABB& aabb, const MtVector3& v, MtContact* pContact) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::find(s0, aabb, v0, nullptr, pContact, nullptr);
}

bool MtGeomLineSweptSphere::isFind(const MtOBB& obb, const MtVector3& v, MtContact* pContact) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::find(s0, obb, v0, nullptr, pContact, nullptr);
}

bool MtGeomLineSweptSphere::isFind(const MtPlane& plane, const MtVector3& v, MtContact* pContact) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::find(s0, plane, v0, nullptr, pContact, nullptr);
}

bool MtGeomLineSweptSphere::isFind(const MtPlaneXZ& planeXZ, const MtVector3& v, MtContact* pContact) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::find(s0, planeXZ, v0, nullptr, pContact, nullptr);
}

bool MtGeomLineSweptSphere::isFind(const MtTriangle& tri, const MtVector3& v, MtContact* pContact) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::find(s0, tri, v0, nullptr, pContact, nullptr);
}

bool MtGeomLineSweptSphere::isContact(const MtSphere& sphere, const MtVector3& v, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::contact(s0, sphere, v0, v1, nullptr, pContact0, pContact1);
}

bool MtGeomLineSweptSphere::isContact(const MtCapsule& capsule, const MtVector3& v, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1) const {
    const MtSphere s0 = mCapsule.getSpherePoint0();
    const MtVector3 v0 = mCapsule.p1 - mCapsule.p0;
    return MtCollision::contact(s0, capsule, v0, v1, nullptr, pContact0, pContact1);
}

inline MtGeomLineSweptSphere::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomLineSweptSphere::MyDTI MtGeomLineSweptSphere::DTI("MtGeomLineSweptSphere", &::MtGeomCapsule::DTI, 64ul, 0u, 0u);

MtObject* MtGeomLineSweptSphere::MyDTI::newInstance() const {
    return new (16) MtGeomLineSweptSphere;
}

