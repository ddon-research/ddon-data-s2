// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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

u32 sCollision::correctTraverse(MtGeometry& PreTraverseConvex, sCollision::PreTraverseInfo& PreTraverseInfoOut, const sCollision::Param& param) {
    ScrCollisionInfoPreTraverse traverseInfo;
    MtGeomAABB GeomAABB[2];
    MtGeomOBB GeomOBB[2];
    MtGeomLineSegment GeomLineSegment[2];
    MtGeomSphere GeomSphere[2];
    MtGeomCapsule GeomCapsule[2];
    switch (PreTraverseConvex.mType) {
    case MtGeometry::TYPE_LINE_SEGMENT:
        GeomLineSegment[0].mLineSegment = static_cast<MtGeomLineSegment&>(PreTraverseConvex).mLineSegment;
        GeomLineSegment[1].mLineSegment = static_cast<MtGeomLineSegment&>(PreTraverseConvex).mLineSegment;
        traverseInfo.pGeomOrg = &GeomLineSegment[0];
        traverseInfo.pGeomTrans = &GeomLineSegment[1];
        break;
    case MtGeometry::TYPE_SPHERE:
        GeomSphere[0].mSphere = static_cast<MtGeomSphere&>(PreTraverseConvex).mSphere;
        GeomSphere[1].mSphere = static_cast<MtGeomSphere&>(PreTraverseConvex).mSphere;
        traverseInfo.pGeomOrg = &GeomSphere[0];
        traverseInfo.pGeomTrans = &GeomSphere[1];
        break;
    case MtGeometry::TYPE_CAPSULE:
        GeomCapsule[0].mCapsule = static_cast<MtGeomCapsule&>(PreTraverseConvex).mCapsule;
        GeomCapsule[1].mCapsule = static_cast<MtGeomCapsule&>(PreTraverseConvex).mCapsule;
        traverseInfo.pGeomOrg = &GeomCapsule[0];
        traverseInfo.pGeomTrans = &GeomCapsule[1];
        break;
    case MtGeometry::TYPE_AABB:
        GeomAABB[0].mAABB = static_cast<MtGeomAABB&>(PreTraverseConvex).mAABB;
        GeomAABB[1].mAABB = static_cast<MtGeomAABB&>(PreTraverseConvex).mAABB;
        traverseInfo.pGeomOrg = &GeomAABB[0];
        traverseInfo.pGeomTrans = &GeomAABB[1];
        break;
    case MtGeometry::TYPE_OBB:
        GeomOBB[0].mOBB = static_cast<MtGeomOBB&>(PreTraverseConvex).mOBB;
        GeomOBB[1].mOBB = static_cast<MtGeomOBB&>(PreTraverseConvex).mOBB;
        traverseInfo.pGeomOrg = &GeomOBB[0];
        traverseInfo.pGeomTrans = &GeomOBB[1];
        break;
    default:
        break;
    }
    traverseInfo.pTraverseInfo = &PreTraverseInfoOut;
    if (traverseInfo.pTraverseInfo->pData != nullptr) {
        mPreTraverseAllocator.memFree(traverseInfo.pTraverseInfo->pData);
    }
    traverseInfo.pTraverseInfo->pData = nullptr;
    traverseInfo.pTraverseInfo->DataNum = 0;
    traverseInfo.pTraverseInfo->FlgFailed = false;
    TraverseInfo MyTraverseInfo;
    MyTraverseInfo.initialize(this, param, false);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::correctTraverseFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = reinterpret_cast<CONTACT_CALLBACK_MV>(&sCollision::correctTraverseMoveFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = reinterpret_cast<CONTACT_CALLBACK_RESET>(&sCollision::correctTraverseResetFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::correctTraverseNodeFunc);
    MyTraverseInfo.registCollisionInfo(traverseInfo);
    MtAABB aabbBase;
    PreTraverseConvex.getBoundingAABB(aabbBase);
    enumContactPolygon(aabbBase, MyTraverseInfo);
    return PreTraverseInfoOut.DataNum;
}

__attribute__((weak)) u32 sCollision::correctTraverseFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::correctTraverseFunc")
    return {};
}

u32 sCollision::correctTraverseMoveFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoPreTraverse& MyCollisionInfo = static_cast<ScrCollisionInfoPreTraverse&>(CollisionInfo);
    const MtMatrix& matI = info.getMatrixInverse();
    MtAABB& aabbTraverse = static_cast<MtGeomAABB&>(DefaultTraverseGeometry).mAABB;
    MtAABB GeomOrgAABB;
    MyCollisionInfo.pGeomOrg->getBoundingAABB(GeomOrgAABB);
    MtOBB obbTemp;
    obbTemp.extent = GeomOrgAABB.getExtent();
    obbTemp.coord.m[3] = GeomOrgAABB.getCenter().transform(matI);
    const MtVector4 ObbExtentLen4(obbTemp.extent.length());
    aabbTraverse.minpos = obbTemp.coord.m[3] - ObbExtentLen4;
    aabbTraverse.maxpos = obbTemp.coord.m[3] + ObbExtentLen4;
    return 0;
}

u32 sCollision::correctTraverseResetFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& sbc, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    ScrCollisionInfoPreTraverse& MyCollisionInfo = static_cast<ScrCollisionInfoPreTraverse&>(CollisionInfo);
    MtAABB& aabbTraverse = static_cast<MtGeomAABB&>(DefaultTraverseGeometry).mAABB;
    if (MyCollisionInfo.pGeomOrg != nullptr) {
        MyCollisionInfo.pGeomOrg->getBoundingAABB(aabbTraverse);
    }
    return 0;
}

bool sCollision::correctTraverseNodeFunc(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::correctTraverseNodeFuncCore));
}

bool sCollision::correctTraverseNodeFuncCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    ScrCollisionInfoPreTraverse& infoPT = static_cast<ScrCollisionInfoPreTraverse&>(*MyTraverseInfo.mpCollisionInfo);
    MtAABB HitAABB;
    infoPT.pGeomOrg->getBoundingAABB(HitAABB);
    const MtAABB& NodeAABB = *ScrGeometry.getGeometryBoundingAABBConst(GeometryIndex);
    if (!MtCollision::intersectFast(HitAABB, NodeAABB)) {
        return false;
    }
    PreTraverseInfo& tinfo = *infoPT.pTraverseInfo;
    const bool AllocResult = mPreTraverseAllocator.extendAlloc(reinterpret_cast<void**>(&tinfo.pData), sizeof(PreTraverseInfo::PreTraverseData) * tinfo.DataNum, sizeof(PreTraverseInfo::PreTraverseData));
    if (!AllocResult) {
        tinfo.FlgFailed = true;
        return false;
    }
    tinfo.pData[tinfo.DataNum].info = info;
    tinfo.DataNum++;
    return true;
}

inline void sCollision::Sbc::Parts::initialize(sCollision::Sbc* pSbc, u32 PartsIndex) {
    // unproven
    mpDBVTNode = nullptr;
    mDBVTType = sCollision::Sbc::DBVT_TYPE_NONE;
    mFlgActive = true;
    mpOwnerSbc = pSbc;
    mPartsIndex = PartsIndex;
}

