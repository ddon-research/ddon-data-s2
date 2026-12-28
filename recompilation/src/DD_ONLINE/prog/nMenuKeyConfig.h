#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "nGUIKeyConfig.h"
#include "../../generated/shared/nKeyCustom.h"

// Forward declarations
class cKeyCustom;
class cKeyCustomManager;
namespace nGUIKeyConfig { struct Key; }
namespace nKeyConfigTextTable { class cKeyText; }
class rGUIMessage;
class rKeyConfigTextTable;

// Declarations
namespace nMenuKeyConfig { class CategoryListItems; }
namespace nMenuKeyConfig { class KeyCustomManagers; }
namespace nMenuKeyConfig { class KeyListItems; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using s32 = int;
using u32 = unsigned int;

namespace nMenuKeyConfig {
    class CategoryListItems : public nGUIKeyConfig::cCategoryListItems
    {
    public:
        CategoryListItems(nMenuKeyConfig::KeyCustomManagers& keyCustomManagers, nMenuKeyConfig::KeyCustomManagers* baseKeyCustomManagers);
        virtual ~CategoryListItems() {}
        virtual u32 getItemNum() const;  // vtable slot 2
        virtual MT_CTSTR getName(u32 itemIndex) const;  // vtable slot 3
        virtual nGUIKeyConfig::CATEGORY_STATE getState(u32 itemIndex) const;  // vtable slot 4
    private:
        nMenuKeyConfig::KeyCustomManagers& mKeyCustomManagers;  // offset: 0x8
        nMenuKeyConfig::KeyCustomManagers* mBaseKeyCustomManagers;  // offset: 0x10
    };
}  // namespace nMenuKeyConfig

namespace nMenuKeyConfig {
    class KeyCustomManagers
    {
        friend class nMenuKeyConfig::CategoryListItems;
        friend class nMenuKeyConfig::KeyListItems;
    public:
        KeyCustomManagers();
        ~KeyCustomManagers();
        void init();
        void init(const nMenuKeyConfig::KeyCustomManagers& source);
        void release();
        void apply(u32 categoryNo, const nMenuKeyConfig::KeyCustomManagers& source, u32 sourceCategoryNo);
        void apply(u32 categoryNo, const nMenuKeyConfig::KeyCustomManagers& source);
        void apply(const nMenuKeyConfig::KeyCustomManagers& source);
        bool isExistChange(bool isCheckName) const;
        bool isExistChange(u32 categoryNo, bool isCheckName) const;
        bool isExistChange(const nMenuKeyConfig::KeyCustomManagers* source, bool isCheckName) const;
        bool isExistChange(u32 categoryNo, const nMenuKeyConfig::KeyCustomManagers* source, bool isCheckName) const;
        bool isExistOverlap() const;
        bool isExistOverlap(u32 categoryNo) const;
        void setBlank(u32 categoryNo, nKeyCustom::KB_CUSTOM keyCustom);
        void restore(u32 categoryNo, nKeyCustom::KB_CUSTOM keyCustom);
        void setDefault(u32 categoryNo, nKeyCustom::KB_CUSTOM keyCustom);
        cKeyCustomManager* getManager(u32 categoryNo) const;
        cKeyCustom* getData(u32 categoryNo, nKeyCustom::KB_CUSTOM keyCustom) const;
        MT_CTSTR getName(u32 categoryNo) const;
        void setName(u32 categoryNo, MT_CTSTR name);
    private:
        cKeyCustomManager* mKeyCustomManagers[3];  // offset: 0x0
    };
}  // namespace nMenuKeyConfig

namespace nMenuKeyConfig {
    class KeyListItems : public nGUIKeyConfig::cKeyListItems
    {
    public:
        KeyListItems(nMenuKeyConfig::KeyCustomManagers& keyCustomManagers, const rGUIMessage* resMsgGroup, const rGUIMessage* resMsgDetail, const rKeyConfigTextTable* resTextTable);
        virtual ~KeyListItems() {}
        virtual MT_CTSTR getGroupName(s32 groupId) const;  // vtable slot 2
        virtual u32 getItemNum(u32 categoryListIndex) const;  // vtable slot 3
        virtual s32 getGroupId(u32 itemIndex, u32 categoryListIndex) const;  // vtable slot 4
        virtual s32 getSerialNumber(u32 itemIndex, u32 categoryListIndex) const;  // vtable slot 5
        virtual nGUIKeyConfig::Key getKey(u32 itemIndex, u32 categoryListIndex) const;  // vtable slot 6
        virtual MT_CTSTR getDetail(u32 itemIndex, u32 categoryListIndex) const;  // vtable slot 7
        virtual nGUIKeyConfig::KEY_STATE getState(u32 itemIndex, u32 categoryListIndex) const;  // vtable slot 8
        virtual s32 getOverlapSerialNumber(u32 itemIndex, u32 categoryListIndex) const;  // vtable slot 9
        virtual u32 getOption(u32 itemIndex, u32 categoryListIndex) const;  // vtable slot 10
        const nKeyConfigTextTable::cKeyText* getKeyText(u32 itemIndex) const;
        nKeyCustom::KB_CUSTOM getKeyCustom(u32 itemIndex) const;
        cKeyCustom* getKeyCustomData(u32 itemIndex, u32 categoryListIndex) const;
    private:
        nMenuKeyConfig::KeyCustomManagers& mKeyCustomManagers;  // offset: 0x8
        const rGUIMessage* mResMsgGroup;  // offset: 0x10
        const rGUIMessage* mResMsgDetail;  // offset: 0x18
        const rKeyConfigTextTable* mResTextTable;  // offset: 0x20
    };
}  // namespace nMenuKeyConfig

// Included after the classes: the generic bodies below need these complete.
#include "cKeyCustom.h"
#include "rKeyConfigTextTable.h"

inline nMenuKeyConfig::CategoryListItems::CategoryListItems(nMenuKeyConfig::KeyCustomManagers& keyCustomManagers, nMenuKeyConfig::KeyCustomManagers* baseKeyCustomManagers) : mKeyCustomManagers(keyCustomManagers), mBaseKeyCustomManagers(baseKeyCustomManagers) {
}

inline cKeyCustom* nMenuKeyConfig::KeyCustomManagers::getData(u32 categoryNo, nKeyCustom::KB_CUSTOM keyCustom) const {
    // unproven
    cKeyCustom* key_custom_data = nullptr;
    cKeyCustomManager* const key_custom_manager = getManager(categoryNo);
    if (key_custom_manager != nullptr) {
        key_custom_data = key_custom_manager->getData(keyCustom);
    }
    return key_custom_data;
}

inline nMenuKeyConfig::KeyListItems::KeyListItems(nMenuKeyConfig::KeyCustomManagers& keyCustomManagers, const rGUIMessage* resMsgGroup, const rGUIMessage* resMsgDetail, const rKeyConfigTextTable* resTextTable) : mKeyCustomManagers(keyCustomManagers), mResMsgGroup(resMsgGroup), mResMsgDetail(resMsgDetail), mResTextTable(resTextTable) {
}

inline const nKeyConfigTextTable::cKeyText* nMenuKeyConfig::KeyListItems::getKeyText(u32 itemIndex) const {
    // unproven
    const nKeyConfigTextTable::cKeyText* key_text = nullptr;
    if (mResTextTable != nullptr) {
        key_text = mResTextTable->getSortedData(itemIndex);
    }
    return key_text;
}
