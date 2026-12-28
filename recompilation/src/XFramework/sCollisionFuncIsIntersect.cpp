// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionPrimitive3D.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtColor.h"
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
#include "rCollision.h"
#include "rCollisionHeightField.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool sCollision::isIntersect(const MtSphere& sphere, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    alignas(sCollision::TraverseInfo) unsigned char t1[sizeof(sCollision::TraverseInfo)];
    sCollision::TraverseInfo& MyTraverseInfo = *reinterpret_cast<sCollision::TraverseInfo*>(t1);
    MyTraverseInfo.mTraverseConvexAABB.mType = MtGeometry::TYPE_AABB;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&MyTraverseInfo.mTraverseConvexAABB) + 12) = MtGeomConvex::DISTANCE_DEFAULT_MARGIN;
    // workaround
    new (&MyTraverseInfo.mTraverseConvexAABB) MtGeomAABB(MyTraverseInfo.mTraverseConvexAABB);
    MyTraverseInfo.mFlgExtendTraverseGeometry = false;
    __builtin_memset(&MyTraverseInfo.mCallbackStack[0], 0, sizeof(MyTraverseInfo.mCallbackStack) + sizeof(MyTraverseInfo.mRegistCallbackNum) + sizeof(MyTraverseInfo.mCallbackUseIndex));
    MyTraverseInfo.mpCollisionInfo = nullptr;
    MyTraverseInfo.mpSbc = nullptr;
    MyTraverseInfo.mpDSbc = nullptr;
    MyTraverseInfo.mpSbcInfo = nullptr;
    MyTraverseInfo.mpOwnerObj = this;
    MyTraverseInfo.mpCollisionParam = &param;
    MyTraverseInfo.mFlgBaseNormal = false;
    MyTraverseInfo.mCallbackStack[0].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::testSphereFunc);
    MyTraverseInfo.mCallbackStack[0].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::testSphereMoveFunc);
    MyTraverseInfo.mCallbackStack[0].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::testSphereResetFunc);
    MyTraverseInfo.mCallbackStack[0].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactIntersect);
    const bool ret = isIntersectCore(sphere, MyTraverseInfo);
    return ret;
}

u32 sCollision::testSphereFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(CollisionInfo);
    const MtSphere& sphere = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomUse)->mSphere;
    MtTriangle tri;
    info.getTriangle(tri.p0, tri.p1, tri.p2);
    if (info.isHitDynamicSbc() && tri.isDegeneracy()) {
        return 0;
    }
    if (!MtCollision::intersect(tri, sphere)) {
        return 0;
    }
    MyCollisionInfo.FlgFind = true;
    MyCollisionInfo.info = info;
    return 1;
}

u32 sCollision::testSphereMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(CollisionInfo);
    const MtSphere& sphereOrg = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomOrg)->mSphere;
    MtSphere& sphereTrans = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomTrans)->mSphere;
    const MtMatrix& matI = *info.pMoveMatrixInverse;
    const MtVector3& spos = sphereOrg.getPosFast();
    sphereTrans.pos = MtCollisionUtil::calcVec3MtxTransformPos(spos, matI);
    // workaround
    __builtin_memcpy(&sphereTrans.r, &sphereOrg.r, sizeof(f32));
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomTrans;
    if (pTraverseGeometry != nullptr) {
        MtAABB& TraverseAABB = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        sphereTrans.getBoundingAABB(TraverseAABB);
    }
    return 0;
}

u32 sCollision::testSphereResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(CollisionInfo);
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    if (pTraverseGeometry != nullptr) {
        MtAABB& TraverseAABB = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        MtSphere& sphereOrg = static_cast<MtGeomSphere*>(MyCollisionInfo.pGeomOrg)->mSphere;
        sphereOrg.getBoundingAABB(TraverseAABB);
    }
    return 0;
}

bool sCollision::enumNodeContactIntersect(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactIntersectCore));
}

bool sCollision::isIntersectCore(const MtSphere& sphere, sCollision::TraverseInfo& MyTraverseInfo) {
    MtGeomSphere GeomSphere(sphere);
    MtGeomSphere GeomSphereTrans(sphere);
    ScrCollisionInfo MyCollisionInfo(MtVector3::Zero, MtVector3::Zero, &GeomSphere, &GeomSphereTrans);
    drawDbgIntersectionInfo(sphere, MtColor::Orange, 0, true);
    MtGeomAABB GeomAABBTraverse;
    sphere.getBoundingAABB(GeomAABBTraverse.mAABB);
    MyTraverseInfo.mpCollisionInfo = &MyCollisionInfo;
    MyCollisionInfo.pCollisionParam = MyTraverseInfo.mpCollisionParam;
    enumContactPolygonHitEnd(&GeomAABBTraverse, MyTraverseInfo);
    if (MyCollisionInfo.FlgFind) {
        MyTraverseInfo.mpCollisionParam->startCallback(MyCollisionInfo, MyCollisionInfo.info);
        return true;
    }
    return false;
}

bool sCollision::isIntersect(const MtLineSegment& ls, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    alignas(sCollision::TraverseInfo) unsigned char t1[sizeof(sCollision::TraverseInfo)];
    sCollision::TraverseInfo& MyTraverseInfo = *reinterpret_cast<sCollision::TraverseInfo*>(t1);
    MyTraverseInfo.mTraverseConvexAABB.mType = MtGeometry::TYPE_AABB;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&MyTraverseInfo.mTraverseConvexAABB) + 12) = MtGeomConvex::DISTANCE_DEFAULT_MARGIN;
    // workaround
    new (&MyTraverseInfo.mTraverseConvexAABB) MtGeomAABB(MyTraverseInfo.mTraverseConvexAABB);
    MyTraverseInfo.mFlgExtendTraverseGeometry = false;
    __builtin_memset(&MyTraverseInfo.mCallbackStack[0], 0, sizeof(MyTraverseInfo.mCallbackStack) + sizeof(MyTraverseInfo.mRegistCallbackNum) + sizeof(MyTraverseInfo.mCallbackUseIndex));
    MyTraverseInfo.mpCollisionInfo = nullptr;
    MyTraverseInfo.mpSbc = nullptr;
    MyTraverseInfo.mpDSbc = nullptr;
    MyTraverseInfo.mpSbcInfo = nullptr;
    MyTraverseInfo.mpOwnerObj = this;
    MyTraverseInfo.mpCollisionParam = &param;
    MyTraverseInfo.mFlgBaseNormal = false;
    MyTraverseInfo.mCallbackStack[0].mpFuncPairPolygonN = static_cast<CONTACT_CALLBACK_HIT_PAIR_POLYGON>(&sCollision::testLineFuncForPairPolygon);
    MyTraverseInfo.mCallbackStack[0].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::testLineSegmentFunc);
    MyTraverseInfo.mCallbackStack[0].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::testLineSegmentMoveFunc);
    MyTraverseInfo.mCallbackStack[0].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::testLineSegmentResetFunc);
    MyTraverseInfo.mCallbackStack[0].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactIntersect);
    MyTraverseInfo.mCallbackStack[0].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::testLineFuncHeightField);
    const bool ret = isIntersectCore(ls, MyTraverseInfo);
    return ret;
}

u32 sCollision::testLineFuncForPairPolygon(sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    Sbc* pSbc = getInstance()->getSbc(info.SbcHandle);
    getInstance()->getSbc(info.SbcHandle);
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(CollisionInfo);
    const MtLineSegment& ls = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomUse)->mLineSegment;
    const MtVector3 dir = ls.p1 - ls.p0;
    const MtVector3 dirN = dir * (1.0f / dir.length());
    MtVector3 hpos;
    f32 t;
    MtTriangle HitTriangle;
    MtVector4 AllHitToi4(3.4028235e38f, 3.4028235e38f, 3.4028235e38f, 3.4028235e38f);
    const bool FlgHit = castLineSegmentForPairPolygon(ls, dir, dirN, true, 3.4028235e38f, AllHitToi4, info, hpos, HitTriangle, t);
    if (!FlgHit) {
        return 0;
    }
    MyCollisionInfo.FlgFind = true;
    MyCollisionInfo.info.copy(info);
    return 1;
}

u32 sCollision::testLineSegmentFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    MtTriangle tri;
    info.getTriangle(tri);
    if (info.isHitDynamicSbc() && tri.isDegeneracy()) {
        return 0;
    }
    const MtVector3& triNormal = info.getNormal();
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(CollisionInfo);
    const MtLineSegment& ls_trans = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomUse)->mLineSegment;
    const MtVector3 dir = ls_trans.p1 - ls_trans.p0;
    const MtVector3 dirN = dir.normalize();
    if (dirN.innerProduct(triNormal) > 0.0f) {
        return 0;
    }
    f32 t;
    MtContact contact;
    if (findLoosely(ls_trans, tri, triNormal, t, contact) == 0) {
        return 0;
    }
    MyCollisionInfo.FlgFind = true;
    MyCollisionInfo.info.copy(info);
    return 1;
}

u32 sCollision::testLineSegmentMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(CollisionInfo);
    const MtLineSegment& ls_org = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomOrg)->mLineSegment;
    MtLineSegment& ls_trans = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomTrans)->mLineSegment;
    const MtMatrix& matI = *info.pMoveMatrixInverse;
    // workaround
    const MtVector3 t0 = MtCollisionUtil::calcVec3MtxTransformPos(ls_org.p0, matI);
    __builtin_memcpy(&ls_trans.p0, &t0, sizeof(MtVector3));
    const MtVector3 t1 = MtCollisionUtil::calcVec3MtxTransformPos(ls_org.p1, matI);
    __builtin_memcpy(&ls_trans.p1, &t1, sizeof(MtVector3));
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomTrans;
    if (pTraverseGeometry != nullptr) {
        if (pTraverseGeometry->mType == MtGeometry::TYPE_LINESEGMENT) {
            MtLineSegment& ls = static_cast<MtGeomLineSegment*>(pTraverseGeometry)->mLineSegment;
            ls = ls_trans;
        } else {
            MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
            ls_trans.getBoundingAABB(aabb);
            aabb.minpos -= MtVector3::One;
            aabb.maxpos += MtVector3::One;
        }
    }
    return 0;
}

u32 sCollision::testLineSegmentResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(CollisionInfo);
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    if (pTraverseGeometry != nullptr) {
        switch (pTraverseGeometry->getType()) {
        case MtGeometry::TYPE_LINE_SEGMENT: {
            MtLineSegment& TraverseLS = static_cast<MtGeomLineSegment*>(pTraverseGeometry)->mLineSegment;
            MtLineSegment& HitCheckLS = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomTrans)->mLineSegment;
            TraverseLS = HitCheckLS;
            break;
        }
        case MtGeometry::TYPE_AABB: {
            MtAABB& TraverseAABB = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
            MtLineSegment& HitCheckLS = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomTrans)->mLineSegment;
            HitCheckLS.getBoundingAABB(TraverseAABB);
            TraverseAABB.minpos -= MtVector3::One;
            TraverseAABB.maxpos += MtVector3::One;
            break;
        }
        default:
            break;
        }
    }
    return 0;
}

u32 sCollision::testLineFuncHeightField(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    sCollision::SbcInfo& info = pCallback->getSbcInfo();
    rCollisionHeightField* pRSbcHF = sCollision::getInstance()->getSbcHeightFieldByHandle(info.HitHeightFieldHandle)->getHeightFieldResource();
    const u32 NowCellGroupIndex = pRSbcHF->getGridInCellGroupIndex(info.HitHeightFieldU, info.HitHeightFieldV);
    const rCollisionHeightField::cCellGroup& NowCellGroup = pRSbcHF->getCellGroup(NowCellGroupIndex);
    sCollision::ScrCollisionInfo& MyCollisionInfo = static_cast<sCollision::ScrCollisionInfo&>(CollisionInfo);
    const MtLineSegment& ls = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomUse)->mLineSegment;
    const MtVector3 dir = ls.p1 - ls.p0;
    MtTriangle triA;
    MtTriangle triB;
    MtVector3 RectLT;
    MtVector3 RectLB;
    MtVector3 RectRT;
    MtVector3 RectRB;
    pRSbcHF->getCellGroupTriangleAndRect(triA, triB, RectLT, RectLB, RectRT, RectRB, NowCellGroupIndex);
    const MtVector3& CellNormal = NowCellGroup.getPolygonNormal(0);
    f32 HitToi = 3.4028235e38f;
    MtContact contact;
    MtRect3D_XZ rect3D_XZ;
    if (NowCellGroup.mFlgFlatAndPlaneXZ) {
        rect3D_XZ.initialize(RectLT.x, RectLT.z, RectRB.x, RectRB.z, RectLT.y);
        if (!MtCollision::findCore(ls, rect3D_XZ, HitToi, contact, true)) {
            return 0;
        }
    } else if (NowCellGroup.mFlgFlat) {
        MtCollisionUtil::MtRect3DC rect3DC;
        rect3DC.initialize(RectLT, RectLB, RectRT, RectRB, CellNormal);
        if (!MtCollision::findCore(ls, rect3DC, HitToi, contact, true)) {
            return 0;
        }
    } else {
        return 0;
    }
    MyCollisionInfo.FlgFind = true;
    MyCollisionInfo.info.copy(info);
    return 1;
}

bool sCollision::isIntersectCore(const MtLineSegment& ls, sCollision::TraverseInfo& MyTraverseInfo) {
    MtGeomLineSegment GeomLSOrg(ls);
    MtGeomLineSegment GeomLSTrans(ls);
    ScrCollisionInfo MyCollisionInfo(MtVector3::Zero, MtVector3::Zero, &GeomLSOrg, &GeomLSTrans);
    MtGeomLineSegment GeomLS;
    MtGeomAABB GeomAABB;
    const MtVector3 dir = ls.p1 - ls.p0;
    const f32 dirLenSq = dir.lengthSq();
    const bool FlgUseAABB = dirLenSq < mTraverseThresholdRayLengthSq;
    if (FlgUseAABB) {
        ls.getBoundingAABB(GeomAABB.mAABB);
        drawDbgIntersectionInfo(GeomAABB.mAABB, MtColor::Pink, 0, true);
        GeomAABB.mAABB.minpos -= MtVector3::One;
        GeomAABB.mAABB.maxpos += MtVector3::One;
    } else {
        GeomLS.mLineSegment = ls;
    }
    drawDbgIntersectionInfo(ls, MtColor::Green, 0, true);
    MtGeomConvex& GeomTrav = FlgUseAABB ? static_cast<MtGeomConvex&>(GeomAABB) : static_cast<MtGeomConvex&>(GeomLS);
    MyTraverseInfo.mpCollisionInfo = &MyCollisionInfo;
    MyCollisionInfo.pCollisionParam = MyTraverseInfo.mpCollisionParam;
    bool hitFlag = enumContactPolygonHitEnd(&GeomTrav, MyTraverseInfo) != 0;
    if (hitFlag) {
        MyTraverseInfo.mpCollisionParam->startCallback(MyCollisionInfo, MyCollisionInfo.info);
        return true;
    }
    return false;
}

bool sCollision::isIntersect(const MtCapsule& capsule, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    alignas(sCollision::TraverseInfo) unsigned char t1[sizeof(sCollision::TraverseInfo)];
    sCollision::TraverseInfo& MyTraverseInfo = *reinterpret_cast<sCollision::TraverseInfo*>(t1);
    MyTraverseInfo.mTraverseConvexAABB.mType = MtGeometry::TYPE_AABB;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&MyTraverseInfo.mTraverseConvexAABB) + 12) = MtGeomConvex::DISTANCE_DEFAULT_MARGIN;
    // workaround
    new (&MyTraverseInfo.mTraverseConvexAABB) MtGeomAABB(MyTraverseInfo.mTraverseConvexAABB);
    MyTraverseInfo.mFlgExtendTraverseGeometry = false;
    __builtin_memset(&MyTraverseInfo.mCallbackStack[0], 0, sizeof(MyTraverseInfo.mCallbackStack) + sizeof(MyTraverseInfo.mRegistCallbackNum) + sizeof(MyTraverseInfo.mCallbackUseIndex));
    MyTraverseInfo.mpCollisionInfo = nullptr;
    MyTraverseInfo.mpSbc = nullptr;
    MyTraverseInfo.mpDSbc = nullptr;
    MyTraverseInfo.mpSbcInfo = nullptr;
    MyTraverseInfo.mpOwnerObj = this;
    MyTraverseInfo.mpCollisionParam = &param;
    MyTraverseInfo.mFlgBaseNormal = false;
    MyTraverseInfo.mCallbackStack[0].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::testCapsuleFunc);
    MyTraverseInfo.mCallbackStack[0].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::testCapsuleMoveFunc);
    MyTraverseInfo.mCallbackStack[0].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::testCapsuleResetFunc);
    MyTraverseInfo.mCallbackStack[0].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactIntersect);
    const bool ret = isIntersectCore(capsule, MyTraverseInfo);
    return ret;
}

u32 sCollision::testCapsuleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    MtTriangle tri;
    sCollision::ScrCollisionInfo& MyCollisionInfo = static_cast<sCollision::ScrCollisionInfo&>(CollisionInfo);
    info.getTriangle(tri.p0, tri.p1, tri.p2);
    if (info.isHitDynamicSbc() && tri.isDegeneracy()) {
        return 0;
    }
    MtCapsule& capsule = *reinterpret_cast<MtCapsule*>(reinterpret_cast<char*>(MyCollisionInfo.pGeomUse) + 16);
    if (!MtCollision::intersect(tri, capsule)) {
        return 0;
    }
    MyCollisionInfo.FlgFind = true;
    MyCollisionInfo.info.sCollision::SbcInfoBase::copy(info);
    MyCollisionInfo.info.pPartsInfo = info.pPartsInfo;
    MyCollisionInfo.info.pTriangle = info.pTriangle;
    MyCollisionInfo.info.pVertex = info.pVertex;
    MyCollisionInfo.info.pMaterialInfo = info.pMaterialInfo;
    MyCollisionInfo.info.HitNodeGeomID = info.HitNodeGeomID;
    MyCollisionInfo.info.FlgMove = info.FlgMove;
    MyCollisionInfo.info.FlgResetSet = info.FlgResetSet;
    MyCollisionInfo.info.pMoveMatrix = info.pMoveMatrix;
    MyCollisionInfo.info.pMoveMatrixInverse = info.pMoveMatrixInverse;
    MyCollisionInfo.info.pMoveMatrixO = info.pMoveMatrixO;
    MyCollisionInfo.info.pMoveMatrixOInverse = info.pMoveMatrixOInverse;
    return 1;
}

u32 sCollision::testCapsuleMoveFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    sCollision::ScrCollisionInfo& MyCollisionInfo = static_cast<sCollision::ScrCollisionInfo&>(CollisionInfo);
    const MtMatrix matI = *info.pMoveMatrixInverse;
    const MtCapsule& capsuleOrg = static_cast<const MtGeomCapsule*>(MyCollisionInfo.pGeomOrg)->mCapsule;
    MtCapsule& capsuleTrans = static_cast<MtGeomCapsule*>(MyCollisionInfo.pGeomTrans)->mCapsule;
    capsuleTrans.p0 = capsuleOrg.p0.transformNormal(matI) + MtVector3(matI.m[3]);
    capsuleTrans.p1 = capsuleOrg.p1.transformNormal(matI) + MtVector3(matI.m[3]);
    capsuleTrans.r = capsuleOrg.r;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomTrans;
    if (pGeom != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pGeom)->mAABB;
        capsuleTrans.getBoundingAABB(aabb);
    }
    return 0;
}

u32 sCollision::testCapsuleResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(CollisionInfo);
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    if (pTraverseGeometry != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
        MtCapsule& capsuleOrg = static_cast<MtGeomCapsule*>(MyCollisionInfo.pGeomOrg)->mCapsule;
        capsuleOrg.getBoundingAABB(aabb);
    }
    return 0;
}

bool sCollision::isIntersectCore(const MtCapsule& capsule, sCollision::TraverseInfo& MyTraverseInfo) {
    MtGeomCapsule GeomCapsule(capsule.p0, capsule.p1, capsule.r);
    MtGeomCapsule GeomCapsuleTrans;
    ScrCollisionInfo MyCollisionInfo(MtVector3::Zero, MtVector3::Zero, &GeomCapsule, &GeomCapsuleTrans);
    MtGeomAABB GeomAABB;
    MtAABB& aabb = GeomAABB.mAABB;
    GeomCapsule.mCapsule.getBoundingAABB(aabb);
    drawDbgIntersectionInfo(capsule, MtColor::Orange, 0, true);
    drawDbgIntersectionInfo(aabb, MtColor::Pink, 0, true);
    MyTraverseInfo.mpCollisionInfo = &MyCollisionInfo;
    MyCollisionInfo.pCollisionParam = MyTraverseInfo.mpCollisionParam;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    u32 hitFlag = enumContactPolygonHitEnd(&GeomAABB, MyTraverseInfo);
    if (hitFlag != 0) {
        MyTraverseInfo.mpCollisionParam->startCallback(MyCollisionInfo, MyCollisionInfo.info);
        return true;
    }
    return false;
}

__attribute__((weak)) u32 sCollision::findLoosely(const MtLineSegment& ls, const MtTriangle& tri, const MtVector3& triNormal, f32& t, MtContact& contact) {
    MtPlane plane(tri.p0, tri.p1, tri.p2);
    bool ret = MtCollision::find(ls, plane, &t, &contact, nullptr);
    if (!ret) {
        return 0;
    }
    return MtCollision::intersectFast(tri.p0, tri.p1, tri.p2, triNormal, contact.pos, 0.01f);
}

bool sCollision::enumNodeContactIntersectCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    ScrCollisionInfoBase* t0 = MyTraverseInfo.mpCollisionInfo;
    ScrCollisionInfo& MyCollisionInfo = static_cast<ScrCollisionInfo&>(*t0);
    if (MyCollisionInfo.pGeomUse->MtGeometry::isIntersect(TargetConvex)) {
        t0->FlgFind = true;
        t0->FlgObjHited = true;
        t0->info.sCollision::SbcInfoBase::copy(info);
        t0->info.pPartsInfo = info.pPartsInfo;
        t0->info.pTriangle = info.pTriangle;
        t0->info.pVertex = info.pVertex;
        t0->info.pMaterialInfo = info.pMaterialInfo;
        t0->info.HitNodeGeomID = info.HitNodeGeomID;
        t0->info.FlgMove = info.FlgMove;
        t0->info.FlgResetSet = info.FlgResetSet;
        t0->info.pMoveMatrix = info.pMoveMatrix;
        t0->info.pMoveMatrixInverse = info.pMoveMatrixInverse;
        t0->info.pMoveMatrixO = info.pMoveMatrixO;
        t0->info.pMoveMatrixOInverse = info.pMoveMatrixOInverse;
        return true;
    } else {
        return false;
    }
}

inline void sCollision::ActiveNodeInfo::startCallback(sCollision::CALLBACK_MODE mode, sCollision::Node* pNode, MtContact* pContact, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
    if (mpCallbackOwner == nullptr || mpCallbackFunc == nullptr) {
        return;
    }
    (mpCallbackOwner->*mpCallbackFunc)(mode, mpActiveNode, pNode, pContact, mCallbackParam, pTriInfo, HitGeomThisID, HitGeomID, Hited);
}

inline void sCollision::Sbc::Parts::initialize(sCollision::Sbc* pSbc, u32 PartsIndex) {
    // unproven
    mpDBVTNode = nullptr;
    mDBVTType = sCollision::Sbc::DBVT_TYPE_NONE;
    mFlgActive = true;
    mpOwnerSbc = pSbc;
    mPartsIndex = PartsIndex;
}

inline sCollision::ScrCollisionInfo::ScrCollisionInfo() {
    // unproven
}

inline sCollision::ScrCollisionInfoBase::ScrCollisionInfoBase(const MtVector3& _cpos, const MtVector3& _cspeed) {
    cpos = cposTrans = _cpos;
    cspeed = cspeedTrans = _cspeed;
    FlgFind = false;
    FlgObjHited = false;
}

