// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeometry3D.h"
#include "MtCollision.h"
#include "MtCollisionEpa.h"
#include "MtCollisionGjk.h"
#include "MtCollisionMinkowskiDiff.h"
#include "MtCollisionSimplexSolver.h"
#include "MtDTI.h"
#include "MtDataReader.h"
#include "MtDataWriter.h"
#include "MtGeomAABB.h"
#include "MtGeomCapsule.h"
#include "MtGeomLine.h"
#include "MtGeomLineSegment.h"
#include "MtGeomLineSweptSphere.h"
#include "MtGeomOBB.h"
#include "MtGeomPlane.h"
#include "MtGeomRay.h"
#include "MtGeomSphere.h"
#include "MtGeomTriangle.h"
#include "MtMath.h"
#include "MtObject.h"
#include "MtPrimitive3D.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

f32 MtGeomConvex::DISTANCE_DEFAULT_MARGIN = 0x1.47ae14p-5f;

MtObject* MtGeometry::MyDTI::newInstance() const {
    return nullptr;
}

void MtGeometry::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 8193u, 0u);
}

bool MtGeometry::isIntersect(const MtGeometry& g) const {
    switch (g.getType()) {
    case TYPE_LINE:
        return isIntersect(static_cast<const MtGeomLine&>(g).mLine);
    case TYPE_RAY:
        return isIntersect(static_cast<const MtGeomRay&>(g).mRay);
    case TYPE_LINESEGMENT:
        return isIntersect(static_cast<const MtGeomLineSegment&>(g).mLineSegment);
    case TYPE_SPHERE:
        return isIntersect(static_cast<const MtGeomSphere&>(g).mSphere);
    case TYPE_CAPSULE:
    case TYPE_LINESWEPTSPHERE:
        return isIntersect(static_cast<const MtGeomCapsule&>(g).mCapsule);
    case TYPE_AABB:
        return isIntersect(static_cast<const MtGeomAABB&>(g).mAABB);
    case TYPE_OBB:
        return isIntersect(static_cast<const MtGeomOBB&>(g).mOBB);
    case TYPE_PLANE:
        return isIntersect(static_cast<const MtGeomPlane&>(g).mPlane);
    case TYPE_PLANE_XZ:
        return isIntersect(static_cast<const MtGeomPlaneXZ&>(g).mPlaneXZ);
    case TYPE_TRIANGLE:
        return isIntersect(static_cast<const MtGeomTriangle&>(g).mTriangle);
    case TYPE_CONVEX_HULL:
        switch (getType()) {
        case TYPE_LINESEGMENT:
        case TYPE_SPHERE:
        case TYPE_CAPSULE:
        case TYPE_AABB:
        case TYPE_OBB:
        case TYPE_CONVEX_HULL:
        case TYPE_TRIANGLE:
        case TYPE_LINESWEPTSPHERE:
        {
            MtCollisionGjk gjk(MtCollisionGjk::DEFAULT_EPSILON, 64u, 0.001f, 0.001f);
            return gjk.closest(static_cast<const MtGeomConvex&>(*this), static_cast<const MtGeomConvex&>(g), nullptr, nullptr);
        }
        default:
            break;
        }
        break;
    default:
        break;
    }
    return false;
}

bool MtGeometry::getClosest(const MtGeometry& g, MtContact* pContact) const {
    switch (g.getType()) {
    case TYPE_LINE:
        return getClosest(static_cast<const MtGeomLine&>(g).mLine, pContact);
    case TYPE_RAY:
        return getClosest(static_cast<const MtGeomRay&>(g).mRay, pContact);
    case TYPE_LINESEGMENT:
        return getClosest(static_cast<const MtGeomLineSegment&>(g).mLineSegment, pContact);
    case TYPE_SPHERE:
        return getClosest(static_cast<const MtGeomSphere&>(g).mSphere, pContact);
    case TYPE_CAPSULE:
    case TYPE_LINESWEPTSPHERE:
        return getClosest(static_cast<const MtGeomCapsule&>(g).mCapsule, pContact);
    case TYPE_AABB:
        return getClosest(static_cast<const MtGeomAABB&>(g).mAABB, pContact);
    case TYPE_OBB:
        return getClosest(static_cast<const MtGeomOBB&>(g).mOBB, pContact);
    case TYPE_PLANE:
        return getClosest(static_cast<const MtGeomPlane&>(g).mPlane, pContact);
    case TYPE_PLANE_XZ:
        return getClosest(static_cast<const MtGeomPlaneXZ&>(g).mPlaneXZ, pContact);
    case TYPE_TRIANGLE:
        return getClosest(static_cast<const MtGeomTriangle&>(g).mTriangle, pContact);
    case TYPE_CONVEX_HULL:
        switch (getType()) {
        case TYPE_LINESEGMENT:
        case TYPE_SPHERE:
        case TYPE_CAPSULE:
        case TYPE_AABB:
        case TYPE_OBB:
        case TYPE_CONVEX_HULL:
        case TYPE_TRIANGLE:
        case TYPE_LINESWEPTSPHERE:
        {
            MtCollisionGjk gjk(MtCollisionGjk::DEFAULT_EPSILON, 64u, 0.001f, 0.001f);
            return gjk.closest(static_cast<const MtGeomConvex&>(*this), static_cast<const MtGeomConvex&>(g), pContact, nullptr);
        }
        default:
            break;
        }
        break;
    default:
        break;
    }
    return false;
}

bool MtGeometry::getClosestXZ(const MtGeometry& g, MtContact* pContact) const {
    switch (g.mType) {
    case TYPE_SPHERE:
        return getClosestXZ(static_cast<const MtGeomSphere&>(g).mSphere, pContact);
    case TYPE_CAPSULE:
        return getClosestXZ(static_cast<const MtGeomCapsule&>(g).mCapsule, pContact);
    case TYPE_AABB:
        return getClosestXZ(static_cast<const MtGeomAABB&>(g).mAABB, pContact);
    case TYPE_OBB:
        return getClosestXZ(static_cast<const MtGeomOBB&>(g).mOBB, pContact);
    case TYPE_LINESWEPTSPHERE:
        return getClosestXZ(static_cast<const MtGeomLineSweptSphere&>(g).mCapsule, nullptr);
    default:
        break;
    }
    return false;
}

bool MtGeometry::isFind(const MtGeometry& g, const MtVector3& v, MtContact* pContact) const {
    switch (g.getType()) {
    case TYPE_LINE:
    case TYPE_RAY:
    case TYPE_LINESEGMENT:
        return g.isFind(*this, v, pContact);
    case TYPE_SPHERE:
        return isFind(static_cast<const MtGeomSphere&>(g).mSphere, v, pContact);
    case TYPE_CAPSULE:
    case TYPE_LINESWEPTSPHERE:
        return isFind(static_cast<const MtGeomCapsule&>(g).mCapsule, v, pContact);
    case TYPE_AABB:
        return isFind(static_cast<const MtGeomAABB&>(g).mAABB, v, pContact);
    case TYPE_OBB:
        return isFind(static_cast<const MtGeomOBB&>(g).mOBB, v, pContact);
    case TYPE_PLANE:
        return isFind(static_cast<const MtGeomPlane&>(g).mPlane, v, pContact);
    case TYPE_PLANE_XZ:
        return isFind(static_cast<const MtGeomPlaneXZ&>(g).mPlaneXZ, v, pContact);
    case TYPE_TRIANGLE:
        return isFind(static_cast<const MtGeomTriangle&>(g).mTriangle, v, pContact);
    case TYPE_CONVEX_HULL:
        switch (getType()) {
        case TYPE_LINESEGMENT:
        case TYPE_SPHERE:
        case TYPE_CAPSULE:
        case TYPE_AABB:
        case TYPE_OBB:
        case TYPE_CONVEX_HULL:
        case TYPE_TRIANGLE:
        case TYPE_LINESWEPTSPHERE:
        {
            MtCollisionGjk gjk(MtCollisionGjk::DEFAULT_EPSILON, 64u, 0.001f, 0.001f);
            return gjk.find(static_cast<const MtGeomConvex&>(*this), static_cast<const MtGeomConvex&>(g), v, pContact, nullptr, true);
        }
        default:
            break;
        }
        break;
    default:
        break;
    }
    return false;
}

__attribute__((weak)) bool MtGeometry::isContact(const MtGeometry& g, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1) const {
    DDON_STUB("MtGeometry::isContact")
    return {};
}

MtObject* MtGeomConvex::MyDTI::newInstance() const {
    return nullptr;
}

MtVector3 MtGeomConvex::getSupportMarginConst(const MtVector3& v) const {
    const f32 vLen = v.length();
    const f32 margin = getMargin();
    MtVector3 support = getSupportConst(v);
    support += v * (1.0f / vLen) * margin;
    return support;
}

MtVector3 MtGeomConvex::getSupportMargin(const MtVector3& v) {
    const f32 vLen = v.length();
    const f32 margin = getMargin();
    MtVector3 support = getSupport(v);
    support += v * (1.0f / vLen) * margin;
    return support;
}

void MtGeomConvex::load(MtDataReader& fin) {
}

void MtGeomConvex::save(MtDataWriter& fout) {
}

void MtGeomConvex::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 8193u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMargin", &mMargin, 8192u, 0u);
}

void MtGeometry::getBoundingAABB(MtAABB& aabb) const {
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

void MtGeometry::transform(const MtGeometry& input, const MtMatrix& transform_matrix) {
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

void MtGeomConvex::setScale(f32 scale) {
}

void MtGeomConvex::addPos(const MtVector3& pos) {
}

inline MtGeometry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeometry::MyDTI MtGeometry::DTI("MtGeometry", &::MtObject::DTI, 16ul, 0u, 1u);

inline MtGeomConvex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomConvex::MyDTI MtGeomConvex::DTI("MtGeomConvex", &::MtGeometry::DTI, 16ul, 0u, 1u);

template MtCollisionUtil::EpaFace* MtCollisionEpa<MtGeomConvex, MtGeomConvex>::addFace(unsigned short, unsigned short, unsigned short);

template bool MtCollisionEpa<MtGeomConvex, MtGeomConvex>::getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<MtGeomConvex, MtGeomConvex>&, MtCollisionUtil::MtSimplexSolver&, MtContact&, MtContact&);

template bool MtCollisionEpa<MtGeomConvex, MtGeomConvex>::isInsideOriginInTetrahedron(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&);

template bool MtCollisionEpa<MtGeomConvex, MtGeomConvex>::makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<MtGeomConvex, MtGeomConvex>&, MtCollisionUtil::MtSimplexSolver&);

template void MtCollisionEpa<MtGeomConvex, MtGeomConvex>::searchExpandEdge(MtCollisionUtil::EpaFace&, unsigned int, const MtVector3&, unsigned int);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtGeomConvex, MtGeomConvex> >(MtCollisionUtil::MtMinkowskiDiffBase<MtGeomConvex, MtGeomConvex>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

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

template bool MtCollisionGjk::closest(const MtGeomConvex&, const MtGeomConvex&, MtContact*, MtContact*);

template unsigned int MtCollisionUtil::MtSimplexSolver::closestTriangle<true>(MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&);

