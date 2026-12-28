// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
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
#include "nPhysicsThread.h"
#include "rCollision.h"
#include "rCollisionHeightField.h"
#include "sMain.h"
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) u32 sCollision::adjustPosition(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPosition")
    return {};
}

void sCollision::adjustPositionBeforeFunc_Sphere(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param) {
    // workaround
    MyTraverseInfo.initialize(this, param, false);
    if (param.isRegistAdjPosAxisLSCheck()) {
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumSphereWithLS_TriangleFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumSphereWithLS_MoveFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumSphereWithLS_ResetFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCastWithLS);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumSphereWithLS_HeightFieldFunc);
        MyTraverseInfo.setNextCallbackRegist();
    } else if (param.isRegistAdjPosAxisSphereCheck()) {
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumSphereWithSphere_TriangleFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumSphereWithSphere_MoveFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumSphereWithSphere_ResetFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCastWithSphere);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumSphereWithSphere_HeightFieldFunc);
        MyTraverseInfo.setNextCallbackRegist();
    }
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumSphereTriangleFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumSphereMoveFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumSphereResetFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCast);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumSphereHeightFieldFunc);
}

u32 sCollision::adjustPosition(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    sCollision::TraverseInfo MyTraverseInfo;
    adjustPositionBeforeFunc_Capsule(MyTraverseInfo, param);
    const u32 ret = adjustPositionCore(pos, old, capsule, MyTraverseInfo, static_cast<sCollision::CONTACT_CALLBACK_ENUM>(&::sCollision::enumContactPolygonNormal), MtMatrix::Identity);
    return ret;
}

void sCollision::adjustPositionBeforeFunc_Capsule(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param) {
    // workaround
    MyTraverseInfo.initialize(this, param, false);
    if (param.isRegistAdjPosAxisLSCheck()) {
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumCapsuleWithLS_TriangleFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumCapsuleWithLS_MoveFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumCapsuleWithLS_ResetFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCastWithLS);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumCapsuleWithLS_HeightFieldFunc);
        MyTraverseInfo.setNextCallbackRegist();
    } else if (param.isRegistAdjPosAxisSphereCheck()) {
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumCapsuleWithSphere_TriangleFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumCapsuleWithSphere_MoveFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumCapsuleWithSphere_ResetFunc);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCastWithSphere);
        MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumCapsuleWithSphere_HeightFieldFunc);
        MyTraverseInfo.setNextCallbackRegist();
    }
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::enumCapsuleTriangleFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::enumCapsuleMoveFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::enumCapsuleResetFunc);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactCast);
    MyTraverseInfo.mCallbackStack[MyTraverseInfo.mRegistCallbackNum].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::enumCapsuleHeightFieldFunc);
}

__attribute__((weak)) u32 sCollision::adjustPositionCore(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc, const MtMatrix& MatDbgDrawOffset) {
    DDON_STUB("sCollision::adjustPositionCore")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPositionCached(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, sCollision::PreTraverseInfo& TraverseCache, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPositionCached")
    return {};
}

u32 sCollision::adjustPositionCached(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::PreTraverseInfo& TraverseCache, const sCollision::Param& param) {
    setUseMvFuncForDebugDraw(false);
    sCollision::TraverseInfo MyTraverseInfo;
    adjustPositionBeforeFunc_Capsule(MyTraverseInfo, param);
    MyTraverseInfo.registPreTraverseInfo(TraverseCache);
    const u32 ret = adjustPositionCore(pos, old, capsule, MyTraverseInfo, static_cast<sCollision::CONTACT_CALLBACK_ENUM>(&::sCollision::enumContactPolygonCached), MtMatrix::Identity);
    return ret;
}

__attribute__((weak)) u32 sCollision::adjustPosition_mv(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPosition_mv")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPosition_mvCommon(MtVector3& pos, const MtVector3& old, sCollision::ScrCollisionInfoAdjustPosition& MyCollisionInfo, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_MV pResetFuncMv) {
    DDON_STUB("sCollision::adjustPosition_mvCommon")
    return {};
}

u32 sCollision::enumSphereWithLS_TriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumSphereTriangleFunc(info, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckProgram(info);
    } else {
        return retDefault;
    }
}

u32 sCollision::enumSphereWithLS_MoveFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    enumSphereMoveFunc(pGeom, info, CollisionInfo);
    static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckBeforeMoveFunc(pGeom, info);
    return 0;
}

u32 sCollision::enumSphereWithLS_ResetFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    enumSphereResetFunc(pGeom, info, CollisionInfo);
    static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckBeforeResetFunc(pGeom, info);
    return 0;
}

bool sCollision::enumNodeContactCastWithLS(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactCastWithLSCore));
}

u32 sCollision::enumSphereWithLS_HeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumSphereHeightFieldFunc(pCallback, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckProgram(*pCallback->mpSbcInfo);
    } else {
        return retDefault;
    }
}

u32 sCollision::enumSphereWithSphere_TriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumSphereTriangleFunc(info, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckProgram(info);
    } else {
        return retDefault;
    }
}

u32 sCollision::enumSphereWithSphere_MoveFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    enumSphereMoveFunc(pGeom, info, CollisionInfo);
    static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckBeforeMoveFunc(pGeom, info);
    return 0;
}

u32 sCollision::enumSphereWithSphere_ResetFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    enumSphereResetFunc(pGeom, info, CollisionInfo);
    static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckBeforeResetFunc(pGeom, info);
    return 0;
}

bool sCollision::enumNodeContactCastWithSphere(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactCastWithSphereCore));
}

u32 sCollision::enumSphereWithSphere_HeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumSphereHeightFieldFunc(pCallback, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckProgram(*pCallback->mpSbcInfo);
    } else {
        return retDefault;
    }
}

u32 sCollision::enumCapsuleWithLS_TriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumCapsuleTriangleFunc(info, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckProgram(info);
    } else {
        return retDefault;
    }
}

u32 sCollision::enumCapsuleWithLS_MoveFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    enumCapsuleMoveFunc(pGeom, info, CollisionInfo);
    static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckBeforeMoveFunc(pGeom, info);
    return 0;
}

u32 sCollision::enumCapsuleWithLS_ResetFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    enumCapsuleResetFunc(pGeom, info, CollisionInfo);
    static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckBeforeResetFunc(pGeom, info);
    return 0;
}

u32 sCollision::enumCapsuleWithLS_HeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumCapsuleHeightFieldFunc(pCallback, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckProgram(*pCallback->mpSbcInfo);
    } else {
        return retDefault;
    }
}

u32 sCollision::enumCapsuleWithSphere_TriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumCapsuleTriangleFunc(info, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckProgram(info);
    } else {
        return retDefault;
    }
}

u32 sCollision::enumCapsuleWithSphere_MoveFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    enumCapsuleMoveFunc(pGeom, info, CollisionInfo);
    static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckBeforeMoveFunc(pGeom, info);
    return 0;
}

u32 sCollision::enumCapsuleWithSphere_ResetFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    enumCapsuleResetFunc(pGeom, info, CollisionInfo);
    static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckBeforeResetFunc(pGeom, info);
    return 0;
}

u32 sCollision::enumCapsuleWithSphere_HeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumCapsuleHeightFieldFunc(pCallback, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckProgram(*pCallback->mpSbcInfo);
    } else {
        return retDefault;
    }
}

__attribute__((weak)) u32 sCollision::adjustPositionCoreMain(MtVector3& pos, const MtVector3& old, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc, sCollision::ScrCollisionInfoAdjustPosition* pColInfo, const MtMatrix& MatDbgDrawOffset) {
    DDON_STUB("sCollision::adjustPositionCoreMain")
    return {};
}

__attribute__((weak)) u32 sCollision::updateSpeedAdjustPosition(MtVector3& cpos, const MtVector3& LoopStartPos, const MtVector3& BaseStartPos, const MtVector3& BaseEndPos, MtVector3& cspeed, const MtVector3& LoopStartSpeed, const MtVector3& BaseStartSpeed, const MtGeometry* pConvex, const MtVector3& hpos, const MtVector3& hnormal, const sCollision::Param& param, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoAdjustPosition& MyCollisionInfo, u32 HitFlag) {
    DDON_STUB("sCollision::updateSpeedAdjustPosition")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPositionWithConvexCheck(MtVector3& pos, const MtVector3& old, MtGeometry* pConvex, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPositionWithConvexCheck")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPositionCoreWithConvexCheck(MtVector3& pos, const MtVector3& old, MtGeometry* pConvex, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc, const MtMatrix& MatDbgDrawOffset) {
    DDON_STUB("sCollision::adjustPositionCoreWithConvexCheck")
    return {};
}

__attribute__((weak)) void sCollision::repairUpdateSpeedResultStop(MtVector3& cpos, MtVector3& cspeed, const MtVector3& hnormal, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoAdjustPosition& adj_info) {
    DDON_STUB("sCollision::repairUpdateSpeedResultStop")
    /* stub */
}

__attribute__((weak)) u32 sCollision::isSmallSpaceForAdjPos(MtVector3& pos, const MtVector3& old, sCollision::TraverseInfo& MyTraverseInfo, sCollision::ScrCollisionInfoAdjustPosition* pInfo) {
    DDON_STUB("sCollision::isSmallSpaceForAdjPos")
    return {};
}

u32 sCollision::enumContactObjectForAdjustMv(MtGeometry& GeomConvexTraverse, sCollision::TraverseInfo& MyTraverseInfo) {
    MtAABB TraverseAABB;
    GeomConvexTraverse.getBoundingAABB(TraverseAABB);
    const Param& param = MyTraverseInfo.getCollisionParam();
    if (!param.isTargetBasicSCR()) {
        return 0;
    }
    uScrollCollisionGeometry* pTargetGeometry = static_cast<uScrollCollisionGeometry*>(MyTraverseInfo.getWorkPtr(0));
    return MyTraverseInfo.runCallbackFuncBasicScr(&GeomConvexTraverse, *pTargetGeometry);
}

u32 sCollision::enumContactPolygonForAdjustMv(MtGeomConvex& geom, sCollision::TraverseInfo& MyTraverseInfo) {
    u32 ThreadIndex = sMain::getInstance()->getJobThreadIndex();
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
        if (ThreadIndex != 0xffffffff) {
            ThreadIndex += 6;
        } else {
            ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
        }
    }
    const u32 TargetSbcIndex = MyTraverseInfo.mWorkU32[0];
    const u32 TargetPartsIndex = MyTraverseInfo.mWorkU32[1];
    const Param& param = *MyTraverseInfo.mpCollisionParam;
    Sbc* pSbc = static_cast<Sbc*>(mSbcArray[TargetSbcIndex]);
    const Sbc* pHitSkipSbc = static_cast<Sbc*>(param.getHitSkipObject0(1));
    if (pSbc->isTargetSbc(param.type, param.checkGroupBit, param.mpOwnerModel, pHitSkipSbc)) {
        return enumPartsContact2MovingCoreNormal(geom, *pSbc, TargetPartsIndex, MyTraverseInfo, ThreadIndex);
    }
    return 0;
}

bool sCollision::enumNodeContactCastWithLSCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    const bool ret = enumNodeContactCastCore(MyTraverseInfo, info, TargetConvex, CollisionInfo, ScrGeometry, GeometryIndex);
    if (CollisionInfo.getDTI().mID == ScrCollisionInfoAdjustPosition::DTI.mID) {
        ScrCollisionInfoAdjustPosition& MyCollisionInfo = static_cast<ScrCollisionInfoAdjustPosition&>(CollisionInfo);
        MyCollisionInfo.runAxisHitCheckForBasicSCR(TargetConvex);
    }
    return ret;
}

bool sCollision::enumNodeContactCastWithSphereCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    const bool ret = enumNodeContactCastCore(MyTraverseInfo, info, TargetConvex, CollisionInfo, ScrGeometry, GeometryIndex);
    ScrCollisionInfoAdjustPosition& MyCollisionInfo = static_cast<ScrCollisionInfoAdjustPosition&>(CollisionInfo);
    MyCollisionInfo.runAxisHitCheckForBasicSCR(TargetConvex);
    return ret;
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

inline sCollision::ScrCollisionInfoAdjustPosition::ScrCollisionInfoAdjustPosition() {
    FlgJumpModeBeforeHitWall = false;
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

