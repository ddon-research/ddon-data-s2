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

const MtDTI& MtCollisionUtil::MtLinerTree::getDTI() const {
    return MtCollisionUtil::MtLinerTree::DTI;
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

MtUI* MtCollisionUtil::MtLinerTree::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void MtCollisionUtil::MtLinerTree::createProperty(MtPropertyList& s) {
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

__attribute__((weak)) u32 MtCollisionUtil::MtLinerTree::registObject(void* pObj, MtCollisionUtil::MtLinerTree::cRegistReserveInfo& ReserveInfo, MtCollisionUtil::MtLinerTree::cRegistInfo& RegInfo) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::registObject")
    return {};
}

__attribute__((weak)) u32 MtCollisionUtil::MtLinerTree::registObjectCore(void* pObj, MtCollisionUtil::MtLinerTree::cRegistInfo& RegInfo, MtCollisionUtil::MtLinerTree::cGridInfo& ElemArray, u32 RootMortonID, u32 RootIndex, u32 CommonLevel, u32 ChildID) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::registObjectCore")
    return {};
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

__attribute__((weak)) bool MtCollisionUtil::MtLinerTree::setTreeStatus(const MtAABB& _areaAABB, u32 _Level, MtCollisionUtil::MtLinerTree::ETreeMode _TreeMode, bool FlgAnalizeMode) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::setTreeStatus")
    return {};
}

void MtCollisionUtil::MtLinerTree::resetDataAll() {
    // Approximate from the ELF
    if (mElemNumTotal != 0) {
        u32 v0_0 = mElemNumTotal;
        for (u32 i = 0;;) {
            mpTreeArray[i].mLength = 0;
            mpTreeArray[i].mChildElemNum[4] = 0;
            mpTreeArray[i].mChildElemNum[5] = 0;
            mpTreeArray[i].mChildElemNum[6] = 0;
            mpTreeArray[i].mChildElemNum[7] = 0;
            mpTreeArray[i].mChildElemNum[0] = 0;
            mpTreeArray[i].mChildElemNum[1] = 0;
            mpTreeArray[i].mChildElemNum[2] = 0;
            mpTreeArray[i].mChildElemNum[3] = 0;
            if ((v0_0 - 1u) != 0) {
                v0_0 += 0xFFFFFFFFu;
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) u32 MtCollisionUtil::MtLinerTree::traverse(const MtAABB& aabb, MtCollisionUtil::MtLinerTree::CollisionCheckFunc& ColInfo, uintptr param) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::traverse")
    return {};
}

__attribute__((weak)) u32 MtCollisionUtil::MtLinerTree::traverseChild(const MtAABB& aabb, u32 mid, MtCollisionUtil::MtLinerTree::CollisionCheckFunc& ColInfo, uintptr param) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::traverseChild")
    return {};
}

__attribute__((weak)) MtCollisionUtil::MtLinerTree::cGridInfo& MtCollisionUtil::MtLinerTree::getAreaArray(const MtAABB& areaAABB, u32& RegistIDOut, u32& RootIndex, u32& CommonLevel, u32& ChildID) {
    DDON_STUB("MtCollisionUtil::MtLinerTree::getAreaArray")
    __builtin_unreachable();
}

MtCollisionUtil::MtLinerTree::cRegistReserveInfo MtCollisionUtil::MtLinerTree::createRegistReserveInfo(const MtAABB& areaAABB) {
    cRegistReserveInfo ReserveInfo;
    cGridInfo& ElemArray = getAreaArray(areaAABB, ReserveInfo.mTreeRootMortonID, ReserveInfo.mTreeRootIndex, ReserveInfo.mTreeCommonLevel, ReserveInfo.mTreeChildID);
    ReserveInfo.mpTreeTargetElemArray = &ElemArray;
    return ReserveInfo;
}

MtObject* MtCollisionUtil::MtLinerTree::MyDTI::newInstance() const {
    return new (16u) ::MtCollisionUtil::MtLinerTree;
}

const MtDTI& MtCollisionUtil::MtLinerTree::cRegistReserveInfo::getDTI() const {
    return MtCollisionUtil::MtLinerTree::cRegistReserveInfo::DTI;
}

MtCollisionUtil::MtLinerTree::cRegistReserveInfo::~cRegistReserveInfo() {
}

MtObject* MtCollisionUtil::MtLinerTree::cRegistReserveInfo::MyDTI::newInstance() const {
    return new (16u) ::MtCollisionUtil::MtLinerTree::cRegistReserveInfo;
}

inline MtCollisionUtil::MtLinerTree::cRegistReserveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtLinerTree::cRegistReserveInfo::MyDTI MtCollisionUtil::MtLinerTree::cRegistReserveInfo::DTI("MtCollisionUtil::MtLinerTree::cRegistReserveInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline MtCollisionUtil::MtLinerTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtLinerTree::MyDTI MtCollisionUtil::MtLinerTree::DTI("MtCollisionUtil::MtLinerTree", &::MtObject::DTI, 208ul, 0u, 0u);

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

inline void* MtCollisionUtil::MtLinerTree::cGridInfo::getElem(s32 index) {
    return mppArray[index];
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

