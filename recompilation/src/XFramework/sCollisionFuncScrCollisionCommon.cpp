// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <float.h>
#include <string.h>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionGjk.h"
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
#include "cBVHCollision.h"
#include "cDynamicBVHCollision.h"
#include "cGridCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "nPhysicsThread.h"
#include "rCollision.h"
#include "rCollisionHeightField.h"
#include "sMain.h"
#include "uDynamicSbc.h"
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool sCollision::isRegistMoveSCR(u32 TargetGroupBit) {
    for (u32 i = 0; i < 32; i++) {
        if (TargetGroupBit & (1 << i)) {
            cDynamicBVHCollision& DBVTMoveSbcAll = mSbcArray.getBroadPhaseDBVTMoveForAllSbc(i);
            cDynamicBVHCollision& DBVTMoveSbc = getScrBroadPhaseDBVTMoveForSbcParts(i);
            cDynamicBVHCollision& DBVTMoveBasicSCR = getScrBroadPhaseDBVTMoveForBasicSCR(i);
            if (DBVTMoveSbcAll.isEnableRoot() || DBVTMoveSbc.isEnableRoot() || DBVTMoveBasicSCR.isEnableRoot()) {
                return true;
            }
        }
    }
    return false;
}

u32 sCollision::isEnableMoveScr(const MtGeomAABB& CheckAreaAABB, const sCollision::Param& param) {
    const u32 checkGroupBit = param.checkGroupBit;
    for (u32 i = 0; i < 32; i++) {
        if (checkGroupBit & (1 << i)) {
            cDynamicBVHCollision& SbcTreeAll = mSbcArray.getBroadPhaseDBVTMoveForAllSbc(i);
            if (SbcTreeAll.traverseConst(CheckAreaAABB, this, (cDynamicBVHCollision::TRAVERSE_CALLBACK_CONST)&sCollision::callbackDBVT_EnableAllMoveScrAABB, &param, false, 0xffffffff) != 0) {
                return 1;
            }
            cDynamicBVHCollision& SbcTree = getScrBroadPhaseDBVTMoveForSbcParts(i);
            if (SbcTree.traverseConst(CheckAreaAABB, this, (cDynamicBVHCollision::TRAVERSE_CALLBACK_CONST)&sCollision::callbackDBVT_EnableMoveScrAABB, &param, false, 0xffffffff) != 0) {
                return 1;
            }
            cDynamicBVHCollision& BasicScrTree = getScrBroadPhaseDBVTMoveForBasicSCR(i);
            if (BasicScrTree.traverseConst(CheckAreaAABB, this, (cDynamicBVHCollision::TRAVERSE_CALLBACK_CONST)&sCollision::callbackDBVT_EnableBasicScrAABB, &param, false, 0xffffffff) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

u32 sCollision::callbackDBVT_EnableAllMoveScrAABB(MtGeometry& TraverseGeometry, MtObject* pLeaf, const void* pUserPtr) {
    MtAABB TraverseAABB;
    TraverseGeometry.getBoundingAABB(TraverseAABB);
    Sbc* pSbc = static_cast<Sbc*>(pLeaf);
    const Param& param = *static_cast<const Param*>(pUserPtr);
    const u32 TargetType = param.type;
    const u64 TargetGroup = param.checkGroupBit;
    const MtObject* pNonTargetOwner = param.mpOwnerModel;
    const Sbc* pHitSkipSbc = static_cast<Sbc*>(param.getHitSkipObject0(Param::SKIP_TARGET_SBC));
    if (pSbc == nullptr || !pSbc->isTargetSbc(TargetType, TargetGroup, pNonTargetOwner, pHitSkipSbc)) {
        return 0;
    }
    if (!pSbc->isSbcMove()) {
        return 0;
    }
    return !pSbc->isSbcMatResetSet();
}

u32 sCollision::callbackDBVT_EnableMoveScrAABB(MtGeometry& TraverseGeometry, MtObject* pLeaf, const void* pUserPtr) {
    MtAABB TraverseAABB;
    TraverseGeometry.getBoundingAABB(TraverseAABB);
    Sbc::Parts* pParts = static_cast<Sbc::Parts*>(pLeaf);
    Sbc* pSbc = pParts->getOwnerSbc();
    const Param& param = *static_cast<const Param*>(pUserPtr);
    const u32 TargetType = param.type;
    const u64 TargetGroup = param.checkGroupBit;
    const MtObject* pNonTargetOwner = param.mpOwnerModel;
    const Sbc* pHitSkipSbc = static_cast<Sbc*>(param.getHitSkipObject0(Param::SKIP_TARGET_SBC));
    if (pSbc != nullptr && !pSbc->isTargetSbc(TargetType, TargetGroup, pNonTargetOwner, pHitSkipSbc)) {
        return 0;
    }
    if (!pParts->isMove()) {
        return 0;
    }
    return !pParts->isMatResetSet();
}

u32 sCollision::callbackDBVT_EnableBasicScrAABB(MtGeometry& TraverseGeometry, MtObject* pLeaf, const void* pUserPtr) {
    const Param& ColParam = static_cast<const Param&>(*pLeaf);
    if ((ColParam.filter & 1031u) == 1026) {
        const u32 TargetType = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pUserPtr) + 8);
        if (static_cast<uScrollCollisionGeometry*>(pLeaf)->isMoveByScrMatrix()) {
            if (!static_cast<uScrollCollisionGeometry*>(pLeaf)->isResetSetByScrMatrix()) {
                return static_cast<uScrollCollisionGeometry*>(pLeaf)->isScrTarget(TargetType, 1u);
            }
        }
        return 0;
    } else {
        return 0;
    }
}

MtGeomConvex* sCollision::getTraverseGeometry(sCollision::ScrCollisionInfo& SrcInfo, u32 CopyItemIndex, bool FlgAxisUse) {
    u32 t0 = sMain::getInstance()->getJobThreadIndex();
    if (t0 == 0xffffffff) {
        t0 = sMain::getInstance()->getDelayJobThreadIndex();
        if (t0 != 0xffffffff) {
            t0 += 6;
        } else {
            t0 = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            t0 = t0 != 0xffffffff ? t0 + 12 : 18;
        }
    }
    const u32 ThreadIndex = t0;
    const MtVector3& cpos = SrcInfo.cpos;
    const MtVector3& cspeed = SrcInfo.cspeed;
    MtGeomAABB& GeomAABB = mCloneGeomAABB[CopyItemIndex][ThreadIndex];
    switch (SrcInfo.pGeomOrg->mType) {
    case MtGeometry::TYPE_SPHERE: {
        const MtSphere& sphere = static_cast<MtGeomSphere*>(SrcInfo.pGeomOrg)->mSphere;
        const MtSphere sphereP = sphere + cpos;
        const MtSphere spherePS = sphereP + cspeed;
        MtAABB aabbP;
        sphereP.getBoundingAABB(aabbP);
        MtAABB aabbPS;
        spherePS.getBoundingAABB(aabbPS);
        GeomAABB.mAABB.minpos = aabbP.minpos.minimize(aabbPS.minpos);
        GeomAABB.mAABB.maxpos = aabbP.maxpos.maximize(aabbPS.maxpos);
        break;
    }
    case MtGeometry::TYPE_CAPSULE: {
        MtCapsule& capsule = static_cast<MtGeomCapsule*>(SrcInfo.pGeomOrg)->mCapsule;
        const MtCapsule capsuleP = capsule + cpos;
        const MtCapsule capsulePS = capsuleP + cspeed;
        MtAABB aabbP;
        capsuleP.getBoundingAABB(aabbP);
        MtAABB aabbPS;
        capsulePS.getBoundingAABB(aabbPS);
        GeomAABB.mAABB.minpos = aabbP.minpos.minimize(aabbPS.minpos);
        GeomAABB.mAABB.maxpos = aabbP.maxpos.maximize(aabbPS.maxpos);
        break;
    }
    case MtGeometry::TYPE_AABB: {
        MtAABB& aabb = static_cast<MtGeomAABB*>(SrcInfo.pGeomOrg)->mAABB;
        const MtAABB aabbP = aabb + cpos;
        const MtAABB aabbPS = aabbP + cspeed;
        GeomAABB.mAABB.minpos = aabbP.minpos.minimize(aabbPS.minpos);
        GeomAABB.mAABB.maxpos = aabbP.maxpos.maximize(aabbPS.maxpos);
        break;
    }
    default:
        return nullptr;
    }
    if (FlgAxisUse && SrcInfo.getDTI().getID() == ScrCollisionInfoAdjustPosition::DTI.getID()) {
        ScrCollisionInfoAdjustPosition& SrcInfoAdj = static_cast<ScrCollisionInfoAdjustPosition&>(SrcInfo);
        if (SrcInfoAdj.pCollisionParam->isRegistAdjPosAxisLSCheck()) {
            const MtLineSegment& AxisCheckLS = SrcInfoAdj.pCollisionParam->getAdjPosCheckAxisLS();
            MtAABB aabbLS;
            AxisCheckLS.getBoundingAABB(aabbLS);
            GeomAABB.mAABB.inflate(aabbLS);
        }
    }
    return &GeomAABB;
}

u32 sCollision::enumContactPolygon(MtAABB& aabb, sCollision::TraverseInfo& MyTraverseInfo) {
    MtGeomAABB geom;
    geom.mAABB = aabb;
    return enumContactPolygonCore<false>(&geom, MyTraverseInfo);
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

u32 sCollision::enumContactScrObject(MtGeometry& DefaultTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, u32 ThreadIndex) {
    if (!mSbcObject.isActive()) {
        return 0;
    }
    const Param& param = MyTraverseInfo.getCollisionParam();
    const u32 checkGroupBit = param.checkGroupBit;
    u32 ret = 0;
    for (u32 i = 0; i < 32; i++) {
        if ((checkGroupBit & (1 << i)) == 0) {
            continue;
        }
        u32 HitResultStop;
        u32 HitResultMove;
        const cDynamicBVHCollision::TRAVERSE_CALLBACK pCallback = reinterpret_cast<cDynamicBVHCollision::TRAVERSE_CALLBACK>(&sCollision::callbackSbcObject);
        if (!MyTraverseInfo.isEnableExtendTraverseGeometry()) {
            HitResultStop = mSbcObject.getBroadPhaseDBVTForStop(i).traverse(DefaultTraverseGeometry, this, pCallback, &MyTraverseInfo, false, 0xffffffff);
            HitResultMove = mSbcObject.getBroadPhaseDBVTForMove(i).traverse(DefaultTraverseGeometry, this, pCallback, &MyTraverseInfo, false, 0xffffffff);
        } else {
            MtGeometry* pTraverseGeometryEx = MyTraverseInfo.getExtendTraverseGeometryOriginal();
            HitResultStop = mSbcObject.getBroadPhaseDBVTForStop(i).traverse(*pTraverseGeometryEx, this, pCallback, &MyTraverseInfo, false, 0xffffffff);
            HitResultMove = mSbcObject.getBroadPhaseDBVTForMove(i).traverse(*pTraverseGeometryEx, this, pCallback, &MyTraverseInfo, false, 0xffffffff);
        }
        ret |= HitResultStop | HitResultMove;
    }
    return ret;
}

u32 sCollision::callbackSbcObject(const MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    uScrollCollisionGeometry* pScrGeometry = static_cast<uScrollCollisionGeometry*>(pLeaf);
    TraverseInfo& MyTraverseInfo = *static_cast<TraverseInfo*>(pUserPtr);
    const Param& MyCollisionParam = MyTraverseInfo.getCollisionParam();
    if (!(pScrGeometry->mBeFlag == cUnit::BEFLAG_MOVE && (pScrGeometry->mUnitAttr & cUnit::UATTR_MOVE) != 0)) {
        return 0;
    }
    if (pScrGeometry->getOwner() != nullptr && pScrGeometry->getOwner() == MyCollisionParam.mpOwnerModel) {
        return 0;
    }
    return MyTraverseInfo.runCallbackFuncBasicScr(&TraverseConvex, *pScrGeometry);
}

__attribute__((weak)) u32 sCollision::enumHeightFieldContact(MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, u32 ThreadIndex) {
    DDON_STUB("sCollision::enumHeightFieldContact")
    return {};
}

u32 sCollision::callbackHeightFieldContact(u32 x, u32 z, u32 LeafID, uintptr UserParam, uintptr SystemParam) {
    return callbackHeightFieldContactCore(x, z, LeafID, UserParam, SystemParam, true);
}

u32 sCollision::callbackHeightFieldContactCore(u32 x, u32 z, u32 LeafID, uintptr UserParam, uintptr SystemParam, bool FlgEnableRefCountCheck) {
    TraverseInfo& MyTraverseInfo = *reinterpret_cast<TraverseInfo*>(UserParam);
    const Param& param = MyTraverseInfo.getCollisionParam();
    SbcInfo& info = MyTraverseInfo.getSbcInfo();
    rCollisionHeightField* pRSbcHF = getInstance()->getSbcHeightFieldByHandle(info.HitHeightFieldHandle)->getHeightFieldResource();
    cSbcHeightField::cHeightField* pSbcHF = getSbcHeightFieldByHandle(info.HitHeightFieldHandle);
    const cSbcHeightField::cHeightField* pHitSkipHF = static_cast<cSbcHeightField::cHeightField*>(param.getHitSkipObject0(Param::SKIP_TARGET_HEIGHT_FIELD));
    if (pSbcHF == pHitSkipHF) {
        return 0;
    }
    if (FlgEnableRefCountCheck && pRSbcHF->isEqualRefCountTargetGrid(x, z, SystemParam)) {
        return 0;
    }
    info.setHitScrInfoHeightField(info.HitHeightFieldHandle, 0xffffffff, x, z);
    if (MyTraverseInfo.isUseCallbackReset()) {
        MyTraverseInfo.runCallbackFuncReset(nullptr, info);
    }
    const u32 NowCellGroupIndex = pRSbcHF->getGridInCellGroupIndex(info.HitHeightFieldU, info.HitHeightFieldV);
    const rCollisionHeightField::cCellGroup& NowCellGroup = pRSbcHF->getCellGroup(NowCellGroupIndex);
    u32 HitCheckParam = 0;
    const u32 filter = MyTraverseInfo.getCollisionHitTarget();
    u32 ret = 0;
    if (NowCellGroup.mFlgFlat) {
        const nCollision::ScrMaterialInfo& Material = pRSbcHF->mpMaterialArray[NowCellGroup.mMaterialIndex[0]];
        if (isTargetPolygon(filter, static_cast<const rCollision::MaterialInfo&>(Material), getInstance()->getSbc(info.SbcNo)->mScrFilter.mScrType)
            && (!param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info))) {
            if (MyTraverseInfo.isUseCallbackHeightField()) {
                if (param.isRegistTargetScrByScrCollisionFilteringCallback()) {
                    info.HitHeightFieldTriID = 0;
                    HitCheckParam = (!param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info)) ? 1 : 0;
                    info.HitHeightFieldTriID = 1;
                    const bool t0 = !param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info);
                    if (t0) {
                        HitCheckParam |= 2;
                    }
                    if (HitCheckParam == 3) {
                        if (MyTraverseInfo.isUseCallbackHeightField()) {
                            ret = MyTraverseInfo.runCallbackFunc_HeightField();
                        }
                    } else {
                        if (HitCheckParam & 1) {
                            info.HitHeightFieldTriID = 0;
                            ret |= MyTraverseInfo.isUseCallback() ? MyTraverseInfo.runCallbackFunc(info) : 0;
                        }
                        if (HitCheckParam & 2) {
                            info.HitHeightFieldTriID = 1;
                            ret |= MyTraverseInfo.isUseCallback() ? MyTraverseInfo.runCallbackFunc(info) : 0;
                        }
                    }
                } else if (MyTraverseInfo.isUseCallbackHeightField()) {
                    ret = MyTraverseInfo.runCallbackFunc_HeightField();
                }
            } else {
                info.HitHeightFieldTriID = 0;
                if (!param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info)) {
                    ret |= MyTraverseInfo.isUseCallback() ? MyTraverseInfo.runCallbackFunc(info) : 0;
                }
                info.HitHeightFieldTriID = 1;
                if (!param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info)) {
                    ret |= MyTraverseInfo.isUseCallback() ? MyTraverseInfo.runCallbackFunc(info) : 0;
                }
            }
        }
    } else {
        const nCollision::ScrMaterialInfo& Material0 = pRSbcHF->mpMaterialArray[NowCellGroup.mMaterialIndex[0]];
        const nCollision::ScrMaterialInfo& Material1 = pRSbcHF->mpMaterialArray[NowCellGroup.mMaterialIndex[1]];
        if (NowCellGroup.mFlgActive[0] && isTargetPolygon(filter, static_cast<const rCollision::MaterialInfo&>(Material0), getInstance()->getSbc(info.SbcNo)->mScrFilter.mScrType)) {
            info.HitHeightFieldTriID = 0;
            if (!param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info)) {
                ret |= MyTraverseInfo.isUseCallback() ? MyTraverseInfo.runCallbackFunc(info) : 0;
            }
        }
        if (NowCellGroup.mFlgActive[1] && isTargetPolygon(filter, static_cast<const rCollision::MaterialInfo&>(Material1), getInstance()->getSbc(info.SbcNo)->mScrFilter.mScrType)) {
            info.HitHeightFieldTriID = 1;
            if (!param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info)) {
                ret |= MyTraverseInfo.isUseCallback() ? MyTraverseInfo.runCallbackFunc(info) : 0;
            }
        }
    }
    return ret;
}

u32 sCollision::enumDynamicSbcContactCallback(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    uDynamicSbc* pRDSbc = static_cast<uDynamicSbc*>(pLeaf);
    TraverseInfo& MyTraverseInfo = *static_cast<TraverseInfo*>(pUserPtr);
    const Param& param = MyTraverseInfo.getCollisionParam();
    const u32 ThreadIndex = MyTraverseInfo.getThreadID();
    const u32 PartsNum = pRDSbc->mPartsNum;
    u32 ret = 0;
    if (!pRDSbc->isUse()) {
        return ret;
    }
    if (!pRDSbc->mScrFilter.isTarget(param.type, param.checkGroupBit)) {
        return ret;
    }
    if (pRDSbc->getOwner() == MyTraverseInfo.getCollisionParam().mpOwnerModel) {
        return ret;
    }
    const uDynamicSbc* pHitSkipDSbc = static_cast<uDynamicSbc*>(param.getHitSkipObject0(Param::SKIP_TARGET_DYNAMIC_SBC));
    if (pHitSkipDSbc == pRDSbc) {
        return ret;
    }
    MyTraverseInfo.initializeTraverseDataDSbc(&TraverseConvex, pRDSbc, nullptr, ThreadIndex);
    for (u32 i = 0; i < PartsNum; i++) {
        if (!pRDSbc->isPartsActiveByIndex(i)) {
            continue;
        }
        const u32 BvhNum = pRDSbc->getBvhNum(i);
        MyTraverseInfo.setHitCheckDynamicSbcPartsIndex(i);
        for (u32 j = 0; j < BvhNum; j++) {
            cBVHCollision& bvh = pRDSbc->getBvh(i, j);
            MyTraverseInfo.setHitCheckDynamicSbcPartsBvhIndex(j);
            ret |= bvh.traverse(TraverseConvex, this, &sCollision::callbackBvhDynamicSbc, reinterpret_cast<uintptr>(&MyTraverseInfo), ThreadIndex);
        }
    }
    return ret;
}

u32 sCollision::callbackBvhParts(uintptr SendDataPtr, u32 PartsIndex, uintptr SystemParam) {
    return callbackBvhPartsCore(SendDataPtr, PartsIndex, SystemParam, false);
}

u32 sCollision::callbackBvhPartsOnce(uintptr SendDataPtr, u32 PartsIndex, uintptr SystemParam) {
    return callbackBvhPartsCore(SendDataPtr, PartsIndex, SystemParam, true);
}

u32 sCollision::callbackBvhPartsCore(uintptr SendDataPtr, u32 PartsIndex, uintptr SystemParam, bool FlgOneHitEnd) {
    sCollision::TraverseInfo& MyTraverseInfo = *reinterpret_cast<sCollision::TraverseInfo*>(SendDataPtr);
    MtGeometry& TraverseConvex = *MyTraverseInfo.mpTraverseConvex;
    MtGeometry* pTraverseConvexEx = MyTraverseInfo.mpExtendTraverseGeometryOriginal;
    const sCollision::Param& param = *MyTraverseInfo.mpCollisionParam;
    const u32 ThreadIndex = MyTraverseInfo.mThreadID;
    sCollision::Sbc& TargetSbc = *MyTraverseInfo.mpSbc;
    rCollision* pRSbc = TargetSbc.mpRSbc;
    sCollision::Sbc::Parts& SbcParts = TargetSbc.mpPartsArray[PartsIndex];
    sCollision::Sbc::Parts* pSkipSbcParts = static_cast<sCollision::Sbc::Parts*>(param.getHitSkipObject1(sCollision::Param::SKIP_TARGET_SBC));
    rCollision::PartsInfo* pRSbcParts = pRSbc->getPartsInfoPtr(PartsIndex);
    if (!SbcParts.isActive() || SbcParts.isMove() || &SbcParts == pSkipSbcParts) {
        return 0;
    }
    if (pRSbc->mHeader.SpaceDivisionTypeParts == 2 && SystemParam != 0) {
        cGridCollision::TraverseSystemParam& GridSystemParam = *reinterpret_cast<cGridCollision::TraverseSystemParam*>(SystemParam);
        if (pRSbc->mpGridRegistInfo[PartsIndex].isEqualRefCount(GridSystemParam)) {
            return 0;
        }
        pRSbc->mpGridRegistInfo[PartsIndex].updateRefCount(GridSystemParam);
        if (MyTraverseInfo.isEnableExtendTraverseGeometry()) {
            if (!pTraverseConvexEx->isIntersect(pRSbcParts->bv)) {
                return 0;
            }
        } else {
            if (!TraverseConvex.isIntersect(pRSbcParts->bv)) {
                return 0;
            }
        }
    }
    sCollision::SbcInfo* pSbcInfo;
    sCollision::SbcInfo info;
    pSbcInfo = MyTraverseInfo.mpSbcInfo;
    const bool FlgEnableFuncStartSbcInfo = (pSbcInfo != nullptr);
    if (FlgEnableFuncStartSbcInfo) {
        pSbcInfo->setHitScrInfoSbcPartsIndexForAllMove(PartsIndex);
    } else {
        info.setHitScrInfoSbc(TargetSbc.mSbcArrayIndex, PartsIndex, mMatMoveMulEndID[ThreadIndex], mMatMoveMulStartID[ThreadIndex]);
        MyTraverseInfo.mpSbcInfo = &info;
        if (MyTraverseInfo.isUseCallbackReset()) {
            MyTraverseInfo.runCallbackFuncReset(&TraverseConvex, info);
        }
    }
    MtGeometry* pTraverseGeometryUse = &TraverseConvex;
    if (MyTraverseInfo.isEnableExtendTraverseGeometry()) {
        pTraverseGeometryUse = MyTraverseInfo.getExtendTraverseGeometryLocalSearch();
    }
    u32 ret = 0;
    if (FlgOneHitEnd) {
        ret = pRSbc->traverseTriangleSpaceDivisionOnce(PartsIndex, *pTraverseGeometryUse, this, reinterpret_cast<nCollision::TRAVERSE_CALLBACK>(&sCollision::callbackSbcBvhTriangle), reinterpret_cast<uintptr>(&MyTraverseInfo), ThreadIndex);
    } else {
        ret = pRSbc->traverseTriangleSpaceDivision(PartsIndex, *pTraverseGeometryUse, this, reinterpret_cast<nCollision::TRAVERSE_CALLBACK>(&sCollision::callbackSbcBvhTriangle), reinterpret_cast<uintptr>(&MyTraverseInfo), ThreadIndex);
    }
    if (!FlgEnableFuncStartSbcInfo) {
        MyTraverseInfo.mpSbcInfo = nullptr;
    }
    return ret;
}

u32 sCollision::callbackSbcBvhTriangle(uintptr SendUPTR, u32 HitLeafIndex, uintptr SystemParam) {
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

u32 sCollision::callbackSbcBvhTriangleCore_HitCheck(uintptr SendUPTR, u32 HitLeafIndex, uintptr SystemParam, bool FlgEnableSystemCheck) {
    TraverseInfo& MyTraverseInfo = *reinterpret_cast<TraverseInfo*>(SendUPTR);
    const Param& param = MyTraverseInfo.getCollisionParam();
    SbcInfo& info = MyTraverseInfo.getSbcInfo();
    Sbc* pSbc = static_cast<Sbc*>(mSbcArray[info.SbcNo]);
    rCollision* pRSbc = pSbc->mpRSbc;
    rCollision::MaterialInfo* pRootMaterial = pRSbc->mpMaterialInfo;
    rCollision::Triangle* pRootTriangle = &pRSbc->mpTriangle[info.pPartsInfo->TriangleIndex];
    rCollision::Vertex* pRootVertex = &pRSbc->mpVertex[info.pPartsInfo->VertexIndex];
    const rCollision::Leaf& HitLeaf = *pRSbc->getLeafPtrConst(info.PartsNo, HitLeafIndex);
    rCollision::MaterialInfo& HitMaterial = pRootMaterial[HitLeaf.MaterialIndex];
    info.pVertex = pRootVertex;
    info.HitLeafIndex = HitLeafIndex;
    info.pMaterialInfo = &HitMaterial;
    u32 ret = 0;
    if (HitLeaf.isPairPolygonLeaf()) {
        if (param.isRegistTargetScrByScrCollisionFilteringCallback()) {
            u32 CheckType = 0;
            const u32 CheckBit[2] = {1, 2};
            for (u32 i = 0; i < 2; i++) {
                info.pTriangle = &pRootTriangle[HitLeaf.TriangleIndex[i]];
                info.RTriNo = HitLeaf.TriangleIndex[i];
                if (!param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info)) {
                    CheckType |= CheckBit[i];
                }
            }
            if (CheckType == 1) {
                info.pTriangle = &pRootTriangle[HitLeaf.TriangleIndex[0]];
                info.RTriNo = HitLeaf.TriangleIndex[0];
                if (MyTraverseInfo.isUseCallback()) {
                    ret = MyTraverseInfo.runCallbackFunc(info);
                }
            } else if (CheckType == 2) {
                info.pTriangle = &pRootTriangle[HitLeaf.TriangleIndex[1]];
                info.RTriNo = HitLeaf.TriangleIndex[1];
                if (MyTraverseInfo.isUseCallback()) {
                    ret = MyTraverseInfo.runCallbackFunc(info);
                }
            } else if (CheckType == 3) {
                if (MyTraverseInfo.isUseCallbackForPairPolygon()) {
                    ret = MyTraverseInfo.runCallbackFuncForPairPolygon(info);
                } else {
                    for (u32 i = 0; i < 2; i++) {
                        info.pTriangle = &pRootTriangle[HitLeaf.TriangleIndex[i]];
                        info.RTriNo = HitLeaf.TriangleIndex[i];
                        ret |= MyTraverseInfo.isUseCallback() ? MyTraverseInfo.runCallbackFunc(info) : 0;
                    }
                }
            }
        } else {
            if (MyTraverseInfo.isUseCallbackForPairPolygon()) {
                ret = MyTraverseInfo.runCallbackFuncForPairPolygon(info);
            } else {
                for (u32 i = 0; i < 2; i++) {
                    info.pTriangle = &pRootTriangle[HitLeaf.TriangleIndex[i]];
                    info.RTriNo = HitLeaf.TriangleIndex[i];
                    ret |= MyTraverseInfo.isUseCallback() ? MyTraverseInfo.runCallbackFunc(info) : 0;
                }
            }
        }
    } else {
        info.pTriangle = &pRootTriangle[HitLeaf.TriangleIndex[0]];
        info.RTriNo = HitLeaf.TriangleIndex[0];
        if (!param.isRegistTargetScrByScrCollisionFilteringCallback() || param.isTargetScrByScrCollisionFilteringCallback(info)) {
            if (MyTraverseInfo.isUseCallback()) {
                ret = MyTraverseInfo.runCallbackFunc(info);
            }
        }
    }
    return ret;
}

__attribute__((weak)) u32 sCollision::callbackBvhDynamicSbc(uintptr SendDataPtr, u32 TriNo, uintptr SystemParam) {
    DDON_STUB("sCollision::callbackBvhDynamicSbc")
    return {};
}

u32 sCollision::callbackDBVTMvScrAll(const MtGeometry& TraverseGeometry, sCollision::Sbc* pTargetSbc, sCollision::TraverseInfo* pMyTraverseInfo) {
    const u32 SbcIndex = pTargetSbc->getSbcArrayIndex();
    const u32 ThreadIndex = pMyTraverseInfo->getThreadID();
    const Param& param = pMyTraverseInfo->getCollisionParam();
    const Sbc* pHitSkipSbc = static_cast<const Sbc*>(param.getHitSkipObject0(Param::SKIP_TARGET_SBC));
    if (!pTargetSbc->isTargetSbc(param.type, param.checkGroupBit, param.mpOwnerModel, pHitSkipSbc)) {
        return 0;
    }
    if (pTargetSbc->isSbcMatResetSet()) {
        if (!(param.hitTarget & HIT_TARGET_ID_STOP)) {
            return 0;
        }
    } else {
        if (!(param.hitTarget & HIT_TARGET_ID_MOVE)) {
            return 0;
        }
    }
    SbcInfo info;
    info.setHitScrInfoSbcForAllMove(SbcIndex, mMatMoveMulEndID[ThreadIndex], mMatMoveMulStartID[ThreadIndex]);
    MtGeomAABB TraverseAABB_Local;
    MtGeomLineSegment TraverseLS_Local;
    MtGeomSphere TraverseSphere_Local;
    MtGeometry* pTraverseGeometry = nullptr;
    if (!pMyTraverseInfo->isEnableExtendTraverseGeometry()) {
        if (TraverseGeometry.getType() == MtGeometry::TYPE_LINE_SEGMENT) {
            pTraverseGeometry = &TraverseLS_Local;
        } else {
            pTraverseGeometry = &TraverseAABB_Local;
        }
        if (pMyTraverseInfo->isUseCallbackMv()) {
            pMyTraverseInfo->runCallbackFuncMv(pTraverseGeometry, info);
        }
    } else {
        if (pMyTraverseInfo->isUseCallbackMv()) {
            pMyTraverseInfo->runCallbackFuncMv(nullptr, info);
        }
        pTraverseGeometry = pMyTraverseInfo->getExtendTraverseGeometryLocalSearch();
    }
    pMyTraverseInfo->initializeTraverseData(pTraverseGeometry, pTargetSbc, &info, ThreadIndex);
    u32 ret;
    rCollision* pRSbc = pTargetSbc->getResourceSbc();
    if (pMyTraverseInfo->isOneHitEnd()) {
        ret = pRSbc->traversePartsSpaceDivisionOnce(*pTraverseGeometry, this, static_cast<nCollision::TRAVERSE_CALLBACK>(&sCollision::callbackBvhPartsOnce), reinterpret_cast<uintptr>(pMyTraverseInfo), ThreadIndex);
    } else {
        ret = pRSbc->traversePartsSpaceDivision(*pTraverseGeometry, this, static_cast<nCollision::TRAVERSE_CALLBACK>(&sCollision::callbackBvhParts), reinterpret_cast<uintptr>(pMyTraverseInfo), ThreadIndex);
    }
    return ret;
}

u32 sCollision::callbackDBVTMvScrParts(const MtGeometry& TraverseGeometry, sCollision::Sbc::Parts* pSbcParts, sCollision::PartsContactParam* pContactParam) {
    Sbc* pOwnerSbc = pSbcParts->getOwnerSbc();
    const u32 PartsIndex = pSbcParts->getPartsIndex();
    TraverseInfo& MyTraverseInfo = *pContactParam->pCallback;
    const u32 ThreadIndex = MyTraverseInfo.getThreadID();
    const Param& param = MyTraverseInfo.getCollisionParam();
    const Sbc* pHitSkipSbc = static_cast<Sbc*>(param.getHitSkipObject0(Param::SKIP_TARGET_SBC));
    const Sbc::Parts* pHitSkipParts = static_cast<Sbc::Parts*>(param.getHitSkipObject1(Param::SKIP_TARGET_SBC));
    if (!pOwnerSbc->isTargetSbc(param.type, param.checkGroupBit, param.mpOwnerModel, pHitSkipSbc)) {
        return 0;
    }
    if (pSbcParts->isMatResetSet()) {
        if ((param.hitTarget & HIT_TARGET_ID_STOP) == 0) {
            return 0;
        }
    } else {
        if ((param.hitTarget & HIT_TARGET_ID_MOVE) == 0) {
            return 0;
        }
    }
    if (pHitSkipParts == pSbcParts) {
        return 0;
    }
    MtGeomConvex* pTraverseGeometry = static_cast<MtGeomConvex*>(pContactParam->pGeom);
    return enumPartsContact2MovingCoreNormal(*pTraverseGeometry, *pOwnerSbc, PartsIndex, MyTraverseInfo, ThreadIndex);
}

__attribute__((weak)) bool sCollision::castSphere(const MtSphere& s, const MtVector3& speed, const MtTriangle& tri, const MtVector3& triNormal, bool& EdgeHit, MtContact* pContact, const bool FlgEnableEdge0, const bool FlgEnableEdge1, const bool FlgEnableEdge2) {
    DDON_STUB("sCollision::castSphere")
    return {};
}

bool sCollision::castSphereForPairPolygon(sCollision::SbcInfo& info, const MtVector3& cpos, const MtVector3& cspeed, const MtSphere& sphere_local, const sCollision::Param& param, MtContact& contact, bool& FlgEdgeHit, MtTriangle& HitTriangle_out, f32& distOut_SphereCenter_to_Plane) {
    Sbc* pSbc = getInstance()->getSbc(info.SbcNo);
    rCollision* pRSbc = pSbc->mpRSbc;
    rCollision::Triangle* pRootTriangle = pRSbc->getRootTrianglePtr(info.PartsNo);
    const rCollision::Leaf* pHitLeaf = info.getSbcHitLeaf();
    MtTriangle tri0, tri1;
    pRSbc->getTriangle(tri0, info.PartsNo, pHitLeaf->TriangleIndex[0]);
    pRSbc->getTriangle(tri1, info.PartsNo, pHitLeaf->TriangleIndex[1]);
    const MtVector3& triNormal = pRSbc->getTriangleNormal(info.PartsNo, pHitLeaf->TriangleIndex[0]);
    const MtPlane triPlane(triNormal, tri0.p0);
    const MtSphere sphere = sphere_local + cpos;
    const MtVector3 cspeedN = cspeed.normalize();
    const MtVector3& spos = sphere.getPosFast();
    const f32 r = sphere.r;
    const f32 cspeedLenSq = cspeed.lengthSq();
    const bool FlgEnableSpeed = cspeedLenSq >= 0.001f;
    if (FlgEnableSpeed && cspeedN.innerProduct(triNormal) > 0.0f) {
        return false;
    }
    const f32 dist = MtCollision::distance(triPlane, spos);
    if (dist < -r) {
        return false;
    }
    distOut_SphereCenter_to_Plane = dist;
    const MtVector3& CommonPoint0 = tri0[pHitLeaf->CommonUseVertexIndex[0]];
    const MtVector3& CommonPoint1 = tri0[pHitLeaf->CommonUseVertexIndex[1]];
    const MtVector3& OtherPointTri0 = tri0[pHitLeaf->NoCommonVertexIndex[0]];
    MtTriangle* pTriangle;
    if (!FlgEnableSpeed) {
        const MtVector3 sposInPlane = spos - triNormal * dist;
        const u32 vid0 = MtCollision::getCoGIdFast(CommonPoint0, CommonPoint1, OtherPointTri0, sposInPlane);
        if (vid0 != MtCollisionUtil::TRI_VORONOI_EDGE01) {
            pTriangle = &tri0;
            info.pTriangle = &pRootTriangle[pHitLeaf->TriangleIndex[0]];
            info.RTriNo = pHitLeaf->TriangleIndex[0];
        } else {
            pTriangle = &tri1;
            info.pTriangle = &pRootTriangle[pHitLeaf->TriangleIndex[1]];
            info.RTriNo = pHitLeaf->TriangleIndex[1];
        }
        if (!MtCollision::closest(*pTriangle, sphere, nullptr, &contact)) {
            return false;
        }
        FlgEdgeHit = vid0 != MtCollisionUtil::TRI_VORONOI_INTERNAL;
    } else {
        if (!MtCollision::find(sphere, triPlane, cspeed, nullptr, &contact, nullptr)) {
            return false;
        }
        const u32 vid0 = MtCollision::getCoGIdFast(CommonPoint0, CommonPoint1, OtherPointTri0, contact.pos);
        if (vid0 != MtCollisionUtil::TRI_VORONOI_EDGE01) {
            pTriangle = &tri0;
            info.pTriangle = &pRootTriangle[pHitLeaf->TriangleIndex[0]];
            info.RTriNo = pHitLeaf->TriangleIndex[0];
        } else {
            pTriangle = &tri1;
            info.pTriangle = &pRootTriangle[pHitLeaf->TriangleIndex[1]];
            info.RTriNo = pHitLeaf->TriangleIndex[1];
        }
        MtCapsule TriEdgeCapsule;
        MtLineSegment TriEdgeLS;
        bool FlgEnableCapsuleCheck = false;
        bool FlgEnableLSCheck = false;
        const u32 UseVID = MtCollision::getCoGIdFast(pTriangle->p0, pTriangle->p1, pTriangle->p2, contact.pos);
        switch (UseVID) {
        case MtCollisionUtil::TRI_VORONOI_EDGE01:
        case MtCollisionUtil::TRI_VORONOI_V0:
            if (info.isCheckEdge(0)) {
                TriEdgeCapsule.initialize(pTriangle->p0, pTriangle->p1, r);
                FlgEnableCapsuleCheck = true;
            } else {
                TriEdgeLS.initialize(pTriangle->p0, pTriangle->p1);
                FlgEnableLSCheck = true;
            }
            break;
        case MtCollisionUtil::TRI_VORONOI_EDGE12:
        case MtCollisionUtil::TRI_VORONOI_V1:
            if (info.isCheckEdge(1)) {
                TriEdgeCapsule.initialize(pTriangle->p1, pTriangle->p2, r);
                FlgEnableCapsuleCheck = true;
            } else {
                TriEdgeLS.initialize(pTriangle->p1, pTriangle->p2);
                FlgEnableLSCheck = true;
            }
            break;
        case MtCollisionUtil::TRI_VORONOI_EDGE20:
        case MtCollisionUtil::TRI_VORONOI_V2:
            if (info.isCheckEdge(2)) {
                TriEdgeCapsule.initialize(pTriangle->p2, pTriangle->p0, r);
                FlgEnableCapsuleCheck = true;
            } else {
                TriEdgeLS.initialize(pTriangle->p2, pTriangle->p0);
                FlgEnableLSCheck = true;
            }
            break;
        }
        if (FlgEnableCapsuleCheck) {
            const MtLineSegment MoveSphereLS(spos, spos + cspeed);
            if (!MtCollision::find(MoveSphereLS, TriEdgeCapsule, nullptr, &contact, nullptr)) {
                return false;
            }
            const MtVector3 triNormalM = triNormal * MtVector3::NegativeOne;
            FlgEdgeHit = (contact.normal - triNormalM).lengthSq() < FLT_EPSILON;
            contact.pos += contact.normal * r;
        } else if (FlgEnableLSCheck) {
            const f32 distSq = MtCollision::sqrDistance(TriEdgeLS, contact.pos, nullptr);
            if (distSq >= 0.001f) {
                return false;
            }
            FlgEdgeHit = false;
        } else {
            FlgEdgeHit = false;
        }
    }
    HitTriangle_out = *pTriangle;
    return true;
}

__attribute__((weak)) bool sCollision::findLocal(const MtCapsule& capsule, const MtTriangle& Triangle, const MtVector3& triNormal, const MtVector3& v0, f32 NowToi, f32* pCap_t, MtContact* pContact, bool& EdgeHit, const bool FlgEdgeEnable0, const bool FlgEdgeEnable1, const bool FlgEdgeEnable2) {
    DDON_STUB("sCollision::findLocal")
    return {};
}

bool sCollision::enumNodeContactCommon(const MtGeometry* pTraverseGeometry, sCollision::TraverseInfo& MyTraverseInfo, uScrollCollisionGeometry& ScrGeometry, sCollision::ScrCollisionInfoBase& CollisionInfo, MtObject* pObj, sCollision::ENUMNODECONTACTCOMMON_CALLBACK func) {
    sCollision::SbcInfo info;
    const sCollision::Param& param = MyTraverseInfo.getCollisionParam();
    const uScrollCollisionGeometry* pHitSkipGeometry = static_cast<uScrollCollisionGeometry*>(param.getHitSkipObject0(Param::SKIP_TARGET_BASIC_SCR));
    if (pHitSkipGeometry == &ScrGeometry) {
        return false;
    }
    if (!ScrGeometry.isScrTarget(param.type, param.checkGroupBit)) {
        return false;
    }
    if (pTraverseGeometry != nullptr && !pTraverseGeometry->isIntersect(ScrGeometry.getBoundingAABB())) {
        return false;
    }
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
    info.setHitScrInfoObject(&ScrGeometry, mMatMoveMulEndID[ThreadIndex], mMatMoveMulStartID[ThreadIndex]);
    MtGeomAABB TraverseAABB_Transform;
    MtGeomLineSegment TraverseLS_Transform;
    MtGeometry* pTraverseGeometryLocal = nullptr;
    const bool FlgExtend = MyTraverseInfo.isEnableExtendTraverseGeometry();
    if (pTraverseGeometry != nullptr && !FlgExtend) {
        switch (pTraverseGeometry->getType()) {
        case MtGeometry::TYPE_AABB:
            pTraverseGeometryLocal = &TraverseAABB_Transform;
            break;
        case MtGeometry::TYPE_LINESEGMENT:
            pTraverseGeometryLocal = &TraverseLS_Transform;
            break;
        default:
            break;
        }
    }
    if (ScrGeometry.isMoveByScrMatrix()) {
        if (MyTraverseInfo.isUseCallbackMv()) {
            MyTraverseInfo.runCallbackFuncMv(pTraverseGeometryLocal, info);
        }
    } else if (MyTraverseInfo.isUseCallbackReset()) {
        MyTraverseInfo.runCallbackFuncReset(pTraverseGeometryLocal, info);
    }
    bool ret = false;
    const u32 GeometryNum = ScrGeometry.getGeometryInfoNum();
    for (u32 i = 0; i < GeometryNum; i++) {
        if (!ScrGeometry.isGeometryActive(i)) {
            continue;
        }
        const rCollision::MaterialInfo& ScrMaterial = ScrGeometry.getGeometryInfoConst(i).getGeomConvexMaterialConst();
        if (!isTargetPolygon(param.filter, ScrMaterial, ScrGeometry.getScrType())) {
            continue;
        }
        info.setHitScrInfoObjectGeomID(i);
        if (param.isRegistTargetScrByScrCollisionFilteringCallback() && !param.isTargetScrByScrCollisionFilteringCallback(info)) {
            continue;
        }
        const MtAABB* pGeometryAABB = ScrGeometry.getGeometryBoundingAABBConst(i);
        if (MyTraverseInfo.isEnableExtendTraverseGeometry()) {
            MtGeometry* pTraverseGeometryExtend = MyTraverseInfo.getExtendTraverseGeometryLocalSearch();
            if (pTraverseGeometryExtend != nullptr && !pTraverseGeometryExtend->isIntersect(*pGeometryAABB)) {
                continue;
            }
        } else if (pTraverseGeometryLocal != nullptr && !pTraverseGeometryLocal->isIntersect(*pGeometryAABB)) {
            continue;
        }
        const MtGeomConvex* pGeomConvex = ScrGeometry.getGeometryConst(i);
        if ((pObj->*func)(MyTraverseInfo, info, *pGeomConvex, CollisionInfo, ScrGeometry, i)) {
            ret = true;
        }
    }
    return ret;
}

bool sCollision::isSetHitNodeResult(f32 HitInfoDeepestDistResult, f32 HitInfoNearestToiResult, f32 HitInfoDeepestDist, f32 HitInfoNearestToi) {
    if (0.0f >= HitInfoNearestToiResult) {
        if (HitInfoDeepestDistResult > HitInfoDeepestDist) {
            return true;
        }
    }
    return HitInfoNearestToiResult > HitInfoNearestToi;
}

inline bool sCollision::NodeList::isActive() {
    // unproven
    return mFlgActive;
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

