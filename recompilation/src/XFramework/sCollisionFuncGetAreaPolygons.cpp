// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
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
#include "rCollision.h"
#include "rCollisionHeightField.h"
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 sCollision::getAreaPolygons(MtGeometry& CheckArea, sCollision::GetTriangleInfo* ResultArray, u32 ArrayNum, const sCollision::Param& param) {
    sCollision::ScrCollisionInfoGetAreaPoly info(MtVector3::Zero, MtVector3::Zero, nullptr, nullptr, ArrayNum, false, MtVector3::Zero, 0.0f);
    info.TriArrayInfo = ResultArray;
    u32 ret = 0;
    switch (CheckArea.mType) {
        case MtGeometry::TYPE_LINE_SEGMENT:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_LINE_SEGMENT>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFunc));
            break;
        case MtGeometry::TYPE_SPHERE:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_SPHERE>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFunc));
            break;
        case MtGeometry::TYPE_CAPSULE:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_CAPSULE>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFunc));
            break;
        case MtGeometry::TYPE_AABB:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_AABB>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFunc));
            break;
        case MtGeometry::TYPE_OBB:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_OBB>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFunc));
            break;
        default:
            break;
    }
    return ret;
}

u32 sCollision::getAreaPolygonsConvexFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoGetAreaPoly& MyCollisionInfo = static_cast<ScrCollisionInfoGetAreaPoly&>(CollisionInfo);
    if (MyCollisionInfo.NextSetId >= MyCollisionInfo.ArraySize) {
        return 0;
    }
    MtGeometry* pConvex = MyCollisionInfo.pGeomUse;
    u32 SetId = MyCollisionInfo.NextSetId;
    if (info.pHitScrGeometry != nullptr) {
        const MtAABB& NodeAABB = *info.pHitScrGeometry->getGeometryBoundingAABBConst(info.HitNodeGeomID);
        if (!pConvex->isIntersect(NodeAABB)) {
            return 0;
        }
        MtGeomConvex* pNowConvex = info.pHitScrGeometry->getGeometry(info.HitNodeGeomID);
        if (!pConvex->isIntersect(*pNowConvex)) {
            return 0;
        }
        MyCollisionInfo.info = info;
        MyCollisionInfo.TriArrayInfo[SetId].id = 0xffffffff;
    } else if (info.isHitHeightField()) {
        MtTriangle tri;
        info.getTriangle(tri.p0, tri.p1, tri.p2);
        const MtVector3& triNormal = info.getNormal();
        if (!pConvex->isIntersect(tri)) {
            return 0;
        }
        if (MyCollisionInfo.FlgCullingEnable) {
            f32 dotDir = MyCollisionInfo.CullingNormal.innerProduct(triNormal);
            if (dotDir >= MyCollisionInfo.CullingArea) {
                return 0;
            }
        }
        MyCollisionInfo.TriArrayInfo[SetId].id = 0xffffffff;
        MyCollisionInfo.TriArrayInfo[SetId].tri = tri;
    } else if (info.isHitDynamicSbc()) {
        MtTriangle triW;
        info.getDynamicSbcTriangle(triW);
        const MtVector3 triNormalL = info.getDynamicSbcNormal();
        if (triW.isDegeneracy()) {
            return 0;
        }
        MtTriangle tri;
        info.getTriangle(tri.p0, tri.p1, tri.p2);
        if (pConvex->isIntersect(tri)) {
            return 0;
        }
        info.getTriangleW(triW.p0, triW.p1, triW.p2);
        if (MyCollisionInfo.FlgCullingEnable) {
            MtVector3 triNormal = triNormalL.transformNormal(*info.pMoveMatrix);
            f32 dotDir = MyCollisionInfo.CullingNormal.innerProduct(triNormal);
            if (dotDir >= MyCollisionInfo.CullingArea) {
                return 0;
            }
        }
        MyCollisionInfo.TriArrayInfo[SetId].tri = triW;
    } else if (info.isHitSbc()) {
        MtTriangle triW;
        const MtVector3& triNormalL = info.getNormal();
        MtTriangle tri;
        info.getTriangle(tri.p0, tri.p1, tri.p2);
        if (!pConvex->isIntersect(tri)) {
            return 0;
        }
        info.getTriangleW(triW.p0, triW.p1, triW.p2);
        if (MyCollisionInfo.FlgCullingEnable) {
            MtVector3 triNormal = triNormalL.transformNormal(*info.pMoveMatrix);
            f32 dotDir = MyCollisionInfo.CullingNormal.innerProduct(triNormal);
            if (dotDir >= MyCollisionInfo.CullingArea) {
                return 0;
            }
        }
        MyCollisionInfo.TriArrayInfo[SetId].id = info.pPartsInfo->TriangleIndex + info.RTriNo;
        MyCollisionInfo.TriArrayInfo[SetId].tri = triW;
    } else {
        return 0;
    }
    MyCollisionInfo.TriArrayInfo[SetId].sbc_info = info;
    MyCollisionInfo.NextSetId++;
    return 1;
}

u32 sCollision::getAreaPolygonsConvexFuncLight(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoGetAreaPoly& MyCollisionInfo = static_cast<ScrCollisionInfoGetAreaPoly&>(CollisionInfo);
    if (MyCollisionInfo.NextSetId >= MyCollisionInfo.ArraySize) {
        return 0;
    }
    MtTriangle triW;
    MtGeometry* pConvexTrans = MyCollisionInfo.pGeomUse;
    if (info.pHitScrGeometry != nullptr) {
        return 0;
    }
    MtTriangle tri;
    info.getTriangle(tri);
    if (info.isHitDynamicSbc() && tri.isDegeneracy()) {
        return 0;
    }
    if (!pConvexTrans->isIntersect(tri)) {
        return 0;
    }
    info.getTriangleW(triW.p0, triW.p1, triW.p2);
    if (MyCollisionInfo.FlgCullingEnable) {
        MtVector3 triNormal = info.getNormalW();
        f32 dotDir = MyCollisionInfo.CullingNormal.innerProduct(triNormal);
        if (dotDir >= MyCollisionInfo.CullingArea) {
            return 0;
        }
    }
    u32 SetId = MyCollisionInfo.NextSetId++;
    MyCollisionInfo.TriArray[SetId] = triW;
    return 1;
}

u32 sCollision::getAreaPolygons(MtGeometry& CheckArea, MtTriangle* ResultArray, u32 ArrayNum, const sCollision::ParamGetPolygons& param) {
    sCollision::ScrCollisionInfoGetAreaPoly info(MtVector3::Zero, MtVector3::Zero, nullptr, nullptr, ArrayNum, param.FlgCullingEnable, param.CullingNormal, param.CullingArea);
    info.TriArray = ResultArray;
    u32 ret = 0;
    switch (CheckArea.mType) {
        case MtGeometry::TYPE_LINE_SEGMENT:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_LINE_SEGMENT>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFuncLight));
            break;
        case MtGeometry::TYPE_SPHERE:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_SPHERE>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFuncLight));
            break;
        case MtGeometry::TYPE_CAPSULE:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_CAPSULE>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFuncLight));
            break;
        case MtGeometry::TYPE_AABB:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_AABB>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFuncLight));
            break;
        case MtGeometry::TYPE_OBB:
            ret = getAreaPolygonsCore<MtGeometry::TYPE_OBB>(CheckArea, info, param, reinterpret_cast<sCollision::CONTACT_CALLBACK>(&sCollision::getAreaPolygonsConvexFuncLight));
            break;
        default:
            break;
    }
    return ret;
}

__attribute__((weak)) u32 sCollision::getAreaPolygonsConvexMoveFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::getAreaPolygonsConvexMoveFunc")
    return {};
}

u32 sCollision::getAreaPolygonsConvexResetFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    MtAABB& aabb = static_cast<MtGeomAABB&>(DefaultTraverseGeometry).mAABB;
    sCollision::ScrCollisionInfoGetAreaPoly& MyCollisionInfo = static_cast<sCollision::ScrCollisionInfoGetAreaPoly&>(CollisionInfo);
    MyCollisionInfo.pGeomOrg->getBoundingAABB(aabb);
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    return 0;
}

bool sCollision::enumNodeContactGetPoly(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactGetPolyCore));
}

bool sCollision::enumNodeContactGetPolyCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    info.HitNodeGeomID = GeometryIndex;
    return MyTraverseInfo.isUseCallback() && MyTraverseInfo.runCallbackFunc(info) != 0;
}

void sCollision::SbcInfo::getTriangleW(MtVector3& p0, MtVector3& p1, MtVector3& p2) const {
    const SBC_HANDLE_HF t0 = HitHeightFieldHandle;
    if (t0 != 0xFFFFFFFFu) {
        sCollision* t1 = sCollision::mpInstance;
        cSbcHeightField::cHeightField* t2 = t1->getSbcHeightFieldByHandle(t0);
        rCollisionHeightField* t4 = t2->getHeightFieldResource();
        const s32 t6 = HitHeightFieldU;
        const s32 t7 = HitHeightFieldV;
        u32 t8 = t4->getGridInCellGroupIndex(static_cast<u32>(t6), static_cast<u32>(t7));
        const u32 t10 = HitHeightFieldTriID;
        MtTriangle frame104(t4->getCellGroupTriangle(t8, t10));
        f32 t11 = frame104.p0.x;
        f32 t12 = frame104.p0.y;
        f32 t13 = frame104.p0.z;
        f32 t14 = frame104.p1.x;
        f32 t15 = frame104.p1.y;
        f32 t16 = frame104.p1.z;
        f32 t17 = frame104.p2.x;
        f32 t18 = frame104.p2.y;
        f32 t19 = frame104.p2.z;
        p0.x = t11;
        p0.y = t12;
        p0.z = t13;
        p0.pad_ = 0.0f;
        p1.x = t14;
        p1.y = t15;
        p1.z = t16;
        p1.pad_ = 0.0f;
        p2.x = t17;
        p2.y = t18;
        p2.z = t19;
        p2.pad_ = 0.0f;
    } else {
        rCollision::PartsInfo* t20 = pPartsInfo;
        if (t20 != nullptr) {
            getSbcTriangleW(p0, p1, p2);
        } else {
            if (isHitDynamicSbc()) {
                getDynamicSbcTriangle(p0, p1, p2);
            }
        }
    }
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

inline sCollision::ScrCollisionInfoGetAreaPoly::ScrCollisionInfoGetAreaPoly() {
    // unproven
}

template <unsigned int CONVEX_TYPE>
u32 sCollision::getAreaPolygonsCore(MtGeometry& CheckArea, sCollision::ScrCollisionInfoGetAreaPoly& MyCollisionInfo, const sCollision::Param& param, sCollision::CONTACT_CALLBACK pMainFunc) {
    const u32 ConvexType = CONVEX_TYPE;
    MtGeomLineSegment lsG[2];
    MtGeomSphere sphereG[2];
    MtGeomCapsule capsuleG[2];
    MtGeomAABB aabbG[2];
    MtGeomOBB obbG[2];
    switch (ConvexType) {
    case MtGeometry::TYPE_LINE_SEGMENT:
        MyCollisionInfo.setConvex(&lsG[0], &lsG[1]);
        lsG[0] = lsG[1] = MtGeomLineSegment(static_cast<MtGeomLineSegment&>(CheckArea).mLineSegment);
        break;
    case MtGeometry::TYPE_SPHERE:
        MyCollisionInfo.setConvex(&sphereG[0], &sphereG[1]);
        sphereG[0] = sphereG[1] = MtGeomSphere(static_cast<MtGeomSphere&>(CheckArea).mSphere);
        break;
    case MtGeometry::TYPE_CAPSULE:
        MyCollisionInfo.setConvex(&capsuleG[0], &capsuleG[1]);
        capsuleG[0] = capsuleG[1] = MtGeomCapsule(static_cast<MtGeomCapsule&>(CheckArea).mCapsule);
        break;
    case MtGeometry::TYPE_AABB:
        MyCollisionInfo.setConvex(&aabbG[0], &aabbG[1]);
        aabbG[0] = aabbG[1] = MtGeomAABB(static_cast<MtGeomAABB&>(CheckArea).mAABB);
        break;
    case MtGeometry::TYPE_OBB:
        MyCollisionInfo.setConvex(&obbG[0], &obbG[1]);
        obbG[0] = obbG[1] = MtGeomOBB(static_cast<MtGeomOBB&>(CheckArea).mOBB);
        break;
    }
    setUseMvFuncForDebugDraw(false);
    TraverseInfo MyTraverseInfo;
    MyTraverseInfo.initialize(this, param, false);
    MyTraverseInfo.registCallbackHit(pMainFunc);
    MyTraverseInfo.registerCallbackMove(&sCollision::getAreaPolygonsConvexMoveFunc);
    MyTraverseInfo.registCallbackReset(&sCollision::getAreaPolygonsConvexResetFunc);
    MyTraverseInfo.registCallbackHitBasicScr(&sCollision::enumNodeContactGetPoly);
    MyTraverseInfo.registCollisionInfo(MyCollisionInfo);
    drawDbgIntersectionInfo(CheckArea, MtColor::Gray, DEBUG_DISP_GET_AREA_POLYGON, true);
    MtAABB aabbBase;
    CheckArea.getBoundingAABB(aabbBase);
    aabbBase.minpos -= MtVector3::One;
    aabbBase.maxpos += MtVector3::One;
    drawDbgIntersectionInfo(aabbBase, MtColor::Pink, DEBUG_DISP_GET_AREA_POLYGON, true);
    enumContactPolygon(aabbBase, MyTraverseInfo);
    return MyCollisionInfo.NextSetId;
}

template unsigned int sCollision::getAreaPolygonsCore<2>(MtGeometry&, sCollision::ScrCollisionInfoGetAreaPoly&, const sCollision::Param&, unsigned int(MtObject::*)(const sCollision::SbcInfo&, uintptr));

template unsigned int sCollision::getAreaPolygonsCore<5>(MtGeometry&, sCollision::ScrCollisionInfoGetAreaPoly&, const sCollision::Param&, unsigned int(MtObject::*)(const sCollision::SbcInfo&, uintptr));

template unsigned int sCollision::getAreaPolygonsCore<6>(MtGeometry&, sCollision::ScrCollisionInfoGetAreaPoly&, const sCollision::Param&, unsigned int(MtObject::*)(const sCollision::SbcInfo&, uintptr));

template unsigned int sCollision::getAreaPolygonsCore<7>(MtGeometry&, sCollision::ScrCollisionInfoGetAreaPoly&, const sCollision::Param&, unsigned int(MtObject::*)(const sCollision::SbcInfo&, uintptr));

template unsigned int sCollision::getAreaPolygonsCore<8>(MtGeometry&, sCollision::ScrCollisionInfoGetAreaPoly&, const sCollision::Param&, unsigned int(MtObject::*)(const sCollision::SbcInfo&, uintptr));

