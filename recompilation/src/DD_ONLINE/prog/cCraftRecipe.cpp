// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCraftRecipe.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Craft.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cItemParam.h"
#include "nCharacterData.h"
#include "rCraftCapPass.h"
#include "rCraftRecipe.h"
#include "rItemList.h"
#include "sCraftManager.h"
#include "sItemManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCraftRecipe::getDTI() const {
    return cCraftRecipe::DTI;
}

cCraftRecipe::cCraftRecipe() {
    DDON_STUB("cCraftRecipe::cCraftRecipe")
    /* stub */
}

__attribute__((noinline)) cCraftRecipe::~cCraftRecipe() {
    DDON_STUB("cCraftRecipe::~cCraftRecipe")
    /* stub */
}

__attribute__((weak)) void cCraftRecipe::createProperty(MtPropertyList& s) {
}

MtUI* cCraftRecipe::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

u32 cCraftRecipe::convCategoryToIndex(rItemList::ITEM_CATEGORY category) {
    // Approximate from the ELF
    u32 index = 0;
    const rItemList::ITEM_CATEGORY* p2 = cCraftRecipe::mCategoryTbl;
    do {
        if ((*p2) == category) {
            return index;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 8u);
    return 0;
}

rItemList::ITEM_CATEGORY cCraftRecipe::convIndexToCategory(u32 index) {
    if (index <= 4u) {
        return cCraftRecipe::mCategoryTbl[index];
    } else {
        return rItemList::CATEGORY_USE_ITEM;
    }
}

u32 cCraftRecipe::convEquipCategoryToIndex(nCharacterData::EQUIP_CATEGORY category) {
    // Approximate from the ELF
    u32 index = 0;
    const nCharacterData::EQUIP_CATEGORY* p2 = cCraftRecipe::mEquipCategoryTbl;
    do {
        if ((*p2) == category) {
            return index;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 8u);
    return 0;
}

nCharacterData::EQUIP_CATEGORY cCraftRecipe::convIndexToEquipCategory(u32 index) {
    if (index <= 8u) {
        return cCraftRecipe::mEquipCategoryTbl[index];
    } else {
        return nCharacterData::EQUIP_CATEGORY_WEP_MAIN;
    }
}

__attribute__((weak)) rCraftRecipe::cCraftRecipe* cCraftRecipe::getCapRecipeFromLimit(rCraftCapPass* pRes, u32 rankLimit) {
    DDON_STUB("cCraftRecipe::getCapRecipeFromLimit")
    return nullptr;
}

__attribute__((weak)) rCraftRecipe::cCraftRecipe* cCraftRecipe::getCapRecipeFromCapLv(rCraftCapPass* pRes, u32 capLv) {
    DDON_STUB("cCraftRecipe::getCapRecipeFromCapLv")
    return nullptr;
}

void cCraftRecipe::clearRecipeList() {
    // Approximate from the ELF
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mRecipeList[i].mLength != 0) {
            v1_0 = mRecipeList[i].mLength;
            i1_7 = 0;
            for (;;) {
                if (mRecipeList[i].mpArray[i1_7] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mRecipeList[i].mpArray[i1_7];
                    v2_0 = mRecipeList[i].mLength;
                }
                if ((i1_7 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mRecipeList[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecipeList[i].mpArray));
        }
        mRecipeList[i].mpArray = nullptr;
        mRecipeList[i].mBufsiz = 0;
        mRecipeList[i].mLength = 0;
        if ((i + 1u) != 9) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

void cCraftRecipe::createRecipeList(u32 rankCap, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
    // Approximate from the ELF
    unsigned int i0_10 = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mRecipeList[i0_10].mLength != 0) {
            v1_0 = mRecipeList[i0_10].mLength;
            i1_7 = 0;
            for (;;) {
                if (mRecipeList[i0_10].mpArray[i1_7] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mRecipeList[i0_10].mpArray[i1_7];
                    v2_0 = mRecipeList[i0_10].mLength;
                }
                if ((i1_7 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mRecipeList[i0_10].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecipeList[i0_10].mpArray));
        }
        mRecipeList[i0_10].mpArray = nullptr;
        mRecipeList[i0_10].mBufsiz = 0;
        mRecipeList[i0_10].mLength = 0;
        if ((i0_10 + 1u) != 9) {
            i0_10 = i0_10 + 1u;
        } else {
            break;
        }
    }
    if (category != nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NONE) {
        createRecipeListCategory(rankCap, category);
    } else {
        for (unsigned int i6_3 = 1; i6_3 != 28; i6_3 += 1u) {
            createRecipeListCategory(rankCap, static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(i6_3));
        }
    }
    if (mRecipeList[0].mLength != 0) {
        mRecipeList[0].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
    }
    if (mRecipeList[1].mLength != 0) {
        mRecipeList[1].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
    }
    if (mRecipeList[2].mLength != 0) {
        mRecipeList[2].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
    }
    if (mRecipeList[3].mLength != 0) {
        mRecipeList[3].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
    }
    if (mRecipeList[4].mLength != 0) {
        mRecipeList[4].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
    }
    if (mRecipeList[5].mLength != 0) {
        mRecipeList[5].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
    }
    if (mRecipeList[6].mLength != 0) {
        mRecipeList[6].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
    }
    if (mRecipeList[7].mLength != 0) {
        mRecipeList[7].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
    }
    if (mRecipeList[8].mLength != 0) {
        mRecipeList[8].MtArray::sort(static_cast<MtObject*>(this), reinterpret_cast<bool(MtObject::*)(const MtObject*, const MtObject*, u32)>(&::cCraftRecipe::sortByCategory), 1u);
        return;
    }
}

void cCraftRecipe::clearUpGradeList() {
    // Approximate from the ELF
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mRecipeList[i].mLength != 0) {
            v1_0 = mRecipeList[i].mLength;
            i1_7 = 0;
            for (;;) {
                if (mRecipeList[i].mpArray[i1_7] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mRecipeList[i].mpArray[i1_7];
                    v2_0 = mRecipeList[i].mLength;
                }
                if ((i1_7 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mRecipeList[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecipeList[i].mpArray));
        }
        mRecipeList[i].mpArray = nullptr;
        mRecipeList[i].mBufsiz = 0;
        mRecipeList[i].mLength = 0;
        if ((i + 1u) != 9) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

__attribute__((weak)) void cCraftRecipe::createUpGradeList(nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, bool isEffect) {
    DDON_STUB("cCraftRecipe::createUpGradeList")
    /* stub */
}

__attribute__((weak)) bool cCraftRecipe::sortByCategory(const cCraftRecipe::cCraftRecipeList* src, const cCraftRecipe::cCraftRecipeList* dst, u32 param) {
    DDON_STUB("cCraftRecipe::sortByCategory")
    return {};
}

__attribute__((weak)) u32 cCraftRecipe::getCategoryNum() {
    DDON_STUB("cCraftRecipe::getCategoryNum")
    return {};
}

u32 cCraftRecipe::getItemCategoyNum(rItemList::ITEM_CATEGORY category) {
    // Approximate from the ELF
    const rItemList::ITEM_CATEGORY* p0_0 = cCraftRecipe::mCategoryTbl;
    unsigned int i0_1 = 0;
    u32 index;
    for (;;) {
        if ((*p0_0) == category) {
            if (i0_1 > 4u) {
                return 0;
            } else {
                index = i0_1;
                break;
            }
        } else {
            if ((i0_1 + 1u) <= 8u) {
                p0_0 += 1;
                i0_1 += 1u;
            } else {
                index = 0;
                break;
            }
        }
    }
    return mRecipeList[index].mLength;
}

u32 cCraftRecipe::getEquipCategoryNum() {
    return 9;
}

u32 cCraftRecipe::getEquipItemCategoyNum(nCharacterData::EQUIP_CATEGORY category) {
    // Approximate from the ELF
    const nCharacterData::EQUIP_CATEGORY* p0_0 = cCraftRecipe::mEquipCategoryTbl;
    unsigned int i0_1 = 0;
    u32 index;
    for (;;) {
        if ((*p0_0) == category) {
            if (i0_1 > 8u) {
                return 0;
            } else {
                index = i0_1;
                break;
            }
        } else {
            if ((i0_1 + 1u) <= 8u) {
                p0_0 += 1;
                i0_1 += 1u;
            } else {
                index = 0;
                break;
            }
        }
    }
    return mRecipeList[index].mLength;
}

rCraftRecipe::cCraftRecipe* cCraftRecipe::getRecipeList(u32 itemCate, u32 index) {
    // Approximate from the ELF
    rCraftRecipe::cCraftRecipe* v2_0;
    if (mRecipeType != RECIPE_TYPE_UPGRADE) {
        if (mRecipeType == RECIPE_TYPE_CREATE) {
            return getCreateRecipeList(itemCate, index);
        } else {
            v2_0 = nullptr;
        }
    } else {
        if (index >= mRecipeList[itemCate].mLength) {
            v2_0 = nullptr;
        } else {
            MtObject* v0_8 = mRecipeList[itemCate].mpArray[index];
            unsigned int i0_3 = 1;
            rCraftRecipe::cCraftRecipe* v1_0;
            for (;;) {
                if ((i0_3 - 1u) > 21u) {
                    v2_0 = nullptr;
                    return v2_0;
                } else {
                    v1_0 = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_UPGRADE, static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(i0_3))->getRecipeDataToRecipeId(static_cast<cCraftRecipe::cCraftRecipeList*>(v0_8)->getRecipeId());
                    if (v1_0 == nullptr) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            v2_0 = v1_0;
        }
    }
    return v2_0;
}

u32 cCraftRecipe::getRecipeId(u32 itemCate, u32 index) {
    if (index < mRecipeList[itemCate].mLength) {
        return static_cast<cCraftRecipe::cCraftRecipeList*>(mRecipeList[itemCate].mpArray[index])->getRecipeId();
    } else {
        return 0;
    }
}

u32 cCraftRecipe::getRecipeType(u32 itemCate, u32 index) {
    if (index < mRecipeList[itemCate].mLength) {
        return static_cast<cCraftRecipe::cCraftRecipeList*>(mRecipeList[itemCate].mpArray[index])->getType();
    } else {
        return 0;
    }
}

__attribute__((weak)) rCraftRecipe::cCraftRecipe* cCraftRecipe::getRecipeList(u32 recipeId) {
    DDON_STUB("cCraftRecipe::getRecipeList")
    return nullptr;
}

u32 cCraftRecipe::getRecipeIndex(u32 itemCate, u32 recipeId) {
    // Approximate from the ELF
    if (itemCate <= 8u) {
        if (mRecipeList[itemCate].mLength == 0) {
            return 0;
        }
    } else {
        return 0;
    }
    u32 i = 0;
    do {
        if (mRecipeList[itemCate].mpArray[i] != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mRecipeList[itemCate].mpArray[i]) + 8)) == recipeId) {
                return i;
            }
        }
        i += 1u;
    } while (i < mRecipeList[itemCate].mLength);
    return 0;
}

__attribute__((weak)) MT_CTSTR cCraftRecipe::getSelectUID(u32 category, u32 index) {
    DDON_STUB("cCraftRecipe::getSelectUID")
    return {};
}

u32 cCraftRecipe::getSelectItemBagType(u32 category, u32 index) {
    if (index < mRecipeList[category].mLength) {
        return static_cast<cCraftRecipe::cCraftRecipeList*>(mRecipeList[category].mpArray[index])->getBagType();
    } else {
        return 7;
    }
}

__attribute__((weak)) bool cCraftRecipe::isCreate(u32 recipeId, bool isEffect) {
    DDON_STUB("cCraftRecipe::isCreate")
    return {};
}

__attribute__((weak)) rCraftRecipe::cCraftRecipe* cCraftRecipe::getCreateRecipeList(u32 itemCate, u32 index) {
    DDON_STUB("cCraftRecipe::getCreateRecipeList")
    return nullptr;
}

__attribute__((weak)) void cCraftRecipe::createRecipeListCategory(u32 rankCap, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
    DDON_STUB("cCraftRecipe::createRecipeListCategory")
    /* stub */
}

__attribute__((weak)) void cCraftRecipe::createUpGradeListCategory(nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, bool isEffect) {
    DDON_STUB("cCraftRecipe::createUpGradeListCategory")
    /* stub */
}

inline cCraftRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCraftRecipe::MyDTI cCraftRecipe::DTI("cCraftRecipe", &::MtObject::DTI, 304ul, 0u, 0u);

alignas(4) unsigned char cCraftRecipe_mCategoryTbl_bytes[36] __asm__("_ZN12cCraftRecipe12mCategoryTblE") = {0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char cCraftRecipe_mEquipCategoryTbl_bytes[36] __asm__("_ZN12cCraftRecipe17mEquipCategoryTblE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00};

__attribute__((weak)) MtObject* cCraftRecipe::MyDTI::newInstance() const {
    DDON_STUB("cCraftRecipe::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cCraftRecipe::cCraftRecipeList::getDTI() const {
    return cCraftRecipe::cCraftRecipeList::DTI;
}

cCraftRecipe::cCraftRecipeList::~cCraftRecipeList() {
    DDON_STUB("cCraftRecipe::cCraftRecipeList::~cCraftRecipeList")
    /* stub */
}

inline cCraftRecipe::cCraftRecipeList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCraftRecipe::cCraftRecipeList::MyDTI cCraftRecipe::cCraftRecipeList::DTI("cCraftRecipe::cCraftRecipeList", &::MtObject::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* cCraftRecipe::cCraftRecipeList::MyDTI::newInstance() const {
    DDON_STUB("cCraftRecipe::cCraftRecipeList::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<cCraftRecipe::cCraftRecipeList>::~MtTypedArray();

