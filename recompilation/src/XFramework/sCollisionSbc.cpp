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
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cResource.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* sCollision::cSbcArrayBP::cDBVTMaster::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcArrayBP::cDBVTMaster;
}

sCollision::cSbcArrayBP::cDBVTMaster::~cDBVTMaster() {
}

MtObject* sCollision::cSbcArrayBP::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcArrayBP;
}

sCollision::cSbcArrayBP::cSbcArrayBP() {
    mAutoDelete = true;
}

sCollision::cSbcArrayBP::~cSbcArrayBP() {
}

void sCollision::cSbcArrayBP::setClass(MtObject* pObj, u32 i) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObj) + 12) = i;
    if (i < mBufsiz) {
        mpArray[i] = pObj;
    }
}

void sCollision::cSbcArrayBP::initialize(sCollision::cSystemInitializeParam& InitializeParam) {
    for (u32 i = 0; i < 32; i++) {
        mDBVTStopSbc[i].reserveNode(InitializeParam.getDBVTReserveBufferNum_SbcNoMoveAll(i));
        mDBVTMoveAllSbc[i].reserveNode(InitializeParam.getDBVTReserveBufferNum_SbcStopAll(i));
        mDBVTStopAllSbc[i].reserveNode(InitializeParam.getDBVTReserveBufferNum_SbcMoveAll(i));
        mDBVTStopSbcParts[i].reserveNode(InitializeParam.getDBVTReserveBufferNum_SbcStopParts(i));
        mDBVTMoveSbcParts[i].reserveNode(InitializeParam.getDBVTReserveBufferNum_SbcMoveParts(i));
    }
}

__attribute__((weak)) sCollision::SBC_HANDLE sCollision::cSbcArrayBP::registResource(rCollision* pRSbc, u32 type, u8 group, bool FlgForceRegist, bool FlgEnableMove) {
    DDON_STUB("sCollision::cSbcArrayBP::registResource")
    return {};
}

void sCollision::cSbcArrayBP::removeBroadPhaseDBVTAll() {
    for (u32 i = 0; i < 32; i++) {
        mDBVTStopSbc[i].removeAll();
        mDBVTMoveAllSbc[i].removeAll();
        mDBVTStopAllSbc[i].removeAll();
        mDBVTStopSbcParts[i].removeAll();
        mDBVTMoveSbcParts[i].removeAll();
    }
}

void sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrix(const sCollision::cSbcMoveReserveInfo& RegistMoveMatrixInfo) {
    sCollision::Sbc* pTargetSbc = RegistMoveMatrixInfo.getTargetSbc();
    sCollision::Sbc::Parts* pTargetParts = RegistMoveMatrixInfo.getTargetParts();
    bool FlgResetset = RegistMoveMatrixInfo.isMoveScrResetSet();
    const MtMatrix& RegistMatrix = RegistMoveMatrixInfo.getRegistMatrix();
    const bool FlgResetsetOld = pTargetParts->isMatResetSet();
    const u32 MoveCode = pTargetSbc->registSbcPartsMatrix(pTargetParts, RegistMatrix, FlgResetset);
    if (MoveCode == nCollision::cScrCollisionMoveMatrix::MOVING_SCR_ID_NOT_ACTIVE) {
        return;
    }
    const bool FlgResetsetNow = pTargetParts->isMatResetSet();
    MtAABB aabbPartsW;
    pTargetParts->getPartsWorldAABB(aabbPartsW);
    const u8 GroupIndex = pTargetSbc->getGroupByIndex();
    cDynamicBVHCollision::Node* pPartsDBVTNode = pTargetParts->getDBVTNode();
    cDynamicBVHCollision& DBVTStopParts = getBroadPhaseDBVTStopForSbcParts(GroupIndex);
    cDynamicBVHCollision& DBVTMoveParts = getBroadPhaseDBVTMoveForSbcParts(GroupIndex);
    const u32 DBVTTypeOld = pTargetParts->getRegistDBVTType();
    bool FlgSetDBVTNode = false;
    u32 DBVTTypeNow;
    if (pPartsDBVTNode != nullptr) {
        if (FlgResetsetNow) {
            if (FlgResetsetOld) {
                DBVTStopParts.updateLeaf(aabbPartsW, pPartsDBVTNode, cDynamicBVHCollision::UPDATE_LV2);
            } else {
                DBVTMoveParts.removeLeaf(pPartsDBVTNode);
                pPartsDBVTNode = DBVTStopParts.insertLeaf(aabbPartsW, pTargetParts);
                FlgSetDBVTNode = true;
            }
            DBVTTypeNow = sCollision::Sbc::DBVT_TYPE_STOP;
        } else {
            if (FlgResetsetOld) {
                DBVTStopParts.removeLeaf(pPartsDBVTNode);
                pPartsDBVTNode = DBVTMoveParts.insertLeaf(aabbPartsW, pTargetParts);
                FlgSetDBVTNode = true;
            } else {
                DBVTMoveParts.updateLeaf(aabbPartsW, pPartsDBVTNode, cDynamicBVHCollision::UPDATE_LV2);
            }
            DBVTTypeNow = sCollision::Sbc::DBVT_TYPE_MOVE;
        }
    } else {
        if (FlgResetsetNow) {
            pPartsDBVTNode = DBVTStopParts.insertLeaf(aabbPartsW, pTargetParts);
            DBVTTypeNow = sCollision::Sbc::DBVT_TYPE_STOP;
        } else {
            pPartsDBVTNode = DBVTMoveParts.insertLeaf(aabbPartsW, pTargetParts);
            DBVTTypeNow = sCollision::Sbc::DBVT_TYPE_MOVE;
        }
        FlgSetDBVTNode = true;
    }
    if (FlgSetDBVTNode) {
        pTargetParts->setDBVTNode(pPartsDBVTNode, DBVTTypeNow);
    }
    updateSbcPartsMoveNum(*pTargetSbc, DBVTTypeNow, DBVTTypeOld);
}

bool sCollision::Sbc::Parts::getPartsWorldAABB(MtAABB& aabb) const {
    MtAABB aabbLocal;
    if (!mpOwnerSbc->mpRSbc) {
        return false;
    }
    const rCollision::PartsInfo* pPartsInfo = &mpOwnerSbc->mpRSbc->mpPartsInfo[mPartsIndex];
    if (!pPartsInfo) {
        return false;
    }
    aabbLocal = pPartsInfo->bv;
    if (!mMatrixInfo.mFlgMoveEnable) {
        aabb = aabbLocal;
        return true;
    }
    MtOBB obbTemp;
    aabbLocal.convertOBB(obbTemp);
    MtAABB aabbWorld;
    const MtOBB obbNow = obbTemp.transform(*mMatrixInfo.mpaMatrix[0]);
    obbNow.getBoundingAABB(aabbWorld);
    if (!mMatrixInfo.mFlgMatResetSet) {
        MtAABB aabbWorldOld;
        const MtOBB obbOld = obbTemp.transform(*mMatrixInfo.mpaMatrix[2]);
        obbOld.getBoundingAABB(aabbWorldOld);
        aabbWorld.inflate(aabbWorldOld);
    }
    aabbWorld.minpos -= MtVector3::One;
    aabbWorld.maxpos += MtVector3::One;
    aabb = aabbWorld;
    return true;
}

void sCollision::cSbcArrayBP::updateSbcPartsMoveNum(sCollision::Sbc& TargetSbc, u32 DBVTTypeNow, u32 DBVTTypeOld) {
    if (DBVTTypeNow == DBVTTypeOld) {
        return;
    }
    switch (DBVTTypeOld) {
    case Sbc::DBVT_TYPE_NONE:
        if (DBVTTypeNow != Sbc::DBVT_TYPE_NONE) {
            if (TargetSbc.incrementMovePartsNum()) {
                unregistDBVTSbc(TargetSbc);
            }
        }
        break;
    case Sbc::DBVT_TYPE_STOP:
    case Sbc::DBVT_TYPE_MOVE:
        if (DBVTTypeNow == Sbc::DBVT_TYPE_NONE) {
            if (TargetSbc.decrementMovePartsNum()) {
                if (TargetSbc.isSbcMove()) {
                    if (TargetSbc.isSbcMatResetSet()) {
                        registDBVTSbc(TargetSbc, Sbc::DBVT_TYPE_STOP);
                    } else {
                        registDBVTSbc(TargetSbc, Sbc::DBVT_TYPE_MOVE);
                    }
                } else {
                    registDBVTSbc(TargetSbc, Sbc::DBVT_TYPE_NONE);
                }
            }
        }
        break;
    }
}

void sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixIdentity(const sCollision::cSbcMoveResetReserveInfo& RegistResetMatrixInfo) {
    Sbc* pTargetSbc = RegistResetMatrixInfo.mpTargetSbc;
    Sbc::Parts* pTargetParts = RegistResetMatrixInfo.mpTargetParts;
    if (!pTargetParts->mMatrixInfo.mFlgMoveEnable) {
        return;
    }
    const u32 TargetPartsIndex = pTargetParts->getPartsIndex();
    const bool FlgRegistDBVT = pTargetParts->getDBVTNode() != nullptr;
    const bool FlgResetsetOld = pTargetParts->isMatResetSet();
    const u32 DBVTTypeOld = pTargetParts->getRegistDBVTType();
    const u8 GroupIndex = pTargetSbc->getGroupByIndex();
    cDynamicBVHCollision::Node* pPartsDBVTNode = pTargetParts->getDBVTNode();
    pTargetSbc->unregistSbcPartsMatrix(TargetPartsIndex);
    if (FlgRegistDBVT) {
        if (FlgResetsetOld) {
            getBroadPhaseDBVTStopForSbcParts(GroupIndex).removeLeaf(pPartsDBVTNode);
        } else {
            getBroadPhaseDBVTMoveForSbcParts(GroupIndex).removeLeaf(pPartsDBVTNode);
        }
        pTargetParts->clearDBVTNode();
    }
    updateSbcPartsMoveNum(*pTargetSbc, Sbc::DBVT_TYPE_NONE, DBVTTypeOld);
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

void sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixAll(const sCollision::cSbcMoveReserveInfoAll& RegistMoveMatrixInfoAll) {
    Sbc* pTargetSbc = RegistMoveMatrixInfoAll.mpTargetSbc;
    const bool FlgResetset = RegistMoveMatrixInfoAll.mFlgResetSet;
    const MtMatrix& RegistMatrix = RegistMoveMatrixInfoAll.mRegistMatrix;
    const bool FlgResetsetOld = pTargetSbc->isSbcMatResetSet();
    pTargetSbc->registSbcMatrixAll(&RegistMatrix, FlgResetset);
    const bool FlgResetsetNow = pTargetSbc->isSbcMatResetSet();
    const u32 PartsNum = pTargetSbc->getPartsNum();
    cSbcMoveResetReserveInfo ResetRegistInfo;
    for (u32 i = 0; i < PartsNum; i++) {
        Sbc::Parts* pNowParts = pTargetSbc->getParts(i);
        if (pNowParts == nullptr) {
            continue;
        }
        if (!ResetRegistInfo.registReserveInfo(*pTargetSbc, *pNowParts)) {
            continue;
        }
        runReserveInfoRCollisionMatrixIdentity(ResetRegistInfo);
    }
    MtAABB aabbW;
    pTargetSbc->getWorldAABB(aabbW, false);
    const u8 GroupIndex = pTargetSbc->getGroupByIndex();
    cDynamicBVHCollision::Node* pSbcDBVTNode = pTargetSbc->getDBVTNode();
    cDynamicBVHCollision& DBVTDefault = getBroadPhaseDBVTStopForSbc(GroupIndex);
    cDynamicBVHCollision& DBVTStop = getBroadPhaseDBVTStopForAllSbc(GroupIndex);
    cDynamicBVHCollision& DBVTMove = getBroadPhaseDBVTMoveForAllSbc(GroupIndex);
    const u32 DBVTTypeOld = pTargetSbc->getRegistDBVTType();
    bool FlgSetDBVTNode = false;
    u32 DBVTTypeNow = Sbc::DBVT_TYPE_NONE;
    if (DBVTTypeOld != Sbc::DBVT_TYPE_NONE) {
        if (FlgResetsetNow) {
            if (FlgResetsetOld) {
                DBVTStop.updateLeaf(aabbW, pSbcDBVTNode, cDynamicBVHCollision::UPDATE_LV2);
            } else {
                DBVTMove.removeLeaf(pSbcDBVTNode);
                pSbcDBVTNode = DBVTStop.insertLeaf(aabbW, pTargetSbc);
                DBVTTypeNow = Sbc::DBVT_TYPE_STOP;
                FlgSetDBVTNode = true;
            }
        } else {
            if (FlgResetsetOld) {
                DBVTStop.removeLeaf(pSbcDBVTNode);
                pSbcDBVTNode = DBVTMove.insertLeaf(aabbW, pTargetSbc);
                DBVTTypeNow = Sbc::DBVT_TYPE_MOVE;
                FlgSetDBVTNode = true;
            } else {
                DBVTMove.updateLeaf(aabbW, pSbcDBVTNode, cDynamicBVHCollision::UPDATE_LV2);
            }
        }
    } else {
        if (FlgResetsetNow) {
            DBVTDefault.removeLeaf(pSbcDBVTNode);
            pSbcDBVTNode = DBVTStop.insertLeaf(aabbW, pTargetSbc);
            DBVTTypeNow = Sbc::DBVT_TYPE_STOP;
            FlgSetDBVTNode = true;
        } else {
            DBVTDefault.removeLeaf(pSbcDBVTNode);
            pSbcDBVTNode = DBVTMove.insertLeaf(aabbW, pTargetSbc);
            DBVTTypeNow = Sbc::DBVT_TYPE_MOVE;
            FlgSetDBVTNode = true;
        }
    }
    if (FlgSetDBVTNode) {
        pTargetSbc->setDBVTNode(pSbcDBVTNode, DBVTTypeNow);
    }
}

bool sCollision::Sbc::getWorldAABB(MtAABB& aabb, bool FlgCheckMoveParts) const {
    if (mpRSbc == nullptr) {
        return false;
    }
    const MtAABB& aabbLocal = mpRSbc->getBoundingAABBDirect();
    if (!isSbcMove()) {
        aabb = aabbLocal;
        return false;
    }
    MtOBB obbTemp;
    const MtVector3 t0 = aabbLocal.getCenter();
    obbTemp.extent = aabbLocal.maxpos - t0;
    // workaround
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 4; j++) {
            (&obbTemp.coord.m[i].x)[j] = i == j ? 1.0f : 0.0f;
        }
    }
    obbTemp.coord.m[3].x = t0.x;
    obbTemp.coord.m[3].y = t0.y;
    obbTemp.coord.m[3].z = t0.z;
    obbTemp.coord.m[3].w = 1.0f;
    MtAABB aabbWorld;
    const MtOBB obbNow = obbTemp.transform(getSbcMatrix());
    obbNow.getBoundingAABB(aabbWorld);
    if (!isSbcMatResetSet()) {
        MtAABB aabbWorldOld;
        const MtOBB obbOld = obbTemp.transform(getSbcOldMatrix());
        obbOld.getBoundingAABB(aabbWorldOld);
        aabbWorld.inflate(aabbWorldOld);
    }
    if (FlgCheckMoveParts && mMovePartsNum == 0) {
        const u32 PartsNum = getPartsNum();
        for (u32 i = 0; i < PartsNum; i++) {
            const Parts* pNowParts = getPartsConst(i);
            if (pNowParts == nullptr) {
                continue;
            }
            if (!pNowParts->isMove()) {
                continue;
            }
            MtAABB PartsAABB;
            if (!pNowParts->getPartsWorldAABB(PartsAABB)) {
                continue;
            }
            aabbWorld.inflate(PartsAABB);
        }
    }
    aabb = aabbWorld;
    return true;
}

void sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixIdentityAll(const sCollision::cSbcMoveResetReserveInfoAll& RegistResetMatrixInfo) {
    Sbc* pTargetSbc = RegistResetMatrixInfo.mpTargetSbc;
    const u32 PartsNum = pTargetSbc->getPartsNum();
    cSbcMoveResetReserveInfo ResetRegistInfo;
    for (u32 i = 0; i < PartsNum; i++) {
        Sbc::Parts* pNowParts = pTargetSbc->getParts(i);
        if (pNowParts == nullptr) {
            continue;
        }
        if (!ResetRegistInfo.registReserveInfo(*pTargetSbc, *pNowParts)) {
            continue;
        }
        runReserveInfoRCollisionMatrixIdentity(ResetRegistInfo);
    }
    if (!pTargetSbc->mMatrixInfo.mFlgMoveEnable) {
        return;
    }
    const bool FlgRegistDBVT = pTargetSbc->getDBVTNode() != nullptr;
    const u32 DBVTCode = pTargetSbc->getRegistDBVTType();
    const u8 GroupIndex = pTargetSbc->getGroupByIndex();
    cDynamicBVHCollision::Node* pSbcDBVTNode = pTargetSbc->getDBVTNode();
    pTargetSbc->mMatrixInfo.setMatrixForGame(nullptr, true, true);
    if (!FlgRegistDBVT) {
        return;
    }
    cDynamicBVHCollision* pSbcDBVT = nullptr;
    cDynamicBVHCollision& SbcDBVTDefault = getBroadPhaseDBVTStopForSbc(GroupIndex);
    switch (DBVTCode) {
    case Sbc::DBVT_TYPE_STOP:
        pSbcDBVT = &getBroadPhaseDBVTStopForAllSbc(GroupIndex);
        break;
    case Sbc::DBVT_TYPE_MOVE:
        pSbcDBVT = &getBroadPhaseDBVTMoveForAllSbc(GroupIndex);
        break;
    }
    if (pSbcDBVT != nullptr) {
        pSbcDBVT->removeLeaf(pSbcDBVTNode);
        MtAABB SbcLocalAABB;
        pTargetSbc->getLocalAABB(SbcLocalAABB);
        pSbcDBVTNode = SbcDBVTDefault.insertLeaf(SbcLocalAABB, pTargetSbc);
        pTargetSbc->setDBVTNode(pSbcDBVTNode, Sbc::DBVT_TYPE_DEFAULT);
    }
}

void sCollision::cSbcArrayBP::moveSbcGroupDBVT(sCollision::Sbc& TargetSbc, u32 NowGroupIndex, u32 NextGroupIndex) {
    if (NowGroupIndex == NextGroupIndex) {
        return;
    }
    const rCollision* pRSbc = TargetSbc.getResourceSbcConst();
    if (pRSbc == nullptr) {
        return;
    }
    if (TargetSbc.getDBVTNode() != nullptr) {
        cDynamicBVHCollision& NowDBVT = getBroadPhaseDBVTStopForSbc(NowGroupIndex);
        cDynamicBVHCollision& NextDBVT = getBroadPhaseDBVTStopForSbc(NextGroupIndex);
        cDynamicBVHCollision::Node* pNowDBVTNode = TargetSbc.getDBVTNode();
        const u32 NowDBVTCode = TargetSbc.getRegistDBVTType();
        const MtAABB& aabbRSbc = pRSbc->getBoundingAABBDirect();
        NowDBVT.removeLeaf(pNowDBVTNode);
        TargetSbc.setDBVTNode(NextDBVT.insertLeaf(aabbRSbc, &TargetSbc), NowDBVTCode);
    }
    const u32 PartsNum = TargetSbc.getPartsNum();
    for (u32 i = 0; i < PartsNum; i++) {
        Sbc::Parts* pNowParts = TargetSbc.getParts(i);
        cDynamicBVHCollision::Node* pNowDBVTNode = pNowParts->getDBVTNode();
        const u32 PartsDBVTType = pNowParts->getRegistDBVTType();
        cDynamicBVHCollision* pNowDBVT = nullptr;
        cDynamicBVHCollision* pNextDBVT = nullptr;
        switch (PartsDBVTType) {
        case Sbc::DBVT_TYPE_STOP:
            pNowDBVT = &getBroadPhaseDBVTStopForSbcParts(NowGroupIndex);
            pNextDBVT = &getBroadPhaseDBVTStopForSbcParts(NextGroupIndex);
            break;
        case Sbc::DBVT_TYPE_MOVE:
            pNowDBVT = &getBroadPhaseDBVTMoveForSbcParts(NowGroupIndex);
            pNextDBVT = &getBroadPhaseDBVTMoveForSbcParts(NextGroupIndex);
            break;
        default:
            continue;
        }
        const MtAABB NodeAABB = pNowDBVTNode->getAABB();
        pNowDBVT->removeLeaf(pNowDBVTNode);
        pNowParts->setDBVTNode(pNextDBVT->insertLeaf(NodeAABB, pNowParts), PartsDBVTType);
    }
}

__attribute__((weak)) MtObject* sCollision::Sbc::Parts::MyDTI::newInstance() const {
    DDON_STUB("sCollision::Sbc::Parts::MyDTI::newInstance")
    return nullptr;
}

sCollision::Sbc::Parts::~Parts() {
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

MtObject* sCollision::Sbc::MyDTI::newInstance() const {
    return new (16u) sCollision::Sbc;
}

sCollision::Sbc::~Sbc() {
    setResource(static_cast<rCollision*>(nullptr));
}

void sCollision::Sbc::releaseAllDynamicData() {
    setResource(static_cast<rCollision*>(nullptr));
}

void sCollision::Sbc::setGroupByBit(u32 GroupBit) {
    u8 t0 = mScrFilter.mScrGroupIndex;
    mScrFilter.setScrGroupByBit(GroupBit);
    (sCollision::mpInstance)->mSbcArray.sCollision::cSbcArrayBP::moveSbcGroupDBVT(*this, t0, mScrFilter.mScrGroupIndex);
}

void sCollision::Sbc::setResource(rCollision* pResource) {
    if (mpRSbc != nullptr) {
        mpRSbc->release();
        mpRSbc = nullptr;
    }
    mpRSbc = pResource;
    if (pResource == nullptr) {
        // workaround
        const u32 NowPartsNum = mPartsArrayNum;
        if (NowPartsNum != 0) {
            for (u32 i = 0; i < NowPartsNum; i++) {
                sCollision::getInstance()->setMatrixByIndexWithIndex(mSbcArrayIndex, i, nullptr, true);
            }
            if (mpPartsArray != nullptr) {
                delete[] mpPartsArray;
                mpPartsArray = nullptr;
            }
            mPartsArrayNum = 0;
        }
        sCollision::getInstance()->mSbcArray.unregistDBVTSbc(*this);
        mMatrixInfo.setMove(false);
        mMatrixInfo.setMatResetSet(true);
        for (u32 i = 0; i < 3; i++) {
            mMatrixInfo.freeMatrixByID(i);
        }
        return;
    }
    pResource->addRef();
    setPartsNum(pResource->getPartsInfoSize());
}

void sCollision::Sbc::setPartsNum(u32 NewPartsNum) {
    const u32 NowPartsNum = mPartsArrayNum;
    if (NowPartsNum != NewPartsNum) {
        for (u32 i = 0; i < NowPartsNum; i++) {
            sCollision::getInstance()->setMatrixByIndexWithIndex(mSbcArrayIndex, i, nullptr, true);
        }
        if (mpPartsArray != nullptr) {
            delete[] mpPartsArray;
            mpPartsArray = nullptr;
        }
        if (NewPartsNum != 0) {
            mpPartsArray = new sCollision::Sbc::Parts[NewPartsNum];
        }
        mPartsArrayNum = NewPartsNum;
    }
    for (u32 i = 0; i < NewPartsNum; i++) {
        mpPartsArray[i].initialize(this, i);
        if (mFlgCreateAllMove) {
            MtMatrix m = MtMatrix::Identity;
            sCollision::getInstance()->setMatrixByIndexWithIndex(mSbcArrayIndex, i, &m, true);
        }
    }
}

const MtDTI& sCollision::cSbcArrayBP::cDBVTMaster::getDTI() const {
    return sCollision::cSbcArrayBP::cDBVTMaster::DTI;
}

const MtDTI& sCollision::cSbcArrayBP::getDTI() const {
    return sCollision::cSbcArrayBP::DTI;
}

const MtDTI& sCollision::Sbc::Parts::getDTI() const {
    return sCollision::Sbc::Parts::DTI;
}

const MtDTI& sCollision::Sbc::getDTI() const {
    return sCollision::Sbc::DTI;
}

inline sCollision::cSbcArrayBP::cDBVTMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcArrayBP::cDBVTMaster::MyDTI sCollision::cSbcArrayBP::cDBVTMaster::DTI("sCollision::cSbcArrayBP::cDBVTMaster", &::MtObject::DTI, 592ul, 0u, 0u);

inline sCollision::cSbcArrayBP::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcArrayBP::MyDTI sCollision::cSbcArrayBP::DTI("sCollision::cSbcArrayBP", &::sCollision::cColArray::DTI, 17976ul, 0u, 0u);

inline sCollision::Sbc::Parts::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Sbc::Parts::MyDTI sCollision::Sbc::Parts::DTI("sCollision::Sbc::Parts", &::MtObject::DTI, 120ul, 0u, 0u);

inline sCollision::Sbc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Sbc::MyDTI sCollision::Sbc::DTI("sCollision::Sbc", &::MtObject::DTI, 184ul, 0u, 0u);

inline cDynamicBVHCollision::Node* sCollision::ColliderPassiveNodeInfo::getDBVTNode() const {
    return mpDBVTNode;
}

inline void sCollision::ColliderPassiveNodeInfo::setDBVTNode(cDynamicBVHCollision::Node* pNode) {
    mpDBVTNode = pNode;
}

inline bool sCollision::NodeList::isActive() {
    // unproven
    return mFlgActive;
}

inline void sCollision::Sbc::clearDBVTNode() {
    // unproven
    mpDBVTNode = nullptr;
    mDBVTType = DBVT_TYPE_NONE;
}

inline bool sCollision::Sbc::decrementMovePartsNum() {
    mMovePartsNum--;
    return mMovePartsNum < mPartsArrayNum;
}

inline bool sCollision::Sbc::getLocalAABB(MtAABB& aabb) const {
    if (mpRSbc != nullptr) {
        aabb = mpRSbc->mHeader.TotalAABB;
        return true;
    }
    return false;
}

inline bool sCollision::Sbc::incrementMovePartsNum() {
    mMovePartsNum++;
    return mMovePartsNum >= mPartsArrayNum;
}

inline u32 sCollision::Sbc::registSbcMatrixAll(const MtMatrix* pSetMatrix, bool FlgResetSet) {
    // unproven
    if (!mActive) {
        return 0;
    }
    mMatrixInfo.setMatrixForGame(pSetMatrix, FlgResetSet, true);
    return 1;
}

inline u32 sCollision::Sbc::registSbcPartsMatrix(sCollision::Sbc::Parts* pTargetParts, const MtMatrix& PartsMatrixNew, bool FlgResetset) {
    if (getResourceSbc() == nullptr || !isActive()) {
        return nCollision::cScrCollisionMoveMatrix::MOVING_SCR_ID_NOT_ACTIVE;
    }
    if (pTargetParts == nullptr || !pTargetParts->isActive()) {
        return nCollision::cScrCollisionMoveMatrix::MOVING_SCR_ID_NOT_ACTIVE;
    }
    return pTargetParts->setMatrixForGame(&PartsMatrixNew, FlgResetset);
}

inline void sCollision::Sbc::setDBVTNode(cDynamicBVHCollision::Node* pNewNode, u32 DBvtType) {
    mpDBVTNode = pNewNode;
    mDBVTType = DBvtType;
}

inline u32 sCollision::Sbc::unregistSbcPartsMatrix(u32 PartsIndex) {
    Parts* pTargetParts = getParts(PartsIndex);
    if (pTargetParts == nullptr) {
        return nCollision::cScrCollisionMoveMatrix::MOVING_SCR_ID_NOT_ACTIVE;
    }
    if (getResourceSbc() != nullptr && !isActive()) {
        return nCollision::cScrCollisionMoveMatrix::MOVING_SCR_ID_NOT_ACTIVE;
    }
    return pTargetParts->setMatrixForGame(nullptr, true);
}

inline sCollision::Sbc::Parts::Parts(sCollision::Sbc* pSbc, u32 PartsIndex) {
    // unproven
    initialize(pSbc, PartsIndex);
}

inline void sCollision::Sbc::Parts::clearDBVTNode() {
    mpDBVTNode = nullptr;
    mDBVTType = DBVT_TYPE_NONE;
}

inline void sCollision::Sbc::Parts::initialize(sCollision::Sbc* pSbc, u32 PartsIndex) {
    // unproven
    mpDBVTNode = nullptr;
    mDBVTType = sCollision::Sbc::DBVT_TYPE_NONE;
    mFlgActive = true;
    mpOwnerSbc = pSbc;
    mPartsIndex = PartsIndex;
}

inline void sCollision::Sbc::Parts::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void* sCollision::Sbc::Parts::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

inline void sCollision::Sbc::Parts::setDBVTNode(cDynamicBVHCollision::Node* pNewNode, u32 DBvtType) {
    mpDBVTNode = pNewNode;
    mDBVTType = DBvtType;
}

inline u32 sCollision::Sbc::Parts::setMatrixForGame(const MtMatrix* pSetMatrix, bool FlgResetSet) {
    // unproven
    return mMatrixInfo.setMatrixForGame(pSetMatrix, FlgResetSet, true);
}

inline cDynamicBVHCollision::Node* sCollision::SbcObject::cRegisterInfo::getDBVTNode() {
    return mpDBVTNode;
}

inline void sCollision::cSbcArrayBP::registDBVTSbc(sCollision::Sbc& TargetSbc, u32 DBVTCode) {
    if (TargetSbc.getDBVTNode() != nullptr) {
        return;
    }
    const rCollision* pRSbc = TargetSbc.getResourceSbcConst();
    if (pRSbc == nullptr) {
        return;
    }
    const u32 GroupIndex = TargetSbc.getGroupByIndex();
    cDynamicBVHCollision* pDBVT;
    switch (DBVTCode) {
    case Sbc::DBVT_TYPE_NONE:
        pDBVT = &getBroadPhaseDBVTStopForSbc(GroupIndex);
        break;
    case Sbc::DBVT_TYPE_STOP:
        pDBVT = &getBroadPhaseDBVTStopForAllSbc(GroupIndex);
        break;
    case Sbc::DBVT_TYPE_MOVE:
        pDBVT = &getBroadPhaseDBVTMoveForAllSbc(GroupIndex);
        break;
    default:
        return;
    }
    TargetSbc.setDBVTNode(pDBVT->insertLeaf(pRSbc->getBoundingAABBDirect(), &TargetSbc), DBVTCode);
}

inline void sCollision::cSbcArrayBP::unregistDBVTSbc(sCollision::Sbc& TargetSbc) {
    cDynamicBVHCollision::Node* t0 = TargetSbc.getDBVTNode();
    if (t0 == nullptr) {
        return;
    }
    const u32 t1 = TargetSbc.getGroupByIndex();
    cDynamicBVHCollision* t2;
    const u32 t3 = TargetSbc.getRegistDBVTType();
    if (t3 == Sbc::DBVT_TYPE_NONE) {
        t2 = &getBroadPhaseDBVTStopForSbc(t1);
    } else if (t3 == Sbc::DBVT_TYPE_STOP) {
        t2 = &getBroadPhaseDBVTStopForAllSbc(t1);
    } else if (t3 == Sbc::DBVT_TYPE_MOVE) {
        t2 = &getBroadPhaseDBVTMoveForAllSbc(t1);
    } else {
        return;
    }
    t2->removeLeaf(t0);
    TargetSbc.clearDBVTNode();
}

inline cDynamicBVHCollision::Node* sCollision::cSbcSkinMesh::cRegisterInfo::getDBVTNode() {
    return mpDBVTNode;
}

