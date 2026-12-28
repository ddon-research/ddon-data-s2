// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include "sCollision.h"
#include "../MT/MtAllocator.h"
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
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "nPhysicsThread.h"
#include "rCollision.h"
#include "sMain.h"
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* sCollision::SbcObject::cRegisterInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::SbcObject::cRegisterInfo;
}

sCollision::SbcObject::cRegisterInfo::~cRegisterInfo() {
}

bool sCollision::SbcObject::cRegisterInfo::isEnable() const {
    return mFlgEnable;
}

MtObject* sCollision::SbcObject::MyDTI::newInstance() const {
    return new (16u) sCollision::SbcObject;
}

sCollision::SbcObject::SbcObject() {
    mFlgActive = true;
    mFlgAutoRemoveDBVTNoUseBuffer = false;
    mReserveRegisterNum = 0;
    mReserveUnregisterNum = 0;
    mRegisterArray.mAutoDelete = true;
}

sCollision::SbcObject::~SbcObject() {
}

void sCollision::SbcObject::initialize() {
}

void sCollision::SbcObject::setup() {
    unregisterNodeAll();
}

void sCollision::SbcObject::unregisterNodeAll() {
    if (mReserveUnregisterNum <= 0) {
        return;
    }
    mReserveUnregisterNum = 0;
    for (u32 i = 0; i < 19; i++) {
        const u32 NowThreadReserveNum = mReserveUnregisterArray[i].size();
        if (NowThreadReserveNum == 0) {
            continue;
        }
        for (u32 j = 0; j < NowThreadReserveNum; j++) {
            cRegisterInfo& NowRegisterInfo = *mReserveUnregisterArray[i].at(j);
            const u32 GroupIndex = NowRegisterInfo.getUnregisterGroupIndex();
            if (NowRegisterInfo.getDBVTType() == DBVT_TYPE_STOP) {
                getBroadPhaseDBVTForStop(GroupIndex).removeLeaf(NowRegisterInfo.getDBVTNode());
                if (mFlgAutoRemoveDBVTNoUseBuffer) {
                    getBroadPhaseDBVTForStop(GroupIndex).removeWorkBuffer();
                }
            } else if (NowRegisterInfo.getDBVTType() == DBVT_TYPE_MOVE) {
                getBroadPhaseDBVTForMove(GroupIndex).removeLeaf(NowRegisterInfo.getDBVTNode());
                if (mFlgAutoRemoveDBVTNoUseBuffer) {
                    getBroadPhaseDBVTForMove(GroupIndex).removeWorkBuffer();
                }
            }
            mRegisterArray.erase(&NowRegisterInfo);
        }
        mReserveUnregisterArray[i].clear(false);
    }
}

void sCollision::SbcObject::move() {
    registerNodeAll();
    unregisterNodeAll();
    u32 v0_10 = mRegisterArray.mLength;
    if (v0_10 != 0) {
        for (u32 i = 0;;) {
            cRegisterInfo* pNowRegisterInfo = static_cast<cRegisterInfo*>(mRegisterArray.mpArray[i]);
            pNowRegisterInfo->mpRegistGeometry->moveForSystem();
            if (v0_10 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    mFlgAutoRemoveDBVTNoUseBuffer = false;
}

void sCollision::SbcObject::registerNodeAll() {
    if (mReserveRegisterNum > 0) {
        mReserveRegisterNum = 0;
        for (u32 i = 0; i < 19; i++) {
            const u32 NowThreadReserveNum = mReserveRegisterArray[i].length();
            if (NowThreadReserveNum > 0) {
                for (u32 j = 0; j < NowThreadReserveNum; j++) {
                    cRegisterInfo& NowRegisterInfo = *static_cast<cRegisterInfo*>(mReserveRegisterArray[i].at(j));
                    uScrollCollisionGeometry& ScrGeometry = *NowRegisterInfo.mpRegistGeometry;
                    NowRegisterInfo.mFlgEnable = true;
                    ScrGeometry.updateBoundingAABB();
                    mRegisterArray.add(&NowRegisterInfo);
                    const bool FlgMove = ScrGeometry.isMoveByScrMatrix();
                    const bool FlgReset = ScrGeometry.isResetSetByScrMatrix();
                    const u32 GroupIndex = ScrGeometry.getScrGroupIndex();
                    if (!FlgReset && FlgMove) {
                        NowRegisterInfo.mpDBVTNode = mDBVTMoveBasicSCR[GroupIndex].insertLeaf(ScrGeometry.getBoundingAABB(), &ScrGeometry);
                        NowRegisterInfo.mDBVTType = DBVT_TYPE_MOVE;
                    } else {
                        NowRegisterInfo.mpDBVTNode = mDBVTStopBasicSCR[GroupIndex].insertLeaf(ScrGeometry.getBoundingAABB(), &ScrGeometry);
                        NowRegisterInfo.mDBVTType = DBVT_TYPE_STOP;
                    }
                }
                mReserveRegisterArray[i].clear(false);
            }
        }
        mFlgAutoRemoveDBVTNoUseBuffer = false;
    }
}

void sCollision::SbcObject::runReserveunregisterPG() {
    unregisterNodeAll();
}

void sCollision::SbcObject::applyWorldOffset(const MtVector3& absolute_offset) {
    const u32 NodeNum = mRegisterArray.size();
    for (u32 i = 0; i < NodeNum; i++) {
        uScrollCollisionGeometry* pRegistUnit = getNode(i);
        if (pRegistUnit == nullptr) {
            continue;
        }
        MtMatrix matNow = pRegistUnit->getScrMoveMatrixNow();
        MtMatrix matOld = pRegistUnit->getScrMoveMatrixOld();
        matOld.m[3] = MtVector4(absolute_offset, 1.0f);
        matNow.m[3] = matOld.m[3];
        if (pRegistUnit->isMoveByScrMatrix() && !pRegistUnit->isResetSetByScrMatrix()) {
            pRegistUnit->setScrMoveMatrix(matOld, false);
            pRegistUnit->moveForSystem();
            pRegistUnit->setScrMoveMatrix(matNow, false);
            pRegistUnit->moveForSystem();
        } else {
            pRegistUnit->setScrMoveMatrix(matNow, true);
            pRegistUnit->moveForSystem();
        }
    }
}

void sCollision::SbcObject::removeBroadPhaseDBVTNoUseBuffer() {
    for (u32 i = 0; i < 32; i++) {
        mDBVTStopBasicSCR[i].removeWorkBuffer();
        mDBVTMoveBasicSCR[i].removeWorkBuffer();
    }
    for (u32 i = 0; i < 19; i++) {
        mReserveRegisterArray[i].clear(false);
        mReserveUnregisterArray[i].clear(false);
    }
}

sCollision::SbcObject::cRegisterInfo* sCollision::SbcObject::reserveRegisterNode(uScrollCollisionGeometry& ScrGeometry) {
    u32 JobThreadID = sMain::getInstance()->getJobThreadIndex();
    if (JobThreadID == 0xffffffff) {
        JobThreadID = sMain::getInstance()->getDelayJobThreadIndex();
        if (JobThreadID != 0xffffffff) {
            JobThreadID += 6;
        } else {
            JobThreadID = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            JobThreadID = JobThreadID != 0xffffffff ? JobThreadID + 12 : 18;
        }
    }
    cRegisterInfo* pRegisterInfo = new (16u) cRegisterInfo;
    pRegisterInfo->setRegisterGeometryUnit(&ScrGeometry);
    mReserveRegisterArray[JobThreadID].add(pRegisterInfo);
    sceAtomicIncrement32(&mReserveRegisterNum);
    return pRegisterInfo;
}

void sCollision::SbcObject::reserveUnregisterNode(sCollision::SbcObject::cRegisterInfo& RegisterInfo) {
    if (!RegisterInfo.isEnable()) {
        return;
    }
    u32 JobThreadID = sMain::getInstance()->getJobThreadIndex();
    if (JobThreadID == 0xffffffff) {
        JobThreadID = sMain::getInstance()->getDelayJobThreadIndex();
        if (JobThreadID != 0xffffffff) {
            JobThreadID += 6;
        } else {
            JobThreadID = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            JobThreadID = JobThreadID != 0xffffffff ? JobThreadID + 12 : 18;
        }
    }
    RegisterInfo.setEnable(false);
    mReserveUnregisterArray[JobThreadID].add(&RegisterInfo);
    sceAtomicIncrement32(&mReserveUnregisterNum);
}

void sCollision::SbcObject::updateScrCollisionGeometry(sCollision::SbcObject::cRegisterInfo& RegisterInfo, u32 MoveCode) {
    uScrollCollisionGeometry& ScrGeometry = *RegisterInfo.getRegisterGeometryUnit();
    const bool FlgMove = ScrGeometry.isMoveByScrMatrix();
    const bool FlgReset = ScrGeometry.isResetSetByScrMatrix();
    const u32 GroupIndex = ScrGeometry.getScrGroupIndex();
    if (!FlgReset && FlgMove) {
        if (RegisterInfo.getDBVTType() == DBVT_TYPE_MOVE) {
            getBroadPhaseDBVTForMove(GroupIndex).updateLeaf(ScrGeometry.getBoundingAABB(), RegisterInfo.getDBVTNode(), cDynamicBVHCollision::UPDATE_LV2);
        } else {
            getBroadPhaseDBVTForStop(GroupIndex).removeLeaf(RegisterInfo.getDBVTNode());
            if (mFlgAutoRemoveDBVTNoUseBuffer) {
                getBroadPhaseDBVTForStop(GroupIndex).removeWorkBuffer();
            }
            RegisterInfo.mpDBVTNode = getBroadPhaseDBVTForMove(GroupIndex).insertLeaf(ScrGeometry.getBoundingAABB(), &ScrGeometry);
            RegisterInfo.mDBVTType = DBVT_TYPE_MOVE;
        }
    } else {
        if (RegisterInfo.getDBVTType() == DBVT_TYPE_MOVE) {
            getBroadPhaseDBVTForMove(GroupIndex).removeLeaf(RegisterInfo.getDBVTNode());
            if (mFlgAutoRemoveDBVTNoUseBuffer) {
                getBroadPhaseDBVTForMove(GroupIndex).removeWorkBuffer();
            }
            RegisterInfo.mpDBVTNode = getBroadPhaseDBVTForStop(GroupIndex).insertLeaf(ScrGeometry.getBoundingAABB(), &ScrGeometry);
            RegisterInfo.mDBVTType = DBVT_TYPE_STOP;
        } else {
            getBroadPhaseDBVTForStop(GroupIndex).updateLeaf(ScrGeometry.getBoundingAABB(), RegisterInfo.getDBVTNode(), cDynamicBVHCollision::UPDATE_LV2);
        }
    }
}

const MtDTI& sCollision::SbcObject::cRegisterInfo::getDTI() const {
    return sCollision::SbcObject::cRegisterInfo::DTI;
}

const MtDTI& sCollision::SbcObject::getDTI() const {
    return sCollision::SbcObject::DTI;
}

inline sCollision::SbcObject::cRegisterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcObject::cRegisterInfo::MyDTI sCollision::SbcObject::cRegisterInfo::DTI("sCollision::SbcObject::cRegisterInfo", &::MtObject::DTI, 40ul, 0u, 0u);

inline sCollision::SbcObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcObject::MyDTI sCollision::SbcObject::DTI("sCollision::SbcObject", &::MtObject::DTI, 8456ul, 0u, 0u);

inline cDynamicBVHCollision::Node* sCollision::ColliderPassiveNodeInfo::getDBVTNode() const {
    return mpDBVTNode;
}

inline uScrollCollisionGeometry* sCollision::SbcObject::getNode(u32 ArrayIndex) {
    if (mRegisterArray.at(ArrayIndex) == nullptr) {
        return nullptr;
    }
    return mRegisterArray.at(ArrayIndex)->getRegisterGeometryUnit();
}

inline cDynamicBVHCollision::Node* sCollision::SbcObject::cRegisterInfo::getDBVTNode() {
    return mpDBVTNode;
}

inline sCollision::SbcObject::DBVT_TYPE sCollision::SbcObject::cRegisterInfo::getDBVTType() {
    return mDBVTType;
}

inline uScrollCollisionGeometry* sCollision::SbcObject::cRegisterInfo::getRegisterGeometryUnit() const {
    return mpRegistGeometry;
}

inline u32 sCollision::SbcObject::cRegisterInfo::getUnregisterGroupIndex() const {
    return mUnregisterGroupIndex;
}

inline void sCollision::SbcObject::cRegisterInfo::setEnable(bool FlgEnable) {
    mFlgEnable = FlgEnable;
    if (!FlgEnable && mpRegistGeometry != nullptr) {
        mUnregisterGroupIndex = mpRegistGeometry->getScrGroupIndex();
    }
}

inline void sCollision::SbcObject::cRegisterInfo::setRegisterGeometryUnit(uScrollCollisionGeometry* pUnit) {
    mpRegistGeometry = pUnit;
}

inline cDynamicBVHCollision::Node* sCollision::cSbcSkinMesh::cRegisterInfo::getDBVTNode() {
    return mpDBVTNode;
}

inline void sCollision::cSbcSkinMesh::cRegisterInfo::setEnable(bool FlgEnable) {
    mFlgEnable = FlgEnable;
}

template MtTypedArray<sCollision::SbcObject::cRegisterInfo>::~MtTypedArray();

