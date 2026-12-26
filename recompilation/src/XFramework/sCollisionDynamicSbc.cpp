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

const MtDTI& sCollision::cSbcSkinMesh::getDTI() const {
    return sCollision::cSbcSkinMesh::DTI;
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

void sCollision::cSbcSkinMesh::runUnregisterUnitReserveAll() {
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
                    cRegisterInfo& NowUnregisterInfo = static_cast<cRegisterInfo&>(*v2_3);
                    if (NowUnregisterInfo.mpDBVTNode != nullptr) {
                        mDBVTDynamicSbc.removeLeaf(NowUnregisterInfo.mpDBVTNode);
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

MtObject* sCollision::cSbcSkinMesh::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcSkinMesh;
}

const MtDTI& sCollision::cSbcSkinMesh::cRegisterInfo::getDTI() const {
    return sCollision::cSbcSkinMesh::cRegisterInfo::DTI;
}

sCollision::cSbcSkinMesh::cRegisterInfo::~cRegisterInfo() {
}

MtObject* sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcSkinMesh::cRegisterInfo;
}

inline sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcSkinMesh::cRegisterInfo::MyDTI sCollision::cSbcSkinMesh::cRegisterInfo::DTI("sCollision::cSbcSkinMesh::cRegisterInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline sCollision::cSbcSkinMesh::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcSkinMesh::MyDTI sCollision::cSbcSkinMesh::DTI("sCollision::cSbcSkinMesh", &::MtObject::DTI, 1384ul, 0u, 0u);

inline void sCollision::SbcObject::cRegisterInfo::setEnable(bool FlgEnable) {
    mFlgEnable = FlgEnable;
    if (!FlgEnable && mpRegistGeometry != nullptr) {
        mUnregisterGroupIndex = mpRegistGeometry->getScrGroupIndex();
    }
}

inline void sCollision::cSbcSkinMesh::cRegisterInfo::setEnable(bool FlgEnable) {
    mFlgEnable = FlgEnable;
}

template MtTypedArray<sCollision::cSbcSkinMesh::cRegisterInfo>::~MtTypedArray();

