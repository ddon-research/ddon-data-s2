// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nCharacterData.h"
#include "cItemParam.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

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

bool nCharacterData::stEquipData::checkEquipCategory(nCharacterData::EQUIP_SLOT_TYPE category) const {
    for (u32 index = 0; index < 15; index++) {
        if (mEquipTbl[index] == category) {
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void nCharacterData::stEquipData::setDefaultData() {
    DDON_STUB("nCharacterData::stEquipData::setDefaultData")
    /* stub */
}

__attribute__((weak)) void nCharacterData::stEquipData::setEquipToItemParam(u8 category, cItemParam* pItemParam, u8 type) {
    DDON_STUB("nCharacterData::stEquipData::setEquipToItemParam")
    /* stub */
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

u32 nCharacterData::stEquipData::getColor(const u8 category, u8 type) const {
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return 0;
    }
    return mColorNo[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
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

u32 nCharacterData::stEquipData::getExp(const u8 category, u8 type) const {
    if (type > 1) {
        return 0;
    }
    if (!checkEquipCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))) {
        return 0;
    }
    return mExp[type][convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(category))];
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

__attribute__((weak)) void nCharacterData::stEquipData::copyData(const nCharacterData::stEquipData& src) {
    DDON_STUB("nCharacterData::stEquipData::copyData")
    /* stub */
}

