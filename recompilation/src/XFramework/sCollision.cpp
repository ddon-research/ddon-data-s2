// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "sCollision.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionDefine.h"
#include "../MT/MtCollisionGjk.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionPrimitive3D.h"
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
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cBVHCollision.h"
#include "cColliderParam.h"
#include "cDynamicBVHCollision.h"
#include "cGridCollision.h"
#include "cResource.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "nPhysicsThread.h"
#include "rCollision.h"
#include "rCollisionHeightField.h"
#include "rDynamicSbc.h"
#include "sMain.h"
#include "uDynamicSbc.h"
#include "uGeometry2.h"
#include "uGeometry2Collider.h"
#include "uGeometry2Group.h"
#include "uGeometry2GroupCollider.h"
#include "uGeometry3.h"
#include "uScrollCollisionGeometry.h"
#include "uScrollCollisionGeometryGroupModel.h"
#include "uScrollCollisionGeometryModel.h"
#include "uScrollCollisionSbc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sCollision::getDTI() const {
    return sCollision::DTI;
}

sCollision::sCollision(bool FlgSetDefaultMaterialEnum, sCollision::cSystemInitializeParam* pInitializeParam) {
    DDON_STUB("sCollision::sCollision")
    /* stub */
}

__attribute__((noinline)) sCollision::~sCollision() {
    DDON_STUB("sCollision::~sCollision")
    /* stub */
}

void sCollision::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Show Model", reinterpret_cast<MT_MFUNC>(&::sCollision::getDebugDisp), reinterpret_cast<MT_MFUNC>(&::sCollision::setDebugDisp), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Show Model Triangle", reinterpret_cast<MT_MFUNC>(&::sCollision::getDebugDispTriangle), reinterpret_cast<MT_MFUNC>(&::sCollision::setDebugDispTriangle), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void sCollision::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("sCollision::applyWorldOffset")
    /* stub */
}

void sCollision::reset() {
    unregistResourceAll();
    mCollider.setNodeListBufSize(0u, 0u, 0u);
}

__attribute__((weak)) void sCollision::move() {
    DDON_STUB("sCollision::move")
    /* stub */
}

void sCollision::sync() {
    mCollider.sync();
    mCollider.draw();
}

void sCollision::setup() {
    // Approximate from the ELF
    mbSetup = true;
    mbMove = false;
    mCollider.setup();
    if (mFlgMoveLock) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mSbcObject.setup();
        mSbcSkinMesh.setup();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        mSbcObject.setup();
        mSbcSkinMesh.setup();
    }
}

void sCollision::setEnableMoveLock() {
    mFlgMoveLock = true;
}

bool sCollision::isEnableMoveLock() const {
    return mFlgMoveLock;
}

void sCollision::lockSystem() {
    // Approximate from the ELF
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sCollision::unlockSystem() {
    // Approximate from the ELF
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) bool sCollision::isIntersect(const MtSphere& sphere, const sCollision::Param& param) {
    DDON_STUB("sCollision::isIntersect")
    return {};
}

__attribute__((weak)) bool sCollision::isIntersect(const MtLineSegment& ls, const sCollision::Param& param) {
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
    MyTraverseInfo.mCallbackStack[0].mpFuncPairPolygonN = static_cast<CONTACT_CALLBACK_HIT_PAIR_POLYGON>(&sCollision::testLineFuncForPairPolygon);
    MyTraverseInfo.mCallbackStack[0].mpFuncN = static_cast<CONTACT_CALLBACK_HIT>(&sCollision::testLineSegmentFunc);
    MyTraverseInfo.mCallbackStack[0].mpMoveFuncN = static_cast<CONTACT_CALLBACK_MV>(&sCollision::testLineSegmentMoveFunc);
    MyTraverseInfo.mCallbackStack[0].mpResetFuncN = static_cast<CONTACT_CALLBACK_RESET>(&sCollision::testLineSegmentResetFunc);
    MyTraverseInfo.mCallbackStack[0].mpNodeFunc = reinterpret_cast<CONTACT_CALLBACK_BASIC_SCR>(&sCollision::enumNodeContactIntersect);
    MyTraverseInfo.mCallbackStack[0].mpHeightFieldFunc = static_cast<CONTACT_CALLBACK_HEIGHTFIELD_SCR>(&sCollision::testLineFuncHeightField);
    const bool ret = isIntersectCore(ls, MyTraverseInfo);
    return ret;
}

__attribute__((weak)) bool sCollision::isIntersect(const MtCapsule& capsule, const sCollision::Param& param) {
    DDON_STUB("sCollision::isIntersect")
    return {};
}

__attribute__((weak)) u32 sCollision::findIntersection(const MtLineSegment& ls, const bool both_sides, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::findIntersection")
    return {};
}

__attribute__((weak)) u32 sCollision::findIntersectionCached(const MtLineSegment& ls, sCollision::PreTraverseInfo& TraverseCached, const bool both_sides, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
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

__attribute__((weak)) u32 sCollision::findIntersectionCached(const MtLineSegment& ls, sCollision::TriangleInfo* pHitCache, const bool both_sides, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::findIntersectionCached")
    return {};
}

__attribute__((weak)) u32 sCollision::findIntersection(const MtRayY& rayY, sCollision::TriangleInfo& HirResultOutput, const sCollision::Param& param) {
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

u32 sCollision::castConvex(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, const sCollision::Param& param) {
    return castConvex(pos, old, sphere, static_cast<sCollision::TriangleInfo*>(nullptr), param);
}

__attribute__((weak)) u32 sCollision::castConvex(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::castConvex")
    return {};
}

__attribute__((weak)) u32 sCollision::castConvexCached(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, sCollision::PreTraverseInfo& TraverseInfo, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::castConvexCached")
    return {};
}

__attribute__((weak)) u32 sCollision::castConvexCached(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::PreTraverseInfo& TraverseInfo, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::castConvexCached")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPosition(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPosition")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPosition(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPosition")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPositionCached(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, sCollision::PreTraverseInfo& TraverseCache, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPositionCached")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPositionCached(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::PreTraverseInfo& TraverseCache, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPositionCached")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPosition_mv(MtVector3& pos, const MtVector3& old, const MtSphere& sphere, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPosition_mv")
    return {};
}

__attribute__((weak)) u32 sCollision::getAreaPolygons(MtGeometry& CheckArea, sCollision::GetTriangleInfo* ResultArray, u32 ArrayNum, const sCollision::Param& param) {
    DDON_STUB("sCollision::getAreaPolygons")
    return {};
}

__attribute__((weak)) u32 sCollision::getAreaPolygons(MtGeometry& CheckArea, MtTriangle* ResultArray, u32 ArrayNum, const sCollision::ParamGetPolygons& param) {
    DDON_STUB("sCollision::getAreaPolygons")
    return {};
}

__attribute__((weak)) u32 sCollision::correctTraverse(MtGeometry& PreTraverseConvex, sCollision::PreTraverseInfo& PreTraverseInfoOut, const sCollision::Param& param) {
    DDON_STUB("sCollision::correctTraverse")
    return {};
}

__attribute__((weak)) u32 sCollision::originalScrCollision(const MtGeometry& CheckArea, const sCollision::Param& param, MtObject* pCallbackOwnerObj, sCollision::CONTACT_CALLBACK_ORGFUNC ScrHitCallback, uintptr CallbackParam) {
    DDON_STUB("sCollision::originalScrCollision")
    return {};
}

__attribute__((weak)) u32 sCollision::originalScrCollision(const MtGeometry& CheckArea, const sCollision::Param& param, MtObject* pCallbackOwnerObj, sCollision::CONTACT_CALLBACK_ORGFUNC ScrHitCallback, sCollision::CONTACT_CALLBACK_ORGFUNC_PARTS ScrPartsHitCallback, uintptr CallbackParam) {
    DDON_STUB("sCollision::originalScrCollision")
    return {};
}

__attribute__((weak)) u32 sCollision::repairConvexSinkIn(MtVector3& pos, const MtSphere& sphere, const MtVector3& UnTargetPolygonDir, const sCollision::Param& param) {
    DDON_STUB("sCollision::repairConvexSinkIn")
    return {};
}

__attribute__((weak)) u32 sCollision::repairConvexSinkIn(MtVector3& pos, const MtCapsule& capsule, const MtVector3& UnTargetPolygonDir, const sCollision::Param& param) {
    DDON_STUB("sCollision::repairConvexSinkIn")
    return {};
}

__attribute__((weak)) sCollision::SBC_HANDLE sCollision::registResource(rCollision* pResource, u32 type, u8 group, bool FlgForceRegist, bool FlgEnableMove) {
    return mSbcArray.registResource(pResource, type, group, FlgForceRegist, FlgEnableMove);
}

sCollision::cSbcSkinMesh::cRegisterInfo* sCollision::registResource(uDynamicSbc& DynamicSbc) {
    return mSbcSkinMesh.registerUnit(DynamicSbc);
}

sCollision::SbcObject::cRegisterInfo* sCollision::registerScrollCollisionNode(uScrollCollisionGeometry& node) {
    return mSbcObject.reserveRegisterNode(node);
}

__attribute__((weak)) void sCollision::reserveRegistResource(rCollision* pResource, sCollision::SBC_HANDLE& OutputSbcHandle, u32 type, u8 group) {
    DDON_STUB("sCollision::reserveRegistResource")
    /* stub */
}

__attribute__((weak)) void sCollision::unregistResourceFromIndex(u32 index) {
    DDON_STUB("sCollision::unregistResourceFromIndex")
    /* stub */
}

void sCollision::unregistResource(sCollision::SBC_HANDLE SbcHandle) {
    // Approximate from the ELF
    if (SbcHandle < getSbcSize()) {
        MtObject* t0 = mSbcArray.mpArray[SbcHandle];
        if (t0 != nullptr) {
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 48);
            if (t1 != 0) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 48) = t1 - 1u;
                if ((t1 - 1u) == 0) {
                    static_cast<sCollision::Sbc*>(t0)->releaseAllDynamicData();
                    if (mIsDeleteSbc_OnUnregistResource) {
                        delete t0;
                        mSbcArray.mpArray[SbcHandle] = nullptr;
                    }
                }
            } else {
                static_cast<sCollision::Sbc*>(t0)->releaseAllDynamicData();
                if (mIsDeleteSbc_OnUnregistResource) {
                    delete t0;
                    mSbcArray.mpArray[SbcHandle] = nullptr;
                }
            }
        }
    }
}

void sCollision::unregistResource(sCollision::cSbcSkinMesh::cRegisterInfo& DynamicSbcRegisterInfo) {
    mSbcSkinMesh.unregisterUnit(DynamicSbcRegisterInfo);
}

__attribute__((weak)) void sCollision::unregistResourceAll() {
    DDON_STUB("sCollision::unregistResourceAll")
    /* stub */
}

__attribute__((weak)) void sCollision::reserveUnregistResource(sCollision::SBC_HANDLE handle) {
    DDON_STUB("sCollision::reserveUnregistResource")
    /* stub */
}

__attribute__((weak)) rCollision* sCollision::getResource(u32 index) {
    DDON_STUB("sCollision::getResource")
    return nullptr;
}

__attribute__((weak)) rCollision* sCollision::getResourceFromHandle(sCollision::SBC_HANDLE SbcHandle) {
    DDON_STUB("sCollision::getResourceFromHandle")
    return nullptr;
}

__attribute__((weak)) rCollision* sCollision::getDataFromHandle(sCollision::SBC_HANDLE SbcHandle) {
    DDON_STUB("sCollision::getDataFromHandle")
    return nullptr;
}

__attribute__((weak)) void sCollision::setSlopeDegree(f32 deg) {
    DDON_STUB("sCollision::setSlopeDegree")
    /* stub */
}

void sCollision::setWallDegree(f32 deg) {
    mWallDegree = deg;
    mWallSin = _FSin(0.017453294f * (90.0f - deg), 0u, 0);
    if (mSlopeDegree > mWallDegree) {
        setSlopeDegree(deg);
    }
}

void sCollision::setCeilingDegree(f32 deg) {
    mCeilingDegree = deg;
    mCeilingSin = _FSin(0.017453294f * deg, 0u, 0);
}

void sCollision::setActive(sCollision::SBC_HANDLE SbcHandle, bool bActive) {
    // Approximate from the ELF
    if (SbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (SbcHandle < mSbcArray.mLength) {
        if (mSbcArray.mpArray[SbcHandle] != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mSbcArray.mpArray[SbcHandle]) + 9) = static_cast<unsigned char>(bActive);
        }
    }
}

bool sCollision::getActive(sCollision::SBC_HANDLE SbcHandle) {
    // Approximate from the ELF
    if (SbcHandle != 0xFFFFFFFFu) {
        if (SbcHandle < mSbcArray.mLength) {
            if (mSbcArray.mpArray[SbcHandle] != nullptr) {
                return (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mSbcArray.mpArray[SbcHandle]) + 9)) != 0;
            }
        }
    }
    return false;
}

void sCollision::setType(sCollision::SBC_HANDLE SbcHandle, u32 NewType) {
    // Approximate from the ELF
    if (SbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (SbcHandle < mSbcArray.mLength) {
        if (mSbcArray.mpArray[SbcHandle] != nullptr) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mSbcArray.mpArray[SbcHandle]) + 24) = NewType;
        }
    }
}

u32 sCollision::getType(sCollision::SBC_HANDLE SbcHandle) {
    // Approximate from the ELF
    if (SbcHandle != 0xFFFFFFFFu) {
        if (SbcHandle < mSbcArray.mLength) {
            if (mSbcArray.mpArray[SbcHandle] != nullptr) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mSbcArray.mpArray[SbcHandle]) + 24);
            }
        }
    }
    return 0;
}

bool sCollision::getPartsActive(sCollision::SBC_HANDLE TargetSbcHandle, u32 TargetPartsIndex) {
    // Approximate from the ELF
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
                return (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 144)) + (static_cast<unsigned long>(TargetPartsIndex) * 120)) + 24)) != 0;
            }
        }
    }
    return false;
}

void sCollision::setPartsActive(sCollision::SBC_HANDLE TargetSbcHandle, u32 TargetPartsIndex, bool FlagNextActive) {
    // Approximate from the ELF
    if (TargetSbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (TargetSbcHandle < mSbcArray.mLength) {
        if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
            if (TargetPartsIndex < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 152))) {
                if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 144)) + (static_cast<unsigned long>(TargetPartsIndex) * 120)) != 0) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 144)) + (static_cast<unsigned long>(TargetPartsIndex) * 120)) + 24) = static_cast<unsigned char>(FlagNextActive);
                }
            }
        }
    }
}

__attribute__((weak)) void sCollision::setPartsActiveID(sCollision::SBC_HANDLE TargetSbcHandle, u32 TargetResourcePartsID, bool FlagNextActive) {
    DDON_STUB("sCollision::setPartsActiveID")
    /* stub */
}

void sCollision::setPartsActiveByIndex(u32 TargetSbcIndex, u32 TargetPartsIndex, bool FlagNextActive) {
    // Approximate from the ELF
    if (TargetSbcIndex == 0xFFFFFFFFu) {
        return;
    }
    if (TargetSbcIndex < mSbcArray.mLength) {
        if (mSbcArray.mpArray[TargetSbcIndex] != nullptr) {
            if (TargetPartsIndex < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcIndex]) + 152))) {
                if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcIndex]) + 144)) + (static_cast<unsigned long>(TargetPartsIndex) * 120)) != 0) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcIndex]) + 144)) + (static_cast<unsigned long>(TargetPartsIndex) * 120)) + 24) = static_cast<unsigned char>(FlagNextActive);
                }
            }
        }
    }
}

__attribute__((weak)) bool sCollision::setMatrixByIndexWithIndex(u32 SbcIndex, u32 PartsIndex, MtMatrix* pmat, bool reset) {
    DDON_STUB("sCollision::setMatrixByIndexWithIndex")
    return {};
}

bool sCollision::setMatrixAll(sCollision::SBC_HANDLE SbcHandle, MtMatrix* pmat, bool reset) {
    return setMatrixAllByIndex(SbcHandle, pmat, reset);
}

__attribute__((weak)) bool sCollision::setMatrixAllByIndex(u32 SbcIndex, MtMatrix* pmat, bool reset) {
    DDON_STUB("sCollision::setMatrixAllByIndex")
    return {};
}

__attribute__((weak)) bool sCollision::reserveMatrixById(sCollision::SBC_HANDLE SbcHandle, u32 PartsID, const MtMatrix& MoveMat, bool reset) {
    DDON_STUB("sCollision::reserveMatrixById")
    return {};
}

__attribute__((weak)) bool sCollision::reserveMatrixByIdRotTransQt(sCollision::SBC_HANDLE SbcHandle, u32 PartsID, const MtVector3& trans, const MtQuaternion& qt, bool reset) {
    DDON_STUB("sCollision::reserveMatrixByIdRotTransQt")
    return {};
}

__attribute__((weak)) bool sCollision::reserveMatrixByIndexWithIndex(u32 SbcIndex, u32 PartsIndex, const MtMatrix& MoveMat, bool reset) {
    DDON_STUB("sCollision::reserveMatrixByIndexWithIndex")
    return {};
}

bool sCollision::reserveMatrixByIndexWithIndexRotTransQt(u32 SbcIndex, u32 PartsIndex, const MtVector3& trans, const MtQuaternion& qt, bool reset) {
    MtMatrix mat;
    mat.m[0].x = 1.0f - ((qt.y * (qt.y + qt.y)) + (qt.z * (qt.z + qt.z)));
    mat.m[0].y = (qt.x * (qt.y + qt.y)) + (qt.w * (qt.z + qt.z));
    mat.m[0].z = (qt.x * (qt.z + qt.z)) - (qt.w * (qt.y + qt.y));
    mat.m[0].w = 0.0f;
    mat.m[1].x = (qt.x * (qt.y + qt.y)) - (qt.w * (qt.z + qt.z));
    mat.m[1].y = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.z * (qt.z + qt.z)));
    mat.m[1].z = (qt.y * (qt.z + qt.z)) + (qt.w * (qt.x + qt.x));
    mat.m[1].w = 0.0f;
    mat.m[2].x = (qt.x * (qt.z + qt.z)) + (qt.w * (qt.y + qt.y));
    mat.m[2].y = (qt.y * (qt.z + qt.z)) - (qt.w * (qt.x + qt.x));
    mat.m[2].z = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.y * (qt.y + qt.y)));
    mat.m[2].w = 0.0f;
    mat.m[3].x = trans.x;
    mat.m[3].y = trans.y;
    mat.m[3].z = trans.z;
    mat.m[3].w = 1.0f;
    return reserveMatrixByIndexWithIndex(SbcIndex, PartsIndex, mat, reset);
}

bool sCollision::reserveMatrixAll(sCollision::SBC_HANDLE SbcHandle, const MtMatrix& MoveMat, bool reset) {
    return reserveMatrixAllByIndex(SbcHandle, MoveMat, reset);
}

bool sCollision::reserveMatrixAllRotTransQt(sCollision::SBC_HANDLE SbcHandle, const MtVector3& trans, const MtQuaternion& qt, bool reset) {
    MtMatrix SetMat;
    SetMat.m[0].x = 1.0f - ((qt.y * (qt.y + qt.y)) + (qt.z * (qt.z + qt.z)));
    SetMat.m[0].y = (qt.x * (qt.y + qt.y)) + (qt.w * (qt.z + qt.z));
    SetMat.m[0].z = (qt.x * (qt.z + qt.z)) - (qt.w * (qt.y + qt.y));
    SetMat.m[0].w = 0.0f;
    SetMat.m[1].x = (qt.x * (qt.y + qt.y)) - (qt.w * (qt.z + qt.z));
    SetMat.m[1].y = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.z * (qt.z + qt.z)));
    SetMat.m[1].z = (qt.y * (qt.z + qt.z)) + (qt.w * (qt.x + qt.x));
    SetMat.m[1].w = 0.0f;
    SetMat.m[2].x = (qt.x * (qt.z + qt.z)) + (qt.w * (qt.y + qt.y));
    SetMat.m[2].y = (qt.y * (qt.z + qt.z)) - (qt.w * (qt.x + qt.x));
    SetMat.m[2].z = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.y * (qt.y + qt.y)));
    SetMat.m[2].w = 0.0f;
    SetMat.m[3].x = trans.x;
    SetMat.m[3].y = trans.y;
    SetMat.m[3].z = trans.z;
    SetMat.m[3].w = 1.0f;
    return reserveMatrixAllByIndex(SbcHandle, SetMat, reset);
}

__attribute__((weak)) bool sCollision::reserveMatrixAllByIndex(u32 SbcIndex, const MtMatrix& MoveMat, bool reset) {
    DDON_STUB("sCollision::reserveMatrixAllByIndex")
    return {};
}

bool sCollision::reserveResetMatrixById(sCollision::SBC_HANDLE handle, u32 PartsID) {
    return reserveResetMatrixByIdWithIndex(handle, PartsID);
}

__attribute__((weak)) bool sCollision::reserveResetMatrixByIdWithIndex(u32 SbcIndex, u32 PartsID) {
    DDON_STUB("sCollision::reserveResetMatrixByIdWithIndex")
    return {};
}

__attribute__((weak)) bool sCollision::reserveResetMatrixByIndexWithIndex(u32 SbcIndex, u32 PartsIndex) {
    DDON_STUB("sCollision::reserveResetMatrixByIndexWithIndex")
    return {};
}

bool sCollision::reserveResetMatrixAll(sCollision::SBC_HANDLE SbcHandle) {
    return reserveResetMatrixAllByIndex(SbcHandle);
}

__attribute__((weak)) bool sCollision::reserveResetMatrixAllByIndex(u32 SbcIndex) {
    DDON_STUB("sCollision::reserveResetMatrixAllByIndex")
    return {};
}

__attribute__((weak)) bool sCollision::getMatrixById(sCollision::SBC_HANDLE SbcHandle, u32 id, MtMatrix* pOutputMatrix) {
    DDON_STUB("sCollision::getMatrixById")
    return {};
}

__attribute__((weak)) u32 sCollision::getSbcSize() {
    return mSbcArray.mLength;
}

__attribute__((weak)) void sCollision::setSbcOwnerFromHandle(MtObject* pOwnerObj, sCollision::SBC_HANDLE handle) {
    DDON_STUB("sCollision::setSbcOwnerFromHandle")
    /* stub */
}

void sCollision::setSbcActiveFromHandle(bool FlgNextActiveSetting, sCollision::SBC_HANDLE TargetSbcHandle) {
    // Approximate from the ELF
    if (TargetSbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (TargetSbcHandle < mSbcArray.mLength) {
        if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 9) = static_cast<unsigned char>(FlgNextActiveSetting);
        }
    }
}

bool sCollision::isSbcActiveFromHandle(sCollision::SBC_HANDLE TargetSbcHandle) {
    // Approximate from the ELF
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
                return (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 9)) != 0;
            }
        }
    }
    return false;
}

u32 sCollision::getSbcTypeFromHandle(sCollision::SBC_HANDLE TargetSbcHandle) {
    // Approximate from the ELF
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 24);
            }
        }
    }
    return 0;
}

void sCollision::setSbcGroupByBitFromHandle(u32 NewFilterGroupBit, sCollision::SBC_HANDLE TargetSbcHandle) {
    if (TargetSbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (TargetSbcHandle < mSbcArray.mLength) {
        if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
            static_cast<sCollision::Sbc*>(mSbcArray.mpArray[TargetSbcHandle])->setGroupByBit(NewFilterGroupBit);
        }
    }
}

u32 sCollision::getSbcGroupByBitFromHandle(sCollision::SBC_HANDLE TargetSbcHandle) {
    // Approximate from the ELF
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 28);
            }
        }
    }
    return 0;
}

u32 sCollision::getSbcGroupByIndexFromHandle(sCollision::SBC_HANDLE TargetSbcHandle) {
    // Approximate from the ELF
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
                return *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcHandle]) + 32);
            }
        }
    }
    return 0;
}

bool sCollision::isTargetPolygon(u32 TargetPolygonAttribute, const rCollision::MaterialInfo& RSbcPolygonMaterial, u32 scr_type) {
    // Approximate from the ELF
    if ((TargetPolygonAttribute & 0x40000000u) != 0) {
        if ((RSbcPolygonMaterial.attribute & 0x40000000u) != 0) {
            if (((TargetPolygonAttribute & RSbcPolygonMaterial.attribute) & 0x3FFFFFFFu) == 0) {
                return false;
            }
        } else {
            if (((TargetPolygonAttribute & RSbcPolygonMaterial.attribute) & 0x3FFFFFFFu) != 0) {
                return false;
            }
        }
        return true;
    } else {
        if ((RSbcPolygonMaterial.attribute & 0x40000000u) != 0) {
            if (((TargetPolygonAttribute & RSbcPolygonMaterial.attribute) & 0x3FFFFFFFu) != 0) {
                return false;
            } else {
                return true;
            }
        } else {
            if (((TargetPolygonAttribute & RSbcPolygonMaterial.attribute) & 0x3FFFFFFFu) != 0) {
                return true;
            } else {
                return false;
            }
        }
    }
}

sCollision::cSbcHeightField::cHeightField* sCollision::getSbcHeightFieldByIndex(u32 SbcHeightFieldIndex) {
    return mSbcHeightField.getArrayElementByIndex(SbcHeightFieldIndex);
}

sCollision::cSbcHeightField::cHeightField* sCollision::getSbcHeightFieldByHandle(sCollision::SBC_HANDLE_HF SbcHeightFieldHandle) {
    return mSbcHeightField.getArrayElementByHandle(SbcHeightFieldHandle);
}

u32 sCollision::getSbcHeightFieldNum() {
    return static_cast<const sCollision::cSbcHeightField&>(mSbcHeightField).getArrayLength();
}

MtColor sCollision::getDrawColorTriangleEdge(rCollision* pRSbc, const rCollision::PartsInfo* pRPartsInfo, const rCollision::Triangle* pTriangle) {
    MtColor result;
    result.rgba = MtColor::Gray.rgba;
    return result;
}

MtColor sCollision::getDrawColorTriangleFill(rCollision* pRSbc, const rCollision::PartsInfo* pRPartsInfo, const rCollision::Triangle* pTriangle) {
    MtColor result;
    result.rgba = 0x3FFFFFFF;
    return result;
}

__attribute__((weak)) void sCollision::setDebugDisp(bool bDisp) {
}

__attribute__((weak)) void sCollision::setDebugDispTriangle(bool bDisp) {
}

bool sCollision::getDebugDisp() {
    return false;
}

bool sCollision::getDebugDispTriangle() {
    return false;
}

__attribute__((weak)) bool sCollision::isRegistMoveSCR(u32 TargetGroupBit) {
    DDON_STUB("sCollision::isRegistMoveSCR")
    return {};
}

__attribute__((weak)) u32 sCollision::isEnableMoveScr(const MtGeomAABB& CheckAreaAABB, const sCollision::Param& param) {
    DDON_STUB("sCollision::isEnableMoveScr")
    return {};
}

__attribute__((weak)) u32 sCollision::callbackDBVT_EnableAllMoveScrAABB(MtGeometry& TraverseGeometry, MtObject* pLeaf, const void* pUserPtr) {
    DDON_STUB("sCollision::callbackDBVT_EnableAllMoveScrAABB")
    return {};
}

__attribute__((weak)) u32 sCollision::callbackDBVT_EnableMoveScrAABB(MtGeometry& TraverseGeometry, MtObject* pLeaf, const void* pUserPtr) {
    DDON_STUB("sCollision::callbackDBVT_EnableMoveScrAABB")
    return {};
}

__attribute__((weak)) u32 sCollision::callbackDBVT_EnableBasicScrAABB(MtGeometry& TraverseGeometry, MtObject* pLeaf, const void* pUserPtr) {
    DDON_STUB("sCollision::callbackDBVT_EnableBasicScrAABB")
    return {};
}

__attribute__((weak)) MtGeomConvex* sCollision::getCloneGeometry(const MtGeometry& SrcGeom, u32 CopyItemIndex, const MtVector3& Offset) {
    DDON_STUB("sCollision::getCloneGeometry")
    return nullptr;
}

__attribute__((weak)) MtGeomConvex* sCollision::getTraverseGeometry(sCollision::ScrCollisionInfo& SrcInfo, u32 CopyItemIndex, bool FlgAxisUse) {
    DDON_STUB("sCollision::getTraverseGeometry")
    return nullptr;
}

__attribute__((weak)) u32 sCollision::enumContactPolygon(MtAABB& aabb, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::enumContactPolygon")
    return {};
}

u32 sCollision::enumContactPolygonNormal(MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo) {
    return this->sCollision::enumContactPolygonCore<false>(pTraverseGeometry, MyTraverseInfo);
}

u32 sCollision::enumContactPolygonHitEnd(MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo) {
    return this->sCollision::enumContactPolygonCore<true>(pTraverseGeometry, MyTraverseInfo);
}

__attribute__((weak)) u32 sCollision::enumContactPolygonCached(MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::enumContactPolygonCached")
    return {};
}

__attribute__((weak)) u32 sCollision::enumContactPolygonOneCached(MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::enumContactPolygonOneCached")
    return {};
}

u32 sCollision::enumSbcContactCallbackNormal(MtGeometry* pTraverseGeometry, MtObject* pSbc, void* pUserPtr) {
    return this->sCollision::enumSbcContactCallback<false>(pTraverseGeometry, pSbc, pUserPtr);
}

u32 sCollision::enumSbcContactCallbackOneHitEnd(MtGeometry* pTraverseGeometry, MtObject* pSbc, void* pUserPtr) {
    return this->sCollision::enumSbcContactCallback<true>(pTraverseGeometry, pSbc, pUserPtr);
}

u32 sCollision::enumPartsContact2MovingCoreNormal(MtGeomConvex& geom, sCollision::Sbc& sbc, u32 PartsID, sCollision::TraverseInfo& MyTraverseInfo, u32 ThreadIndex) {
    // Approximate from the ELF
    if (static_cast<int>(geom.mType) <= 20) {
        switch (geom.mType - 2u) {
            case 0:
            {
                return this->sCollision::enumPartsContact2MovingCore<false, 2>(geom, sbc, PartsID, MyTraverseInfo, ThreadIndex);
            }
            case 1:
            {
                return this->sCollision::enumPartsContact2MovingCore<false, 3>(geom, sbc, PartsID, MyTraverseInfo, ThreadIndex);
            }
            case 3:
            {
                return this->sCollision::enumPartsContact2MovingCore<false, 5>(geom, sbc, PartsID, MyTraverseInfo, ThreadIndex);
            }
            case 4:
            {
                return this->sCollision::enumPartsContact2MovingCore<false, 6>(geom, sbc, PartsID, MyTraverseInfo, ThreadIndex);
            }
            case 5:
            {
                return this->sCollision::enumPartsContact2MovingCore<false, 7>(geom, sbc, PartsID, MyTraverseInfo, ThreadIndex);
            }
            case 6:
            {
                return this->sCollision::enumPartsContact2MovingCore<false, 8>(geom, sbc, PartsID, MyTraverseInfo, ThreadIndex);
            }
            default:
            {
                return 0;
            }
        }
    } else {
        if (geom.mType == 21) {
            return this->sCollision::enumPartsContact2MovingCore<false, 21>(geom, sbc, PartsID, MyTraverseInfo, ThreadIndex);
        } else {
            return 0;
        }
    }
}

__attribute__((weak)) u32 sCollision::enumContactScrObject(MtGeometry& DefaultTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, u32 ThreadIndex) {
    DDON_STUB("sCollision::enumContactScrObject")
    return {};
}

__attribute__((weak)) u32 sCollision::callbackSbcObject(const MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    DDON_STUB("sCollision::callbackSbcObject")
    return {};
}

__attribute__((weak)) u32 sCollision::enumHeightFieldContact(MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, u32 ThreadIndex) {
    DDON_STUB("sCollision::enumHeightFieldContact")
    return {};
}

u32 sCollision::callbackHeightFieldContact(u32 x, u32 z, u32 LeafID, uintptr UserParam, uintptr SystemParam) {
    return callbackHeightFieldContactCore(x, z, LeafID, UserParam, SystemParam, true);
}

__attribute__((weak)) u32 sCollision::callbackHeightFieldContactCore(u32 x, u32 z, u32 LeafID, uintptr UserParam, uintptr SystemParam, bool FlgEnableRefCountCheck) {
    DDON_STUB("sCollision::callbackHeightFieldContactCore")
    return {};
}

__attribute__((weak)) u32 sCollision::enumDynamicSbcContactCallback(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    DDON_STUB("sCollision::enumDynamicSbcContactCallback")
    return {};
}

u32 sCollision::callbackBvhParts(uintptr SendDataPtr, u32 PartsIndex, uintptr SystemParam) {
    return callbackBvhPartsCore(SendDataPtr, PartsIndex, SystemParam, false);
}

u32 sCollision::callbackBvhPartsOnce(uintptr SendDataPtr, u32 PartsIndex, uintptr SystemParam) {
    return callbackBvhPartsCore(SendDataPtr, PartsIndex, SystemParam, true);
}

__attribute__((weak)) u32 sCollision::callbackBvhPartsCore(uintptr SendDataPtr, u32 PartsIndex, uintptr SystemParam, bool FlgOneHitEnd) {
    DDON_STUB("sCollision::callbackBvhPartsCore")
    return {};
}

u32 sCollision::callbackSbcBvhTriangle(uintptr SendUPTR, u32 HitLeafIndex, uintptr SystemParam) {
    // Approximate from the ELF
    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(SendUPTR) + 400);
    unsigned short t1 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(((static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16)) * 96) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 12)]) + 136)) + 216))) + 56)) * 10) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 12)]) + 136)) + 232))) + (static_cast<unsigned long>(HitLeafIndex) * 10)) + 8);
    unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 12)]) + 136)) + 224);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 88) = (static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 72)) + 72)) * 16) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 12)]) + 136)) + 248));
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 20) = HitLeafIndex;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 96) = (static_cast<long>(t1) * 32) + t2;
    if (callbackSbcBvhTriangleCore_CommonAttributeCheck(SendUPTR, HitLeafIndex, SystemParam, true)) {
        return callbackSbcBvhTriangleCore_HitCheck(SendUPTR, HitLeafIndex, SystemParam, true);
    } else {
        return 0;
    }
}

__attribute__((weak)) bool sCollision::callbackSbcBvhTriangleCore_CommonAttributeCheck(uintptr SendUPTR, u32 HitLeafIndex, uintptr SystemParam, bool FlgEnableSystemCheck) {
    DDON_STUB("sCollision::callbackSbcBvhTriangleCore_CommonAttributeCheck")
    return {};
}

__attribute__((weak)) u32 sCollision::callbackSbcBvhTriangleCore_HitCheck(uintptr SendUPTR, u32 HitLeafIndex, uintptr SystemParam, bool FlgEnableSystemCheck) {
    DDON_STUB("sCollision::callbackSbcBvhTriangleCore_HitCheck")
    return {};
}

__attribute__((weak)) u32 sCollision::callbackBvhDynamicSbc(uintptr SendDataPtr, u32 TriNo, uintptr SystemParam) {
    DDON_STUB("sCollision::callbackBvhDynamicSbc")
    return {};
}

__attribute__((weak)) u32 sCollision::callbackDBVTMvScrAll(const MtGeometry& TraverseGeometry, sCollision::Sbc* pTargetSbc, sCollision::TraverseInfo* pMyTraverseInfo) {
    DDON_STUB("sCollision::callbackDBVTMvScrAll")
    return {};
}

__attribute__((weak)) u32 sCollision::callbackDBVTMvScrParts(const MtGeometry& TraverseGeometry, sCollision::Sbc::Parts* pSbcParts, sCollision::PartsContactParam* pContactParam) {
    DDON_STUB("sCollision::callbackDBVTMvScrParts")
    return {};
}

__attribute__((weak)) u32 sCollision::findLoosely(const MtLineSegment& ls, const MtTriangle& tri, const MtVector3& triNormal, f32& t, MtContact& contact) {
    DDON_STUB("sCollision::findLoosely")
    return {};
}

__attribute__((weak)) bool sCollision::castLineSegmentForPairPolygon(const MtLineSegment& ls, const MtVector3& dir, const MtVector3& dirN, const bool FlgBothSide, const f32 BeforeNearestToi, const MtVector4& BeforeNearestToi4, sCollision::SbcInfo& info, MtVector3& hpos, MtTriangle& HitTriangle, f32& t) {
    DDON_STUB("sCollision::castLineSegmentForPairPolygon")
    return {};
}

__attribute__((weak)) bool sCollision::castSphere(const MtSphere& s, const MtVector3& speed, const MtTriangle& tri, const MtVector3& triNormal, bool& EdgeHit, MtContact* pContact, const bool FlgEnableEdge0, const bool FlgEnableEdge1, const bool FlgEnableEdge2) {
    DDON_STUB("sCollision::castSphere")
    return {};
}

__attribute__((weak)) bool sCollision::castSphereForPairPolygon(sCollision::SbcInfo& info, const MtVector3& cpos, const MtVector3& cspeed, const MtSphere& sphere_local, const sCollision::Param& param, MtContact& contact, bool& FlgEdgeHit, MtTriangle& HitTriangle_out, f32& distOut_SphereCenter_to_Plane) {
    DDON_STUB("sCollision::castSphereForPairPolygon")
    return {};
}

__attribute__((weak)) bool sCollision::findLocal(const MtCapsule& capsule, const MtTriangle& Triangle, const MtVector3& triNormal, const MtVector3& v0, f32 NowToi, f32* pCap_t, MtContact* pContact, bool& EdgeHit, const bool FlgEdgeEnable0, const bool FlgEdgeEnable1, const bool FlgEdgeEnable2) {
    DDON_STUB("sCollision::findLocal")
    return {};
}

__attribute__((weak)) bool sCollision::isIntersectCore(const MtSphere& sphere, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::isIntersectCore")
    return {};
}

__attribute__((weak)) u32 sCollision::testSphereFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testSphereFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::testSphereMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testSphereMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::testSphereResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testSphereResetFunc")
    return {};
}

__attribute__((weak)) bool sCollision::isIntersectCore(const MtLineSegment& ls, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::isIntersectCore")
    return {};
}

__attribute__((weak)) u32 sCollision::testLineFuncForPairPolygon(sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testLineFuncForPairPolygon")
    return {};
}

__attribute__((weak)) u32 sCollision::testLineSegmentFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testLineSegmentFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::testLineSegmentMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testLineSegmentMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::testLineSegmentResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testLineSegmentResetFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::testLineFuncHeightField(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testLineFuncHeightField")
    return {};
}

__attribute__((weak)) bool sCollision::isIntersectCore(const MtCapsule& capsule, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::isIntersectCore")
    return {};
}

__attribute__((weak)) u32 sCollision::testCapsuleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testCapsuleFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::testCapsuleMoveFunc(MtGeometry* pGeom, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testCapsuleMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::testCapsuleResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::testCapsuleResetFunc")
    return {};
}

bool sCollision::enumNodeContactIntersect(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactIntersectCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactIntersectCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactIntersectCore")
    return {};
}

__attribute__((weak)) u32 sCollision::findIntersectionCore(const MtLineSegment& ls, const bool both_sides, sCollision::TriangleInfo* pInfo, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc) {
    DDON_STUB("sCollision::findIntersectionCore")
    return {};
}

__attribute__((weak)) void sCollision::findIntersection_BeforeFunc(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param, bool FlgBothSide) {
    DDON_STUB("sCollision::findIntersection_BeforeFunc")
    /* stub */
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

__attribute__((weak)) u32 sCollision::enumLineResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumLineResetFunc")
    return {};
}

bool sCollision::enumNodeContactFind(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactFindCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactFindCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactFindCore")
    return {};
}

__attribute__((weak)) u32 sCollision::enumLineFuncHeightField(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumLineFuncHeightField")
    return {};
}

__attribute__((weak)) void sCollision::findIntersection_BeforeFuncRayY(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::findIntersection_BeforeFuncRayY")
    /* stub */
}

__attribute__((weak)) u32 sCollision::findIntersectionCore(const MtRayY& rayY, sCollision::TriangleInfo& HirResultOutput, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc) {
    DDON_STUB("sCollision::findIntersectionCore")
    return {};
}

__attribute__((weak)) u32 sCollision::enumRayYTriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumRayYTriangleFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumRayYMoveFunc(MtGeometry* pNoUseCallbackParam, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumRayYMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumRayYResetFunc(MtGeometry* pNoUseCallbackParam, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumRayYResetFunc")
    return {};
}

bool sCollision::enumNodeContactFindRayY(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactFindRayYCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactFindRayYCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactFindRayYCore")
    return {};
}

__attribute__((weak)) void sCollision::castConvexBeforeFunc_Sphere(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param, bool FlgEnableMove) {
    DDON_STUB("sCollision::castConvexBeforeFunc_Sphere")
    /* stub */
}

__attribute__((weak)) u32 sCollision::castConvexCore(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::castConvexCore")
    return {};
}

__attribute__((weak)) u32 sCollision::castConvexCoreCached(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::castConvexCoreCached")
    return {};
}

__attribute__((weak)) u32 sCollision::castConvexCore(MtVector3& pos, const MtVector3& old, const MtAABB& aabb, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::castConvexCore")
    return {};
}

__attribute__((weak)) u32 sCollision::castConvexCoreMain(MtVector3& pos, const MtVector3& old, sCollision::TriangleInfo* pTriangleInfo, const sCollision::Param& param, sCollision::TraverseInfo& MyTraverseInfo, sCollision::ScrCollisionInfoCastConvex& MyCollisionInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc) {
    DDON_STUB("sCollision::castConvexCoreMain")
    return {};
}

__attribute__((weak)) u32 sCollision::castConvexWithConvexCheck(MtVector3& pos, const MtVector3& old, const MtGeometry* pConvex, sCollision::TriangleInfo& triInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::castConvexWithConvexCheck")
    return {};
}

__attribute__((weak)) void sCollision::adjustPositionBeforeFunc_Sphere(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPositionBeforeFunc_Sphere")
    /* stub */
}

__attribute__((weak)) void sCollision::adjustPositionBeforeFunc_Capsule(sCollision::TraverseInfo& MyTraverseInfo, const sCollision::Param& param) {
    DDON_STUB("sCollision::adjustPositionBeforeFunc_Capsule")
    /* stub */
}

__attribute__((weak)) u32 sCollision::adjustPositionCore(MtVector3& pos, const MtVector3& old, const MtCapsule& capsule, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc, const MtMatrix& MatDbgDrawOffset) {
    DDON_STUB("sCollision::adjustPositionCore")
    return {};
}

__attribute__((weak)) u32 sCollision::adjustPositionCoreMain(MtVector3& pos, const MtVector3& old, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_ENUM pCheckFunc, sCollision::ScrCollisionInfoAdjustPosition* pColInfo, const MtMatrix& MatDbgDrawOffset) {
    DDON_STUB("sCollision::adjustPositionCoreMain")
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

__attribute__((weak)) u32 sCollision::updateSpeedAdjustPosition(MtVector3& cpos, const MtVector3& LoopStartPos, const MtVector3& BaseStartPos, const MtVector3& BaseEndPos, MtVector3& cspeed, const MtVector3& LoopStartSpeed, const MtVector3& BaseStartSpeed, const MtGeometry* pConvex, const MtVector3& hpos, const MtVector3& hnormal, const sCollision::Param& param, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoAdjustPosition& MyCollisionInfo, u32 HitFlag) {
    DDON_STUB("sCollision::updateSpeedAdjustPosition")
    return {};
}

__attribute__((weak)) void sCollision::repairUpdateSpeedResultStop(MtVector3& cpos, MtVector3& cspeed, const MtVector3& hnormal, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoAdjustPosition& adj_info) {
    DDON_STUB("sCollision::repairUpdateSpeedResultStop")
    /* stub */
}

__attribute__((weak)) u32 sCollision::adjustPosition_mvCommon(MtVector3& pos, const MtVector3& old, sCollision::ScrCollisionInfoAdjustPosition& MyCollisionInfo, sCollision::TraverseInfo& MyTraverseInfo, sCollision::CONTACT_CALLBACK_MV pResetFuncMv) {
    DDON_STUB("sCollision::adjustPosition_mvCommon")
    return {};
}

__attribute__((weak)) u32 sCollision::enumContactObjectForAdjustMv(MtGeometry& GeomConvexTraverse, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::enumContactObjectForAdjustMv")
    return {};
}

__attribute__((weak)) u32 sCollision::enumContactPolygonForAdjustMv(MtGeomConvex& geom, sCollision::TraverseInfo& MyTraverseInfo) {
    DDON_STUB("sCollision::enumContactPolygonForAdjustMv")
    return {};
}

__attribute__((weak)) u32 sCollision::isSmallSpaceForAdjPos(MtVector3& pos, const MtVector3& old, sCollision::TraverseInfo& MyTraverseInfo, sCollision::ScrCollisionInfoAdjustPosition* pInfo) {
    DDON_STUB("sCollision::isSmallSpaceForAdjPos")
    return {};
}

__attribute__((weak)) u32 sCollision::enumSphereTriangleFuncForPairPolygon(sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumSphereTriangleFuncForPairPolygon")
    return {};
}

__attribute__((weak)) u32 sCollision::enumSphereTriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumSphereTriangleFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumSphereTriangleFuncCore(const sCollision::SbcInfo& info, const MtVector3& cpos, const MtVector3& cspeed, const MtSphere& sphere, sCollision::ScrCollisionInfoCastConvex& MyCollisionInfo) {
    DDON_STUB("sCollision::enumSphereTriangleFuncCore")
    return {};
}

__attribute__((weak)) u32 sCollision::enumSphereMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumSphereMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumSphereMoveFunc_mv(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumSphereMoveFunc_mv")
    return {};
}

__attribute__((weak)) u32 sCollision::enumSphereResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& sbc, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumSphereResetFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumSphereHeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumSphereHeightFieldFunc")
    return {};
}

void sCollision::enumSphereTriBeforeFunc(const MtSphere& s, sCollision::ScrCollisionInfo& MyCollisionInfo) {
    // Approximate from the ELF
    const f32 t0 = s.r;
    MyCollisionInfo.workVec[3].z = t0;
    MyCollisionInfo.workVec[3].y = MyCollisionInfo.workVec[3].z;
    MyCollisionInfo.workVec[3].x = MyCollisionInfo.workVec[3].y;
    MyCollisionInfo.workVec[3].pad_ = 0.0f;
    const f32 t1 = s.pos.y;
    const f32 t2 = s.pos.z;
    const f32 t3 = sCollision::EPSILON_LOOSELY;
    MyCollisionInfo.workVec[1].x = (s.pos.x - t0) - t3;
    MyCollisionInfo.workVec[1].y = (t1 - t0) - t3;
    MyCollisionInfo.workVec[1].z = (t2 - t0) - t3;
    MyCollisionInfo.workVec[1].pad_ = 0.0f;
    const f32 t4 = s.pos.y;
    const f32 t5 = s.pos.z;
    MyCollisionInfo.workVec[2].x = t3 + (t0 + s.pos.x);
    MyCollisionInfo.workVec[2].y = t3 + (t0 + t4);
    MyCollisionInfo.workVec[2].z = t3 + (t0 + t5);
    MyCollisionInfo.workVec[2].pad_ = 0.0f;
}

__attribute__((weak)) u32 sCollision::enumCapsuleTriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumCapsuleTriangleFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumCapsuleMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumCapsuleMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumCapsuleResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumCapsuleResetFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumCapsuleHeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumCapsuleHeightFieldFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumAABBTriangleFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumAABBTriangleFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumAABBMoveFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumAABBMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::enumAABBResetFunc(MtGeometry* pTraverseGeometry, const sCollision::SbcInfo& sbc, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::enumAABBResetFunc")
    return {};
}

bool sCollision::enumNodeContactCast(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactCastCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactCastCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactCastCore")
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

u32 sCollision::enumSphereWithLS_HeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumSphereHeightFieldFunc(pCallback, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisLSHitCheckProgram(*pCallback->mpSbcInfo);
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

bool sCollision::enumNodeContactCastWithLS(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactCastWithLSCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactCastWithLSCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactCastWithLSCore")
    return {};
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

u32 sCollision::enumSphereWithSphere_HeightFieldFunc(sCollision::TraverseInfo* pCallback, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    const u32 retDefault = enumSphereHeightFieldFunc(pCallback, CollisionInfo);
    const MtDTI& t0 = CollisionInfo.getDTI();
    if (t0.mID == sCollision::ScrCollisionInfoAdjustPosition::DTI.mID) {
        return retDefault | static_cast<sCollision::ScrCollisionInfoAdjustPosition*>(&CollisionInfo)->runAxisSphereHitCheckProgram(*pCallback->mpSbcInfo);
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

bool sCollision::enumNodeContactCastWithSphere(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactCastWithSphereCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactCastWithSphereCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactCastWithSphereCore")
    return {};
}

__attribute__((weak)) u32 sCollision::getAreaPolygonsConvexFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::getAreaPolygonsConvexFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::getAreaPolygonsConvexFuncLight(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::getAreaPolygonsConvexFuncLight")
    return {};
}

__attribute__((weak)) u32 sCollision::getAreaPolygonsConvexMoveFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::getAreaPolygonsConvexMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::getAreaPolygonsConvexResetFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::getAreaPolygonsConvexResetFunc")
    return {};
}

bool sCollision::enumNodeContactGetPoly(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactGetPolyCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactGetPolyCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactGetPolyCore")
    return {};
}

__attribute__((weak)) u32 sCollision::originalScrCollisionCore(const MtGeometry& CheckArea, sCollision::TraverseInfo& MyTraverseInfo, sCollision::ScrCollisionInfoOriginal& MyCollisionInfo, const sCollision::Param& param, sCollision::CONTACT_CALLBACK_ENUM pEnumContactPolygonFunc, bool FlgUseSpeed) {
    DDON_STUB("sCollision::originalScrCollisionCore")
    return {};
}

__attribute__((weak)) u32 sCollision::originalScrCollisionConvexFuncForAABB(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::originalScrCollisionConvexFuncForAABB")
    return {};
}

__attribute__((weak)) u32 sCollision::originalScrCollisionConvexMoveFuncForAABB(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::originalScrCollisionConvexMoveFuncForAABB")
    return {};
}

__attribute__((weak)) u32 sCollision::originalScrCollisionConvexFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::originalScrCollisionConvexFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::originalScrCollisionConvexMoveFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::originalScrCollisionConvexMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::originalScrCollisionConvexResetFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::originalScrCollisionConvexResetFunc")
    return {};
}

bool sCollision::enumNodeContactOrgScrCollision(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::enumNodeContactOrgScrCollisionCore));
}

__attribute__((weak)) bool sCollision::enumNodeContactOrgScrCollisionCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::enumNodeContactOrgScrCollisionCore")
    return {};
}

__attribute__((weak)) u32 sCollision::correctTraverseFunc(const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::correctTraverseFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::correctTraverseMoveFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::correctTraverseMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::correctTraverseResetFunc(MtGeometry& DefaultTraverseGeometry, const sCollision::SbcInfo& sbc, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    DDON_STUB("sCollision::correctTraverseResetFunc")
    return {};
}

bool sCollision::correctTraverseNodeFunc(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo) {
    return enumNodeContactCommon(pTraverseGeometry, MyTraverseInfo, ScrGeometry, CollisionInfo, static_cast<MtObject*>(this), static_cast<ENUMNODECONTACTCOMMON_CALLBACK>(&::sCollision::correctTraverseNodeFuncCore));
}

__attribute__((weak)) bool sCollision::correctTraverseNodeFuncCore(sCollision::TraverseInfo& MyTraverseInfo, sCollision::SbcInfo& info, const MtGeomConvex& TargetConvex, sCollision::ScrCollisionInfoBase& CollisionInfo, uScrollCollisionGeometry& ScrGeometry, u32 GeometryIndex) {
    DDON_STUB("sCollision::correctTraverseNodeFuncCore")
    return {};
}

__attribute__((weak)) u32 sCollision::repairConvexSinkInHitFunc(const sCollision::SbcInfo& info, uintptr param, u32 GeometryIndex) {
    DDON_STUB("sCollision::repairConvexSinkInHitFunc")
    return {};
}

__attribute__((weak)) bool sCollision::enumNodeContactCommon(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo, MtObject* pObj, sCollision::ENUMNODECONTACTCOMMON_CALLBACK func) {
    DDON_STUB("sCollision::enumNodeContactCommon")
    return {};
}

bool sCollision::isSetHitNodeResult(f32 HitInfoDeepestDistResult, f32 HitInfoNearestToiResult, f32 HitInfoDeepestDist, f32 HitInfoNearestToi) {
    if (0.0f >= HitInfoNearestToiResult) {
        if (HitInfoDeepestDistResult > HitInfoDeepestDist) {
            return true;
        }
    }
    return HitInfoNearestToiResult > HitInfoNearestToi;
}

__attribute__((weak)) bool sCollision::setMatrixCore(sCollision::Sbc& TargetSbc, u32 TargetPartsIndex, MtMatrix* pSetMatrix, bool FlgResetSet) {
    DDON_STUB("sCollision::setMatrixCore")
    return {};
}

__attribute__((weak)) void sCollision::runReservedSbcProgram() {
    DDON_STUB("sCollision::runReservedSbcProgram")
    /* stub */
}

void sCollision::updateScrollCollisionNode(sCollision::SbcObject::cRegisterInfo& RegisterInfo, u32 MoveCode) {
    mSbcObject.updateScrCollisionGeometry(RegisterInfo, MoveCode);
}

void sCollision::unregisterScrollCollisionNode(sCollision::SbcObject::cRegisterInfo& RegisterInfo) {
    mSbcObject.reserveUnregisterNode(RegisterInfo);
}

__attribute__((weak)) void sCollision::drawDbgIntersectionInfo(const MtLineSegment& ls, MtColor colorLS, u32 FunctionCode, bool FlgForceLocal) {
}

__attribute__((weak)) void sCollision::drawDbgIntersectionInfo(const MtSphere& sphere, MtColor colorSphere, u32 FunctionCode, bool FlgForceLocal) {
}

__attribute__((weak)) void sCollision::drawDbgIntersectionInfo(const MtCapsule& capsule, MtColor colorCapsule, u32 FunctionCode, bool FlgForceLocal) {
}

__attribute__((weak)) void sCollision::drawDbgIntersectionInfo(const MtAABB& aabb, MtColor colorAABB, u32 FunctionCode, bool FlgForceLocal) {
}

__attribute__((weak)) void sCollision::drawDbgIntersectionInfo(const MtGeometry& geom, MtColor color, u32 FunctionCode, bool FlgForceLocal) {
}

__attribute__((weak)) void sCollision::setUseMvFuncForDebugDraw(bool set) {
}

__attribute__((weak)) u32 sCollision::canSetCastConvexInfoCheckAttribute(f32 toi, MtVector3& ContactNormal, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoCastConvex& CollisionInfo, const MtVector3& triNormal, f32 epsilon, f32 diff) {
    DDON_STUB("sCollision::canSetCastConvexInfoCheckAttribute")
    return {};
}

__attribute__((weak)) bool sCollision::canSetCastConvexInfo(f32 toi, MtVector3& ContactNormal, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoCastConvex& CollisionInfo, const MtVector3& triNormal, f32 epsilon) {
    DDON_STUB("sCollision::canSetCastConvexInfo")
    return {};
}

void sCollision::callUsage() {
    uGeometry2::usage();
    uGeometry2Collider::usage();
    uGeometry2Group::usage();
    uGeometry2GroupCollider::usage();
    uGeometry3::usage();
    uScrollCollisionGeometry::usage();
    uScrollCollisionGeometryModel::usage();
    uScrollCollisionGeometryGroupModel::usage();
    uScrollCollisionSbc::usage();
    cColliderNodeParam::usage();
    cColliderGeometryParam::usage();
}

inline sCollision::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::MyDTI sCollision::DTI("sCollision", &::cSystem::DTI, 0x11660ul, 0u, 0u);

sCollision* sCollision::mpInstance;

__attribute__((weak)) MtObject* sCollision::MyDTI::newInstance() const {
    DDON_STUB("sCollision::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::cSbcArrayBP::getDTI() const {
    return sCollision::cSbcArrayBP::DTI;
}

__attribute__((noinline)) sCollision::cSbcArrayBP::~cSbcArrayBP() {
    DDON_STUB("sCollision::cSbcArrayBP::~cSbcArrayBP")
    /* stub */
}

void sCollision::cSbcArrayBP::setClass(MtObject* pObj, u32 i) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObj) + 12) = i;
    if (i < mBufsiz) {
        mpArray[i] = pObj;
    }
}

__attribute__((weak)) void sCollision::cSbcArrayBP::initialize(sCollision::cSystemInitializeParam& InitializeParam) {
    DDON_STUB("sCollision::cSbcArrayBP::initialize")
    /* stub */
}

__attribute__((weak)) sCollision::SBC_HANDLE sCollision::cSbcArrayBP::registResource(rCollision* pRSbc, u32 type, u8 group, bool FlgForceRegist, bool FlgEnableMove) {
    DDON_STUB("sCollision::cSbcArrayBP::registResource")
    return {};
}

__attribute__((weak)) void sCollision::cSbcArrayBP::removeBroadPhaseDBVTAll() {
    DDON_STUB("sCollision::cSbcArrayBP::removeBroadPhaseDBVTAll")
    /* stub */
}

__attribute__((weak)) void sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrix(const sCollision::cSbcMoveReserveInfo& RegistMoveMatrixInfo) {
    DDON_STUB("sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrix")
    /* stub */
}

void sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixIdentity(const sCollision::cSbcMoveResetReserveInfo& RegistResetMatrixInfo) {
    // Approximate from the ELF
    Sbc::Parts* pTargetParts = RegistResetMatrixInfo.mpTargetParts;
    if (!pTargetParts->mMatrixInfo.mFlgMoveEnable) {
        return;
    }
    Sbc* pTargetSbc = RegistResetMatrixInfo.mpTargetSbc;
    cDynamicBVHCollision::Node* pPartsDBVTNode = pTargetParts->mpDBVTNode;
    bool t0 = pTargetParts->mMatrixInfo.mFlgMatResetSet;
    const u32 DBVTTypeOld = pTargetParts->mDBVTType;
    u8 t1 = pTargetSbc->mScrFilter.mScrGroupIndex;
    if (pTargetParts->mPartsIndex < pTargetSbc->mPartsArrayNum) {
        if ((&pTargetSbc->mpPartsArray[pTargetParts->mPartsIndex]) != nullptr) {
            if (pTargetSbc->mpRSbc != nullptr) {
                if (pTargetSbc->mActive) {
                    pTargetSbc->mpPartsArray[pTargetParts->mPartsIndex].mMatrixInfo.setMatrixForGame(static_cast<const MtMatrix*>(nullptr), true, true);
                }
            } else {
                pTargetSbc->mpPartsArray[pTargetParts->mPartsIndex].mMatrixInfo.setMatrixForGame(static_cast<const MtMatrix*>(nullptr), true, true);
            }
        }
    }
    if (pPartsDBVTNode != nullptr) {
        if (t0) {
            mDBVTStopSbcParts[t1].removeLeaf(pPartsDBVTNode);
        } else {
            mDBVTMoveSbcParts[t1].removeLeaf(pPartsDBVTNode);
        }
        pTargetParts->mpDBVTNode = nullptr;
        pTargetParts->mDBVTType = 0xFFFFFFFF;
    }
    updateSbcPartsMoveNum(*pTargetSbc, 0xFFFFFFFFu, DBVTTypeOld);
}

void sCollision::cSbcArrayBP::runReserveInfoRegistRCollisionResource(sCollision::cSbcRegistReserveInfo& RegistResourceInfo) {
    rCollision* pRegistRSbc = RegistResourceInfo.mpRSbc;
    SBC_HANDLE* pOutputHandle = RegistResourceInfo.mpOutputHandle;
    u32 SbcType = RegistResourceInfo.mRegistType;
    SBC_HANDLE handle = (sCollision::mpInstance)->sCollision::registResource(pRegistRSbc, SbcType, RegistResourceInfo.mRegistGroup, true, false);
    if (RegistResourceInfo.mpRSbc != nullptr) {
        RegistResourceInfo.mpRSbc->release();
        RegistResourceInfo.mpRSbc = nullptr;
    }
    if (pOutputHandle == nullptr) {
        return;
    }
    *pOutputHandle = handle;
}

__attribute__((weak)) void sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixAll(const sCollision::cSbcMoveReserveInfoAll& RegistMoveMatrixInfoAll) {
    DDON_STUB("sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixAll")
    /* stub */
}

__attribute__((weak)) void sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixIdentityAll(const sCollision::cSbcMoveResetReserveInfoAll& RegistResetMatrixInfo) {
    DDON_STUB("sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixIdentityAll")
    /* stub */
}

__attribute__((weak)) void sCollision::cSbcArrayBP::moveSbcGroupDBVT(sCollision::Sbc& TargetSbc, u32 NowGroupIndex, u32 NextGroupIndex) {
    DDON_STUB("sCollision::cSbcArrayBP::moveSbcGroupDBVT")
    /* stub */
}

__attribute__((weak)) void sCollision::cSbcArrayBP::updateSbcPartsMoveNum(sCollision::Sbc& TargetSbc, u32 DBVTTypeNow, u32 DBVTTypeOld) {
    DDON_STUB("sCollision::cSbcArrayBP::updateSbcPartsMoveNum")
    /* stub */
}

inline sCollision::cSbcArrayBP::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcArrayBP::MyDTI sCollision::cSbcArrayBP::DTI("sCollision::cSbcArrayBP", &::sCollision::cColArray::DTI, 17976ul, 0u, 0u);

MtObject* sCollision::cSbcArrayBP::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcArrayBP;
}

const MtDTI& sCollision::cSbcArrayBP::cDBVTMaster::getDTI() const {
    return sCollision::cSbcArrayBP::cDBVTMaster::DTI;
}

sCollision::cSbcArrayBP::cDBVTMaster::~cDBVTMaster() {
}

inline sCollision::cSbcArrayBP::cDBVTMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcArrayBP::cDBVTMaster::MyDTI sCollision::cSbcArrayBP::cDBVTMaster::DTI("sCollision::cSbcArrayBP::cDBVTMaster", &::MtObject::DTI, 592ul, 0u, 0u);

MtObject* sCollision::cSbcArrayBP::cDBVTMaster::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcArrayBP::cDBVTMaster;
}

const MtDTI& sCollision::cColArray::getDTI() const {
    return sCollision::cColArray::DTI;
}

sCollision::cColArray::cColArray() {
    DDON_STUB("sCollision::cColArray::cColArray")
    /* stub */
}

sCollision::cColArray::~cColArray() {
}

inline sCollision::cColArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cColArray::MyDTI sCollision::cColArray::DTI("sCollision::cColArray", &::MtCollisionUtil::MtArrayEx::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::cColArray::MyDTI::newInstance() const {
    DDON_STUB("sCollision::cColArray::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::cSbcMoveReserveInfo::getDTI() const {
    return sCollision::cSbcMoveReserveInfo::DTI;
}

void* sCollision::cSbcMoveReserveInfo::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCollision::cSbcMoveReserveInfo::DTI)->memAlloc(sz, align, sCollision::cSbcMoveReserveInfo::DTI.mID);
}

void sCollision::cSbcMoveReserveInfo::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(sCollision::cSbcMoveReserveInfo::DTI)->memFree(p_addr);
}

sCollision::cSbcMoveReserveInfo::cSbcMoveReserveInfo() {
}

sCollision::cSbcMoveReserveInfo::~cSbcMoveReserveInfo() {
}

__attribute__((weak)) bool sCollision::cSbcMoveReserveInfo::registReserveInfo(sCollision::Sbc& TargetSbc, sCollision::Sbc::Parts& TargetParts, const MtMatrix& MoveMatrix, bool FlgResetSet) {
    DDON_STUB("sCollision::cSbcMoveReserveInfo::registReserveInfo")
    return {};
}

const sCollision::cSbcMoveReserveInfo& sCollision::cSbcMoveReserveInfo::operator=(const sCollision::cSbcMoveReserveInfo& src) {
    // Approximate from the ELF
    mpTargetSbc = src.mpTargetSbc;
    mpTargetParts = src.mpTargetParts;
    mFlgResetSet = src.mFlgResetSet;
    mRegistMatrix.m[0].x = src.mRegistMatrix.m[0].x;
    mRegistMatrix.m[0].y = src.mRegistMatrix.m[0].y;
    mRegistMatrix.m[0].z = src.mRegistMatrix.m[0].z;
    mRegistMatrix.m[0].w = src.mRegistMatrix.m[0].w;
    mRegistMatrix.m[1] = src.mRegistMatrix.m[1];
    mRegistMatrix.m[2] = src.mRegistMatrix.m[2];
    mRegistMatrix.m[3] = src.mRegistMatrix.m[3];
    return *this;
}

inline sCollision::cSbcMoveReserveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveReserveInfo::MyDTI sCollision::cSbcMoveReserveInfo::DTI("sCollision::cSbcMoveReserveInfo", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* sCollision::cSbcMoveReserveInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveReserveInfo;
}

const MtDTI& sCollision::Sbc::getDTI() const {
    return sCollision::Sbc::DTI;
}

sCollision::Sbc::~Sbc() {
    DDON_STUB("sCollision::Sbc::~Sbc")
    /* stub */
}

__attribute__((weak)) void sCollision::Sbc::setGroupByBit(u32 GroupBit) {
    u8 t0 = mScrFilter.mScrGroupIndex;
    mScrFilter.setScrGroupByBit(GroupBit);
    (sCollision::mpInstance)->mSbcArray.sCollision::cSbcArrayBP::moveSbcGroupDBVT(*this, t0, mScrFilter.mScrGroupIndex);
}

__attribute__((weak)) void sCollision::Sbc::setResource(rCollision* pResource) {
    DDON_STUB("sCollision::Sbc::setResource")
    /* stub */
}

__attribute__((weak)) bool sCollision::Sbc::getWorldAABB(MtAABB& aabb, bool FlgCheckMoveParts) const {
    DDON_STUB("sCollision::Sbc::getWorldAABB")
    return {};
}

__attribute__((weak)) void sCollision::Sbc::setPartsNum(u32 NewPartsNum) {
    DDON_STUB("sCollision::Sbc::setPartsNum")
    /* stub */
}

__attribute__((weak)) void sCollision::Sbc::releaseAllDynamicData() {
    setResource(static_cast<rCollision*>(nullptr));
}

inline sCollision::Sbc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Sbc::MyDTI sCollision::Sbc::DTI("sCollision::Sbc", &::MtObject::DTI, 184ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::Sbc::MyDTI::newInstance() const {
    DDON_STUB("sCollision::Sbc::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::Sbc::Parts::getDTI() const {
    return sCollision::Sbc::Parts::DTI;
}

sCollision::Sbc::Parts::~Parts() {
    DDON_STUB("sCollision::Sbc::Parts::~Parts")
    /* stub */
}

bool sCollision::Sbc::Parts::getRPartsAABB(MtAABB& aabb) const {
    if (mpOwnerSbc->mpRSbc != nullptr) {
        if ((&mpOwnerSbc->mpRSbc->mpPartsInfo[mPartsIndex]) != nullptr) {
            aabb.minpos.x = mpOwnerSbc->mpRSbc->mpPartsInfo[mPartsIndex].bv.minpos.x;
            aabb.minpos.y = mpOwnerSbc->mpRSbc->mpPartsInfo[mPartsIndex].bv.minpos.y;
            aabb.minpos.z = mpOwnerSbc->mpRSbc->mpPartsInfo[mPartsIndex].bv.minpos.z;
            aabb.minpos.pad_ = 0.0f;
            aabb.maxpos.x = mpOwnerSbc->mpRSbc->mpPartsInfo[mPartsIndex].bv.maxpos.x;
            aabb.maxpos.y = mpOwnerSbc->mpRSbc->mpPartsInfo[mPartsIndex].bv.maxpos.y;
            aabb.maxpos.z = mpOwnerSbc->mpRSbc->mpPartsInfo[mPartsIndex].bv.maxpos.z;
            aabb.maxpos.pad_ = 0.0f;
            return true;
        }
    }
    return false;
}

__attribute__((weak)) bool sCollision::Sbc::Parts::getPartsWorldAABB(MtAABB& aabb) const {
    DDON_STUB("sCollision::Sbc::Parts::getPartsWorldAABB")
    return {};
}

inline sCollision::Sbc::Parts::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Sbc::Parts::MyDTI sCollision::Sbc::Parts::DTI("sCollision::Sbc::Parts", &::MtObject::DTI, 120ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::Sbc::Parts::MyDTI::newInstance() const {
    DDON_STUB("sCollision::Sbc::Parts::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::cSbcMoveMatrix::getDTI() const {
    return sCollision::cSbcMoveMatrix::DTI;
}

sCollision::cSbcMoveMatrix::cSbcMoveMatrix() {
}

sCollision::cSbcMoveMatrix::~cSbcMoveMatrix() {
}

inline sCollision::cSbcMoveMatrix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveMatrix::MyDTI sCollision::cSbcMoveMatrix::DTI("sCollision::cSbcMoveMatrix", &::nCollision::cScrCollisionMoveMatrix::DTI, 72ul, 0u, 0u);

MtObject* sCollision::cSbcMoveMatrix::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveMatrix;
}

const MtDTI& sCollision::cSbcMoveResetReserveInfo::getDTI() const {
    return sCollision::cSbcMoveResetReserveInfo::DTI;
}

sCollision::cSbcMoveResetReserveInfo::cSbcMoveResetReserveInfo() {
}

sCollision::cSbcMoveResetReserveInfo::~cSbcMoveResetReserveInfo() {
}

bool sCollision::cSbcMoveResetReserveInfo::registReserveInfo(sCollision::Sbc& TargetSbc, sCollision::Sbc::Parts& TargetParts) {
    if (TargetParts.mMatrixInfo.mFlgMoveEnable) {
        mpTargetSbc = &TargetSbc;
        mpTargetParts = &TargetParts;
        return true;
    } else {
        return false;
    }
}

const sCollision::cSbcMoveResetReserveInfo& sCollision::cSbcMoveResetReserveInfo::operator=(const sCollision::cSbcMoveResetReserveInfo& src) {
    mpTargetSbc = src.mpTargetSbc;
    mpTargetParts = src.mpTargetParts;
    return *this;
}

inline sCollision::cSbcMoveResetReserveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveResetReserveInfo::MyDTI sCollision::cSbcMoveResetReserveInfo::DTI("sCollision::cSbcMoveResetReserveInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sCollision::cSbcMoveResetReserveInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveResetReserveInfo;
}

const MtDTI& sCollision::cSbcRegistReserveInfo::getDTI() const {
    return sCollision::cSbcRegistReserveInfo::DTI;
}

void* sCollision::cSbcRegistReserveInfo::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCollision::cSbcRegistReserveInfo::DTI)->memAlloc(sz, align, sCollision::cSbcRegistReserveInfo::DTI.mID);
}

void sCollision::cSbcRegistReserveInfo::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(sCollision::cSbcRegistReserveInfo::DTI)->memFree(p_addr);
}

sCollision::cSbcRegistReserveInfo::cSbcRegistReserveInfo() {
    mpOutputHandle = nullptr;
    mpRSbc = nullptr;
    mRegistType = 0xFFFFFFFF;
    mRegistGroup = 0;
}

sCollision::cSbcRegistReserveInfo::~cSbcRegistReserveInfo() {
    if (mpRSbc == nullptr) {
        return;
    }
    mpRSbc->release();
    mpRSbc = nullptr;
}

bool sCollision::cSbcRegistReserveInfo::registReserveInfo(rCollision* pRSbc, sCollision::SBC_HANDLE* pOutputHandle, u32 RegistType, u8 RegistGroup) {
    if (pRSbc != nullptr) {
        mpRSbc = pRSbc;
        mpOutputHandle = pOutputHandle;
        mRegistType = RegistType;
        mRegistGroup = RegistGroup;
        pRSbc->addRef();
        return true;
    } else {
        return false;
    }
}

const sCollision::cSbcRegistReserveInfo& sCollision::cSbcRegistReserveInfo::operator=(const sCollision::cSbcRegistReserveInfo& src) {
    // Approximate from the ELF
    rCollision* t0 = src.mpRSbc;
    mpRSbc = t0;
    mpOutputHandle = src.mpOutputHandle;
    mRegistType = src.mRegistType;
    mRegistGroup = src.mRegistGroup;
    if (mpRSbc != nullptr) {
        t0->addRef();
    }
    return *this;
}

inline sCollision::cSbcRegistReserveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcRegistReserveInfo::MyDTI sCollision::cSbcRegistReserveInfo::DTI("sCollision::cSbcRegistReserveInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* sCollision::cSbcRegistReserveInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcRegistReserveInfo;
}

const MtDTI& sCollision::cSbcMoveReserveInfoAll::getDTI() const {
    return sCollision::cSbcMoveReserveInfoAll::DTI;
}

void* sCollision::cSbcMoveReserveInfoAll::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCollision::cSbcMoveReserveInfoAll::DTI)->memAlloc(sz, align, sCollision::cSbcMoveReserveInfoAll::DTI.mID);
}

void sCollision::cSbcMoveReserveInfoAll::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(sCollision::cSbcMoveReserveInfoAll::DTI)->memFree(p_addr);
}

sCollision::cSbcMoveReserveInfoAll::cSbcMoveReserveInfoAll() {
}

sCollision::cSbcMoveReserveInfoAll::~cSbcMoveReserveInfoAll() {
}

bool sCollision::cSbcMoveReserveInfoAll::registReserveInfo(sCollision::Sbc& TargetSbc, const MtMatrix& MoveMatrix, bool FlgResetSet) {
    // Approximate from the ELF
    if (TargetSbc.mpRSbc != nullptr) {
        if (TargetSbc.mActive) {
            mpTargetSbc = &TargetSbc;
            mRegistMatrix.m[0].x = MoveMatrix.m[0].x;
            mRegistMatrix.m[0].y = MoveMatrix.m[0].y;
            mRegistMatrix.m[0].z = MoveMatrix.m[0].z;
            mRegistMatrix.m[0].w = MoveMatrix.m[0].w;
            mRegistMatrix.m[1] = MoveMatrix.m[1];
            mRegistMatrix.m[2] = MoveMatrix.m[2];
            mRegistMatrix.m[3] = MoveMatrix.m[3];
            mFlgResetSet = FlgResetSet;
            return true;
        }
    }
    return false;
}

const sCollision::cSbcMoveReserveInfoAll& sCollision::cSbcMoveReserveInfoAll::operator=(const sCollision::cSbcMoveReserveInfoAll& src) {
    // Approximate from the ELF
    mpTargetSbc = src.mpTargetSbc;
    mFlgResetSet = src.mFlgResetSet;
    mRegistMatrix.m[0].x = src.mRegistMatrix.m[0].x;
    mRegistMatrix.m[0].y = src.mRegistMatrix.m[0].y;
    mRegistMatrix.m[0].z = src.mRegistMatrix.m[0].z;
    mRegistMatrix.m[0].w = src.mRegistMatrix.m[0].w;
    mRegistMatrix.m[1] = src.mRegistMatrix.m[1];
    mRegistMatrix.m[2] = src.mRegistMatrix.m[2];
    mRegistMatrix.m[3] = src.mRegistMatrix.m[3];
    return *this;
}

inline sCollision::cSbcMoveReserveInfoAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveReserveInfoAll::MyDTI sCollision::cSbcMoveReserveInfoAll::DTI("sCollision::cSbcMoveReserveInfoAll", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* sCollision::cSbcMoveReserveInfoAll::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveReserveInfoAll;
}

const MtDTI& sCollision::cSbcMoveResetReserveInfoAll::getDTI() const {
    return sCollision::cSbcMoveResetReserveInfoAll::DTI;
}

sCollision::cSbcMoveResetReserveInfoAll::cSbcMoveResetReserveInfoAll() {
}

sCollision::cSbcMoveResetReserveInfoAll::~cSbcMoveResetReserveInfoAll() {
}

bool sCollision::cSbcMoveResetReserveInfoAll::registReserveInfo(sCollision::Sbc& TargetSbc) {
    mpTargetSbc = &TargetSbc;
    return true;
}

const sCollision::cSbcMoveResetReserveInfoAll& sCollision::cSbcMoveResetReserveInfoAll::operator=(const sCollision::cSbcMoveResetReserveInfoAll& src) {
    mpTargetSbc = src.mpTargetSbc;
    return *this;
}

inline sCollision::cSbcMoveResetReserveInfoAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveResetReserveInfoAll::MyDTI sCollision::cSbcMoveResetReserveInfoAll::DTI("sCollision::cSbcMoveResetReserveInfoAll", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sCollision::cSbcMoveResetReserveInfoAll::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveResetReserveInfoAll;
}

const MtDTI& sCollision::SbcObject::getDTI() const {
    return sCollision::SbcObject::DTI;
}

__attribute__((noinline)) sCollision::SbcObject::~SbcObject() {
    DDON_STUB("sCollision::SbcObject::~SbcObject")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcObject::initialize() {
}

__attribute__((weak)) void sCollision::SbcObject::setup() {
    unregisterNodeAll();
}

__attribute__((weak)) void sCollision::SbcObject::move() {
    DDON_STUB("sCollision::SbcObject::move")
    /* stub */
}

void sCollision::SbcObject::runReserveunregisterPG() {
    unregisterNodeAll();
}

__attribute__((weak)) void sCollision::SbcObject::applyWorldOffset(const MtVector3& absolute_offset) {
    DDON_STUB("sCollision::SbcObject::applyWorldOffset")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcObject::removeBroadPhaseDBVTNoUseBuffer() {
    DDON_STUB("sCollision::SbcObject::removeBroadPhaseDBVTNoUseBuffer")
    /* stub */
}

__attribute__((weak)) sCollision::SbcObject::cRegisterInfo* sCollision::SbcObject::reserveRegisterNode(uScrollCollisionGeometry& ScrGeometry) {
    DDON_STUB("sCollision::SbcObject::reserveRegisterNode")
    return nullptr;
}

__attribute__((weak)) void sCollision::SbcObject::reserveUnregisterNode(sCollision::SbcObject::cRegisterInfo& RegisterInfo) {
    DDON_STUB("sCollision::SbcObject::reserveUnregisterNode")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcObject::registerNodeAll() {
    DDON_STUB("sCollision::SbcObject::registerNodeAll")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcObject::unregisterNodeAll() {
    DDON_STUB("sCollision::SbcObject::unregisterNodeAll")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcObject::updateScrCollisionGeometry(sCollision::SbcObject::cRegisterInfo& RegisterInfo, u32 MoveCode) {
    DDON_STUB("sCollision::SbcObject::updateScrCollisionGeometry")
    /* stub */
}

inline sCollision::SbcObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcObject::MyDTI sCollision::SbcObject::DTI("sCollision::SbcObject", &::MtObject::DTI, 8456ul, 0u, 0u);

MtObject* sCollision::SbcObject::MyDTI::newInstance() const {
    return new (16u) sCollision::SbcObject;
}

const MtDTI& sCollision::SbcObject::cRegisterInfo::getDTI() const {
    return sCollision::SbcObject::cRegisterInfo::DTI;
}

sCollision::SbcObject::cRegisterInfo::~cRegisterInfo() {
}

bool sCollision::SbcObject::cRegisterInfo::isEnable() const {
    return mFlgEnable;
}

inline sCollision::SbcObject::cRegisterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcObject::cRegisterInfo::MyDTI sCollision::SbcObject::cRegisterInfo::DTI("sCollision::SbcObject::cRegisterInfo", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* sCollision::SbcObject::cRegisterInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::SbcObject::cRegisterInfo;
}

const MtDTI& sCollision::cSbcSkinMesh::getDTI() const {
    return sCollision::cSbcSkinMesh::DTI;
}

__attribute__((noinline)) sCollision::cSbcSkinMesh::~cSbcSkinMesh() {
    DDON_STUB("sCollision::cSbcSkinMesh::~cSbcSkinMesh")
    /* stub */
}

__attribute__((weak)) void sCollision::cSbcSkinMesh::setup() {
    runUnregisterUnitReserveAll();
}

__attribute__((weak)) void sCollision::cSbcSkinMesh::move() {
    DDON_STUB("sCollision::cSbcSkinMesh::move")
    /* stub */
}

void sCollision::cSbcSkinMesh::runReserveunregisterPG() {
    runUnregisterUnitReserveAll();
}

__attribute__((weak)) sCollision::cSbcSkinMesh::cRegisterInfo* sCollision::cSbcSkinMesh::registerUnit(uDynamicSbc& RegisterDynamicSbc) {
    DDON_STUB("sCollision::cSbcSkinMesh::registerUnit")
    return nullptr;
}

__attribute__((weak)) void sCollision::cSbcSkinMesh::unregisterUnit(sCollision::cSbcSkinMesh::cRegisterInfo& UnregisterInfo) {
    DDON_STUB("sCollision::cSbcSkinMesh::unregisterUnit")
    /* stub */
}

cDynamicBVHCollision& sCollision::cSbcSkinMesh::getDBVTDynamicSbc() {
    return mDBVTDynamicSbc;
}

void sCollision::cSbcSkinMesh::removeBroadPhaseDBVTNoUseBuffer() {
    mDBVTDynamicSbc.removeWorkBuffer();
}

__attribute__((weak)) void sCollision::cSbcSkinMesh::runUnregisterUnitReserveAll() {
    // Approximate from the ELF
    if (mReserveUnregisterNum > 0) {
        mReserveUnregisterNum = 0;
        u32 i = 0;
        u32 j;
        unsigned int i3_8;
        u32 v6_0;
        unsigned int v7_1;
        u32 v7_2;
        unsigned int v7_8;
        for (;;) {
            const u32 NowThreadUnreserveNum = mReserveUnregisterArray[i].mLength;
            if (NowThreadUnreserveNum != 0) {
                j = 0;
                for (;;) {
                    MtObject* v2_3 = mReserveUnregisterArray[i].mpArray[j];
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_3) + 24)) != 0) {
                        mDBVTDynamicSbc.removeLeaf(reinterpret_cast<cDynamicBVHCollision::Node*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_3) + 24)));
                    }
                    u32 v3_0 = mDynamicSbcArray.mLength;
                    if (v3_0 != 0) {
                        MtObject* * v3_1 = mDynamicSbcArray.mpArray;
                        i3_8 = 0;
                        for (;;) {
                            if (v2_3 == v3_1[i3_8]) {
                                if (!mDynamicSbcArray.mAutoDelete) {
                                    v6_0 = v3_0;
                                } else {
                                    if (v2_3 == nullptr) {
                                        v6_0 = v3_0;
                                    } else {
                                        delete v2_3;
                                        v6_0 = mDynamicSbcArray.mLength;
                                    }
                                }
                                if ((i3_8 + 1u) < v6_0) {
                                    v7_1 = i3_8 + 1u;
                                    v7_2 = v6_0;
                                    v7_8 = i3_8;
                                    for (;;) {
                                        mDynamicSbcArray.mpArray[v7_8] = mDynamicSbcArray.mpArray[v7_1];
                                        if (v7_2 != (v7_1 + 1u)) {
                                            v7_8 = v7_1;
                                            v7_1 = v7_1 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                                mDynamicSbcArray.mLength = v6_0 - 1u;
                                break;
                            } else {
                                if ((i3_8 + 1u) < v3_0) {
                                    i3_8 = i3_8 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (NowThreadUnreserveNum != (j + 1u)) {
                        j = j + 1u;
                    } else {
                        break;
                    }
                }
                mReserveUnregisterArray[i].mLength = 0;
            }
            if ((i + 1u) != 19) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

inline sCollision::cSbcSkinMesh::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcSkinMesh::MyDTI sCollision::cSbcSkinMesh::DTI("sCollision::cSbcSkinMesh", &::MtObject::DTI, 1384ul, 0u, 0u);

MtObject* sCollision::cSbcSkinMesh::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcSkinMesh;
}

const MtDTI& sCollision::cSbcSkinMesh::cRegisterInfo::getDTI() const {
    return sCollision::cSbcSkinMesh::cRegisterInfo::DTI;
}

sCollision::cSbcSkinMesh::cRegisterInfo::~cRegisterInfo() {
}

inline sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI sCollision::cSbcSkinMesh::cRegisterInfo::DTI("sCollision::cSbcSkinMesh::cRegisterInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcSkinMesh::cRegisterInfo;
}

const MtDTI& sCollision::cSbcHeightField::getDTI() const {
    return sCollision::cSbcHeightField::DTI;
}

sCollision::cSbcHeightField::cSbcHeightField() {
    DDON_STUB("sCollision::cSbcHeightField::cSbcHeightField")
    /* stub */
}

sCollision::cSbcHeightField::~cSbcHeightField() {
    // Approximate from the ELF
    if (mHeightFieldArray.mLength != 0) {
        u32 v0_0 = mHeightFieldArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mHeightFieldArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mHeightFieldArray.mpArray[i0_3];
                v1_0 = mHeightFieldArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mHeightFieldArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mHeightFieldArray.mpArray));
    }
    mHeightFieldArray.mpArray = nullptr;
    mHeightFieldArray.mBufsiz = 0;
    mHeightFieldArray.mLength = 0;
}

__attribute__((weak)) sCollision::cSbcHeightField::cHeightField* sCollision::cSbcHeightField::getArrayElementByHandle(sCollision::SBC_HANDLE_HF TargetHandle) {
    return static_cast<cHeightField*>(mHeightFieldArray.mpArray[TargetHandle]);
}

__attribute__((weak)) sCollision::cSbcHeightField::cHeightField* sCollision::cSbcHeightField::getArrayElementByIndex(u32 TargetIndex) {
    return static_cast<cHeightField*>(mHeightFieldArray.mpArray[TargetIndex]);
}

__attribute__((weak)) u32 sCollision::cSbcHeightField::getArrayLength() const {
    return mHeightFieldArray.mLength;
}

void sCollision::cSbcHeightField::clear() {
    // Approximate from the ELF
    if (mHeightFieldArray.mLength != 0) {
        u32 v0_0 = mHeightFieldArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mHeightFieldArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mHeightFieldArray.mpArray[i0_3];
                v1_0 = mHeightFieldArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mHeightFieldArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mHeightFieldArray.mpArray));
    }
    mHeightFieldArray.mpArray = nullptr;
    mHeightFieldArray.mBufsiz = 0;
    mHeightFieldArray.mLength = 0;
}

inline sCollision::cSbcHeightField::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcHeightField::MyDTI sCollision::cSbcHeightField::DTI("sCollision::cSbcHeightField", &::MtObject::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::cSbcHeightField::MyDTI::newInstance() const {
    DDON_STUB("sCollision::cSbcHeightField::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::cSbcHeightField::cHeightField::getDTI() const {
    return sCollision::cSbcHeightField::cHeightField::DTI;
}

sCollision::cSbcHeightField::cHeightField::~cHeightField() {
    if (mpHeightField == nullptr) {
        return;
    }
    mpHeightField->release();
    mpHeightField = nullptr;
}

rCollisionHeightField* sCollision::cSbcHeightField::cHeightField::getHeightFieldResource() {
    return mpHeightField;
}

nCollision::cScrCommonFilter& sCollision::cSbcHeightField::cHeightField::getScrFilter() {
    return mScrFilter;
}

inline sCollision::cSbcHeightField::cHeightField::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcHeightField::cHeightField::MyDTI sCollision::cSbcHeightField::cHeightField::DTI("sCollision::cSbcHeightField::cHeightField", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* sCollision::cSbcHeightField::cHeightField::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcHeightField::cHeightField;
}

const MtDTI& sCollision::Collider::getDTI() const {
    return sCollision::Collider::DTI;
}

sCollision::Collider::Collider() {
    DDON_STUB("sCollision::Collider::Collider")
    /* stub */
}

sCollision::Collider::~Collider() {
}

void sCollision::Collider::initialize(u32 NodeListNum) {
    // Approximate from the ELF
    if (mNodeListArray.mLength != 0) {
        u32 v0_0 = mNodeListArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNodeListArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNodeListArray.mpArray[i0_3];
                v1_0 = mNodeListArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNodeListArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeListArray.mpArray));
    }
    mNodeListArray.mpArray = nullptr;
    mNodeListArray.mBufsiz = 0;
    mNodeListArray.mLength = 0;
    initializeNodeListNum(static_cast<s32>(NodeListNum));
    mFlgMultiThread[0] = (sMain::mpInstance)->mJobThreadNum != 1;
    mFlgMultiThread[1] = mFlgMultiThread[0];
    mFlgMultiThread[2] = false;
}

__attribute__((weak)) void sCollision::Collider::initializeNodeListNum(s32 NewNodeListNum) {
    DDON_STUB("sCollision::Collider::initializeNodeListNum")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::allocateNodeListInArray(s32 NextArrayNum) {
    DDON_STUB("sCollision::Collider::allocateNodeListInArray")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::setNodeListBufSize(u32 TargetTypeBits, u32 EntrySize, u32 RequestSize) {
    DDON_STUB("sCollision::Collider::setNodeListBufSize")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::removeWorkBuffer() {
    DDON_STUB("sCollision::Collider::removeWorkBuffer")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::entryNode(sCollision::Node* pRegistNode, u32 TargetNodeListType) {
    DDON_STUB("sCollision::Collider::entryNode")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::enumContact(sCollision::Node* pRegistActiveNode, u32 TargetNodeListType, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, u32 UserParam, u32 ContactType) {
    DDON_STUB("sCollision::Collider::enumContact")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::enumContact(sCollision::Node* pRegistActiveNode, u32 TargetNodeListType, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, sCollision::OBJ_FILTER_FUNC_NODE pNodeFilteringCallback, sCollision::OBJ_FILTER_FUNC_GEOMETRY pGeometryFilteringCallback, u32 UserParam, u32 ContactType) {
    DDON_STUB("sCollision::Collider::enumContact")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::enumContactDirect(sCollision::Node& HitCheckNode, u32 TargetNodeListType, s32 TargetColliderPhaseIndex, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, u32 UserParam, u32 ContactType) {
    DDON_STUB("sCollision::Collider::enumContactDirect")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::enumContactDirect(sCollision::Node& HitCheckNode, u32 TargetNodeListType, s32 TargetColliderPhaseIndex, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, sCollision::OBJ_FILTER_FUNC_NODE pNodeFilteringCallback, sCollision::OBJ_FILTER_FUNC_GEOMETRY pGeometryFilteringCallback, u32 UserParam, u32 ContactType) {
    DDON_STUB("sCollision::Collider::enumContactDirect")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::setup() {
    DDON_STUB("sCollision::Collider::setup")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::move() {
    DDON_STUB("sCollision::Collider::move")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::movePhase1_runSetupObjectCollisionSystem() {
    DDON_STUB("sCollision::Collider::movePhase1_runSetupObjectCollisionSystem")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::sync() {
    DDON_STUB("sCollision::Collider::sync")
    /* stub */
}

__attribute__((weak)) void sCollision::Collider::draw() {
}

inline sCollision::Collider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Collider::MyDTI sCollision::Collider::DTI("sCollision::Collider", &::MtObject::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::Collider::MyDTI::newInstance() const {
    DDON_STUB("sCollision::Collider::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::Collider::cNodeListArray::getDTI() const {
    return sCollision::Collider::cNodeListArray::DTI;
}

sCollision::Collider::cNodeListArray::~cNodeListArray() {
}

inline sCollision::Collider::cNodeListArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Collider::cNodeListArray::MyDTI sCollision::Collider::cNodeListArray::DTI("sCollision::Collider::cNodeListArray", &::MtArray::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::Collider::cNodeListArray::MyDTI::newInstance() const {
    DDON_STUB("sCollision::Collider::cNodeListArray::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::Node::getDTI() const {
    return sCollision::Node::DTI;
}

void* sCollision::Node::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCollision::Node::DTI)->memAlloc(sz, align, sCollision::Node::DTI.mID);
}

__attribute__((noinline)) sCollision::Node::Node(MtGeomConvex* pGeometry, u32 GeometryAttribute, u32 GeometryUserID, MtObject* pGeometryUserPtr) {
    if (pGeometry != nullptr) {
        setGeometry(pGeometry, 0, GeometryAttribute, GeometryUserID, pGeometryUserPtr, false, false);
    }
    mGroup = static_cast<u32>(reinterpret_cast<uintptr>(this));
    mpCallbackFromRequest = nullptr;
}

void sCollision::Node::createProperty(MtPropertyList& s) {
    this->nCollision::cCollisionNodeObject::createProperty(s);
}

void sCollision::Node::copy(const nCollision::cObjectBase& src) {
    // Approximate from the ELF
    const MtDTI& t0 = src.getDTI();
    MT_CTSTR v0_1 = sCollision::Node::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            this->nCollision::cCollisionNodeObject::copy(src);
            const unsigned long t1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&src) + 200);
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 208) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&src) + 208);
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 200) = t1;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

void sCollision::Node::startCallback(sCollision::CALLBACK_MODE mode, sCollision::Node* pActiveNode, u32 param, MtContact* pContact, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
    if (mpOwner == nullptr) {
        return;
    }
    if (mpCallbackFromRequest == static_cast<sCollision::OBJ_FUNC>(0)) {
        return;
    }
    (mpOwner->*mpCallbackFromRequest)(mode, this, pActiveNode, pContact, param, pTriInfo, HitGeomThisID, HitGeomID, Hited);
}

sCollision::Node::~Node() {
}

void sCollision::Node::registOwner(MtObject* pOwner, sCollision::OBJ_FUNC pCallbackFunc) {
    mpOwner = pOwner;
    mpCallbackFromRequest = pCallbackFunc;
}

inline sCollision::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Node::MyDTI sCollision::Node::DTI("sCollision::Node", &::nCollision::cCollisionNodeObject::DTI, 224ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::Node::MyDTI::newInstance() const {
    DDON_STUB("sCollision::Node::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::TriangleInfo::getDTI() const {
    return sCollision::TriangleInfo::DTI;
}

sCollision::TriangleInfo::TriangleInfo() {
    DDON_STUB("sCollision::TriangleInfo::TriangleInfo")
    /* stub */
}

sCollision::TriangleInfo::~TriangleInfo() {
    // Approximate from the ELF
}

__attribute__((weak)) sCollision::TriangleInfo& sCollision::TriangleInfo::operator=(const sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::TriangleInfo::operator=")
    __builtin_unreachable();
}

inline sCollision::TriangleInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::TriangleInfo::MyDTI sCollision::TriangleInfo::DTI("sCollision::TriangleInfo", &::sCollision::SbcInfo::DTI, 208ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::TriangleInfo::MyDTI::newInstance() const {
    DDON_STUB("sCollision::TriangleInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::SbcInfo::getDTI() const {
    return sCollision::SbcInfo::DTI;
}

sCollision::SbcInfo::SbcInfo() {
    DDON_STUB("sCollision::SbcInfo::SbcInfo")
    /* stub */
}

sCollision::SbcInfo::~SbcInfo() {
    DDON_STUB("sCollision::SbcInfo::~SbcInfo")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::clearHitInfo() {
    DDON_STUB("sCollision::SbcInfo::clearHitInfo")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::setHitScrInfoSbc(u32 HitSbcNo, u32 HitPartsID, u32 GetMatrixIDNow, u32 GetmatrixIDOld) {
    DDON_STUB("sCollision::SbcInfo::setHitScrInfoSbc")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::setHitScrInfoSbcForAllMove(u32 HitSbcNo, u32 GetMatrixIDNow, u32 GetmatrixIDOld) {
    DDON_STUB("sCollision::SbcInfo::setHitScrInfoSbcForAllMove")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::setHitScrInfoSbcPartsIndexForAllMove(u32 HitPartsIndex) {
    DDON_STUB("sCollision::SbcInfo::setHitScrInfoSbcPartsIndexForAllMove")
    /* stub */
}

void sCollision::SbcInfo::setHitScrInfoObject(uScrollCollisionGeometry* _pHitScrGeometry, u32 MatIDNow, u32 MatIDOld) {
    clearHitInfo();
    pHitScrGeometry = _pHitScrGeometry;
    FlgMove = _pHitScrGeometry->isMoveByScrMatrix();
    FlgResetSet = _pHitScrGeometry->isResetSetByScrMatrix();
    pMoveMatrix = _pHitScrGeometry->mScrMatrix.mpaMatrix[MatIDNow];
    pMoveMatrixO = _pHitScrGeometry->mScrMatrix.mpaMatrix[MatIDOld];
    pMoveMatrixInverse = _pHitScrGeometry->mScrMatrix.mpaMatrixInverse[MatIDNow];
    pMoveMatrixOInverse = _pHitScrGeometry->mScrMatrix.mpaMatrixInverse[MatIDOld];
}

void sCollision::SbcInfo::setHitScrInfoObjectGeomID(u32 HitGeometryID) {
    HitNodeGeomID = HitGeometryID;
}

void sCollision::SbcInfo::setHitScrInfoHeightField(u32 HitHeightFieldNo, u32 HitTriangleID, u32 u, u32 v) {
    clearHitInfo();
    FlgMove = false;
    FlgResetSet = true;
    HitHeightFieldHandle = HitHeightFieldNo;
    HitHeightFieldTriID = HitTriangleID;
    HitHeightFieldU = static_cast<s32>(u);
    HitHeightFieldV = static_cast<s32>(v);
}

void sCollision::SbcInfo::setHitScrInfoDyamicSbc(uDynamicSbc& HitDynamicSbc, u32 PartsID, u32 BvhID, u32 TriID) {
    clearHitInfo();
    FlgMove = true;
    FlgResetSet = false;
    pHitDSbc = &HitDynamicSbc;
    PartsNo = PartsID;
    RTriNo = TriID;
    DSbcBvhID = static_cast<unsigned short>(BvhID);
    FlgHitDynamicSbc = true;
}

bool sCollision::SbcInfo::isHitDynamicSbc() const {
    if (FlgHitDynamicSbc) {
        if (pHitDSbc != nullptr) {
            return pHitDSbc->mBeFlag <= 2u;
        }
    }
    return false;
}

__attribute__((weak)) MtVector3 sCollision::SbcInfo::getNormal() const {
    DDON_STUB("sCollision::SbcInfo::getNormal")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 sCollision::SbcInfo::getNormalW() const {
    DDON_STUB("sCollision::SbcInfo::getNormalW")
    __builtin_unreachable();
}

__attribute__((weak)) void sCollision::SbcInfo::getTriangle(MtVector3& p0, MtVector3& p1, MtVector3& p2) const {
    DDON_STUB("sCollision::SbcInfo::getTriangle")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::getTriangleW(MtTriangle& tri) const {
    DDON_STUB("sCollision::SbcInfo::getTriangleW")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::getTriangleW(MtVector3& p0, MtVector3& p1, MtVector3& p2) const {
    DDON_STUB("sCollision::SbcInfo::getTriangleW")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::getSbcTriangleW(MtVector3& p0, MtVector3& p1, MtVector3& p2) const {
    DDON_STUB("sCollision::SbcInfo::getSbcTriangleW")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::getDynamicSbcTriangle(MtTriangle& tri) const {
    DDON_STUB("sCollision::SbcInfo::getDynamicSbcTriangle")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::getDynamicSbcTriangle(MtVector3& p0, MtVector3& p1, MtVector3& p2) const {
    DDON_STUB("sCollision::SbcInfo::getDynamicSbcTriangle")
    /* stub */
}

MtVector3 sCollision::SbcInfo::getDynamicSbcNormal() const {
    return pHitDSbc->getTriangleNormal(PartsNo, DSbcBvhID, RTriNo);
}

__attribute__((weak)) u32 sCollision::SbcInfo::getDynamicSbcAttribute() const {
    DDON_STUB("sCollision::SbcInfo::getDynamicSbcAttribute")
    return {};
}

__attribute__((weak)) u32 sCollision::SbcInfo::getDynamicSbcUserAttribute(u32 AttributeID) const {
    DDON_STUB("sCollision::SbcInfo::getDynamicSbcUserAttribute")
    return {};
}

const MtGeomConvex* sCollision::SbcInfo::getBasicCollisionHitConvex() const {
    return pHitScrGeometry->getGeometry(HitNodeGeomID);
}

u32 sCollision::SbcInfo::getBasicCollisionAttribute() const {
    return pHitScrGeometry->getGeometryMaterial(HitNodeGeomID)->attribute;
}

u32 sCollision::SbcInfo::getBasicCollisionUserAttribute(u32 AttributeID) const {
    return pHitScrGeometry->getGeometryMaterial(HitNodeGeomID)->attr[AttributeID];
}

__attribute__((weak)) MtObject* sCollision::SbcInfo::getHitTargetOwner() {
    DDON_STUB("sCollision::SbcInfo::getHitTargetOwner")
    return nullptr;
}

inline sCollision::SbcInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcInfo::MyDTI sCollision::SbcInfo::DTI("sCollision::SbcInfo", &::sCollision::SbcInfoBase::DTI, 144ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::SbcInfo::MyDTI::newInstance() const {
    DDON_STUB("sCollision::SbcInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::SbcInfoBase::getDTI() const {
    return sCollision::SbcInfoBase::DTI;
}

sCollision::SbcInfoBase::~SbcInfoBase() {
}

void sCollision::SbcInfoBase::clearHitInfo() {
    SbcHandle = 0xFFFFFFFF;
    HitHeightFieldHandle = 0xFFFFFFFF;
    pHitScrGeometry = nullptr;
    FlgHitDynamicSbc = false;
}

sCollision::SbcInfoBase& sCollision::SbcInfoBase::operator=(const sCollision::SbcInfo& info) {
    // Approximate from the ELF
    SbcHandle = info.SbcHandle;
    SbcNo = info.SbcNo;
    PartsNo = info.PartsNo;
    HitLeafIndex = info.HitLeafIndex;
    RTriNo = info.RTriNo;
    pHitScrGeometry = info.pHitScrGeometry;
    HitHeightFieldHandle = info.HitHeightFieldHandle;
    HitHeightFieldU = info.HitHeightFieldU;
    HitHeightFieldV = info.HitHeightFieldV;
    HitHeightFieldTriID = info.HitHeightFieldTriID;
    return *this;
}

void sCollision::SbcInfoBase::copy(const sCollision::SbcInfoBase& src) {
    // Approximate from the ELF
    SbcHandle = src.SbcHandle;
    SbcNo = src.SbcNo;
    PartsNo = src.PartsNo;
    HitLeafIndex = src.HitLeafIndex;
    RTriNo = src.RTriNo;
    pHitScrGeometry = src.pHitScrGeometry;
    HitHeightFieldHandle = src.HitHeightFieldHandle;
    HitHeightFieldU = src.HitHeightFieldU;
    HitHeightFieldV = src.HitHeightFieldV;
    HitHeightFieldTriID = src.HitHeightFieldTriID;
    pHitDSbc = src.pHitDSbc;
    DSbcBvhID = src.DSbcBvhID;
    FlgHitDynamicSbc = src.FlgHitDynamicSbc;
}

__attribute__((weak)) void sCollision::SbcInfoBase::convertSbcInfo(sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::SbcInfoBase::convertSbcInfo")
    /* stub */
}

inline sCollision::SbcInfoBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcInfoBase::MyDTI sCollision::SbcInfoBase::DTI("sCollision::SbcInfoBase", &::MtObject::DTI, 72ul, 0u, 0u);

MtObject* sCollision::SbcInfoBase::MyDTI::newInstance() const {
    return new (16u) sCollision::SbcInfoBase;
}

const MtDTI& sCollision::ColliderPassiveNodeInfo::getDTI() const {
    return sCollision::ColliderPassiveNodeInfo::DTI;
}

sCollision::ColliderPassiveNodeInfo::~ColliderPassiveNodeInfo() {
}

inline sCollision::ColliderPassiveNodeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ColliderPassiveNodeInfo::MyDTI sCollision::ColliderPassiveNodeInfo::DTI("sCollision::ColliderPassiveNodeInfo", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* sCollision::ColliderPassiveNodeInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::ColliderPassiveNodeInfo;
}

const MtDTI& sCollision::ColliderActiveNodeInfo::getDTI() const {
    return sCollision::ColliderActiveNodeInfo::DTI;
}

sCollision::ColliderActiveNodeInfo::~ColliderActiveNodeInfo() {
}

inline sCollision::ColliderActiveNodeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ColliderActiveNodeInfo::MyDTI sCollision::ColliderActiveNodeInfo::DTI("sCollision::ColliderActiveNodeInfo", &::sCollision::ActiveNodeInfo::DTI, 96ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ColliderActiveNodeInfo::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ColliderActiveNodeInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ActiveNodeInfo::getDTI() const {
    return sCollision::ActiveNodeInfo::DTI;
}

sCollision::ActiveNodeInfo::~ActiveNodeInfo() {
}

inline sCollision::ActiveNodeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ActiveNodeInfo::MyDTI sCollision::ActiveNodeInfo::DTI("sCollision::ActiveNodeInfo", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* sCollision::ActiveNodeInfo::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sCollision::ActiveNodeInfo;
}

const MtDTI& sCollision::NodeList::getDTI() const {
    return sCollision::NodeList::DTI;
}

__attribute__((noinline)) sCollision::NodeList::~NodeList() {
    DDON_STUB("sCollision::NodeList::~NodeList")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::entryNode(sCollision::Node* pRegistNode) {
    DDON_STUB("sCollision::NodeList::entryNode")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::enumContact(sCollision::Node* pRegistNode, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, sCollision::OBJ_FILTER_FUNC_NODE pNodeFilteringCallback, sCollision::OBJ_FILTER_FUNC_GEOMETRY pGeometryFilteringCallback, u32 UserParam, u32 ContactType) {
    DDON_STUB("sCollision::NodeList::enumContact")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setupForSingleThread() {
    DDON_STUB("sCollision::NodeList::setupForSingleThread")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setupRegistNodeJob(u32 ThreadID) {
    DDON_STUB("sCollision::NodeList::setupRegistNodeJob")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setRegistActiveNodeInfoJob(u32 ThreadID) {
    DDON_STUB("sCollision::NodeList::setRegistActiveNodeInfoJob")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setupRegistDataNumTotal(u32 DummyU32) {
    DDON_STUB("sCollision::NodeList::setupRegistDataNumTotal")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setupNodeGroup(u32 DummyU32) {
    DDON_STUB("sCollision::NodeList::setupNodeGroup")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setupContinuousDataAll(u32 DummyU32) {
    DDON_STUB("sCollision::NodeList::setupContinuousDataAll")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setupContinuousData_Remove() {
    DDON_STUB("sCollision::NodeList::setupContinuousData_Remove")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setupContinuousData_Update() {
    DDON_STUB("sCollision::NodeList::setupContinuousData_Update")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::setupContinuousData_Add() {
    DDON_STUB("sCollision::NodeList::setupContinuousData_Add")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::executeContact(bool FlgMultiThread) {
    DDON_STUB("sCollision::NodeList::executeContact")
    /* stub */
}

__attribute__((weak)) void sCollision::NodeList::executeContactEnd(bool FlgMultiThread) {
    DDON_STUB("sCollision::NodeList::executeContactEnd")
    /* stub */
}

__attribute__((weak)) bool sCollision::NodeList::setNodeListBufSize(u32 entrySize, u32 requestSize) {
    DDON_STUB("sCollision::NodeList::setNodeListBufSize")
    return {};
}

void sCollision::NodeList::removeWorkBuffer() {
    // Approximate from the ELF
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mActiveNodeNoUseArray[i].mLength != 0) {
            v1_0 = mActiveNodeNoUseArray[i].mLength;
            i1_7 = 0;
            for (;;) {
                if (mActiveNodeNoUseArray[i].mpArray[i1_7] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mActiveNodeNoUseArray[i].mpArray[i1_7];
                    v2_0 = mActiveNodeNoUseArray[i].mLength;
                }
                if ((i1_7 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mActiveNodeNoUseArray[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mActiveNodeNoUseArray[i].mpArray));
        }
        mActiveNodeNoUseArray[i].mpArray = nullptr;
        mActiveNodeNoUseArray[i].mBufsiz = 0;
        mActiveNodeNoUseArray[i].mLength = 0;
        if ((i + 1u) != 19) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mNodeGroupArray.mLength != 0) {
        u32 v6_0 = mNodeGroupArray.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mNodeGroupArray.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mNodeGroupArray.mpArray[i6_3];
                v7_0 = mNodeGroupArray.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNodeGroupArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeGroupArray.mpArray));
    }
    mNodeGroupArray.mpArray = nullptr;
    mNodeGroupArray.mBufsiz = 0;
    mNodeGroupArray.mLength = 0;
    if (mNodeGroupNoUseArray.mLength != 0) {
        u32 v9_0 = mNodeGroupNoUseArray.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mNodeGroupNoUseArray.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mNodeGroupNoUseArray.mpArray[i9_3];
                v10_0 = mNodeGroupNoUseArray.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNodeGroupNoUseArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeGroupNoUseArray.mpArray));
    }
    mNodeGroupNoUseArray.mpArray = nullptr;
    mNodeGroupNoUseArray.mBufsiz = 0;
    mNodeGroupNoUseArray.mLength = 0;
    mPassiveNodeBVH.removeWorkBuffer();
    mContinuousPassiveNodeBVH.removeWorkBuffer();
}

nCollision::cCollisionNodeGroup* sCollision::NodeList::createNewCollisionNodeGroupForPassive() {
    // Approximate from the ELF
    u32 t0 = mNodeGroupNoUseArray.mLength;
    nCollision::cCollisionNodeGroup* v2_10;
    if (t0 != 0) {
        nCollision::cCollisionNodeGroup* pNewNodeGroup = static_cast<nCollision::cCollisionNodeGroup*>(mNodeGroupNoUseArray.mpArray[t0 - 1u]);
        pNewNodeGroup->clearGroup();
        if (mNodeGroupNoUseArray.mAutoDelete) {
            if (mNodeGroupNoUseArray.mpArray[t0 - 1u] != nullptr) {
                delete mNodeGroupNoUseArray.mpArray[t0 - 1u];
            }
        }
        u32 v0_0 = mNodeGroupNoUseArray.mLength;
        if (t0 < v0_0) {
            for (u32 v0_3 = t0;;) {
                mNodeGroupNoUseArray.mpArray[v0_3 - 1u] = mNodeGroupNoUseArray.mpArray[v0_3];
                if (v0_0 != (v0_3 + 1u)) {
                    v0_3 = v0_3 + 1u;
                } else {
                    break;
                }
            }
        }
        mNodeGroupNoUseArray.mLength = v0_0 - 1u;
        v2_10 = pNewNodeGroup;
    } else {
        v2_10 = new (16u) nCollision::cCollisionNodeGroup;
    }
    u32 t2 = mNodeGroupArray.mLength;
    u32 t3 = mNodeGroupArray.mBufsiz;
    if (t2 < t3) {
        mNodeGroupArray.mLength = t2 + 1u;
        mNodeGroupArray.mpArray[t2] = static_cast<MtObject*>(v2_10);
    } else {
        void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
        memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
        memcpy(t4, static_cast<const void*>(mNodeGroupArray.mpArray), static_cast<size_t>(mNodeGroupArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeGroupArray.mpArray));
        mNodeGroupArray.mpArray = static_cast<MtObject* *>(t4);
        mNodeGroupArray.mBufsiz = t3 + 32u;
        u32 t5 = mNodeGroupArray.mLength;
        mNodeGroupArray.mLength = t5 + 1u;
        mNodeGroupArray.mpArray[t5] = static_cast<MtObject*>(v2_10);
    }
    return v2_10;
}

__attribute__((weak)) void sCollision::NodeList::executeTargetActiveNodeContact(uintptr TargetActiveNodePtrData) {
    DDON_STUB("sCollision::NodeList::executeTargetActiveNodeContact")
    /* stub */
}

__attribute__((weak)) u32 sCollision::NodeList::executeTargetRequestNodeContact_BvhCallback(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    DDON_STUB("sCollision::NodeList::executeTargetRequestNodeContact_BvhCallback")
    return {};
}

__attribute__((weak)) u32 sCollision::NodeList::executeTargetRequestNodeContact_ContiuousBvhCallback(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    DDON_STUB("sCollision::NodeList::executeTargetRequestNodeContact_ContiuousBvhCallback")
    return {};
}

__attribute__((weak)) void sCollision::NodeList::hitCheckCallback(nCollision::cCollisionNode& ActiveNode, nCollision::cCollisionNode& PassiveNode, u32 HitActiveNodeGeometryIndex, u32 HitPassiveNodeGeometryIndex, MtContact& Contact, void* pSendParam) {
    DDON_STUB("sCollision::NodeList::hitCheckCallback")
    /* stub */
}

__attribute__((weak)) bool sCollision::NodeList::filteringCheckCallbackNode(nCollision::cCollisionNode& ActiveNode, nCollision::cCollisionNode& PassiveNode, void* pUserPtr) {
    DDON_STUB("sCollision::NodeList::filteringCheckCallbackNode")
    return {};
}

__attribute__((weak)) bool sCollision::NodeList::filteringCheckCallbackGeometry(nCollision::cCollisionNode& ActiveNode, nCollision::cCollisionNode& PassiveNode, u32 HitActiveNodeGeometryIndex, u32 HitPassiveNodeGeometryIndex, void* pUserPtr) {
    DDON_STUB("sCollision::NodeList::filteringCheckCallbackGeometry")
    return {};
}

__attribute__((weak)) void sCollision::NodeList::executeTargetRequestNodeContactEnd(uintptr TargetActiveNodePtrData) {
    DDON_STUB("sCollision::NodeList::executeTargetRequestNodeContactEnd")
    /* stub */
}

inline sCollision::NodeList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::NodeList::MyDTI sCollision::NodeList::DTI("sCollision::NodeList", &::MtObject::DTI, 4640ul, 0u, 0u);

MtObject* sCollision::NodeList::MyDTI::newInstance() const {
    return new (16u) sCollision::NodeList;
}

const MtDTI& sCollision::Param::getDTI() const {
    return sCollision::Param::DTI;
}

__attribute__((weak)) void sCollision::Param::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(sCollision::Param::DTI)->memFree(p_addr);
}

sCollision::Param::Param(const u32 _type, const u32 _filter, const sCollision::CONTACT_CALLBACK pf, const u32 iparam, u32 icorrectionNum, MtObject* ipobj, bool iadjmvRelSetEnable, u32 _checkGroupBit, u32 icontact_mode, bool iadjAntiStopEnable) {
    DDON_STUB("sCollision::Param::Param")
    /* stub */
}

sCollision::Param::~Param() {
}

void sCollision::Param::setOwnerModelPtr(MtObject* _pOwnerModel) {
    mpOwnerModel = _pOwnerModel;
}

void sCollision::Param::startCallback(const sCollision::ScrCollisionInfo& NowScrCollisionInfo, const sCollision::SbcInfo& sbc) const {
    if (pObject == nullptr) {
        return;
    }
    if (pFunc != static_cast<const sCollision::CONTACT_CALLBACK>(0)) {
        (pObject->*pFunc)(sbc, param);
    } else {
        if (pCallbackFunctionEx != static_cast<const sCollision::CONTACT_CALLBACK_EX>(0)) {
            (pObject->*pCallbackFunctionEx)(NowScrCollisionInfo, sbc, param);
        }
    }
}

void sCollision::Param::setAdjustPositionContactMode(u32 icontact_mode, bool FlgContinuationCharaMode) {
    if (FlgContinuationCharaMode) {
        if (static_cast<int>(contact_mode) <= -1) {
            contact_mode = icontact_mode | 0x80000000u;
        } else {
            contact_mode = icontact_mode;
        }
    } else {
        contact_mode = icontact_mode;
    }
}

void sCollision::Param::setAdjustPositionCharaSetting(bool FlgJumpMode, f32 VibrationStopDotArea) {
    contact_mode = !FlgJumpMode ? (contact_mode | 0x80000000u) : (contact_mode | 0xC0000000u);
    FlgAdjPosWallStop = !FlgJumpMode;
    FlgAdjPosWallStopForceAttrOnly = false;
    adjPosWallHitDownLen = 0.0f;
    adjPosEpsilon = sCollision::EPSILON_HI_LOOSELY;
    adjPosCharaVibrationStopDotArea = VibrationStopDotArea;
}

const MtLineSegment& sCollision::Param::getAdjPosCheckAxisLS() const {
    return AdjPosAxisCheckLS;
}

bool sCollision::Param::isRegistAdjPosAxisLSCheck() const {
    return AdjPosRegistAxisCollisionCheckMode == 1;
}

__attribute__((weak)) const MtSphere& sCollision::Param::getAdjPosCheckAxisSphere() const {
    return AdjPosAxisCheckSphere;
}

__attribute__((weak)) const MtVector3& sCollision::Param::getAdjPosCheckAxisSphereMoveVector() const {
    return AdjPosAxisCheckConvexMoveVec;
}

__attribute__((weak)) bool sCollision::Param::isRegistAdjPosAxisSphereCheck() const {
    return AdjPosRegistAxisCollisionCheckMode == 2;
}

sCollision::Param& sCollision::Param::operator=(const sCollision::Param& src) {
    // Approximate from the ELF
    type = src.type;
    filter = src.filter;
    checkGroupBit = src.checkGroupBit;
    hitTarget = src.hitTarget;
    pObject = src.pObject;
    const unsigned long t0 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&src) + 48);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 56) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&src) + 56);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48) = t0;
    param = src.param;
    mpScrFilteringCallbackOwnerObject = src.mpScrFilteringCallbackOwnerObject;
    const unsigned long t1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&src) + 96);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 104) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&src) + 104);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 96) = t1;
    mpScrFilteringCallbackFunctionParam = src.mpScrFilteringCallbackFunctionParam;
    mSkipTarget = src.mSkipTarget;
    mpSkipTargetPhase0 = src.mpSkipTargetPhase0;
    mpSkipTargetPhase1 = src.mpSkipTargetPhase1;
    FlgEnableFlatEdgeCheck = src.FlgEnableFlatEdgeCheck;
    contact_mode = src.contact_mode;
    correctionNum = src.correctionNum;
    adjPosRepairSinkInAvailNum = src.adjPosRepairSinkInAvailNum;
    adjPosEpsilon = src.adjPosEpsilon;
    adjConvexLimitP0 = src.adjConvexLimitP0;
    adjConvexLimitP1 = src.adjConvexLimitP1;
    adjConvexLimitR = src.adjConvexLimitR;
    adjPosWallHitDownLen = src.adjPosWallHitDownLen;
    adjPosVibrationStopDotArea = src.adjPosVibrationStopDotArea;
    adjPosVibrationStopCheckMoveLenSq = src.adjPosVibrationStopCheckMoveLenSq;
    adjPosCharaVibrationStopDotArea = src.adjPosCharaVibrationStopDotArea;
    AdjPosRegistAxisCollisionCheckMode = src.AdjPosRegistAxisCollisionCheckMode;
    AdjPosAxisCheckLS.p0.x = src.AdjPosAxisCheckLS.p0.x;
    AdjPosAxisCheckLS.p0.y = src.AdjPosAxisCheckLS.p0.y;
    AdjPosAxisCheckLS.p0.z = src.AdjPosAxisCheckLS.p0.z;
    AdjPosAxisCheckLS.p0.pad_ = 0.0f;
    AdjPosAxisCheckLS.p1.x = src.AdjPosAxisCheckLS.p1.x;
    AdjPosAxisCheckLS.p1.y = src.AdjPosAxisCheckLS.p1.y;
    AdjPosAxisCheckLS.p1.z = src.AdjPosAxisCheckLS.p1.z;
    AdjPosAxisCheckLS.p1.pad_ = 0.0f;
    AdjPosAxisCheckSphere = src.AdjPosAxisCheckSphere;
    AdjPosAxisCheckConvexMoveVec.x = src.AdjPosAxisCheckConvexMoveVec.x;
    AdjPosAxisCheckConvexMoveVec.y = src.AdjPosAxisCheckConvexMoveVec.y;
    AdjPosAxisCheckConvexMoveVec.z = src.AdjPosAxisCheckConvexMoveVec.z;
    AdjPosAxisCheckConvexMoveVec.pad_ = 0.0f;
    FlgAdjPosWallEdgeStop = src.FlgAdjPosWallEdgeStop;
    FlgAdjPosLsNoHitFallFlickEnable = src.FlgAdjPosLsNoHitFallFlickEnable;
    FlgAdjPosForceWallFlick = src.FlgAdjPosForceWallFlick;
    FlgAdjPosAntiStopEnable = src.FlgAdjPosAntiStopEnable;
    FlgAdjPosWallStop = src.FlgAdjPosWallStop;
    FlgAdjPosWallStopForceAttrOnly = src.FlgAdjPosWallStopForceAttrOnly;
    FlgPathBackSinkIn = src.FlgPathBackSinkIn;
    FlgObjHitEnable = src.FlgObjHitEnable;
    FlgSkinMeshEnable = src.FlgSkinMeshEnable;
    adjPosMvMode = src.adjPosMvMode;
    FlgInsideAdjustPositionOK = src.FlgInsideAdjustPositionOK;
    return *this;
}

void sCollision::Param::setCollisionTarget(u32 _type, u32 _filter, u32 _checkGroupBit, bool _FlgObjHitEnable) {
    type = _type;
    filter = _filter;
    checkGroupBit = _checkGroupBit;
    FlgObjHitEnable = true;
}

__attribute__((weak)) void sCollision::Param::setCallbackEx(MtObject* pCallbackFunctionOwner, const sCollision::CONTACT_CALLBACK_EX pCallbackFuncEx, const uintptr FunctionParam) {
    DDON_STUB("sCollision::Param::setCallbackEx")
    /* stub */
}

inline sCollision::Param::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Param::MyDTI sCollision::Param::DTI("sCollision::Param", &::MtObject::DTI, 288ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::Param::MyDTI::newInstance() const {
    DDON_STUB("sCollision::Param::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ScrCollisionInfo::getDTI() const {
    return sCollision::ScrCollisionInfo::DTI;
}

sCollision::ScrCollisionInfo::ScrCollisionInfo(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans) {
    DDON_STUB("sCollision::ScrCollisionInfo::ScrCollisionInfo")
    /* stub */
}

sCollision::ScrCollisionInfo::~ScrCollisionInfo() {
    // Approximate from the ELF
}

__attribute__((weak)) void sCollision::ScrCollisionInfo::getBoundingAABBByOrg(MtAABB& aabb_out) {
    DDON_STUB("sCollision::ScrCollisionInfo::getBoundingAABBByOrg")
    /* stub */
}

__attribute__((weak)) void sCollision::ScrCollisionInfo::getBoundingAABBByTrans(MtAABB& aabb_out) {
    DDON_STUB("sCollision::ScrCollisionInfo::getBoundingAABBByTrans")
    /* stub */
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

inline sCollision::ScrCollisionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfo::MyDTI sCollision::ScrCollisionInfo::DTI("sCollision::ScrCollisionInfo", &::sCollision::ScrCollisionInfoBase::DTI, 480ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfo::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ScrCollisionInfoBase::getDTI() const {
    return sCollision::ScrCollisionInfoBase::DTI;
}

sCollision::ScrCollisionInfoBase::~ScrCollisionInfoBase() {
    DDON_STUB("sCollision::ScrCollisionInfoBase::~ScrCollisionInfoBase")
    /* stub */
}

inline sCollision::ScrCollisionInfoBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoBase::MyDTI sCollision::ScrCollisionInfoBase::DTI("sCollision::ScrCollisionInfoBase", &::MtObject::DTI, 320ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfoBase::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfoBase::MyDTI::newInstance")
    return nullptr;
}

sCollision::PreTraverseInfo::PreTraverseInfo() {
    pData = nullptr;
    DataNum = 0;
    FlgFailed = false;
}

sCollision::PreTraverseInfo::~PreTraverseInfo() {
    if ((sCollision::mpInstance) == nullptr) {
        return;
    }
    (sCollision::mpInstance)->mPreTraverseAllocator.MtCollisionUtil::MtLocalBlockAllocator::memFree(static_cast<void*>(pData));
    DataNum = 0;
}

const MtDTI& sCollision::ScrCollisionInfoFind::getDTI() const {
    return sCollision::ScrCollisionInfoFind::DTI;
}

sCollision::ScrCollisionInfoFind::ScrCollisionInfoFind(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans, sCollision::TriangleInfo* _pTriangleInfo) {
    DDON_STUB("sCollision::ScrCollisionInfoFind::ScrCollisionInfoFind")
    /* stub */
}

sCollision::ScrCollisionInfoFind::~ScrCollisionInfoFind() {
    // Approximate from the ELF
}

__attribute__((weak)) MtVector3 sCollision::ScrCollisionInfoFind::getHitNormalWorld(const sCollision::SbcInfo& info) const {
    DDON_STUB("sCollision::ScrCollisionInfoFind::getHitNormalWorld")
    __builtin_unreachable();
}

inline sCollision::ScrCollisionInfoFind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoFind::MyDTI sCollision::ScrCollisionInfoFind::DTI("sCollision::ScrCollisionInfoFind", &::sCollision::ScrCollisionInfo::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfoFind::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfoFind::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ScrCollisionInfoCastConvex::getDTI() const {
    return sCollision::ScrCollisionInfoCastConvex::DTI;
}

sCollision::ScrCollisionInfoCastConvex::ScrCollisionInfoCastConvex() {
    DDON_STUB("sCollision::ScrCollisionInfoCastConvex::ScrCollisionInfoCastConvex")
    /* stub */
}

sCollision::ScrCollisionInfoCastConvex::ScrCollisionInfoCastConvex(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans, sCollision::TriangleInfo* _pTriangleInfo, f32 _HitEpsilon) {
    DDON_STUB("sCollision::ScrCollisionInfoCastConvex::ScrCollisionInfoCastConvex")
    /* stub */
}

sCollision::ScrCollisionInfoCastConvex::~ScrCollisionInfoCastConvex() {
    // Approximate from the ELF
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

inline sCollision::ScrCollisionInfoCastConvex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoCastConvex::MyDTI sCollision::ScrCollisionInfoCastConvex::DTI("sCollision::ScrCollisionInfoCastConvex", &::sCollision::ScrCollisionInfoFind::DTI, 624ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfoCastConvex::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfoCastConvex::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ScrCollisionInfoAdjustPosition::getDTI() const {
    return sCollision::ScrCollisionInfoAdjustPosition::DTI;
}

sCollision::ScrCollisionInfoAdjustPosition::ScrCollisionInfoAdjustPosition(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans, sCollision::TriangleInfo* _pTriangleInfo, f32 _HitEpsilon, f32 _HitRetValue, bool _FlgAntiStopEnable) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::ScrCollisionInfoAdjustPosition")
    /* stub */
}

sCollision::ScrCollisionInfoAdjustPosition::~ScrCollisionInfoAdjustPosition() {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::~ScrCollisionInfoAdjustPosition")
    /* stub */
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckProgram(const sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckProgram")
    return {};
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckBeforeMoveFunc(MtGeometry* pTraverseGeom, const sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckBeforeMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckBeforeResetFunc(MtGeometry* pTraverseGeom, const sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runAxisLSHitCheckBeforeResetFunc")
    return {};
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

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckProgram(const sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckProgram")
    return {};
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckBeforeMoveFunc(MtGeometry* pTraverseGeom, const sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckBeforeMoveFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckBeforeResetFunc(MtGeometry* pTraverseGeom, const sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runAxisSphereHitCheckBeforeResetFunc")
    return {};
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runAxisHitCheckForBasicSCR(const MtGeometry& TargetGeometry) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runAxisHitCheckForBasicSCR")
    return {};
}

__attribute__((weak)) bool sCollision::ScrCollisionInfoAdjustPosition::getSystemAxisHitLS(MtLineSegment& retLS) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::getSystemAxisHitLS")
    return {};
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoAdjustPosition::runSystemAxisLSHitCheckProgram(const sCollision::SbcInfo& info) {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::runSystemAxisLSHitCheckProgram")
    return {};
}

__attribute__((weak)) void sCollision::ScrCollisionInfoAdjustPosition::adjustmentAxisHitResult() {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::adjustmentAxisHitResult")
    /* stub */
}

inline sCollision::ScrCollisionInfoAdjustPosition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoAdjustPosition::MyDTI sCollision::ScrCollisionInfoAdjustPosition::DTI("sCollision::ScrCollisionInfoAdjustPosition", &::sCollision::ScrCollisionInfoCastConvex::DTI, 1136ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfoAdjustPosition::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfoAdjustPosition::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ScrCollisionInfoGetAreaPoly::getDTI() const {
    return sCollision::ScrCollisionInfoGetAreaPoly::DTI;
}

sCollision::ScrCollisionInfoGetAreaPoly::ScrCollisionInfoGetAreaPoly(const MtVector3& _cpos, const MtVector3& _cspeed, MtGeometry* _pGeomOrg, MtGeometry* _pGeomTrans, u32 _ArraySize, bool _FlgCullingEnable, const MtVector3& _CullingNormal, f32 _CullingArea) {
    DDON_STUB("sCollision::ScrCollisionInfoGetAreaPoly::ScrCollisionInfoGetAreaPoly")
    /* stub */
}

sCollision::ScrCollisionInfoGetAreaPoly::~ScrCollisionInfoGetAreaPoly() {
    DDON_STUB("sCollision::ScrCollisionInfoGetAreaPoly::~ScrCollisionInfoGetAreaPoly")
    /* stub */
}

inline sCollision::ScrCollisionInfoGetAreaPoly::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoGetAreaPoly::MyDTI sCollision::ScrCollisionInfoGetAreaPoly::DTI("sCollision::ScrCollisionInfoGetAreaPoly", &::sCollision::ScrCollisionInfo::DTI, 640ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfoGetAreaPoly::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfoGetAreaPoly::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ScrCollisionInfoOriginal::getDTI() const {
    return sCollision::ScrCollisionInfoOriginal::DTI;
}

sCollision::ScrCollisionInfoOriginal::ScrCollisionInfoOriginal(MtObject* _pCallbackOwnerObj, sCollision::CONTACT_CALLBACK_ORGFUNC _pScrHitCallback, sCollision::CONTACT_CALLBACK_ORGFUNC_PARTS _pScrPartsHitCallback, uintptr _CallbackParam) {
    DDON_STUB("sCollision::ScrCollisionInfoOriginal::ScrCollisionInfoOriginal")
    /* stub */
}

sCollision::ScrCollisionInfoOriginal::~ScrCollisionInfoOriginal() {
    // Approximate from the ELF
}

__attribute__((weak)) u32 sCollision::ScrCollisionInfoOriginal::runCallback(const sCollision::SbcInfo& info, u32 GeometryIndex) {
    DDON_STUB("sCollision::ScrCollisionInfoOriginal::runCallback")
    return {};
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

inline sCollision::ScrCollisionInfoOriginal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoOriginal::MyDTI sCollision::ScrCollisionInfoOriginal::DTI("sCollision::ScrCollisionInfoOriginal", &::sCollision::ScrCollisionInfo::DTI, 528ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfoOriginal::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfoOriginal::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ScrCollisionInfoPreTraverse::getDTI() const {
    return sCollision::ScrCollisionInfoPreTraverse::DTI;
}

sCollision::ScrCollisionInfoPreTraverse::ScrCollisionInfoPreTraverse() {
    DDON_STUB("sCollision::ScrCollisionInfoPreTraverse::ScrCollisionInfoPreTraverse")
    /* stub */
}

sCollision::ScrCollisionInfoPreTraverse::~ScrCollisionInfoPreTraverse() {
    // Approximate from the ELF
}

inline sCollision::ScrCollisionInfoPreTraverse::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoPreTraverse::MyDTI sCollision::ScrCollisionInfoPreTraverse::DTI("sCollision::ScrCollisionInfoPreTraverse", &::sCollision::ScrCollisionInfo::DTI, 496ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfoPreTraverse::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfoPreTraverse::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::ScrCollisionInfoFind4::getDTI() const {
    return sCollision::ScrCollisionInfoFind4::DTI;
}

sCollision::ScrCollisionInfoFind4::~ScrCollisionInfoFind4() {
    // Approximate from the ELF
}

inline sCollision::ScrCollisionInfoFind4::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ScrCollisionInfoFind4::MyDTI sCollision::ScrCollisionInfoFind4::DTI("sCollision::ScrCollisionInfoFind4", &::sCollision::ScrCollisionInfoBase::DTI, 624ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::ScrCollisionInfoFind4::MyDTI::newInstance() const {
    DDON_STUB("sCollision::ScrCollisionInfoFind4::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::cSystemInitializeParam::getDTI() const {
    return sCollision::cSystemInitializeParam::DTI;
}

sCollision::cSystemInitializeParam::cSystemInitializeParam() {
    DDON_STUB("sCollision::cSystemInitializeParam::cSystemInitializeParam")
    /* stub */
}

sCollision::cSystemInitializeParam::~cSystemInitializeParam() {
}

void sCollision::cSystemInitializeParam::setSbcMaxNum(u32 SbcNum) {
    mSbcMaxNum = SbcNum;
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcNoMoveAll(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcNoMoveAll[SbcGroupIndex];
    } else {
        return 0;
    }
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcStopAll(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcStopAll[SbcGroupIndex];
    } else {
        return 0;
    }
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcMoveAll(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcMoveAll[SbcGroupIndex];
    } else {
        return 0;
    }
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcStopParts(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcStopParts[SbcGroupIndex];
    } else {
        return 0;
    }
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcMoveParts(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcMoveParts[SbcGroupIndex];
    } else {
        return 0;
    }
}

void sCollision::cSystemInitializeParam::setColliderNodeListMaxNum(u32 ColliderNodeListNum) {
    mColliderNodeListMaxNum = ColliderNodeListNum;
}

inline sCollision::cSystemInitializeParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSystemInitializeParam::MyDTI sCollision::cSystemInitializeParam::DTI("sCollision::cSystemInitializeParam", &::MtObject::DTI, 680ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::cSystemInitializeParam::MyDTI::newInstance() const {
    DDON_STUB("sCollision::cSystemInitializeParam::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::SbcLockInfo::getDTI() const {
    return sCollision::SbcLockInfo::DTI;
}

sCollision::SbcLockInfo::~SbcLockInfo() {
    // Approximate from the ELF
}

inline sCollision::SbcLockInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcLockInfo::MyDTI sCollision::SbcLockInfo::DTI("sCollision::SbcLockInfo", &::sCollision::SbcInfo::DTI, 272ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::SbcLockInfo::MyDTI::newInstance() const {
    DDON_STUB("sCollision::SbcLockInfo::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<sCollision::ColliderActiveNodeInfo>::~MtTypedArray();

template MtTypedArray<sCollision::ColliderPassiveNodeInfo>::~MtTypedArray();

template MtTypedArray<sCollision::SbcObject::cRegisterInfo>::~MtTypedArray();

template MtTypedArray<sCollision::cSbcSkinMesh::cRegisterInfo>::~MtTypedArray();

