// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionEpa.h"
#include "../MT/MtCollisionGjk.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionMinkowskiDiff.h"
#include "../MT/MtCollisionPrimitive3D.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "nPhysicsThread.h"
#include "rCollision.h"
#include "rCollisionHeightField.h"
#include "sMain.h"
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 sCollision::enumSphereTriangleFuncForPairPolygon(sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    Sbc* pSbc = getInstance()->getSbc(info.SbcNo);
    rCollision* pRSbc = pSbc->mpRSbc;
    const rCollision::Leaf* pHitLeaf = info.getSbcHitLeaf();
    MtTriangle tri0;
    MtTriangle tri1;
    pRSbc->getTriangle(tri0, info.PartsNo, pHitLeaf->TriangleIndex[0]);
    pRSbc->getTriangle(tri1, info.PartsNo, pHitLeaf->TriangleIndex[1]);
    const MtVector3& triNormal = pRSbc->getTriangleNormal(info.PartsNo, pHitLeaf->TriangleIndex[0]);
    const MtPlane triPlane(triNormal, tri0.p0);
    const MtSphere& sphere_original = static_cast<MtGeomSphere*>(MyCollisionInfo.getGeometryUse())->mSphere;
    const MtVector3& cpos = *MyCollisionInfo.getPosUse();
    const MtSphere sphere = sphere_original + cpos;
    const MtVector3& cspeed = *MyCollisionInfo.getSpeedUse();
    const MtVector3 cspeedN = cspeed.normalize();
    MtContact contact;
    bool FlgEdgeHit = false;
    f32 dist;
    MtTriangle tri;
    if (!castSphereForPairPolygon(info, cpos, cspeed, sphere_original, *MyCollisionInfo.pCollisionParam, contact, FlgEdgeHit, tri, dist)) {
        return 0;
    }
    if (contact.toi == 0.0f) {
        if (MyCollisionInfo.pCollisionParam->isEnablePathBackSinkIn() && dist < 0.0f) {
            return 0;
        }
        const bool FlgFrontHit = dist > 0.0f;
        if (!MyCollisionInfo.FlgBackHit || !FlgFrontHit) {
            if (MyCollisionInfo.deepestDistance <= contact.distance) {
                return 0;
            }
        }
        MyCollisionInfo.contact.initialize(contact);
        MyCollisionInfo.NearestToi = 0.0f;
        MyCollisionInfo.contact.distance = contact.distance - EPSILON;
        MyCollisionInfo.deepestDistance = MyCollisionInfo.contact.distance;
        MyCollisionInfo.FlgEdgeHit = FlgEdgeHit;
        MyCollisionInfo.FlgBackHit = !FlgFrontHit;
    } else {
        f32 setT = contact.toi * MtCollisionUtil::calcF32Reciprocal(cspeed.length());
        if (!canSetCastConvexInfo(setT, contact.normal, info, MyCollisionInfo, triNormal, MyCollisionInfo.HitEpsilon)) {
            return 0;
        }
        MyCollisionInfo.contact.initialize(contact);
        MyCollisionInfo.NearestToi = setT;
        MyCollisionInfo.FlgEdgeHit = FlgEdgeHit;
    }
    MyCollisionInfo.hitPos = contact.pos;
    MyCollisionInfo.hitNormal = -contact.normal;
    MyCollisionInfo.hitPlane = triPlane;
    MyCollisionInfo.cposHited = cpos;
    MyCollisionInfo.cspeedHited = cspeed;
    MyCollisionInfo.FlgScrHit = true;
    MyCollisionInfo.info = info;
    MyCollisionInfo.contact.bFind = true;
    return 1;
}

u32 sCollision::enumSphereTriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    const MtSphere& sphere = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomUse)->mSphere;
    const MtVector3& cpos = *MyCollisionInfo.pcposUse;
    const MtVector3& cspeed = *MyCollisionInfo.pcspeedUse;
    MtSphere s(sphere.getPosFast() + cpos, sphere.r);
    return enumSphereTriangleFuncCore(info, cpos, cspeed, s, MyCollisionInfo);
}

u32 sCollision::enumSphereTriangleFuncCore(const sCollision::SbcInfo& info, const MtVector3& cpos, const MtVector3& cspeed, const MtSphere& sphere, sCollision::ScrCollisionInfoCastConvex& MyCollisionInfo) {
    const MtVector3& spos = sphere.getPosFast();
    MtTriangle tri;
    info.getTriangle(tri.p0, tri.p1, tri.p2);
    if (info.isHitDynamicSbc()) {
        if (tri.isDegeneracy()) {
            return 0;
        }
        if (MyCollisionInfo.info.isHitSbc() && MyCollisionInfo.contact.distance < 0.0f) {
            return 0;
        }
    }
    MtVector3 triNormal = info.getNormal();
    MtContact contact;
    bool EdgeHit = false;
    const bool FlgAdj0 = info.isCheckEdge(0);
    const bool FlgAdj1 = info.isCheckEdge(1);
    const bool FlgAdj2 = info.isCheckEdge(2);
    if (!castSphere(sphere, cspeed, tri, triNormal, EdgeHit, &contact, FlgAdj0, FlgAdj1, FlgAdj2)) {
        return 0;
    }
    if (contact.toi == 0.0f) {
        MtPlane triPlane(triNormal, tri.p0);
        const f32 distFromPos = MtCollision::distance(triPlane, spos);
        if (MyCollisionInfo.pCollisionParam->isEnablePathBackSinkIn() && distFromPos < 0.0f) {
            return 0;
        }
        const bool FlgFrontHit = distFromPos > 0.0f;
        if (!MyCollisionInfo.FlgBackHit || !FlgFrontHit) {
            if (MyCollisionInfo.deepestDistance <= contact.distance) {
                return 0;
            }
        }
        MyCollisionInfo.contact.initialize(contact);
        MyCollisionInfo.hitPos = contact.pos;
        MyCollisionInfo.hitNormal = -contact.normal;
        MyCollisionInfo.hitPlane = triPlane;
        MyCollisionInfo.cposHited = cpos;
        MyCollisionInfo.cspeedHited = cspeed;
        MyCollisionInfo.contact.bFind = true;
        MyCollisionInfo.info = info;
        MyCollisionInfo.NearestToi = 0.0f;
        MyCollisionInfo.contact.distance = contact.distance - EPSILON;
        MyCollisionInfo.deepestDistance = MyCollisionInfo.contact.distance;
        MyCollisionInfo.FlgEdgeHit = EdgeHit;
        MyCollisionInfo.FlgScrHit = true;
        MyCollisionInfo.FlgBackHit = !FlgFrontHit;
        return 1;
    }
    f32 setT = contact.toi * MtCollisionUtil::calcF32Reciprocal(cspeed.length());
    if (!canSetCastConvexInfo(setT, contact.normal, info, MyCollisionInfo, triNormal, MyCollisionInfo.HitEpsilon)) {
        return 0;
    }
    MtPlane triPlane(triNormal, tri.p0);
    MyCollisionInfo.contact.initialize(contact);
    MyCollisionInfo.hitPos = contact.pos;
    MyCollisionInfo.hitNormal = -contact.normal;
    MyCollisionInfo.hitPlane = triPlane;
    MyCollisionInfo.cposHited = MyCollisionInfo.cposTrans;
    MyCollisionInfo.cspeedHited = MyCollisionInfo.cspeedTrans;
    MyCollisionInfo.contact.bFind = true;
    MyCollisionInfo.info = info;
    MyCollisionInfo.NearestToi = setT;
    MyCollisionInfo.FlgEdgeHit = EdgeHit;
    MyCollisionInfo.FlgScrHit = true;
    return 1;
}

u32 sCollision::enumSphereMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    const MtSphere& sphere = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomOrg)->mSphere;
    MtSphere& sphereT = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomTrans)->mSphere;
    MtMatrix matI = *info.pMoveMatrixInverse;
    const MtVector3& spos = sphere.getPosFast();
    MyCollisionInfo.cposTrans = MtCollisionUtil::calcVec3MtxTransformPos(MyCollisionInfo.cpos, matI);
    MyCollisionInfo.cspeedTrans = MyCollisionInfo.cspeed.transformNormal(matI);
    sphereT.initialize(spos.transformNormal(matI), sphere.r);
    MyCollisionInfo.pcposUse = &MyCollisionInfo.cposTrans;
    MyCollisionInfo.pcspeedUse = &MyCollisionInfo.cspeedTrans;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomTrans;
    if (pTraverseGeometry != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        MtAABB aabbStart;
        sphereT.getBoundingAABB(aabbStart);
        aabbStart += MyCollisionInfo.cposTrans;
        MtAABB aabbEnd = aabbStart + MyCollisionInfo.cspeedTrans;
        aabb = aabbStart.getInflateAABB(aabbEnd);
    }
    return 0;
}

u32 sCollision::enumSphereMoveFunc_mv(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    MtSphere& sphere = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomOrg)->mSphere;
    MtSphere& sphereT = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomTrans)->mSphere;
    MtMatrix matI = *info.pMoveMatrixInverse;
    MtMatrix matIOld = *info.pMoveMatrixOInverse;
    MtVector3 MovedPos = MyCollisionInfo.cpos + MyCollisionInfo.cspeed;
    MovedPos = MtCollisionUtil::calcVec3MtxTransformPos(MovedPos, matI);
    MyCollisionInfo.cposTrans = MtCollisionUtil::calcVec3MtxTransformPos(MyCollisionInfo.cpos, matIOld);
    MyCollisionInfo.cspeedTrans = MovedPos - MyCollisionInfo.cposTrans;
    MtVector3 sposInv = sphere.getPos().transformNormal(matIOld);
    sphereT.initialize(sposInv, sphere.r);
    MyCollisionInfo.pcposUse = &MyCollisionInfo.cposTrans;
    MyCollisionInfo.pcspeedUse = &MyCollisionInfo.cspeedTrans;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomTrans;
    if (pTraverseGeometry != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        MyCollisionInfo.getBoundingAABBByTrans(aabb);
    }
    return 0;
}

u32 sCollision::enumSphereResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& sbc, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    MtSphere& sphere = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomOrg)->mSphere;
    MyCollisionInfo.pcposUse = &MyCollisionInfo.cpos;
    MyCollisionInfo.pcspeedUse = &MyCollisionInfo.cspeed;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    if (pTraverseGeometry != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        MtAABB aabbStart;
        sphere.getBoundingAABB(aabbStart);
        aabbStart += MyCollisionInfo.cpos;
        MtAABB aabbEnd = aabbStart + MyCollisionInfo.cspeed;
        aabb = aabbStart.getInflateAABB(aabbEnd);
    }
    return 0;
}

u32 sCollision::enumSphereHeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    SbcInfo& info = *pCallback->mpSbcInfo;
    rCollisionHeightField* pRSbcHF = getInstance()->getSbcHeightFieldByHandle(info.HitHeightFieldHandle)->getHeightFieldResource();
    const u32 NowCellGroupIndex = pRSbcHF->getGridInCellGroupIndex(info.HitHeightFieldU, info.HitHeightFieldV);
    const rCollisionHeightField::cCellGroup& NowCellGroup = pRSbcHF->getCellGroup(NowCellGroupIndex);
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    const MtSphere& sphere = static_cast<MtGeomSphere*>(MyCollisionInfo.getGeometryUse())->mSphere;
    const MtVector3& cpos = *MyCollisionInfo.getPosUse();
    const MtVector3& cspeed = *MyCollisionInfo.getSpeedUse();
    MtSphere s(sphere.getPosFast() + cpos, sphere.r);
    MtTriangle triA;
    MtTriangle triB;
    MtVector3 RectLT;
    MtVector3 RectLB;
    MtVector3 RectRT;
    MtVector3 RectRB;
    pRSbcHF->getCellGroupTriangleAndRect(triA, triB, RectLT, RectLB, RectRT, RectRB, NowCellGroupIndex);
    const MtVector3& CellNormal = NowCellGroup.getPolygonNormal(0);
    MtContact contact;
    MtPlane CellPlane;
    u32 vid;
    if (NowCellGroup.mFlgFlatAndPlaneXZ) {
        MtRect3D_XZ rect3D_XZ;
        rect3D_XZ.initialize(RectLT.x, RectLT.z, RectRB.x, RectRB.z, RectLT.y);
        if (!MtCollision::findCore(s, rect3D_XZ, cspeed, contact, vid, true)) {
            return 0;
        }
        CellPlane = rect3D_XZ.getPlane();
    } else if (NowCellGroup.mFlgFlat) {
        MtCollisionUtil::MtRect3DC rect3DC;
        rect3DC.initialize(RectLT, RectLB, RectRT, RectRB, CellNormal);
        if (cspeed.lengthSq() < 1.1920929e-07f) {
            if (!MtCollision::closestCore(s, rect3DC, contact, vid)) {
                return 0;
            }
        } else {
            if (!MtCollision::findCore(s, rect3DC, cspeed, contact, vid, true)) {
                return 0;
            }
        }
        CellPlane = rect3DC.getPlane();
    } else {
        return 0;
    }
    const f32 t = contact.toi / cspeed.length();
    if (t > MyCollisionInfo.NearestToi) {
        return 0;
    }
    info.HitHeightFieldTriID = MtCollision::getCoGIdFast(triA, contact.pos) == MtCollisionUtil::TRI_VORONOI_INTERNAL ? 0 : 1;
    MyCollisionInfo.contact.initialize(contact);
    MyCollisionInfo.hitPos = contact.pos;
    MyCollisionInfo.hitNormal = -contact.normal;
    MyCollisionInfo.hitPlane = CellPlane;
    MyCollisionInfo.cposHited = MyCollisionInfo.cposTrans;
    MyCollisionInfo.cspeedHited = MyCollisionInfo.cspeedTrans;
    MyCollisionInfo.contact.bFind = true;
    MyCollisionInfo.info = info;
    MyCollisionInfo.NearestToi = t;
    MyCollisionInfo.FlgEdgeHit = vid != MtCollisionUtil::TRI_VORONOI_INTERNAL;
    MyCollisionInfo.FlgScrHit = true;
    return 1;
}

void sCollision::enumSphereTriBeforeFunc(const MtSphere& s, sCollision::ScrCollisionInfo& MyCollisionInfo) {
    MyCollisionInfo.workVec[3] = s.r;
    MyCollisionInfo.workVec[1] = s.getPosFast() - s.r - EPSILON_LOOSELY;
    MyCollisionInfo.workVec[2] = s.getPosFast() + s.r + EPSILON_LOOSELY;
}

u32 sCollision::enumCapsuleTriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    sCollision::ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<sCollision::ScrCollisionInfoCastConvex&>(CollisionInfo);
    const MtVector3& cpos = *MyCollisionInfo.getPosUse();
    const MtVector3& cspeed = *MyCollisionInfo.getSpeedUse();
    const MtVector3 cspeedN = cspeed.normalize();
    const MtCapsule& capsule = static_cast<MtGeomCapsule*>(MyCollisionInfo.getGeometryUse())->mCapsule;
    const MtCapsule capsuleW = capsule + cpos;
    const MtLineSegment& capsuleAxisW = capsuleW.getAxisFast();
    MtTriangle tri;
    info.getTriangle(tri.p0, tri.p1, tri.p2);
    const sCollision::Param& param = *MyCollisionInfo.pCollisionParam;
    const MtVector3 triNormal = info.getNormal();
    const MtPlane triPlane(triNormal, tri.p0);
    f32 t;
    MtContact contact;
    bool bSinkInEnable = cspeed == MtVector3::Zero || cspeedN.innerProduct(triNormal) <= 0.0f;
    if (info.isHitDynamicSbc()) {
        if (tri.isDegeneracy()) {
            return 0;
        }
        if (MyCollisionInfo.info.isHitSbc() && MyCollisionInfo.contact.distance < 0.0f) {
            return 0;
        }
    }
    const bool FlgEnableEdge0 = info.isCheckEdge(0);
    const bool FlgEnableEdge1 = info.isCheckEdge(1);
    const bool FlgEnableEdge2 = info.isCheckEdge(2);
    bool FlgEdgeHit = false;
    if (!findLocal(capsuleW, tri, triNormal, cspeed, MyCollisionInfo.NearestToi, &t, &contact, FlgEdgeHit, FlgEnableEdge0, FlgEnableEdge1, FlgEnableEdge2)) {
        return 0;
    }
    bSinkInEnable &= contact.distance < 0.0f;
    if (bSinkInEnable == true) {
        if (param.isEnablePathBackSinkIn()) {
            MtCollision::sqrDistance(tri, capsuleAxisW, &t);
            const MtVector3 nposAxis = capsuleAxisW.getPos(t);
            const f32 distNPos2Plane = MtCollision::distance(triPlane, nposAxis);
            if (distNPos2Plane < 0.0f) {
                return 0;
            }
        }
        if (contact.distance >= MyCollisionInfo.deepestDistance) {
            return 0;
        }
        MyCollisionInfo.contact.initialize(contact);
        MyCollisionInfo.hitPos = contact.pos;
        MyCollisionInfo.hitNormal = -contact.normal;
        MyCollisionInfo.hitPlane = triPlane;
        MyCollisionInfo.NearestToi = 0.0f;
        MyCollisionInfo.deepestDistance = contact.distance - EPSILON;
        MyCollisionInfo.contact.distance = MyCollisionInfo.deepestDistance;
        MyCollisionInfo.contact.bFind = true;
        MyCollisionInfo.info = info;
        MyCollisionInfo.cposHited = cpos;
        MyCollisionInfo.cspeedHited = cspeed;
        MyCollisionInfo.FlgEdgeHit = FlgEdgeHit;
    } else {
        if (MyCollisionInfo.deepestDistance != 3.40282347e+38f) {
            return 0;
        }
        if (cspeed.lengthSq() < 0.001f * 0.001f) {
            return 0;
        }
        if (cspeedN.innerProduct(triNormal) > 0.0f) {
            return 0;
        }
        f32 setT = contact.toi * MtCollisionUtil::calcF32Reciprocal(cspeed.length());
        if (contact.toi == 0.0f && contact.distance <= 0.0f) {
            contact.distance = 0.0f;
        } else if (!canSetCastConvexInfo(setT, contact.normal, info, MyCollisionInfo, triNormal, MyCollisionInfo.HitEpsilon)) {
            return 0;
        }
        MyCollisionInfo.contact.initialize(contact);
        MyCollisionInfo.hitPos = contact.pos;
        MyCollisionInfo.hitNormal = -contact.normal;
        MyCollisionInfo.hitPlane = triPlane;
        MyCollisionInfo.contact.bFind = true;
        MyCollisionInfo.info = info;
        MyCollisionInfo.cposHited = cpos;
        MyCollisionInfo.cspeedHited = cspeed;
        MyCollisionInfo.FlgEdgeHit = FlgEdgeHit;
        MyCollisionInfo.NearestToi = setT;
    }
    MyCollisionInfo.FlgScrHit = true;
    return 1;
}

u32 sCollision::enumCapsuleMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    const MtCapsule& capsule = static_cast<MtGeomCapsule*>(MyCollisionInfo.pGeomOrg)->mCapsule;
    MtCapsule& capsuleT = static_cast<MtGeomCapsule*>(MyCollisionInfo.pGeomTrans)->mCapsule;
    const MtMatrix& matI = *info.pMoveMatrixInverse;
    const MtVector3& MovedPos = MyCollisionInfo.workVec[0];
    const MtVector3 MovedPosT = MtCollisionUtil::calcVec3MtxTransformPos(MovedPos, matI);
    // workaround
    const MtVector3 t0 = MtCollisionUtil::calcVec3MtxTransformPos(MyCollisionInfo.cpos, matI);
    __builtin_memcpy(&MyCollisionInfo.cposTrans, &t0, sizeof(MtVector3));
    const MtVector3 t1 = MovedPosT - MyCollisionInfo.cposTrans;
    __builtin_memcpy(&MyCollisionInfo.cspeedTrans, &t1, sizeof(MtVector3));
    const MtVector3 t2 = capsule.p0.transformNormal(matI);
    __builtin_memcpy(&capsuleT.p0, &t2, sizeof(MtVector3));
    const MtVector3 t3 = capsule.p1.transformNormal(matI);
    __builtin_memcpy(&capsuleT.p1, &t3, sizeof(MtVector3));
    capsuleT.r = capsule.r;
    MyCollisionInfo.pcposUse = &MyCollisionInfo.cposTrans;
    MyCollisionInfo.pcspeedUse = &MyCollisionInfo.cspeedTrans;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomTrans;
    if (pTraverseGeometry != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        MyCollisionInfo.getBoundingAABBByTrans(aabb);
    }
    return 0;
}

u32 sCollision::enumCapsuleResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    MtCapsule& capsule = static_cast<MtGeomCapsule*>(MyCollisionInfo.pGeomOrg)->mCapsule;
    MyCollisionInfo.pcposUse = &MyCollisionInfo.cpos;
    MyCollisionInfo.pcspeedUse = &MyCollisionInfo.cspeed;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    if (pTraverseGeometry != nullptr) {
        MtAABB aabbStart;
        capsule.getBoundingAABB(aabbStart);
        aabbStart += MyCollisionInfo.cpos;
        MtAABB aabbEnd = aabbStart + MyCollisionInfo.cspeed;
        MtAABB& TraverseAABB = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        TraverseAABB = aabbStart.getInflateAABB(aabbEnd);
    }
    return 0;
}

u32 sCollision::enumCapsuleHeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    SbcInfo& info = *pCallback->mpSbcInfo;
    rCollisionHeightField* pRSbcHF = getInstance()->getSbcHeightFieldByHandle(info.HitHeightFieldHandle)->getHeightFieldResource();
    const u32 NowCellGroupIndex = pRSbcHF->getGridInCellGroupIndex(info.HitHeightFieldU, info.HitHeightFieldV);
    const rCollisionHeightField::cCellGroup& NowCellGroup = pRSbcHF->getCellGroup(NowCellGroupIndex);
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    const MtVector3& cpos = *MyCollisionInfo.getPosUse();
    const MtVector3& cspeed = *MyCollisionInfo.getSpeedUse();
    const MtCapsule& capsule = static_cast<MtGeomCapsule*>(MyCollisionInfo.getGeometryUse())->mCapsule;
    const MtCapsule capsuleUse = capsule + cpos;
    MtTriangle triA;
    MtTriangle triB;
    MtVector3 RectLT;
    MtVector3 RectLB;
    MtVector3 RectRT;
    MtVector3 RectRB;
    pRSbcHF->getCellGroupTriangleAndRect(triA, triB, RectLT, RectLB, RectRT, RectRB, NowCellGroupIndex);
    const MtVector3& CellNormal = NowCellGroup.getPolygonNormal(0);
    f32 HitToi = 3.40282347e+38f;
    MtContact contact;
    MtPlane CellPlane;
    u32 vid;
    if (NowCellGroup.mFlgFlatAndPlaneXZ) {
        MtRect3D_XZ rect3D_XZ;
        rect3D_XZ.initialize(RectLT.x, RectLT.z, RectRB.x, RectRB.z, RectLT.y);
        if (!MtCollision::findCore(capsuleUse, rect3D_XZ, cspeed, contact, vid, true)) {
            return 0;
        }
        CellPlane = rect3D_XZ.getPlane();
    } else if (NowCellGroup.mFlgFlat) {
        MtCollisionUtil::MtRect3DC rect3DC;
        rect3DC.initialize(RectLT, RectLB, RectRT, RectRB, CellNormal);
        if (!MtCollision::findCore(capsuleUse, rect3DC, cspeed, contact, vid, true)) {
            return 0;
        }
        CellPlane = rect3DC.getPlane();
    } else {
        return 0;
    }
    const f32 t = HitToi / cspeed.length();
    if (t > MyCollisionInfo.NearestToi) {
        return 0;
    }
    info.HitHeightFieldTriID = MtCollision::getCoGIdFast(triA, contact.pos) == MtCollisionUtil::TRI_VORONOI_INTERNAL ? 0 : 1;
    MyCollisionInfo.contact.initialize(contact);
    MyCollisionInfo.hitPos = contact.pos;
    MyCollisionInfo.hitNormal = contact.normal;
    MyCollisionInfo.hitPlane = CellPlane;
    MyCollisionInfo.cposHited = MyCollisionInfo.cposTrans;
    MyCollisionInfo.cspeedHited = MyCollisionInfo.cspeedTrans;
    MyCollisionInfo.contact.bFind = true;
    MyCollisionInfo.info = info;
    MyCollisionInfo.NearestToi = t;
    MyCollisionInfo.FlgEdgeHit = vid != MtCollisionUtil::TRI_VORONOI_INTERNAL;
    MyCollisionInfo.FlgScrHit = true;
    return 1;
}

__attribute__((weak)) u32 sCollision::enumAABBTriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumAABBTriangleFunc")
    return {};
}

u32 sCollision::enumAABBMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    sCollision::ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<sCollision::ScrCollisionInfoCastConvex&>(CollisionInfo);
    const MtAABB& aabbOrg = static_cast<const MtGeomAABB*>(MyCollisionInfo.pGeomOrg)->mAABB;
    MtOBB obbOrg;
    aabbOrg.convertOBB(obbOrg);
    MtOBB& obbTrans = static_cast<MtGeomOBB*>(MyCollisionInfo.pGeomTrans)->mOBB;
    const MtMatrix& matInverse = *info.pMoveMatrixInverse;
    obbTrans.coord = obbOrg.coord * matInverse;
    obbTrans.coord.m[3] = obbOrg.coord.m[3];
    obbTrans.extent = obbOrg.extent;
    MyCollisionInfo.cposTrans = MtCollisionUtil::calcVec3MtxTransformPos(MyCollisionInfo.cpos, matInverse);
    MyCollisionInfo.cspeedTrans = MyCollisionInfo.cspeed.transformNormal(matInverse);
    MyCollisionInfo.pcposUse = &MyCollisionInfo.cposTrans;
    MyCollisionInfo.pcspeedUse = &MyCollisionInfo.cspeedTrans;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomTrans;
    if (pTraverseGeometry != nullptr) {
        MtAABB& TraverseAABB = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        MtAABB aabbStart;
        obbTrans.getBoundingAABB(aabbStart);
        aabbStart += MyCollisionInfo.cposTrans;
        MtAABB aabbEnd = aabbStart + MyCollisionInfo.cspeedTrans;
        TraverseAABB = MtAABB::getMergeAABB(aabbStart, aabbEnd);
    }
    return 0;
}

u32 sCollision::enumAABBResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& sbc, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(CollisionInfo);
    MyCollisionInfo.pcposUse = &MyCollisionInfo.cpos;
    MyCollisionInfo.pcspeedUse = &MyCollisionInfo.cspeed;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    if (pTraverseGeometry != nullptr) {
        MtAABB& TraverseAABB = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        const MtVector3& cpos = MyCollisionInfo.cpos;
        const MtVector3& cspeed = MyCollisionInfo.cspeed;
        const MtAABB& aabb = static_cast<MtGeomAABB*>(MyCollisionInfo.pGeomOrg)->mAABB;
        const MtAABB aabbBefore = aabb + cpos;
        const MtAABB aabbAfter = aabb + (cpos + cspeed);
        TraverseAABB = aabbBefore.getInflateAABB(aabbAfter);
    }
    return 0;
}

bool sCollision::enumNodeContactCast(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactCastCore));
}

bool sCollision::enumNodeContactCastCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    ScrCollisionInfoCastConvex& MyCollisionInfo = static_cast<ScrCollisionInfoCastConvex&>(*MyTraverseInfo.mpCollisionInfo);
    MtGeomConvex& convex0 = static_cast<MtGeomConvex&>(*MyCollisionInfo.pGeomUse);
    MtVector3& cpos = *MyCollisionInfo.pcposUse;
    MtVector3& cspeed = *MyCollisionInfo.pcspeedUse;
    MtContact contactTmp;
    MtGeomConvex* pCopy = getCloneGeometry(convex0, 5, cpos);
    f32 HitToi;
    if (cspeed.lengthSq() < 1.1920929e-07f) {
        if (!pCopy->getClosest(TargetConvex, &contactTmp)) {
            return false;
        }
        HitToi = 0.0f;
        if (!isSetHitNodeResult(MyCollisionInfo.deepestDistance, MyCollisionInfo.NearestToi, contactTmp.distance, HitToi)) {
            return false;
        }
    } else {
        if (!pCopy->isFind(TargetConvex, cspeed, &contactTmp)) {
            return false;
        }
        const f32 cspeedLen = cspeed.length();
        HitToi = cspeedLen > 0.0f ? contactTmp.toi * (1.0f / cspeedLen) : 0.0f;
        if (!isSetHitNodeResult(MyCollisionInfo.deepestDistance, MyCollisionInfo.NearestToi, contactTmp.distance, HitToi)) {
            return false;
        }
    }
    {
        contactTmp.bFind = true;
        MyCollisionInfo.contact.initialize(contactTmp);
        MyCollisionInfo.cposHited = *MyCollisionInfo.pcposUse;
        MyCollisionInfo.cspeedHited = *MyCollisionInfo.pcspeedUse;
        MyCollisionInfo.FlgObjHited = true;
        MyCollisionInfo.info.copy(info);
        const f32 SetDistance = contactTmp.distance == 0.0f ? 0.0f : contactTmp.distance + EPSILON;
        MyCollisionInfo.NearestToi = HitToi;
        MyCollisionInfo.deepestDistance = SetDistance;
        MyCollisionInfo.hitPos = contactTmp.pos;
        MyCollisionInfo.hitNormal = -contactTmp.normal;
        MyCollisionInfo.hitPlane = MtVector4(-contactTmp.normal, -(-contactTmp.normal).innerProduct(contactTmp.pos));
        MyCollisionInfo.contact.distance = SetDistance;
        return true;
    }
}

MtGeomConvex* sCollision::getCloneGeometry(const MtGeometry& SrcGeom, u32 CopyItemIndex, const MtVector3& Offset) {
    u32 t0 = sMain::getInstance()->getJobThreadIndex();
    if (t0 == 0xffffffff) {
        t0 = sMain::getInstance()->getDelayJobThreadIndex();
        if (t0 != 0xffffffff) {
            t0 += 6;
        } else {
            t0 = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            t0 = t0 != 0xffffffff ? t0 + 12 : 18;
        }
    }
    const u32 ThreadIndex = t0;
    switch (SrcGeom.mType) {
    case MtGeometry::TYPE_SPHERE:
        mCloneGeomSphere[CopyItemIndex][ThreadIndex].mSphere = static_cast<const MtGeomSphere&>(SrcGeom).mSphere;
        mCloneGeomSphere[CopyItemIndex][ThreadIndex].mSphere += Offset;
        return &mCloneGeomSphere[CopyItemIndex][ThreadIndex];
    case MtGeometry::TYPE_CAPSULE:
        mCloneGeomCapsule[CopyItemIndex][ThreadIndex].mCapsule = static_cast<const MtGeomCapsule&>(SrcGeom).mCapsule;
        mCloneGeomCapsule[CopyItemIndex][ThreadIndex].mCapsule += Offset;
        return &mCloneGeomCapsule[CopyItemIndex][ThreadIndex];
    case MtGeometry::TYPE_OBB:
        mCloneGeomOBB[CopyItemIndex][ThreadIndex].mOBB = static_cast<const MtGeomOBB&>(SrcGeom).mOBB;
        mCloneGeomOBB[CopyItemIndex][ThreadIndex].mOBB += Offset;
        return &mCloneGeomOBB[CopyItemIndex][ThreadIndex];
    case MtGeometry::TYPE_TRIANGLE:
        mCloneGeomTriangle[CopyItemIndex][ThreadIndex].mTriangle = static_cast<const MtGeomTriangle&>(SrcGeom).mTriangle;
        mCloneGeomTriangle[CopyItemIndex][ThreadIndex].mTriangle += Offset;
        return &mCloneGeomTriangle[CopyItemIndex][ThreadIndex];
    case MtGeometry::TYPE_LINE_SEGMENT:
        mCloneGeomLineSegment[CopyItemIndex][ThreadIndex].mLineSegment = static_cast<const MtGeomLineSegment&>(SrcGeom).mLineSegment;
        mCloneGeomLineSegment[CopyItemIndex][ThreadIndex].mLineSegment += Offset;
        return &mCloneGeomLineSegment[CopyItemIndex][ThreadIndex];
    case MtGeometry::TYPE_AABB:
        mCloneGeomAABB[CopyItemIndex][ThreadIndex].mAABB = static_cast<const MtGeomAABB&>(SrcGeom).mAABB;
        mCloneGeomAABB[CopyItemIndex][ThreadIndex].mAABB += Offset;
        return &mCloneGeomAABB[CopyItemIndex][ThreadIndex];
    default:
        break;
    }
    return nullptr;
}

inline void sCollision::Sbc::Parts::initialize(sCollision::Sbc* pSbc, u32 PartsIndex) {
    // unproven
    mpDBVTNode = nullptr;
    mDBVTType = sCollision::Sbc::DBVT_TYPE_NONE;
    mFlgActive = true;
    mpOwnerSbc = pSbc;
    mPartsIndex = PartsIndex;
}

inline void sCollision::ScrCollisionInfo::getBoundingAABBByTrans(MtAABB& aabb_out, const MtSphere& sphere) {
    const MtVector3 t0 = cposTrans + cspeedTrans;
    const MtVector3 t1 = cposTrans + sphere.getPosFast();
    const MtVector3 t2 = t1 - sphere.r - sCollision::EPSILON_LOOSELY;
    const MtVector3 t3 = t1 + sphere.r + sCollision::EPSILON_LOOSELY;
    const MtVector3 t4 = t0 + sphere.getPosFast();
    const MtVector3 t5 = t4 - sphere.r - sCollision::EPSILON_LOOSELY;
    const MtVector3 t6 = t4 + sphere.r + sCollision::EPSILON_LOOSELY;
    aabb_out.minpos = t2.minimize(t5);
    aabb_out.maxpos = t3.maximize(t6);
}

inline void sCollision::ScrCollisionInfo::getBoundingAABBByTrans(MtAABB& aabb_out, const MtCapsule& capsule) {
    const MtVector3 t0 = cposTrans + capsule.p0;
    const MtVector3 t1 = cposTrans + capsule.p1;
    const MtVector3 t2 = capsule.p0 + (cposTrans + cspeedTrans);
    const MtVector3 t3 = capsule.p1 + (cposTrans + cspeedTrans);
    MtVector3 t4 = t0.minimize(t1);
    MtVector3 t5 = t0.maximize(t1);
    t4 = t4.minimize(t2);
    t5 = t5.maximize(t2);
    aabb_out.minpos = t4.minimize(t3);
    aabb_out.maxpos = t5.maximize(t3);
    aabb_out.minpos -= capsule.r - sCollision::EPSILON;
    aabb_out.maxpos += capsule.r + sCollision::EPSILON;
}

template MtCollisionUtil::EpaFace* MtCollisionEpa<MtOBB, MtTriangle>::addFace(unsigned short, unsigned short, unsigned short);

template bool MtCollisionEpa<MtOBB, MtTriangle>::getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<MtOBB, MtTriangle>&, MtCollisionUtil::MtSimplexSolver&, MtContact&, MtContact&);

template bool MtCollisionEpa<MtOBB, MtTriangle>::isInsideOriginInTetrahedron(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&);

template bool MtCollisionEpa<MtOBB, MtTriangle>::makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<MtOBB, MtTriangle>&, MtCollisionUtil::MtSimplexSolver&);

template const MtVector3& MtCollisionEpa<MtOBB, MtTriangle>::addVertex(MtCollisionUtil::MtMinkowskiDiffBase<MtOBB, MtTriangle>&, const MtVector3&);

template void MtCollisionEpa<MtOBB, MtTriangle>::searchExpandEdge(MtCollisionUtil::EpaFace&, unsigned int, const MtVector3&, unsigned int);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtOBB, MtTriangle> >(MtCollisionUtil::MtMinkowskiDiffBase<MtOBB, MtTriangle>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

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

template bool MtCollisionGjk::closest(const MtOBB&, const MtTriangle&, MtContact*, MtContact*);

