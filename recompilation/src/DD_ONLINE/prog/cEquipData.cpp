// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "rHumanEnemyEquip.h"
#include "rItemList.h"
#include "sEnemyManager.h"
#include "sItemManager.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEquipData::getDTI() const {
    return cEquipData::DTI;
}

void* cEquipData::operator new(size_t sz, u32 align) {
    return cEquipData::getAllocator()->memAlloc(sz, align, cEquipData::DTI.getID());
}

cEquipData::cEquipData() {
    init();
}

cEquipData::~cEquipData() {
    DDON_STUB("cEquipData::~cEquipData")
    /* stub */
}

__attribute__((weak)) void cEquipData::createProperty(MtPropertyList& s) {
    DDON_STUB("cEquipData::createProperty")
    /* stub */
}

__attribute__((weak)) void cEquipData::setEquipFromCharacterData(const nCharacterData::stEquipData& src) {
    DDON_STUB("cEquipData::setEquipFromCharacterData")
    /* stub */
}

__attribute__((weak)) void cEquipData::retEquipToCharacterData(nCharacterData::stEquipData& dst) const {
    DDON_STUB("cEquipData::retEquipToCharacterData")
    /* stub */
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

__attribute__((weak)) void cEquipData::copyEquipData(cEquipData* pSrc) {
    DDON_STUB("cEquipData::copyEquipData")
    /* stub */
}

__attribute__((weak)) cEquipData& cEquipData::operator=(const cEquipData& source) {
    DDON_STUB("cEquipData::operator=")
    __builtin_unreachable();
}

u32 cEquipData::convEquipCateToIndex(nCharacterData::EQUIP_SLOT_TYPE category) {
    // Approximate from the ELF
    u32 index = 0;
    const nCharacterData::EQUIP_SLOT_TYPE* p2 = cEquipData::mEquipTbl;
    do {
        if ((*p2) == category) {
            return index;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 14u);
    return 0;
}

u32 cEquipData::convEquipCateWepToIndex(nCharacterData::EQUIP_SLOT_TYPE category) {
    // Approximate from the ELF
    u32 index = 0;
    const nCharacterData::EQUIP_SLOT_TYPE* p2 = cEquipData::mEquipWepTbl;
    do {
        if ((*p2) == category) {
            return index;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 1u);
    return 0;
}

__attribute__((weak)) nCharacterData::EQUIP_SLOT_TYPE cEquipData::convEquipCateToSlotType(nCharacterData::EQUIP_CATEGORY equip_category) {
    DDON_STUB("cEquipData::convEquipCateToSlotType")
    return {};
}

__attribute__((weak)) nCharacterData::EQUIP_CATEGORY cEquipData::convSlotTypeToEquipCate(nCharacterData::EQUIP_SLOT_TYPE slot_type) {
    DDON_STUB("cEquipData::convSlotTypeToEquipCate")
    return {};
}

bool cEquipData::isWepCategory(nCharacterData::EQUIP_SLOT_TYPE category) {
    // Approximate from the ELF
    u32 index = 0;
    const nCharacterData::EQUIP_SLOT_TYPE* p2 = cEquipData::mEquipWepTbl;
    do {
        if ((*p2) == category) {
            return true;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 1u);
    return false;
}

u32 cEquipData::convEquipCateArmorToIndex(nCharacterData::EQUIP_SLOT_TYPE category) {
    // Approximate from the ELF
    u32 index = 0;
    const nCharacterData::EQUIP_SLOT_TYPE* p2 = cEquipData::mEquipArmorTbl;
    do {
        if ((*p2) == category) {
            return index;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 12u);
    return 0;
}

bool cEquipData::isArmorCategory(nCharacterData::EQUIP_SLOT_TYPE category) {
    // Approximate from the ELF
    u32 index = 0;
    const nCharacterData::EQUIP_SLOT_TYPE* p2 = cEquipData::mEquipArmorTbl;
    do {
        if ((*p2) == category) {
            return true;
        }
        index += 1u;
        p2 += static_cast<int>(1);
    } while (index <= 12u);
    return false;
}

nCharacterData::EQUIP_SLOT_TYPE cEquipData::convIndexToEquipCate(u32 index) {
    if (index <= 14u) {
        return cEquipData::mEquipTbl[index];
    } else {
        return nCharacterData::EQUIP_SLOT_WEAPON_TOP;
    }
}

u32 cEquipData::getEquipCategoryNum() {
    return 15;
}

__attribute__((weak)) void cEquipData::init() {
    DDON_STUB("cEquipData::init")
    /* stub */
}

void cEquipData::setEquipVisual(bool flag) {
    if (!flag) {
        mEquipOpt = mEquipOpt & 254;
    } else {
        mEquipOpt = mEquipOpt | 1;
    }
}

bool cEquipData::checkEquipVisual() const {
    // Approximate from the ELF
    return static_cast<bool>(mEquipOpt & 1);
}

void cEquipData::setHelmVisualOff(bool flag) {
    if (!flag) {
        mEquipOpt = mEquipOpt & 253;
    } else {
        mEquipOpt = mEquipOpt | 2;
    }
}

bool cEquipData::checkHelmVisualOff() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(mEquipOpt & 2) >> 1);
}

bool cEquipData::checkHelmVisualChange() {
    // Approximate from the ELF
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

void cEquipData::setLanternVisualOff(bool flag) {
    if (!flag) {
        mEquipOpt = mEquipOpt & 251;
    } else {
        mEquipOpt = mEquipOpt | 4;
    }
}

bool cEquipData::checkLanternVisualOff() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(mEquipOpt & 4) >> 2);
}

bool cEquipData::checkLanternVisualChange() {
    // Approximate from the ELF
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

__attribute__((weak)) const cItemParam* cEquipData::getEquipParam(u8 category, u8 type, bool isMarge) const {
    DDON_STUB("cEquipData::getEquipParam")
    return nullptr;
}

__attribute__((weak)) u16 cEquipData::getEquip(u8 category, u8 type, bool isMarge) const {
    DDON_STUB("cEquipData::getEquip")
    return {};
}

__attribute__((weak)) void cEquipData::setEquip(u8 category, u8 type, const cItemParam* pItem) {
    DDON_STUB("cEquipData::setEquip")
    /* stub */
}

__attribute__((weak)) void cEquipData::setEquipNoItemParam(u8 category, u8 type, u32 id) {
    DDON_STUB("cEquipData::setEquipNoItemParam")
    /* stub */
}

bool cEquipData::isEquipChangeAll(u8 type, bool isMarge) {
    // Approximate from the ELF
    unsigned int i0_3 = 0;
    bool b1_0;
    for (;;) {
        if (isEquipChange(type, static_cast<u32>(cEquipData::mEquipTbl[i0_3]), isMarge)) {
            return true;
        } else {
            if (static_cast<unsigned char>(i0_3 + 1u) <= 14) {
                i0_3 = i0_3 + 1u;
            } else {
                b1_0 = true;
                break;
            }
        }
    }
    if (mEquipOptOld == mEquipOpt) {
        if (mMainWepElement == mMainWepElementOld) {
            return mSubWepElement != mSubWepElementOld;
        }
    }
    return b1_0;
}

__attribute__((weak)) bool cEquipData::isEquipChange(u8 type, u32 category, bool isMarge) {
    DDON_STUB("cEquipData::isEquipChange")
    return {};
}

void cEquipData::condisionInit() {
    // Approximate from the ELF
    unsigned int i0_4 = 0;
    const nCharacterData::EQUIP_SLOT_TYPE* p1_1;
    unsigned int i1_3;
    u32 cateIdx;
    for (;;) {
        nCharacterData::EQUIP_SLOT_TYPE v1_2 = cEquipData::mEquipTbl[i0_4];
        p1_1 = cEquipData::mEquipTbl;
        i1_3 = 0;
        for (;;) {
            if ((*p1_1) != v1_2) {
                if ((i1_3 + 1u) <= 14u) {
                    p1_1 += 1;
                    i1_3 += 1u;
                } else {
                    cateIdx = 0;
                    break;
                }
            } else {
                cateIdx = i1_3;
                break;
            }
        }
        mEquipOld[cateIdx] = 0;
        mColorOld[cateIdx] = 0;
        if ((i0_4 + 1u) != 15) {
            i0_4 = i0_4 + 1u;
        } else {
            break;
        }
    }
    mEquipOptOld = 0;
    mMainWepElementOld = 1;
    mSubWepElementOld = 1;
}

__attribute__((weak)) void cEquipData::condisionReset(u8 type, bool isMarge) {
    DDON_STUB("cEquipData::condisionReset")
    /* stub */
}

bool cEquipData::isLanternEquip() {
    if (mEquip[0][14].cItemParam::getItemParamConst() != nullptr) {
        return mEquip[0][14].cItemParam::getItemParamConst()->getEquipCategory() == 11;
    } else {
        return false;
    }
}

__attribute__((weak)) u32 cEquipData::calcCrestElement(u32* pParam, u32* pType, u32 wepElement) {
    DDON_STUB("cEquipData::calcCrestElement")
    return {};
}

void cEquipData::setArrowEquip(nCharacterData::ARROW_EQUIP index, u32 id) {
    if (index == nCharacterData::ARROW_EQUIP_NONE) {
        return;
    }
    mArrowEquip[index - 1] = id;
}

__attribute__((weak)) void cEquipData::attachCraftEnchantElement(uDDOModel* pTarget, bool isMain) {
    DDON_STUB("cEquipData::attachCraftEnchantElement")
    /* stub */
}

__attribute__((weak)) u32 cEquipData::getItemRankAverage() const {
    DDON_STUB("cEquipData::getItemRankAverage")
    return {};
}

u32 cEquipData::getMainWeaponItemRank() const {
    // Approximate from the ELF
    const rItemList::rItemParam* pMainWepParam = sItemManager::getInstance()->getItemParam(*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 16));
    if (pMainWepParam != nullptr) {
        return pMainWepParam->mRank;
    } else {
        return 1;
    }
}

__attribute__((weak)) void cEquipData::getItemAbilityData(MtTypedArray<nEquipAbilityInfo::cEquipAbilityData>& list) {
    DDON_STUB("cEquipData::getItemAbilityData")
    /* stub */
}

__attribute__((weak)) void cEquipData::getJewelryKindNum(MtTypedArray<nEquipDataJewelry::cJewelryData>& list) const {
    DDON_STUB("cEquipData::getJewelryKindNum")
    /* stub */
}

__attribute__((weak)) void cEquipData::calcStatus() {
    DDON_STUB("cEquipData::calcStatus")
    /* stub */
}

__attribute__((weak)) void cEquipData::calcWeightDownElement(rItemList::rParam* pElementParam) {
}

void cEquipData::calcSpredSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[10] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[10];
}

void cEquipData::calcFreezeSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[11] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[11];
}

void cEquipData::calcShockSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[12] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[12];
}

void cEquipData::calcCrossSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[13] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[13];
}

void cEquipData::calcBlindSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[3] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[3];
}

void cEquipData::calcAttackUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStAttack = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStAttack;
}

void cEquipData::calcMagicAttackUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStMagicAttack = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStMagicAttack;
}

void cEquipData::calcPowerRevUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStPowerRev = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStPowerRev;
}

void cEquipData::calcStanSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[23] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[23];
}

void cEquipData::calcPoisonSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[0] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[0];
}

void cEquipData::calcSlowSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[1] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[1];
}

void cEquipData::calcSleepSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[4] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[4];
}

void cEquipData::calcWaterSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[5] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[5];
}

void cEquipData::calcOilSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[2] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[2];
}

void cEquipData::calcSealSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[6] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[6];
}

void cEquipData::calcSoftBodySavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[7] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[7];
}

void cEquipData::calcStoneSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[8] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[8];
}

void cEquipData::calcGoldSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[9] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[9];
}

void cEquipData::calcFallFireSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[14] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[14];
}

void cEquipData::calcFallIceSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[15] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[15];
}

void cEquipData::calcFallThunderSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[16] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[16];
}

void cEquipData::calcFallSaintSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[17] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[17];
}

void cEquipData::calcFallBlindSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[18] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[18];
}

void cEquipData::calcFallAttackSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[19] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[19];
}

void cEquipData::calcFallDefSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[20] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[20];
}

void cEquipData::calcFallMagicSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[21] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[21];
}

void cEquipData::calcFallMagicDefSavUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU16[22] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamU16[22];
}

void cEquipData::calcDefenceUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStDefense = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStDefense;
}

void cEquipData::calcMagicDefenseUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStMagicDefense = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStMagicDefense;
}

void cEquipData::calcDurabilityUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStDurability = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStDurability;
}

void cEquipData::calcSpiritUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamU8[0] = static_cast<unsigned short>(pElementParam->getKindParam() + mKindParamU8[0]);
}

void cEquipData::calcHPUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStMaxHpRev = static_cast<unsigned short>(pElementParam->getKindParam() + mStMaxHpRev);
}

void cEquipData::calcSTUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStMaxStRev = static_cast<unsigned short>(pElementParam->getKindParam() + mStMaxStRev);
}

__attribute__((weak)) void cEquipData::calcShinRyokuRevUpElement(rItemList::rParam* pElementParam) {
}

void cEquipData::calcFireEleDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS16[0] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[0];
}

void cEquipData::calcIceEleDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS16[1] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[1];
}

void cEquipData::calcThunderEleDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS16[2] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[2];
}

void cEquipData::calcSaintEleDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS16[3] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[3];
}

void cEquipData::calcDarkEleDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS16[4] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mKindParamS16[4];
}

void cEquipData::calcSpredDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[10] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[10])));
}

void cEquipData::calcFreezeDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[11] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[11])));
}

void cEquipData::calcShockDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[12] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[12])));
}

void cEquipData::calcCrossDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[13] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[13])));
}

void cEquipData::calcBlindDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[3] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[3])));
}

void cEquipData::calcPoisonDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[0] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[0])));
}

void cEquipData::calcSlowDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[1] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[1])));
}

void cEquipData::calcSleepDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[4] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[4])));
}

void cEquipData::calcStanDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[14] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[14])));
}

void cEquipData::calcWaterDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[5] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[5])));
}

void cEquipData::calcOilDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[2] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[2])));
}

void cEquipData::calcSealDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[6] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[6])));
}

void cEquipData::calcCurseDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[15] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[15])));
}

void cEquipData::calcSoftBodyDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[7] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[7])));
}

void cEquipData::calcStoneDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[8] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[8])));
}

void cEquipData::calcGoldDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[9] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[9])));
}

void cEquipData::calcFallFireDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[16] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[16])));
}

void cEquipData::calcFallIceDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[17] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[17])));
}

void cEquipData::calcFallThunderDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[18] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[18])));
}

void cEquipData::calcFallSaintDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[19] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[19])));
}

void cEquipData::calcFallBlindDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[20] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[20])));
}

void cEquipData::calcFallAttackDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[21] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[21])));
}

void cEquipData::calcFallDefenceDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[22] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[22])));
}

void cEquipData::calcFallMagicAttackDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[23] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[23])));
}

void cEquipData::calcFallMagicDefenceDefUpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mKindParamS8[24] = static_cast<short>(static_cast<unsigned short>(static_cast<unsigned long>(pElementParam->getKindParam()) + static_cast<unsigned long>(mKindParamS8[24])));
}

void cEquipData::calcVsEm00UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[1] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[1];
}

void cEquipData::calcVsEm01UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[2] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[2];
}

void cEquipData::calcVsEm02UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[3] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[3];
}

void cEquipData::calcVsEm03UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[4] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[4];
}

void cEquipData::calcVsEm04UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[5] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[5];
}

void cEquipData::calcVsEm05UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[6] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[6];
}

void cEquipData::calcVsEm06UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[7] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[7];
}

void cEquipData::calcVsEm07UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[8] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[8];
}

void cEquipData::calcVsEm08UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[9] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[9];
}

void cEquipData::calcVsEm09UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[10] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[10];
}

void cEquipData::calcVsEm10UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[11] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[11];
}

void cEquipData::calcVsEm11UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[12] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[12];
}

void cEquipData::calcVsEm12UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[13] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[13];
}

void cEquipData::calcVsEm13UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[14] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[14];
}

void cEquipData::calcVsEm14UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[15] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[15];
}

void cEquipData::calcVsEm15UpElement(rItemList::rParam* pElementParam) {
    // Approximate from the ELF
    mStVsEm[16] = (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pElementParam) + 10)) + mStVsEm[16];
}

__attribute__((weak)) void cEquipData::calcColorElement(rItemList::rParam* pElementParam) {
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

__attribute__((weak)) void cEquipData::calcLowLvExpUpElement(rItemList::rParam* pElementParam) {
}

__attribute__((weak)) void cEquipData::calcAbilityElement(rItemList::rParam* pElementParam) {
    DDON_STUB("cEquipData::calcAbilityElement")
    /* stub */
}

inline cEquipData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEquipData::MyDTI cEquipData::DTI("cEquipData", &::MtObject::DTI, 4712ul, 0u, 0u);

alignas(4) unsigned char cEquipData_mEquipTbl_bytes[60] __asm__("_ZN10cEquipData9mEquipTblE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00};

alignas(1) unsigned char cEquipData_mCostumeDisableSlotTbl_bytes[15] __asm__("_ZN10cEquipData22mCostumeDisableSlotTblE") = {0x00, 0x00, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char cEquipData_mEquipWepTbl_bytes[8] __asm__("_ZN10cEquipData12mEquipWepTblE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00};

alignas(4) unsigned char cEquipData_mEquipArmorTbl_bytes[52] __asm__("_ZN10cEquipData14mEquipArmorTblE") = {0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00};

MtObject* cEquipData::MyDTI::newInstance() const {
    return new (16u) cEquipData;
}

const MtDTI& nEquipAbilityInfo::cEquipAbilityData::getDTI() const {
    return nEquipAbilityInfo::cEquipAbilityData::DTI;
}

inline nEquipAbilityInfo::cEquipAbilityData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nEquipAbilityInfo::cEquipAbilityData::MyDTI nEquipAbilityInfo::cEquipAbilityData::DTI("nEquipAbilityInfo::cEquipAbilityData", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* nEquipAbilityInfo::cEquipAbilityData::MyDTI::newInstance() const {
    return new (16u) ::nEquipAbilityInfo::cEquipAbilityData;
}

const MtDTI& nEquipDataJewelry::cJewelryData::getDTI() const {
    return nEquipDataJewelry::cJewelryData::DTI;
}

inline nEquipDataJewelry::cJewelryData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nEquipDataJewelry::cJewelryData::MyDTI nEquipDataJewelry::cJewelryData::DTI("nEquipDataJewelry::cJewelryData", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* nEquipDataJewelry::cJewelryData::MyDTI::newInstance() const {
    return new (16u) ::nEquipDataJewelry::cJewelryData;
}

template MtTypedArray<rItemList::rEquipParamS8>::~MtTypedArray();

