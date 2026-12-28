// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nCharacterData.h"
#include "cItemParam.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nCharacterData::stEquipData::setDefaultData() {
    for (u8 type = 0; type < EQUIP_TYPE_NUM; type++) {
        for (u8 index = 0; index < 15; index++) {
            u8 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
            mEquip[type][cateIdx] = 0;
        }
    }
    for (u8 preset = 0; preset < 10; preset++) {
        for (u8 type = 0; type < EQUIP_TYPE_NUM; type++) {
            for (u8 index = 0; index < 15; index++) {
                u8 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
                mPreset[preset][type][cateIdx] = 0;
            }
        }
    }
    for (u8 type = 0; type < EQUIP_TYPE_NUM; type++) {
        for (u32 index = 0; index < 15; index++) {
            for (u32 no = 0; no < 4; no++) {
                u8 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
                mElementParam[type][cateIdx][no] = 0;
            }
        }
    }
    for (u8 type = 0; type < EQUIP_TYPE_NUM; type++) {
        for (u32 index = 0; index < 15; index++) {
            u8 cateIdx = convEquipCateToIndex(mEquipTbl[index]);
            mCraftParam[type][cateIdx] = 0;
        }
    }
    mJobEquip[0] = 0;
    mJobEquip[1] = 0;
    for (u8 type = 0; type < EQUIP_TYPE_NUM; type++) {
        for (u32 index = 0; index < 15; index++) {
            mExp[type][index] = 0;
        }
    }
    for (u8 type = 0; type < EQUIP_TYPE_NUM; type++) {
        for (u32 index = 0; index < 15; index++) {
            mColorNo[type][index] = 0;
        }
    }
    mPresetMax = 10;
    mPresetNum = 1;
    mIsEquipVisual = false;
    mIsHelmVisualOff = false;
    mIsLanternVisualOff = false;
    mJewelrySlotNum = 1;
}

void nCharacterData::stEquipData::copyData(const nCharacterData::stEquipData& src) {
    for (u32 type = 0; type < 2; ++type) {
        for (u32 index = 0; index < 15; ++index) {
            mEquip[type][index] = src.mEquip[type][index];
        }
    }
    for (u32 preset = 0; preset < 10; ++preset) {
        for (u32 type = 0; type < 2; ++type) {
            for (u32 index = 0; index < 15; ++index) {
                mPreset[preset][type][index] = src.mPreset[preset][type][index];
            }
        }
    }
    for (u32 type = 0; type < 2; ++type) {
        for (u32 index = 0; index < 15; ++index) {
            for (u32 no = 0; no < 4; ++no) {
                mElementParam[type][index][no] = src.mElementParam[type][index][no];
            }
        }
    }
    for (u32 type = 0; type < 2; ++type) {
        for (u32 index = 0; index < 15; ++index) {
            mCraftParam[type][index] = src.mCraftParam[type][index];
        }
    }
    for (u32 type = 0; type < 2; ++type) {
        for (u32 index = 0; index < 15; ++index) {
            mColorNo[type][index] = src.mColorNo[type][index];
        }
    }
    for (u32 index = 0; index < 2; ++index) {
        mJobEquip[index] = src.mJobEquip[index];
    }
    mPresetMax = src.mPresetMax;
    mPresetNum = src.mPresetNum;
    mIsEquipVisual = src.mIsEquipVisual;
    mIsHelmVisualOff = src.mIsHelmVisualOff;
    mIsLanternVisualOff = src.mIsLanternVisualOff;
    mJewelrySlotNum = src.mJewelrySlotNum;
}

bool nCharacterData::stEquipData::checkEquipCategory(nCharacterData::EQUIP_SLOT_TYPE category) const {
    for (u32 index = 0; index < 15; index++) {
        if (mEquipTbl[index] == category) {
            return true;
        }
    }
    return false;
}

void nCharacterData::stEquipData::setEquipToItemParam(u8 category, cItemParam* pItemParam, u8 type) {
    u32 itemNo = 0;
    if (pItemParam) {
        itemNo = pItemParam->getItemNo();
    }
    setEquip(category, itemNo, type);
    if (type != 0) {
        return;
    }
    cCraftParam* pCraftParam = nullptr;
    u32 plus = 0;
    u32 color = 0;
    if (pItemParam) {
        color = pItemParam->getColorNo();
        pCraftParam = pItemParam->getCraftParam();
        plus = pCraftParam->mCraftPlusParam;
    }
    for (u32 no = 0; no < 4; no++) {
        u32 itemNo = 0;
        if (pCraftParam) {
            itemNo = pCraftParam->getElementItemNo(no);
        }
        setElementParam(category, itemNo, no, 0);
    }
    setCraftParam(category, plus, 0);
    setColor(category, color, type);
}

void nCharacterData::stEquipData::setEquip(u8 category, u32 item, const u8 type) {
    if (type > 1) {
        return;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return;
    }
    u32& itemRef = mEquip[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
    itemRef = item;
    if (type == 0) {
        if (!checkEquipVisual()) {
            mEquip[1][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))] = 0;
        }
    }
}

void nCharacterData::stEquipData::setElementParam(u8 category, u32 item, u8 no, const u8 type) {
    if (no > 3) {
        return;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return;
    }
    u32& itemRef = mElementParam[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))][no];
    itemRef = item;
}

void nCharacterData::stEquipData::setCraftParam(u8 category, u32 param, const u8 type) {
    u32 t0 = 0;
    while (stEquipData::mEquipTbl[t0] != category) {
        if (++t0 > 14) {
            return;
        }
    }
    u8 index = 0;
    for (u32 t1 = 0; t1 <= 14; t1++) {
        if (stEquipData::mEquipTbl[t1] == category) {
            index = static_cast<u8>(t1);
            break;
        }
    }
    mCraftParam[type][index] = param;
}

void nCharacterData::stEquipData::setColor(u8 category, u32 param, u8 type) {
    if (type > 1) {
        return;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return;
    }
    u8& paramRef = mColorNo[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
    paramRef = param;
    if (type == 0) {
        if (!checkEquipVisual()) {
            mColorNo[1][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))] = 0;
        }
    }
}

u32 nCharacterData::stEquipData::getEquip(const u8 category, const u8 type) const {
    if (type > 1) {
        return 0;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return 0;
    }
    return mEquip[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
}

u32 nCharacterData::stEquipData::getPreset(const u8 preset, const u8 category, const u8 type) const {
    if (preset >= 10 || type >= 2) {
        return 0;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return 0;
    }
    return mPreset[preset][type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
}

void nCharacterData::stEquipData::setPreset(u8 preset, u8 category, u32 item, const u8 type) {
    if (preset > 9 || type > 1) {
        return;
    }
    u32 t0 = 0;
    while (stEquipData::mEquipTbl[t0] != category) {
        if (++t0 > 14) {
            return;
        }
    }
    u8 index = 0;
    for (u32 t1 = 0; t1 <= 14; t1++) {
        if (stEquipData::mEquipTbl[t1] == category) {
            index = static_cast<u8>(t1);
            break;
        }
    }
    mPreset[preset][type][index] = item;
}

u32 nCharacterData::stEquipData::getElementParam(const u8 category, const u8 no, const u8 type) const {
    if (no > 3) {
        return 0;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return 0;
    }
    return mElementParam[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))][no];
}

u32 nCharacterData::stEquipData::getCraftParam(const u8 category, const u8 type) const {
    u32 t0 = 0;
    while (stEquipData::mEquipTbl[t0] != category) {
        if (++t0 > 14) {
            return 0;
        }
    }
    u8 index = 0;
    for (u32 t1 = 0; t1 <= 14; t1++) {
        if (stEquipData::mEquipTbl[t1] == category) {
            index = static_cast<u8>(t1);
            break;
        }
    }
    return mCraftParam[type][index];
}

u32 nCharacterData::stEquipData::getExp(const u8 category, u8 type) const {
    if (type > 1) {
        return 0;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return 0;
    }
    return mExp[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
}

void nCharacterData::stEquipData::setExp(u8 category, u32 exp, u8 type) {
    if (type > 1) {
        return;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return;
    }
    u32& expRef = mExp[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
    expRef = exp;
    if (type == 0) {
        if (!checkEquipVisual()) {
            mExp[1][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))] = 0;
        }
    }
}

void nCharacterData::stEquipData::setJobItem(u32 itemNo, nCharacterData::ARROW_EQUIP no) {
    if (no != ::nCharacterData::ARROW_EQUIP_1) {
        if (no == ::nCharacterData::ARROW_EQUIP_2) {
            mJobEquip[1] = itemNo;
        }
    } else {
        mJobEquip[0] = itemNo;
    }
}

u32 nCharacterData::stEquipData::getJobItem(nCharacterData::ARROW_EQUIP no) const {
    if (no != ::nCharacterData::ARROW_EQUIP_1) {
        if (no == ::nCharacterData::ARROW_EQUIP_2) {
            return mJobEquip[1];
        } else {
            return 0;
        }
    } else {
        return mJobEquip[0];
    }
}

u32 nCharacterData::stEquipData::getColor(const u8 category, u8 type) const {
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return 0;
    }
    return mColorNo[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
}

void nCharacterData::stCharacterName::clearName() {
    mLastName[7] = 0;
    mLastName[8] = 0;
    mLastName[3] = 0;
    mLastName[4] = 0;
    mLastName[5] = 0;
    mLastName[6] = 0;
    mFirstName[8] = 0;
    mFirstName[9] = 0;
    mFirstName[10] = 0;
    mFirstName[11] = 0;
    mFirstName[12] = 0;
    mLastName[0] = 0;
    mLastName[1] = 0;
    mLastName[2] = 0;
    mFirstName[0] = 0;
    mFirstName[1] = 0;
    mFirstName[2] = 0;
    mFirstName[3] = 0;
    mFirstName[4] = 0;
    mFirstName[5] = 0;
    mFirstName[6] = 0;
    mFirstName[7] = 0;
}

