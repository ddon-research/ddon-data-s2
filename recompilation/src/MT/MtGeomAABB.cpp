// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomAABB.h"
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

inline MtGeomAABB::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomAABB::MyDTI MtGeomAABB::DTI("MtGeomAABB", &::MtGeomConvex::DTI, 48ul, 0u, 0u);

MtObject* MtGeomAABB::MyDTI::newInstance() const {
    return new (16) MtGeomAABB;
}

void* MtGeomAABB::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomAABB::DTI)->memAlloc(sz, align, MtGeomAABB::DTI.mID);
}

void MtGeomAABB::load(MtDataReader& fin) {
    mAABB.minpos.x = fin.readF32();
    mAABB.maxpos.x = fin.readF32();
    mAABB.minpos.y = fin.readF32();
    mAABB.maxpos.y = fin.readF32();
    mAABB.minpos.z = fin.readF32();
    mAABB.maxpos.z = fin.readF32();
    mAABB.minpos.pad_ = fin.readF32();
    mAABB.maxpos.pad_ = fin.readF32();
}

void MtGeomAABB::save(MtDataWriter& fout) {
    fout.writeF32(mAABB.minpos.x);
    fout.writeF32(mAABB.maxpos.x);
    fout.writeF32(mAABB.minpos.y);
    fout.writeF32(mAABB.maxpos.y);
    fout.writeF32(mAABB.minpos.z);
    fout.writeF32(mAABB.maxpos.z);
    fout.writeF32(mAABB.minpos.pad_);
    fout.writeF32(mAABB.maxpos.pad_);
}

void MtGeomAABB::createProperty(MtPropertyList& s) {
    this->MtGeomConvex::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mAABB.minpos", &mAABB.minpos, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAABB.maxpos", &mAABB.maxpos, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAABB", &mAABB, 0u, 0u);
}

const MtDTI& MtGeomAABB::getDTI() const {
    return MtGeomAABB::DTI;
}

void MtGeomAABB::getBoundingAABB(MtAABB& aabb) const {
    aabb.minpos.x = mAABB.minpos.x;
    aabb.minpos.y = mAABB.minpos.y;
    aabb.minpos.z = mAABB.minpos.z;
    aabb.minpos.pad_ = 0.0f;
    aabb.maxpos.x = mAABB.maxpos.x;
    aabb.maxpos.y = mAABB.maxpos.y;
    aabb.maxpos.z = mAABB.maxpos.z;
    aabb.maxpos.pad_ = 0.0f;
}

void MtGeomAABB::getBoundingSphere(MtSphere& sphere) const {
    const f32 t0 = mAABB.maxpos.x;
    const f32 t1 = mAABB.maxpos.y;
    const f32 t2 = mAABB.minpos.x;
    const f32 t3 = mAABB.minpos.y;
    const f32 t4 = mAABB.maxpos.z;
    const f32 t5 = mAABB.minpos.z;
    sphere.pos.x = 0.5f * (t0 + t2);
    sphere.pos.y = 0.5f * (t1 + t3);
    sphere.pos.z = 0.5f * (t4 + t5);
    sphere.r = __builtin_sqrtf((((t0 - (0.5f * (t0 + t2))) * (t0 - (0.5f * (t0 + t2)))) + ((t1 - (0.5f * (t1 + t3))) * (t1 - (0.5f * (t1 + t3))))) + ((t4 - (0.5f * (t4 + t5))) * (t4 - (0.5f * (t4 + t5)))));
}

void MtGeomAABB::copy(const MtGeometry& input) {
    mAABB = static_cast<const MtGeomAABB&>(input).mAABB;
}

bool MtGeomAABB::isIntersect(const MtVector3& pos) const {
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

bool MtGeomAABB::isIntersect(const MtLine& line) const {
    return MtCollision::intersect(mAABB, line);
}

bool MtGeomAABB::isIntersect(const MtRay& ray) const {
    return MtCollision::intersect(mAABB, ray);
}

bool MtGeomAABB::isIntersect(const MtLineSegment& ls) const {
    return MtCollision::intersect(mAABB, ls);
}

bool MtGeomAABB::isIntersect(const MtSphere& sphere) const {
    return MtCollision::intersect(mAABB, sphere);
}

bool MtGeomAABB::isIntersect(const MtCapsule& capsule) const {
    return MtCollision::intersect(capsule, mAABB);
}

bool MtGeomAABB::isIntersect(const MtAABB& aabb) const {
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

bool MtGeomAABB::isIntersect(const MtOBB& obb) const {
    return MtCollision::intersect(mAABB, obb);
}

bool MtGeomAABB::isIntersect(const MtPlane& plane) const {
    return MtCollision::intersect(mAABB, plane);
}

bool MtGeomAABB::isIntersect(const MtPlaneXZ& planeXZ) const {
    return false;
}

bool MtGeomAABB::isIntersect(const MtTriangle& tri) const {
    return MtCollision::intersect(tri, mAABB);
}

bool MtGeomAABB::isIntersect(const MtCylinder& cylinder) const {
    return MtCollision::intersect(cylinder, mAABB);
}

bool MtGeomAABB::getClosest(const MtVector3& pos, MtContact* pContact) const {
    return MtCollision::closest(mAABB, pos, pContact);
}

bool MtGeomAABB::getClosest(const MtLine& line, MtContact* pContact) const {
    return MtCollision::closest(mAABB, line, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomAABB::getClosest(const MtRay& ray, MtContact* pContact) const {
    return MtCollision::closest(mAABB, ray, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomAABB::getClosest(const MtLineSegment& ls, MtContact* pContact) const {
    return MtCollision::closest(mAABB, ls, pContact, static_cast<f32*>(nullptr));
}

bool MtGeomAABB::getClosest(const MtSphere& sphere, MtContact* pContact) const {
    return MtCollision::closest(sphere, mAABB, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomAABB::getClosest(const MtCapsule& capsule, MtContact* pContact) const {
    return MtCollision::closest(mAABB, capsule, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::getClosest(const MtAABB& aabb, MtContact* pContact) const {
    return MtCollision::closest(mAABB, aabb, pContact, static_cast<MtContact*>(nullptr), true, true);
}

bool MtGeomAABB::getClosest(const MtOBB& obb, MtContact* pContact) const {
    return MtCollision::closest(mAABB, obb, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::getClosest(const MtPlane& plane, MtContact* pContact) const {
    return MtCollision::closest(mAABB, plane, pContact, static_cast<MtContact*>(nullptr), false);
}

bool MtGeomAABB::getClosest(const MtPlaneXZ& planeXZ, MtContact* pContact) const {
    return MtCollision::closest(mAABB, planeXZ, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::getClosest(const MtTriangle& tri, MtContact* pContact) const {
    return MtCollision::closest(tri, mAABB, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomAABB::getClosestXZ(const MtSphere& sphere, MtContact* pContact) const {
    return MtCollision::closestXZ(mAABB, sphere, pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::getClosestXZ(const MtCapsule& capsule, MtContact* pContact) const {
    return MtCollision::closestXZ(capsule, mAABB, static_cast<MtContact*>(nullptr), pContact);
}

bool MtGeomAABB::getClosestXZ(const MtAABB& aabb, MtContact* pContact) const {
    return false;
}

bool MtGeomAABB::getClosestXZ(const MtOBB& obb, MtContact* pContact) const {
    return false;
}

bool MtGeomAABB::isFind(const MtSphere& sphere, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mAABB, sphere, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::isFind(const MtCapsule& capsule, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mAABB, capsule, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::isFind(const MtAABB& aabb, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mAABB, aabb, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::isFind(const MtOBB& obb, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mAABB, obb, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::isFind(const MtPlane& plane, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mAABB, plane, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::isFind(const MtPlaneXZ& planeXZ, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mAABB, planeXZ, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr));
}

bool MtGeomAABB::isFind(const MtTriangle& tri, const MtVector3& v, MtContact* pContact) const {
    return MtCollision::find(mAABB, tri, v, static_cast<f32*>(nullptr), pContact, static_cast<MtContact*>(nullptr), 0.0001f, 0.001f);
}

MtVector3 MtGeomAABB::getSupportConst(const MtVector3& v) const {
    MtVector3 result;
    result.x = mAABB.minpos.x;
    result.y = mAABB.minpos.y;
    result.z = mAABB.minpos.z;
    result.pad_ = 0.0f;
    if (v.x > 0.0f) {
        result.x = mAABB.maxpos.x;
    }
    if (v.y > 0.0f) {
        result.y = mAABB.maxpos.y;
    }
    if (v.z > 0.0f) {
        result.z = mAABB.maxpos.z;
    }
    return result;
}

MtVector3 MtGeomAABB::getInternalPos() const {
    return MtVector3(0.5f * (mAABB.minpos.x + mAABB.maxpos.x), 0.5f * (mAABB.minpos.y + mAABB.maxpos.y), 0.5f * (mAABB.minpos.z + mAABB.maxpos.z));
}

void MtGeomAABB::addPos(const MtVector3& pos) {
    mAABB.minpos.x = pos.x + mAABB.minpos.x;
    mAABB.minpos.y = pos.y + mAABB.minpos.y;
    mAABB.minpos.z = pos.z + mAABB.minpos.z;
    mAABB.maxpos.x = pos.x + mAABB.maxpos.x;
    mAABB.maxpos.y = pos.y + mAABB.maxpos.y;
    mAABB.maxpos.z = pos.z + mAABB.maxpos.z;
}

