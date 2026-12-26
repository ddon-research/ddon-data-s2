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

__attribute__((weak)) u32 sCollision::correctTraverse(MtGeometry& PreTraverseConvex, sCollision::PreTraverseInfo& PreTraverseInfoOut, const sCollision::Param& param) {
    DDON_STUB("sCollision::correctTraverse")
    return {};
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

