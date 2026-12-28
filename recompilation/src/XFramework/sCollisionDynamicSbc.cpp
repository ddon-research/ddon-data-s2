// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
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
#include "../MT/MtProfiler.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "nPhysicsThread.h"
#include "rCollision.h"
#include "sMain.h"
#include "uDynamicSbc.h"
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcSkinMesh::cRegisterInfo;
}

sCollision::cSbcSkinMesh::cRegisterInfo::~cRegisterInfo() {
}

MtObject* sCollision::cSbcSkinMesh::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcSkinMesh;
}

sCollision::cSbcSkinMesh::cSbcSkinMesh() {
    mFlgActive = true;
    mDynamicSbcArray.setAutoDelete(true);
    mReserveRegisterNum = 0;
    mReserveUnregisterNum = 0;
    mFlgAutoRemoveDBVTNoUseBuffer = false;
}

sCollision::cSbcSkinMesh::~cSbcSkinMesh() {
    mDynamicSbcArray.deleteAll(true);
}

void sCollision::cSbcSkinMesh::setup() {
    runUnregisterUnitReserveAll();
}

void sCollision::cSbcSkinMesh::runReserveunregisterPG() {
    runUnregisterUnitReserveAll();
}

void sCollision::cSbcSkinMesh::move() {
    if (mReserveRegisterNum > 0) {
        mReserveRegisterNum = 0;
        for (u32 i = 0; i < 19; i++) {
            u32 len = mReserveRegisterArray[i].mLength;
            if (len != 0) {
                for (u32 j = 0; j < len; j++) {
                    static_cast<cRegisterInfo*>(mReserveRegisterArray[i].mpArray[j])->mFlgEnable = true;
                }
                u32 oldLen = mDynamicSbcArray.mLength;
                mDynamicSbcArray.resize(oldLen + len);
                if (mReserveRegisterArray[i].mLength != 0) {
                    memcpy(&mDynamicSbcArray.mpArray[oldLen], &mReserveRegisterArray[i].mpArray[0], sizeof(MtObject*) * mReserveRegisterArray[i].mLength);
                }
                mReserveRegisterArray[i].mLength = 0;
            }
        }
        mFlgAutoRemoveDBVTNoUseBuffer = false;
    }
    runUnregisterUnitReserveAll();
    const u32 ArrayLength = mDynamicSbcArray.mLength;
    sMain* pMain = sMain::getInstance();
    if (pMain->getJobThreadNum() == 1) {
        for (u32 i = 0; i < ArrayLength; i++) {
            cRegisterInfo* pInfo = static_cast<cRegisterInfo*>(mDynamicSbcArray.mpArray[i]);
            uDynamicSbc* pDSbc = pInfo->mpRegisterUnit;
            cDynamicBVHCollision::Node* pDBVTNode = pInfo->mpDBVTNode;
            const MtAABB& DSbcAABB = pDSbc->mBoundingAABB;
            if (pDSbc->mBeFlag == 2 && (pDSbc->mUnitAttr & 1)) {
                pDSbc->mFlgMultiThread = false;
                pDSbc->updateCollision(true, true, true, true);
                if (pDBVTNode != nullptr) {
                    mDBVTDynamicSbc.updateLeaf(DSbcAABB, pDBVTNode, cDynamicBVHCollision::UPDATE_LV2);
                } else {
                    static_cast<cRegisterInfo*>(mDynamicSbcArray.mpArray[i])->mpDBVTNode = mDBVTDynamicSbc.insertLeaf(DSbcAABB, pDSbc);
                }
            }
        }
    } else {
        {
            bool FlgRun = false;
            for (u32 i = 0; i < ArrayLength; i++) {
                uDynamicSbc* pDSbc = static_cast<cRegisterInfo*>(mDynamicSbcArray.mpArray[i])->mpRegisterUnit;
                if (pDSbc->mBeFlag == 2 && (pDSbc->mUnitAttr & 1)) {
                    pDSbc->mFlgMultiThread = true;
                    pDSbc->updateCollision(true, false, false, false);
                    FlgRun = true;
                }
            }
            if (FlgRun) {
                sMain::getInstance()->executeJob(sMain::JOB_DYNAMIC32);
            }
        }
    }
        {
            bool FlgRun = false;
            for (u32 i = 0; i < ArrayLength; i++) {
                uDynamicSbc* pDSbc = static_cast<cRegisterInfo*>(mDynamicSbcArray.mpArray[i])->mpRegisterUnit;
                if (pDSbc->mBeFlag == 2 && (pDSbc->mUnitAttr & 1)) {
                    pDSbc->mFlgMultiThread = true;
                    pDSbc->updateCollision(false, true, false, false);
                    FlgRun = true;
                }
            }
            if (FlgRun) {
                sMain::getInstance()->executeJob(sMain::JOB_DYNAMIC32);
            }
        }
        {
            for (u32 i = 0; i < ArrayLength; i++) {
                cRegisterInfo* pInfo = static_cast<cRegisterInfo*>(mDynamicSbcArray.mpArray[i]);
                uDynamicSbc* pDSbc = pInfo->mpRegisterUnit;
                cDynamicBVHCollision::Node* pDBVTNode = pInfo->mpDBVTNode;
                const MtAABB& DSbcAABB = pDSbc->mBoundingAABB;
                if (pDSbc->mBeFlag == 2 && (pDSbc->mUnitAttr & 1)) {
                    pDSbc->mFlgMultiThread = true;
                    pDSbc->updateCollision(false, false, true, true);
                    if (pDBVTNode != nullptr) {
                        mDBVTDynamicSbc.updateLeaf(DSbcAABB, pDBVTNode, cDynamicBVHCollision::UPDATE_LV2);
                    } else {
                        static_cast<cRegisterInfo*>(mDynamicSbcArray.mpArray[i])->mpDBVTNode = mDBVTDynamicSbc.insertLeaf(DSbcAABB, pDSbc);
                    }
                }
            }
        }
}

void sCollision::cSbcSkinMesh::runUnregisterUnitReserveAll() {
    if (mReserveUnregisterNum <= 0) {
        return;
    }
    mReserveUnregisterNum = 0;
    for (u32 i = 0; i < 19; i++) {
        const u32 NowThreadUnreserveNum = mReserveUnregisterArray[i].length();
        if (NowThreadUnreserveNum == 0) {
            continue;
        }
        for (u32 j = 0; j < NowThreadUnreserveNum; j++) {
            cRegisterInfo& NowUnregisterInfo = *mReserveUnregisterArray[i].at(j);
            cDynamicBVHCollision::Node* pDBVTNode = NowUnregisterInfo.getDBVTNode();
            if (pDBVTNode != nullptr) {
                mDBVTDynamicSbc.removeLeaf(pDBVTNode);
            }
            mDynamicSbcArray.erase(&NowUnregisterInfo);
        }
        mReserveUnregisterArray[i].clear(false);
    }
}

sCollision::cSbcSkinMesh::cRegisterInfo* sCollision::cSbcSkinMesh::registerUnit(uDynamicSbc& RegisterDynamicSbc) {
    if (RegisterDynamicSbc.getDTI().getID() != uDynamicSbc::DTI.getID()) {
        return nullptr;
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
    cRegisterInfo* pRegisterInfo = new (16u) cRegisterInfo();
    pRegisterInfo->setRegisterUnit(&RegisterDynamicSbc);
    mReserveRegisterArray[ThreadIndex].add(pRegisterInfo);
    sceAtomicIncrement32(&mReserveRegisterNum);
    return pRegisterInfo;
}

void sCollision::cSbcSkinMesh::unregisterUnit(sCollision::cSbcSkinMesh::cRegisterInfo& UnregisterInfo) {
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
    UnregisterInfo.setEnable(false);
    mReserveUnregisterArray[ThreadIndex].add(&UnregisterInfo);
    sceAtomicIncrement32(&mReserveUnregisterNum);
}

cDynamicBVHCollision& sCollision::cSbcSkinMesh::getDBVTDynamicSbc() {
    return mDBVTDynamicSbc;
}

void sCollision::cSbcSkinMesh::removeBroadPhaseDBVTNoUseBuffer() {
    mDBVTDynamicSbc.removeWorkBuffer();
}

const MtDTI& sCollision::cSbcSkinMesh::cRegisterInfo::getDTI() const {
    return sCollision::cSbcSkinMesh::cRegisterInfo::DTI;
}

const MtDTI& sCollision::cSbcSkinMesh::getDTI() const {
    return sCollision::cSbcSkinMesh::DTI;
}

inline sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI sCollision::cSbcSkinMesh::cRegisterInfo::DTI("sCollision::cSbcSkinMesh::cRegisterInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline sCollision::cSbcSkinMesh::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcSkinMesh::MyDTI sCollision::cSbcSkinMesh::DTI("sCollision::cSbcSkinMesh", &::MtObject::DTI, 1384ul, 0u, 0u);

inline cDynamicBVHCollision::Node* sCollision::ColliderPassiveNodeInfo::getDBVTNode() const {
    return mpDBVTNode;
}

inline cDynamicBVHCollision::Node* sCollision::SbcObject::cRegisterInfo::getDBVTNode() {
    return mpDBVTNode;
}

inline void sCollision::SbcObject::cRegisterInfo::setEnable(bool FlgEnable) {
    mFlgEnable = FlgEnable;
    if (!FlgEnable && mpRegistGeometry != nullptr) {
        mUnregisterGroupIndex = mpRegistGeometry->getScrGroupIndex();
    }
}

inline cDynamicBVHCollision::Node* sCollision::cSbcSkinMesh::cRegisterInfo::getDBVTNode() {
    return mpDBVTNode;
}

inline void sCollision::cSbcSkinMesh::cRegisterInfo::setEnable(bool FlgEnable) {
    mFlgEnable = FlgEnable;
}

inline void sCollision::cSbcSkinMesh::cRegisterInfo::setRegisterUnit(uDynamicSbc* pUnit) {
    mpRegisterUnit = pUnit;
}

template MtTypedArray<sCollision::cSbcSkinMesh::cRegisterInfo>::~MtTypedArray();

