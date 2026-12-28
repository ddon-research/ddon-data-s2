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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 sCollision::castConvex(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, const sCollision::Param& param) {
    return castConvex(pos, old, sphere, static_cast<sCollision::TriangleInfo*>(nullptr), param);
}

u32 sCollision::castConvex(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    sCollision::TraverseInfo MyTraverseInfo;
    MyTraverseInfo.initialize(this, param, false);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncPairPolygonN = static_cast<CONTACT_CALLBACK_HIT_PAIR_POLYGON>(&sCollision::enumSphereTriangleFuncForPairPolygon);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumSphereTriangleFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumSphereMoveFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumSphereResetFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCast);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumSphereHeightFieldFunc);
    u32 ret = castConvexCore(pos, old, sphere, pTriInfo, param, MyTraverseInfo);
    return ret;
}

void sCollision::castConvexBeforeFunc_Sphere(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param, bool FlgEnableMove) {
    MyTraverseInfo.initialize(this, param, false);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncPairPolygonN = static_cast<sCollision::CONTACT_CALLBACK_HIT_PAIR_POLYGON>(&sCollision::enumSphereTriangleFuncForPairPolygon);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<sCollision::CONTACT_CALLBACK_HIT>(&sCollision::enumSphereTriangleFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<sCollision::CONTACT_CALLBACK_MV>(FlgEnableMove ? &sCollision::enumSphereMoveFunc_mv : &sCollision::enumSphereMoveFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<sCollision::CONTACT_CALLBACK_RESET>(&sCollision::enumSphereResetFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<sCollision::CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCast);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<sCollision::CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumSphereHeightFieldFunc);
}

u32 sCollision::castConvexCached(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, sCollision::PreTraverseInfo& TraverseInfo, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    sCollision::TraverseInfo MyTraverseInfo;
    MyTraverseInfo.initialize(this, param, false);
    MyTraverseInfo.mCallbackStack[0].mpFuncPairPolygonN = static_cast<CONTACT_CALLBACK_HIT_PAIR_POLYGON>(&sCollision::enumSphereTriangleFuncForPairPolygon);
    MyTraverseInfo.mCallbackStack[0].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumSphereTriangleFunc);
    MyTraverseInfo.mCallbackStack[0].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumSphereMoveFunc);
    MyTraverseInfo.mCallbackStack[0].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumSphereResetFunc);
    MyTraverseInfo.mCallbackStack[0].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCast);
    MyTraverseInfo.mCallbackStack[0].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumSphereHeightFieldFunc);
    MyTraverseInfo.registPreTraverseInfo(TraverseInfo);
    MtGeomSphere s(sphere);
    MtGeomSphere sT(sphere);
    sCollision::ScrCollisionInfoCastConvex MyCollisionInfo(old, pos - old, &s, &sT, pTriInfo, 0.01f);
    u32 ret = castConvexCoreMain(pos, old, pTriInfo, param, MyTraverseInfo, MyCollisionInfo, static_cast<CONTACT_CALLBACK_ENUM>(&sCollision::enumContactPolygonCached));
    return ret;
}

u32 sCollision::castConvexCoreMain(MtVector3& pos, const MtVector3& old, sCollision::TriangleInfo* pTriangleInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo, sCollision::ScrCollisionInfoCastConvex& MyCollisionInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc) {
    MyTraverseInfo.registCollisionInfo(MyCollisionInfo);
    MyCollisionInfo.initCastConvexCollisionParam();
    MyCollisionInfo.workVec[0] = MyCollisionInfo.cpos + MyCollisionInfo.cspeed;
    MtGeometry& GeomClone = *getTraverseGeometry(MyCollisionInfo, 1, false);
    (this->*pCheckFunc)(&GeomClone, MyTraverseInfo);
    if (!MyCollisionInfo.contact.bFind) {
        return CONTACT_NONE;
    }
    SbcInfo& info = MyCollisionInfo.info;
    MyTraverseInfo.mpCollisionParam->startCallback(MyCollisionInfo, info);
    const MtMatrix& MoveMatrix = *info.pMoveMatrix;
    MtVector3 hnormal;
    if (info.isMove()) {
        hnormal = MyCollisionInfo.hitNormal.transformNormal(MoveMatrix);
    } else {
        hnormal = MyCollisionInfo.hitNormal;
    }
    if (MyCollisionInfo.contact.toi == 0.0f) {
        pos = old - hnormal * (MyCollisionInfo.contact.distance - EPSILON_HI_LOOSELY);
    } else {
        pos = old + MyCollisionInfo.cspeed * MyCollisionInfo.NearestToi + hnormal * EPSILON_HI_LOOSELY;
    }
    const MtVector3 hplaneNormalL = MyCollisionInfo.hitPlane;
    const MtVector3 hplaneNormalW = info.isMove() ? hplaneNormalL.transformNormal(*info.pMoveMatrix) : hplaneNormalL;
    if (MyCollisionInfo.pTriangleInfo != nullptr) {
        *pTriangleInfo = info;
        if (info.isMove()) {
            const MtVector3 hposW = MyCollisionInfo.hitPos.transform(MoveMatrix);
            pTriangleInfo->hit_pos = hposW;
            pTriangleInfo->hit_normal = hnormal;
            pTriangleInfo->hit_plane.initialize(hplaneNormalW, hposW);
        } else {
            pTriangleInfo->hit_pos = MyCollisionInfo.hitPos;
            pTriangleInfo->hit_normal = hnormal;
            pTriangleInfo->hit_plane = MyCollisionInfo.hitPlane;
        }
        pTriangleInfo->t = MyCollisionInfo.contact.toi;
        pTriangleInfo->depth = -MyCollisionInfo.contact.distance;
    }
    if (info.isHitObject()) {
        return CONTACT_OBJECT | getAdjustContactTypeWithForceAttribute(MODE_AUTO, hplaneNormalW.y, info.getAttribute());
    }
    return getAdjustContactTypeWithForceAttribute(MODE_AUTO, hplaneNormalW.y, info.getAttribute());
}

u32 sCollision::castConvexCore(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo) {
    MtGeomCapsule s(capsule);
    MtGeomCapsule sT(capsule);
    ScrCollisionInfoCastConvex MyCollisionInfo(old, pos - old, &s, &sT, pTriInfo, 0.01f);
    MyCollisionInfo.workVec[3] = capsule.r;
    return castConvexCoreMain(pos, old, pTriInfo, param, MyTraverseInfo, MyCollisionInfo, static_cast<CONTACT_CALLBACK_ENUM>(&sCollision::enumContactPolygonNormal));
}

u32 sCollision::castConvexCached(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::PreTraverseInfo& TraverseInfo, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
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
    MyTraverseInfo.mCallbackStack[0].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumCapsuleTriangleFunc);
    MyTraverseInfo.mCallbackStack[0].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumCapsuleMoveFunc);
    MyTraverseInfo.mCallbackStack[0].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumCapsuleResetFunc);
    MyTraverseInfo.mCallbackStack[0].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCast);
    MyTraverseInfo.mCallbackStack[0].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumCapsuleHeightFieldFunc);
    MyTraverseInfo.mpPreTraverseInfo = &TraverseInfo;
    const u32 ret = castConvexCoreCached(pos, old, capsule, pTriInfo, param, MyTraverseInfo);
    return ret;
}

u32 sCollision::castConvexCoreCached(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo) {
    MtGeomCapsule s(capsule);
    MtGeomCapsule sT(capsule);
    ScrCollisionInfoCastConvex MyCollisionInfo(old, pos - old, &s, &sT, pTriInfo, 0.01f);
    MyCollisionInfo.workVec[3] = capsule.r;
    return castConvexCoreMain(pos, old, pTriInfo, param, MyTraverseInfo, MyCollisionInfo, static_cast<CONTACT_CALLBACK_ENUM>(&sCollision::enumContactPolygonCached));
}

u32 sCollision::castConvexCore(MtVector3& pos, const MtVector3& old, const MtAABB& aabb, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo) {
    MtGeomAABB aabbWork(aabb);
    MtGeomOBB obbWorkT;
    aabb.convertOBB(obbWorkT.mOBB);
    ScrCollisionInfoCastConvex MyCollisionInfo(old, pos - old, &aabbWork, &obbWorkT, pTriInfo, 0.01f);
    return castConvexCoreMain(pos, old, pTriInfo, param, MyTraverseInfo, MyCollisionInfo, static_cast<CONTACT_CALLBACK_ENUM>(&sCollision::enumContactPolygonNormal));
}

__attribute__((weak)) u32 sCollision::castConvexWithConvexCheck(MtVector3& pos, const MtVector3& old, const MtGeometry* pConvex, sCollision::TriangleInfo& triInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::castConvexWithConvexCheck")
    return {};
}

inline u32 sCollision::castConvexCore(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo) {
    // unproven
    MtGeomSphere s(sphere);
    MtGeomSphere sT(sphere);
    ScrCollisionInfoCastConvex MyCollisionInfo(old, pos - old, &s, &sT, pTriInfo, 0.01f);
    enumSphereTriBeforeFunc(sphere, MyCollisionInfo);
    return castConvexCoreMain(pos, old, pTriInfo, param, MyTraverseInfo, MyCollisionInfo, static_cast<CONTACT_CALLBACK_ENUM>(&sCollision::enumContactPolygonNormal));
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

