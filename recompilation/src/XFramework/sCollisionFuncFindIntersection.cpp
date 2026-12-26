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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 sCollision::findIntersection(const MtLineSegment& ls, const bool both_sides, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    sCollision::TraverseInfo MyTraverseInfo;
    findIntersection_BeforeFunc(MyTraverseInfo, param, both_sides);
    const u32 ret = findIntersectionCore(ls, both_sides, pTriInfo, MyTraverseInfo, static_cast<sCollision::CONTACT_CALLBACK_ENUM>(&::sCollision::enumContactPolygonNormal));
    return ret;
}

u32 sCollision::findIntersectionCached(const MtLineSegment& ls, sCollision::PreTraverseInfo& TraverseCached, const bool both_sides, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    alignas(16) unsigned char t1[sizeof(sCollision::TraverseInfo)];
    sCollision::TraverseInfo& MyTraverseInfo = *reinterpret_cast<sCollision::TraverseInfo*>(t1);
    alignas(16) unsigned char t2[sizeof(MtGeomAABB)];
    new (&MyTraverseInfo.mTraverseConvexAABB) MtGeomAABB(*reinterpret_cast<const MtGeomAABB*>(t2));
    MyTraverseInfo.mTraverseConvexAABB.mType = MtGeometry::TYPE_AABB;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&MyTraverseInfo.mTraverseConvexAABB) + 12) = MtGeomConvex::DISTANCE_DEFAULT_MARGIN;
    MyTraverseInfo.mTraverseConvexAABB.mAABB.minpos.pad_ = 0.0f;
    MyTraverseInfo.mTraverseConvexAABB.mAABB.maxpos.pad_ = 0.0f;
    MyTraverseInfo.mFlgExtendTraverseGeometry = false;
    __builtin_memset(&MyTraverseInfo.mCallbackStack, 0, 0x128);
    MyTraverseInfo.mpCollisionParam = nullptr;
    MyTraverseInfo.mpCollisionInfo = nullptr;
    MyTraverseInfo.mpSbc = nullptr;
    MyTraverseInfo.mpDSbc = nullptr;
    MyTraverseInfo.mpSbcInfo = nullptr;
    findIntersection_BeforeFunc(MyTraverseInfo, param, both_sides);
    MyTraverseInfo.mpPreTraverseInfo = &TraverseCached;
    const u32 ret = findIntersectionCore(ls, both_sides, pTriInfo, MyTraverseInfo, static_cast<sCollision::CONTACT_CALLBACK_ENUM>(&::sCollision::enumContactPolygonCached));
    return ret;
}

u32 sCollision::findIntersectionCached(const MtLineSegment& ls, sCollision::TriangleInfo* pHitCache, const bool both_sides, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    sCollision::TraverseInfo MyTraverseInfo;
    findIntersection_BeforeFunc(MyTraverseInfo, param, both_sides);
    MyTraverseInfo.registPreHitInfo(pHitCache);
    const u32 ret = findIntersectionCore(ls, both_sides, pTriInfo, MyTraverseInfo, static_cast<sCollision::CONTACT_CALLBACK_ENUM>(&::sCollision::enumContactPolygonOneCached));
    return ret;
}

u32 sCollision::findIntersection(const MtRayY& rayY, sCollision::TriangleInfo& HirResultOutput, const sCollision::Param& param) {
        setUseMvFuncForDebugDraw(false);
    // workaround
        alignas(16) unsigned char t1[sizeof(sCollision::TraverseInfo)];
        sCollision::TraverseInfo& MyTraverseInfo = *reinterpret_cast<sCollision::TraverseInfo*>(t1);
        MyTraverseInfo.mTraverseConvexAABB.mType = MtGeometry::TYPE_AABB;
        *reinterpret_cast<f32*>(reinterpret_cast<char*>(&MyTraverseInfo.mTraverseConvexAABB) + 12) = MtGeomConvex::DISTANCE_DEFAULT_MARGIN;
        new (&MyTraverseInfo.mTraverseConvexAABB) MtGeomAABB(MyTraverseInfo.mTraverseConvexAABB);
        MyTraverseInfo.mFlgExtendTraverseGeometry = false;
        __builtin_memset(&MyTraverseInfo.mCallbackStack, 0, 0x128);
        MyTraverseInfo.mpCollisionParam = nullptr;
        MyTraverseInfo.mpCollisionInfo = nullptr;
        MyTraverseInfo.mpSbc = nullptr;
        MyTraverseInfo.mpDSbc = nullptr;
        MyTraverseInfo.mpSbcInfo = nullptr;
        findIntersection_BeforeFuncRayY(MyTraverseInfo, param);
        const u32 ret = findIntersectionCore(rayY, HirResultOutput, MyTraverseInfo, static_cast<sCollision::CONTACT_CALLBACK_ENUM>(&::sCollision::enumContactPolygonNormal));
        return ret;
}

