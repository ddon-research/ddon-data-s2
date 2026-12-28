// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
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
#include "../MT/MtMemoryAllocator.h"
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

MtObject* sCollision::ScrCollisionInfoBase::MyDTI::newInstance() const {
    return new (16u) sCollision::ScrCollisionInfoBase;
}

sCollision::ScrCollisionInfoBase::~ScrCollisionInfoBase() {
}

MtObject* sCollision::ScrCollisionInfo::MyDTI::newInstance() const {
    return new (16) sCollision::ScrCollisionInfo;
}

sCollision::ScrCollisionInfo::ScrCollisionInfo(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans) : sCollision::ScrCollisionInfoBase(_cpos, _cspeed) {
    pGeomOrg = _pGeomOrg;
    pGeomTrans = _pGeomTrans;
}

sCollision::ScrCollisionInfoGetAreaPoly::~ScrCollisionInfoGetAreaPoly() {
    DDON_STUB("sCollision::ScrCollisionInfoGetAreaPoly::~ScrCollisionInfoGetAreaPoly")
    /* stub */
}

sCollision::ScrCollisionInfo::~ScrCollisionInfo() {
}

void sCollision::ScrCollisionInfo::getBoundingAABBByOrg(MtAABB& aabb_out) {
    MtGeometry* pConvex = pGeomOrg;
    switch (pConvex->mType) {
    case MtGeometry::TYPE_SPHERE:
        getBoundingAABBByOrg(aabb_out, static_cast<MtGeomSphere*>(pConvex)->mSphere);
        break;
    case MtGeometry::TYPE_CAPSULE:
        getBoundingAABBByOrg(aabb_out, static_cast<MtGeomCapsule*>(pConvex)->mCapsule);
        break;
    }
}

void sCollision::ScrCollisionInfo::getBoundingAABBByTrans(MtAABB& aabb_out) {
    MtGeometry* pConvex = pGeomTrans;
    switch (pConvex->mType) {
    case MtGeometry::TYPE_SPHERE:
        getBoundingAABBByTrans(aabb_out, static_cast<MtGeomSphere*>(pConvex)->mSphere);
        break;
    case MtGeometry::TYPE_CAPSULE:
        getBoundingAABBByTrans(aabb_out, static_cast<MtGeomCapsule*>(pConvex)->mCapsule);
        break;
    }
}

void sCollision::ScrCollisionInfo::updateMoveParam(const MtVector3& pos, const MtVector3& speed) {
    cpos.x = pos.x;
    cpos.y = pos.y;
    cpos.z = pos.z;
    cpos.pad_ = 0.0f;
    cposTrans.x = pos.x;
    cposTrans.y = pos.y;
    cposTrans.z = pos.z;
    cposTrans.pad_ = 0.0f;
    cspeed.x = speed.x;
    cspeed.y = speed.y;
    cspeed.z = speed.z;
    cspeed.pad_ = 0.0f;
    cspeedTrans.x = speed.x;
    cspeedTrans.y = speed.y;
    cspeedTrans.z = speed.z;
    cspeedTrans.pad_ = 0.0f;
}

void sCollision::ScrCollisionInfo::setConvex(MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans) {
    pGeomOrg = _pGeomOrg;
    pGeomTrans = _pGeomTrans;
}

MtObject* sCollision::ScrCollisionInfoFind::MyDTI::newInstance() const {
    return new (16) sCollision::ScrCollisionInfoFind;
}

sCollision::ScrCollisionInfoFind::ScrCollisionInfoFind(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans, sCollision::TriangleInfo* _pTriangleInfo) : sCollision::ScrCollisionInfo(_cpos, _cspeed, _pGeomOrg, _pGeomTrans) {
    NearestToi = 3.40282347e+38f;
    deepestDistance = 3.40282347e+38f;
    pTriangleInfo = _pTriangleInfo;
}

sCollision::ScrCollisionInfoFind::~ScrCollisionInfoFind() {
}

MtVector3 sCollision::ScrCollisionInfoFind::getHitNormalWorld(const sCollision::SbcInfo& info) const {
    if (info.FlgMove) {
        if (1.1920929e-7f > __builtin_sqrtf((((((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x)) * (((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x))) + ((((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)) * (((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)))) + ((((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z)) * (((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z))))) {
            return MtVector3(((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x), ((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y), ((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z));
        } else {
            return MtVector3((((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x)) * (1.0f / __builtin_sqrtf((((((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x)) * (((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x))) + ((((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)) * (((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)))) + ((((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z)) * (((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z))))), (((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)) * (1.0f / __builtin_sqrtf((((((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x)) * (((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x))) + ((((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)) * (((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)))) + ((((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z)) * (((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z))))), (((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z)) * (1.0f / __builtin_sqrtf((((((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x)) * (((hitNormal.x * info.pMoveMatrix->m[0].x) + (hitNormal.y * info.pMoveMatrix->m[1].x)) + (hitNormal.z * info.pMoveMatrix->m[2].x))) + ((((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)) * (((hitNormal.x * info.pMoveMatrix->m[0].y) + (hitNormal.y * info.pMoveMatrix->m[1].y)) + (hitNormal.z * info.pMoveMatrix->m[2].y)))) + ((((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z)) * (((hitNormal.x * info.pMoveMatrix->m[0].z) + (hitNormal.y * info.pMoveMatrix->m[1].z)) + (hitNormal.z * info.pMoveMatrix->m[2].z))))));
        }
    } else {
        return hitNormal;
    }
}

MtObject* sCollision::ScrCollisionInfoCastConvex::MyDTI::newInstance() const {
    return new (16u) sCollision::ScrCollisionInfoCastConvex;
}

sCollision::ScrCollisionInfoCastConvex::ScrCollisionInfoCastConvex() {
}

sCollision::ScrCollisionInfoCastConvex::ScrCollisionInfoCastConvex(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans, sCollision::TriangleInfo* _pTriangleInfo, f32 _HitEpsilon) : sCollision::ScrCollisionInfoFind(_cpos, _cspeed, _pGeomOrg, _pGeomTrans, _pTriangleInfo) {
    contact.toi = 3.40282347e+38f;
    contact.bFind = false;
    FlgEdgeHit = false;
    FlgScrHit = false;
    FlgWorldMode = true;
    HitEpsilon = _HitEpsilon;
}

sCollision::ScrCollisionInfoAdjustPosition::~ScrCollisionInfoAdjustPosition() {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::~ScrCollisionInfoAdjustPosition")
    /* stub */
}

sCollision::ScrCollisionInfoCastConvex::~ScrCollisionInfoCastConvex() {
}

void sCollision::ScrCollisionInfoCastConvex::initCastConvexCollisionParam() {
    FlgFind = false;
    NearestToi = 3.4028235e38f;
    deepestDistance = 3.4028235e38f;
    contact.toi = 3.4028235e38f;
    contact.bFind = false;
    FlgEdgeHit = false;
    FlgBackHit = false;
}

MtObject* sCollision::ScrCollisionInfoAdjustPosition::MyDTI::newInstance() const {
    return new (16) sCollision::ScrCollisionInfoAdjustPosition;
}

sCollision::ScrCollisionInfoAdjustPosition::ScrCollisionInfoAdjustPosition(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans, sCollision::TriangleInfo* _pTriangleInfo, f32 _HitEpsilon, f32 _HitRetValue, bool _FlgAntiStopEnable) : sCollision::ScrCollisionInfoCastConvex(_cpos, _cspeed, _pGeomOrg, _pGeomTrans, _pTriangleInfo, 0.01f) {
    HitRetValue = _HitRetValue;
    HitEpsilon = _HitEpsilon;
    FlgAntiStopEnable = _FlgAntiStopEnable;
    HitAxisNearestToi = 3.40282347e+38f;
    HitAxisNearestToiLS = 3.40282347e+38f;
    HitAxisConvexResult = 0;
    HitAxisConvexResultLS = 0;
    FlgJumpModeBeforeHitWall = false;
    FlgNextGroundEnd = false;
    FlgNextGroundDirFix = false;
    NextGroundMoveVectorDir = MtVector3::Zero;
    FlgUpdateAxisConvexResult = false;
    FlgUpdateAxisConvexResultSystem = false;
}

bool sCollision::castLineSegmentForPairPolygon(const MtLineSegment& ls, const MtVector3& dir, const MtVector3& dirN, const bool FlgBothSide, const f32 BeforeNearestToi, const MtVector4& BeforeNearestToi4, sCollision::SbcInfo& info, MtVector3& hpos, MtTriangle& HitTriangle, f32& t) {
    Sbc* pSbc = getInstance()->getSbc(info.SbcNo);
    rCollision* pRSbc = pSbc->mpRSbc;
    rCollision::Triangle* pRootTriangle = pRSbc->getRootTrianglePtr(info.PartsNo);
    const rCollision::Leaf* pHitLeaf = info.getSbcHitLeaf();
    MtTriangle tri0, tri1;
    pRSbc->getTriangle(tri0, info.PartsNo, pHitLeaf->TriangleIndex[0]);
    pRSbc->getTriangle(tri1, info.PartsNo, pHitLeaf->TriangleIndex[1]);
    const MtVector3& triNormal = pRSbc->getTriangleNormal(info.PartsNo, pHitLeaf->TriangleIndex[0]);
    const MtPlane triPlane(triNormal, tri0.p0);
    if (FlgBothSide) {
        if (triNormal.innerProduct(dirN) > 0.0f) {
            return false;
        }
    }
    if (fabsf(dirN.innerProduct(triNormal)) < 0.0001f) {
        return false;
    }
    const f32 dirOffset = triNormal.innerProduct(dir);
    const f32 distance = MtCollision::distance(triPlane, ls.p0);
    const f32 distanceM = -distance;
    const f32 dirOffsetR = 1.0f / dirOffset;
    t = distanceM * dirOffsetR;
    if (t > BeforeNearestToi) {
        return false;
    }
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    hpos = ls.p0 + dir * t;
    const MtVector3& CommonPoint0 = tri0[pHitLeaf->CommonUseVertexIndex[0]];
    const MtVector3& CommonPoint1 = tri0[pHitLeaf->CommonUseVertexIndex[1]];
    const MtVector3& OtherPointTri0 = tri0[pHitLeaf->NoCommonVertexIndex[0]];
    const MtVector3& OtherPointTri1 = tri1[pHitLeaf->NoCommonVertexIndex[1]];
    const u32 vid0 = MtCollision::getCoGIdFast(CommonPoint0, CommonPoint1, OtherPointTri0, hpos);
    if (vid0 == MtCollisionUtil::TRI_VORONOI_INTERNAL) {
        info.RTriNo = pHitLeaf->TriangleIndex[0];
        info.pTriangle = &pRootTriangle[pHitLeaf->TriangleIndex[0]];
        HitTriangle = tri0;
        return true;
    }
    const u32 vid1 = MtCollision::getCoGIdFast(CommonPoint0, CommonPoint1, OtherPointTri1, hpos);
    if (vid1 == MtCollisionUtil::TRI_VORONOI_INTERNAL) {
        info.RTriNo = pHitLeaf->TriangleIndex[1];
        info.pTriangle = &pRootTriangle[pHitLeaf->TriangleIndex[1]];
        HitTriangle = tri1;
        return true;
    }
    return false;
}

u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckProgram(const sCollision::SbcInfo& info) {
    const MtLineSegment* pAxisCheckLS = getUseAxisCheckLSWithCheckAllStatus();
    if (pAxisCheckLS == nullptr) {
        return CONTACT_NONE;
    }
    MtTriangle tri;
    info.getTriangle(tri.p0, tri.p1, tri.p2);
    if (info.isHitDynamicSbc()) {
        if (tri.isDegeneracy() || (info.isHitSbc() && contact.distance < 0.0f)) {
            return CONTACT_NONE;
        }
    }
    u32 ret = CONTACT_NONE;
    MtContact contact;
    const MtVector3 triNormal = info.getNormal();
    if (MtCollision::findCore(*pAxisCheckLS, tri, triNormal, contact, false, true)) {
        if (contact.toi < HitAxisNearestToi) {
            HitAxisConvexResult = sCollision::getInstance()->getAdjustContactTypeWithForceAttribute(MODE_AUTO, triNormal, info.getAttribute());
            HitAxisNearestToi = contact.toi;
            HitAxisContactPlane.initialize(triNormal, tri.p0);
            FlgUpdateAxisConvexResult = true;
            infoAxis = info;
            ret = HitAxisConvexResult;
        }
    }
    MtLineSegment lsSystem;
    if (getSystemAxisHitLS(lsSystem)) {
        MtContact contact;
        if (MtCollision::findCore(lsSystem, tri, triNormal, contact, false, true)) {
            if (contact.toi < HitAxisNearestToiLS) {
                HitAxisConvexResultLS = sCollision::getInstance()->getAdjustContactTypeWithForceAttribute(MODE_AUTO, triNormal, info.getAttribute());
                HitAxisNearestToiLS = contact.toi;
                HitAxisContactPlaneLS.initialize(triNormal, tri.p0);
                FlgUpdateAxisConvexResultSystem = true;
                infoAxisSystem = info;
            }
        }
    }
    runSystemAxisLSHitCheckProgram(info);
    return ret;
}

__attribute__((weak)) bool sCollision::ScrCollisionInfoAdjustPosition::getSystemAxisHitLS(MtLineSegment& retLS) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::getSystemAxisHitLS")
    return {};
}

u32 sCollision::ScrCollisionInfoAdjustPosition::runSystemAxisLSHitCheckProgram(const sCollision::SbcInfo& info) {
    MtLineSegment lsSystem;
    if (!getSystemAxisHitLS(lsSystem)) {
        return 0;
    }
    MtTriangle tri;
    info.getTriangle(tri);
    if (info.isHitDynamicSbc()) {
        if (tri.isDegeneracy() || (info.isHitSbc() && contact.distance < 0.0f)) {
            return 0;
        }
    }
    const MtVector3& triNormal = info.getNormal();
    MtContact contact;
    if (!MtCollision::findCore(lsSystem, tri, triNormal, contact, false, true)) {
        return 0;
    }
    const f32 UseToi = contact.toi;
    if (UseToi >= HitAxisNearestToiLS) {
        return 0;
    }
    HitAxisConvexResultLS = sCollision::getInstance()->getAdjustContactTypeWithForceAttribute(sCollision::MODE_AUTO, triNormal, info.getAttribute());
    HitAxisNearestToiLS = UseToi;
    HitAxisContactPlaneLS.initialize(triNormal, tri.p0);
    FlgUpdateAxisConvexResultSystem = true;
    infoAxisSystem.copy(info);
    return HitAxisConvexResultLS;
}

u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckBeforeMoveFunc(MtGeometry* pTraverseGeom, const sCollision::SbcInfo& info) {
    const MtLineSegment& AxisCheckLS = pCollisionParam->getAdjPosCheckAxisLS();
    MtLineSegment& AxisCheckLSTrans = AxisCheckLSMv;
    const MtMatrix& invmat = info.getMatrixInverse();
    AxisCheckLSTrans.p0 = AxisCheckLS.p0.transform(invmat);
    AxisCheckLSTrans.p1 = AxisCheckLS.p1.transform(invmat);
    pAxisCheckLSUse = &AxisCheckLSTrans;
    if (pTraverseGeom != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeom)->mAABB;
        MtAABB aabbLS;
        AxisCheckLSTrans.getBoundingAABB(aabbLS);
        aabb.inflate(aabbLS);
    }
    return 0;
}

u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckBeforeResetFunc(MtGeometry* pTraverseGeom, const sCollision::SbcInfo& info) {
    const MtLineSegment& AxisCheckLS = pCollisionParam->getAdjPosCheckAxisLS();
    pAxisCheckLSUse = &AxisCheckLS;
    if (pTraverseGeom != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeom)->mAABB;
        MtAABB aabbLS;
        AxisCheckLS.getBoundingAABB(aabbLS);
        aabb.inflate(aabbLS);
    }
    return 0;
}

bool sCollision::ScrCollisionInfoAdjustPosition::isRegistAxisCheckSphere() const {
    return pCollisionParam->isRegistAdjPosAxisSphereCheck();
}

const MtSphere& sCollision::ScrCollisionInfoAdjustPosition::getAxisCheckSphere() {
    return pCollisionParam->getAdjPosCheckAxisSphere();
}

const MtVector3& sCollision::ScrCollisionInfoAdjustPosition::getAxisCheckSphereMoveVector() {
    return pCollisionParam->getAdjPosCheckAxisSphereMoveVector();
}

u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckProgram(const sCollision::SbcInfo& info) {
    const MtSphere* pAxisCheckSphere = getUseAxisCheckSphereWithCheckAllStatus();
    if (pAxisCheckSphere == nullptr) {
        return 0;
    }
    MtTriangle tri;
    info.getTriangle(tri.p0, tri.p1, tri.p2);
    if (info.isHitDynamicSbc()) {
        if (tri.isDegeneracy()) {
            return 0;
        }
        if (info.isHitSbc() && contact.distance < 0.0f) {
            return 0;
        }
    }
    const MtSphere& AxisSphere = *getUseAxisCheckSphere();
    const MtVector3& SphereMoveVec = *getUseAxisCheckSphereMoveVector();
    const MtVector3 SphereMoveVecN = SphereMoveVec.normalize();
    const MtVector3 triNormal = info.getNormal();
    const f32 dirDot = SphereMoveVecN.innerProduct(triNormal);
    const f32 dirDotA = fabsf(dirDot);
    if (dirDot > 0.0f || dirDotA < EPSILON_DETAILS) {
        return 0;
    }
    f32 toiSphere;
    if (!MtCollision::find(AxisSphere, tri, SphereMoveVec, &toiSphere, nullptr, nullptr)) {
        return 0;
    }
    toiSphere /= SphereMoveVec.length();
    u32 ret = 0;
    if (toiSphere < HitAxisNearestToi) {
        HitAxisConvexResult = ret = sCollision::getInstance()->getAdjustContactTypeWithForceAttribute(MODE_AUTO, triNormal, info.getAttribute());
        HitAxisContactPlane.initialize(triNormal, tri.p0);
        HitAxisNearestToi = toiSphere;
        FlgUpdateAxisConvexResult = true;
        infoAxis = info;
    } else if (toiSphere == HitAxisNearestToi) {
        u32 NowResult;
        if (info.isMove()) {
            const MtVector3 triNormalW = triNormal.transformNormal(info.getMatrix());
            NowResult = sCollision::getInstance()->getAdjustContactTypeWithForceAttribute(MODE_AUTO, triNormalW, info.getAttribute());
        } else {
            NowResult = sCollision::getInstance()->getAdjustContactTypeWithForceAttribute(MODE_AUTO, triNormal, info.getAttribute());
        }
        NowResult &= CONTACT_GROUND | CONTACT_SLOPE | CONTACT_WALL | CONTACT_CEILING;
        bool FlgSet = false;
        switch (NowResult) {
        case CONTACT_SLOPE:
            if (HitAxisConvexResult & CONTACT_GROUND) {
                FlgSet = true;
            }
            break;
        case CONTACT_WALL:
            if (HitAxisConvexResult & (CONTACT_GROUND | CONTACT_SLOPE)) {
                FlgSet = true;
            }
            break;
        }
        if (FlgSet) {
            HitAxisConvexResult = ret = NowResult;
            HitAxisContactPlane.initialize(triNormal, tri.p0);
            FlgUpdateAxisConvexResult = true;
            infoAxis = info;
        }
    }
    runSystemAxisLSHitCheckProgram(info);
    return ret;
}

u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckBeforeMoveFunc(MtGeometry* pTraverseGeom, const sCollision::SbcInfo& info) {
    const MtSphere& AxisCheckSphere = pCollisionParam->getAdjPosCheckAxisSphere();
    const MtVector3& AxisCheckSphereMoveVec = pCollisionParam->getAdjPosCheckAxisSphereMoveVector();
    MtSphere& AxisCheckSphereTrans = AxisCheckSphereMv;
    MtVector3& AxisCheckSphereMoveVecTrans = AxisCheckSphereMoveVectorMv;
    const MtMatrix& invmat = *info.pMoveMatrixInverse;
    AxisCheckSphereTrans = AxisCheckSphere.transformPos(invmat);
    const f32 MoveLen = AxisCheckSphereMoveVec.length();
    const MtVector3 MoveVecN = AxisCheckSphereMoveVec.normalize();
    const MtVector3 MoveVecN_Trans = MoveVecN.transformNormal(invmat);
    AxisCheckSphereMoveVecTrans = MoveVecN_Trans * MoveLen;
    pAxisCheckSphereUse = &AxisCheckSphereTrans;
    pAxisCheckSphereMoveVectorUse = &AxisCheckSphereMoveVecTrans;
    if (pTraverseGeom != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeom)->mAABB;
        MtAABB aabbSphere0;
        MtAABB aabbSphere1;
        AxisCheckSphereTrans.getBoundingAABB(aabbSphere0);
        aabbSphere1 = aabbSphere0 + AxisCheckSphereMoveVecTrans;
        aabb.inflate(aabbSphere0);
        aabb.inflate(aabbSphere1);
    }
    return 0;
}

u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckBeforeResetFunc(MtGeometry* pTraverseGeom, const sCollision::SbcInfo& info) {
    const MtSphere& AxisCheckSphere = pCollisionParam->getAdjPosCheckAxisSphere();
    const MtVector3& AxisCheckSphereMoveVec = pCollisionParam->getAdjPosCheckAxisSphereMoveVector();
    pAxisCheckSphereUse = &AxisCheckSphere;
    pAxisCheckSphereMoveVectorUse = &AxisCheckSphereMoveVec;
    if (pTraverseGeom != nullptr) {
        MtAABB& aabb = static_cast<MtGeomAABB*>(pTraverseGeom)->mAABB;
        MtAABB aabbSphere0;
        MtAABB aabbSphere1;
        AxisCheckSphere.getBoundingAABB(aabbSphere0);
        aabbSphere1 = aabbSphere0 + AxisCheckSphereMoveVec;
        aabb.inflate(aabbSphere0);
        aabb.inflate(aabbSphere1);
    }
    return 0;
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisHitCheckForBasicSCR(const MtGeometry& TargetGeometry) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runAxisHitCheckForBasicSCR")
    return {};
}

void sCollision::ScrCollisionInfoAdjustPosition::adjustmentAxisHitResult() {
    if (FlgUpdateAxisConvexResult) {
        if (infoAxis.FlgMove) {
            const MtMatrix HitScrollMatrix = infoAxis.getMatrix();
            MtVector3 triNormalW;
            if (!infoAxis.isHitObject()) {
                triNormalW = infoAxis.getNormalW();
            } else {
                const MtVector3 triNormal = HitAxisContactPlane.getNormal();
                triNormalW = triNormal.transformNormal(HitScrollMatrix).normalize();
            }
            const MtVector3 planePos = HitAxisContactPlane.getDistByVector3() * HitAxisContactPlane.getNormal() * MtVector3::NegativeOne;
            HitAxisConvexResult = sCollision::getInstance()->getAdjustContactTypeWithForceAttribute(MODE_AUTO, triNormalW, infoAxis.getAttribute());
            HitAxisContactPlane.initialize(triNormalW, planePos);
        }
        FlgUpdateAxisConvexResult = false;
    }
    if (FlgUpdateAxisConvexResultSystem) {
        if (infoAxisSystem.FlgMove) {
            const MtMatrix HitScrollMatrix = infoAxisSystem.getMatrix();
            MtVector3 triNormalW;
            if (!infoAxis.isHitObject()) {
                triNormalW = infoAxis.getNormalW();
            } else {
                const MtVector3 triNormal = HitAxisContactPlane.getNormal();
                triNormalW = triNormal.transformNormal(HitScrollMatrix).normalize();
            }
            const MtVector3 planePos = HitAxisContactPlane.getDistByVector3() * HitAxisContactPlane.getNormal() * MtVector3::NegativeOne;
            HitAxisConvexResultLS = sCollision::getInstance()->getAdjustContactTypeWithForceAttribute(MODE_AUTO, triNormalW, infoAxisSystem.getAttribute());
            HitAxisContactPlaneLS.initialize(triNormalW, planePos);
        }
        FlgUpdateAxisConvexResultSystem = false;
    }
}

MtObject* sCollision::ScrCollisionInfoGetAreaPoly::MyDTI::newInstance() const {
    return new (16) sCollision::ScrCollisionInfoGetAreaPoly;
}

sCollision::ScrCollisionInfoGetAreaPoly::ScrCollisionInfoGetAreaPoly(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans, u32 _ArraySize, bool _FlgCullingEnable, const MtVector3& _CullingNormal, f32 _CullingArea) : sCollision::ScrCollisionInfo(_cpos, _cspeed, _pGeomOrg, _pGeomTrans) {
    TriArrayInfo = nullptr;
    TriArray = nullptr;
    ArraySize = _ArraySize;
    NextSetId = 0;
    FlgCullingEnable = _FlgCullingEnable;
    CullingNormal = _CullingNormal;
    CullingArea = _CullingArea;
}

MtObject* sCollision::ScrCollisionInfoOriginal::MyDTI::newInstance() const {
    return new (16) sCollision::ScrCollisionInfoOriginal;
}

sCollision::ScrCollisionInfoOriginal::ScrCollisionInfoOriginal(MtObject* _pCallbackOwnerObj, sCollision::CONTACT_CALLBACK_ORGFUNC _pScrHitCallback, sCollision::CONTACT_CALLBACK_ORGFUNC_PARTS _pScrPartsHitCallback, uintptr _CallbackParam) {
    pCallbackOwnerObj = _pCallbackOwnerObj;
    pScrHitCallback = _pScrHitCallback;
    pScrPartsHitCallback = _pScrPartsHitCallback;
    CallbackParam = _CallbackParam;
}

sCollision::ScrCollisionInfoOriginal::~ScrCollisionInfoOriginal() {
}

u32 sCollision::ScrCollisionInfoOriginal::runCallback(const sCollision::SbcInfo& info, u32 GeometryIndex) {
    return (pCallbackOwnerObj->*pScrHitCallback)(info, CallbackParam, GeometryIndex);
}

void sCollision::ScrCollisionInfoOriginal::runCallbackParts(const sCollision::SbcInfo& info) {
    if (pCallbackOwnerObj == nullptr) {
        return;
    }
    if (pScrPartsHitCallback == static_cast<sCollision::CONTACT_CALLBACK_ORGFUNC_PARTS>(0)) {
        return;
    }
    (pCallbackOwnerObj->*pScrPartsHitCallback)(info, CallbackParam);
}

MtObject* sCollision::ScrCollisionInfoPreTraverse::MyDTI::newInstance() const {
    return new (16u) sCollision::ScrCollisionInfoPreTraverse;
}

sCollision::ScrCollisionInfoPreTraverse::ScrCollisionInfoPreTraverse() {
}

sCollision::ScrCollisionInfoPreTraverse::~ScrCollisionInfoPreTraverse() {
}

MtObject* sCollision::ScrCollisionInfoFind4::MyDTI::newInstance() const {
    return new (16) sCollision::ScrCollisionInfoFind4;
}

sCollision::ScrCollisionInfoFind4::~ScrCollisionInfoFind4() {
}

const MtDTI& sCollision::ScrCollisionInfoBase::getDTI() const {
    return sCollision::ScrCollisionInfoBase::DTI;
}

const MtDTI& sCollision::ScrCollisionInfo::getDTI() const {
    return sCollision::ScrCollisionInfo::DTI;
}

const MtDTI& sCollision::ScrCollisionInfoFind::getDTI() const {
    return sCollision::ScrCollisionInfoFind::DTI;
}

const MtDTI& sCollision::ScrCollisionInfoCastConvex::getDTI() const {
    return sCollision::ScrCollisionInfoCastConvex::DTI;
}

const MtDTI& sCollision::ScrCollisionInfoAdjustPosition::getDTI() const {
    return sCollision::ScrCollisionInfoAdjustPosition::DTI;
}

const MtDTI& sCollision::ScrCollisionInfoGetAreaPoly::getDTI() const {
    return sCollision::ScrCollisionInfoGetAreaPoly::DTI;
}

const MtDTI& sCollision::ScrCollisionInfoOriginal::getDTI() const {
    return sCollision::ScrCollisionInfoOriginal::DTI;
}

const MtDTI& sCollision::ScrCollisionInfoPreTraverse::getDTI() const {
    return sCollision::ScrCollisionInfoPreTraverse::DTI;
}

const MtDTI& sCollision::ScrCollisionInfoFind4::getDTI() const {
    return sCollision::ScrCollisionInfoFind4::DTI;
}

inline sCollision::ScrCollisionInfoBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoBase::MyDTI sCollision::ScrCollisionInfoBase::DTI("sCollision::ScrCollisionInfoBase", &::MtObject::DTI, 320ul, 0u, 0u);

inline sCollision::ScrCollisionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfo::MyDTI sCollision::ScrCollisionInfo::DTI("sCollision::ScrCollisionInfo", &::sCollision::ScrCollisionInfoBase::DTI, 480ul, 0u, 0u);

inline sCollision::ScrCollisionInfoFind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoFind::MyDTI sCollision::ScrCollisionInfoFind::DTI("sCollision::ScrCollisionInfoFind", &::sCollision::ScrCollisionInfo::DTI, 560ul, 0u, 0u);

inline sCollision::ScrCollisionInfoCastConvex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoCastConvex::MyDTI sCollision::ScrCollisionInfoCastConvex::DTI("sCollision::ScrCollisionInfoCastConvex", &::sCollision::ScrCollisionInfoFind::DTI, 624ul, 0u, 0u);

inline sCollision::ScrCollisionInfoAdjustPosition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoAdjustPosition::MyDTI sCollision::ScrCollisionInfoAdjustPosition::DTI("sCollision::ScrCollisionInfoAdjustPosition", &::sCollision::ScrCollisionInfoCastConvex::DTI, 1136ul, 0u, 0u);

inline sCollision::ScrCollisionInfoGetAreaPoly::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoGetAreaPoly::MyDTI sCollision::ScrCollisionInfoGetAreaPoly::DTI("sCollision::ScrCollisionInfoGetAreaPoly", &::sCollision::ScrCollisionInfo::DTI, 640ul, 0u, 0u);

inline sCollision::ScrCollisionInfoOriginal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoOriginal::MyDTI sCollision::ScrCollisionInfoOriginal::DTI("sCollision::ScrCollisionInfoOriginal", &::sCollision::ScrCollisionInfo::DTI, 528ul, 0u, 0u);

inline sCollision::ScrCollisionInfoPreTraverse::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoPreTraverse::MyDTI sCollision::ScrCollisionInfoPreTraverse::DTI("sCollision::ScrCollisionInfoPreTraverse", &::sCollision::ScrCollisionInfo::DTI, 496ul, 0u, 0u);

inline sCollision::ScrCollisionInfoFind4::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoFind4::MyDTI sCollision::ScrCollisionInfoFind4::DTI("sCollision::ScrCollisionInfoFind4", &::sCollision::ScrCollisionInfoBase::DTI, 624ul, 0u, 0u);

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

inline void sCollision::ScrCollisionInfo::getBoundingAABBByOrg(MtAABB& aabb_out, const MtSphere& sphere) {
    const MtVector3 t0 = cpos + cspeed;
    const MtVector3 t1 = cpos + workVec[1];
    const MtVector3 t2 = cpos + workVec[2];
    const MtVector3 t3 = t0 + workVec[1];
    const MtVector3 t4 = t0 + workVec[2];
    aabb_out.minpos = t1.minimize(t3);
    aabb_out.maxpos = t2.maximize(t4);
}

inline void sCollision::ScrCollisionInfo::getBoundingAABBByOrg(MtAABB& aabb_out, const MtCapsule& capsule) {
    const MtVector3 t0 = cpos + capsule.p0;
    const MtVector3 t1 = cpos + capsule.p1;
    const MtVector3 t2 = capsule.p0 + (cpos + cspeed);
    const MtVector3 t3 = capsule.p1 + (cpos + cspeed);
    MtVector3 t4 = t0.minimize(t1);
    MtVector3 t5 = t0.maximize(t1);
    t4 = t4.minimize(t2);
    t5 = t5.maximize(t2);
    aabb_out.minpos = t4.minimize(t3);
    aabb_out.maxpos = t5.maximize(t3);
    aabb_out.minpos -= capsule.r - sCollision::EPSILON;
    aabb_out.maxpos += capsule.r + sCollision::EPSILON;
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

inline void* sCollision::ScrCollisionInfo::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCollision::ScrCollisionInfo::DTI)->memAlloc(sz, align, ::sCollision::ScrCollisionInfo::DTI.::MtDTI::getID());
}

inline sCollision::ScrCollisionInfoAdjustPosition::ScrCollisionInfoAdjustPosition() {
    FlgJumpModeBeforeHitWall = false;
}

inline const MtSphere* sCollision::ScrCollisionInfoAdjustPosition::getUseAxisCheckSphere() const {
    return pAxisCheckSphereUse;
}

inline const MtVector3* sCollision::ScrCollisionInfoAdjustPosition::getUseAxisCheckSphereMoveVector() const {
    return pAxisCheckSphereMoveVectorUse;
}

inline const MtSphere* sCollision::ScrCollisionInfoAdjustPosition::getUseAxisCheckSphereWithCheckAllStatus() const {
    if (!isRegistAxisCheckSphere()) {
        return nullptr;
    }
    return getUseAxisCheckSphere();
}

inline void* sCollision::ScrCollisionInfoAdjustPosition::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCollision::ScrCollisionInfoAdjustPosition::DTI)->memAlloc(sz, align, ::sCollision::ScrCollisionInfoAdjustPosition::DTI.::MtDTI::getID());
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

inline void* sCollision::ScrCollisionInfoFind::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCollision::ScrCollisionInfoFind::DTI)->memAlloc(sz, align, ::sCollision::ScrCollisionInfoFind::DTI.::MtDTI::getID());
}

inline sCollision::ScrCollisionInfoFind4::ScrCollisionInfoFind4() {
    // unproven
}

inline void* sCollision::ScrCollisionInfoFind4::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCollision::ScrCollisionInfoFind4::DTI)->memAlloc(sz, align, ::sCollision::ScrCollisionInfoFind4::DTI.::MtDTI::getID());
}

inline sCollision::ScrCollisionInfoGetAreaPoly::ScrCollisionInfoGetAreaPoly() {
    // unproven
}

inline void* sCollision::ScrCollisionInfoGetAreaPoly::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCollision::ScrCollisionInfoGetAreaPoly::DTI)->memAlloc(sz, align, ::sCollision::ScrCollisionInfoGetAreaPoly::DTI.::MtDTI::getID());
}

inline sCollision::ScrCollisionInfoOriginal::ScrCollisionInfoOriginal() {
    // unproven
}

inline void* sCollision::ScrCollisionInfoOriginal::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCollision::ScrCollisionInfoOriginal::DTI)->memAlloc(sz, align, ::sCollision::ScrCollisionInfoOriginal::DTI.::MtDTI::getID());
}

