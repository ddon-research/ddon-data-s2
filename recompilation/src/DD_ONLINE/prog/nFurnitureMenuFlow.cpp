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

void nFurnitureMenuFlow::cFurnitureGroupListItems::init(const cFurniture& furniture, rFurnitureGroup* furnitureGroups, rGUIMessage* furnitureGroupNames, rFurnitureLayout* furnitureLayouts, rGUIMessage* furnitureLayoutNames) {
    if (furnitureGroups == nullptr || furnitureGroupNames == nullptr || furnitureLayouts == nullptr || furnitureLayoutNames == nullptr) {
        return;
    }
    furnitureGroups->addRef();
    mFurnitureGroups = furnitureGroups;
    furnitureGroupNames->addRef();
    mFurnitureGroupNames = furnitureGroupNames;
    const u32 group_num = furnitureGroups->getDataNum();
    for (u32 group_index = 0; group_index < group_num; group_index++) {
        cFurnitureGroup* const group = furnitureGroups->getData(group_index);
        if (group != nullptr) {
            const u32 group_id = group->mID;
            cFurnitureListItems funiture_list_items;
            funiture_list_items.init(group_id, furniture, furnitureLayouts, furnitureLayoutNames);
            const u32 item_num = funiture_list_items.getItemNum();
            cItem* const item = new (16u) cItem(group_id, group->mSortNo, item_num == 0);
            if (item != nullptr) {
                mItems.add(item);
            }
        }
    }
    const u32 item_num = mItems.length();
    if (item_num >= 2) {
        mItems.sort(PredicateItem, 0);
    }
}

__attribute__((weak)) void nFurnitureMenuFlow::cFurnitureListItems::init(u32 furnitureGroupId, const cFurniture& furniture, rFurnitureLayout* furnitureLayouts, rGUIMessage* furnitureLayoutNames) {
    DDON_STUB("nFurnitureMenuFlow::cFurnitureListItems::init")
    /* stub */
}

u32 nFurnitureMenuFlow::cFurnitureListItems::getItemNum() const {
    return mItems.mLength;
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

MT_CTSTR nFurnitureMenuFlow::cFurnitureGroupListItems::getItemString(u32 itemIndex) const {
    // workaround
    auto GetGroupName = [](rGUIMessage* furnitureGroupNames, u32 groupGmdIndex) -> MT_CTSTR {
        MT_CTSTR group_name = "";
        if (furnitureGroupNames != nullptr) {
            const MT_CTSTR message = furnitureGroupNames->getMessage(groupGmdIndex);
            if (message != nullptr) {
                group_name = message;
            }
        }
        return group_name;
    };
    MT_CTSTR str = nullptr;
    const u32 group_id = getGroupId(itemIndex);
    if (group_id != static_cast<u32>(-1)) {
        const cFurnitureGroup* const furniture_group = getGroup(group_id);
        if (furniture_group != nullptr) {
            str = GetGroupName(mFurnitureGroupNames, furniture_group->mGmdIdx);
        }
    }
    return str;
}

bool nFurnitureMenuFlow::cFurnitureGroupListItems::isItemDisable(u32 itemIndex) const {
    if (itemIndex < getItemNum()) {
        if (mItems.mpArray[itemIndex] != nullptr) {
            return mItems[itemIndex]->mIsDisable;
        }
    }
    return false;
}

MtObject* nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::MyDTI::newInstance() const {
    return new (16u) ::nFurnitureMenuFlow::cFurnitureGroupListItems::cItem;
}

nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::~cItem() {
}

u32 nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::getSortNo() const {
    return mSortNo;
}

nFurnitureMenuFlow::cFurnitureListItems::cFurnitureListItems() : mGroupId(0xffffffff), mFurnitureLayouts(nullptr), mFurnitureLayoutNames(nullptr) {
    mItems.mAutoDelete = true;
}

nFurnitureMenuFlow::cFurnitureListItems::~cFurnitureListItems() {
    release();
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

void nFurnitureMenuFlow::cFurnitureListItems::add(const nFurnitureMenuFlow::FurnitureParam& param) {
    const u32 layout_id = param.mLayoutId;
    if (layout_id != 0xffffffffu) {
        const cFurnitureLayout* const layout = getLayout(layout_id);
        if (layout != nullptr && layout->mGroupId == mGroupId) {
            cItem* item = nullptr;
            for (u32 i = 0; i < mItems.size(); i++) {
                cItem* const tmp_item = mItems[i];
                if (tmp_item != nullptr && tmp_item->mLayoutId == layout_id) {
                    item = tmp_item;
                    break;
                }
            }
            if (item == nullptr) {
                item = new (16u) cItem(layout_id, layout->mSortNo);
                if (item != nullptr) {
                    mItems.add(item);
                }
            }
            if (item != nullptr) {
                cInfo* const info = new (16u) cInfo(param);
                if (info != nullptr) {
                    item->mInfos.add(info);
                }
            }
        }
    }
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

u32 nFurnitureMenuFlow::cFurnitureListItems::getItemId(u32 itemIndex, u32 itemListIndex) const {
    u32 item_id = static_cast<u32>(-1);
    nFurnitureMenuFlow::FurnitureParam param;
    if (getParam(param, itemIndex, itemListIndex)) {
        item_id = param.mItemId;
    }
    return item_id;
}

MT_CTSTR nFurnitureMenuFlow::cFurnitureListItems::getItemString(u32 itemIndex) const {
    // workaround
    auto GetLayoutName = [](rGUIMessage* furnitureLayoutNames, u32 layoutGmdIndex) -> MT_CTSTR {
        MT_CTSTR layout_name = "";
        if (furnitureLayoutNames != nullptr) {
            const MT_CTSTR message = furnitureLayoutNames->getMessage(layoutGmdIndex);
            if (message != nullptr) {
                layout_name = message;
            }
        }
        return layout_name;
    };
    MT_CTSTR str = nullptr;
    const cItem* const item = getItem(itemIndex);
    if (item != nullptr) {
        const u32 layout_id = item->mLayoutId;
        const cFurnitureLayout* const layout = getLayout(layout_id);
        if (layout != nullptr) {
            const MtTypedArray<cInfo>& infos = item->mInfos;
            if (layout->mIsRemovable && infos.size() == 1) {
                const cInfo* const info = infos[0];
                if (info != nullptr) {
                    str = info->mParam.mName;
                }
            } else {
                str = GetLayoutName(mFurnitureLayoutNames, layout->mGmdIdx);
            }
        }
    }
    return str;
}

u32 nFurnitureMenuFlow::cFurnitureListItems::getItemListIndex(u32 itemIndex) const {
    u32 list_index = 0;
    const cItem* const item = getItem(itemIndex);
    if (item != nullptr) {
        bool is_on = false;
        const MtTypedArray<cInfo>& infos = item->mInfos;
        for (u32 i = 0; i < infos.size(); i++) {
            cInfo* const info = infos[i];
            if (info != nullptr && info->mParam.mIsSet) {
                list_index = i;
                is_on = true;
                break;
            }
        }
        if (is_on) {
            const u32 layout_id = item->mLayoutId;
            const cFurnitureLayout* const layout = getLayout(layout_id);
            if (layout != nullptr && layout->mIsRemovable) {
                list_index++;
            }
        }
    }
    return list_index;
}

u32 nFurnitureMenuFlow::cFurnitureListItems::getItemListSize(u32 itemIndex) const {
    u32 list_size = 0;
    const cItem* const item = getItem(itemIndex);
    if (item != nullptr) {
        const u32 layout_id = item->mLayoutId;
        const cFurnitureLayout* const layout = getLayout(layout_id);
        if (layout != nullptr) {
            const bool is_removable = layout->mIsRemovable;
            const u32 info_num = item->mInfos.size();
            if (is_removable && info_num == 1) {
                return 0;
            }
            list_size = info_num; if (is_removable) list_size++;
        }
    }
    return list_size;
}

MT_CTSTR nFurnitureMenuFlow::cFurnitureListItems::getItemListString(u32 itemIndex, u32 itemListIndex) const {
    MT_CTSTR str = nullptr;
    nFurnitureMenuFlow::FurnitureParam param;
    if (getParam(param, itemIndex, itemListIndex)) {
        str = param.mName;
    }
    return str;
}

MtObject* nFurnitureMenuFlow::cFurnitureListItems::cInfo::MyDTI::newInstance() const {
    return new (16u) ::nFurnitureMenuFlow::cFurnitureListItems::cInfo;
}

nFurnitureMenuFlow::cFurnitureListItems::cInfo::~cInfo() {
}

u32 nFurnitureMenuFlow::cFurnitureListItems::cInfo::getSortNo() const {
    return mParam.mSortNo;
}

MtObject* nFurnitureMenuFlow::cFurnitureListItems::cItem::MyDTI::newInstance() const {
    return new (16u) ::nFurnitureMenuFlow::cFurnitureListItems::cItem;
}

nFurnitureMenuFlow::cFurnitureListItems::cItem::~cItem() {
}

u32 nFurnitureMenuFlow::cFurnitureListItems::cItem::getSortNo() const {
    return mSortNo;
}

const MtDTI& nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::getDTI() const {
    return nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::DTI;
}

const MtDTI& nFurnitureMenuFlow::cFurnitureListItems::cInfo::getDTI() const {
    return nFurnitureMenuFlow::cFurnitureListItems::cInfo::DTI;
}

const MtDTI& nFurnitureMenuFlow::cFurnitureListItems::cItem::getDTI() const {
    return nFurnitureMenuFlow::cFurnitureListItems::cItem::DTI;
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

template MtTypedArray<nFurnitureMenuFlow::cFurnitureListItems::cItem>::~MtTypedArray();

template MtTypedArray<nFurnitureMenuFlow::cFurnitureListItems::cInfo>::~MtTypedArray();

