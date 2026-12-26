// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sZone.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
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

using u32 = unsigned int;
namespace nZone { bool compareLayoutElementLayoutGroupID(const nZone::cLayoutElement* le, const nZone::cLayoutElement* re, u32 param); }
using u32 = unsigned int;
namespace nZone { bool compareLayoutElementPriorityEqualLayoutGroup(const nZone::cLayoutElement* le, const nZone::cLayoutElement* re, u32 param); }

const MtDTI& sZone::getDTI() const {
    return sZone::DTI;
}

void* sZone::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sZone::DTI)->memAlloc(sz, align, sZone::DTI.mID);
}

sZone::sZone() {
    sZone::mpInstance = this;
    mZoneLayoutArray.mAutoDelete = true;
    mFlgRuntimeLock[0] = true;
    mFlgRuntimeLock[1] = true;
    mZoneLayoutNum = 0;
    for (u32 i = 0; i < 19; ++i) {
        mRunCounter[i] = 0;
    }
    mFlgRuntimeLock[2] = false;
    mFlgRuntimeLock[3] = false;
}

sZone::~sZone() {
    mpInstance = nullptr;
    mZoneLayoutArray.deleteAll(true);
}

MtUI* sZone::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sZone::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLayoutArray", static_cast<MtObject*>(&mZoneLayoutArray), 0u, 0u);
}

void sZone::reset() {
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

void sZone::setup() {
}

u32 sZone::addZoneLayout(rZone* pSourceResource, const MtDTI* pGroupManagerDTI) {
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

bool sZone::deleteZoneHandleByIndex(u32 index) {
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

bool sZone::addListener(cZoneListener& TargetListener, u32 HitTargetZoneHandle) {
    bool ret = true;
    lockFunc(LOCK_TYPE_ADD_LISTENER);
    cZoneLayout* pTargetLayout = getZoneLayoutFromHandle(HitTargetZoneHandle);
    if (pTargetLayout != nullptr) {
        TargetListener.registerTargetZoneLayout(*pTargetLayout, pTargetLayout->getIndex(), HitTargetZoneHandle);
    } else {
        ret = false;
    }
    unlockFunc(LOCK_TYPE_ADD_LISTENER);
    return ret;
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

u32 sZone::callbackHitFoundDynamicShapeByDBVT(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    SearchParam& param = *static_cast<SearchParam*>(pUserPtr);
    nZone::cLayoutElement* pTargetElement = static_cast<nZone::cLayoutElement*>(pLeaf);
    return callbackHitFoundBroadPhaseMain(param, *pTargetElement);
}

u32 sZone::callbackHitFoundStaticShapeByGrid(uintptr UserParam, u32 TargetIndex, uintptr SystemParam) {
    SearchParam& param = *reinterpret_cast<SearchParam*>(UserParam);
    cGridCollision::TraverseSystemParam& GridSystemParam = *reinterpret_cast<cGridCollision::TraverseSystemParam*>(SystemParam);
    cZoneLayout* pTargetZoneLayout = param.getTargetZoneLayout();
    cZoneLayout::cInGameGroupManager* pTargetGroupManager = param.getGroupManager();
    nZone::cLayoutElement* pTargetElement;
    if (pTargetZoneLayout == nullptr) {
        return 0;
    }
    if (pTargetGroupManager != nullptr) {
        pTargetElement = pTargetGroupManager->getGroupLayoutElementFromIndex(TargetIndex);
    } else {
        pTargetElement = pTargetZoneLayout->getLayoutElement(TargetIndex);
    }
    if (pTargetElement == nullptr) {
        return 0;
    }
    cGridCollisionRegistInfo* pGridRegisterInfo;
    if (pTargetGroupManager != nullptr) {
        pGridRegisterInfo = pTargetGroupManager->getGridRegisterInfoFromResource(*pTargetElement);
    } else {
        pGridRegisterInfo = pTargetZoneLayout->getGridRegisterInfoFromResource(*pTargetElement);
    }
    if (pGridRegisterInfo != nullptr) {
        if (pGridRegisterInfo->isEqualRefCount(GridSystemParam)) {
            return 0;
        }
        pGridRegisterInfo->updateRefCount(GridSystemParam);
    }
    return callbackHitFoundBroadPhaseMain(param, *pTargetElement);
}

u32 sZone::callbackHitFoundBroadPhaseMain(sZone::SearchParam& param, nZone::cLayoutElement& TargetElement) {
    const u32 ThreadIndex = param.getThreadIndex();
    cZoneListener& TargetListener = *param.getTargetListener();
    MtTypedArray<nZone::cLayoutElement>& hitLayoutArray = *param.getHitArray();
    if (!TargetElement.isEnable()) {
        return 0;
    }
    const u32 PriorityCheckType = checkPriority(TargetListener, TargetElement, hitLayoutArray);
    if (PriorityCheckType == CHECK_PRIORITY_SKIP) {
        return 0;
    }
    if (!TargetElement.isDynamic()) {
        cZoneLayout* pTargetZoneLayout = param.getTargetZoneLayout();
        cZoneLayout::cInGameGroupManager* pTargetGroupManager = param.getGroupManager();
        cZoneLayout::cInGameGroupManager* pFilterGroupManager = TargetListener.getZoneLayoutInGameGroupManager();
        cGridCollisionRegistInfo* pGridRegisterInfo;
        if (pTargetGroupManager != nullptr) {
            pGridRegisterInfo = pTargetGroupManager->getGridRegisterInfoFromResource(TargetElement);
        } else {
            pGridRegisterInfo = pTargetZoneLayout->getGridRegisterInfoFromResource(TargetElement);
            if (pFilterGroupManager != nullptr) {
                return 0;
            }
        }
        if (pGridRegisterInfo != nullptr) {
            const MtAABB& ShapeAABB = pGridRegisterInfo->getRegistAABB();
            const MtAABB& TraverseAABB = param.getBroadPhaseAABB().mAABB;
            if (!MtCollision::intersect(ShapeAABB, TraverseAABB)) {
                return 0;
            }
        }
    }
    const nZone::ShapeInfoBase* pShape = TargetElement.getShapeInfo();
    if (pShape == nullptr) {
        return 0;
    }
    switch (param.getCollisionType()) {
    case COLLISION_TYPE_POINT:
        if (!pShape->isHit(param.getListenerPos())) {
            return 0;
        }
        break;
    case COLLISION_TYPE_LINESEGMENT:
        if (!pShape->isHitLineSegment(param.getListenerLS())) {
            return 0;
        }
        break;
    case COLLISION_TYPE_CONVEX:
        if (!pShape->isHitConvex(*param.getListenerConvex())) {
            return 0;
        }
        break;
    }
    if (PriorityCheckType == CHECK_PRIORITY_ARRAY_CLEAR) {
        clearJobThreadHitMovementArray(TargetElement, TargetListener, ThreadIndex);
    }
    hitLayoutArray.add(&TargetElement);
    return 1;
}

cZoneLayout* sZone::createZoneLayout(rZone* pSourceResource, const MtDTI* pGroupManagerDTI) {
    cZoneLayout* pNewZoneLayout = new (16u) cZoneLayout(pGroupManagerDTI);
    if (pNewZoneLayout == nullptr) {
        return nullptr;
    }
    if (pSourceResource != nullptr) {
        pNewZoneLayout->setValueFromResource(pSourceResource);
    }
    const s32 SpaceIndex = mZoneLayoutArray.MtArray::find(nullptr);
    if (SpaceIndex < 0) {
        pNewZoneLayout->mIndex = mZoneLayoutArray.length();
        mZoneLayoutArray.add(pNewZoneLayout);
    } else {
        pNewZoneLayout->mIndex = SpaceIndex;
        mZoneLayoutArray[SpaceIndex] = pNewZoneLayout;
    }
    mZoneLayoutNum++;
    return pNewZoneLayout;
}

bool sZone::moveListenerMainForRuntime(sZone::SearchParam& param, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, u32 CollisionType) {
    bool ret;
    const u32 BroadPhaseMode = TargetZoneLayout.getBroadPhaseMode();
    bool FlgCheckAll = false;
    if (BroadPhaseMode == 1) {
        cZoneLayout::cInGameGroupManager* pTargetGroupManager = TargetListener.getZoneLayoutInGameGroupManager();
        if (pTargetGroupManager != nullptr && pTargetGroupManager->getSystemOwner() == &TargetZoneLayout) {
            param.updateGroupManager(*pTargetGroupManager);
            return moveListenerMainForRuntimeGroup(param, *pTargetGroupManager, TargetListener, TargetZoneLayout, CollisionType);
        }
        ret = false;
        const u32 GroupManagerNum = TargetZoneLayout.getGroupManagerNum();
        for (u32 i = 0; i < GroupManagerNum; i++) {
            cZoneLayout::cInGameGroupManager* pNowGroupManager = TargetZoneLayout.getGroupManagerFromIndex(i);
            if (pNowGroupManager == nullptr) {
                continue;
            }
            param.updateGroupManager(*pNowGroupManager);
            ret |= moveListenerMainForRuntimeGroup(param, *pNowGroupManager, TargetListener, TargetZoneLayout, CollisionType);
        }
    } else if (BroadPhaseMode == 2) {
        // workaround
        moveListenerMainForRuntimeAll(param, TargetListener, TargetZoneLayout, CollisionType);
        ret = false;
        FlgCheckAll = true;
    } else {
        return moveListenerMainForNonBroadPhase(param, TargetListener, TargetZoneLayout, CollisionType);
    }
    if (FlgCheckAll || TargetListener.getPriorityRuleType() != cZoneListener::PRIORITY_RULE_GROUP_ENABLE) {
        ret |= runHitLayoutCallback(param, TargetListener, TargetZoneLayout);
    }
    return ret;
}

bool sZone::moveListenerMainForRuntimeGrid(sZone::SearchParam& param, cGridCollision& TargetGrid, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, cZoneLayout::cInGameGroupManager* pTargetGroupManager, u32 CollisionType) {
    const u32 ThreadIndex = param.getThreadIndex();
    MtGeomAABB& SearchAABB = param.getBroadPhaseAABB();
    bool FlgCheckGlobal = true;
    if (CollisionType == COLLISION_TYPE_POINT) {
        const u32* pTargetCellIndexArray;
        u32 TargetCellRegisterNum;
        const MtVector3 ListenerPos = param.getListenerPos();
        const MtAABB& GridAABB = TargetGrid.getBoundingAABBConst();
        if (MtCollision::intersect(ListenerPos, GridAABB) && TargetGrid.getCellDataStaticU32(ListenerPos, pTargetCellIndexArray, TargetCellRegisterNum)) {
            for (u32 i = 0; i < TargetCellRegisterNum; i++) {
                nZone::cLayoutElement* pTargetElement;
                if (pTargetGroupManager != nullptr) {
                    const u32 TargetLayoutIndex = pTargetGroupManager->getGroupLayoutIndex(pTargetCellIndexArray[i]);
                    pTargetElement = TargetZoneLayout.getLayoutElement(TargetLayoutIndex);
                } else {
                    pTargetElement = TargetZoneLayout.getLayoutElement(pTargetCellIndexArray[i]);
                }
                if (pTargetElement == nullptr) {
                    continue;
                }
                callbackHitFoundBroadPhaseMain(param, *pTargetElement);
            }
            FlgCheckGlobal = false;
        }
    } else {
        FlgCheckGlobal = TargetGrid.traverse(SearchAABB, this, static_cast<nCollision::TRAVERSE_CALLBACK>(&sZone::callbackHitFoundStaticShapeByGrid), reinterpret_cast<uintptr>(&param), ThreadIndex) == 0;
    }
    return FlgCheckGlobal;
}

bool sZone::moveListenerMainForGlobal(sZone::SearchParam& param, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, cZoneLayout::cInGameGroupManager* pTargetGroupManager, u32 CollisionType) {
    if (TargetListener.getTargetShapeType() != cZoneListener::FILTERING_DISABLE_SHAPE && TargetListener.getTargetShapeType() != nZone::ShapeInfoBase::SHAPE_TYPE_GLOBAL) {
        return false;
    }
    bool ReturnCode = false;
    const u32 GlobalElementNum = pTargetGroupManager != nullptr ? TargetZoneLayout.getGlobalLayoutElementNum(*pTargetGroupManager) : TargetZoneLayout.getGlobalLayoutElementNum();
    for (u32 i = 0; i < GlobalElementNum; i++) {
        nZone::cLayoutElement* pGlobalElement = pTargetGroupManager != nullptr ? TargetZoneLayout.getGlobalLayoutElement(*pTargetGroupManager, i) : TargetZoneLayout.getGlobalLayoutElement(i);
        if (pGlobalElement == nullptr || !pGlobalElement->isEnable()) {
            continue;
        }
        MtTypedArray<nZone::cLayoutElement>& hitLayoutArray = *param.getHitArray();
        const u32 ThreadIndex = param.getThreadIndex();
        const u32 PriorityCheckType = checkPriority(TargetListener, *pGlobalElement, hitLayoutArray);
        switch (PriorityCheckType) {
        case CHECK_PRIORITY_ARRAY_CLEAR:
            clearJobThreadHitMovementArray(*pGlobalElement, TargetListener, ThreadIndex);
            hitLayoutArray.add(pGlobalElement);
            break;
        case CHECK_PRIORITY_NONE:
            hitLayoutArray.add(pGlobalElement);
            break;
        }
        ReturnCode = true;
    }
    return ReturnCode;
}

bool sZone::moveListenerMainForRuntimeGroup(sZone::SearchParam& param, cZoneLayout::cInGameGroupManager& TargetGroupManager, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, u32 CollisionType) {
    bool ret = false;
    const u32 ThreadIndex = param.getThreadIndex();
    MtGeomAABB& SearchAABB = param.getBroadPhaseAABB();
    if (TargetListener.getPriorityRuleType() == cZoneListener::PRIORITY_RULE_GROUP_ENABLE) {
        clearJobThreadHitMovementArrayAll(ThreadIndex);
    }
    cDynamicBVHCollision* pDBVTCollision = TargetGroupManager.getDynamicBVH();
    if (pDBVTCollision != nullptr) {
        pDBVTCollision->traverse(SearchAABB, this, static_cast<cDynamicBVHCollision::TRAVERSE_CALLBACK>(&sZone::callbackHitFoundDynamicShapeByDBVT), &param, false, ThreadIndex);
    }
    cGridCollision* pZoneGrid = TargetGroupManager.getGrid();
    bool FlgCheckGlobal = true;
    if (pZoneGrid != nullptr && TargetGroupManager.isEnableStopShape()) {
        FlgCheckGlobal = moveListenerMainForRuntimeGrid(param, *pZoneGrid, TargetListener, TargetZoneLayout, &TargetGroupManager, CollisionType);
    }
    if (FlgCheckGlobal) {
        moveListenerMainForGlobal(param, TargetListener, TargetZoneLayout, &TargetGroupManager, CollisionType);
    }
    if (TargetListener.getPriorityRuleType() == cZoneListener::PRIORITY_RULE_GROUP_ENABLE) {
        ret = runHitLayoutCallback(param, TargetListener, TargetZoneLayout);
    }
    return ret;
}

bool sZone::moveListenerMainForRuntimeAll(sZone::SearchParam& param, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, u32 CollisionType) {
    bool ret = false;
    MtTypedArray<nZone::cLayoutElement>& hitLayoutArray = *param.getHitArray();
    const u32 ThreadIndex = param.getThreadIndex();
    MtGeomAABB& SearchAABB = param.getBroadPhaseAABB();
    param.clearGroupManager();
    cDynamicBVHCollision* pDBVTCollision = TargetZoneLayout.getDynamicBVH();
    if (pDBVTCollision != nullptr) {
        pDBVTCollision->traverse(SearchAABB, this, static_cast<cDynamicBVHCollision::TRAVERSE_CALLBACK>(&sZone::callbackHitFoundDynamicShapeByDBVT), &param, false, ThreadIndex);
    }
    cGridCollision* pZoneGrid = TargetZoneLayout.getGrid();
    bool FlgCheckGlobal = true;
    if (pZoneGrid != nullptr && TargetZoneLayout.isEnableStopShapeAll()) {
        FlgCheckGlobal = moveListenerMainForRuntimeGrid(param, *pZoneGrid, TargetListener, TargetZoneLayout, nullptr, CollisionType);
    }
    if (FlgCheckGlobal) {
        moveListenerMainForGlobal(param, TargetListener, TargetZoneLayout, nullptr, CollisionType);
    }
    if (TargetListener.getPriorityRuleType() == cZoneListener::PRIORITY_RULE_GROUP_ENABLE) {
        hitLayoutArray.sort(::nZone::compareLayoutElementLayoutGroupID, 0);
        hitLayoutArray.sort(::nZone::compareLayoutElementPriorityEqualLayoutGroup, 0);
        s32 NowPriority = 0;
        s32 NowGroupID = 0x80000000;
        for (u32 j = 0; j < hitLayoutArray.size(); j++) {
            nZone::cLayoutElement* pElement = hitLayoutArray.at(j);
            if (pElement == nullptr) {
                continue;
            }
            const s32 Priority = pElement->getPriority();
            const s32 GroupID = pElement->getGroupID();
            if (GroupID == NowGroupID) {
                if (Priority < NowPriority) {
                    hitLayoutArray.erase(j);
                    j--;
                }
            } else {
                NowGroupID = GroupID;
                NowPriority = Priority;
            }
        }
    }
    return ret;
}

__attribute__((weak)) bool sZone::moveListenerMainForNonBroadPhase(sZone::SearchParam& param, cZoneListener& TargetListener, cZoneLayout& TargetZoneLayout, u32 CollisionType) {
    DDON_STUB("sZone::moveListenerMainForNonBroadPhase")
    return {};
}

inline sZone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sZone::MyDTI sZone::DTI("sZone", &::cSystem::DTI, 752ul, 0u, 0u);

sZone* sZone::mpInstance;

MtObject* sZone::MyDTI::newInstance() const {
    return new (16u) sZone;
}

sZone::SearchParam::SearchParam(cZoneListener& Listener, MtTypedArray<nZone::cLayoutElement>& HitLayoutArray, u32 _ThreadIndex, u32 UseCollisionType) {
    DDON_STUB("sZone::SearchParam::SearchParam")
    /* stub */
}

inline void sZone::clearJobThreadHitMovementArray(nZone::cLayoutElement& ArrayRegisterZoneLayoutElement, cZoneListener& UseZoneListener, u32 ThreadIndex) {
    switch (UseZoneListener.getPriorityRuleType()) {
    case cZoneListener::PRIORITY_RULE_GROUP_ENABLE: {
        MtTypedArray<nZone::cLayoutElement>& hitLayoutArray = getJobThreadHitMovementArray(ThreadIndex);
        const s32 TargetGroupID = ArrayRegisterZoneLayoutElement.getGroupID();
        u32 HitNum = hitLayoutArray.length();
        for (u32 i = 0; i < HitNum; i++) {
            nZone::cLayoutElement* pHitElement = hitLayoutArray.at(i);
            if (pHitElement != nullptr && pHitElement->getGroupID() == TargetGroupID) {
                hitLayoutArray.erase(static_cast<s32>(i));
                i--;
                HitNum--;
            }
        }
        break;
    }
    case cZoneListener::PRIORITY_RULE_ALL_ENABLE:
    case cZoneListener::PRIORITY_RULE_DISABLE:
        clearJobThreadHitMovementArrayAll(ThreadIndex);
        break;
    }
}

inline void sZone::clearJobThreadHitMovementArrayAll(u32 ThreadIndex) {
    mHitMovementArray[ThreadIndex].clear(false);
}

inline MtTypedArray<nZone::cLayoutElement>& sZone::getJobThreadHitMovementArray(u32 ThreadIndex) {
    // unproven
    return mHitMovementArray[ThreadIndex];
}

template MtTypedArray<cZoneLayout>::~MtTypedArray();

