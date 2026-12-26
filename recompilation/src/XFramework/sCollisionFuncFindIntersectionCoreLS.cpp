// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) u32 sCollision::findIntersectionCore(const MtLineSegment& ls, const bool both_sides, sCollision::TriangleInfo* pInfo, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc) {
    DDON_STUB("sCollision::findIntersectionCore")
    return {};
}

void sCollision::findIntersection_BeforeFunc(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param, bool FlgBothSide) {
    MyTraverseInfo.mpOwnerObj = this;
    MyTraverseInfo.mpCollisionParam = &param;
    MyTraverseInfo.mFlgBaseNormal = false;
    if (FlgBothSide) {
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncPairPolygonN = static_cast<CONTACT_CALLBACK_HIT_PAIR_POLYGON>(&sCollision::enumLineFuncForPairPolygonAllHit);
        if (param.FlgEnableFlatEdgeCheck) {
            MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumLineFuncAllHitWithEdge);
        } else {
            MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumLineFuncAllHit);
        }
    } else {
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncPairPolygonN = static_cast<CONTACT_CALLBACK_HIT_PAIR_POLYGON>(&sCollision::enumLineFuncForPairPolygonBackCheck);
        if (param.FlgEnableFlatEdgeCheck) {
            MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumLineFuncBackCheckWithEdge);
        } else {
            MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumLineFuncBackCheck);
        }
    }
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumLineMoveFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumLineResetFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactFind);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumLineFuncHeightField);
}

u32 sCollision::enumLineFuncForPairPolygonBackCheck(sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return this->sCollision::enumLineFuncForPairPolygon<true>(info, CollisionInfo);
}

u32 sCollision::enumLineFuncForPairPolygonAllHit(sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return this->sCollision::enumLineFuncForPairPolygon<false>(info, CollisionInfo);
}

u32 sCollision::enumLineFuncBackCheck(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return this->sCollision::enumLineFunc<true, false>(info, CollisionInfo);
}

u32 sCollision::enumLineFuncAllHit(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return this->sCollision::enumLineFunc<false, false>(info, CollisionInfo);
}

u32 sCollision::enumLineFuncBackCheckWithEdge(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return this->sCollision::enumLineFunc<true, true>(info, CollisionInfo);
}

u32 sCollision::enumLineFuncAllHitWithEdge(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return this->sCollision::enumLineFunc<false, true>(info, CollisionInfo);
}

__attribute__((weak)) u32 sCollision::enumLineMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumLineMoveFunc")
    return {};
}

u32 sCollision::enumLineResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoFind& MyCollisionInfo = static_cast<ScrCollisionInfoFind&>(CollisionInfo);
    MyCollisionInfo.pcposUse = &MyCollisionInfo.cpos;
    MyCollisionInfo.pcspeedUse = &MyCollisionInfo.cspeed;
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    MyCollisionInfo.pworkVecUse[0] = &MyCollisionInfo.workVec[0];
    MyCollisionInfo.pworkVecUse[1] = &MyCollisionInfo.workVec[2];
    MyCollisionInfo.pworkVecUse[2] = &MyCollisionInfo.workVec[4];
    if (pTraverseGeometry != nullptr) {
        switch (pTraverseGeometry->getType()) {
        case MtGeometry::TYPE_LINE_SEGMENT: {
            MtLineSegment& TraverseLS = static_cast<MtGeomLineSegment*>(pTraverseGeometry)->mLineSegment;
            MtLineSegment& HitCheckLS = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomUse)->mLineSegment;
            TraverseLS = HitCheckLS;
            break;
        }
        case MtGeometry::TYPE_AABB: {
            MtAABB& TraverseAABB = static_cast<MtGeomAABB*>(pTraverseGeometry)->mAABB;
            MtLineSegment& HitCheckLS = static_cast<MtGeomLineSegment*>(MyCollisionInfo.pGeomUse)->mLineSegment;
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

bool sCollision::enumNodeContactFind(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactFindCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactFindCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactFindCore")
    return {};
}

u32 sCollision::enumLineFuncHeightField(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    SbcInfo& info = *pCallback->mpSbcInfo;
    rCollisionHeightField* pRSbcHF = getInstance()->getSbcHeightFieldByHandle(info.HitHeightFieldHandle)->getHeightFieldResource();
    const u32 NowCellGroupIndex = pRSbcHF->getGridInCellGroupIndex(info.HitHeightFieldU, info.HitHeightFieldV);
    const rCollisionHeightField::cCellGroup& NowCellGroup = pRSbcHF->getCellGroup(NowCellGroupIndex);
    ScrCollisionInfoFind& MyCollisionInfo = static_cast<ScrCollisionInfoFind&>(CollisionInfo);
    const MtLineSegment& ls = static_cast<MtGeomLineSegment*>(MyCollisionInfo.getGeometryUse())->mLineSegment;
    const MtVector3& dirLen = *MyCollisionInfo.pworkVecUse[WORK_ID_LS_VEC_USE_DIR_LEN];
    const MtVector3& dirN = *MyCollisionInfo.pworkVecUse[WORK_ID_LS_VEC_USE_DIR_NORMALIZE];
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
    if (NowCellGroup.mFlgFlatAndPlaneXZ) {
        MtRect3D_XZ rect3D_XZ;
        rect3D_XZ.initialize(RectLT.x, RectLT.z, RectRB.x, RectRB.z, RectLT.y);
        // workaround
        const f32 t0 = RectLT.y;
        if (!MtCollision::findCore(ls, rect3D_XZ, HitToi, contact, true)) {
            return 0;
        }
        CellPlane = MtPlane(rect3D_XZ.getNormal(), -t0);
    } else if (NowCellGroup.mFlgFlat) {
        MtCollisionUtil::MtRect3DC rect3DC;
        rect3DC.initialize(RectLT, RectLB, RectRT, RectRB, CellNormal);
        if (!MtCollision::findCore(ls, rect3DC, HitToi, contact, true)) {
            return 0;
        }
        CellPlane = rect3DC.getPlane();
    } else {
        return 0;
    }
    const f32 t = HitToi / dirLen.x;
    if (t > MyCollisionInfo.NearestToi) {
        return 0;
    }
    const u32 vid = MtCollision::getCoGIdFast(triA, contact.pos);
    info.HitHeightFieldTriID = vid == MtCollisionUtil::TRI_VORONOI_INTERNAL ? 0 : 1;
    MyCollisionInfo.hitPos = contact.pos;
    MyCollisionInfo.hitPlane = CellPlane;
    MyCollisionInfo.hitNormal = -dirN;
    MyCollisionInfo.cposHited = MyCollisionInfo.cposTrans;
    MyCollisionInfo.cspeedHited = MyCollisionInfo.cspeedTrans;
    MyCollisionInfo.FlgObjHited = false;
    MyCollisionInfo.info = info;
    MyCollisionInfo.NearestToi = t;
    return 1;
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

inline sCollision::ScrCollisionInfoFind::ScrCollisionInfoFind() {
    // unproven
}

