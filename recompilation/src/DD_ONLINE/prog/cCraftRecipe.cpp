// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCraftCapPass.h"
#include "rCraftRecipe.h"
#include "rItemList.h"
#include "sCraftManager.h"
#include "sItemManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

alignas(4) unsigned char cCraftRecipe_mCategoryTbl_bytes[36] __asm__("_ZN12cCraftRecipe12mCategoryTblE") = {0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char cCraftRecipe_mEquipCategoryTbl_bytes[36] __asm__("_ZN12cCraftRecipe17mEquipCategoryTblE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00};

MtObject* cCraftRecipe::cCraftRecipeList::MyDTI::newInstance() const {
    return new (16u) cCraftRecipe::cCraftRecipeList;
}

MtObject* cCraftRecipe::MyDTI::newInstance() const {
    return new (16u) cCraftRecipe;
}

cCraftRecipe::~cCraftRecipe() {
    for (u32 i = 0; i < CREATE_CRAFT_ITEM_CATEGORY_NUM; i++) {
        mRecipeList[i].deleteAll(true);
    }
}

void cCraftRecipe::createProperty(MtPropertyList& s) {
}

MtUI* cCraftRecipe::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cCraftRecipe::clearRecipeList() {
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

u32 cCraftRecipe::convCategoryToIndex(rItemList::ITEM_CATEGORY category) {
    for (u32 index = 0; index < 9; index++) {
        if (mCategoryTbl[index] == category) {
            return index;
        }
    }
    return 0;
}

rItemList::ITEM_CATEGORY cCraftRecipe::convIndexToCategory(u32 index) {
    if (index <= 4u) {
        return cCraftRecipe::mCategoryTbl[index];
    } else {
        return rItemList::CATEGORY_USE_ITEM;
    }
}

__attribute__((weak)) u32 cCraftRecipe::getCategoryNum() {
    DDON_STUB("cCraftRecipe::getCategoryNum")
    return {};
}

u32 cCraftRecipe::convEquipCategoryToIndex(nCharacterData::EQUIP_CATEGORY category) {
    for (u32 index = 0; index < 9; index++) {
        if (mEquipCategoryTbl[index] == category) {
            return index;
        }
    }
    return 0;
}

nCharacterData::EQUIP_CATEGORY cCraftRecipe::convIndexToEquipCategory(u32 index) {
    if (index <= 8u) {
        return cCraftRecipe::mEquipCategoryTbl[index];
    } else {
        return nCharacterData::EQUIP_CATEGORY_WEP_MAIN;
    }
}

u32 cCraftRecipe::getEquipCategoryNum() {
    return 9;
}

rCraftRecipe::cCraftRecipe* cCraftRecipe::getCapRecipeFromLimit(rCraftCapPass* pRes, u32 rankLimit) {
    if (pRes == nullptr) {
        return nullptr;
    }
    for (u32 i = 0; i < pRes->getDataNum(); i++) {
        cCraftCapPassData* pData = pRes->getData(i);
        if (pData == nullptr || pData->mStartLv != rankLimit) {
            continue;
        }
        u32 category = 0;
        while (category < 0x1b) {
            category++;
            sCraftManager::cCraftRecipeControl* pControl =
                sCraftManager::getInstance()->getCraftRecipeCtrl(
                    sCraftManager::RECIPE_TYPE_CREATE,
                    static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(category));
            if (pControl != nullptr) {
                rCraftRecipe::cCraftRecipe* pRecipe =
                    pControl->getRecipeDataToRecipeId(pData->getRecipeId());
                if (pRecipe != nullptr) {
                    return pRecipe;
                }
            }
        }
    }
    return nullptr;
}

rCraftRecipe::cCraftRecipe* cCraftRecipe::getCapRecipeFromCapLv(rCraftCapPass* pRes, u32 capLv) {
    if (pRes == nullptr) {
        return nullptr;
    }
    for (u32 i = 0; i < pRes->getDataNum(); i++) {
        cCraftCapPassData* pData = pRes->getData(i);
        if (pData != nullptr && pData->mLvCap == capLv) {
            for (u32 category = 0; category < 0x1b; category++) {
                sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(
                    sCraftManager::RECIPE_TYPE_CREATE,
                    static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(category + 1));
                if (pControl != nullptr) {
                    rCraftRecipe::cCraftRecipe* pRecipe = pControl->getRecipeDataToRecipeId(pData->getRecipeId());
                    if (pRecipe != nullptr) {
                        return pRecipe;
                    }
                }
            }
        }
    }
    return nullptr;
}

__attribute__((weak)) void cCraftRecipe::createRecipeListCategory(u32 rankCap, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
    DDON_STUB("cCraftRecipe::createRecipeListCategory")
    /* stub */
}

void cCraftRecipe::createRecipeList(u32 rankCap, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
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

bool cCraftRecipe::sortByCategory(const cCraftRecipe::cCraftRecipeList* src, const cCraftRecipe::cCraftRecipeList* dst, u32 param) {
    u32 priSrc = src->getCategoryNo();
    u32 priDst = dst->getCategoryNo();
    if (param == INC_DIR) {
        if (priSrc > priDst) {
            return true;
        } else if (priSrc == priDst) {
            if (sortByPrio(src, dst, param)) {
                return true;
            }
        }
    } else {
        if (priSrc < priDst) {
            return true;
        } else if (priSrc == priDst) {
            if (sortByPrio(src, dst, param)) {
                return true;
            }
        }
    }
    return false;
}

void cCraftRecipe::clearUpGradeList() {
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

void cCraftRecipe::createUpGradeListCategory(nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, bool isEffect) {
    sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_UPGRADE, category);
    if (pControl == nullptr) {
        return;
    }
    MtTypedArray<rCraftRecipe::cCraftRecipe>* pList = pControl->getMasterRecipeList();
    for (u32 i = 0; i != pList->length(); i++) {
        if (i >= pList->length()) {
            break;
        }
        rCraftRecipe::cCraftRecipe* pRecipe = pList->at(i);
        if (pRecipe == nullptr) {
            continue;
        }
        u32 itemId = pRecipe->getItemId();
        rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(itemId);
        if (pItemParam == nullptr) {
            continue;
        }
        CommonU32Vec storageList;
        storageList.setAutoDelete(true);
        sItemManager::getInstance()->getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE_CRAFT, storageList);
        for (u32 j = 0; j < storageList.length(); j++) {
            nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(storageList.at(j)->m_unvalue);
            if (!isEffect) {
                if (storageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE ||
                    storageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01) {
                    continue;
                }
            }
            if (!sItemManager::getInstance()->isInGameLimitBagType(storageType, sItemManager::LIMIT_TYPE_OUT)) {
                continue;
            }
            sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(storageType);
            if (pBag == nullptr) {
                continue;
            }
            u32 listNum = 0;
            while (pBag->searchItemToSetStartIndex(itemId, &listNum)) {
                cItemParam* pItemSlot = pBag->getItemParam(listNum);
                if (pItemSlot != nullptr) {
                    cCraftRecipeList* pList = new (16u) cCraftRecipeList();
                    pList->setRecipeId(pRecipe->getRecipeId());
                    pList->setSortNo(pItemParam->getSortNo());
                    pList->setUID(pItemSlot->getUID());
                    pList->setBagType(storageType);
                    if (pItemParam->getItemCategory() == rItemList::CATEGORY_ARMS) {
                        pList->setQuality(pItemSlot->getCraftPlusParam());
                        pList->setElementNum(pItemSlot->getElementEquipNum());
                        pList->setEquipPoint(pItemSlot->getEquipPoint());
                        pList->setColorSortNo(pItemSlot->getColorSortNo());
                        if (pItemParam->isWeapon()) {
                            pList->setCategoryNo(0);
                        } else {
                            pList->setCategoryNo(1);
                        }
                    }
                    u32 index = convEquipCategoryToIndex(static_cast<nCharacterData::EQUIP_CATEGORY>(pItemParam->getEquipCategory()));
                    mRecipeList[index].add(pList);
                }
                listNum++;
            }
        }
    }
}

void cCraftRecipe::createUpGradeList(nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, bool isEffect) {
    clearUpGradeList();
    if (category == nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NONE) {
        createUpGradeListAll(isEffect);
    } else {
        createUpGradeListCategory(category, isEffect);
    }
    struct stSort {
        static bool sort(const cCraftRecipeList* pLeft, const cCraftRecipeList* pRight, u32 param) {
            if (pLeft->getSortNo() != pRight->getSortNo()) {
                return pLeft->getSortNo() > pRight->getSortNo();
            }
            if (pLeft->getQuality() != pRight->getQuality()) {
                return pLeft->getQuality() > pRight->getQuality();
            }
            if (pLeft->getElementNum() != pRight->getElementNum()) {
                return pLeft->getElementNum() > pRight->getElementNum();
            }
            if (pLeft->getEquipPoint() != pRight->getEquipPoint()) {
                return pLeft->getEquipPoint() > pRight->getEquipPoint();
            }
            if (pLeft->getColorSortNo() != pRight->getColorSortNo()) {
                return pLeft->getColorSortNo() > pRight->getColorSortNo();
            }
            return strcmp(pLeft->getUID(), pRight->getUID()) > 0;
        }
    };
    for (u32 i = 0; i < 9; i++) {
        mRecipeList[i].sort(stSort::sort, 0);
    }
}

u32 cCraftRecipe::getItemCategoyNum(rItemList::ITEM_CATEGORY category) {
    u32 index = convCategoryToIndex(category);
    if (index < 5) {
        return mRecipeList[index].length();
    }
    return 0;
}

u32 cCraftRecipe::getEquipItemCategoyNum(nCharacterData::EQUIP_CATEGORY category) {
    u32 index = convEquipCategoryToIndex(category);
    if (index < CREATE_CRAFT_ITEM_CATEGORY_NUM) {
        return mRecipeList[index].length();
    }
    return 0;
}

rCraftRecipe::cCraftRecipe* cCraftRecipe::getRecipeList(u32 itemCate, u32 index) {
    switch (mRecipeType) {
    case RECIPE_TYPE_CREATE:
        return getCreateRecipeList(itemCate, index);
    case RECIPE_TYPE_UPGRADE: {
        if (index >= mRecipeList[itemCate].length()) {
            return nullptr;
        }
        cCraftRecipeList* pList = mRecipeList[itemCate].at(index);
        rCraftRecipe::cCraftRecipe* pRecipe = nullptr;
        for (u32 category = 0; category < nCraft::CRAFT_RECIPE_CATEGORY_TYPE_COSTUME; category++) {
            sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_UPGRADE, static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(category + 1));
            pRecipe = pControl->getRecipeDataToRecipeId(pList->getRecipeId());
            if (pRecipe != nullptr) {
                return pRecipe;
            }
        }
        return nullptr;
    }
    }
    return nullptr;
}

rCraftRecipe::cCraftRecipe* cCraftRecipe::getCreateRecipeList(u32 itemCate, u32 index) {
    static const nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE weapon_tbl[22] = {
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_SWORD,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_SHIELD,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_BOW,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_WAND,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_SHIELD_L,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_MACE,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_DAGGER,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_WAND_DX,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_BOW_MG,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_GSWORD,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_GUN,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEP_LANCE,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_HELM,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_BODY,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_ARM,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_LEG,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEAR_BODY,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_WEAR_LEG,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_OVER_WEAR,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_JEWELRY,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_LANTERN,
        nCraft::CRAFT_RECIPE_CATEGORY_TYPE_COSTUME,
    };
    if (index >= mRecipeList[itemCate].length()) {
        return nullptr;
    }
    rCraftRecipe::cCraftRecipe* pRecipe = nullptr;
    cCraftRecipeList* pList = mRecipeList[itemCate].at(index);
    rItemList::ITEM_CATEGORY itemCategory = convIndexToCategory(itemCate);
    switch (itemCategory) {
    case rItemList::CATEGORY_USE_ITEM: {
        sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_CREATE, nCraft::CRAFT_RECIPE_CATEGORY_TYPE_USE);
        pRecipe = pControl->getRecipeDataToRecipeId(pList->getRecipeId());
        break;
    }
    case rItemList::CATEGORY_MATERIAL_ITEM: {
        sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_CREATE, nCraft::CRAFT_RECIPE_CATEGORY_TYPE_MATERIAL);
        pRecipe = pControl->getRecipeDataToRecipeId(pList->getRecipeId());
        break;
    }
    case rItemList::CATEGORY_JOB_ITEM: {
        sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_CREATE, nCraft::CRAFT_RECIPE_CATEGORY_TYPE_JOB);
        pRecipe = pControl->getRecipeDataToRecipeId(pList->getRecipeId());
        break;
    }
    case rItemList::CATEGORY_FURNITURE: {
        sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_CREATE, nCraft::CRAFT_RECIPE_CATEGORY_TYPE_FURNITURE);
        pRecipe = pControl->getRecipeDataToRecipeId(pList->getRecipeId());
        break;
    }
    default:
        for (u32 idx = 0; idx < 22; idx++) {
            sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_CREATE, weapon_tbl[idx]);
            pRecipe = pControl->getRecipeDataToRecipeId(pList->getRecipeId());
            if (pRecipe != nullptr) {
                break;
            }
        }
        break;
    }
    if (pRecipe == nullptr) {
        sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_CREATE, nCraft::CRAFT_RECIPE_CATEGORY_TYPE_LIMIT_BREAK);
        pRecipe = pControl->getRecipeDataToRecipeId(pList->getRecipeId());
    }
    return pRecipe;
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

u32 cCraftRecipe::getRecipeIndex(u32 itemCate, u32 recipeId) {
    if (itemCate <= 8u) {
        if (mRecipeList[itemCate].mLength == 0) {
            return 0;
        }
    } else {
        return 0;
    }
    u32 i = 0;
    do {
        cCraftRecipeList* pList = static_cast<cCraftRecipeList*>(mRecipeList[itemCate].mpArray[i]);
        if (pList != nullptr) {
            if (pList->mRecipeId == recipeId) {
                return i;
            }
        }
        i += 1u;
    } while (i < mRecipeList[itemCate].mLength);
    return 0;
}

rCraftRecipe::cCraftRecipe* cCraftRecipe::getRecipeList(u32 recipeId) {
    switch (mRecipeType) {
    case RECIPE_TYPE_CREATE: {
        rCraftRecipe::cCraftRecipe* pRecipe = nullptr;
        for (u32 category = 0; category < nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NUM; category++) {
            sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_CREATE, static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(category + 1));
            pRecipe = pControl->getRecipeDataToRecipeId(recipeId);
            if (pRecipe != nullptr) {
                return pRecipe;
            }
        }
        return nullptr;
    }
    case RECIPE_TYPE_UPGRADE: {
        rCraftRecipe::cCraftRecipe* pRecipe = nullptr;
        for (u32 category = 0; category < nCraft::CRAFT_RECIPE_CATEGORY_TYPE_NUM; category++) {
            sCraftManager::cCraftRecipeControl* pControl = sCraftManager::getInstance()->getCraftRecipeCtrl(sCraftManager::RECIPE_TYPE_UPGRADE, static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(category + 1));
            pRecipe = pControl->getRecipeDataToRecipeId(recipeId);
            if (pRecipe != nullptr) {
                return pRecipe;
            }
        }
        return nullptr;
    }
    }
    return nullptr;
}

MT_CTSTR cCraftRecipe::getSelectUID(u32 category, u32 index) {
    if (index < mRecipeList[category].mLength) {
        cCraftRecipeList* pList = static_cast<cCraftRecipeList*>(mRecipeList[category].mpArray[index]);
        return pList->mUID.ptr();
    } else {
        return "";
    }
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

const MtDTI& cCraftRecipe::getDTI() const {
    return cCraftRecipe::DTI;
}

const MtDTI& cCraftRecipe::cCraftRecipeList::getDTI() const {
    return cCraftRecipe::cCraftRecipeList::DTI;
}

inline cCraftRecipe::cCraftRecipeList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCraftRecipe::cCraftRecipeList::MyDTI cCraftRecipe::cCraftRecipeList::DTI("cCraftRecipe::cCraftRecipeList", &::MtObject::DTI, 56ul, 0u, 0u);

inline cCraftRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCraftRecipe::MyDTI cCraftRecipe::DTI("cCraftRecipe", &::MtObject::DTI, 304ul, 0u, 0u);

template MtTypedArray<cCraftRecipe::cCraftRecipeList>::~MtTypedArray();

