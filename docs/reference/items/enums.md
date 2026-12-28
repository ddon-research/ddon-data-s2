# Item enums

Every named enum of the item, equipment and crafting classes' headers (`recompilation/src/DD_ONLINE/prog/`: `rItemList.h`, `sItemManager.h`, `sCraftManager.h`, `nCharacterData.h`, `cCraftRecipe.h`, `rCraftRecipe.h`, `nGUIItem.h`, `Protocol/PacketData/Item.h` and `Craft.h`), with its enumerators and values as [DWARF](../glossary.md#dwarf) gives them, and the code that names each value. The meanings are in the enumerators' names; where a page draws more from them it says so ([Items, equipment and crafting](../../explanation/features/items.md#types-and-categories)).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator, qualified or not. A [stub](../glossary.md#stub) names nothing, a value the code compares by number is not counted (the item record keeps its category as a `u8`, and `isWeapon` tests `mCategory == 3`), and an identifier two enums share counts for both, so a count is a floor of the code that reads the value.

Which files carry a value:

| Enum | Carried by |
| --- | --- |
| `rItemList::ITEM_CATEGORY` | every record's `mCategory` in `itemlist.ipa` ([counts](ids.md#the-kinds-and-their-ids)) |
| `rItemList::USE_CATEGORY`, `MATERIAL_CATEGORY`, `nCharacterData::EQUIP_CATEGORY` | the record's `mCategory2`, by kind ([counts](ids.md#the-sub-categories)) |
| `rItemList::KIND_TYPE` | every `rEquipParamS8`'s `mKindType` |
| `rItemList::rParam::PARAM_KIND`, `ELEMENT_PARAM_KIND` | every `rParam`'s `mKindType` ([counts](ids.md#parameters-and-flags)) |
| `rItemList::rItemParam::FLAG_TYPE` | the bits of `mFlag` |
| `nItem::E_STORAGE_TYPE` | the [packets](../glossary.md#packet)' `m_ucStorageType` (`CDataItemList`, `CDataMoveItemUIDFromTo`, `CDataStorageItemUIDList`) |

Generated from the client's files; do not edit by hand.

<!-- feature:items-enums begin -->
<!-- generated: 57 enums, 629 enumerators -->

### `rItemList::USE_CATEGORY`

10 enumerators, 7 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `USE_CATEGORY_DUMMY` | 0 | 1 | `rItemList::rItemParam::getUseType` |
| `USE_CATEGORY_NONE` | 1 | 2 | `uGUIItem01::move`, `uGUIItem01::setGuideBtn` |
| `USE_CATEGORY_THROW` | 2 | 5 | `nGUIItem::cItem::isThrowItem`, `nGUIItem::cItem::isUse`, `uGUICraft::checkUseItemCategory` |
| `USE_CATEGORY_MINE` | 3 | 1 | `uGUICraft::checkUseItemCategory` |
| `USE_CATEGORY_LUMBER` | 4 | 1 | `uGUICraft::checkUseItemCategory` |
| `USE_CATEGORY_KEY` | 5 | 1 | `uGUICraft::checkUseItemCategory` |
| `USE_CATEGORY_JOBITEM` | 6 | 0 |  |
| `USE_CATEGORY_UNUSE` | 7 | 0 |  |
| `USE_CATEGORY_DOOR_KEY` | 8 | 1 | `uGUICraft::checkUseItemCategory` |
| `USE_CATEGORY_NUM` | 9 | 0 |  |

### `rItemList::MATERIAL_CATEGORY`

33 enumerators, 5 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MATERIAL_CATEGORY_START` | 0 | 0 |  |
| `MATERIAL_CATEGORY_NONE` | 0 | 0 |  |
| `MATERIAL_CATEGORY_METAL` | 1 | 0 |  |
| `MATERIAL_CATEGORY_STONE` | 2 | 0 |  |
| `MATERIAL_CATEGORY_SAND` | 3 | 0 |  |
| `MATERIAL_CATEGORY_CLOTH` | 4 | 0 |  |
| `MATERIAL_CATEGORY_THREAD` | 5 | 0 |  |
| `MATERIAL_CATEGORY_WOOL` | 6 | 0 |  |
| `MATERIAL_CATEGORY_BARK` | 7 | 0 |  |
| `MATERIAL_CATEGORY_BONE` | 8 | 0 |  |
| `MATERIAL_CATEGORY_FANG` | 9 | 0 |  |
| `MATERIAL_CATEGORY_HORN` | 10 | 0 |  |
| `MATERIAL_CATEGORY_SHELL` | 11 | 0 |  |
| `MATERIAL_CATEGORY_WING` | 12 | 0 |  |
| `MATERIAL_CATEGORY_JEWEL` | 13 | 0 |  |
| `MATERIAL_CATEGORY_GRASS` | 14 | 0 |  |
| `MATERIAL_CATEGORY_FLOWER` | 15 | 0 |  |
| `MATERIAL_CATEGORY_NUTS` | 16 | 0 |  |
| `MATERIAL_CATEGORY_MUSHROOM` | 17 | 0 |  |
| `MATERIAL_CATEGORY_WOODCHIP` | 18 | 0 |  |
| `MATERIAL_CATEGORY_LIQUID` | 19 | 0 |  |
| `MATERIAL_CATEGORY_BANDEROLE` | 20 | 0 |  |
| `MATERIAL_CATEGORY_ALCHE` | 21 | 0 |  |
| `MATERIAL_CATEGORY_MEAT` | 22 | 0 |  |
| `MATERIAL_CATEGORY_OTHER` | 23 | 0 |  |
| `MATERIAL_CATEGORY_ELEMENT_WEP` | 24 | 3 | `cGUIUtility::getCrestIconFrame`, `sCraftManager::reqBaggageMaterialInfo`, `uGUIPopDetail01::createPartsCrest` |
| `MATERIAL_CATEGORY_ELEMENT_ARMOR` | 25 | 3 | `cGUIUtility::getCrestIconFrame`, `sCraftManager::reqBaggageMaterialInfo`, `uGUIPopDetail01::createPartsCrest` |
| `MATERIAL_CATEGORY_SPECIAL_WEP` | 26 | 1 | `sCraftManager::reqBaggageMaterialInfo` |
| `MATERIAL_CATEGORY_SPECIAL_ARMOR` | 27 | 1 | `sCraftManager::reqBaggageMaterialInfo` |
| `MATERIAL_CATEGORY_COLOR` | 28 | 2 | `sCraftManager::createColorItemList`, `sCraftManager::reqBaggageMaterialInfo` |
| `MATERIAL_CATEGORY_APPRAISAL` | 29 | 0 |  |
| `MATERIAL_CATEGORY_SPECIALTY_GOODS` | 30 | 0 |  |
| `MATERIAL_CATEGORY_NUM` | 31 | 0 |  |

### `rItemList::KIND_TYPE`

73 enumerators, 0 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `KIND_TYPE_NONE` | 0 | 0 |  |
| `KIND_TYPE_S8_START` | 1 | 0 |  |
| `KIND_TYPE_POISON_DEF` | 1 | 0 |  |
| `KIND_TYPE_SLOW_DEF` | 2 | 0 |  |
| `KIND_TYPE_OIL_DEF` | 3 | 0 |  |
| `KIND_TYPE_BLIND_DEF` | 4 | 0 |  |
| `KIND_TYPE_SLEEP_DEF` | 5 | 0 |  |
| `KIND_TYPE_WATER_DEF` | 6 | 0 |  |
| `KIND_TYPE_SEAL_DEF` | 7 | 0 |  |
| `KIND_TYPE_SOFTBODY_DEF` | 8 | 0 |  |
| `KIND_TYPE_STONE_DEF` | 9 | 0 |  |
| `KIND_TYPE_GOLD_DEF` | 10 | 0 |  |
| `KIND_TYPE_SPREAD_DEF` | 11 | 0 |  |
| `KIND_TYPE_FROZEN_DEF` | 12 | 0 |  |
| `KIND_TYPE_SHOCK_DEF` | 13 | 0 |  |
| `KIND_TYPE_SAINT_DEF` | 14 | 0 |  |
| `KIND_TYPE_SWOON_DEF` | 15 | 0 |  |
| `KIND_TYPE_CURSE_DEF` | 16 | 0 |  |
| `KIND_TYPE_DONW_FIRE` | 17 | 0 |  |
| `KIND_TYPE_DOWN_ICE` | 18 | 0 |  |
| `KIND_TYPE_DOWN_THUNDER` | 19 | 0 |  |
| `KIND_TYPE_DOWN_SAINT` | 20 | 0 |  |
| `KIND_TYPE_DOWN_BLIND` | 21 | 0 |  |
| `KIND_TYPE_DOWN_ATTACK` | 22 | 0 |  |
| `KIND_TYPE_DOWN_DEFENCE` | 23 | 0 |  |
| `KIND_TYPE_DOWN_MAGIC_AT` | 24 | 0 |  |
| `KIND_TYPE_DOWN_MAGIC_DEF` | 25 | 0 |  |
| `KIND_TYPE_EROSION_DEF` | 26 | 0 |  |
| `KIND_TYPE_ITEMSEAL_DEF` | 27 | 0 |  |
| `KIND_TYPE_S8_END` | 28 | 0 |  |
| `KIND_TYPE_S8_NUM` | 27 | 0 |  |
| `KIND_TYPE_U8_START` | 28 | 0 |  |
| `KIND_TYPE_SPIRIT` | 28 | 0 |  |
| `KIND_TYPE_SHIELD_STAMINA` | 29 | 0 |  |
| `KIND_TYPE_TSHIELD_STORAGE` | 30 | 0 |  |
| `KIND_TYPE_ARROW_NUM` | 31 | 0 |  |
| `KIND_TYPE_U8_END` | 32 | 0 |  |
| `KIND_TYPE_U8_NUM` | 4 | 0 |  |
| `KIND_TYPE_S16_START` | 32 | 0 |  |
| `KIND_TYPE_FIRE_ELE_DEF` | 32 | 0 |  |
| `KIND_TYPE_ICE_ELE_DEF` | 33 | 0 |  |
| `KIND_TYPE_THUNDER_ELE_DEF` | 34 | 0 |  |
| `KIND_TYPE_SAINT_ELE_DEF` | 35 | 0 |  |
| `KIND_TYPE_DARK_ELE_DEF` | 36 | 0 |  |
| `KIND_TYPE_S16_END` | 37 | 0 |  |
| `KIND_TYPE_S16_NUM` | 5 | 0 |  |
| `KIND_TYPE_U16_START` | 37 | 0 |  |
| `KIND_TYPE_POISON_SAV` | 37 | 0 |  |
| `KIND_TYPE_SLOW_SAV` | 38 | 0 |  |
| `KIND_TYPE_OIL_SAV` | 39 | 0 |  |
| `KIND_TYPE_BLIND_SAV` | 40 | 0 |  |
| `KIND_TYPE_SLEEP_SAV` | 41 | 0 |  |
| `KIND_TYPE_WATER_SAV` | 42 | 0 |  |
| `KIND_TYPE_SEAL_SAV` | 43 | 0 |  |
| `KIND_TYPE_SOFTBODY_SAV` | 44 | 0 |  |
| `KIND_TYPE_STONE_SAV` | 45 | 0 |  |
| `KIND_TYPE_GOLD_SAV` | 46 | 0 |  |
| `KIND_TYPE_SPRED_SAV` | 47 | 0 |  |
| `KIND_TYPE_FREEZE_SAV` | 48 | 0 |  |
| `KIND_TYPE_SHOCK_SAV` | 49 | 0 |  |
| `KIND_TYPE_CROSS_SAV` | 50 | 0 |  |
| `KIND_TYPE_DOWN_FIRE_SAV` | 51 | 0 |  |
| `KIND_TYPE_DOWN_ICE_SAV` | 52 | 0 |  |
| `KIND_TYPE_DOWN_THUNDER_SAV` | 53 | 0 |  |
| `KIND_TYPE_DOWN_SAINT_SAV` | 54 | 0 |  |
| `KIND_TYPE_DOWN_BLIND_SAV` | 55 | 0 |  |
| `KIND_TYPE_DOWN_ATTACK_SAV` | 56 | 0 |  |
| `KIND_TYPE_DOWN_DEF_SAV` | 57 | 0 |  |
| `KIND_TYPE_DOWN_MAGIC_SAV` | 58 | 0 |  |
| `KIND_TYPE_DOWN_MAGIC_DEF_SAV` | 59 | 0 |  |
| `KIND_TYPE_STAN_SAV` | 60 | 0 |  |
| `KIND_TYPE_U16_END` | 61 | 0 |  |
| `KIND_TYPE_U16_NUM` | 24 | 0 |  |

### `rItemList::ITEM_CATEGORY`

9 enumerators, 9 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CATEGORY_NONE` | 0 | 2 | `cItemParam::getItemCategory`, `nGUIItem::cItem::getCategory` |
| `CATEGORY_USE_ITEM` | 1 | 15 | `cCraftRecipe::convIndexToCategory`, `cCraftRecipe::getCreateRecipeList`, `nGUIItem::cItem::isUse` |
| `CATEGORY_MATERIAL_ITEM` | 2 | 11 | `cCraftRecipe::getCreateRecipeList`, `cGUIUtility::getCrestIconFrame`, `rItemList::rItemParam::getStackMax` |
| `CATEGORY_ARMS` | 3 | 26 | `cCraftRecipe::createUpGradeListCategory`, `cGUIUtility::makeItemName`, `cGUIUtility::makeItemNameWithGrade` |
| `CATEGORY_KEY_ITEM` | 4 | 6 | `cpOmBase::hasKeyNo`, `sItemManager::cItemBag::getItemAddMaxNum`, `sItemManager::cItemBag::getStorageCategotyToItemCategory` |
| `CATEGORY_JOB_ITEM` | 5 | 11 | `cCraftRecipe::getCreateRecipeList`, `cpJob09::makeOcdAttackInfoShl`, `rItemList::rItemParam::getStackMax` |
| `CATEGORY_FURNITURE` | 6 | 3 | `cCraftRecipe::getCreateRecipeList`, `uGUICraft::setupMakeResultWait`, `uGUIPopCraftDetail::setupBasicInfo` |
| `CATEGORY_CRAFT_RECIPE` | 7 | 2 | `sCraftManager::isDesignateListToCategory`, `sCraftManager::noticeRecipeUpData` |
| `CATEGORY_NUM` | 8 | 10 | `sItemManager::cItemBag::getStorageCategotyToItemCategory`, `uGUIDogmaOrb::toOperateScreen`, `uGUIDogmaOrb::updateWaitAnimation` |

### `rItemList::SEX_TYPE`

5 enumerators, 3 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SEX_TYPE_NONE` | 0 | 0 |  |
| `SEX_TYPE_BOTH` | 1 | 2 | `uGUIPopItemSelect::addInfo`, `uGUIPresetEquip::isEnableItem` |
| `SEX_TYPE_MAN` | 2 | 3 | `uGUICharacter::setupEquipSelect`, `uGUIPopDetail01::createPartsJob`, `uGUIPresetEquip::isEnableItem` |
| `SEX_TYPE_WOMAN` | 3 | 3 | `uGUICharacter::setupEquipSelect`, `uGUIPopDetail01::createPartsJob`, `uGUIPresetEquip::isEnableItem` |
| `SEX_TYPE_NUM` | 4 | 0 |  |

### `rItemList::rParam::PARAM_KIND`

61 enumerators, 54 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `KIND_NONE` | 0 | 5 | `sPad::clearInputData`, `sPad::open`, `sPad::openSpecPad` |
| `HP_RECOVER` | 1 | 1 | `uGUICraft::checkUseItemCategory` |
| `ST_RECOVER` | 2 | 1 | `uGUICraft::checkUseItemCategory` |
| `POISON_CLEAR` | 3 | 1 | `uGUICraft::checkUseItemCategory` |
| `SlOW_CLEAR` | 4 | 1 | `uGUICraft::checkUseItemCategory` |
| `SLEEP_CLEAR` | 5 | 1 | `uGUICraft::checkUseItemCategory` |
| `STAN_CLEAR` | 6 | 1 | `uGUICraft::checkUseItemCategory` |
| `WATER_CLEAR` | 7 | 1 | `uGUICraft::checkUseItemCategory` |
| `OIL_CLEAR` | 8 | 1 | `uGUICraft::checkUseItemCategory` |
| `SEAL_CLEAR` | 9 | 1 | `uGUICraft::checkUseItemCategory` |
| `SOFTBODY_CLEAR` | 10 | 1 | `uGUICraft::checkUseItemCategory` |
| `STONE_CLEAR` | 11 | 1 | `uGUICraft::checkUseItemCategory` |
| `GOLD_CLEAR` | 12 | 1 | `uGUICraft::checkUseItemCategory` |
| `SPREAD_CLEAR` | 13 | 1 | `uGUICraft::checkUseItemCategory` |
| `FREEZE_CLEAR` | 14 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLFIRE_CLEAR` | 15 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLICE_CLEAR` | 16 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLTHUNDER_CLEAR` | 17 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLSAINT_CLEAR` | 18 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLBLIND_CLEAR` | 19 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLATTACK_CLEAR` | 20 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLDEF_CLEAR` | 21 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLMAGIC_CLEAR` | 22 | 1 | `uGUICraft::checkUseItemCategory` |
| `FALLMAGICDEF_CLEAR` | 23 | 1 | `uGUICraft::checkUseItemCategory` |
| `ATTACK_UP` | 24 | 1 | `uGUICraft::checkUseItemCategory` |
| `DEFENCE_UP` | 25 | 1 | `uGUICraft::checkUseItemCategory` |
| `MAGICATTACK_UP` | 26 | 1 | `uGUICraft::checkUseItemCategory` |
| `MAGICDEFENSE_UP` | 27 | 1 | `uGUICraft::checkUseItemCategory` |
| `POWERREV_UP` | 28 | 1 | `uGUICraft::checkUseItemCategory` |
| `DURABILITY_UP` | 29 | 1 | `uGUICraft::checkUseItemCategory` |
| `SPIRIT_UP` | 30 | 1 | `uGUICraft::checkUseItemCategory` |
| `HP_UP` | 31 | 2 | `nGUIItem::cItem::isUse`, `uGUICraft::checkUseItemCategory` |
| `ENDURANCE_UP` | 32 | 2 | `nGUIItem::cItem::isUse`, `uGUICraft::checkUseItemCategory` |
| `BLIND_CLEAR` | 33 | 1 | `uGUICraft::checkUseItemCategory` |
| `REVIVAL_ONE` | 34 | 0 |  |
| `REVIVAL_THREE` | 35 | 0 |  |
| `LANTERN_ON` | 36 | 3 | `nGUIItem::cItem::isUse`, `sGUIExt::useItemReflection`, `uGUICraft::checkUseItemCategory` |
| `GOLD_CHANGE` | 110 | 1 | `sGUIExt::useItemReflection` |
| `RIM_CHANGE` | 111 | 0 |  |
| `DOGMA_CHANGE` | 112 | 0 |  |
| `MEDAL_POISON` | 113 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_SLEEP` | 114 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_STAN` | 115 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_FALLFIRE` | 116 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_FALLICE` | 117 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_FALLTHUNDER` | 118 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_FALLSAINT` | 119 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_FALLBLIND` | 120 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_SEAL` | 121 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_STONE` | 122 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `MEDAL_GOLD` | 123 | 1 | `cpJob09::makeOcdAttackInfoShl` |
| `CURRENCY` | 124 | 2 | `sItemManager::getWalletItemToPoint`, `uGUIPopDetail01::createPartsItemNum` |
| `THUNDER_CLEAR` | 125 | 1 | `uGUICraft::checkUseItemCategory` |
| `EROSION_CLEAR` | 126 | 1 | `uGUICraft::checkUseItemCategory` |
| `EROSION_GUARD_UP` | 127 | 1 | `uGUICraft::checkUseItemCategory` |
| `JOB_POINT` | 128 | 1 | `uGUIPopDetail01::createPartsPoint` |
| `AREA_POINT` | 129 | 1 | `uGUIPopDetail01::createPartsPoint` |
| `SKILL_LEARN` | 130 | 0 |  |
| `ABILITY_LEARN` | 131 | 0 |  |
| `PAWN_USE` | 132 | 0 |  |
| `KIND_NUM` | 133 | 3 | `uDDOModel::callDamageAfterFuncs`, `uDDOModel::callDamageFuncs`, `uDDOModel::callHealedAfterFuncs` |

### `rItemList::rParam::ELEMENT_PARAM_KIND`

90 enumerators, 1 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `KIND_NONE_ELEMENT` | 0 | 0 |  |
| `WEIGHT_DOWN_ELEMENT` | 1 | 0 |  |
| `SpredSav_UP_ELEMENT` | 2 | 0 |  |
| `FreezeSav_UP_ELEMENT` | 3 | 0 |  |
| `ShockSav_UP_ELEMENT` | 4 | 0 |  |
| `CrossSav_UP_ELEMENT` | 5 | 0 |  |
| `BlindSav_UP_ELEMENT` | 6 | 0 |  |
| `ATTACK_UP_ELEMENT` | 7 | 0 |  |
| `MAGICATTACK_UP_ELEMENT` | 8 | 0 |  |
| `POWERREV_UP_ELEMENT` | 9 | 0 |  |
| `StanSav_UP_ELEMENT` | 10 | 0 |  |
| `PoisonSav_UP_ELEMENT` | 11 | 0 |  |
| `SlowSav_UP_ELEMENT` | 12 | 0 |  |
| `SleepSav_UP_ELEMENT` | 13 | 0 |  |
| `WaterSav_UP_ELEMENT` | 14 | 0 |  |
| `OilSav_UP_ELEMENT` | 15 | 0 |  |
| `SealSav_UP_ELEMENT` | 16 | 0 |  |
| `SoftBodySav_UP_ELEMENT` | 17 | 0 |  |
| `StoneSav_UP_ELEMENT` | 18 | 0 |  |
| `GoldSav_UP_ELEMENT` | 19 | 0 |  |
| `FallFireSav_UP_ELEMENT` | 20 | 0 |  |
| `FallIceSav_UP_ELEMENT` | 21 | 0 |  |
| `FallThunderSav_UP_ELEMENT` | 22 | 0 |  |
| `FallSaintSav_UP_ELEMENT` | 23 | 0 |  |
| `FallBlindSav_UP_ELEMENT` | 24 | 0 |  |
| `FallAttackSav_UP_ELEMENT` | 25 | 0 |  |
| `FallDefSav_UP_ELEMENT` | 26 | 0 |  |
| `FallMagicSav_UP_ELEMENT` | 27 | 0 |  |
| `FallMagicDefSav_UP_ELEMENT` | 28 | 0 |  |
| `DEFENCE_UP_ELEMENT` | 29 | 0 |  |
| `MAGICDEFENSE_UP_ELEMENT` | 30 | 0 |  |
| `DURABILITY_UP_ELEMENT` | 31 | 0 |  |
| `SPIRIT_UP_ELEMENT` | 32 | 0 |  |
| `HP_UP_ELEMENT` | 33 | 0 |  |
| `ST_UP_ELEMENT` | 34 | 0 |  |
| `ShinRyokuRev_UP_ELEMENT` | 35 | 0 |  |
| `FireEleDef_UP_ELEMENT` | 36 | 0 |  |
| `IceEleDef_UP_ELEMENT` | 37 | 0 |  |
| `ThunderEleDef_UP_ELEMENT` | 38 | 0 |  |
| `SaintEleDef_UP_ELEMENT` | 39 | 0 |  |
| `DarkEleDef_UP_ELEMENT` | 40 | 0 |  |
| `SpredDef_UP_ELEMENT` | 41 | 0 |  |
| `FreezeDef_UP_ELEMENT` | 42 | 0 |  |
| `ShockDef_UP_ELEMENT` | 43 | 0 |  |
| `CrossDef_UP_ELEMENT` | 44 | 0 |  |
| `BlindDef_UP_ELEMENT` | 45 | 0 |  |
| `PoisonDef_UP_ELEMENT` | 46 | 0 |  |
| `SlowDef_UP_ELEMENT` | 47 | 0 |  |
| `SleepDef_UP_ELEMENT` | 48 | 0 |  |
| `StanDef_UP_ELEMENT` | 49 | 0 |  |
| `WaterDef_UP_ELEMENT` | 50 | 0 |  |
| `OilDef_UP_ELEMENT` | 51 | 0 |  |
| `SealDef_UP_ELEMENT` | 52 | 0 |  |
| `CurseDef_UP_ELEMENT` | 53 | 0 |  |
| `SoftBodyDef_UP_ELEMENT` | 54 | 0 |  |
| `StoneDef_UP_ELEMENT` | 55 | 0 |  |
| `GoldDef_UP_ELEMENT` | 56 | 0 |  |
| `FallFireDef_UP_ELEMENT` | 57 | 0 |  |
| `FallIceDef_UP_ELEMENT` | 58 | 0 |  |
| `FallThunderDef_UP_ELEMENT` | 59 | 0 |  |
| `FallSaintDef_UP_ELEMENT` | 60 | 0 |  |
| `FallBlindDef_UP_ELEMENT` | 61 | 0 |  |
| `FallAttackDef_UP_ELEMENT` | 62 | 0 |  |
| `FallDefenceDef_UP_ELEMENT` | 63 | 0 |  |
| `FallMagicAttackDef_UP_ELEMENT` | 64 | 0 |  |
| `FallMagicDefenceDef_UP_ELEMENT` | 65 | 0 |  |
| `VsEm00_UP_ELEMENT` | 66 | 0 |  |
| `VsEm01_UP_ELEMENT` | 67 | 0 |  |
| `VsEm02_UP_ELEMENT` | 68 | 0 |  |
| `VsEm03_UP_ELEMENT` | 69 | 0 |  |
| `VsEm04_UP_ELEMENT` | 70 | 0 |  |
| `VsEm05_UP_ELEMENT` | 71 | 0 |  |
| `VsEm06_UP_ELEMENT` | 72 | 0 |  |
| `VsEm07_UP_ELEMENT` | 73 | 0 |  |
| `VsEm08_UP_ELEMENT` | 74 | 0 |  |
| `VsEm09_UP_ELEMENT` | 75 | 0 |  |
| `VsEm10_UP_ELEMENT` | 76 | 0 |  |
| `VsEm11_UP_ELEMENT` | 77 | 0 |  |
| `VsEm12_UP_ELEMENT` | 78 | 0 |  |
| `VsEm13_UP_ELEMENT` | 79 | 0 |  |
| `VsEm14_UP_ELEMENT` | 80 | 0 |  |
| `Color_ELEMENT` | 81 | 0 |  |
| `DASH_ST_UP` | 82 | 0 |  |
| `JUMP_UP` | 83 | 0 |  |
| `CLIME_SPD_UP` | 84 | 0 |  |
| `AWAKENING_WEIGHT_LIGHTRY` | 85 | 0 |  |
| `LOW_LV_EXP_UP` | 86 | 0 |  |
| `ABILITY` | 87 | 0 |  |
| `VsEm15_UP_ELEMENT` | 88 | 0 |  |
| `ELEMENT_PARAM_KIND_NUM` | 89 | 1 | `cGUIUtility::getCrestElementParamMsg` |

### `rItemList::rVsEnemyParam::EM_PHYLOGENY_KIND`

18 enumerators, 1 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_PHYLOGENY_KIND_NONE` | 0 | 2 | `rItemList::rItemParam::load`, `rItemList::rVsEnemyParam::MyDTI::newInstance` |
| `EM_PHYLOGENY_KIND_01` | 1 | 0 |  |
| `EM_PHYLOGENY_KIND_02` | 2 | 0 |  |
| `EM_PHYLOGENY_KIND_03` | 3 | 0 |  |
| `EM_PHYLOGENY_KIND_04` | 4 | 0 |  |
| `EM_PHYLOGENY_KIND_05` | 5 | 0 |  |
| `EM_PHYLOGENY_KIND_06` | 6 | 0 |  |
| `EM_PHYLOGENY_KIND_07` | 7 | 0 |  |
| `EM_PHYLOGENY_KIND_08` | 8 | 0 |  |
| `EM_PHYLOGENY_KIND_09` | 9 | 0 |  |
| `EM_PHYLOGENY_KIND_0A` | 10 | 0 |  |
| `EM_PHYLOGENY_KIND_0B` | 11 | 0 |  |
| `EM_PHYLOGENY_KIND_0C` | 12 | 0 |  |
| `EM_PHYLOGENY_KIND_0D` | 13 | 0 |  |
| `EM_PHYLOGENY_KIND_0E` | 14 | 0 |  |
| `EM_PHYLOGENY_KIND_0F` | 15 | 0 |  |
| `EM_PHYLOGENY_KIND_10` | 16 | 0 |  |
| `EM_PHYLOGENY_KIND_NUM` | 17 | 0 |  |

### `rItemList::rItemParam::EQUIP_SUB_CATEGORY`

8 enumerators, 6 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_SUB_CATEGORY_NONE` | 0 | 4 | `cEquipData::getJewelryKindNum`, `rItemList::rItemParam::getEquipSubCategory`, `uGUICharacter::setupEquipJewelryCtgr` |
| `EQUIP_SUB_CATEGORY_TOP` | 1 | 0 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_COMMON` | 1 | 4 | `cEquipData::getJewelryKindNum`, `sItemManager::getJewelryEquipLimit`, `uGUICharacter::setupEquipJewelryCtgr` |
| `EQUIP_SUB_CATEGORY_JEWELRY_RING` | 2 | 3 | `cEquipData::getJewelryKindNum`, `cGUIUtility::GetItemEquipCategoryName`, `sItemManager::getJewelryEquipLimit` |
| `EQUIP_SUB_CATEGORY_JEWELRY_BRACELET` | 3 | 3 | `cEquipData::getJewelryKindNum`, `cGUIUtility::GetItemEquipCategoryName`, `sItemManager::getJewelryEquipLimit` |
| `EQUIP_SUB_CATEGORY_JEWELRY_PIERCE` | 4 | 3 | `cEquipData::getJewelryKindNum`, `cGUIUtility::GetItemEquipCategoryName`, `sItemManager::getJewelryEquipLimit` |
| `EQUIP_SUB_CATEGORY_MAX` | 5 | 1 | `uGUICharacter::setupEquipJewelryCtgr` |
| `EQUIP_SUB_CATEGORY_NUM` | 4 | 0 |  |

### `rItemList::rItemParam::PHYSICAL_TYPE`

4 enumerators, 3 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PHYSICAL_TYPE_SWORD` | 0 | 1 | `cPawnAIAction::isActInterGroup` |
| `PHYSICAL_TYPE_HIT` | 1 | 1 | `cPawnAIAction::isActInterGroup` |
| `PHYSICAL_TYPE_ARROW` | 2 | 1 | `cPawnAIAction::isActInterGroup` |
| `PHYSICAL_TYPE_NUM` | 3 | 0 |  |

### `rItemList::rItemParam::PHYSICAL_DEF_TYPE`

4 enumerators, 0 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PHYSICAL_DEF_TYPE_SWORD` | 0 | 0 |  |
| `PHYSICAL_DEF_TYPE_HIT` | 1 | 0 |  |
| `PHYSICAL_DEF_TYPE_ARROW` | 2 | 0 |  |
| `PHYSICAL_DEF_TYPE_NUM` | 3 | 0 |  |

### `rItemList::rItemParam::FLAG_TYPE`

5 enumerators, 1 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_TYPE_SELL` | 0 | 1 | `uGUIQuestReward::receiveItem` |
| `FLAG_TYPE_BAZAAR` | 1 | 0 |  |
| `FLAG_TYPE_UNUSE_LOBBY` | 2 | 0 |  |
| `FLAG_TYPE_USE_NPC` | 3 | 0 |  |
| `FLAG_TYPE_NUM` | 4 | 0 |  |

### `rItemList::rItemParam::ELEMENT_TYPE`

7 enumerators, 6 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ELEMENT_TYPE_NONE` | 0 | 11 | `cOcdEnchant::setupEnchantBakeWep`, `cStateMagicChant::job06Init`, `cpHpDamageCtrl::calcFinalAttack` |
| `ELEMENT_TYPE_FIRE` | 1 | 26 | `cContextPlayerInfo::calcGoodStatus`, `cJob05ClimbEnemyAttackLoop::init`, `cJob05Custom09_Loop::makeShellIndex` |
| `ELEMENT_TYPE_ICE` | 2 | 30 | `cContextPlayerInfo::calcGoodStatus`, `cJob05ClimbEnemyAttackLoop::init`, `cJob05Custom09_Loop::makeShellIndex` |
| `ELEMENT_TYPE_THUNDER` | 3 | 28 | `cContextPlayerInfo::calcGoodStatus`, `cJob05ClimbEnemyAttackLoop::init`, `cJob05Custom09_Loop::makeShellIndex` |
| `ELEMENT_TYPE_SAINT` | 4 | 0 |  |
| `ELEMENT_TYPE_DARK` | 5 | 27 | `cContextPlayerInfo::calcGoodStatus`, `cJob05ClimbEnemyAttackLoop::init`, `cJob05Custom09_Loop::makeShellIndex` |
| `ELEMENT_TYPE_NUM` | 6 | 2 | `cpOcdCtrl::calcOcdDamage`, `uEnemy::makeOcdAttackInfoCom` |

### `sItemManager::SortType`

4 enumerators, 0 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SORT_NONE` | 0 | 0 |  |
| `SORT_ASC` | 1 | 0 |  |
| `SORT_DESC` | 2 | 0 |  |
| `SORT_NUM` | 3 | 0 |  |

### `sItemManager::STORAGE_FILLTER_TYPE`

11 enumerators, 7 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STORAGE_FILLTER_TYPE_ALL` | 0 | 10 | `uGUICharacter::updateEquipWait`, `uGUICharacter::updatePreset`, `uGUICraft::setupAddListItem` |
| `STORAGE_FILLTER_TYPE_CRAFT` | 1 | 8 | `cCraftRecipe::createUpGradeListCategory`, `cMenuCraftMenu::moveCraftMenu`, `sCraftManager::cCraftPawnCtrl::createCraftColorList` |
| `STORAGE_FILLTER_TYPE_DELIVER` | 2 | 3 | `cLightQuestManager::getLightQuestTargetNumNow`, `cQuestTask::cQuestProcess::checkHaveItemAllBag`, `nQuest::cGUIDeliveryData::isPreWaitDeliver` |
| `STORAGE_FILLTER_TYPE_SHOP` | 3 | 1 | `uGUIShopBuy::setInfoBuy` |
| `SOTRAGE_FILLTER_TYPE_EQUIP` | 4 | 0 |  |
| `STORAGE_FILLTER_TYPE_POST` | 5 | 0 |  |
| `STORAGE_FILLTER_TYPE_BAGGAGE_FREE` | 6 | 1 | `cMenuBaggageMenu::moveBaggageMenu` |
| `STORAGE_FILLTER_TYPE_BAGGAGE` | 7 | 0 |  |
| `STORAGE_FILLTER_TYPE_ITEM_LIST` | 8 | 0 |  |
| `STORAGE_FILLTER_TYPE_LOGIN_LIST` | 9 | 1 | `cMenuGetItemListToServer::initGetItemListToServer` |
| `STORAGE_FILLTER_TYPE_NUM` | 10 | 3 | `cMenuGetItemBaggageListToServer::initGetItemBaggageListToServer`, `sItemManager::getFillterStorageList`, `sItemManager::sItemManager` |

### `sItemManager::LIMIT_TYPE`

3 enumerators, 2 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LIMIT_TYPE_NONE` | 0 | 0 |  |
| `LIMIT_TYPE_OUT` | 1 | 6 | `cCraftRecipe::createUpGradeListCategory`, `cGUIUtility::getItemParamFromUID`, `cLightQuestManager::getLightQuestTargetNumNow` |
| `LIMIT_TYPE_IN` | 2 | 2 | `sItemManager::isInGameLimitBagType`, `uGUIShopBuy::setInfoBuy` |

### `sItemManager::GET_LIST_RESULT`

3 enumerators, 0 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GET_LIST_RESULT_WAIT` | 0 | 0 |  |
| `GET_LIST_RESULT_SUCCESS` | 1 | 0 |  |
| `GET_LIST_RESULT_ERROR` | 2 | 0 |  |

### `sItemManager::USE_POINT_FOR`

4 enumerators, 0 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `USE_POINT_FOR_HP_UP` | 0 | 0 |  |
| `USE_POINT_FOR_ST_UP` | 1 | 0 |  |
| `USE_POINT_FOR_LOSTTIMER_UP` | 2 | 0 |  |
| `USE_POINT_FOR_MAX` | 3 | 0 |  |

### `sItemManager::PACKET_TYPE`

9 enumerators, 0 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PACKET_TYPE_PARTY` | 0 | 0 |  |
| `PACKET_TYPE_LOBBY` | 1 | 0 |  |
| `PACKET_TYPE_PAWN` | 2 | 0 |  |
| `PACKET_TYPE_MINE_FOR_BAG` | 3 | 0 |  |
| `PACKET_TYPE_MINE_FOR_STORAGE` | 4 | 0 |  |
| `PACKET_TYPE_PARTY_CREST` | 5 | 0 |  |
| `PACKET_TYPE_PARTY_COLOR` | 6 | 0 |  |
| `PACKET_TYPE_PARTY_PAWN_CREST` | 7 | 0 |  |
| `PACKET_TYPE_PARTY_PAWN_COLOR` | 8 | 0 |  |

### `sItemManager::EQUIP_HIDE_PACKET_TYPE`

3 enumerators, 2 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_HIDE_PACKET_TYPE_NONE` | 0 | 0 |  |
| `EQUIP_HIDE_PACKET_TYPE_HEAD` | 1 | 2 | `cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES`, `cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES` |
| `EQUIP_HIDE_PACKET_TYPE_LANTERN` | 2 | 1 | `cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES` |

### `sItemManager::EQUIP_HIDE_PACKET_PL_TYPE`

4 enumerators, 2 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_HIDE_PACKET_PL_TYPE_NONE` | 0 | 0 |  |
| `EQUIP_HIDE_PACKET_PL_TYPE_MY_PLAYER` | 1 | 2 | `cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES`, `cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES` |
| `EQUIP_HIDE_PACKET_PL_TYPE_MY_PAWN` | 2 | 1 | `cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES` |
| `EQUIP_HIDE_PACKET_PL_TYPE_OTHER` | 3 | 0 |  |

### `sItemManager::DealReqType`

2 enumerators, 0 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DEAL_BUY` | 0 | 0 |  |
| `DEAL_SELL` | 1 | 0 |  |

### `sItemManager::cShop::ShopType`

8 enumerators, 4 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SHOP_TYPE_ITEM` | 0 | 0 |  |
| `SHOP_TYPE_ARMS` | 1 | 2 | `uGUIShop::endSellCallBack`, `uGUIShop::evCtrlStartMockUp` |
| `SHOP_TYPE_MATERIAL` | 2 | 0 |  |
| `SHOP_TYPE_GENERAL` | 3 | 0 |  |
| `SHOP_TYPE_DOGMA01` | 4 | 2 | `uGUIShop::evBuy`, `uGUIShop::setup` |
| `SHOP_TYPE_DOGMA02` | 5 | 1 | `uGUIShop::evBuy` |
| `SHOP_TYPE_DOGMA03` | 6 | 2 | `uGUIShop::evBuy`, `uGUIShop::setup` |
| `SHOP_TYPE_NUM` | 7 | 0 |  |

### `sItemManager::cSortParam::SORT_TYPE`

10 enumerators, 8 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SORT_TYPE_NONE` | 0 | 0 |  |
| `SORT_TYPE_ID` | 1 | 2 | `sItemManager::cItemBag::sortStrageItem`, `uGUIItemBase01::evSortBest` |
| `SORT_TYPE_NAME` | 2 | 2 | `sItemManager::cItemBag::sortStrageItem`, `uGUIItemBase01::evSortSellName` |
| `SORT_TYPE_GRADE` | 3 | 1 | `sItemManager::cItemBag::sortStrageItem` |
| `SORT_TYPE_RANK` | 4 | 1 | `sItemManager::cItemBag::sortStrageItem` |
| `SORT_TYPE_SELL` | 5 | 1 | `sItemManager::cItemBag::sortStrageItem` |
| `SORT_TYPE_CATEGORY` | 6 | 1 | `sItemManager::cItemBag::sortStrageItem` |
| `SORT_TYPE_MATERIAL_PRI` | 7 | 2 | `sItemManager::cItemBag::sortStrageItem`, `uGUIItemBase01::evSortMaterialPri` |
| `SORT_TYPE_WEAPON_PRI` | 8 | 2 | `sItemManager::cItemBag::sortStrageItem`, `uGUIItemBase01::evSortWeaponPri` |
| `SORT_TYPE_NUM` | 9 | 0 |  |

### `sItemManager::cSortParam::SORT_DIR`

4 enumerators, 1 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SORT_DIR_NONE` | 0 | 0 |  |
| `SORT_DIR_DEC` | 1 | 0 |  |
| `SORT_DIR_INC` | 2 | 13 | `sItemManager::cSortParam::sortByArmsItemCategory`, `sItemManager::cSortParam::sortByCustomSort`, `sItemManager::cSortParam::sortByGrade` |
| `SORT_DIR_NUM` | 3 | 0 |  |

### `sItemManager::cItemBag::ITEM_CATEGORY`

9 enumerators, 9 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ITEM_CATEGORY_NONE` | 0 | 4 | `nGUIItem::getCategoryStartIndex`, `sItemManager::cItemBag::convServerSlotType`, `sItemManager::cItemBag::getStorageCategotyToItemCategory` |
| `ITEM_CATEGORY_USE_ITEM` | 1 | 9 | `cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer`, `sItemManager::cItemBag::convServerSlotType`, `sItemManager::cItemBag::getEmptySlotNum` |
| `ITEM_CATEGORY_MATERIAL_ITEM` | 2 | 11 | `cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer`, `sItemManager::cItemBag::convServerSlotType`, `sItemManager::cItemBag::getEmptySlotNum` |
| `ITEM_CATEGORY_ARMS_ITEM` | 3 | 10 | `cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer`, `sItemManager::cItemBag::convServerSlotType`, `sItemManager::cItemBag::getEmptySlotNum` |
| `ITEM_CATEGORY_KEY_ITEM` | 4 | 10 | `cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer`, `sItemManager::cItemBag::convServerSlotType`, `sItemManager::cItemBag::getEmptySlotNum` |
| `ITEM_CATEGORY_JOB_ITEM` | 5 | 9 | `cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer`, `sItemManager::cItemBag::convServerSlotType`, `sItemManager::cItemBag::getEmptySlotNum` |
| `ITEM_CATEGORY_EQUIP_ITEM` | 8 | 5 | `cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer`, `sItemManager::cItemBag::getStorageCategotyToItemCategory`, `sItemManager::createItemSlot` |
| `ITEM_CATEGORY_ALL_ITEM` | 9 | 19 | `cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer`, `nGUIItem::cItemList::loadList`, `sItemManager::cItemBag::convServerSlotType` |
| `ITEM_CATEGORY_NONE_ITEM` | -1 | 1 | `sItemManager::cItemBag::getEmptySlotNumWhenItemAdd` |

### `sItemManager::cItemBag::UPGRADE_RESULT`

4 enumerators, 0 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `UPGRADE_RESULT_NONE` | 0 | 0 |  |
| `UPGRADE_RESULT_PL` | 1 | 0 |  |
| `UPGRADE_RESULT_PAWN` | 2 | 0 |  |
| `UPGRADE_RESULT_NUM` | 3 | 0 |  |

### `sCraftManager::CRAFT_RESULT`

3 enumerators, 2 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RESULT_NONE` | 0 | 23 | `cEditChargeInfoUpdator::cEditChargeInfoUpdator`, `cEditChargeInfoUpdator::init`, `cEditChargeInfoUpdator::isEnd` |
| `RESULT_MOVE` | 1 | 0 |  |
| `RESULT_EXIT` | 2 | 132 | `aLogo::move`, `aStage::isEndCreditGUI`, `cCycleQuestManagerBase::drawResult` |

### `sCraftManager::RESULT`

4 enumerators, 3 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RESULT_WAIT` | 0 | 3 | `cSystemCheck::cSystemCheck`, `cSystemCheck::init`, `sCraftManager::sCraftManager` |
| `RESULT_SUCCESS` | 1 | 1 | `aInit::move` |
| `RESULT_SERVER_ERROR` | 2 | 2 | `cMenuServerList::moveServerList`, `uGUIServerSelectBase::updateWaitServer` |
| `RESULT_REQ_ERROR` | 3 | 0 |  |

### `sCraftManager::MENU_TYPE`

8 enumerators, 4 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MENU_TYPE_NONE` | 0 | 1 | `sCraftManager::sCraftManager` |
| `MENU_TYPE_CREATE` | 1 | 0 |  |
| `MENU_TYPE_UPGRADE` | 2 | 0 |  |
| `MENU_TYPE_ELEMENT` | 3 | 1 | `sCraftManager::cCraftPawnCtrl::isElementGold` |
| `MENU_TYPE_COLOR` | 4 | 1 | `sCraftManager::cCraftPawnCtrl::isColorGold` |
| `MENU_TYPE_POINT` | 5 | 0 |  |
| `MENU_TYPE_TASK` | 6 | 0 |  |
| `MENU_TYPE_NUM` | 7 | 1 | `uGUIMissionInfo::settingItemInit` |

### `sCraftManager::COLOR_REGULATE_STATE`

6 enumerators, 5 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `COLOR_REGULATE_STATE_NONE` | 0 | 5 | `sCraftManager::initCraftRegulate`, `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::reqCraftColorRegulateItemList` |
| `COLOR_REGULATE_STATE_REQUEST` | 1 | 3 | `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::reqCraftColorRegulateItemList`, `sCraftManager::setCraftColorRegulateItemList` |
| `COLOR_REGULATE_STATE_COMPLETE` | 2 | 3 | `cMenuCraftMenu::moveCraftMenu`, `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::setCraftColorRegulateItemList` |
| `COLOR_REGULATE_STATE_CANCEL` | 3 | 3 | `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::reqCraftColorRegulateItemList`, `sCraftManager::setCraftColorRegulateItemList` |
| `COLOR_REGULATE_STATE_ERROR` | 4 | 4 | `cMenuCraftMenu::moveCraftMenu`, `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::reqCraftColorRegulateItemList` |
| `COLOR_REGULATE_NUM` | 5 | 0 |  |

### `sCraftManager::IR_REDUCTION_DATA_STATE`

6 enumerators, 5 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `IR_REDUCTION_DATA_STATE_NONE` | 0 | 5 | `sCraftManager::initCraftIrReductionData`, `sCraftManager::releaseCraftIrReductionDataList`, `sCraftManager::reqCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_REQUEST` | 1 | 3 | `sCraftManager::releaseCraftIrReductionDataList`, `sCraftManager::reqCraftIrReductionDataList`, `sCraftManager::setCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_COMPLETE` | 2 | 3 | `cMenuCraftMenu::moveCraftMenu`, `sCraftManager::releaseCraftIrReductionDataList`, `sCraftManager::setCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_CANCEL` | 3 | 3 | `sCraftManager::releaseCraftIrReductionDataList`, `sCraftManager::reqCraftIrReductionDataList`, `sCraftManager::setCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_ERROR` | 4 | 4 | `cMenuCraftMenu::moveCraftMenu`, `cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES`, `sCraftManager::releaseCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_NUM` | 5 | 0 |  |

### `sCraftManager::RECIPE_TYPE`

5 enumerators, 2 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RECIPE_TYPE_CREATE` | 0 | 15 | `cCraftRecipe::getCapRecipeFromCapLv`, `cCraftRecipe::getCapRecipeFromLimit`, `cCraftRecipe::getCreateRecipeList` |
| `RECIPE_TYPE_UPGRADE` | 1 | 10 | `cCraftRecipe::createUpGradeListCategory`, `cCraftRecipe::getRecipeList`, `cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES` |
| `RECIPE_TYPE_ELEMENT` | 2 | 0 |  |
| `RECIPE_TYPE_COLOR` | 3 | 0 |  |
| `RECIPE_TYPE_NUM` | 4 | 0 |  |

### `sCraftManager::RECIPE_QUE_STATE`

4 enumerators, 2 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RECIPE_QUE_STATE_FAILED` | -1 | 0 |  |
| `RECIPE_QUE_STATE_CONTINUE` | 0 | 0 |  |
| `RECIPE_QUE_STATE_SUCCESS` | 1 | 1 | `cMenuCraftMenu::moveCraftMenu` |
| `RECIPE_QUE_STATE_EXIT` | 2 | 1 | `cMenuCraftMenu::moveCraftMenu` |

### `sCraftManager::RECIPE_REQ_STATE`

4 enumerators, 3 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RECIPE_REQ_STATE_NONE` | 0 | 0 |  |
| `RECIPE_REQ_STATE_SUCCESS` | 1 | 1 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer` |
| `RECIPE_REQ_STATE_ERROR` | 2 | 1 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer` |
| `RECIPE_REQ_STATE_END` | 3 | 1 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer` |

### `sCraftManager::BAGGAGE_MATERIAL_STATE`

5 enumerators, 0 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BAGGAGE_MATERIAL_STATE_NONE` | 0 | 0 |  |
| `BAGGAGE_MATERIAL_STATE_WAIT` | 1 | 0 |  |
| `BAGGAGE_MATERIAL_STATE_SUCCESS` | 2 | 0 |  |
| `BAGGAGE_MATERIAL_STATE_ERROR` | 3 | 0 |  |
| `BAGGAGE_MATERIAL_STATE_NUM` | 4 | 0 |  |

### `sCraftManager::ADD_EXP_RNO`

1 enumerator, 0 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ADD_EXP_RNO_INIT` | 0 | 0 |  |

### `sCraftManager::SORT_DIR`

2 enumerators, 1 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DEC_DIR` | 0 | 0 |  |
| `INC_DIR` | 1 | 2 | `cCraftRecipe::sortByCategory`, `uGUIBazaarItemSearch::sortByID` |

### `sCraftManager::cCraftPawnCtrl::RESULT`

3 enumerators, 3 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CRAFT_REQ_RESULT_WAIT` | 0 | 13 | `sCraftManager::cCraftPawnCtrl::cCraftPawnCtrl`, `sCraftManager::cCraftPawnCtrl::cancelCraftReq`, `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult` |
| `CRAFT_REQ_RESULT_SUCCESS` | 1 | 5 | `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack`, `sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult` |
| `CRAFT_REQ_RESULT_ERROR` | 2 | 11 | `sCraftManager::cCraftPawnCtrl::cancelCraftReq`, `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack` |

### `sCraftManager::cCraftRankUp::RESULT`

3 enumerators, 3 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CRAFT_REQ_RESULT_WAIT` | 0 | 13 | `sCraftManager::cCraftPawnCtrl::cCraftPawnCtrl`, `sCraftManager::cCraftPawnCtrl::cancelCraftReq`, `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult` |
| `CRAFT_REQ_RESULT_SUCCESS` | 1 | 5 | `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack`, `sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult` |
| `CRAFT_REQ_RESULT_ERROR` | 2 | 11 | `sCraftManager::cCraftPawnCtrl::cancelCraftReq`, `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack` |

### `sCraftManager::cCraftRecipeControl::RECIPE_STATE`

4 enumerators, 4 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RECIPE_STATE_NONE` | 0 | 1 | `sCraftManager::cCraftRecipeControl::init` |
| `RECIPE_STATE_LOADING` | 1 | 2 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer`, `sCraftManager::reqCraftRecipeQue` |
| `RECIPE_STATE_LOAD_END` | 2 | 3 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer`, `sCraftManager::cCraftRecipeControl::setGradeupRecipe`, `sCraftManager::reqCraftRecipeQue` |
| `RECIPE_STATE_END` | 3 | 6 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer`, `cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES`, `cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES` |

### `nCharacterData::ARROW_EQUIP`

4 enumerators, 3 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ARROW_EQUIP_NONE` | 0 | 1 | `cEquipData::setArrowEquip` |
| `ARROW_EQUIP_1` | 1 | 7 | `cEquipData::getEquip`, `cEquipData::setEquip`, `cGUIUtility::GetJobItemEquipInfo` |
| `ARROW_EQUIP_2` | 2 | 7 | `cEquipData::getEquip`, `cEquipData::setEquip`, `cGUIUtility::GetJobItemEquipInfo` |
| `ARRWO_EQUIP_NUM` | 2 | 0 |  |

### `nCharacterData::EQUIP_CATEGORY`

14 enumerators, 14 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_CATEGORY_TOP` | 0 | 1 | `cEquipData::convSlotTypeToEquipCate` |
| `EQUIP_CATEGORY_WEP_MAIN` | 1 | 5 | `cCraftRecipe::convIndexToEquipCategory`, `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName` |
| `EQUIP_CATEGORY_WEP_SUB` | 2 | 4 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::setupGradeIcon` |
| `EQUIP_CATEGORY_ARMOR_HELM` | 3 | 3 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::setupGradeIcon` |
| `EQUIP_CATEGORY_ARMOR_BODY` | 4 | 4 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::setupGradeIcon` |
| `EQUIP_CATEGORY_WEAR_BODY` | 5 | 3 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::setupGradeIcon` |
| `EQUIP_CATEGORY_ARMOR_ARM` | 6 | 3 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::setupGradeIcon` |
| `EQUIP_CATEGORY_ARMOR_LEG` | 7 | 3 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::setupGradeIcon` |
| `EQUIP_CATEGORY_WEAR_LEG` | 8 | 3 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::setupGradeIcon` |
| `EQUIP_CATEGORY_ACCESSORY` | 9 | 3 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::setupGradeIcon` |
| `EQUIP_CATEGORY_JEWELRY` | 10 | 4 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::makeItemNameWithGrade` |
| `EQUIP_CATEGORY_LANTERN` | 11 | 4 | `cEquipData::convSlotTypeToEquipCate`, `cGUIUtility::GetItemEquipCategoryName`, `cGUIUtility::makeItemNameWithGrade` |
| `EQUIP_CATEGORY_COSTUME` | 12 | 1 | `uGUICraft::setupUpGradeItemRecipeList` |
| `EQUIP_CATEGORY_END` | 13 | 3 | `rItemList::rItemParam::isArmor`, `rItemList::rItemParam::isWeapon`, `uMockUpModel::setEquip` |

### `nCharacterData::EQUIP_SLOT_TYPE`

26 enumerators, 24 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_SLOT_TYPE_START` | 0 | 22 | `cEquipData::convEquipCateToSlotType`, `uGUIArisenCard::updateEquipCursor`, `uGUIBoxGachaInfo::updateDetail` |
| `EQUIP_SLOT_WEAPON_TOP` | 1 | 2 | `cEquipData::convEquipCateToSlotType`, `cEquipData::convIndexToEquipCate` |
| `EQUIP_SLOT_WEP_MAIN` | 1 | 13 | `cEquipData::getEquip`, `cEquipData::getEquipParam`, `cEquipData::isEquipChange` |
| `EQUIP_SLOT_WEP_SUB` | 2 | 12 | `cEquipData::convEquipCateToSlotType`, `cEquipData::getEquip`, `cEquipData::getEquipParam` |
| `EQUIP_SLOT_WEP_END` | 3 | 2 | `cEquipData::convEquipCateToSlotType`, `cpEquip::removeEquip` |
| `EQUIP_SLOT_PROTECTOR_TOP` | 3 | 2 | `sNpcManager::setChangeEquipMyRoom`, `uHuman::createArmorUnit` |
| `EQUIP_SLOT_ARMOR_HELM` | 3 | 8 | `cPlayerLoadManager::loadComplete`, `sGUIExt::setChangeEquipParam`, `uGUIPopItemSelect::isStoragePossible` |
| `EQUIP_SLOT_ARMOR_BODY` | 4 | 9 | `cEquipData::convEquipCateToSlotType`, `cEquipData::getEquip`, `cEquipData::getEquipParam` |
| `EQUIP_SLOT_WEAR_BODY` | 5 | 6 | `cEquipData::convEquipCateToSlotType`, `cPlayerLoadManager::loadComplete`, `cPlayerLoadManager::requestHumanEnemyEquipRes` |
| `EQUIP_SLOT_ARMOR_ARM` | 6 | 4 | `cEquipData::convEquipCateToSlotType`, `sGUIExt::setChangeEquipParam`, `uGUIPopItemSelect::isStoragePossible` |
| `EQUIP_SLOT_ARMOR_LEG` | 7 | 4 | `cEquipData::convEquipCateToSlotType`, `sGUIExt::setChangeEquipParam`, `uGUIPopItemSelect::isStoragePossible` |
| `EQUIP_SLOT_WEAR_LEG` | 8 | 4 | `cEquipData::convEquipCateToSlotType`, `sGUIExt::setChangeEquipParam`, `uGUIPopItemSelect::isStoragePossible` |
| `EQUIP_SLOT_ACCESSORY` | 9 | 5 | `cEquipData::convEquipCateToSlotType`, `sGUIExt::setChangeEquipParam`, `sNpcManager::setChangeEquipMyRoom` |
| `EQUIP_SLOT_JEWELRY1` | 10 | 9 | `cEquipData::convEquipCateToSlotType`, `cEquipData::getJewelryKindNum`, `cGUIUtility::isEnableEquipIcon` |
| `EQUIP_SLOT_JEWELRY2` | 11 | 6 | `cEquipData::getJewelryKindNum`, `cGUIUtility::isEnableEquipIcon`, `sGUIExt::setChangeEquipParam` |
| `EQUIP_SLOT_JEWELRY3` | 12 | 6 | `cEquipData::getJewelryKindNum`, `cGUIUtility::isEnableEquipIcon`, `sGUIExt::setChangeEquipParam` |
| `EQUIP_SLOT_JEWELRY4` | 13 | 6 | `cEquipData::getJewelryKindNum`, `cGUIUtility::isEnableEquipIcon`, `sGUIExt::setChangeEquipParam` |
| `EQUIP_SLOT_JEWELRY5` | 14 | 7 | `cEquipData::getJewelryKindNum`, `cGUIUtility::isEnableEquipIcon`, `sGUIExt::setChangeEquipParam` |
| `EQUIP_SLOT_LANTERN` | 15 | 12 | `cEquipData::convEquipCateToSlotType`, `cEquipData::getEquip`, `cEquipData::getEquipParam` |
| `EQUIP_SLOT_PROTECTOR_END` | 16 | 0 |  |
| `EQUIP_SLOT_TYPE_NUM` | 16 | 1 | `uHuman::createArmorUnit` |
| `EQUIP_SLOT_JOB_START` | 17 | 2 | `uGUIPopItemSelect::addInfoFromBagType`, `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_JOB_ITEM_A` | 17 | 9 | `cEquipData::getEquip`, `cEquipData::getEquipParam`, `cEquipData::setEquip` |
| `EQUIP_SLOT_JOB_ITEM_B` | 18 | 9 | `cEquipData::getEquip`, `cEquipData::getEquipParam`, `cEquipData::setEquip` |
| `EQUIP_SLOT_JOB_END` | 19 | 2 | `uGUIPopItemSelect::addInfoFromBagType`, `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_TYPE_END` | 19 | 0 |  |

### `nCharacterData::EQUIP_TYPE`

3 enumerators, 3 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_TYPE_PERFORMANCE` | 0 | 12 | `cEquipData::condisionReset`, `cEquipData::getEquip`, `cEquipData::getEquipParam` |
| `EQUIP_TYPE_VISUAL` | 1 | 10 | `cEquipData::condisionReset`, `cEquipData::getEquip`, `cEquipData::getEquipParam` |
| `EQUIP_TYPE_NUM` | 2 | 5 | `cEquipData::init`, `cEquipData::retEquipToCharacterData`, `cEquipData::setEquip` |

### `nCharacterData::FLAG_BIT`

3 enumerators, 1 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_IS_EQUIP` | 0 | 0 |  |
| `FLAG_IS_NOT_CALC` | 1 | 2 | `cEquipData::setEquip`, `cEquipData::setEquipNoItemParam` |
| `FLAG_MAX` | 2 | 0 |  |

### `nCharacterData::ITEM_BAG_TYPE`

8 enumerators, 8 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ITEM_BAG_TYPE_STORAGE` | 0 | 42 | `cMenuGetItemListToServer::initGetItemListToServer`, `cTalkStateCreateMyPawn::routineCheck`, `nGUIItem::cItem::getItemBagType` |
| `ITEM_BAG_TYPE_PL` | 1 | 49 | `cMenuGetItemListToServer::initGetItemListToServer`, `cQuestDeliverManager::deliverItem`, `cQuestTask::cQuestProcess::checkIsFullBag` |
| `ITEM_BAG_TYPE_EX_STORAGE` | 2 | 26 | `cMenuGetItemListToServer::initGetItemListToServer`, `cTalkStateCreateMyPawn::routineCheck`, `sBazaarManager::reqStartExhibitItem` |
| `ITEM_BAG_TYPE_TEMPORARY` | 3 | 8 | `cMenuGetItemListToServer::initGetItemListToServer`, `sCraftManager::createProcessItemList`, `sItemManager::cItemBag::getStorageCategotyToItemCategory` |
| `ITEM_BAG_TYPE_POST` | 4 | 9 | `cSeedGameSvConnection::OnPacket_S2C_GET_POST_ITEM_LIST_RES`, `sItemManager::getItemBagType`, `sItemManager::getItemBagTypeToServer` |
| `ITEM_BAG_TYPE_BAGGAGE_FREE` | 5 | 12 | `cCraftRecipe::createUpGradeListCategory`, `sCraftManager::cCraftPawnCtrl::createCraftColorList`, `sCraftManager::createPlusItemListSub` |
| `ITEM_BAG_TYPE_BAGGAGE_RENTAL01` | 6 | 11 | `cCraftRecipe::createUpGradeListCategory`, `sCraftManager::cCraftPawnCtrl::createCraftColorList`, `sCraftManager::createPlusItemListSub` |
| `ITEM_BAG_TYPE_MAX` | 7 | 15 | `cMenuGetItemBaggageListToServer::initGetItemBaggageListToServer`, `cMenuGetItemListToServer::initGetItemListToServer`, `sItemManager::getItemBagType` |

### `nCharacterData::MESSAGE_LINK`

17 enumerators, 0 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MESSAGE_LINK_PAD_UP` | 0 | 0 |  |
| `MESSAGE_LINK_PAD_DOWN` | 1 | 0 |  |
| `MESSAGE_LINK_PAD_LEFT` | 2 | 0 |  |
| `MESSAGE_LINK_PAD_RIGHT` | 3 | 0 |  |
| `MESSAGE_LINK_DUMMY04` | 4 | 0 |  |
| `MESSAGE_LINK_DUMMY05` | 5 | 0 |  |
| `MESSAGE_LINK_DUMMY06` | 6 | 0 |  |
| `MESSAGE_LINK_DUMMY07` | 7 | 0 |  |
| `MESSAGE_LINK_DUMMY08` | 8 | 0 |  |
| `MESSAGE_LINK_DUMMY09` | 9 | 0 |  |
| `MESSAGE_LINK_DUMMY10` | 10 | 0 |  |
| `MESSAGE_LINK_DUMMY11` | 11 | 0 |  |
| `MESSAGE_LINK_DUMMY12` | 12 | 0 |  |
| `MESSAGE_LINK_DUMMY13` | 13 | 0 |  |
| `MESSAGE_LINK_DUMMY14` | 14 | 0 |  |
| `MESSAGE_LINK_DUMMY15` | 15 | 0 |  |
| `MESSAGE_LINK_MAX` | 16 | 0 |  |

### `cCraftRecipe::RECIPE_TYPE`

2 enumerators, 2 named by a rendered body; header `cCraftRecipe.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RECIPE_TYPE_CREATE` | 0 | 15 | `cCraftRecipe::getCapRecipeFromCapLv`, `cCraftRecipe::getCapRecipeFromLimit`, `cCraftRecipe::getCreateRecipeList` |
| `RECIPE_TYPE_UPGRADE` | 1 | 10 | `cCraftRecipe::createUpGradeListCategory`, `cCraftRecipe::getRecipeList`, `cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES` |

### `cCraftRecipe::SORT_DIR`

2 enumerators, 1 named by a rendered body; header `cCraftRecipe.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DEC_DIR` | 0 | 0 |  |
| `INC_DIR` | 1 | 2 | `cCraftRecipe::sortByCategory`, `uGUIBazaarItemSearch::sortByID` |

### `rCraftRecipe::NPC_ACTION`

5 enumerators, 4 named by a rendered body; header `rCraftRecipe.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NPC_ACTION_NONE` | 0 | 4 | `rCraftRecipe::cCraftRecipe::cCraftRecipe`, `sCraftManager::cCraftRecipeControl::setCreateRecipeSub`, `sCraftManager::cCraftRecipeControl::setGradeupRecipe` |
| `NPC_ACTION_STITHY` | 1 | 1 | `uStageCraftPawnCtrl::updateWorkPawnList` |
| `NPC_ACTION_DESK` | 2 | 1 | `uStageCraftPawnCtrl::updateWorkPawnList` |
| `NPC_ACTION_COOK` | 3 | 1 | `uStageCraftPawnCtrl::updateWorkPawnList` |
| `NPC_ACTION_NUM` | 4 | 0 |  |

### `nGUIItem::EQUIP_INFO`

4 enumerators, 0 named by a rendered body; header `nGUIItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_INFO_EQUIP` | 0 | 0 |  |
| `EQUIP_INFO_CANT_EQUIP` | 1 | 0 |  |
| `EQUIP_INFO_UNEQUIP` | 2 | 0 |  |
| `EQUIP_INFO_ERROR` | 3 | 0 |  |

### `nGUIItem::LOAD_FROM`

4 enumerators, 3 named by a rendered body; header `nGUIItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LOAD_FROM_NONE` | 0 | 1 | `nGUIItem::cItem::init` |
| `LOAD_FROM_BAG` | 1 | 1 | `nGUIItem::cItem::discard` |
| `LOAD_FROM_OM` | 2 | 1 | `nGUIItem::cItemList::loadList` |
| `LOAD_FROM_TMP` | 3 | 0 |  |

### `nGUIItem::RET_TYPE`

4 enumerators, 3 named by a rendered body; header `nGUIItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RET_TYPE_NONE` | 0 | 10 | `nGUIItem::cItem::discard`, `nGUIItem::cItem::equip`, `nGUIItem::cItem::equipOff` |
| `RET_TYPE_ERROR` | 1 | 17 | `nGUIItem::cItem::discard`, `nGUIItem::cItem::equip`, `nGUIItem::cItem::equipOff` |
| `RET_TYPE_ALL_USE` | 2 | 2 | `nGUIItem::cItem::discard`, `nGUIItem::cItem::use` |
| `RET_TYPE_WAIT_SERVER` | 3 | 0 |  |

### `nItem::E_STORAGE_TYPE`

42 enumerators, 24 named by a rendered body; header `Protocol/PacketData/Item.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STORAGE_TYPE_INVALID` | 0 | 23 | `cMenuBaggageMenu::moveBaggageMenu`, `cSeedGameSvConnection::OnPacket_S2C_SWITCH_STORAGE_NTC`, `nGUIItem::cItem::init` |
| `STORAGE_TYPE_TOP` | 1 | 2 | `sItemManager::cItemBag::convServerSlotType`, `sItemManager::getEnableUseItemStorage` |
| `STORAGE_TYPE_BAG_USE` | 1 | 11 | `cMenuBaggageMenu::initBaggageMenu`, `cMenuBaggageMenu::moveBaggageMenu`, `cMenuGetItemListToServer::initGetItemListToServer` |
| `STORAGE_TYPE_BAG_MATERIAL` | 2 | 9 | `cMenuGetItemListToServer::initGetItemListToServer`, `cSeedGameSvConnection::OnPacket_S2C_EXTEND_ITEM_SLOT_NTC`, `nGUIItem::cItem::getLimitNum` |
| `STORAGE_TYPE_BAG_EQUIP` | 3 | 8 | `cMenuGetItemListToServer::initGetItemListToServer`, `cSeedGameSvConnection::OnPacket_S2C_EXTEND_ITEM_SLOT_NTC`, `nGUIItem::cItem::getLimitNum` |
| `STORAGE_TYPE_NO_USE_0` | 4 | 0 |  |
| `STORAGE_TYPE_NO_USE_1` | 5 | 0 |  |
| `STORAGE_TYPE_NO_USE_2` | 6 | 1 | `sItemManager::slotControlItemFunc` |
| `STORAGE_TYPE_KEY` | 7 | 6 | `cMenuGetItemListToServer::initGetItemListToServer`, `cSeedGameSvConnection::OnPacket_S2C_EXTEND_ITEM_SLOT_NTC`, `sItemManager::cItemBag::convServerSlotType` |
| `STORAGE_TYPE_REWARD` | 8 | 1 | `sItemManager::getItemNetStorageType` |
| `STORAGE_TYPE_NO_USE_3` | 9 | 0 |  |
| `STORAGE_TYPE_NO_USE_4` | 10 | 0 |  |
| `STORAGE_TYPE_CHAR_EQUIP` | 11 | 1 | `sItemManager::cItemBag::convServerSlotType` |
| `STORAGE_TYPE_PAWN_EQUIP` | 12 | 1 | `sItemManager::cItemBag::convServerSlotType` |
| `STORAGE_TYPE_BAG_JOB` | 13 | 8 | `cMenuGetItemListToServer::initGetItemListToServer`, `cSeedGameSvConnection::OnPacket_S2C_EXTEND_ITEM_SLOT_NTC`, `nGUIItem::cItem::getLimitNum` |
| `STORAGE_TYPE_NO_USE_5` | 14 | 0 |  |
| `STORAGE_TYPE_POST` | 15 | 16 | `nGUIItem::cItem::getItemBagType`, `nGUIItem::cItem::sendItem`, `nGUIItem::cItemList::discard` |
| `STORAGE_TYPE_STORAGE_ALL` | 16 | 19 | `cMenuGetItemListToServer::initGetItemListToServer`, `cSeedGameSvConnection::OnPacket_S2C_EXTEND_ITEM_SLOT_NTC`, `nGUIItem::cItem::getItemBagType` |
| `STORAGE_TYPE_STORAGE_EX1_ALL` | 17 | 25 | `cMenuGetItemListToServer::initGetItemListToServer`, `nGUIItem::cItem::getItemBagType`, `nGUIItem::cItem::getLimitNum` |
| `STORAGE_TYPE_NO_USE_6` | 18 | 0 |  |
| `STORAGE_TYPE_CHAR_VISUAL_EQUIP` | 19 | 1 | `sItemManager::cItemBag::convServerSlotType` |
| `STORAGE_TYPE_PAWN_VISUAL_EQUIP` | 20 | 1 | `sItemManager::cItemBag::convServerSlotType` |
| `STORAGE_TYPE_OLD_TEMPORARY_USE_BAG` | 21 | 0 |  |
| `STORAGE_TYPE_CRAFT_RECIPE` | 22 | 0 |  |
| `STORAGE_TYPE_TEMPORARY_USE_BAG` | 23 | 8 | `cMenuGetItemListToServer::initGetItemListToServer`, `sItemManager::cItemBag::convServerSlotType`, `sItemManager::getItemBagGroupeType` |
| `STORAGE_TYPE_PROFILE_BG` | 24 | 0 |  |
| `STORAGE_TYPE_EDIT_PARTS` | 25 | 0 |  |
| `STORAGE_TYPE_EMOTION` | 26 | 0 |  |
| `STORAGE_TYPE_ABILITY` | 27 | 0 |  |
| `STORAGE_TYPE_PAWN_TALK` | 28 | 0 |  |
| `STORAGE_TYPE_BAGGAGE` | 29 | 3 | `cSeedGameSvConnection::OnPacket_S2C_EXTEND_ITEM_SLOT_NTC`, `nGUIItem::cItem::getItemBagType`, `sItemManager::cItemBag::convServerSlotType` |
| `STORAGE_TYPE_BAGGAGE_FREE` | 30 | 13 | `cMenuBaggageMenu::initBaggageMenu`, `cMenuBaggageMenu::moveBaggageMenu`, `nGUIItem::cItem::getItemBagType` |
| `STORAGE_TYPE_BAGGAGE_RENTAL01` | 31 | 11 | `nGUIItem::cItem::getItemBagType`, `sItemManager::cItemBag::convServerSlotType`, `sItemManager::getItemBagGroupeType` |
| `STORAGE_TYPE_FURNITURE` | 32 | 0 |  |
| `STORAGE_TYPE_BAGGAGE_RENTAL02` | 33 | 4 | `sItemManager::cItemBag::convServerSlotType`, `sItemManager::getItemBagGroupeType`, `sItemManager::getItemNetStorageType` |
| `STORAGE_TYPE_MAX` | 34 | 1 | `sItemManager::getItemNetStorageType` |
| `STORAGE_TYPE_NUM` | 33 | 0 |  |
| `STORAGE_TYPE_GROUP_BAG` | 220 | 26 | `sBazaarManager::createAnExhibitItemProceedsList`, `sItemManager::buyGoodsFunc`, `sItemManager::getAreaMasterSupplyFunc` |
| `STORAGE_TYPE_GROUP_STORAGE` | 221 | 19 | `sBazaarManager::createAnExhibitItemProceedsList`, `sItemManager::buyGoodsFunc`, `sItemManager::getAreaMasterSupplyFunc` |
| `STORAGE_TYPE_GROUP_ASSETS` | 222 | 0 |  |
| `STORAGE_TYPE_GROUP_USABLE` | 223 | 0 |  |
| `STORAGE_TYPE_GROUP_ALL_USABLE` | 224 | 0 |  |

### `nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE`

31 enumerators, 31 named by a rendered body; header `Protocol/PacketData/Craft.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CRAFT_RECIPE_CATEGORY_TYPE_NONE` | 0 | 4 | `cCraftRecipe::createRecipeList`, `cCraftRecipe::createUpGradeList`, `cMenuCraftMenu::moveCraftMenu` |
| `CRAFT_RECIPE_CATEGORY_TYPE_TOP` | 1 | 1 | `sCraftManager::initCraftRecipeAll` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_SWORD` | 1 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_SHIELD` | 2 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_BOW` | 3 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_WAND` | 4 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_SHIELD_L` | 5 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_MACE` | 6 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_DAGGER` | 7 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_WAND_DX` | 8 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_BOW_MG` | 9 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_GSWORD` | 10 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_GUN` | 11 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_LANCE` | 12 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_HELM` | 13 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_BODY` | 14 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_ARM` | 15 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_LEG` | 16 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEAR_BODY` | 17 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEAR_LEG` | 18 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_OVER_WEAR` | 19 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_JEWELRY` | 20 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_LANTERN` | 21 | 2 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_COSTUME` | 22 | 4 | `cCraftRecipe::getCreateRecipeList`, `cCraftRecipe::getRecipeList`, `sCraftManager::convRecipeCategory` |
| `CRAFT_RECIPE_CATEGORY_TYPE_USE` | 23 | 3 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::convRecipeCategory`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_JOB` | 24 | 3 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::convRecipeCategory`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_MATERIAL` | 25 | 3 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::convRecipeCategory`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_LIMIT_BREAK` | 26 | 4 | `cCraftRecipe::getCreateRecipeList`, `cMenuCraftMenu::moveCraftMenu`, `sCraftManager::cCraftRecipeControl::setCreateRecipeSub` |
| `CRAFT_RECIPE_CATEGORY_TYPE_FURNITURE` | 27 | 3 | `cCraftRecipe::getCreateRecipeList`, `sCraftManager::convRecipeCategory`, `sCraftManager::isCraftRecipeLoadEnd` |
| `CRAFT_RECIPE_CATEGORY_TYPE_MAX` | 28 | 1 | `sCraftManager::initCraftRecipeAll` |
| `CRAFT_RECIPE_CATEGORY_TYPE_NUM` | 27 | 4 | `cCraftRecipe::getRecipeList`, `sCraftManager::clearCreateRecipeToBaggage`, `sCraftManager::clearGradeRecipeToBaggage` |

### `nCraft::E_CRAFT_TYPE`

4 enumerators, 4 named by a rendered body; header `Protocol/PacketData/Craft.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CRAFT_TYPE_CREATE` | 1 | 1 | `uGUICraft::updateAnalyze` |
| `CRAFT_TYPE_UPGRADE` | 2 | 1 | `uGUICraft::updateAnalyze` |
| `CRAFT_TYPE_ELEMENT` | 3 | 1 | `uGUICraft::updateAnalyze` |
| `CRAFT_TYPE_COLOR` | 4 | 1 | `uGUICraft::updateAnalyze` |
<!-- feature:items-enums end -->
