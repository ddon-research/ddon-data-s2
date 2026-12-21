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

10 enumerators, 1 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `USE_CATEGORY_DUMMY` | 0 | 0 |  |
| `USE_CATEGORY_NONE` | 1 | 0 |  |
| `USE_CATEGORY_THROW` | 2 | 1 | `nGUIItem::cItem::isThrowItem` |
| `USE_CATEGORY_MINE` | 3 | 0 |  |
| `USE_CATEGORY_LUMBER` | 4 | 0 |  |
| `USE_CATEGORY_KEY` | 5 | 0 |  |
| `USE_CATEGORY_JOBITEM` | 6 | 0 |  |
| `USE_CATEGORY_UNUSE` | 7 | 0 |  |
| `USE_CATEGORY_DOOR_KEY` | 8 | 0 |  |
| `USE_CATEGORY_NUM` | 9 | 0 |  |

### `rItemList::MATERIAL_CATEGORY`

33 enumerators, 1 named by a rendered body; header `rItemList.h`.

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
| `MATERIAL_CATEGORY_ELEMENT_WEP` | 24 | 0 |  |
| `MATERIAL_CATEGORY_ELEMENT_ARMOR` | 25 | 0 |  |
| `MATERIAL_CATEGORY_SPECIAL_WEP` | 26 | 0 |  |
| `MATERIAL_CATEGORY_SPECIAL_ARMOR` | 27 | 0 |  |
| `MATERIAL_CATEGORY_COLOR` | 28 | 1 | `sCraftManager::createColorItemList` |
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

9 enumerators, 4 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CATEGORY_NONE` | 0 | 1 | `nGUIItem::cItem::getCategory` |
| `CATEGORY_USE_ITEM` | 1 | 1 | `cCraftRecipe::convIndexToCategory` |
| `CATEGORY_MATERIAL_ITEM` | 2 | 0 |  |
| `CATEGORY_ARMS` | 3 | 1 | `uUIMockUp::changeEquip` |
| `CATEGORY_KEY_ITEM` | 4 | 0 |  |
| `CATEGORY_JOB_ITEM` | 5 | 1 | `uGUIPresetEquip::isEnableItem` |
| `CATEGORY_FURNITURE` | 6 | 0 |  |
| `CATEGORY_CRAFT_RECIPE` | 7 | 0 |  |
| `CATEGORY_NUM` | 8 | 0 |  |

### `rItemList::SEX_TYPE`

5 enumerators, 3 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SEX_TYPE_NONE` | 0 | 0 |  |
| `SEX_TYPE_BOTH` | 1 | 1 | `uGUIPresetEquip::isEnableItem` |
| `SEX_TYPE_MAN` | 2 | 1 | `uGUIPresetEquip::isEnableItem` |
| `SEX_TYPE_WOMAN` | 3 | 1 | `uGUIPresetEquip::isEnableItem` |
| `SEX_TYPE_NUM` | 4 | 0 |  |

### `rItemList::rParam::PARAM_KIND`

61 enumerators, 1 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `KIND_NONE` | 0 | 0 |  |
| `HP_RECOVER` | 1 | 0 |  |
| `ST_RECOVER` | 2 | 0 |  |
| `POISON_CLEAR` | 3 | 0 |  |
| `SlOW_CLEAR` | 4 | 0 |  |
| `SLEEP_CLEAR` | 5 | 0 |  |
| `STAN_CLEAR` | 6 | 0 |  |
| `WATER_CLEAR` | 7 | 0 |  |
| `OIL_CLEAR` | 8 | 0 |  |
| `SEAL_CLEAR` | 9 | 0 |  |
| `SOFTBODY_CLEAR` | 10 | 0 |  |
| `STONE_CLEAR` | 11 | 0 |  |
| `GOLD_CLEAR` | 12 | 0 |  |
| `SPREAD_CLEAR` | 13 | 0 |  |
| `FREEZE_CLEAR` | 14 | 0 |  |
| `FALLFIRE_CLEAR` | 15 | 0 |  |
| `FALLICE_CLEAR` | 16 | 0 |  |
| `FALLTHUNDER_CLEAR` | 17 | 0 |  |
| `FALLSAINT_CLEAR` | 18 | 0 |  |
| `FALLBLIND_CLEAR` | 19 | 0 |  |
| `FALLATTACK_CLEAR` | 20 | 0 |  |
| `FALLDEF_CLEAR` | 21 | 0 |  |
| `FALLMAGIC_CLEAR` | 22 | 0 |  |
| `FALLMAGICDEF_CLEAR` | 23 | 0 |  |
| `ATTACK_UP` | 24 | 0 |  |
| `DEFENCE_UP` | 25 | 0 |  |
| `MAGICATTACK_UP` | 26 | 0 |  |
| `MAGICDEFENSE_UP` | 27 | 0 |  |
| `POWERREV_UP` | 28 | 0 |  |
| `DURABILITY_UP` | 29 | 0 |  |
| `SPIRIT_UP` | 30 | 0 |  |
| `HP_UP` | 31 | 0 |  |
| `ENDURANCE_UP` | 32 | 0 |  |
| `BLIND_CLEAR` | 33 | 0 |  |
| `REVIVAL_ONE` | 34 | 0 |  |
| `REVIVAL_THREE` | 35 | 0 |  |
| `LANTERN_ON` | 36 | 0 |  |
| `GOLD_CHANGE` | 110 | 0 |  |
| `RIM_CHANGE` | 111 | 0 |  |
| `DOGMA_CHANGE` | 112 | 0 |  |
| `MEDAL_POISON` | 113 | 0 |  |
| `MEDAL_SLEEP` | 114 | 0 |  |
| `MEDAL_STAN` | 115 | 0 |  |
| `MEDAL_FALLFIRE` | 116 | 0 |  |
| `MEDAL_FALLICE` | 117 | 0 |  |
| `MEDAL_FALLTHUNDER` | 118 | 0 |  |
| `MEDAL_FALLSAINT` | 119 | 0 |  |
| `MEDAL_FALLBLIND` | 120 | 0 |  |
| `MEDAL_SEAL` | 121 | 0 |  |
| `MEDAL_STONE` | 122 | 0 |  |
| `MEDAL_GOLD` | 123 | 0 |  |
| `CURRENCY` | 124 | 1 | `sItemManager::getWalletItemToPoint` |
| `THUNDER_CLEAR` | 125 | 0 |  |
| `EROSION_CLEAR` | 126 | 0 |  |
| `EROSION_GUARD_UP` | 127 | 0 |  |
| `JOB_POINT` | 128 | 0 |  |
| `AREA_POINT` | 129 | 0 |  |
| `SKILL_LEARN` | 130 | 0 |  |
| `ABILITY_LEARN` | 131 | 0 |  |
| `PAWN_USE` | 132 | 0 |  |
| `KIND_NUM` | 133 | 0 |  |

### `rItemList::rParam::ELEMENT_PARAM_KIND`

90 enumerators, 0 named by a rendered body; header `rItemList.h`.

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
| `ELEMENT_PARAM_KIND_NUM` | 89 | 0 |  |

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

8 enumerators, 1 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_SUB_CATEGORY_NONE` | 0 | 1 | `rItemList::rItemParam::getEquipSubCategory` |
| `EQUIP_SUB_CATEGORY_TOP` | 1 | 0 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_COMMON` | 1 | 0 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_RING` | 2 | 0 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_BRACELET` | 3 | 0 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_PIERCE` | 4 | 0 |  |
| `EQUIP_SUB_CATEGORY_MAX` | 5 | 0 |  |
| `EQUIP_SUB_CATEGORY_NUM` | 4 | 0 |  |

### `rItemList::rItemParam::PHYSICAL_TYPE`

4 enumerators, 0 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PHYSICAL_TYPE_SWORD` | 0 | 0 |  |
| `PHYSICAL_TYPE_HIT` | 1 | 0 |  |
| `PHYSICAL_TYPE_ARROW` | 2 | 0 |  |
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

5 enumerators, 0 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_TYPE_SELL` | 0 | 0 |  |
| `FLAG_TYPE_BAZAAR` | 1 | 0 |  |
| `FLAG_TYPE_UNUSE_LOBBY` | 2 | 0 |  |
| `FLAG_TYPE_USE_NPC` | 3 | 0 |  |
| `FLAG_TYPE_NUM` | 4 | 0 |  |

### `rItemList::rItemParam::ELEMENT_TYPE`

7 enumerators, 4 named by a rendered body; header `rItemList.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ELEMENT_TYPE_NONE` | 0 | 0 |  |
| `ELEMENT_TYPE_FIRE` | 1 | 5 | `cShlParamElemntCover::createPropertyEffect`, `cShlParamElemntCover::createPropertySE`, `cpJob05::getEnchantType` |
| `ELEMENT_TYPE_ICE` | 2 | 5 | `cShlParamElemntCover::createPropertyEffect`, `cShlParamElemntCover::createPropertySE`, `cpJob05::getEnchantType` |
| `ELEMENT_TYPE_THUNDER` | 3 | 5 | `cShlParamElemntCover::createPropertyEffect`, `cShlParamElemntCover::createPropertySE`, `cpJob05::getEnchantType` |
| `ELEMENT_TYPE_SAINT` | 4 | 0 |  |
| `ELEMENT_TYPE_DARK` | 5 | 5 | `cShlParamElemntCover::createPropertyEffect`, `cShlParamElemntCover::createPropertySE`, `cpJob05::getEnchantType` |
| `ELEMENT_TYPE_NUM` | 6 | 0 |  |

### `sItemManager::SortType`

4 enumerators, 0 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SORT_NONE` | 0 | 0 |  |
| `SORT_ASC` | 1 | 0 |  |
| `SORT_DESC` | 2 | 0 |  |
| `SORT_NUM` | 3 | 0 |  |

### `sItemManager::STORAGE_FILLTER_TYPE`

11 enumerators, 2 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STORAGE_FILLTER_TYPE_ALL` | 0 | 1 | `uGUICraft::setupUpGradeResult` |
| `STORAGE_FILLTER_TYPE_CRAFT` | 1 | 0 |  |
| `STORAGE_FILLTER_TYPE_DELIVER` | 2 | 1 | `cQuestTask::cQuestProcess::checkHaveItemAllBag` |
| `STORAGE_FILLTER_TYPE_SHOP` | 3 | 0 |  |
| `SOTRAGE_FILLTER_TYPE_EQUIP` | 4 | 0 |  |
| `STORAGE_FILLTER_TYPE_POST` | 5 | 0 |  |
| `STORAGE_FILLTER_TYPE_BAGGAGE_FREE` | 6 | 0 |  |
| `STORAGE_FILLTER_TYPE_BAGGAGE` | 7 | 0 |  |
| `STORAGE_FILLTER_TYPE_ITEM_LIST` | 8 | 0 |  |
| `STORAGE_FILLTER_TYPE_LOGIN_LIST` | 9 | 0 |  |
| `STORAGE_FILLTER_TYPE_NUM` | 10 | 0 |  |

### `sItemManager::LIMIT_TYPE`

3 enumerators, 2 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LIMIT_TYPE_NONE` | 0 | 0 |  |
| `LIMIT_TYPE_OUT` | 1 | 1 | `sItemManager::isInGameLimitBagType` |
| `LIMIT_TYPE_IN` | 2 | 1 | `sItemManager::isInGameLimitBagType` |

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

8 enumerators, 0 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SHOP_TYPE_ITEM` | 0 | 0 |  |
| `SHOP_TYPE_ARMS` | 1 | 0 |  |
| `SHOP_TYPE_MATERIAL` | 2 | 0 |  |
| `SHOP_TYPE_GENERAL` | 3 | 0 |  |
| `SHOP_TYPE_DOGMA01` | 4 | 0 |  |
| `SHOP_TYPE_DOGMA02` | 5 | 0 |  |
| `SHOP_TYPE_DOGMA03` | 6 | 0 |  |
| `SHOP_TYPE_NUM` | 7 | 0 |  |

### `sItemManager::cSortParam::SORT_TYPE`

10 enumerators, 4 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SORT_TYPE_NONE` | 0 | 0 |  |
| `SORT_TYPE_ID` | 1 | 1 | `uGUIItemBase01::evSortBest` |
| `SORT_TYPE_NAME` | 2 | 1 | `uGUIItemBase01::evSortSellName` |
| `SORT_TYPE_GRADE` | 3 | 0 |  |
| `SORT_TYPE_RANK` | 4 | 0 |  |
| `SORT_TYPE_SELL` | 5 | 0 |  |
| `SORT_TYPE_CATEGORY` | 6 | 0 |  |
| `SORT_TYPE_MATERIAL_PRI` | 7 | 1 | `uGUIItemBase01::evSortMaterialPri` |
| `SORT_TYPE_WEAPON_PRI` | 8 | 1 | `uGUIItemBase01::evSortWeaponPri` |
| `SORT_TYPE_NUM` | 9 | 0 |  |

### `sItemManager::cSortParam::SORT_DIR`

4 enumerators, 1 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SORT_DIR_NONE` | 0 | 0 |  |
| `SORT_DIR_DEC` | 1 | 0 |  |
| `SORT_DIR_INC` | 2 | 4 | `uGUIItemBase01::evSortBest`, `uGUIItemBase01::evSortMaterialPri`, `uGUIItemBase01::evSortSellName` |
| `SORT_DIR_NUM` | 3 | 0 |  |

### `sItemManager::cItemBag::ITEM_CATEGORY`

9 enumerators, 7 named by a rendered body; header `sItemManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ITEM_CATEGORY_NONE` | 0 | 0 |  |
| `ITEM_CATEGORY_USE_ITEM` | 1 | 1 | `sItemManager::createItemSlot` |
| `ITEM_CATEGORY_MATERIAL_ITEM` | 2 | 3 | `sItemManager::createItemSlot`, `uGUIBazaarItem::getTab2Category`, `uGUIBazaarItem::loadItem` |
| `ITEM_CATEGORY_ARMS_ITEM` | 3 | 2 | `sItemManager::createItemSlot`, `uGUIPopItemSelect::getStorageEmptyNum` |
| `ITEM_CATEGORY_KEY_ITEM` | 4 | 1 | `sItemManager::createItemSlot` |
| `ITEM_CATEGORY_JOB_ITEM` | 5 | 1 | `sItemManager::createItemSlot` |
| `ITEM_CATEGORY_EQUIP_ITEM` | 8 | 1 | `sItemManager::createItemSlot` |
| `ITEM_CATEGORY_ALL_ITEM` | 9 | 9 | `sItemManager::createItemSlot`, `uGUIBazaarItem::getTab2Category`, `uGUIBazaarItem::loadItem` |
| `ITEM_CATEGORY_NONE_ITEM` | -1 | 0 |  |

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
| `RESULT_NONE` | 0 | 13 | `cEditChargeInfoUpdator::cEditChargeInfoUpdator`, `cEditChargeInfoUpdator::init`, `cEditChargeInfoUpdator::isEnd` |
| `RESULT_MOVE` | 1 | 0 |  |
| `RESULT_EXIT` | 2 | 49 | `aStage::isEndCreditGUI`, `cCycleQuestManagerBase::drawResult`, `cMenuCancelClanScoutEntry::moveCancelClanScoutEntry` |

### `sCraftManager::RESULT`

4 enumerators, 2 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RESULT_WAIT` | 0 | 2 | `cSystemCheck::cSystemCheck`, `cSystemCheck::init` |
| `RESULT_SUCCESS` | 1 | 0 |  |
| `RESULT_SERVER_ERROR` | 2 | 1 | `uGUIServerSelectBase::updateWaitServer` |
| `RESULT_REQ_ERROR` | 3 | 0 |  |

### `sCraftManager::MENU_TYPE`

8 enumerators, 2 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MENU_TYPE_NONE` | 0 | 0 |  |
| `MENU_TYPE_CREATE` | 1 | 0 |  |
| `MENU_TYPE_UPGRADE` | 2 | 0 |  |
| `MENU_TYPE_ELEMENT` | 3 | 1 | `sCraftManager::cCraftPawnCtrl::isElementGold` |
| `MENU_TYPE_COLOR` | 4 | 1 | `sCraftManager::cCraftPawnCtrl::isColorGold` |
| `MENU_TYPE_POINT` | 5 | 0 |  |
| `MENU_TYPE_TASK` | 6 | 0 |  |
| `MENU_TYPE_NUM` | 7 | 0 |  |

### `sCraftManager::COLOR_REGULATE_STATE`

6 enumerators, 5 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `COLOR_REGULATE_STATE_NONE` | 0 | 4 | `sCraftManager::initCraftRegulate`, `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::reqCraftColorRegulateItemList` |
| `COLOR_REGULATE_STATE_REQUEST` | 1 | 3 | `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::reqCraftColorRegulateItemList`, `sCraftManager::setCraftColorRegulateItemList` |
| `COLOR_REGULATE_STATE_COMPLETE` | 2 | 2 | `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::setCraftColorRegulateItemList` |
| `COLOR_REGULATE_STATE_CANCEL` | 3 | 3 | `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::reqCraftColorRegulateItemList`, `sCraftManager::setCraftColorRegulateItemList` |
| `COLOR_REGULATE_STATE_ERROR` | 4 | 3 | `sCraftManager::releaseCraftColorRegulateItemList`, `sCraftManager::reqCraftColorRegulateItemList`, `sCraftManager::setCraftColorRegulateItemList` |
| `COLOR_REGULATE_NUM` | 5 | 0 |  |

### `sCraftManager::IR_REDUCTION_DATA_STATE`

6 enumerators, 5 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `IR_REDUCTION_DATA_STATE_NONE` | 0 | 3 | `sCraftManager::initCraftIrReductionData`, `sCraftManager::releaseCraftIrReductionDataList`, `sCraftManager::reqCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_REQUEST` | 1 | 2 | `sCraftManager::releaseCraftIrReductionDataList`, `sCraftManager::reqCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_COMPLETE` | 2 | 1 | `sCraftManager::releaseCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_CANCEL` | 3 | 2 | `sCraftManager::releaseCraftIrReductionDataList`, `sCraftManager::reqCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_ERROR` | 4 | 3 | `cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES`, `sCraftManager::releaseCraftIrReductionDataList`, `sCraftManager::reqCraftIrReductionDataList` |
| `IR_REDUCTION_DATA_STATE_NUM` | 5 | 0 |  |

### `sCraftManager::RECIPE_TYPE`

5 enumerators, 2 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RECIPE_TYPE_CREATE` | 0 | 3 | `cCraftRecipe::getRecipeList`, `sCraftManager::cCraftRecipeControl::setRecipeDesignate`, `sCraftManager::getCraftRecipeCtrl` |
| `RECIPE_TYPE_UPGRADE` | 1 | 3 | `cCraftRecipe::getRecipeList`, `sCraftManager::cCraftRecipeControl::setRecipeDesignate`, `sCraftManager::getCraftRecipeCtrl` |
| `RECIPE_TYPE_ELEMENT` | 2 | 0 |  |
| `RECIPE_TYPE_COLOR` | 3 | 0 |  |
| `RECIPE_TYPE_NUM` | 4 | 0 |  |

### `sCraftManager::RECIPE_QUE_STATE`

4 enumerators, 0 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RECIPE_QUE_STATE_FAILED` | -1 | 0 |  |
| `RECIPE_QUE_STATE_CONTINUE` | 0 | 0 |  |
| `RECIPE_QUE_STATE_SUCCESS` | 1 | 0 |  |
| `RECIPE_QUE_STATE_EXIT` | 2 | 0 |  |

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

2 enumerators, 0 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DEC_DIR` | 0 | 0 |  |
| `INC_DIR` | 1 | 0 |  |

### `sCraftManager::cCraftPawnCtrl::RESULT`

3 enumerators, 3 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CRAFT_REQ_RESULT_WAIT` | 0 | 5 | `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult`, `sCraftManager::cCraftRankUp::craftPointReq` |
| `CRAFT_REQ_RESULT_SUCCESS` | 1 | 5 | `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack`, `sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult` |
| `CRAFT_REQ_RESULT_ERROR` | 2 | 5 | `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack`, `sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult` |

### `sCraftManager::cCraftRankUp::RESULT`

3 enumerators, 3 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CRAFT_REQ_RESULT_WAIT` | 0 | 5 | `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult`, `sCraftManager::cCraftRankUp::craftPointReq` |
| `CRAFT_REQ_RESULT_SUCCESS` | 1 | 5 | `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack`, `sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult` |
| `CRAFT_REQ_RESULT_ERROR` | 2 | 5 | `sCraftManager::cCraftPawnCtrl::cancelCraftReqResult`, `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack`, `sCraftManager::cCraftPawnCtrl::getCraftProductInfoReqResult` |

### `sCraftManager::cCraftRecipeControl::RECIPE_STATE`

4 enumerators, 4 named by a rendered body; header `sCraftManager.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RECIPE_STATE_NONE` | 0 | 1 | `sCraftManager::cCraftRecipeControl::init` |
| `RECIPE_STATE_LOADING` | 1 | 1 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer` |
| `RECIPE_STATE_LOAD_END` | 2 | 1 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer` |
| `RECIPE_STATE_END` | 3 | 1 | `cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer` |

### `nCharacterData::ARROW_EQUIP`

4 enumerators, 3 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ARROW_EQUIP_NONE` | 0 | 1 | `cEquipData::setArrowEquip` |
| `ARROW_EQUIP_1` | 1 | 4 | `cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES`, `cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES`, `nCharacterData::stEquipData::getJobItem` |
| `ARROW_EQUIP_2` | 2 | 4 | `cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES`, `cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES`, `nCharacterData::stEquipData::getJobItem` |
| `ARRWO_EQUIP_NUM` | 2 | 0 |  |

### `nCharacterData::EQUIP_CATEGORY`

14 enumerators, 2 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_CATEGORY_TOP` | 0 | 0 |  |
| `EQUIP_CATEGORY_WEP_MAIN` | 1 | 1 | `cCraftRecipe::convIndexToEquipCategory` |
| `EQUIP_CATEGORY_WEP_SUB` | 2 | 0 |  |
| `EQUIP_CATEGORY_ARMOR_HELM` | 3 | 0 |  |
| `EQUIP_CATEGORY_ARMOR_BODY` | 4 | 0 |  |
| `EQUIP_CATEGORY_WEAR_BODY` | 5 | 0 |  |
| `EQUIP_CATEGORY_ARMOR_ARM` | 6 | 0 |  |
| `EQUIP_CATEGORY_ARMOR_LEG` | 7 | 0 |  |
| `EQUIP_CATEGORY_WEAR_LEG` | 8 | 0 |  |
| `EQUIP_CATEGORY_ACCESSORY` | 9 | 0 |  |
| `EQUIP_CATEGORY_JEWELRY` | 10 | 0 |  |
| `EQUIP_CATEGORY_LANTERN` | 11 | 0 |  |
| `EQUIP_CATEGORY_COSTUME` | 12 | 0 |  |
| `EQUIP_CATEGORY_END` | 13 | 2 | `rItemList::rItemParam::isArmor`, `rItemList::rItemParam::isWeapon` |

### `nCharacterData::EQUIP_SLOT_TYPE`

26 enumerators, 21 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_SLOT_TYPE_START` | 0 | 5 | `uGUICraft::clearProgressDetail`, `uGUIMissionInfo::updateDetail`, `uGUIQuestInfo::setupItemDetail` |
| `EQUIP_SLOT_WEAPON_TOP` | 1 | 1 | `cEquipData::convIndexToEquipCate` |
| `EQUIP_SLOT_WEP_MAIN` | 1 | 2 | `sGUIExt::setChangeEquipParam`, `uHuman::createGunUnit` |
| `EQUIP_SLOT_WEP_SUB` | 2 | 1 | `sGUIExt::setChangeEquipParam` |
| `EQUIP_SLOT_WEP_END` | 3 | 0 |  |
| `EQUIP_SLOT_PROTECTOR_TOP` | 3 | 0 |  |
| `EQUIP_SLOT_ARMOR_HELM` | 3 | 2 | `sGUIExt::setChangeEquipParam`, `uUIMockUp::setupCostume` |
| `EQUIP_SLOT_ARMOR_BODY` | 4 | 2 | `sGUIExt::setChangeEquipParam`, `uUIMockUp::setupCostume` |
| `EQUIP_SLOT_WEAR_BODY` | 5 | 2 | `sGUIExt::setChangeEquipParam`, `uUIMockUp::setupCostume` |
| `EQUIP_SLOT_ARMOR_ARM` | 6 | 2 | `sGUIExt::setChangeEquipParam`, `uUIMockUp::setupCostume` |
| `EQUIP_SLOT_ARMOR_LEG` | 7 | 2 | `sGUIExt::setChangeEquipParam`, `uUIMockUp::setupCostume` |
| `EQUIP_SLOT_WEAR_LEG` | 8 | 2 | `sGUIExt::setChangeEquipParam`, `uUIMockUp::setupCostume` |
| `EQUIP_SLOT_ACCESSORY` | 9 | 2 | `sGUIExt::setChangeEquipParam`, `uUIMockUp::setupCostume` |
| `EQUIP_SLOT_JEWELRY1` | 10 | 2 | `sGUIExt::setChangeEquipParam`, `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_JEWELRY2` | 11 | 2 | `sGUIExt::setChangeEquipParam`, `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_JEWELRY3` | 12 | 2 | `sGUIExt::setChangeEquipParam`, `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_JEWELRY4` | 13 | 2 | `sGUIExt::setChangeEquipParam`, `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_JEWELRY5` | 14 | 2 | `sGUIExt::setChangeEquipParam`, `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_LANTERN` | 15 | 2 | `sGUIExt::setChangeEquipParam`, `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_PROTECTOR_END` | 16 | 0 |  |
| `EQUIP_SLOT_TYPE_NUM` | 16 | 0 |  |
| `EQUIP_SLOT_JOB_START` | 17 | 1 | `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_JOB_ITEM_A` | 17 | 1 | `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_JOB_ITEM_B` | 18 | 1 | `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_JOB_END` | 19 | 1 | `uGUIPresetEquip::isEnableItem` |
| `EQUIP_SLOT_TYPE_END` | 19 | 0 |  |

### `nCharacterData::EQUIP_TYPE`

3 enumerators, 2 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EQUIP_TYPE_PERFORMANCE` | 0 | 1 | `uGUIUseItemBase::callbackEquipItem` |
| `EQUIP_TYPE_VISUAL` | 1 | 1 | `uHuman::createGunUnit` |
| `EQUIP_TYPE_NUM` | 2 | 0 |  |

### `nCharacterData::FLAG_BIT`

3 enumerators, 0 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_IS_EQUIP` | 0 | 0 |  |
| `FLAG_IS_NOT_CALC` | 1 | 0 |  |
| `FLAG_MAX` | 2 | 0 |  |

### `nCharacterData::ITEM_BAG_TYPE`

8 enumerators, 8 named by a rendered body; header `nCharacterData.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ITEM_BAG_TYPE_STORAGE` | 0 | 11 | `nGUIItem::cItem::getItemBagType`, `nGUIItem::cItem::getNum`, `sItemManager::getItemBagType` |
| `ITEM_BAG_TYPE_PL` | 1 | 15 | `cQuestTask::cQuestProcess::checkIsFullBag`, `cpOmLever::setTouch`, `nGUIItem::cItem::getItemBagType` |
| `ITEM_BAG_TYPE_EX_STORAGE` | 2 | 9 | `sItemManager::getItemBagType`, `sItemManager::isInGameLimitBagType`, `uGUIBazaarItem::moveEvent` |
| `ITEM_BAG_TYPE_TEMPORARY` | 3 | 2 | `sItemManager::getItemBagType`, `sItemManager::isInGameLimitBagType` |
| `ITEM_BAG_TYPE_POST` | 4 | 5 | `cSeedGameSvConnection::OnPacket_S2C_GET_POST_ITEM_LIST_RES`, `sItemManager::getItemBagType`, `uGUIBoughtBox::getBoughtBoxSortDataCallBack` |
| `ITEM_BAG_TYPE_BAGGAGE_FREE` | 5 | 3 | `sItemManager::getItemBagType`, `uGUIItemBase01::exchangeCatchItem`, `uGUIItemBase01::exchangeStorageCatchItem` |
| `ITEM_BAG_TYPE_BAGGAGE_RENTAL01` | 6 | 3 | `sItemManager::getItemBagType`, `uGUIItemBase01::exchangeCatchItem`, `uGUIItemBase01::exchangeStorageCatchItem` |
| `ITEM_BAG_TYPE_MAX` | 7 | 1 | `sItemManager::getItemBagType` |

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
| `RECIPE_TYPE_CREATE` | 0 | 3 | `cCraftRecipe::getRecipeList`, `sCraftManager::cCraftRecipeControl::setRecipeDesignate`, `sCraftManager::getCraftRecipeCtrl` |
| `RECIPE_TYPE_UPGRADE` | 1 | 3 | `cCraftRecipe::getRecipeList`, `sCraftManager::cCraftRecipeControl::setRecipeDesignate`, `sCraftManager::getCraftRecipeCtrl` |

### `cCraftRecipe::SORT_DIR`

2 enumerators, 0 named by a rendered body; header `cCraftRecipe.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DEC_DIR` | 0 | 0 |  |
| `INC_DIR` | 1 | 0 |  |

### `rCraftRecipe::NPC_ACTION`

5 enumerators, 1 named by a rendered body; header `rCraftRecipe.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NPC_ACTION_NONE` | 0 | 1 | `rCraftRecipe::cCraftRecipe::cCraftRecipe` |
| `NPC_ACTION_STITHY` | 1 | 0 |  |
| `NPC_ACTION_DESK` | 2 | 0 |  |
| `NPC_ACTION_COOK` | 3 | 0 |  |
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

4 enumerators, 1 named by a rendered body; header `nGUIItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LOAD_FROM_NONE` | 0 | 1 | `nGUIItem::cItem::init` |
| `LOAD_FROM_BAG` | 1 | 0 |  |
| `LOAD_FROM_OM` | 2 | 0 |  |
| `LOAD_FROM_TMP` | 3 | 0 |  |

### `nGUIItem::RET_TYPE`

4 enumerators, 2 named by a rendered body; header `nGUIItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RET_TYPE_NONE` | 0 | 5 | `nGUIItem::cItem::equip`, `nGUIItem::cItem::equipOff`, `nGUIItem::cItem::equipPawn` |
| `RET_TYPE_ERROR` | 1 | 10 | `nGUIItem::cItem::equip`, `nGUIItem::cItem::equipOff`, `nGUIItem::cItem::equipPawn` |
| `RET_TYPE_ALL_USE` | 2 | 0 |  |
| `RET_TYPE_WAIT_SERVER` | 3 | 0 |  |

### `nItem::E_STORAGE_TYPE`

42 enumerators, 11 named by a rendered body; header `Protocol/PacketData/Item.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STORAGE_TYPE_INVALID` | 0 | 7 | `cSeedGameSvConnection::OnPacket_S2C_SWITCH_STORAGE_NTC`, `nGUIItem::cItem::init`, `sItemManager::getItemBagGroupeType` |
| `STORAGE_TYPE_TOP` | 1 | 0 |  |
| `STORAGE_TYPE_BAG_USE` | 1 | 1 | `cMenuBaggageMenu::initBaggageMenu` |
| `STORAGE_TYPE_BAG_MATERIAL` | 2 | 0 |  |
| `STORAGE_TYPE_BAG_EQUIP` | 3 | 0 |  |
| `STORAGE_TYPE_NO_USE_0` | 4 | 0 |  |
| `STORAGE_TYPE_NO_USE_1` | 5 | 0 |  |
| `STORAGE_TYPE_NO_USE_2` | 6 | 0 |  |
| `STORAGE_TYPE_KEY` | 7 | 0 |  |
| `STORAGE_TYPE_REWARD` | 8 | 0 |  |
| `STORAGE_TYPE_NO_USE_3` | 9 | 0 |  |
| `STORAGE_TYPE_NO_USE_4` | 10 | 0 |  |
| `STORAGE_TYPE_CHAR_EQUIP` | 11 | 0 |  |
| `STORAGE_TYPE_PAWN_EQUIP` | 12 | 0 |  |
| `STORAGE_TYPE_BAG_JOB` | 13 | 0 |  |
| `STORAGE_TYPE_NO_USE_5` | 14 | 0 |  |
| `STORAGE_TYPE_POST` | 15 | 5 | `sItemManager::getItemBagType`, `uGUIBoughtBox::evSendsBagFromPost`, `uGUIBoughtBox::evSendsBoxFromPost` |
| `STORAGE_TYPE_STORAGE_ALL` | 16 | 4 | `uGUIBazaarItem::moveEvent`, `uGUIItemBase01::evSendBox`, `uGUIItemBase01::evSendNumBox` |
| `STORAGE_TYPE_STORAGE_EX1_ALL` | 17 | 14 | `sItemManager::getItemBagType`, `uGUIBazaarItem::moveEvent`, `uGUIBoughtBox::evSendsExFromPost` |
| `STORAGE_TYPE_NO_USE_6` | 18 | 0 |  |
| `STORAGE_TYPE_CHAR_VISUAL_EQUIP` | 19 | 0 |  |
| `STORAGE_TYPE_PAWN_VISUAL_EQUIP` | 20 | 0 |  |
| `STORAGE_TYPE_OLD_TEMPORARY_USE_BAG` | 21 | 0 |  |
| `STORAGE_TYPE_CRAFT_RECIPE` | 22 | 0 |  |
| `STORAGE_TYPE_TEMPORARY_USE_BAG` | 23 | 1 | `sItemManager::getItemBagType` |
| `STORAGE_TYPE_PROFILE_BG` | 24 | 0 |  |
| `STORAGE_TYPE_EDIT_PARTS` | 25 | 0 |  |
| `STORAGE_TYPE_EMOTION` | 26 | 0 |  |
| `STORAGE_TYPE_ABILITY` | 27 | 0 |  |
| `STORAGE_TYPE_PAWN_TALK` | 28 | 0 |  |
| `STORAGE_TYPE_BAGGAGE` | 29 | 0 |  |
| `STORAGE_TYPE_BAGGAGE_FREE` | 30 | 8 | `cMenuBaggageMenu::initBaggageMenu`, `sItemManager::getItemBagGroupeType`, `sItemManager::getItemBagType` |
| `STORAGE_TYPE_BAGGAGE_RENTAL01` | 31 | 7 | `sItemManager::getItemBagGroupeType`, `sItemManager::getItemBagType`, `uGUIItemBase01::evSendBaggage` |
| `STORAGE_TYPE_FURNITURE` | 32 | 0 |  |
| `STORAGE_TYPE_BAGGAGE_RENTAL02` | 33 | 1 | `sItemManager::getItemBagGroupeType` |
| `STORAGE_TYPE_MAX` | 34 | 0 |  |
| `STORAGE_TYPE_NUM` | 33 | 0 |  |
| `STORAGE_TYPE_GROUP_BAG` | 220 | 13 | `sItemManager::getItemBagGroupeType`, `sItemManager::getItemBagType`, `uGUIBoughtBox::evSendsBagFromPost` |
| `STORAGE_TYPE_GROUP_STORAGE` | 221 | 11 | `sItemManager::getItemBagGroupeType`, `sItemManager::getItemBagType`, `uGUIBoughtBox::evSendsBoxFromPost` |
| `STORAGE_TYPE_GROUP_ASSETS` | 222 | 0 |  |
| `STORAGE_TYPE_GROUP_USABLE` | 223 | 0 |  |
| `STORAGE_TYPE_GROUP_ALL_USABLE` | 224 | 0 |  |

### `nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE`

31 enumerators, 6 named by a rendered body; header `Protocol/PacketData/Craft.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CRAFT_RECIPE_CATEGORY_TYPE_NONE` | 0 | 2 | `cCraftRecipe::createRecipeList`, `sCraftManager::convRecipeCategory` |
| `CRAFT_RECIPE_CATEGORY_TYPE_TOP` | 1 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_SWORD` | 1 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_SHIELD` | 2 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_BOW` | 3 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_WAND` | 4 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_SHIELD_L` | 5 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_MACE` | 6 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_DAGGER` | 7 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_WAND_DX` | 8 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_BOW_MG` | 9 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_GSWORD` | 10 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_GUN` | 11 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEP_LANCE` | 12 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_HELM` | 13 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_BODY` | 14 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_ARM` | 15 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_LEG` | 16 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEAR_BODY` | 17 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_WEAR_LEG` | 18 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_OVER_WEAR` | 19 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_JEWELRY` | 20 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_LANTERN` | 21 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_COSTUME` | 22 | 1 | `sCraftManager::convRecipeCategory` |
| `CRAFT_RECIPE_CATEGORY_TYPE_USE` | 23 | 1 | `sCraftManager::convRecipeCategory` |
| `CRAFT_RECIPE_CATEGORY_TYPE_JOB` | 24 | 1 | `sCraftManager::convRecipeCategory` |
| `CRAFT_RECIPE_CATEGORY_TYPE_MATERIAL` | 25 | 1 | `sCraftManager::convRecipeCategory` |
| `CRAFT_RECIPE_CATEGORY_TYPE_LIMIT_BREAK` | 26 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_FURNITURE` | 27 | 1 | `sCraftManager::convRecipeCategory` |
| `CRAFT_RECIPE_CATEGORY_TYPE_MAX` | 28 | 0 |  |
| `CRAFT_RECIPE_CATEGORY_TYPE_NUM` | 27 | 0 |  |

### `nCraft::E_CRAFT_TYPE`

4 enumerators, 0 named by a rendered body; header `Protocol/PacketData/Craft.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CRAFT_TYPE_CREATE` | 1 | 0 |  |
| `CRAFT_TYPE_UPGRADE` | 2 | 0 |  |
| `CRAFT_TYPE_ELEMENT` | 3 | 0 |  |
| `CRAFT_TYPE_COLOR` | 4 | 0 |  |
<!-- feature:items-enums end -->
