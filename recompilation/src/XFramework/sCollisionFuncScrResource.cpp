// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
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
#include "../MT/MtMemory.h"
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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sCollision::SBC_HANDLE sCollision::registResource(rCollision* pResource, u32 type, u8 group, bool FlgForceRegist, bool FlgEnableMove) {
    return mSbcArray.registResource(pResource, type, group, FlgForceRegist, FlgEnableMove);
}

sCollision::cSbcSkinMesh::cRegisterInfo* sCollision::registResource(uDynamicSbc& DynamicSbc) {
    return mSbcSkinMesh.registerUnit(DynamicSbc);
}

sCollision::SbcObject::cRegisterInfo* sCollision::registerScrollCollisionNode(uScrollCollisionGeometry& node) {
    return mSbcObject.reserveRegisterNode(node);
}

void sCollision::reserveRegistResource(rCollision* pResource, sCollision::SBC_HANDLE& OutputSbcHandle, u32 type, u8 group) {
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
    cSbcRegistReserveInfo ReserveInfo;
    if (!ReserveInfo.registReserveInfo(pResource, &OutputSbcHandle, type, group)) {
        return;
    }
    cSbcRegistReserveArray& reserveArray = mSbcRegistReserveArray[ThreadIndex];
    if (reserveArray.mLength >= reserveArray.mBufsiz) {
        reserveArray.extendBuffer(reserveArray.mBufsiz + 1);
    }
    cSbcRegistReserveInfo* pArray = static_cast<cSbcRegistReserveInfo*>(reserveArray.mpParam);
    pArray[reserveArray.mLength++] = ReserveInfo;
    sceAtomicIncrement32(&mSbcRegistReserveArrayNowFrameRegistCount);
}

void sCollision::unregistResourceFromIndex(u32 index) {
    if (index < getSbcSize()) {
        Sbc* pSbc = static_cast<Sbc*>(mSbcArray.mpArray[index]);
        if (pSbc != nullptr) {
            u32 t0 = pSbc->mRefCount;
            if (t0 != 0) {
                pSbc->mRefCount = t0 - 1u;
                if ((t0 - 1u) == 0) {
                    pSbc->releaseAllDynamicData();
                    if (mIsDeleteSbc_OnUnregistResource) {
                        delete pSbc;
                        mSbcArray.mpArray[index] = nullptr;
                    }
                }
            } else {
                pSbc->releaseAllDynamicData();
                if (mIsDeleteSbc_OnUnregistResource) {
                    delete pSbc;
                    mSbcArray.mpArray[index] = nullptr;
                }
            }
        }
    }
}

void sCollision::unregistResource(sCollision::SBC_HANDLE SbcHandle) {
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

rCollision* sCollision::getResource(u32 index) {
    if (index < getSbcSize()) {
        Sbc* pSbc = static_cast<Sbc*>(mSbcArray.mpArray[index]);
        if (pSbc != nullptr) {
            return pSbc->mpRSbc;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

rCollision* sCollision::getResourceFromHandle(sCollision::SBC_HANDLE SbcHandle) {
    u32 index = SbcHandle;
    Sbc* t0 = getSbc(index);
    return t0 != nullptr ? t0->mpRSbc : nullptr;
}

rCollision* sCollision::getDataFromHandle(sCollision::SBC_HANDLE SbcHandle) {
    Sbc* t0 = getSbc(SbcHandle);
    return t0 != nullptr ? t0->mpRSbc : nullptr;
}

