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
#include "../MT/MtGeomRay.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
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

void sCollision::findIntersection_BeforeFuncRayY(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param) {
    MyTraverseInfo.initialize(this, param, false);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<sCollision::CONTACT_CALLBACK_HIT>(&sCollision::enumRayYTriangleFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<sCollision::CONTACT_CALLBACK_MV>(&sCollision::enumRayYMoveFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<sCollision::CONTACT_CALLBACK_RESET>(&sCollision::enumRayYResetFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<sCollision::CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactFindRayY);
}

__attribute__((weak)) u32 sCollision::enumRayYTriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumRayYTriangleFunc")
    return {};
}

u32 sCollision::enumRayYMoveFunc(MtGeometry* pNoUseCallbackParam, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    if (!info.isMove()) {
        return enumLineResetFunc(pNoUseCallbackParam, info, CollisionInfo);
    }
    ScrCollisionInfoFind& MyCollisionInfo = static_cast<ScrCollisionInfoFind&>(CollisionInfo);
    TraverseInfo& MyTraverseInfo = *MyCollisionInfo.pTraverseInfo;
    const MtRayY& rayYOriginal = static_cast<MtGeomRayY*>(MyCollisionInfo.pGeomOrg)->mRayY;
    MtRay& rayYTransform = static_cast<MtGeomRay*>(MyCollisionInfo.pGeomTrans)->mRay;
    const MtMatrix& MoveMatrixI = info.getMatrixInverse();
    const MtVector3 rayYDirection = rayYOriginal.getDir();
    rayYTransform.from = rayYOriginal.getFrom().transform(MoveMatrixI);
    rayYTransform.dir = rayYDirection.transformNormal(MoveMatrixI);
    MtGeomRay& TraverseRayTranform = static_cast<MtGeomRay&>(*MyTraverseInfo.getExtendTraverseGeometryTransform());
    TraverseRayTranform.mRay = rayYTransform;
    MyTraverseInfo.setExtendTraverseGeometryLocalSearch(&TraverseRayTranform);
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomTrans;
    return 0;
}

u32 sCollision::enumRayYResetFunc(MtGeometry* pNoUseCallbackParam, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    CollisionInfo.pTraverseInfo->mpExtendTraverseGeometryLocalSearch = CollisionInfo.pTraverseInfo->mpExtendTraverseGeometryOriginal;
    ScrCollisionInfoFind& MyCollisionInfo = static_cast<ScrCollisionInfoFind&>(CollisionInfo);
    MyCollisionInfo.pGeomUse = MyCollisionInfo.pGeomOrg;
    return 0;
}

bool sCollision::enumNodeContactFindRayY(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactFindRayYCore));
}

u32 sCollision::findIntersectionCore(const MtRayY& rayY, sCollision::TriangleInfo& HirResultOutput, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc) {
    MtGeomRayY GeometryOriginal(rayY);
    MtGeomRay GeometryTransform;
    ScrCollisionInfoFind MyCollisionInfo(MtVector3::Zero, MtVector3::Zero, &GeometryOriginal, &GeometryTransform, &HirResultOutput);
    MtGeomRayY TraverseDefaultRayY(rayY);
    MtGeomRay TraverseTransformRay;
    MyTraverseInfo.setEnableExtendTraverseGeometry(&TraverseDefaultRayY, &TraverseTransformRay);
    MyTraverseInfo.registCollisionInfo(MyCollisionInfo);
    static_cast<ScrCollisionInfo&>(MyCollisionInfo).registTraverseInfo(MyTraverseInfo);
    const u32 ret = (this->*pCheckFunc)(nullptr, MyTraverseInfo);
    if (ret == 0) {
        return CONTACT_NONE;
    }
    SbcInfo& info = MyCollisionInfo.info;
    MyTraverseInfo.mpCollisionParam->startCallback(MyCollisionInfo, info);
    HirResultOutput = info;
    if (info.isMove()) {
        const MtMatrix& MoveMatrix = *info.pMoveMatrix;
        const MtVector3 hplaneNormalL = MyCollisionInfo.hitPlane;
        const MtVector3 hposW = MtVector3(MyCollisionInfo.hitPos).transform(MoveMatrix);
        const MtVector3 hplaneNormalW = hplaneNormalL.transformNormal(MoveMatrix);
        HirResultOutput.hit_pos = hposW;
        HirResultOutput.hit_normal = MyCollisionInfo.hitNormal.transformNormal(MoveMatrix);
        HirResultOutput.hit_plane.initialize(hplaneNormalW, hposW);
    } else {
        HirResultOutput.hit_pos = MyCollisionInfo.hitPos;
        HirResultOutput.hit_normal = MyCollisionInfo.hitNormal;
        HirResultOutput.hit_plane = MyCollisionInfo.hitPlane;
    }
    HirResultOutput.t = MyCollisionInfo.NearestToi;
    return getAdjustContactTypeWithForceAttribute(MODE_AUTO, MyCollisionInfo.hitPlane.y, info.getAttribute());
}

bool sCollision::enumNodeContactFindRayYCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    ScrCollisionInfoFind& ColInfoF = static_cast<ScrCollisionInfoFind&>(*MyTraverseInfo.mpCollisionInfo);
    MtGeomConvex& convex0 = static_cast<MtGeomConvex&>(*ColInfoF.pGeomUse);
    MtVector3& cspeed = *ColInfoF.pcspeedUse;
    MtContact contactTmp;
    if (!convex0.isFind(TargetConvex, cspeed, &contactTmp)) {
        return false;
    }
    contactTmp.normal = -contactTmp.normal;
    const f32 NearestToiTmp = contactTmp.toi;
    if (!isSetHitNodeResult(ColInfoF.deepestDistance, ColInfoF.NearestToi, contactTmp.distance, NearestToiTmp)) {
        return false;
    }
    ColInfoF.NearestToi = NearestToiTmp;
    contactTmp.bFind = true;
    ColInfoF.cposHited = ColInfoF.cposTrans;
    ColInfoF.cspeedHited = ColInfoF.cspeedTrans;
    ColInfoF.FlgObjHited = true;
    ColInfoF.info.copy(info);
    const MtPlane SetPlane(contactTmp.normal, contactTmp.pos);
    ColInfoF.hitPos = contactTmp.pos;
    ColInfoF.hitNormal = contactTmp.normal;
    ColInfoF.hitPlane = SetPlane;
    ColInfoF.deepestDistance = contactTmp.distance;
    ColInfoF.work = contactTmp.toi;
    ColInfoF.FlgFind = contactTmp.bFind;
    return true;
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

inline sCollision::ScrCollisionInfoFind::ScrCollisionInfoFind() {
    // unproven
}

