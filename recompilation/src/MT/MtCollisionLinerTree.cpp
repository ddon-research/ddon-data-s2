// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtCollisionLinerTree.h"
#include "MtDTI.h"
#include "MtMath.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtPrimitive3D.h"
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* MtCollisionUtil::MtLinerTree::cRegistReserveInfo::MyDTI::newInstance() const {
    return new (16u) ::MtCollisionUtil::MtLinerTree::cRegistReserveInfo;
}

MtCollisionUtil::MtLinerTree::cRegistReserveInfo::~cRegistReserveInfo() {
}

MtObject* MtCollisionUtil::MtLinerTree::MyDTI::newInstance() const {
    return new (16u) ::MtCollisionUtil::MtLinerTree;
}

MtCollisionUtil::MtLinerTree::MtLinerTree() {
    mTreeMode = eMODE_QUADTREE;
    mRegistElemNum = 0;
    mTreeLevel = 0;
    mpLevelRootIndex = nullptr;
    mpAxisSplitAreaNum = nullptr;
    mpAxisSplitNum = nullptr;
    mpTreeArray = nullptr;
    mpAreaSizeR = nullptr;
    mpAreaSize = nullptr;
    mAreaAABBMinPos.x = ::MtVector3::Zero.x;
    mAreaAABBMinPos.y = ::MtVector3::Zero.y;
    mAreaAABBMinPos.z = ::MtVector3::Zero.z;
    mAreaAABBMinPos.pad_ = 0.0f;
    mAreaAABBMaxPos.x = ::MtVector3::Zero.x;
    mAreaAABBMaxPos.y = ::MtVector3::Zero.y;
    mAreaAABBMaxPos.z = ::MtVector3::Zero.z;
    mAreaAABBMaxPos.pad_ = 0.0f;
    mpFlgAnalizeTreeArray = nullptr;
    mElemNumTotal = 0;
    mFlgAnalizeMode = false;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 184) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 176) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 168) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 160) = 0;
    mpCallbackStatusChange = static_cast<MtCollisionUtil::MT_FUNC_PTR_32>(0);
    mpCallbackOwner = nullptr;
}

MtCollisionUtil::MtLinerTree::~MtLinerTree() {
    clear();
}

void MtCollisionUtil::MtLinerTree::clear() {
    if (mpAxisSplitNum != nullptr) {
        memFree(mpAxisSplitNum);
        mpAxisSplitNum = nullptr;
    }
    if (mpAreaSize != nullptr) {
        memFree(mpAreaSize);
        mpAreaSize = nullptr;
    }
    if (mpAreaSizeR != nullptr) {
        memFree(mpAreaSizeR);
        mpAreaSizeR = nullptr;
    }
    if (mpAxisSplitAreaNum != nullptr) {
        memFree(mpAxisSplitAreaNum);
        mpAxisSplitAreaNum = nullptr;
    }
    if (mpLevelRootIndex != nullptr) {
        memFree(mpLevelRootIndex);
        mpLevelRootIndex = nullptr;
    }
    if (mpFlgAnalizeTreeArray != nullptr) {
        memFree(mpFlgAnalizeTreeArray);
        mpFlgAnalizeTreeArray = nullptr;
    }
    if (mpTreeArray != nullptr) {
        delete[] mpTreeArray;
        mpTreeArray = nullptr;
    }
    mRegistElemNum = 0;
    mTreeLevel = 0;
    mAreaAABBMinPos = MtVector3::Zero;
    mAreaAABBMaxPos = MtVector3::Zero;
}

MtUI* MtCollisionUtil::MtLinerTree::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void MtCollisionUtil::MtLinerTree::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) bool MtCollisionUtil::MtLinerTree::setTreeStatus(const MtAABB& _areaAABB, u32 _Level, MtCollisionUtil::MtLinerTree::ETreeMode _TreeMode, bool FlgAnalizeMode) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::setTreeStatus")
    return {};
}

void MtCollisionUtil::MtLinerTree::resetDataAll() {
    const u32 num = getElementArrayNumTotal();
    for (u32 i = 0; i < num; i++) {
        mpTreeArray[i].resetData();
    }
}

void MtCollisionUtil::MtLinerTree::reRegistDataForChangeStatus(MtCollisionUtil::MtLinerTree::cGridInfo* OldTreeArray, u32 OldElemNumTotal) {
    if (mpCallbackOwner == nullptr) {
        return;
    }
    if (mpCallbackStatusChange == nullptr) {
        return;
    }
    for (u32 i = 0; i < OldElemNumTotal; i++) {
        const u32 GridElementNum = OldTreeArray[i].getElemNum();
        for (u32 j = 0; j < GridElementNum; j++) {
            void* pNowRegistElement = OldTreeArray[i].getElem(j);
            if (pNowRegistElement == nullptr) {
                continue;
            }
            (mpCallbackOwner->*mpCallbackStatusChange)(pNowRegistElement, 0);
        }
    }
}

u32 MtCollisionUtil::MtLinerTree::traverse(const MtAABB& aabb, MtCollisionUtil::MtLinerTree::CollisionCheckFunc& ColInfo, uintptr param) {
    if (mpTreeArray == nullptr) {
        return 0;
    }
    
    u32 RootMid;
    u32 RootIndex;
    u32 CommonLevel;
    u32 ChildID;
    cGridInfo& ElemArray = getAreaArray(aabb, RootMid, RootIndex, CommonLevel, ChildID);
    u32 ret = 0;
    u32 retTmp = 0;
    u32 i = 0;
    MtAABB aabbL;
    aabbL.minpos.x = aabb.minpos.x;
    aabbL.minpos.y = aabb.minpos.y;
    aabbL.minpos.z = aabb.minpos.z;
    aabbL.maxpos.x = aabb.maxpos.x;
    aabbL.maxpos.y = aabb.maxpos.y;
    aabbL.maxpos.z = aabb.maxpos.z;
    aabbL.minpos.pad_ = 0.0f;
    aabbL.maxpos.pad_ = 0.0f;
    
    for (i = 0; i < ElemArray.getElemNum(); i++) {
        void* pElem = ElemArray.getElem(i);
        retTmp = (ColInfo.pOwnerObj->*ColInfo.pFunc)(aabb, pElem, param);
        if (retTmp != 0) {
            ColInfo.pHitAddr = pElem;
        }
        ret |= retTmp;
    }
    
    u32 mid = RootMid;
    ret |= traverseChild(aabbL, mid, ColInfo, param);
    
    u32 retP = 0;
    do {
        mid = convertMortonChild2Parent(mid);
        cGridInfo& ElemArrayParent = mpTreeArray[mid];
        const u32 ElemNum = ElemArrayParent.getElemNum();
        for (u32 j = 0; j < ElemNum; j++) {
            void* pElem = ElemArrayParent.getElem(j);
            const u32 retTmpP = (ColInfo.pOwnerObj->*ColInfo.pFunc)(aabbL, pElem, param);
            if (retTmpP != 0) {
                ColInfo.pHitAddr = pElem;
            }
            retP |= retTmpP;
        }
    } while (mid != 0);
    
    return ret | retP;
}

__attribute__((weak)) MtCollisionUtil::MtLinerTree::cGridInfo& MtCollisionUtil::MtLinerTree::getAreaArray(const MtAABB& areaAABB, u32& RegistIDOut, u32& RootIndex, u32& CommonLevel, u32& ChildID) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::getAreaArray")
    __builtin_unreachable();
}

__attribute__((weak)) u32 MtCollisionUtil::MtLinerTree::traverseChild(const MtAABB& aabb, u32 mid, MtCollisionUtil::MtLinerTree::CollisionCheckFunc& ColInfo, uintptr param) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::traverseChild")
    return {};
}

MtCollisionUtil::MtLinerTree::cRegistReserveInfo MtCollisionUtil::MtLinerTree::createRegistReserveInfo(const MtAABB& areaAABB) {
    cRegistReserveInfo ReserveInfo;
    cGridInfo& ElemArray = getAreaArray(areaAABB, ReserveInfo.mTreeRootMortonID, ReserveInfo.mTreeRootIndex, ReserveInfo.mTreeCommonLevel, ReserveInfo.mTreeChildID);
    ReserveInfo.mpTreeTargetElemArray = &ElemArray;
    return ReserveInfo;
}

void MtCollisionUtil::MtLinerTree::unregistObject(MtCollisionUtil::MtLinerTree::cRegistInfo& cRegistInfo) {
    if (!cRegistInfo.FlgRegist) {
        return;
    }
    MtCollisionUtil::MtLinerTree::cGridInfo* pElemArray = &mpTreeArray[cRegistInfo.RegistID];
    pElemArray->erase(cRegistInfo.pRegistAddr);
    cRegistInfo.FlgRegist = false;
    u32 NowMortonID = cRegistInfo.RegistID;
    if (NowMortonID != 0) {
        do {
            const u32 ParentMortonID = convertMortonChild2Parent(NowMortonID);
            const u32 RootMortonIdx = convertMortonParent2Child(ParentMortonID);
            const u32 OffsetFromRoot = NowMortonID - RootMortonIdx;
            mpTreeArray[ParentMortonID].subChildElemNum(OffsetFromRoot);
            NowMortonID = ParentMortonID;
        } while (NowMortonID != 0);
    }
    mRegistElemNum--;
}

u32 MtCollisionUtil::MtLinerTree::registObjectCore(void* pObj, MtCollisionUtil::MtLinerTree::cRegistInfo& RegInfo, MtCollisionUtil::MtLinerTree::cGridInfo& ElemArray, u32 RootMortonID, u32 RootIndex, u32 CommonLevel, u32 ChildID) {
    RegInfo.RegistID = RootMortonID;
    RegInfo.pRegistAddr = pObj;
    RegInfo.FlgRegist = true;
    ElemArray.add(pObj);
    mRegistElemNum++;
    if (CommonLevel != 0) {
        u32 NowMortonID = RootMortonID;
        do {
            const u32 ParentMortonID = convertMortonChild2Parent(NowMortonID);
            const u32 RootMortonIdx = convertMortonParent2Child(ParentMortonID);
            const u32 OffsetFromRoot = NowMortonID - RootMortonIdx;
            mpTreeArray[ParentMortonID].addChildElemNum(OffsetFromRoot);
            NowMortonID = ParentMortonID;
        } while (NowMortonID != 0);
    }
    return 1;
}

u32 MtCollisionUtil::MtLinerTree::registObject(void* pObj, MtCollisionUtil::MtLinerTree::cRegistReserveInfo& ReserveInfo, MtCollisionUtil::MtLinerTree::cRegistInfo& RegInfo) {
    if (RegInfo.FlgRegist) {
        if (RegInfo.RegistID == ReserveInfo.mTreeRootMortonID) {
            return 0;
        }
        unregistObject(RegInfo);
    }
    registObjectCore(pObj, RegInfo, *ReserveInfo.mpTreeTargetElemArray, ReserveInfo.mTreeRootMortonID, ReserveInfo.mTreeRootIndex, ReserveInfo.mTreeCommonLevel, ReserveInfo.mTreeChildID);
    return 1;
}

const MtDTI& MtCollisionUtil::MtLinerTree::cRegistReserveInfo::getDTI() const {
    return MtCollisionUtil::MtLinerTree::cRegistReserveInfo::DTI;
}

const MtDTI& MtCollisionUtil::MtLinerTree::getDTI() const {
    return MtCollisionUtil::MtLinerTree::DTI;
}

inline MtCollisionUtil::MtLinerTree::cRegistReserveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtLinerTree::cRegistReserveInfo::MyDTI MtCollisionUtil::MtLinerTree::cRegistReserveInfo::DTI("MtCollisionUtil::MtLinerTree::cRegistReserveInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline MtCollisionUtil::MtLinerTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtLinerTree::MyDTI MtCollisionUtil::MtLinerTree::DTI("MtCollisionUtil::MtLinerTree", &::MtObject::DTI, 208ul, 0u, 0u);

inline void MtCollisionUtil::MtLinerTree::cGridInfo::add(void* pobj) {
    if (mLength >= mBufSize) {
        extendBuffer(mBufSize + 1);
    }
    mppArray[mLength] = pobj;
    mLength++;
}

inline void MtCollisionUtil::MtLinerTree::cGridInfo::addChildElemNum(u32 ChildID) {
    mChildElemNum[ChildID]++;
    mChildElemNumTotal++;
}

inline void MtCollisionUtil::MtLinerTree::cGridInfo::erase(void* pObj) {
    u32 i;
    for (i = 0; i < mLength; i++) {
        if (mppArray[i] == pObj) {
            break;
        }
    }
    for (; i + 1 < mLength; i++) {
        mppArray[i] = mppArray[i + 1];
    }
    mLength--;
}

inline void MtCollisionUtil::MtLinerTree::cGridInfo::erase(u32 index) {
    // unproven
    for (u32 i = index; i + 1 < mLength; i++) {
        mppArray[i] = mppArray[i + 1];
    }
    mLength--;
}

inline void MtCollisionUtil::MtLinerTree::cGridInfo::extendBuffer(u32 ElemNum) {
    // unproven
    void** ppArray = static_cast<void**>(memAlloc(sizeof(void*) * ElemNum));
    memset(ppArray, 0, sizeof(void*) * ElemNum);
    const size_t OldSize = sizeof(void*) * mLength;
    memcpy(ppArray, mppArray, OldSize);
    memFree(mppArray);
    mppArray = ppArray;
    mBufSize = ElemNum;
}

inline void* MtCollisionUtil::MtLinerTree::cGridInfo::getElem(s32 index) {
    return mppArray[index];
}

inline void MtCollisionUtil::MtLinerTree::cGridInfo::resetData() {
    mLength = 0;
    memset(mChildElemNum, 0, sizeof(mChildElemNum));
}

inline void MtCollisionUtil::MtLinerTree::cGridInfo::subChildElemNum(u32 ChildID) {
    mChildElemNum[ChildID]--;
    mChildElemNumTotal--;
}

inline MtCollisionUtil::MtLinerTree::cGridInfo::~cGridInfo() {
    // unproven
    if (mppArray != nullptr) {
        memFree(mppArray);
        mppArray = nullptr;
    }
}

