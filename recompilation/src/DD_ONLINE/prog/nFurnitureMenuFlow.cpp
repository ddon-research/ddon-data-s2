// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "nFurnitureMenuFlow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cFurniture.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIMyRoom.h"
#include "rFurnitureItem.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sItemManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nFurnitureMenuFlow::cElement::MyDTI::newInstance() const {
    return nullptr;
}

nFurnitureMenuFlow::cFurnitureGroupListItems::cFurnitureGroupListItems() : mFurnitureGroups(nullptr), mFurnitureGroupNames(nullptr) {
    mItems.mAutoDelete = true;
}

nFurnitureMenuFlow::cFurnitureGroupListItems::~cFurnitureGroupListItems() {
    release();
}

__attribute__((weak)) void nFurnitureMenuFlow::cFurnitureGroupListItems::init(const cFurniture& furniture, rFurnitureGroup* furnitureGroups, rGUIMessage* furnitureGroupNames, rFurnitureLayout* furnitureLayouts, rGUIMessage* furnitureLayoutNames) {
    DDON_STUB("nFurnitureMenuFlow::cFurnitureGroupListItems::init")
    /* stub */
}

void nFurnitureMenuFlow::cFurnitureGroupListItems::release() {
    if (mFurnitureGroups != nullptr) {
        mFurnitureGroups->release();
        mFurnitureGroups = nullptr;
    }
    if (mFurnitureGroupNames != nullptr) {
        mFurnitureGroupNames->release();
        mFurnitureGroupNames = nullptr;
    }
    if (mItems.mLength != 0) {
        u32 v0_0 = mItems.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mItems.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mItems.mpArray[i0_3];
                v1_0 = mItems.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItems.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mItems.mpArray));
    }
    mItems.mpArray = nullptr;
    mItems.mBufsiz = 0;
    mItems.mLength = 0;
}

u32 nFurnitureMenuFlow::cFurnitureGroupListItems::getGroupId(u32 itemIndex) const {
    if (itemIndex < getItemNum()) {
        if (mItems.mpArray[itemIndex] != nullptr) {
            return mItems[itemIndex]->mGroupId;
        }
    }
    return 0xFFFFFFFF;
}

u32 nFurnitureMenuFlow::cFurnitureGroupListItems::getCameraNo(u32 itemIndex) const {
    u32 camera_no = 0xFFFFFFFF;
    const u32 group_id = getGroupId(itemIndex);
    if (group_id != 0xFFFFFFFF) {
        const cFurnitureGroup* const furniture_group = getGroup(group_id);
        if (furniture_group != nullptr) {
            camera_no = furniture_group->mCameraNo;
        }
    }
    return camera_no;
}

u32 nFurnitureMenuFlow::cFurnitureGroupListItems::getItemNum() const {
    return mItems.mLength;
}

__attribute__((weak)) MT_CTSTR nFurnitureMenuFlow::cFurnitureGroupListItems::getItemString(u32 itemIndex) const {
    DDON_STUB("nFurnitureMenuFlow::cFurnitureGroupListItems::getItemString")
    return {};
}

bool nFurnitureMenuFlow::cFurnitureGroupListItems::isItemDisable(u32 itemIndex) const {
    if (itemIndex < getItemNum()) {
        if (mItems.mpArray[itemIndex] != nullptr) {
            return mItems[itemIndex]->mIsDisable;
        }
    }
    return false;
}

bool nFurnitureMenuFlow::cFurnitureGroupListItems::PredicateItem(const nFurnitureMenuFlow::cFurnitureGroupListItems::cItem* a, const nFurnitureMenuFlow::cFurnitureGroupListItems::cItem* b, u32 param) {
    if (a != nullptr) {
        if (b != nullptr) {
            u32 t0 = a->getSortNo();
            u32 t1 = b->getSortNo();
            return t0 >= t1;
        }
    }
    return true;
}

const MtDTI& nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::getDTI() const {
    return nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::DTI;
}

nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::~cItem() {
}

u32 nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::getSortNo() const {
    return mSortNo;
}

MtObject* nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::MyDTI::newInstance() const {
    return new (16u) ::nFurnitureMenuFlow::cFurnitureGroupListItems::cItem;
}

nFurnitureMenuFlow::cFurnitureListItems::cFurnitureListItems() : mGroupId(0xffffffff), mFurnitureLayouts(nullptr), mFurnitureLayoutNames(nullptr) {
    mItems.mAutoDelete = true;
}

nFurnitureMenuFlow::cFurnitureListItems::~cFurnitureListItems() {
    release();
}

__attribute__((weak)) void nFurnitureMenuFlow::cFurnitureListItems::init(u32 furnitureGroupId, const cFurniture& furniture, rFurnitureLayout* furnitureLayouts, rGUIMessage* furnitureLayoutNames) {
    DDON_STUB("nFurnitureMenuFlow::cFurnitureListItems::init")
    /* stub */
}

void nFurnitureMenuFlow::cFurnitureListItems::release() {
    mGroupId = 0xFFFFFFFF;
    if (mFurnitureLayouts != nullptr) {
        mFurnitureLayouts->release();
        mFurnitureLayouts = nullptr;
    }
    if (mFurnitureLayoutNames != nullptr) {
        mFurnitureLayoutNames->release();
        mFurnitureLayoutNames = nullptr;
    }
    if (mItems.mLength != 0) {
        u32 v0_0 = mItems.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mItems.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mItems.mpArray[i0_3];
                v1_0 = mItems.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItems.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mItems.mpArray));
    }
    mItems.mpArray = nullptr;
    mItems.mBufsiz = 0;
    mItems.mLength = 0;
}

u32 nFurnitureMenuFlow::cFurnitureListItems::getItemId(u32 itemIndex, u32 itemListIndex) const {
    // Approximate from the ELF
    u32 b3_11;
    if (itemIndex < mItems.mLength) {
        if (mItems.mpArray[itemIndex] != nullptr) {
            rFurnitureLayout* v0_11 = mFurnitureLayouts;
            if (v0_11 != nullptr) {
                u32 v0_12 = mItems[itemIndex]->mLayoutId;
                u32 v0_10 = v0_11->getDataNum();
                if (v0_10 != 0) {
                    for (unsigned int i0_3 = 0;;) {
                        const cFurnitureLayout* t0 = v0_11->getData(i0_3);
                        if (t0 != nullptr) {
                            if (t0->mID == v0_12) {
                                if (t0->mIsRemovable) {
                                    if (itemListIndex == 0) {
                                        b3_11 = 0;
                                    } else {
                                        if (((itemListIndex + (t0->mIsRemovable <= false)) - 1u) < mItems[itemIndex]->mInfos.::MtArray::mLength) {
                                            if (mItems[itemIndex]->mInfos.::MtArray::mpArray[(itemListIndex + (t0->mIsRemovable <= false)) - 1u] == nullptr) {
                                                b3_11 = 0xFFFFFFFF;
                                            } else {
                                                b3_11 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mItems[itemIndex]->mInfos.::MtArray::mpArray[(itemListIndex + (t0->mIsRemovable <= false)) - 1u]) + 16);
                                            }
                                        } else {
                                            b3_11 = 0xFFFFFFFF;
                                        }
                                    }
                                } else {
                                    if (((itemListIndex + (t0->mIsRemovable <= false)) - 1u) < mItems[itemIndex]->mInfos.::MtArray::mLength) {
                                        if (mItems[itemIndex]->mInfos.::MtArray::mpArray[(itemListIndex + (t0->mIsRemovable <= false)) - 1u] == nullptr) {
                                            b3_11 = 0xFFFFFFFF;
                                        } else {
                                            b3_11 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mItems[itemIndex]->mInfos.::MtArray::mpArray[(itemListIndex + (t0->mIsRemovable <= false)) - 1u]) + 16);
                                        }
                                    } else {
                                        b3_11 = 0xFFFFFFFF;
                                    }
                                }
                                return b3_11;
                            }
                        }
                        if ((i0_3 + 1u) < v0_10) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    b3_11 = 0xFFFFFFFF;
                } else {
                    b3_11 = 0xFFFFFFFF;
                }
            } else {
                b3_11 = 0xFFFFFFFF;
            }
        } else {
            b3_11 = 0xFFFFFFFF;
        }
    } else {
        b3_11 = 0xFFFFFFFF;
    }
    return b3_11;
}

u32 nFurnitureMenuFlow::cFurnitureListItems::getItemNum() const {
    return mItems.mLength;
}

__attribute__((weak)) MT_CTSTR nFurnitureMenuFlow::cFurnitureListItems::getItemString(u32 itemIndex) const {
    DDON_STUB("nFurnitureMenuFlow::cFurnitureListItems::getItemString")
    return {};
}

__attribute__((weak)) u32 nFurnitureMenuFlow::cFurnitureListItems::getItemListIndex(u32 itemIndex) const {
    DDON_STUB("nFurnitureMenuFlow::cFurnitureListItems::getItemListIndex")
    return {};
}

u32 nFurnitureMenuFlow::cFurnitureListItems::getItemListSize(u32 itemIndex) const {
    // Approximate from the ELF
    if (itemIndex < (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 40))) {
        const nFurnitureMenuFlow::cFurnitureListItems::cItem* const item = reinterpret_cast<const nFurnitureMenuFlow::cFurnitureListItems::cItem*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(this) + 56)) + (static_cast<unsigned long>(itemIndex) * 8)) + 0));
        if (item != nullptr) {
            rFurnitureLayout* v0_13 = mFurnitureLayouts;
            if (v0_13 != nullptr) {
                u32 v0_11 = item->mLayoutId;
                u32 v0_12 = v0_13->getDataNum();
                if (v0_12 != 0) {
                    for (unsigned int i0_3 = 0;;) {
                        const cFurnitureLayout* t0 = v0_13->getData(i0_3);
                        if (t0 != nullptr) {
                            if (t0->mID == v0_11) {
                                if (t0->mIsRemovable) {
                                    if (item->mInfos.size() != 1) {
                                        return t0->mIsRemovable + item->mInfos.size();
                                    } else {
                                        break;
                                    }
                                } else {
                                    return t0->mIsRemovable + item->mInfos.size();
                                }
                            }
                        }
                        if ((i0_3 + 1u) < v0_12) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) MT_CTSTR nFurnitureMenuFlow::cFurnitureListItems::getItemListString(u32 itemIndex, u32 itemListIndex) const {
    DDON_STUB("nFurnitureMenuFlow::cFurnitureListItems::getItemListString")
    return {};
}

__attribute__((weak)) void nFurnitureMenuFlow::cFurnitureListItems::add(const nFurnitureMenuFlow::FurnitureParam& param) {
    DDON_STUB("nFurnitureMenuFlow::cFurnitureListItems::add")
    /* stub */
}

bool nFurnitureMenuFlow::cFurnitureListItems::PredicateInfo(const nFurnitureMenuFlow::cFurnitureListItems::cInfo* a, const nFurnitureMenuFlow::cFurnitureListItems::cInfo* b, u32 param) {
    if (a != nullptr) {
        if (b != nullptr) {
            u32 t0 = a->getSortNo();
            u32 t1 = b->getSortNo();
            return t0 >= t1;
        }
    }
    return true;
}

bool nFurnitureMenuFlow::cFurnitureListItems::PredicateItem(const nFurnitureMenuFlow::cFurnitureListItems::cItem* a, const nFurnitureMenuFlow::cFurnitureListItems::cItem* b, u32 param) {
    if (a != nullptr) {
        if (b != nullptr) {
            u32 t0 = a->getSortNo();
            u32 t1 = b->getSortNo();
            return t0 >= t1;
        }
    }
    return true;
}

const MtDTI& nFurnitureMenuFlow::cFurnitureListItems::cItem::getDTI() const {
    return nFurnitureMenuFlow::cFurnitureListItems::cItem::DTI;
}

nFurnitureMenuFlow::cFurnitureListItems::cItem::~cItem() {
}

u32 nFurnitureMenuFlow::cFurnitureListItems::cItem::getSortNo() const {
    return mSortNo;
}

MtObject* nFurnitureMenuFlow::cFurnitureListItems::cItem::MyDTI::newInstance() const {
    return new (16u) ::nFurnitureMenuFlow::cFurnitureListItems::cItem;
}

const MtDTI& nFurnitureMenuFlow::cFurnitureListItems::cInfo::getDTI() const {
    return nFurnitureMenuFlow::cFurnitureListItems::cInfo::DTI;
}

nFurnitureMenuFlow::cFurnitureListItems::cInfo::~cInfo() {
}

u32 nFurnitureMenuFlow::cFurnitureListItems::cInfo::getSortNo() const {
    return mParam.mSortNo;
}

MtObject* nFurnitureMenuFlow::cFurnitureListItems::cInfo::MyDTI::newInstance() const {
    return new (16u) ::nFurnitureMenuFlow::cFurnitureListItems::cInfo;
}

inline nFurnitureMenuFlow::cElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nFurnitureMenuFlow::cElement::MyDTI nFurnitureMenuFlow::cElement::DTI("cElement", &::cUIObject::DTI, 8ul, 0u, 1u);

inline nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::MyDTI nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::DTI("cFurnitureGroupListItems::cItem", &::nFurnitureMenuFlow::cElement::DTI, 24ul, 0u, 0u);

inline nFurnitureMenuFlow::cFurnitureListItems::cInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nFurnitureMenuFlow::cFurnitureListItems::cInfo::MyDTI nFurnitureMenuFlow::cFurnitureListItems::cInfo::DTI("cFurnitureListItems::cInfo", &::nFurnitureMenuFlow::cElement::DTI, 32ul, 0u, 0u);

inline nFurnitureMenuFlow::cFurnitureListItems::cItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nFurnitureMenuFlow::cFurnitureListItems::cItem::MyDTI nFurnitureMenuFlow::cFurnitureListItems::cItem::DTI("cFurnitureListItems::cItem", &::nFurnitureMenuFlow::cElement::DTI, 48ul, 0u, 0u);

template MtTypedArray<nFurnitureMenuFlow::cFurnitureGroupListItems::cItem>::~MtTypedArray();

template MtTypedArray<nFurnitureMenuFlow::cFurnitureListItems::cInfo>::~MtTypedArray();

template MtTypedArray<nFurnitureMenuFlow::cFurnitureListItems::cItem>::~MtTypedArray();

