// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cEquipData.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cItemParam.h"
#include "cpDDMrlMgr.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rHumanEnemyEquip.h"
#include "rItemList.h"
#include "sEnemyManager.h"
#include "sItemManager.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

alignas(4) unsigned char cEquipData_mEquipTbl_bytes[60] __asm__("_ZN10cEquipData9mEquipTblE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00};

alignas(1) unsigned char cEquipData_mCostumeDisableSlotTbl_bytes[15] __asm__("_ZN10cEquipData22mCostumeDisableSlotTblE") = {0x00, 0x00, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char cEquipData_mEquipWepTbl_bytes[8] __asm__("_ZN10cEquipData12mEquipWepTblE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00};

alignas(4) unsigned char cEquipData_mEquipArmorTbl_bytes[52] __asm__("_ZN10cEquipData14mEquipArmorTblE") = {0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00};

MtObject* nEquipDataJewelry::cJewelryData::MyDTI::newInstance() const {
    return new (16u) ::nEquipDataJewelry::cJewelryData;
}

MtObject* nEquipAbilityInfo::cEquipAbilityData::MyDTI::newInstance() const {
    return new (16u) ::nEquipAbilityInfo::cEquipAbilityData;
}

MtObject* cEquipData::MyDTI::newInstance() const {
    return new (16u) cEquipData;
}

void* cEquipData::operator new(size_t sz, u32 align) {
    return cEquipData::getAllocator()->memAlloc(sz, align, cEquipData::DTI.getID());
}

cEquipData::cEquipData() {
    init();
}

void cEquipData::init() {
    for (u8 type = 0; type < nCharacterData::EQUIP_TYPE_NUM; type++) {
        for (u8 index = 0; index < 15; index++) {
            u32 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
            mEquip[type][cateIdx].init(0);
            mEquipOld[cateIdx] = 0;
            mColorOld[cateIdx] = 0;
        }
    }
    for (u8 preset = 0; preset < 10; preset++) {
        for (u8 type = 0; type < nCharacterData::EQUIP_TYPE_NUM; type++) {
            for (u8 index = 0; index < 15; index++) {
                u32 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
                mPreset[preset][type][cateIdx] = 0;
            }
        }
    }
    for (u8 index = 0; index < 15; index++) {
        u32 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
        mIsEquipCondition[cateIdx] = false;
    }
    mPresetMax = 10;
    mPresetNum = 1;
    mEquipOpt = 0;
    mEquipOptOld = 0;
    mJewelrySlotNum = 1;
    memset(mArrowEquip, 0, sizeof(mArrowEquip));
    mStAttack = 0;
    mStMagicAttack = 0;
    mStPowerRev = 0;
    mStShieldStagger = 0;
    mStDefense = 0;
    mStMagicDefense = 0;
    mStDurability = 0;
    mStChanceNum = 0;
    memset(mStVsEm, 0, sizeof(mStVsEm));
    mStMaxHpRev = 0;
    mStMaxStRev = 0;
    memset(mKindParamU16, 0, sizeof(mKindParamU16));
    memset(mKindParamS16, 0, sizeof(mKindParamS16));
    memset(mKindParamU8, 0, sizeof(mKindParamU8));
    memset(mKindParamS8, 0, sizeof(mKindParamS8));
    mStWeight = 0;
    mAwakeParam = 0;
    mMainWepPhysical = 3;
    mSubWepPhysical = 3;
    mMainWepElement = 1;
    mMainWepElementOld = 1;
    mSubWepElement = 1;
    mSubWepElementOld = 1;
    mIsAbilityUse = true;
    for (u32 i = 0; i < 5; i++) {
        mAbilityData[i].setID(0);
        mAbilityData[i].setLv(0);
    }
    mAbilityNum = 0;
}

cEquipData::~cEquipData() {
}

__attribute__((weak)) void cEquipData::createProperty(MtPropertyList& s) {
    DDON_STUB("cEquipData::createProperty")
    /* stub */
}

u32 cEquipData::convEquipCateToIndex(nCharacterData::EQUIP_SLOT_TYPE category) {
    for (u32 index = 0; index < 15; index++) {
        if (mEquipTbl[index] == category) {
            return index;
        }
    }
    return 0;
}

u32 cEquipData::getEquipCategoryNum() {
    return 15;
}

u32 cEquipData::convEquipCateWepToIndex(nCharacterData::EQUIP_SLOT_TYPE category) {
    for (u32 index = 0; index < 2; index++) {
        if (mEquipWepTbl[index] == category) {
            return index;
        }
    }
    return 0;
}

nCharacterData::EQUIP_SLOT_TYPE cEquipData::convEquipCateToSlotType(nCharacterData::EQUIP_CATEGORY equip_category) {
    switch (static_cast<unsigned int>(equip_category - 1)) {
        case 0:
        {
            return nCharacterData::EQUIP_SLOT_WEAPON_TOP;
        }
        case 1:
        {
            return nCharacterData::EQUIP_SLOT_WEP_SUB;
        }
        case 2:
        {
            return nCharacterData::EQUIP_SLOT_WEP_END;
        }
        case 3:
        {
            return nCharacterData::EQUIP_SLOT_ARMOR_BODY;
        }
        case 4:
        {
            return nCharacterData::EQUIP_SLOT_WEAR_BODY;
        }
        case 5:
        {
            return nCharacterData::EQUIP_SLOT_ARMOR_ARM;
        }
        case 6:
        {
            return nCharacterData::EQUIP_SLOT_ARMOR_LEG;
        }
        case 7:
        {
            return nCharacterData::EQUIP_SLOT_WEAR_LEG;
        }
        case 8:
        {
            return nCharacterData::EQUIP_SLOT_ACCESSORY;
        }
        case 9:
        {
            return nCharacterData::EQUIP_SLOT_JEWELRY1;
        }
        case 10:
        {
            return nCharacterData::EQUIP_SLOT_LANTERN;
        }
        default:
        {
            return nCharacterData::EQUIP_SLOT_TYPE_START;
        }
    }
}

nCharacterData::EQUIP_CATEGORY cEquipData::convSlotTypeToEquipCate(nCharacterData::EQUIP_SLOT_TYPE slot_type) {
    switch (static_cast<unsigned int>(slot_type - 1)) {
        case 0:
        {
            return nCharacterData::EQUIP_CATEGORY_WEP_MAIN;
        }
        case 1:
        {
            return nCharacterData::EQUIP_CATEGORY_WEP_SUB;
        }
        case 2:
        {
            return nCharacterData::EQUIP_CATEGORY_ARMOR_HELM;
        }
        case 3:
        {
            return nCharacterData::EQUIP_CATEGORY_ARMOR_BODY;
        }
        case 4:
        {
            return nCharacterData::EQUIP_CATEGORY_WEAR_BODY;
        }
        case 5:
        {
            return nCharacterData::EQUIP_CATEGORY_ARMOR_ARM;
        }
        case 6:
        {
            return nCharacterData::EQUIP_CATEGORY_ARMOR_LEG;
        }
        case 7:
        {
            return nCharacterData::EQUIP_CATEGORY_WEAR_LEG;
        }
        case 8:
        {
            return nCharacterData::EQUIP_CATEGORY_ACCESSORY;
        }
        case 9:
        {
            return nCharacterData::EQUIP_CATEGORY_JEWELRY;
        }
        case 10:
        {
            return nCharacterData::EQUIP_CATEGORY_JEWELRY;
        }
        case 11:
        {
            return nCharacterData::EQUIP_CATEGORY_JEWELRY;
        }
        case 12:
        {
            return nCharacterData::EQUIP_CATEGORY_JEWELRY;
        }
        case 13:
        {
            return nCharacterData::EQUIP_CATEGORY_JEWELRY;
        }
        case 14:
        {
            return nCharacterData::EQUIP_CATEGORY_LANTERN;
        }
        default:
        {
            return nCharacterData::EQUIP_CATEGORY_TOP;
        }
    }
}

bool cEquipData::isWepCategory(nCharacterData::EQUIP_SLOT_TYPE category) {
    for (u32 index = 0; index < 2; index++) {
        if (mEquipWepTbl[index] == category) {
            return true;
        }
    }
    return false;
}

u32 cEquipData::convEquipCateArmorToIndex(nCharacterData::EQUIP_SLOT_TYPE category) {
    for (u32 index = 0; index < 13; index++) {
        if (mEquipArmorTbl[index] == category) {
            return index;
        }
    }
    return 0;
}

bool cEquipData::isArmorCategory(nCharacterData::EQUIP_SLOT_TYPE category) {
    for (u32 index = 0; index < 13; index++) {
        if (mEquipArmorTbl[index] == category) {
            return true;
        }
    }
    return false;
}

nCharacterData::EQUIP_SLOT_TYPE cEquipData::convIndexToEquipCate(u32 index) {
    if (index <= 14u) {
        return cEquipData::mEquipTbl[index];
    } else {
        return nCharacterData::EQUIP_SLOT_WEAPON_TOP;
    }
}

__attribute__((weak)) void cEquipData::setEquipFromCharacterData(const nCharacterData::stEquipData& src) {
    DDON_STUB("cEquipData::setEquipFromCharacterData")
    /* stub */
}

void cEquipData::setArrowEquip(nCharacterData::ARROW_EQUIP index, u32 id) {
    if (index == nCharacterData::ARROW_EQUIP_NONE) {
        return;
    }
    mArrowEquip[index - 1] = id;
}

void cEquipData::setEquipVisual(bool flag) {
    if (!flag) {
        mEquipOpt = mEquipOpt & 254;
    } else {
        mEquipOpt = mEquipOpt | 1;
    }
}

void cEquipData::setHelmVisualOff(bool flag) {
    if (!flag) {
        mEquipOpt = mEquipOpt & 253;
    } else {
        mEquipOpt = mEquipOpt | 2;
    }
}

void cEquipData::setLanternVisualOff(bool flag) {
    if (!flag) {
        mEquipOpt = mEquipOpt & 251;
    } else {
        mEquipOpt = mEquipOpt | 4;
    }
}

__attribute__((weak)) void cEquipData::calcStatus() {
    DDON_STUB("cEquipData::calcStatus")
    /* stub */
}

void cEquipData::retEquipToCharacterData(nCharacterData::stEquipData& dst) const {
    for (u8 type = 0; type < nCharacterData::EQUIP_TYPE_NUM; type++) {
        for (u8 index = 0; index < 15; index++) {
            dst.setEquip(mEquipTbl[index], getEquip(mEquipTbl[index], type, true), type);
        }
    }
    for (u8 preset = 0; preset < 10; preset++) {
        for (u8 type = 0; type < nCharacterData::EQUIP_TYPE_NUM; type++) {
            for (u8 index = 0; index < 15; index++) {
                dst.setPreset(preset, mEquipTbl[index], getEquip(mEquipTbl[index], type, true), type);
            }
        }
    }
    for (u32 index = 0; index < 15; index++) {
        u8 category = mEquipTbl[index];
        for (u32 no = 0; no < 4; no++) {
            const cItemParam* pItemParam = getEquipParam(category, 0, true);
            const cCraftParam* pCraftParam = pItemParam->getCraftParam();
            u32 elementNo = pCraftParam->getElementItemNo(no);
            dst.setElementParam(category, elementNo, no, 0);
        }
    }
    for (u32 index = 0; index < 15; index++) {
        const cItemParam* pItemParam = getEquipParam(mEquipTbl[index], 0, true);
        const cCraftParam* pCraftParam = pItemParam->getCraftParam();
        u32 craftParam = pCraftParam->getPlusParam();
        dst.setCraftParam(mEquipTbl[index], craftParam, 0);
    }
    for (u8 type = 0; type < nCharacterData::EQUIP_TYPE_NUM; type++) {
        for (u32 index = 0; index < 15; index++) {
            u8 category = mEquipTbl[index];
            const cItemParam* pItemParam = getEquipParam(category, type, true);
            u8 colorNo = pItemParam->getColorNo();
            dst.setColor(category, colorNo, type);
        }
    }
    dst.setPresetMax(getPresetMax());
    dst.setPresetNum(getPresetNum());
    dst.setEquipVisual(checkEquipVisual());
}

u16 cEquipData::getEquip(u8 category, u8 type, bool isMarge) const {
    switch (category) {
    case nCharacterData::EQUIP_SLOT_JOB_ITEM_A:
        if (type == 0) {
            return getArrowEquip(nCharacterData::ARROW_EQUIP_1);
        }
        return 0;
    case nCharacterData::EQUIP_SLOT_JOB_ITEM_B:
        if (type == 0) {
            return getArrowEquip(nCharacterData::ARROW_EQUIP_2);
        }
        return 0;
    }
    u32 cateIdx = convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category));
    u32 itemNo = 0;
    u8 tmpType = 0;
    if (type == 1) {
        if (isMarge) {
            if (checkEquipVisual()) {
                if (mEquip[1][cateIdx].getItemNo() != 0) {
                    tmpType = 1;
                } else if (category != nCharacterData::EQUIP_SLOT_WEP_MAIN && category != nCharacterData::EQUIP_SLOT_WEP_SUB && category != nCharacterData::EQUIP_SLOT_LANTERN) {
                    if (category == nCharacterData::EQUIP_SLOT_ARMOR_BODY) {
                        if (isCostume(nCharacterData::EQUIP_TYPE_PERFORMANCE) && isEquipVisualExceptArmor()) {
                            tmpType = 1;
                        }
                    } else if (isCostume(nCharacterData::EQUIP_TYPE_VISUAL)) {
                        tmpType = 1;
                    }
                }
            }
        } else {
            tmpType = 1;
        }
    }
    itemNo = mEquip[tmpType][cateIdx].getItemNo();
    return itemNo;
}

const cItemParam* cEquipData::getEquipParam(u8 category, u8 type, bool isMarge) const {
    switch (category) {
    case nCharacterData::EQUIP_SLOT_JOB_ITEM_A:
    case nCharacterData::EQUIP_SLOT_JOB_ITEM_B:
        return nullptr;
    }
    u32 cateIdx = convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category));
    u32 itemNo = 0;
    u8 tmpType = 0;
    if (type == nCharacterData::EQUIP_TYPE_VISUAL) {
        if (isMarge) {
            if (checkEquipVisual()) {
                itemNo = mEquip[nCharacterData::EQUIP_TYPE_VISUAL][cateIdx].getItemNo();
                if (itemNo != 0) {
                    tmpType = nCharacterData::EQUIP_TYPE_VISUAL;
                } else if (category != nCharacterData::EQUIP_SLOT_WEP_MAIN && category != nCharacterData::EQUIP_SLOT_WEP_SUB && category != nCharacterData::EQUIP_SLOT_LANTERN) {
                    if (category == nCharacterData::EQUIP_SLOT_ARMOR_BODY) {
                        if (isCostume(nCharacterData::EQUIP_TYPE_PERFORMANCE) && isEquipVisualExceptArmor()) {
                            tmpType = nCharacterData::EQUIP_TYPE_VISUAL;
                        }
                    } else if (isCostume(nCharacterData::EQUIP_TYPE_VISUAL)) {
                        tmpType = nCharacterData::EQUIP_TYPE_VISUAL;
                    }
                }
            }
        } else {
            tmpType = nCharacterData::EQUIP_TYPE_VISUAL;
        }
    }
    return &mEquip[tmpType][cateIdx];
}

bool cEquipData::checkEquipVisual() const {
    return static_cast<bool>(mEquipOpt & 1);
}

bool cEquipData::isEquipChangeAll(u8 type, bool isMarge) {
    for (u8 index = 0; index < 15; index++) {
        if (isEquipChange(type, mEquipTbl[index], isMarge)) {
            return true;
        }
    }
    if (mEquipOpt != mEquipOptOld) {
        return true;
    }
    if (mMainWepElement != mMainWepElementOld) {
        return true;
    }
    if (mSubWepElement != mSubWepElementOld) {
        return true;
    }
    return false;
}

bool cEquipData::isEquipChange(u8 type, u32 category, bool isMarge) {
    u32 cateIdx = convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category));
    u32 itemNo;
    u32 colorNo = 0;
    if (type == nCharacterData::EQUIP_TYPE_VISUAL) {
        if (isMarge) {
            if (checkEquipVisual()) {
                itemNo = mEquip[nCharacterData::EQUIP_TYPE_VISUAL][cateIdx].getItemNo();
                colorNo = mEquip[nCharacterData::EQUIP_TYPE_VISUAL][cateIdx].getColorNo();
                if (itemNo == 0) {
                    if (!isCostume(nCharacterData::EQUIP_TYPE_VISUAL)) {
                        bool isArmorMarge = true;
                        if (category == nCharacterData::EQUIP_SLOT_ARMOR_BODY) {
                            if (isCostume(nCharacterData::EQUIP_TYPE_PERFORMANCE)) {
                                if (isEquipVisualExceptArmor()) {
                                    isArmorMarge = false;
                                }
                            }
                        }
                        if (isArmorMarge) {
                            itemNo = mEquip[nCharacterData::EQUIP_TYPE_PERFORMANCE][cateIdx].getItemNo();
                            colorNo = mEquip[nCharacterData::EQUIP_TYPE_PERFORMANCE][cateIdx].getColorNo();
                        }
                    } else {
                        switch (category) {
                        case nCharacterData::EQUIP_SLOT_WEP_MAIN:
                        case nCharacterData::EQUIP_SLOT_WEP_SUB:
                        case nCharacterData::EQUIP_SLOT_LANTERN:
                            itemNo = mEquip[nCharacterData::EQUIP_TYPE_PERFORMANCE][cateIdx].getItemNo();
                            colorNo = mEquip[nCharacterData::EQUIP_TYPE_PERFORMANCE][cateIdx].getColorNo();
                            break;
                        }
                    }
                }
            } else {
                itemNo = mEquip[nCharacterData::EQUIP_TYPE_PERFORMANCE][cateIdx].getItemNo();
                colorNo = mEquip[nCharacterData::EQUIP_TYPE_PERFORMANCE][cateIdx].getColorNo();
            }
        } else {
            itemNo = mEquip[nCharacterData::EQUIP_TYPE_VISUAL][cateIdx].getItemNo();
            colorNo = mEquip[nCharacterData::EQUIP_TYPE_VISUAL][cateIdx].getColorNo();
        }
    } else {
        itemNo = mEquip[type][cateIdx].getItemNo();
        colorNo = mEquip[type][cateIdx].getColorNo();
    }
    if (category == nCharacterData::EQUIP_SLOT_WEP_MAIN || category == nCharacterData::EQUIP_SLOT_WEP_SUB) {
        if (itemNo == mEquipOld[cateIdx] && colorNo == mColorOld[cateIdx]) {
            if (category == nCharacterData::EQUIP_SLOT_WEP_MAIN) {
                if (mMainWepElement == mMainWepElementOld) {
                    return false;
                }
            } else {
                if (mSubWepElement == mSubWepElementOld) {
                    return false;
                }
            }
        }
    } else {
        if (itemNo == mEquipOld[cateIdx] && colorNo == mColorOld[cateIdx]) {
            return false;
        }
    }
    return true;
}

void cEquipData::condisionInit() {
    for (u8 index = 0; index < 15; index++) {
        u32 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
        mEquipOld[cateIdx] = 0;
        mColorOld[cateIdx] = 0;
    }
    mEquipOptOld = 0;
    mMainWepElementOld = 1;
    mSubWepElementOld = 1;
}

void cEquipData::condisionReset(u8 type, bool isMarge) {
    for (u8 index = 0; index < 15; index++) {
        u32 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
        u32 itemNo;
        u32 colorNo = 0;
        if (type == 1) {
            if (isMarge) {
                if (checkEquipVisual()) {
                    itemNo = mEquip[1][cateIdx].getItemNo();
                    colorNo = mEquip[1][cateIdx].getColorNo();
                    if (itemNo == 0) {
                        if (isCostume(nCharacterData::EQUIP_TYPE_VISUAL)) {
                            if (index == 0 || index == 1 || index == 14) {
                                itemNo = mEquip[0][cateIdx].getItemNo();
                                colorNo = mEquip[0][cateIdx].getColorNo();
                            }
                        } else {
                            bool isArmorMarge = true;
                            if (index == 5) {
                                if (isCostume(nCharacterData::EQUIP_TYPE_PERFORMANCE)) {
                                    if (isEquipVisualExceptArmor()) {
                                        isArmorMarge = false;
                                    }
                                }
                            }
                            if (isArmorMarge) {
                                itemNo = mEquip[0][cateIdx].getItemNo();
                                colorNo = mEquip[0][cateIdx].getColorNo();
                            }
                        }
                    }
                } else {
                    itemNo = mEquip[0][cateIdx].getItemNo();
                    colorNo = mEquip[0][cateIdx].getColorNo();
                }
            } else {
                itemNo = mEquip[1][cateIdx].getItemNo();
                colorNo = mEquip[1][cateIdx].getColorNo();
            }
        } else {
            itemNo = mEquip[type][cateIdx].getItemNo();
            colorNo = mEquip[type][cateIdx].getColorNo();
        }
        mEquipOld[cateIdx] = itemNo;
        mColorOld[cateIdx] = colorNo;
    }
    mEquipOptOld = mEquipOpt;
    mMainWepElementOld = mMainWepElement;
    mSubWepElementOld = mSubWepElement;
}

void cEquipData::setEquip(u8 category, u8 type, const cItemParam* pItem) {
    if (pItem == nullptr) {
        return;
    }
    switch (category) {
    case nCharacterData::EQUIP_SLOT_JOB_ITEM_A:
        setArrowEquip(nCharacterData::ARROW_EQUIP_1, pItem->getItemNo());
        break;
    case nCharacterData::EQUIP_SLOT_JOB_ITEM_B:
        setArrowEquip(nCharacterData::ARROW_EQUIP_2, pItem->getItemNo());
        break;
    default:
        if (checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category)) && type < nCharacterData::EQUIP_TYPE_NUM) {
            mEquip[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))].copyParam(pItem);
            if (type == nCharacterData::EQUIP_TYPE_PERFORMANCE && !pItem->isFlag(nCharacterData::FLAG_IS_NOT_CALC)) {
                calcStatus();
            }
        }
        break;
    }
}

void cEquipData::setEquipNoItemParam(u8 category, u8 type, u32 id) {
    if (id == 0) {
        return;
    }
    cItemParam item;
    item.setFlag(nCharacterData::FLAG_IS_NOT_CALC);
    item.setItemNo(id);
    item.setItemNum(1);
    item.setItemLocalNum(1);
    setEquip(category, type, &item);
}

void cEquipData::calcWeightDownElement(rItemList::rParam* pElementParam) {
}

void cEquipData::calcSpredSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[10] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[10];
}

void cEquipData::calcFreezeSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[11] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[11];
}

void cEquipData::calcShockSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[12] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[12];
}

void cEquipData::calcCrossSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[13] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[13];
}

void cEquipData::calcBlindSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[3] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[3];
}

void cEquipData::calcAttackUpElement(rItemList::rParam* pElementParam) {
    mStAttack = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStAttack;
}

void cEquipData::calcMagicAttackUpElement(rItemList::rParam* pElementParam) {
    mStMagicAttack = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStMagicAttack;
}

void cEquipData::calcPowerRevUpElement(rItemList::rParam* pElementParam) {
    mStPowerRev = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStPowerRev;
}

void cEquipData::calcStanSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[23] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[23];
}

void cEquipData::calcPoisonSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[0] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[0];
}

void cEquipData::calcSlowSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[1] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[1];
}

void cEquipData::calcSleepSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[4] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[4];
}

void cEquipData::calcWaterSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[5] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[5];
}

void cEquipData::calcOilSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[2] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[2];
}

void cEquipData::calcSealSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[6] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[6];
}

void cEquipData::calcSoftBodySavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[7] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[7];
}

void cEquipData::calcStoneSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[8] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[8];
}

void cEquipData::calcGoldSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[9] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[9];
}

void cEquipData::calcFallFireSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[14] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[14];
}

void cEquipData::calcFallIceSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[15] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[15];
}

void cEquipData::calcFallThunderSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[16] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[16];
}

void cEquipData::calcFallSaintSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[17] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[17];
}

void cEquipData::calcFallBlindSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[18] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[18];
}

void cEquipData::calcFallAttackSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[19] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[19];
}

void cEquipData::calcFallDefSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[20] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[20];
}

void cEquipData::calcFallMagicSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[21] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[21];
}

void cEquipData::calcFallMagicDefSavUpElement(rItemList::rParam* pElementParam) {
    mKindParamU16[22] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[22];
}

void cEquipData::calcDefenceUpElement(rItemList::rParam* pElementParam) {
    mStDefense = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStDefense;
}

void cEquipData::calcMagicDefenseUpElement(rItemList::rParam* pElementParam) {
    mStMagicDefense = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStMagicDefense;
}

void cEquipData::calcDurabilityUpElement(rItemList::rParam* pElementParam) {
    mStDurability = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStDurability;
}

void cEquipData::calcSpiritUpElement(rItemList::rParam* pElementParam) {
    mKindParamU8[0] = static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamU8[0]);
}

void cEquipData::calcHPUpElement(rItemList::rParam* pElementParam) {
    mStMaxHpRev = static_cast<unsigned short>(pElementParam->getKindParam() + mStMaxHpRev);
}

void cEquipData::calcSTUpElement(rItemList::rParam* pElementParam) {
    mStMaxStRev = static_cast<unsigned short>(pElementParam->getKindParam() + mStMaxStRev);
}

void cEquipData::calcShinRyokuRevUpElement(rItemList::rParam* pElementParam) {
}

void cEquipData::calcFireEleDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS16[0] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[0];
}

void cEquipData::calcIceEleDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS16[1] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[1];
}

void cEquipData::calcThunderEleDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS16[2] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[2];
}

void cEquipData::calcSaintEleDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS16[3] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[3];
}

void cEquipData::calcDarkEleDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS16[4] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[4];
}

void cEquipData::calcSpredDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[10] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[10]));
}

void cEquipData::calcFreezeDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[11] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[11]));
}

void cEquipData::calcShockDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[12] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[12]));
}

void cEquipData::calcCrossDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[13] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[13]));
}

void cEquipData::calcBlindDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[3] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[3]));
}

void cEquipData::calcPoisonDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[0] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[0]));
}

void cEquipData::calcSlowDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[1] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[1]));
}

void cEquipData::calcSleepDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[4] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[4]));
}

void cEquipData::calcStanDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[14] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[14]));
}

void cEquipData::calcWaterDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[5] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[5]));
}

void cEquipData::calcOilDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[2] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[2]));
}

void cEquipData::calcSealDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[6] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[6]));
}

void cEquipData::calcCurseDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[15] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[15]));
}

void cEquipData::calcSoftBodyDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[7] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[7]));
}

void cEquipData::calcStoneDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[8] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[8]));
}

void cEquipData::calcGoldDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[9] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[9]));
}

void cEquipData::calcFallFireDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[16] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[16]));
}

void cEquipData::calcFallIceDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[17] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[17]));
}

void cEquipData::calcFallThunderDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[18] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[18]));
}

void cEquipData::calcFallSaintDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[19] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[19]));
}

void cEquipData::calcFallBlindDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[20] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[20]));
}

void cEquipData::calcFallAttackDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[21] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[21]));
}

void cEquipData::calcFallDefenceDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[22] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[22]));
}

void cEquipData::calcFallMagicAttackDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[23] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[23]));
}

void cEquipData::calcFallMagicDefenceDefUpElement(rItemList::rParam* pElementParam) {
    mKindParamS8[24] = static_cast<short>(static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamS8[24]));
}

void cEquipData::calcVsEm00UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[1] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[1];
}

void cEquipData::calcVsEm01UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[2] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[2];
}

void cEquipData::calcVsEm02UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[3] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[3];
}

void cEquipData::calcVsEm03UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[4] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[4];
}

void cEquipData::calcVsEm04UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[5] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[5];
}

void cEquipData::calcVsEm05UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[6] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[6];
}

void cEquipData::calcVsEm06UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[7] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[7];
}

void cEquipData::calcVsEm07UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[8] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[8];
}

void cEquipData::calcVsEm08UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[9] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[9];
}

void cEquipData::calcVsEm09UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[10] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[10];
}

void cEquipData::calcVsEm10UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[11] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[11];
}

void cEquipData::calcVsEm11UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[12] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[12];
}

void cEquipData::calcVsEm12UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[13] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[13];
}

void cEquipData::calcVsEm13UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[14] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[14];
}

void cEquipData::calcVsEm14UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[15] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[15];
}

void cEquipData::calcColorElement(rItemList::rParam* pElementParam) {
}

void cEquipData::calcDashStUpElement(rItemList::rParam* pElementParam) {
    mAwakeParam = mAwakeParam | 1;
}

void cEquipData::calcJumpUpElement(rItemList::rParam* pElementParam) {
    mAwakeParam = mAwakeParam | 2;
}

void cEquipData::calcClimeSpdUpElement(rItemList::rParam* pElementParam) {
    mAwakeParam = mAwakeParam | 4;
}

void cEquipData::calcAwakeningWeightLightryElement(rItemList::rParam* pElementParam) {
    mAwakeParam = mAwakeParam | 8;
}

void cEquipData::calcLowLvExpUpElement(rItemList::rParam* pElementParam) {
}

void cEquipData::calcAbilityElement(rItemList::rParam* pElementParam) {
    if (mAbilityNum < 5) {
        bool isAdd = true;
        for (u32 i = 0; i < mAbilityNum; i++) {
            if (mAbilityData[i].getID() == pElementParam->mParam.mAbilityAssignment.mAbilityNo) {
                isAdd = false;
                if (mAbilityData[i].getLv() < static_cast<u8>(pElementParam->mParam.mAbilityAssignment.mLv)) {
                    mAbilityData[i].setID(pElementParam->mParam.mAbilityAssignment.mAbilityNo);
                    mAbilityData[i].setLv(static_cast<u8>(pElementParam->mParam.mAbilityAssignment.mLv));
                    break;
                }
            }
        }
        if (isAdd) {
            mAbilityData[mAbilityNum].setID(pElementParam->mParam.mAbilityAssignment.mAbilityNo);
            mAbilityData[mAbilityNum].setLv(static_cast<u8>(pElementParam->mParam.mAbilityAssignment.mLv));
            mAbilityNum++;
        }
    }
}

void cEquipData::calcVsEm15UpElement(rItemList::rParam* pElementParam) {
    mStVsEm[16] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[16];
}

__attribute__((weak)) u32 cEquipData::calcCrestElement(u32* pParam, u32* pType, u32 wepElement) {
    DDON_STUB("cEquipData::calcCrestElement")
    return {};
}

void cEquipData::setHumanEnemyEquip(u32 presetId, u32 seed) {
    const cHumanEnemyEquip* pData = sEnemyManager::getInstance()->getHumanEnemyEquipData(presetId);
    if (pData == nullptr) {
        return;
    }
    setEquipNoItemParam(static_cast<u8>(1), static_cast<u8>(0), pData->mMainWeaponId);
    setEquipNoItemParam(static_cast<u8>(2), static_cast<u8>(0), pData->mSubWeaponId);
    setEquipNoItemParam(static_cast<u8>(5), static_cast<u8>(0), pData->mWearTopId);
    setEquipNoItemParam(static_cast<u8>(8), static_cast<u8>(0), pData->mWearBottomId);
    setEquipNoItemParam(static_cast<u8>(3), static_cast<u8>(0), pData->mHeadId);
    setEquipNoItemParam(static_cast<u8>(4), static_cast<u8>(0), pData->mArmorId);
    setEquipNoItemParam(static_cast<u8>(6), static_cast<u8>(0), pData->mHandId);
    setEquipNoItemParam(static_cast<u8>(7), static_cast<u8>(0), pData->mLegId);
    setEquipNoItemParam(static_cast<u8>(9), static_cast<u8>(0), pData->mAccessoryId);
    setEquipNoItemParam(static_cast<u8>(10), static_cast<u8>(0), pData->mJewelry);
}

void cEquipData::copyEquipData(cEquipData* pSrc) {
    if (pSrc == nullptr) {
        return;
    }
    for (u8 i = 0; i < 2; i++) {
        for (u8 j = 0; j < 15; j++) {
            mEquip[i][j].copyParam(&pSrc->mEquip[i][j]);
        }
    }
    memcpy(mPreset, pSrc->mPreset, sizeof(mPreset));
    mPresetMax = pSrc->mPresetMax;
    mPresetNum = pSrc->mPresetNum;
    mEquipOpt = pSrc->mEquipOpt;
    mJewelrySlotNum = pSrc->mJewelrySlotNum;
    for (u8 i = 0; i < 2; i++) {
        mArrowEquip[i] = pSrc->mArrowEquip[i];
    }
    calcStatus();
}

bool cEquipData::checkHelmVisualOff() const {
    return static_cast<bool>(static_cast<unsigned long>(mEquipOpt & 2) >> 1);
}

bool cEquipData::checkHelmVisualChange() {
    if ((mEquipOptOld & 2) != 0) {
        if ((mEquipOpt & 2) == 0) {
            return true;
        } else {
            return false;
        }
    } else {
        if ((mEquipOpt & 2) == 0) {
            return false;
        } else {
            return true;
        }
    }
}

bool cEquipData::checkLanternVisualOff() const {
    return static_cast<bool>(static_cast<unsigned long>(mEquipOpt & 4) >> 2);
}

bool cEquipData::checkLanternVisualChange() {
    if ((mEquipOptOld & 4) != 0) {
        if ((mEquipOpt & 4) == 0) {
            return true;
        } else {
            return false;
        }
    } else {
        if ((mEquipOpt & 4) == 0) {
            return false;
        } else {
            return true;
        }
    }
}

bool cEquipData::isLanternEquip() {
    if (mEquip[0][14].cItemParam::getItemParamConst() != nullptr) {
        return mEquip[0][14].cItemParam::getItemParamConst()->getEquipCategory() == 11;
    } else {
        return false;
    }
}

void cEquipData::attachCraftEnchantElement(uDDOModel* pTarget, bool isMain) {
    u32 Elem = isMain ? getMainWepElement() : getSubWepElement();
    u32 SetMaterialType = 0;
    if (Elem >= 2) {
        if (pTarget->mpDDMrlMgr == nullptr) {
            return;
        }
        SetMaterialType = Elem + 11;
    }
    pTarget->mpDDMrlMgr->setDefaultMaterialMode(SetMaterialType);
    pTarget->mpDDMrlMgr->resetMaterialMode();
}

__attribute__((weak)) u32 cEquipData::getItemRankAverage() const {
    DDON_STUB("cEquipData::getItemRankAverage")
    return {};
}

u32 cEquipData::getMainWeaponItemRank() const {
    const rItemList::rItemParam* pMainWepParam = sItemManager::getInstance()->getItemParam(*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 16));
    if (pMainWepParam != nullptr) {
        return pMainWepParam->mRank;
    } else {
        return 1;
    }
}

void cEquipData::getItemAbilityData(MtTypedArray<nEquipAbilityInfo::cEquipAbilityData>& list) {
    for (u32 i = 0; i < mAbilityNum; i++) {
        list.add(&mAbilityData[i]);
    }
}

void cEquipData::getJewelryKindNum(MtTypedArray<nEquipDataJewelry::cJewelryData>& list) const {
    static const u8 slot[5] = {nCharacterData::EQUIP_SLOT_JEWELRY1, nCharacterData::EQUIP_SLOT_JEWELRY2, nCharacterData::EQUIP_SLOT_JEWELRY3, nCharacterData::EQUIP_SLOT_JEWELRY4, nCharacterData::EQUIP_SLOT_JEWELRY5};
    static const u8 category[4] = {1, 4, 3, 2};
    u32 num[4];
    for (u32 i = 0; i < 4; i++) {
        num[i] = 0;
    }
    for (u32 i = 0; i < 5; i++) {
        const rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(getEquip(slot[i], 0, false));
        if (pItemParam != nullptr) {
            rItemList::rItemParam::EQUIP_SUB_CATEGORY subCategory = pItemParam->getEquipSubCategory();
            switch (subCategory) {
            case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_COMMON:
            case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_RING:
            case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_BRACELET:
            case rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_PIERCE:
                num[subCategory - 1]++;
                break;
            case rItemList::rItemParam::EQUIP_SUB_CATEGORY_NONE:
                num[0]++;
                break;
            default:
                break;
            }
        }
    }
    for (u8 i = 0; i < 4; i++) {
        if (num[category[i] - 1] != 0) {
            nEquipDataJewelry::cJewelryData* pData = new (16) nEquipDataJewelry::cJewelryData(num[category[i] - 1], static_cast<rItemList::rItemParam::EQUIP_SUB_CATEGORY>(category[i]));
            if (pData != nullptr) {
                list.add(pData);
            }
        }
    }
}

const MtDTI& cEquipData::getDTI() const {
    return cEquipData::DTI;
}

const MtDTI& nEquipDataJewelry::cJewelryData::getDTI() const {
    return nEquipDataJewelry::cJewelryData::DTI;
}

const MtDTI& nEquipAbilityInfo::cEquipAbilityData::getDTI() const {
    return nEquipAbilityInfo::cEquipAbilityData::DTI;
}

cEquipData& cEquipData::operator=(const cEquipData& source) {
    for (u8 i = 0; i < 2; i++) {
        for (u8 j = 0; j < 15; j++) {
            mEquip[i][j].copyParam(&source.mEquip[i][j]);
        }
    }
    memcpy(mPreset, source.mPreset, sizeof(mPreset));
    mPresetMax = source.mPresetMax;
    mPresetNum = source.mPresetNum;
    mEquipOpt = source.mEquipOpt;
    mJewelrySlotNum = source.mJewelrySlotNum;
    for (u8 i = 0; i < 2; i++) {
        mArrowEquip[i] = source.mArrowEquip[i];
    }
    calcStatus();
    return *this;
}

inline nEquipDataJewelry::cJewelryData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nEquipDataJewelry::cJewelryData::MyDTI nEquipDataJewelry::cJewelryData::DTI("nEquipDataJewelry::cJewelryData", &::MtObject::DTI, 16ul, 0u, 0u);

inline nEquipAbilityInfo::cEquipAbilityData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nEquipAbilityInfo::cEquipAbilityData::MyDTI nEquipAbilityInfo::cEquipAbilityData::DTI("nEquipAbilityInfo::cEquipAbilityData", &::MtObject::DTI, 16ul, 0u, 0u);

inline cEquipData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEquipData::MyDTI cEquipData::DTI("cEquipData", &::MtObject::DTI, 4712ul, 0u, 0u);

template MtTypedArray<rItemList::rEquipParamS8>::~MtTypedArray();

