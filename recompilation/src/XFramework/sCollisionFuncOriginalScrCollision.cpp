// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomRay.h"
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
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 sCollision::originalScrCollision(const MtGeometry& CheckArea, const sCollision::Param& param, MtObject* pCallbackOwnerObj, sCollision::CONTACT_CALLBACK_ORGFUNC ScrHitCallback, uintptr CallbackParam) {
    return originalScrCollision(CheckArea, param, pCallbackOwnerObj, ScrHitCallback, nullptr, CallbackParam);
}

u32 sCollision::originalScrCollision(const MtGeometry& CheckArea, const sCollision::Param& param, MtObject* pCallbackOwnerObj, sCollision::CONTACT_CALLBACK_ORGFUNC ScrHitCallback, sCollision::CONTACT_CALLBACK_ORGFUNC_PARTS ScrPartsHitCallback, uintptr CallbackParam) {
    setUseMvFuncForDebugDraw(false);
    ScrCollisionInfoOriginal MyCollisionInfo(pCallbackOwnerObj, ScrHitCallback, ScrPartsHitCallback, CallbackParam);
    TraverseInfo MyTraverseInfo;
    MyTraverseInfo.initialize(this, param, false);
    MyTraverseInfo.registCollisionInfo(MyCollisionInfo);
    switch (CheckArea.mType) {
    case MtGeometry::TYPE_AABB:
        MyTraverseInfo.registCallbackHit(&sCollision::originalScrCollisionConvexFuncForAABB);
        MyTraverseInfo.registerCallbackMove(&sCollision::originalScrCollisionConvexMoveFuncForAABB);
        break;
    default:
        MyTraverseInfo.registCallbackHit(&sCollision::originalScrCollisionConvexFunc);
        MyTraverseInfo.registerCallbackMove(&sCollision::originalScrCollisionConvexMoveFunc);
        break;
    }
    MyTraverseInfo.registCallbackReset(&sCollision::originalScrCollisionConvexResetFunc);
    MyTraverseInfo.registCallbackHitBasicScr(&sCollision::enumNodeContactOrgScrCollision);
    const u32 ret = originalScrCollisionCore(CheckArea, MyTraverseInfo, MyCollisionInfo, param, static_cast<CONTACT_CALLBACK_ENUM>(&sCollision::enumContactPolygonNormal), false);
    return ret;
}

u32 sCollision::originalScrCollisionCore(const MtGeometry& CheckArea, sCollision::TraverseInfo& MyTraverseInfo, sCollision::ScrCollisionInfoOriginal& MyCollisionInfo, const sCollision::Param& param, sCollision::CONTACT_CALLBACK_ENUM pEnumContactPolygonFunc, bool FlgUseSpeed) {
    MyCollisionInfo.registTraverseInfo(MyTraverseInfo);
    MyTraverseInfo.registCollisionInfo(MyCollisionInfo);
    setUseMvFuncForDebugDraw(false);
    drawDbgIntersectionInfo(CheckArea, MtColor::Gray, 7, true);
    MtGeomAABB aabbDefault;
    MtGeomLineSegment lsOriginal;
    MtGeomLineSegment lsOriginal_Traverse;
    MtGeomLineSegment lsTransform;
    MtGeomLineSegment lsTransform_Traverse;
    MtGeomRayY rayYOriginal;
    MtGeomRayY rayYOriginal_Traverse;
    MtGeomRay rayTransform;
    MtGeomRay rayTransform_Traverse;
    switch (CheckArea.mType) {
    case MtGeometry::TYPE_RAY_Y: {
        rayYOriginal.mRayY = static_cast<const MtGeomRayY&>(CheckArea).mRayY;
        MyCollisionInfo.setConvex(&rayYOriginal, &rayTransform);
        const MtRayY& rayY = static_cast<const MtGeomRayY&>(CheckArea).mRayY;
        rayYOriginal_Traverse.mRayY = rayY;
        MyTraverseInfo.setEnableExtendTraverseGeometry(&rayYOriginal_Traverse, &rayTransform_Traverse);
        if (FlgUseSpeed) {
            MyCollisionInfo.workVec[0] = rayY.getDir();
        }
        break;
    }
    case MtGeometry::TYPE_LINE_SEGMENT: {
        lsOriginal.mLineSegment = static_cast<const MtGeomLineSegment&>(CheckArea).mLineSegment;
        MyCollisionInfo.setConvex(&lsOriginal, &lsTransform);
        const MtLineSegment& ls = static_cast<const MtGeomLineSegment&>(CheckArea).mLineSegment;
        const MtVector3 lsDir = ls.getDirNoNormalize();
        const f32 lsLenSq = lsDir.lengthSq();
        if (lsLenSq >= mTraverseThresholdRayLengthSq) {
            lsTransform_Traverse.mLineSegment = ls;
            MyTraverseInfo.setEnableExtendTraverseGeometry(&lsTransform_Traverse, &lsTransform_Traverse);
        } else {
            ls.getBoundingAABB(aabbDefault.mAABB);
            aabbDefault.mAABB.minpos -= MtVector3::One;
            aabbDefault.mAABB.maxpos += MtVector3::One;
            drawDbgIntersectionInfo(aabbDefault, MtColor::Pink, 7, true);
        }
        if (FlgUseSpeed) {
            MyCollisionInfo.workVec[0] = ls.getDir();
        }
        break;
    }
    default: {
        MtGeometry* pGeomCopy = getCloneGeometry(CheckArea, 1, MtVector3::Zero);
        MtGeometry* pGeomCopy2 = getCloneGeometry(CheckArea, 2, MtVector3::Zero);
        MyCollisionInfo.setConvex(pGeomCopy, pGeomCopy2);
        CheckArea.getBoundingAABB(aabbDefault.mAABB);
        if (FlgUseSpeed) {
            MyCollisionInfo.workVec[0] = MyCollisionInfo.cspeed.normalize();
            MtAABB aabbAfter = aabbDefault.mAABB + MyCollisionInfo.cspeed;
            aabbDefault.mAABB.inflate(aabbAfter);
        }
        aabbDefault.mAABB.minpos -= MtVector3::One;
        aabbDefault.mAABB.maxpos += MtVector3::One;
        drawDbgIntersectionInfo(aabbDefault, MtColor::Pink, 7, true);
        break;
    }
    }
    return (this->*pEnumContactPolygonFunc)(&aabbDefault, MyTraverseInfo);
}

u32 sCollision::originalScrCollisionConvexFuncForAABB(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoOriginal& MyCollisionInfo = static_cast<ScrCollisionInfoOriginal&>(CollisionInfo);
    const MtGeometry& UseConvex = *MyCollisionInfo.pGeomUse;
    const MtGeomAABB& UseGeomAABB = static_cast<const MtGeomAABB&>(UseConvex);
    const MtAABB& UseAABB = UseGeomAABB.mAABB;
    if (info.isHitObject()) {
        const MtGeomConvex& TargetConvex = *info.getBasicCollisionHitConvex();
        if (info.isMove()) {
            const MtMatrix& MoveMatrix = *info.pMoveMatrix;
            switch (TargetConvex.mType) {
            case MtGeometry::TYPE_SPHERE: {
                const MtSphere sphere = static_cast<const MtGeomSphere&>(TargetConvex).mSphere.transformPos(MoveMatrix);
                if (!MtCollision::intersect(UseAABB, sphere)) {
                    return 0;
                }
                break;
            }
            case MtGeometry::TYPE_CAPSULE: {
                const MtCapsule capsule = static_cast<const MtGeomCapsule&>(TargetConvex).mCapsule.transformPos(MoveMatrix);
                if (!MtCollision::intersect(capsule, UseAABB)) {
                    return 0;
                }
                break;
            }
            case MtGeometry::TYPE_AABB: {
                const MtAABB& aabb = static_cast<const MtGeomAABB&>(TargetConvex).mAABB;
                MtOBB obb;
                aabb.convertOBB(obb);
                obb.coord = obb.coord * MoveMatrix;
                if (!MtCollision::intersect(UseAABB, obb)) {
                    return 0;
                }
                break;
            }
            case MtGeometry::TYPE_OBB: {
                const MtOBB& obb = static_cast<const MtGeomOBB&>(TargetConvex).mOBB.transform(MoveMatrix);
                if (!MtCollision::intersect(UseAABB, obb)) {
                    return 0;
                }
                break;
            }
            default:
                return 0;
            }
        } else if (!UseConvex.isIntersect(TargetConvex)) {
            return 0;
        }
    } else {
        MtTriangle tri;
        info.getTriangleW(tri);
        if (info.isHitDynamicSbc() && tri.isDegeneracy()) {
            return 0;
        }
        if (!MtCollision::intersect(tri, UseAABB)) {
            return 0;
        }
    }
    return MyCollisionInfo.runCallback(info, 0);
}

u32 sCollision::originalScrCollisionConvexMoveFuncForAABB(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoOriginal& MyCollisionInfo = static_cast<ScrCollisionInfoOriginal&>(CollisionInfo);
    const MtMatrix& matI = *info.pMoveMatrixInverse;
    MtAABB& TraverseAABB = static_cast<MtGeomAABB&>(DefaultTraverseGeometry).mAABB;
    MtAABB& UseAABB = static_cast<MtGeomAABB*>(MyCollisionInfo.pGeomOrg)->mAABB;
    MtOBB obb;
    UseAABB.convertOBB(obb);
    obb.coord *= matI;
    obb.getBoundingAABB(TraverseAABB);
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    MyCollisionInfo.runCallbackParts(info);
    return 0;
}

u32 sCollision::originalScrCollisionConvexFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    MtGeometry& UseConvex = *static_cast<sCollision::ScrCollisionInfo&>(CollisionInfo).pGeomUse;
    sCollision::ScrCollisionInfoOriginal& MyCollisionInfo = static_cast<sCollision::ScrCollisionInfoOriginal&>(CollisionInfo);
    if (info.pHitScrGeometry != nullptr) {
        if (!UseConvex.isIntersect(*info.getBasicCollisionHitConvex())) {
            return 0;
        }
    } else {
        MtTriangle tri;
        info.getTriangle(tri.p0, tri.p1, tri.p2);
        if (info.isHitDynamicSbc() && tri.isDegeneracy()) {
            return 0;
        }
        if (!UseConvex.isIntersect(tri)) {
            return 0;
        }
    }
    return MyCollisionInfo.runCallback(info, 0);
}

__attribute__((weak)) u32 sCollision::originalScrCollisionConvexMoveFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::originalScrCollisionConvexMoveFunc")
    return {};
}

u32 sCollision::originalScrCollisionConvexResetFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoOriginal& MyCollisionInfo = static_cast<ScrCollisionInfoOriginal&>(CollisionInfo);
    TraverseInfo& MyTraverseInfo = *CollisionInfo.pTraverseInfo;
    MyCollisionInfo.runCallbackParts(info);
    MtGeometry* pGeometryOriginal = MyCollisionInfo.pGeomOrg;
    switch (pGeometryOriginal->getType()) {
    case MtGeometry::TYPE_RAY_Y: {
        MtGeomRayY& rayYOriginal = static_cast<MtGeomRayY&>(*pGeometryOriginal);
        MyCollisionInfo.pGeomUse = &rayYOriginal;
        MtGeomRayY& rayYOriginalTraverse = static_cast<MtGeomRayY&>(*MyTraverseInfo.getExtendTraverseGeometryOriginal());
        MyTraverseInfo.setExtendTraverseGeometryLocalSearch(&rayYOriginalTraverse);
        return 0;
    }
    case MtGeometry::TYPE_LINE_SEGMENT: {
        MtGeomLineSegment& lsOriginal = static_cast<MtGeomLineSegment&>(*pGeometryOriginal);
        MyCollisionInfo.pGeomUse = &lsOriginal;
        if (MyTraverseInfo.isEnableExtendTraverseGeometry()) {
            MtGeomLineSegment& lsOriginalTraverse = static_cast<MtGeomLineSegment&>(*MyTraverseInfo.getExtendTraverseGeometryTransform());
            MyTraverseInfo.setExtendTraverseGeometryLocalSearch(&lsOriginalTraverse);
            return 0;
        }
        break;
    }
    default:
        MyCollisionInfo.pGeomUse = pGeometryOriginal;
        break;
    }
    MtAABB& aabb = static_cast<MtGeomAABB&>(DefaultTraverseGeometry).mAABB;
    pGeometryOriginal->getBoundingAABB(aabb);
    return 0;
}

bool sCollision::enumNodeContactOrgScrCollision(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactOrgScrCollisionCore));
}

bool sCollision::enumNodeContactOrgScrCollisionCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    if (MyTraverseInfo.mpOwnerObj != nullptr) {
        if (*reinterpret_cast<void**>(&MyTraverseInfo.mCallbackStack[MyTraverseInfo.mCallbackUseIndex].mpFuncN) != nullptr) {
            return (MyTraverseInfo.mpOwnerObj->*MyTraverseInfo.mCallbackStack[MyTraverseInfo.mCallbackUseIndex].mpFuncN)(info, *MyTraverseInfo.mpCollisionInfo) != 0;
        }
        return false;
    }
    return false;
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

inline sCollision::ScrCollisionInfoOriginal::ScrCollisionInfoOriginal() {
    // unproven
}

