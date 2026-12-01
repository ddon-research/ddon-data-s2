// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sZone.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomCylinder.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cGridCollision.h"
#include "cSystem.h"
#include "cZoneLayout.h"
#include "cZoneListener.h"
#include "nZone.h"
#include "rZone.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sZone::getDTI() const {
    return sZone::DTI;
}

void* sZone::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sZone::DTI)->memAlloc(sz, align, sZone::DTI.mID);
}

sZone::sZone() {
    DDON_STUB("sZone::sZone")
    /* stub */
}

__attribute__((noinline)) sZone::~sZone() {
    DDON_STUB("sZone::~sZone")
    /* stub */
}

MtUI* sZone::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sZone::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLayoutArray", static_cast<MtObject*>(&mZoneLayoutArray), 0u, 0u);
}

void sZone::reset() {
    // Approximate from the ELF
    if (mZoneLayoutArray.mLength != 0) {
        u32 v0_0 = mZoneLayoutArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mZoneLayoutArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mZoneLayoutArray.mpArray[i0_3];
                v1_0 = mZoneLayoutArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mZoneLayoutArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mZoneLayoutArray.mpArray));
    }
    mZoneLayoutArray.mpArray = nullptr;
    mZoneLayoutArray.mBufsiz = 0;
    mZoneLayoutArray.mLength = 0;
}

void sZone::move() {
    // Approximate from the ELF
    if (mZoneLayoutArray.mLength != 0) {
        u32 v0_0 = mZoneLayoutArray.mLength;
        u32 i = 0;
        for (u32 v0_8 = mZoneLayoutArray.mLength - 1u;;) {
            if (i < v0_0) {
                if (mZoneLayoutArray.mpArray[i] != nullptr) {
                    static_cast<cZoneLayout*>(mZoneLayoutArray.mpArray[i])->move();
                }
            }
            if (i == v0_8) {
                break;
            } else {
                v0_0 = mZoneLayoutArray.mLength;
                i = i + 1u;
            }
        }
    }
}

void sZone::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    // Approximate from the ELF
    if (mZoneLayoutArray.mLength != 0) {
        u32 v0_0 = mZoneLayoutArray.mLength;
        u32 i = 0;
        for (u32 v0_8 = mZoneLayoutArray.mLength - 1u;;) {
            if (i < v0_0) {
                if (mZoneLayoutArray.mpArray[i] != nullptr) {
                    static_cast<cZoneLayout*>(mZoneLayoutArray.mpArray[i])->applyWorldOffset(offset, absolute_offset);
                }
            }
            if (i == v0_8) {
                break;
            } else {
                v0_0 = mZoneLayoutArray.mLength;
                i = i + 1u;
            }
        }
    }
}

void sZone::setQuaternion(u32 TargetZoneHandle, const MtQuaternion& NewZoneQuaternion) {
    if (TargetZoneHandle < mZoneLayoutArray.mLength) {
        if (mZoneLayoutArray.mpArray[TargetZoneHandle] != nullptr) {
            static_cast<cZoneLayout*>(mZoneLayoutArray.mpArray[TargetZoneHandle])->setQuaternion(NewZoneQuaternion);
        }
    }
}

__attribute__((weak)) void sZone::setup() {
}

u32 sZone::addZoneLayout(rZone* pSourceResource, const MtDTI* pGroupManagerDTI) {
    // Approximate from the ELF
    u32 retHandle = cZoneLayout::INVALID_HANDLE;
    if (pSourceResource != nullptr) {
        if (mFlgRuntimeLock[0]) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                    abort();
                }
                cZoneLayout* pZoneLayout = createZoneLayout(pSourceResource, pGroupManagerDTI);
                if (pZoneLayout != nullptr) {
                    u32 t0 = pZoneLayout->mIndex;
                    if (mFlgRuntimeLock[0]) {
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                            }
                        }
                    }
                    return t0;
                } else {
                    if (mFlgRuntimeLock[0]) {
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                            }
                        }
                    }
                    return retHandle;
                }
            } else {
                cZoneLayout* pZoneLayout = createZoneLayout(pSourceResource, pGroupManagerDTI);
                if (pZoneLayout != nullptr) {
                    u32 t0 = pZoneLayout->mIndex;
                    if (mFlgRuntimeLock[0]) {
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                            }
                        }
                    }
                    return t0;
                } else {
                    if (mFlgRuntimeLock[0]) {
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                            }
                        }
                    }
                    return retHandle;
                }
            }
        } else {
            cZoneLayout* pZoneLayout = createZoneLayout(pSourceResource, pGroupManagerDTI);
            if (pZoneLayout != nullptr) {
                u32 t0 = pZoneLayout->mIndex;
                if (mFlgRuntimeLock[0]) {
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
                return t0;
            } else {
                if (mFlgRuntimeLock[0]) {
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
                return retHandle;
            }
        }
    } else {
        return retHandle;
    }
}

bool sZone::deleteZoneHandle(u32 handle) {
    return deleteZoneHandleByIndex(handle);
}

__attribute__((weak)) bool sZone::deleteZoneHandleByIndex(u32 index) {
    if (index == cZoneLayout::INVALID_INDEX) {
        return false;
    }
    
    if (mFlgRuntimeLock[LOCK_TYPE_DELETE_ZONE_RESOURCE] && (mThreadSafe | cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    
    bool ret;
    if (index < mZoneLayoutArray.mLength && mZoneLayoutArray.mpArray[index] != nullptr) {
        delete mZoneLayoutArray.mpArray[static_cast<s32>(index)];
        mZoneLayoutArray.mpArray[static_cast<s32>(index)] = nullptr;
        if (--mZoneLayoutNum == 0) {
            mZoneLayoutArray.clear(true);
        }
        ret = true;
    } else {
        ret = false;
    }
    
    if (mFlgRuntimeLock[LOCK_TYPE_DELETE_ZONE_RESOURCE] && (mThreadSafe | cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return ret;
}

bool sZone::addListener(cZoneListener* pTargetListener, u32 HitTargetZoneHandle) {
    if (pTargetListener != nullptr) {
        return addListener(*pTargetListener, HitTargetZoneHandle);
    } else {
        return false;
    }
}

__attribute__((weak)) bool sZone::addListener(cZoneListener& TargetListener, u32 HitTargetZoneHandle) {
    DDON_STUB("sZone::addListener")
    return {};
}

void sZone::removeListener(cZoneListener* pTargetListener) {
    if (pTargetListener == nullptr) {
        return;
    }
    pTargetListener->unregisterTargetZoneLayout();
}

bool sZone::moveListener(cZoneListener* pListener) {
    if (pListener != nullptr) {
        return moveListener(*pListener);
    } else {
        return false;
    }
}

__attribute__((weak)) bool sZone::moveListener(cZoneListener& Listener) {
    DDON_STUB("sZone::moveListener")
    return {};
}

bool sZone::moveListenerLineSegment(cZoneListener* pListener) {
    if (pListener != nullptr) {
        return moveListenerLineSegment(*pListener);
    } else {
        return false;
    }
}

__attribute__((weak)) bool sZone::moveListenerLineSegment(cZoneListener& Listener) {
    DDON_STUB("sZone::moveListenerLineSegment")
    return {};
}

__attribute__((weak)) u32 sZone::callbackHitFoundDynamicShapeByDBVT(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    DDON_STUB("sZone::callbackHitFoundDynamicShapeByDBVT")
    return {};
}

__attribute__((weak)) u32 sZone::callbackHitFoundStaticShapeByGrid(uintptr UserParam, u32 TargetIndex, uintptr SystemParam) {
    DDON_STUB("sZone::callbackHitFoundStaticShapeByGrid")
    return {};
}

__attribute__((weak)) u32 sZone::callbackHitFoundBroadPhaseMain(sZone::SearchParam& param, nZone::cLayoutElement& TargetElement) {
    DDON_STUB("sZone::callbackHitFoundBroadPhaseMain")
    return {};
}

__attribute__((weak)) cZoneLayout* sZone::createZoneLayout(rZone* pSourceResource, const MtDTI* pGroupManagerDTI) {
    DDON_STUB("sZone::createZoneLayout")
    return nullptr;
}

__attribute__((weak)) bool sZone::moveListenerMainForRuntime(sZone::SearchParam& param, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, u32 CollisionType) {
    DDON_STUB("sZone::moveListenerMainForRuntime")
    return {};
}

__attribute__((weak)) bool sZone::moveListenerMainForRuntimeGrid(sZone::SearchParam& param, cGridCollision& TargetGrid, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, cZoneLayout::cInGameGroupManager* pTargetGroupManager, u32 CollisionType) {
    DDON_STUB("sZone::moveListenerMainForRuntimeGrid")
    return {};
}

__attribute__((weak)) bool sZone::moveListenerMainForGlobal(sZone::SearchParam& param, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, cZoneLayout::cInGameGroupManager* pTargetGroupManager, u32 CollisionType) {
    DDON_STUB("sZone::moveListenerMainForGlobal")
    return {};
}

__attribute__((weak)) bool sZone::moveListenerMainForRuntimeGroup(sZone::SearchParam& param, cZoneLayout::cInGameGroupManager& TargetGroupManager, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, u32 CollisionType) {
    DDON_STUB("sZone::moveListenerMainForRuntimeGroup")
    return {};
}

__attribute__((weak)) bool sZone::moveListenerMainForRuntimeAll(sZone::SearchParam& param, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, u32 CollisionType) {
    DDON_STUB("sZone::moveListenerMainForRuntimeAll")
    return {};
}

__attribute__((weak)) bool sZone::moveListenerMainForNonBroadPhase(sZone::SearchParam& param, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, u32 CollisionType) {
    DDON_STUB("sZone::moveListenerMainForNonBroadPhase")
    return {};
}

inline sZone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sZone::MyDTI sZone::DTI("sZone", &::cSystem::DTI, 752ul, 0u, 0u);

sZone* sZone::mpInstance;

__attribute__((weak)) MtObject* sZone::MyDTI::newInstance() const {
    DDON_STUB("sZone::MyDTI::newInstance")
    return nullptr;
}

sZone::SearchParam::SearchParam(cZoneListener& Listener, MtTypedArray<nZone::cLayoutElement>& HitLayoutArray, u32 _ThreadIndex, u32 UseCollisionType) {
    DDON_STUB("sZone::SearchParam::SearchParam")
    /* stub */
}

template MtTypedArray<cZoneLayout>::~MtTypedArray();

