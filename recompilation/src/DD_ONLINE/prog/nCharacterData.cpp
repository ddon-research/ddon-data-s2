// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nCharacterData.h"
#include "cItemParam.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nCharacterData::stCharacterName::clearName() {
    // Approximate from the ELF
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
    // Approximate from the ELF
    u32 index = 0;
    const nCharacterData::EQUIP_SLOT_TYPE* p2 = ::nCharacterData::stEquipData::mEquipTbl;
    do {
        if ((*p2) == category) {
            return true;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 14u);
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

__attribute__((weak)) u32 nCharacterData::stEquipData::getEquip(const u8 category, const u8 type) const {
    DDON_STUB("nCharacterData::stEquipData::getEquip")
    return {};
}

__attribute__((weak)) void nCharacterData::stEquipData::setEquip(u8 category, u32 item, const u8 type) {
    DDON_STUB("nCharacterData::stEquipData::setEquip")
    /* stub */
}

__attribute__((weak)) u32 nCharacterData::stEquipData::getPreset(const u8 preset, const u8 category, const u8 type) const {
    DDON_STUB("nCharacterData::stEquipData::getPreset")
    return {};
}

__attribute__((weak)) void nCharacterData::stEquipData::setPreset(u8 preset, u8 category, u32 item, const u8 type) {
    DDON_STUB("nCharacterData::stEquipData::setPreset")
    /* stub */
}

__attribute__((weak)) u32 nCharacterData::stEquipData::getElementParam(const u8 category, const u8 no, const u8 type) const {
    DDON_STUB("nCharacterData::stEquipData::getElementParam")
    return {};
}

__attribute__((weak)) void nCharacterData::stEquipData::setElementParam(u8 category, u32 item, u8 no, const u8 type) {
    DDON_STUB("nCharacterData::stEquipData::setElementParam")
    /* stub */
}

__attribute__((weak)) u32 nCharacterData::stEquipData::getCraftParam(const u8 category, const u8 type) const {
    DDON_STUB("nCharacterData::stEquipData::getCraftParam")
    return {};
}

__attribute__((weak)) void nCharacterData::stEquipData::setCraftParam(u8 category, u32 param, const u8 type) {
    DDON_STUB("nCharacterData::stEquipData::setCraftParam")
    /* stub */
}

__attribute__((weak)) void nCharacterData::stEquipData::setColor(u8 category, u32 param, u8 type) {
    DDON_STUB("nCharacterData::stEquipData::setColor")
    /* stub */
}

__attribute__((weak)) u32 nCharacterData::stEquipData::getColor(const u8 category, u8 type) const {
    DDON_STUB("nCharacterData::stEquipData::getColor")
    return {};
}

__attribute__((weak)) void nCharacterData::stEquipData::setExp(u8 category, u32 exp, u8 type) {
    DDON_STUB("nCharacterData::stEquipData::setExp")
    /* stub */
}

__attribute__((weak)) u32 nCharacterData::stEquipData::getExp(const u8 category, u8 type) const {
    DDON_STUB("nCharacterData::stEquipData::getExp")
    return {};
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
    // Approximate from the ELF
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

