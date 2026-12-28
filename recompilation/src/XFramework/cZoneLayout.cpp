// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <ymath.h>
#include "cZoneLayout.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDynamicBVHCollision.h"
#include "cResource.h"
#include "nZone.h"
#include "rZone.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

alignas(8) unsigned char cZoneLayout_INVALID_PATH_bytes[8] __asm__("_ZN11cZoneLayout12INVALID_PATHE") = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

MtObject* cZoneLayout::cDynamicBVHMaster::MyDTI::newInstance() const {
    return new (16) cZoneLayout::cDynamicBVHMaster;
}

cZoneLayout::cDynamicBVHMaster::~cDynamicBVHMaster() {
}

void cZoneLayout::cDynamicBVHMaster::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDynamicBVH", static_cast<MtObject*>(&mDynamicBVH), 2u, 0u);
}

void cZoneLayout::cDynamicBVHMaster::update() {
    if (mDynamicBVHRequestNum == 0) {
        return;
    }
    for (u32 i = 0; i < 6; i++) {
        const u32 RequestNum = mDBVTUpdateArray[i].length();
        for (u32 j = 0; j < RequestNum; j++) {
            nZone::cLayoutElement* pNowLayoutElement = mDBVTUpdateArray[i].at(j);
            if (pNowLayoutElement->mIsDynamic) {
                nZone::ShapeInfoBase* pShape = pNowLayoutElement->mpShapeInfo;
                if (pShape != nullptr) {
                    const MtAABB aabb = pShape->getAABB();
                    cDynamicBVHCollision::Node* pRegisterNode = pNowLayoutElement->mpDynamicBVHNode;
                    if (pRegisterNode != nullptr) {
                        mDynamicBVH.updateLeaf(aabb, pRegisterNode, cDynamicBVHCollision::UPDATE_LV2);
                    } else {
                        pNowLayoutElement->mpDynamicBVHNode = mDynamicBVH.insertLeaf(aabb, pNowLayoutElement);
                    }
                }
            } else {
                cDynamicBVHCollision::Node* pUnregisterNode = pNowLayoutElement->mpDynamicBVHNode;
                if (pUnregisterNode != nullptr) {
                    mDynamicBVH.removeLeaf(pUnregisterNode);
                    pNowLayoutElement->mpDynamicBVHNode = nullptr;
                }
                pNowLayoutElement->repairShapeByResource();
            }
        }
        mDBVTUpdateArray[i].clear(false);
    }
    mDynamicBVHRequestNum = 0;
}

void cZoneLayout::cDynamicBVHMaster::requestUpdateDBVT(nZone::cLayoutElement& RequestData, u32 ThreadIndex) {
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getJobThreadIndex();
    }
    mDBVTUpdateArray[ThreadIndex].add(&RequestData);
    sceAtomicIncrement32(&mDynamicBVHRequestNum);
}

MtObject* cZoneLayout::cInGameGroupManager::MyDTI::newInstance() const {
    return new (16u) cZoneLayout::cInGameGroupManager;
}

cZoneLayout::cInGameGroupManager::cInGameGroupManager() {
    mIndex = 0x7FFFFFFF;
    mpResourceGroupManager = nullptr;
    mpSystemOwner = nullptr;
    mpUserOwner = nullptr;
    mFlgEnable = true;
    mpDynamicBvhMaster = nullptr;
}

cZoneLayout::cInGameGroupManager::~cInGameGroupManager() {
    if (mpDynamicBvhMaster == nullptr) {
        return;
    }
    delete mpDynamicBvhMaster;
}

void cZoneLayout::cInGameGroupManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgEnable", &mFlgEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpUserOwner", &mpUserOwner, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSystemOwner", reinterpret_cast<MtObject* *>(&mpSystemOwner), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResourceGroupManager", reinterpret_cast<MtObject* *>(&mpResourceGroupManager), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDynamicBvhMaster", reinterpret_cast<MtObject* *>(&mpDynamicBvhMaster), 2u, 0u);
}

void cZoneLayout::cInGameGroupManager::move() {
    if (mpDynamicBvhMaster == nullptr) {
        return;
    }
    mpDynamicBvhMaster->update();
}

nZone::cLayoutElement* cZoneLayout::cInGameGroupManager::getGroupLayoutElementFromIndex(u32 index) const {
    if (mpSystemOwner != nullptr) {
        const u32 LayoutIndex = mpResourceGroupManager->getGroupLayoutIndex(index);
        if (LayoutIndex < mpSystemOwner->mLayoutElementNum) {
            return &mpSystemOwner->mpLayoutElementArray[LayoutIndex];
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

nZone::cLayoutElement* cZoneLayout::getLayoutElement(u32 index) {
    if (index < mLayoutElementNum) {
        return &mpLayoutElementArray[index];
    } else {
        return nullptr;
    }
}

void cZoneLayout::cInGameGroupManager::setLayoutEnableAll(bool enable) {
    if (mpSystemOwner == nullptr) {
        return;
    }
    mpSystemOwner->setLayoutEnableByGroupManager(*this, enable);
}

bool cZoneLayout::cInGameGroupManager::isEnableStopShape() const {
    if (mpDynamicBvhMaster != nullptr) {
        if (mpResourceGroupManager != nullptr) {
            u32 t0 = mpDynamicBvhMaster->mDynamicBVH.getInsertLeafNum();
            u32 t1 = mpResourceGroupManager->getGroupLayoutIndexNum();
            return t0 >= t1;
        }
    }
    return true;
}

void cZoneLayout::cInGameGroupManager::requestUpdateDBVT(nZone::cLayoutElement& RequestData) {
    if (mpDynamicBvhMaster == nullptr) {
        mpDynamicBvhMaster = new (16u) cDynamicBVHMaster;
        if (mpDynamicBvhMaster == nullptr) {
            return;
        }
    }
    mpDynamicBvhMaster->requestUpdateDBVT(RequestData, 0xFFFFFFFF);
}

MtObject* cZoneLayout::MyDTI::newInstance() const {
    return new (16u) cZoneLayout(nullptr);
}

void* cZoneLayout::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cZoneLayout::DTI)->memAlloc(sz, align, cZoneLayout::DTI.mID);
}

cZoneLayout::cZoneLayout(const MtDTI* pGroupManagerDTI) {
    mIndex = 0x7fffffff;
    mpNativeResource = nullptr;
    mpLayoutElementArray = nullptr;
    mLayoutElementNum = 0;
    mpContentsPool = nullptr;
    mWorldOffset = MtVector3::Zero;
    mQuaternion = MtQuaternion::Identity;
    mWorldMatrix = MtMatrix::Identity;
    mWorldInverseMatrix = MtMatrix::Identity;
    mpGroupManagerDTI = pGroupManagerDTI;
    mpGroupManagerDTI = pGroupManagerDTI != nullptr && *pGroupManagerDTI == cInGameGroupManager::DTI ? pGroupManagerDTI : &cInGameGroupManager::DTI;
    mGroupManagerArray.setAutoDelete(true);
    mpDynamicBvhMaster = nullptr;
    mFlgActive = true;
    mFlgEnableApplyOffset = false;
    mFlgEnableQuaternion = false;
}

cZoneLayout::~cZoneLayout() {
    if (mpNativeResource == nullptr || (mpNativeResource->mCategoryAttribute & 0x10000) == 0) {
        if (mpContentsPool != nullptr) {
            delete mpContentsPool;
        }
    }
    if (mpNativeResource != nullptr) {
        mpNativeResource->release();
        mpNativeResource = nullptr;
    }
    if (mpLayoutElementArray != nullptr) {
        delete[] mpLayoutElementArray;
    }
    mGroupManagerArray.deleteAll(true);
    if (mpDynamicBvhMaster != nullptr) {
        delete mpDynamicBvhMaster;
    }
}

void cZoneLayout::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHandle", &mIndex, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpNativeResource", "resource", static_cast<void*>(&mpNativeResource), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpContentsPool", reinterpret_cast<MtObject* *>(&mpContentsPool), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASS, "mLayoutElementArray", reinterpret_cast<MT_MFUNC>(&::cZoneLayout::getLayoutElement), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::cZoneLayout::getLayoutElementNum), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mGroupManagerArray", static_cast<MtObject*>(&mGroupManagerArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mWorldOffset", reinterpret_cast<MT_MFUNC>(&::cZoneLayout::getWorldOffsetForPropDynamic), reinterpret_cast<MT_MFUNC>(&::cZoneLayout::setWorldOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mAngle", reinterpret_cast<MT_MFUNC>(&::cZoneLayout::getAngleForUI), reinterpret_cast<MT_MFUNC>(&::cZoneLayout::setAngleForUI), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_QUATERNION, "mQuaternion", reinterpret_cast<MT_MFUNC>(&::cZoneLayout::getQuaternionForPropDynamic), reinterpret_cast<MT_MFUNC>(&::cZoneLayout::setQuaternion), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mWorldMatrix", &mWorldMatrix, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWorldInverseMatrix", &mWorldInverseMatrix, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgEnableApplyOffset", &mFlgEnableApplyOffset, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgEnableQuaternion", &mFlgEnableQuaternion, 1u, 0u);
}

u32 cZoneLayout::getLayoutElementNum() const {
    return mLayoutElementNum;
}

MtVector3 cZoneLayout::getWorldOffsetForPropDynamic() const {
    return mWorldOffset;
}

void cZoneLayout::setWorldOffset(const MtVector3& NewWorldOffset) {
    mFlgEnableApplyOffset = true;
    mWorldOffset = NewWorldOffset;
    mWorldMatrix.m[3] = MtVector4(mWorldOffset, 1.0f);
    mWorldInverseMatrix = mWorldMatrix.inverseFast();
}

MtVector3 cZoneLayout::getAngleForUI() const {
    MtMatrix RotateMatrix;
    RotateMatrix.setRotateQuaternion(mQuaternion);
    const MtVector3 RotateRadian = RotateMatrix.eulerAngleXYZ();
    return MtVector3(RotateRadian.x * 57.295776f, RotateRadian.y * 57.295776f, RotateRadian.z * 57.295776f);
}

void cZoneLayout::setAngleForUI(const MtVector3& NewDegreeAngle) {
    MtMatrix RotateMatrix;
    const MtVector3 RotateRadian = NewDegreeAngle * 0.0174532942f;
    RotateMatrix.setRotateXYZ(RotateRadian);
    MtQuaternion NewQuaternion;
    NewQuaternion.setRotationMatrix(RotateMatrix);
    NewQuaternion.w = fabsf(NewQuaternion.w);
    setQuaternion(NewQuaternion);
}

MtQuaternion cZoneLayout::getQuaternionForPropDynamic() const {
    return mQuaternion;
}

void cZoneLayout::setQuaternion(const MtQuaternion& NewZoneQuaternion) {
    mFlgEnableQuaternion = true;
    mQuaternion = NewZoneQuaternion;
    mWorldMatrix.setRotTransQuaternion(mQuaternion, mWorldOffset);
    mWorldInverseMatrix = mWorldMatrix.inverseFast();
}

void cZoneLayout::move() {
    if (mpNativeResource == nullptr) {
        return;
    }
    switch (mpNativeResource->mBroadPhaseMode) {
    case 1: {
        const u32 GroupNum = mGroupManagerArray.length();
        for (u32 i = 0; i < GroupNum; i++) {
            mGroupManagerArray.at(i)->move();
        }
        break;
    }
    case 2:
        if (mpDynamicBvhMaster != nullptr) {
            mpDynamicBvhMaster->update();
        }
        break;
    }
}

u32 cZoneLayout::getGroupManagerNum() const {
    return mGroupManagerArray.mLength;
}

void cZoneLayout::setValueFromResource(rZone* pSourceResource) {
    if (pSourceResource == nullptr) {
        return;
    }
    if (pSourceResource != mpNativeResource) {
        if (mpNativeResource != nullptr) {
            mpNativeResource->release();
            mpNativeResource = nullptr;
        }
        mpNativeResource = pSourceResource;
        pSourceResource->addRef();
    }
    repairValueFromResource();
}

void cZoneLayout::repairValueFromResource() {
    if (mpNativeResource == nullptr) {
        return;
    }
    const u32 NativeCategoryAttr = mpNativeResource->mCategoryAttribute;
    if (NativeCategoryAttr & 0x10000) {
        mpContentsPool = &mpNativeResource->mContentsPool;
    } else {
        if (mpContentsPool == nullptr) {
            mpContentsPool = new (16u) nZone::cContentsPool;
        }
        *mpContentsPool = mpNativeResource->mContentsPool;
    }
    const u32 NativeLayoutNum = mpNativeResource->getLayoutElementNum();
    if (mLayoutElementNum != NativeLayoutNum) {
        if (mpLayoutElementArray != nullptr) {
            delete[] mpLayoutElementArray;
            mpLayoutElementArray = nullptr;
        }
        if (NativeLayoutNum != 0) {
            mpLayoutElementArray = new (16u) nZone::cLayoutElement[NativeLayoutNum];
        }
        mLayoutElementNum = NativeLayoutNum;
    }
    for (u32 i = 0; i < NativeLayoutNum; i++) {
        nZone::cLayoutElement* pNowNativeLayout = mpNativeResource->getLayoutElement(i);
        if (pNowNativeLayout != nullptr) {
            const bool FlgShallowCopyShape = (NativeCategoryAttr & 0x8000) != 0;
            mpLayoutElementArray[i].mpOwner = this;
            mpLayoutElementArray[i].copyFromSystem(this, *pNowNativeLayout, *mpContentsPool, i, FlgShallowCopyShape);
        }
    }
    mGroupManagerArray.deleteAll(false);
    const u32 GroupManagerNum = mpNativeResource->mGroupManagerArrayNum;
    for (u32 i = 0; i < GroupManagerNum; i++) {
        cInGameGroupManager* pNewGroupManager = static_cast<cInGameGroupManager*>(mpGroupManagerDTI->newInstance());
        rZone::cGroupManager* pNativeGroupManager = i < mpNativeResource->mGroupManagerArrayNum ? &mpNativeResource->mpGroupManagerArray[i] : nullptr;
        pNewGroupManager->mIndex = i;
        pNewGroupManager->mpSystemOwner = this;
        pNewGroupManager->mpResourceGroupManager = pNativeGroupManager;
        pNewGroupManager->evRegisterResource();
        mGroupManagerArray.add(pNewGroupManager);
    }
}

nZone::cLayoutElement* cZoneLayout::getLayoutElementFromUniqueID(u32 UniqueID) {
    if (mpNativeResource != nullptr) {
        const u32 TargetIndex = mpNativeResource->getLayoutIndexFromUniqueID(UniqueID);
        if (TargetIndex < mLayoutElementNum) {
            return &mpLayoutElementArray[TargetIndex];
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

nZone::cLayoutElement* cZoneLayout::getGlobalLayoutElement(u32 GlobalShapeIndex) {
    if (mpNativeResource != nullptr) {
        if (GlobalShapeIndex < mpNativeResource->mGlobalLayoutIndexArrayNum) {
            const u32 GlobalLayoutIndex = mpNativeResource->getGlobalLayoutIndex(GlobalShapeIndex);
            if (GlobalLayoutIndex != 0xFFFFFFFFu) {
                if (GlobalLayoutIndex < mLayoutElementNum) {
                    return &mpLayoutElementArray[GlobalLayoutIndex];
                }
            }
            return nullptr;
        }
    }
    return nullptr;
}

u32 cZoneLayout::getGlobalLayoutElementNum() {
    if (mpNativeResource != nullptr) {
        return mpNativeResource->mGlobalLayoutIndexArrayNum;
    } else {
        return 0;
    }
}

nZone::cLayoutElement* cZoneLayout::getGlobalLayoutElement(cZoneLayout::cInGameGroupManager& TargetGroupManager, u32 GlobalShapeIndex) {
    const u32 GlobalShapeNum = TargetGroupManager.mpResourceGroupManager->getGroupGlobalLayoutIndexNum();
    if (GlobalShapeIndex < GlobalShapeNum) {
        const u32 GlobalLayoutIndex = TargetGroupManager.mpResourceGroupManager->getGroupGlobalLayoutIndex(GlobalShapeIndex);
        if (GlobalLayoutIndex != 0xFFFFFFFFu) {
            if (GlobalLayoutIndex < mLayoutElementNum) {
                return &mpLayoutElementArray[GlobalLayoutIndex];
            }
        }
        return nullptr;
    } else {
        return nullptr;
    }
}

u32 cZoneLayout::getGlobalLayoutElementNum(cZoneLayout::cInGameGroupManager& TargetGroupManager) {
    return TargetGroupManager.mpResourceGroupManager->getGroupGlobalLayoutIndexNum();
}

cZoneLayout::cInGameGroupManager* cZoneLayout::getGroupManagerFromLayout(nZone::cLayoutElement& src) {
    const s32 GroupID = src.getGroupID();
    return getGroupManagerFromGroupID(GroupID);
}

cZoneLayout::cInGameGroupManager* cZoneLayout::getGroupManagerFromGroupID(s32 GroupID) {
    const u32 GroupManagerNum = getGroupManagerNum();
    for (u32 i = 0; i < GroupManagerNum; i++) {
        cInGameGroupManager* pNowManager = getGroupManagerFromIndex(i);
        if (pNowManager->getGroupID() == GroupID) {
            return pNowManager;
        }
    }
    return nullptr;
}

const cZoneLayout::cInGameGroupManager* cZoneLayout::getGroupManagerFromLayoutConst(const nZone::cLayoutElement& src) const {
    const s32 GroupID = src.getGroupID();
    return getGroupManagerFromGroupIDConst(GroupID);
}

cZoneLayout::cInGameGroupManager* cZoneLayout::getGroupManagerFromIndex(s32 GroupIndex) {
    if (GroupIndex < static_cast<int>(mGroupManagerArray.mLength)) {
        return static_cast<cInGameGroupManager*>(mGroupManagerArray.mpArray[static_cast<unsigned int>(GroupIndex)]);
    } else {
        return nullptr;
    }
}

bool cZoneLayout::isEnableStopShapeAll() const {
    if (mpNativeResource == nullptr) {
        return true;
    }
    switch (mpNativeResource->getBroadPhaseMode()) {
    case 1: {
        const u32 GroupNum = getGroupManagerNum();
        for (u32 i = 0; i < GroupNum; i++) {
            const cInGameGroupManager* pGroup = getGroupManagerFromIndexConst(i);
            if (pGroup == nullptr) {
                continue;
            }
            if (!pGroup->isEnableStopShape()) {
                return false;
            }
        }
        break;
    }
    case 2:
        if (mpDynamicBvhMaster == nullptr) {
            break;
        }
        return mpDynamicBvhMaster->mDynamicBVH.getInsertLeafNum() >= mpNativeResource->getLayoutElementNum();
    }
    return true;
}

void cZoneLayout::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mFlgEnableApplyOffset = true;
    MtVector3 NextApplyOffset;
    if (absolute_offset == MtVector3::Zero) {
        NextApplyOffset = mWorldOffset + offset;
    } else {
        NextApplyOffset = absolute_offset;
    }
    mWorldOffset = NextApplyOffset;
    mWorldMatrix.m[3] = MtVector4(mWorldOffset, 1.0f);
    mWorldInverseMatrix = mWorldMatrix.inverseFast();
}

void cZoneLayout::requestUpdateDBVT(nZone::cLayoutElement& RequestData) {
    if (mpNativeResource == nullptr) {
        return;
    }
    switch (mpNativeResource->mBroadPhaseMode) {
    case 1: {
        const u32 GroupIndex = RequestData.getLayoutGroupIndex();
        cInGameGroupManager* pLayoutInGameGroupManager = getGroupManagerFromIndex(GroupIndex);
        if (pLayoutInGameGroupManager != nullptr) {
            pLayoutInGameGroupManager->requestUpdateDBVT(RequestData);
        }
        break;
    }
    case 2:
        if (mpDynamicBvhMaster == nullptr) {
            mpDynamicBvhMaster = new (16u) cDynamicBVHMaster;
            if (mpDynamicBvhMaster == nullptr) {
                return;
            }
        }
        mpDynamicBvhMaster->requestUpdateDBVT(RequestData, 0xFFFFFFFF);
        break;
    }
}

const MtDTI& cZoneLayout::cDynamicBVHMaster::getDTI() const {
    return cZoneLayout::cDynamicBVHMaster::DTI;
}

const MtDTI& cZoneLayout::cInGameGroupManager::getDTI() const {
    return cZoneLayout::cInGameGroupManager::DTI;
}

const MtDTI& cZoneLayout::getDTI() const {
    return cZoneLayout::DTI;
}

inline cZoneLayout::cDynamicBVHMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneLayout::cDynamicBVHMaster::MyDTI cZoneLayout::cDynamicBVHMaster::DTI("cZoneLayout::cDynamicBVHMaster", &::MtObject::DTI, 320ul, 0u, 0u);

inline cZoneLayout::cInGameGroupManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneLayout::cInGameGroupManager::MyDTI cZoneLayout::cInGameGroupManager::DTI("cZoneLayout::cInGameGroupManager", &::MtObject::DTI, 56ul, 0u, 0u);

inline cZoneLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneLayout::MyDTI cZoneLayout::DTI("cZoneLayout", &::MtObject::DTI, 272ul, 0u, 0u);

inline const cZoneLayout::cInGameGroupManager* cZoneLayout::getGroupManagerFromGroupIDConst(s32 GroupID) const {
    const u32 GroupManagerNum = getGroupManagerNum();
    for (u32 i = 0; i < GroupManagerNum; i++) {
        const cInGameGroupManager* pNowManager = getGroupManagerFromIndexConst(i);
        if (pNowManager->getGroupID() == GroupID) {
            return pNowManager;
        }
    }
    return nullptr;
}

inline const cZoneLayout::cInGameGroupManager* cZoneLayout::getGroupManagerFromIndexConst(s32 GroupIndex) const {
    if (GroupIndex < static_cast<s32>(mGroupManagerArray.length())) {
        return static_cast<const cInGameGroupManager*>(mGroupManagerArray[GroupIndex]);
    }
    return nullptr;
}

inline void cZoneLayout::setLayoutEnableByGroupIndex(u32 GroupIndex, bool FlgEnable) {
    // unproven
    cInGameGroupManager* pTargetGroupManager = getGroupManagerFromIndex(GroupIndex);
    if (pTargetGroupManager == nullptr) {
        return;
    }
    const u32 GroupLayoutNum = pTargetGroupManager->getGroupLayoutIndexNum();
    for (u32 i = 0; i < GroupLayoutNum; i++) {
        const u32 GroupLayoutIndex = pTargetGroupManager->getGroupLayoutIndex(i);
        nZone::cLayoutElement* pLayout = getLayoutElement(GroupLayoutIndex);
        if (pLayout != nullptr) {
            pLayout->setEnable(FlgEnable);
        }
    }
}

inline void cZoneLayout::setLayoutEnableByGroupManager(cZoneLayout::cInGameGroupManager& group, bool FlgEnable) {
    const u32 index = group.getIndex();
    if (index == 0x7FFFFFFF) {
        return;
    }
    setLayoutEnableByGroupIndex(index, FlgEnable);
}

inline cZoneLayout::cDynamicBVHMaster::cDynamicBVHMaster() {
    mDynamicBVHRequestNum = 0;
}

inline void* cZoneLayout::cDynamicBVHMaster::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cZoneLayout::cDynamicBVHMaster::DTI)->memAlloc(sz, align, ::cZoneLayout::cDynamicBVHMaster::DTI.::MtDTI::getID());
}

template MtTypedArray<nZone::cLayoutElement>::~MtTypedArray();

template MtTypedArray<cZoneLayout::cInGameGroupManager>::~MtTypedArray();

