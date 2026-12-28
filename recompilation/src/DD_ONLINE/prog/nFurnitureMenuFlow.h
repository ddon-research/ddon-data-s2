#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cUIObject.h"
#include "nGUIMyRoom.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cFurniture;
class cFurnitureGroup;
class cFurnitureLayout;
class rFurnitureGroup;
class rFurnitureLayout;
class rGUIMessage;

// Declarations
namespace nFurnitureMenuFlow { struct FurnitureParam; }
namespace nFurnitureMenuFlow { class cElement; }
namespace nFurnitureMenuFlow { class cFurnitureGroupListItems; }
namespace nFurnitureMenuFlow { class cFurnitureListItems; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nFurnitureMenuFlow {
    struct FurnitureParam
    {
    public:
        MT_CTSTR mName;  // offset: 0x0
        u32 mItemId;  // offset: 0x8
        u32 mSortNo;  // offset: 0xc
        u32 mLayoutId;  // offset: 0x10
        bool mIsSet;  // offset: 0x14
    };
}  // namespace nFurnitureMenuFlow

namespace nFurnitureMenuFlow {
    class cElement : public ::cUIObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        cElement();
        virtual ~cElement() {}
        virtual u32 getSortNo() const = 0;  // vtable slot 6
    public:
        static MyDTI DTI;
    };
}  // namespace nFurnitureMenuFlow

namespace nFurnitureMenuFlow {
    class cFurnitureGroupListItems : public nGUIMyRoom::cListItems
    {
    public:
        class cItem;
    public:
        class cItem : public nFurnitureMenuFlow::cElement
        {
        public:
            class MyDTI;
        public:
            class MyDTI : public ::MtDTI
            {
            public:
                MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
                virtual MtObject* newInstance() const;  // vtable slot 2
            };
        public:
            static MtDTI* getMyDTIPtr();
            static void usage();
            virtual const MtDTI& getDTI() const;  // vtable slot 5
            static MtAllocator* getAllocator();
            static void setAllocator(u32);
            static void* operator new(size_t sz, u32 align);
            static void* operator new[](size_t sz, u32 align);
            static void* operator new(size_t sz, void* p_addr);
            static void* operator new[](size_t sz, void* p_addr);
            static void operator delete(void* p_addr);
            static void operator delete[](void* p_addr);
            static void operator delete(void* p_addr, u32 align);
            static void operator delete[](void* p_addr, u32 align);
            cItem();
            cItem(u32 groupId, u32 sortNo, bool isDisable);
            virtual ~cItem();
            virtual u32 getSortNo() const;  // vtable slot 6
        public:
            u32 mGroupId;  // offset: 0x8
            u32 mSortNo;  // offset: 0xc
            bool mIsDisable;  // offset: 0x10
            static MyDTI DTI;
        };
    public:
        cFurnitureGroupListItems();
        virtual ~cFurnitureGroupListItems();
        void init(const cFurniture& furniture, rFurnitureGroup* furnitureGroups, rGUIMessage* furnitureGroupNames, rFurnitureLayout* furnitureLayouts, rGUIMessage* furnitureLayoutNames);
        void release();
        u32 getGroupId(u32 itemIndex) const;
        u32 getCameraNo(u32 itemIndex) const;
        virtual u32 getItemNum() const;  // vtable slot 2
        virtual MT_CTSTR getItemString(u32 itemIndex) const;  // vtable slot 3
        virtual bool isItemDisable(u32 itemIndex) const;  // vtable slot 4
    private:
        const cFurnitureGroup* getGroup(u32 groupId) const;
        static bool PredicateItem(const cItem* a, const cItem* b, u32 param);
    private:
        rFurnitureGroup* mFurnitureGroups;  // offset: 0x8
        rGUIMessage* mFurnitureGroupNames;  // offset: 0x10
        MtTypedArray<cItem> mItems;  // offset: 0x18
    };
}  // namespace nFurnitureMenuFlow

namespace nFurnitureMenuFlow {
    class cFurnitureListItems : public nGUIMyRoom::cPopupListItems
    {
    public:
        class cItem;
        class cInfo;
    public:
        class cInfo : public nFurnitureMenuFlow::cElement
        {
        public:
            class MyDTI;
        public:
            class MyDTI : public ::MtDTI
            {
            public:
                MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
                virtual MtObject* newInstance() const;  // vtable slot 2
            };
        public:
            static MtDTI* getMyDTIPtr();
            static void usage();
            virtual const MtDTI& getDTI() const;  // vtable slot 5
            static MtAllocator* getAllocator();
            static void setAllocator(u32);
            static void* operator new(size_t sz, u32 align);
            static void* operator new[](size_t sz, u32 align);
            static void* operator new(size_t sz, void* p_addr);
            static void* operator new[](size_t sz, void* p_addr);
            static void operator delete(void* p_addr);
            static void operator delete[](void* p_addr);
            static void operator delete(void* p_addr, u32 align);
            static void operator delete[](void* p_addr, u32 align);
            cInfo();
            cInfo(nFurnitureMenuFlow::FurnitureParam furnitureParam);
            virtual ~cInfo();
            virtual u32 getSortNo() const;  // vtable slot 6
        public:
            nFurnitureMenuFlow::FurnitureParam mParam;  // offset: 0x8
            static MyDTI DTI;
        };
    public:
        class cItem : public nFurnitureMenuFlow::cElement
        {
        public:
            class MyDTI;
        public:
            class MyDTI : public ::MtDTI
            {
            public:
                MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
                virtual MtObject* newInstance() const;  // vtable slot 2
            };
        public:
            static MtDTI* getMyDTIPtr();
            static void usage();
            virtual const MtDTI& getDTI() const;  // vtable slot 5
            static MtAllocator* getAllocator();
            static void setAllocator(u32);
            static void* operator new(size_t sz, u32 align);
            static void* operator new[](size_t sz, u32 align);
            static void* operator new(size_t sz, void* p_addr);
            static void* operator new[](size_t sz, void* p_addr);
            static void operator delete(void* p_addr);
            static void operator delete[](void* p_addr);
            static void operator delete(void* p_addr, u32 align);
            static void operator delete[](void* p_addr, u32 align);
            cItem();
            cItem(u32 layoutId, u32 sortNo);
            virtual ~cItem();
            virtual u32 getSortNo() const;  // vtable slot 6
        public:
            u32 mLayoutId;  // offset: 0x8
            u32 mSortNo;  // offset: 0xc
            MtTypedArray<nFurnitureMenuFlow::cFurnitureListItems::cInfo> mInfos;  // offset: 0x10
            static MyDTI DTI;
        };
    public:
        cFurnitureListItems();
        virtual ~cFurnitureListItems();
        void init(u32 furnitureGroupId, const cFurniture& furniture, rFurnitureLayout* furnitureLayouts, rGUIMessage* furnitureLayoutNames);
        void release();
        u32 getGroupId() const;
        u32 getItemId(u32 itemIndex, u32 itemListIndex) const;
        virtual u32 getItemNum() const;  // vtable slot 2
        virtual MT_CTSTR getItemString(u32 itemIndex) const;  // vtable slot 3
        virtual u32 getItemListIndex(u32 itemIndex) const;  // vtable slot 4
        virtual u32 getItemListSize(u32 itemIndex) const;  // vtable slot 5
        virtual MT_CTSTR getItemListString(u32 itemIndex, u32 itemListIndex) const;  // vtable slot 6
    private:
        const cFurnitureLayout* getLayout(u32 layoutId) const;
        const cItem* getItem(u32 itemIndex) const;
        bool getParam(nFurnitureMenuFlow::FurnitureParam& param, u32 itemIndex, u32 itemListIndex) const;
        void add(const nFurnitureMenuFlow::FurnitureParam& param);
        static bool PredicateInfo(const cInfo* a, const cInfo* b, u32 param);
        static bool PredicateItem(const cItem* a, const cItem* b, u32 param);
    private:
        u32 mGroupId;  // offset: 0x8
        rFurnitureLayout* mFurnitureLayouts;  // offset: 0x10
        rGUIMessage* mFurnitureLayoutNames;  // offset: 0x18
        MtTypedArray<cItem> mItems;  // offset: 0x20
    };
}  // namespace nFurnitureMenuFlow

inline void* nFurnitureMenuFlow::cElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nFurnitureMenuFlow::cElement::cElement() {
}

inline void* nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::cItem() {
    this->mGroupId = 0xFFFFFFFF;
    this->mSortNo = 0;
    this->mIsDisable = false;
}

inline void* nFurnitureMenuFlow::cFurnitureListItems::cItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nFurnitureMenuFlow::cFurnitureListItems::cItem::cItem() : mLayoutId(0xFFFFFFFFu), mSortNo(0u) {
    this->mInfos.::MtArray::mAutoDelete = true;
}

inline void* nFurnitureMenuFlow::cFurnitureListItems::cInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nFurnitureMenuFlow::cFurnitureListItems::cInfo::cInfo() : mParam() {
    this->mParam.mLayoutId = 0xFFFFFFFF;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rFurnitureItem.h"

inline const cFurnitureGroup* nFurnitureMenuFlow::cFurnitureGroupListItems::getGroup(u32 groupId) const {
    const rFurnitureGroup* furnitureGroups = mFurnitureGroups;
    if (furnitureGroups != nullptr) {
        const u32 group_num = furnitureGroups->getDataNum();
        for (u32 i = 0; i < group_num; i++) {
            const cFurnitureGroup* t0 = furnitureGroups->getData(i);
            if (t0 != nullptr && t0->mID == groupId) {
                return t0;
            }
        }
    }
    return nullptr;
}

inline nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::cItem(u32 groupId, u32 sortNo, bool isDisable) {
    mGroupId = groupId;
    mSortNo = sortNo;
    mIsDisable = isDisable;
}

inline MtAllocator* nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline const nFurnitureMenuFlow::cFurnitureListItems::cItem* nFurnitureMenuFlow::cFurnitureListItems::getItem(u32 itemIndex) const {
    if (itemIndex < mItems.length()) {
        return mItems[itemIndex];
    }
    return nullptr;
}

inline const cFurnitureLayout* nFurnitureMenuFlow::cFurnitureListItems::getLayout(u32 layoutId) const {
    // workaround
    auto GetLayout = [](const rFurnitureLayout* furnitureLayouts, u32 layoutId) -> const cFurnitureLayout* {
        if (furnitureLayouts != nullptr) {
            const u32 layout_num = furnitureLayouts->getDataNum();
            for (u32 i = 0; i < layout_num; i++) {
                const cFurnitureLayout* layout = furnitureLayouts->getData(i);
                if (layout != nullptr && layout->mID == layoutId) {
                    return layout;
                }
            }
        }
        return nullptr;
    };
    return GetLayout(mFurnitureLayouts, layoutId);
}

inline bool nFurnitureMenuFlow::cFurnitureListItems::getParam(nFurnitureMenuFlow::FurnitureParam& param, u32 itemIndex, u32 itemListIndex) const {
    bool is_valid_param = false;
    const cItem* const item = getItem(itemIndex);
    if (item != nullptr) {
        const u32 layout_id = item->mLayoutId;
        const cFurnitureLayout* const layout = getLayout(layout_id);
        if (layout != nullptr) {
            const bool is_removable = layout->mIsRemovable;
            if (is_removable && itemListIndex == 0) {
                param.mName = nullptr;
                param.mItemId = 0;
                param.mSortNo = 0;
                param.mLayoutId = layout_id;
                param.mIsSet = false;
                is_valid_param = true;
            } else {
                if (is_removable) {
                    itemListIndex--;
                }
                const MtTypedArray<cInfo>& infos = item->mInfos;
                if (itemListIndex < infos.size()) {
                    const cInfo* const info = infos[itemListIndex];
                    if (info != nullptr) {
                        param = info->mParam;
                        is_valid_param = true;
                    }
                }
            }
        }
    }
    return is_valid_param;
}

inline nFurnitureMenuFlow::cFurnitureListItems::cInfo::cInfo(nFurnitureMenuFlow::FurnitureParam furnitureParam) : mParam(furnitureParam) {
}

inline MtAllocator* nFurnitureMenuFlow::cFurnitureListItems::cInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline nFurnitureMenuFlow::cFurnitureListItems::cItem::cItem(u32 layoutId, u32 sortNo) : mLayoutId(layoutId), mSortNo(sortNo) {
    mInfos.setAutoDelete(true);
}

inline MtAllocator* nFurnitureMenuFlow::cFurnitureListItems::cItem::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::DTI)->memAlloc(sz, align, ::nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::DTI.::MtDTI::getID());
}

inline void nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nFurnitureMenuFlow::cFurnitureGroupListItems::cItem::DTI)->memFree(p_addr);
}

inline void* nFurnitureMenuFlow::cFurnitureListItems::cItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nFurnitureMenuFlow::cFurnitureListItems::cItem::DTI)->memAlloc(sz, align, ::nFurnitureMenuFlow::cFurnitureListItems::cItem::DTI.::MtDTI::getID());
}

inline void nFurnitureMenuFlow::cFurnitureListItems::cItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nFurnitureMenuFlow::cFurnitureListItems::cItem::DTI)->memFree(p_addr);
}

inline void* nFurnitureMenuFlow::cFurnitureListItems::cInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nFurnitureMenuFlow::cFurnitureListItems::cInfo::DTI)->memAlloc(sz, align, ::nFurnitureMenuFlow::cFurnitureListItems::cInfo::DTI.::MtDTI::getID());
}

inline void nFurnitureMenuFlow::cFurnitureListItems::cInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nFurnitureMenuFlow::cFurnitureListItems::cInfo::DTI)->memFree(p_addr);
}
