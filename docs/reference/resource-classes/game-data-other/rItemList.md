---
status: reconstructed
---

# rItemList

The item catalogue: every item with its kind and parameters, and the weapon, armour, enemy-specific and per-kind parameter lists the items point into, with an index from item id to record; one file of 1.2 MB *([inferred](../../glossary.md#inferred) from the members and the file name `itemlist`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ipa` |
| Version | 58 (`DATA_VERSION`): `u32` at 0x4 after the magic `ipa\0` (0x617069); 58 in the one file |
| [DTI](../../glossary.md#dti) id | `0x157388d3` |
| Base chain | `rItemList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rItemList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rItemList::load` (0x68ca10, a [recorded body](../../glossary.md#body)) reads the magic and the version (either wrong returns false), then six counts: items (`rItemParam`), item parameters (`rParam`), versus-enemy parameters (`rVsEnemyParam`), weapon parameters (`rWeaponParam`), armour parameters (`rProtectorParam`) and per-kind equipment parameters (`rEquipParamS8`). It allocates each array (16-byte aligned), then reads the records; a weapon's per-kind parameters come from the `rEquipParamS8` pool, which `rWeaponParam::load` takes with a use count *(how the item records point into the other pools is not examined here)*. The lists end in `mpParamList`, `mpVsParamList`, `mpWeaponParamList`, `mpProtectParamList` and `mpEquipParamS8List` (0x80 to 0xc0, each with its count), and `mpIndexTbl` (0xd0) with `mMaxId` maps an item id to its record *(inferred from the names)*.

An `rParam` holds a kind type and a 6-byte union whose form the kind picks *(inferred)* (AP or JP gained, an ability assignment, a skill or ability learned, or three plain values). An `rWeaponParam` holds the model tag, power, chance, physical and magic defence and attack, durability, shield stagger, weight, HP and stamina bonuses, category, colour, sex, model parts, element slot, physical and element types and more.

`rItemList::save` (0x68ce50) writes the same counts and records back.

## Sample values

`nativePC/rom/base/etc/itemlist.ipa` (1,257,310 bytes): 13,459 records in the extractor's `ItemParamList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `AttackStatus` | 0 | 0 | 0 | 0 | 0 |
| `Category` | 1 | 1 | 1 | 1 | 1 |
| `CategoryName` | "USE_CATEGORY_NONE" | "USE_CATEGORY_NONE" | "USE_CATEGORY_NONE" | "USE_CATEGORY_NONE" | "USE_CATEGORY_NONE" |
| `Flag` | 5 | 5 | 1 | 1 | 1 |
| `FlagTypes` | ["FLAG_TYPE_SELL", "FLAG_TYPE_UNUSE_LOBBY"] | ["FLAG_TYPE_SELL", "FLAG_TYPE_UNUSE_LOBBY"] | ["FLAG_TYPE_SELL"] | ["FLAG_TYPE_SELL"] | ["FLAG_TYPE_SELL"] |
| `Grade` | 0 | 0 | 0 | 0 | 0 |
| `IconColNo` | 1 | 2 | 1 | 1 | 5 |
| `IconNo` | 427 | 427 | 430 | 433 | 433 |

The first 8 of 31 members.

## Data model

<!-- data-model:generated begin -->
The classes `rItemList` holds its data in, from the DWARF layout records: 26 types with 247 fields, 17 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rItemList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rItemList::MyDTI` |  | `MtDTI` | 0 |
| `rItemList::rEquipParamS32` |  | `MtObject` | 3 |
| `rItemList::rEquipParamS32::MyDTI` |  | `MtDTI` | 0 |
| `rItemList::rEquipParamS8` |  | `MtObject` | 3 |
| `rItemList::rEquipParamS8::MyDTI` |  | `MtDTI` | 0 |
| `rItemList::rItemParam` |  | `MtObject` | 22 |
| `rItemList::rItemParam::MyDTI` |  | `MtDTI` | 0 |
| `rItemList::rItemParamXml` |  | `MtObject` | 132 |
| `rItemList::rItemParamXml::MyDTI` |  | `MtDTI` | 0 |
| `rItemList::rParam` |  | `MtObject` | 2 |
| `rItemList::rParam::MyDTI` |  | `MtDTI` | 0 |
| `rItemList::rProtectorParam` |  | `MtObject` | 17 |
| `rItemList::rProtectorParam::MyDTI` |  | `MtDTI` | 0 |
| `rItemList::rVsEnemyParam` |  | `MtObject` | 2 |
| `rItemList::rVsEnemyParam::MyDTI` |  | `MtDTI` | 0 |
| `rItemList::rWeaponParam` |  | `MtObject` | 21 |
| `rItemList::rWeaponParam::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rItemList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpItemList` | `rItemList::rItemParam*` |  |  |
| 0x78 | `mArrayDataNum` | `u32` |  |  |
| 0x80 | `mpParamList` | `rItemList::rParam*` |  |  |
| 0x88 | `mArrayParamDataNum` | `u32` |  |  |
| 0x90 | `mpVsParamList` | `rItemList::rVsEnemyParam*` |  |  |
| 0x98 | `mArrayVsParamDataNum` | `u32` |  |  |
| 0xa0 | `mpWeaponParamList` | `rItemList::rWeaponParam*` |  |  |
| 0xa8 | `mArrayWeaponParamDataNum` | `u32` |  |  |
| 0xb0 | `mpProtectParamList` | `rItemList::rProtectorParam*` |  |  |
| 0xb8 | `mArrayProtectParamDataNum` | `u32` |  |  |
| 0xc0 | `mpEquipParamS8List` | `rItemList::rEquipParamS8*` |  |  |
| 0xc8 | `mArrayEquipParamS8DataNum` | `u32` |  |  |
| 0xd0 | `mpIndexTbl` | `u16*` |  |  |
| 0xd8 | `mMaxId` | `u32` |  |  |

### Nested types

#### `rItemList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rEquipParamS32`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKindType` | `u8` |  |  |
| 0x9 | `mForm` | `u8` |  |  |
| 0xc | `mValue` | `rItemList::rEquipParamS32::PARAM` | 4 |  |

#### `rItemList::rEquipParamS32::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rEquipParamS32::PARAM`

A union of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mValueS32` | `s32` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mValueU32` | `u32` |  |  |

#### `rItemList::rEquipParamS8`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKindType` | `u8` |  |  |
| 0x9 | `mForm` | `u8` |  |  |
| 0xa | `mValue` | `rItemList::rEquipParamS8::PARAM` | 2 |  |

#### `rItemList::rEquipParamS8::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rEquipParamS8::PARAM`

A union of 2 bytes (0x2); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mValueS8` | `s8` |  |  |
| 0x1 | `mPaddingS8` | `u8` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mValueU8` | `u8` |  |  |
| 0x1 | `mPaddingU8` | `u8` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mValueS16` | `s16` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mValueU16` | `u16` |  |  |

#### `rItemList::rItemParam`

A class of 104 bytes (0x68); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemId` | `u32` |  |  |
| 0xc | `mNameId` | `u32` |  |  |
| 0x10 | `mCategory2` | `rItemList::rItemParam::SUB_CATEGORY` | 4 |  |
| 0x14 | `mPrice` | `u32` |  |  |
| 0x18 | `mSortNo` | `u32` |  |  |
| 0x1c | `mNameSortNo` | `u32` |  |  |
| 0x20 | `mAttackStatus` | `u32` |  |  |
| 0x24 | `mIsUseJob` | `u32` |  |  |
| 0x28 | `mpItemParamList` | `rItemList::rParam*` |  |  |
| 0x30 | `mParamNum` | `u32` |  |  |
| 0x38 | `mpVsEmList` | `rItemList::rVsEnemyParam*` |  |  |
| 0x40 | `mVsEmNum` | `u32` |  |  |
| 0x48 | `mpWeaponParam` | `rItemList::rWeaponParam*` |  |  |
| 0x50 | `mpProtectorParam` | `rItemList::rProtectorParam*` |  |  |
| 0x58 | `mFlag` | `u16` |  |  |
| 0x5a | `mIconNo` | `u16` |  |  |
| 0x5c | `mIsUseLv` | `u16` |  |  |
| 0x5e | `mCategory` | `u8` |  |  |
| 0x5f | `mStackMax` | `u8` |  |  |
| 0x60 | `mRank` | `u8` |  |  |
| 0x61 | `mGrade` | `u8` |  |  |
| 0x62 | `mIconColNo` | `u8` |  |  |

#### `rItemList::rItemParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rItemParam::SUB_CATEGORY`

A union of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mEquipCategory` | `u8` |  |  |
| 0x1 | `_padding` | `u8` |  |  |
| 0x2 | `mEquipSubCategory` | `u16` |  |  |
| 0x0 | `mUseCategory` | `rItemList::USE_CATEGORY` |  |  |
| 0x0 | `mMaterialCategory` | `rItemList::MATERIAL_CATEGORY` |  |  |
| 0x0 | `mCategory` | `u32` |  |  |

#### `rItemList::rItemParamXml`

A class of 352 bytes (0x160); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemId` | `u32` |  |  |
| 0xc | `mNameId` | `u32` |  |  |
| 0x10 | `mCategory` | `rItemList::ITEM_CATEGORY` |  |  |
| 0x14 | `mMaterialCategory` | `rItemList::MATERIAL_CATEGORY` |  |  |
| 0x18 | `mPrice` | `u32` |  |  |
| 0x1c | `mIsSell` | `bool` |  |  |
| 0x1d | `mIsBazaar` | `bool` |  |  |
| 0x1e | `mStackMax` | `u8` |  |  |
| 0x1f | `mRank` | `u8` |  |  |
| 0x20 | `mGrade` | `u8` |  |  |
| 0x21 | `mIconColNo` | `u8` |  |  |
| 0x22 | `mIconNo` | `u16` |  |  |
| 0x24 | `mArrowNum` | `u8` |  |  |
| 0x25 | `mTShieldStorage` | `u8` |  |  |
| 0x28 | `mSortNo` | `u32` |  |  |
| 0x2c | `mNameSortNo` | `u32` |  |  |
| 0x30 | `mUseType` | `rItemList::USE_CATEGORY` |  |  |
| 0x34 | `mAttackStatus` | `u32` |  |  |
| 0x38 | `mIsUnUseLobby` | `bool` |  |  |
| 0x3c | `mWepCategory` | `nWeapon::WEAPON_CATEGORY` |  |  |
| 0x40 | `mEquip` | `u8` |  |  |
| 0x41 | `mPhysicalType` | `u8` |  |  |
| 0x42 | `mElementType` | `u8` |  |  |
| 0x43 | `mEleSlot` | `u8` |  |  |
| 0x44 | `mIsJob01` | `bool` |  |  |
| 0x45 | `mIsJob02` | `bool` |  |  |
| 0x46 | `mIsJob03` | `bool` |  |  |
| 0x47 | `mIsJob04` | `bool` |  |  |
| 0x48 | `mIsJob05` | `bool` |  |  |
| 0x49 | `mIsJob06` | `bool` |  |  |
| 0x4a | `mIsJob07` | `bool` |  |  |
| 0x4b | `mIsJob08` | `bool` |  |  |
| 0x4c | `mIsJob09` | `bool` |  |  |
| 0x4d | `mIsJob10` | `bool` |  |  |
| 0x4e | `mIsUseLv` | `u16` |  |  |
| 0x50 | `mWeight` | `u16` |  |  |
| 0x52 | `mIsUseNpc` | `bool` |  |  |
| 0x53 | `mColorNo` | `u8` |  |  |
| 0x54 | `mSex` | `u8` |  |  |
| 0x55 | `mModelParts` | `u8` |  |  |
| 0x56 | `mShieldStamina` | `u8` |  |  |
| 0x58 | `mModelTagId` | `u32` |  |  |
| 0x5c | `mAttack` | `u32` |  |  |
| 0x60 | `mMagicAttack` | `u32` |  |  |
| 0x64 | `mPowerRev` | `u32` |  |  |
| 0x68 | `mShieldStagger` | `u32` |  |  |
| 0x6c | `mVsEm00` | `u16` |  |  |
| 0x6e | `mVsEm01` | `u16` |  |  |
| 0x70 | `mVsEm02` | `u16` |  |  |
| 0x72 | `mVsEm03` | `u16` |  |  |
| 0x74 | `mVsEm04` | `u16` |  |  |
| 0x76 | `mVsEm05` | `u16` |  |  |
| 0x78 | `mVsEm06` | `u16` |  |  |
| 0x7a | `mVsEm07` | `u16` |  |  |
| 0x7c | `mVsEm08` | `u16` |  |  |
| 0x7e | `mVsEm09` | `u16` |  |  |
| 0x80 | `mVsEm0a` | `u16` |  |  |
| 0x82 | `mVsEm0b` | `u16` |  |  |
| 0x84 | `mVsEm0c` | `u16` |  |  |
| 0x86 | `mVsEm0d` | `u16` |  |  |
| 0x88 | `mVsEm0e` | `u16` |  |  |
| 0x8a | `mVsEm0f` | `u16` |  |  |
| 0x8c | `mSpirit` | `u8` |  |  |
| 0x8e | `mPoisonSav` | `u16` |  |  |
| 0x90 | `mSlowSav` | `u16` |  |  |
| 0x92 | `mOilSav` | `u16` |  |  |
| 0x94 | `mBlindSav` | `u16` |  |  |
| 0x96 | `mSleepSav` | `u16` |  |  |
| 0x98 | `mWaterSav` | `u16` |  |  |
| 0x9a | `mSealSav` | `u16` |  |  |
| 0x9c | `mSoftBodySav` | `u16` |  |  |
| 0x9e | `mStoneSav` | `u16` |  |  |
| 0xa0 | `mGoldSav` | `u16` |  |  |
| 0xa2 | `mSpredSav` | `u16` |  |  |
| 0xa4 | `mFreezeSav` | `u16` |  |  |
| 0xa6 | `mShockSav` | `u16` |  |  |
| 0xa8 | `mCrossSav` | `u16` |  |  |
| 0xaa | `mStanSav` | `u16` |  |  |
| 0xac | `mFallFireSav` | `u16` |  |  |
| 0xae | `mFallIceSav` | `u16` |  |  |
| 0xb0 | `mFallThunderSav` | `u16` |  |  |
| 0xb2 | `mFallSaintSav` | `u16` |  |  |
| 0xb4 | `mFallBlindSav` | `u16` |  |  |
| 0xb6 | `mFallAttackSav` | `u16` |  |  |
| 0xb8 | `mFallDefSav` | `u16` |  |  |
| 0xba | `mFallMagicSav` | `u16` |  |  |
| 0xbc | `mFallMagicDefSav` | `u16` |  |  |
| 0xc0 | `mChance` | `u32` |  |  |
| 0xc4 | `mDefense` | `u32` |  |  |
| 0xc8 | `mMagicDefense` | `u32` |  |  |
| 0xcc | `mDurability` | `u32` |  |  |
| 0xd0 | `mMaxHpRev` | `u16` |  |  |
| 0xd2 | `mMaxStRev` | `u16` |  |  |
| 0xd4 | `mFireEleDef` | `s16` |  |  |
| 0xd6 | `mIceEleDef` | `s16` |  |  |
| 0xd8 | `mThunderEleDef` | `s16` |  |  |
| 0xda | `mSaintEleDef` | `s16` |  |  |
| 0xdc | `mDarkEleDef` | `s16` |  |  |
| 0xde | `mPoisonDef` | `s8` |  |  |
| 0xdf | `mSlowDef` | `s8` |  |  |
| 0xe0 | `mOilDef` | `s8` |  |  |
| 0xe1 | `mBlindDef` | `s8` |  |  |
| 0xe2 | `mSleepDef` | `s8` |  |  |
| 0xe3 | `mWaterDef` | `s8` |  |  |
| 0xe4 | `mSealDef` | `s8` |  |  |
| 0xe5 | `mSoftBodyDef` | `s8` |  |  |
| 0xe6 | `mStoneDef` | `s8` |  |  |
| 0xe7 | `mGoldDef` | `s8` |  |  |
| 0xe8 | `mSpredDef` | `s8` |  |  |
| 0xe9 | `mFreezeDef` | `s8` |  |  |
| 0xea | `mShockDef` | `s8` |  |  |
| 0xeb | `mCrossDef` | `s8` |  |  |
| 0xec | `mStanDef` | `s8` |  |  |
| 0xed | `mCurseDef` | `s8` |  |  |
| 0xee | `mFallFireDef` | `s8` |  |  |
| 0xef | `mFallIceDef` | `s8` |  |  |
| 0xf0 | `mFallThunderDef` | `s8` |  |  |
| 0xf1 | `mFallSaintDef` | `s8` |  |  |
| 0xf2 | `mFallBlindDef` | `s8` |  |  |
| 0xf3 | `mFallAttackDef` | `s8` |  |  |
| 0xf4 | `mFallDefenceDef` | `s8` |  |  |
| 0xf5 | `mFallMagicAttackDef` | `s8` |  |  |
| 0xf6 | `mFallMagicDefenceDef` | `s8` |  |  |
| 0xf7 | `mErosionDef` | `s8` |  |  |
| 0xf8 | `mItemSealDef` | `s8` |  |  |
| 0xf9 | `mEquipSubCategory` | `u8` |  |  |
| 0x100 | `mpItemParamList` | `rItemList::rParam*` |  |  |
| 0x108 | `mParamNum` | `u32` |  |  |
| 0x110 | `mItemParamList` | `MtTypedArray<rItemList::rParam>` | 32 |  |
| 0x130 | `mpVsEmList` | `rItemList::rVsEnemyParam*` |  |  |
| 0x138 | `mVsEmNum` | `u32` |  |  |
| 0x140 | `mVsEmList` | `MtTypedArray<rItemList::rVsEnemyParam>` | 32 |  |

#### `rItemList::rItemParamXml::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rParam`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKindType` | `s16` |  |  |
| 0xa | `mParam` | `rItemList::rParam::PARAM` | 6 |  |

#### `rItemList::rParam::ABILITY_ASSIGNMENT`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mAbilityNo` | `u16` |  |  |
| 0x2 | `mLv` | `u16` |  |  |
| 0x4 | `padding` | `u16` |  |  |

#### `rItemList::rParam::ABILITY_LEARNING`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mAbilityNo` | `u16` |  |  |
| 0x2 | `padding1` | `u16` |  |  |
| 0x4 | `padding2` | `u16` |  |  |

#### `rItemList::rParam::AP_GET`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mAreaId` | `u16` |  |  |
| 0x2 | `mPoint` | `u16` |  |  |
| 0x4 | `padding` | `u16` |  |  |

#### `rItemList::rParam::JP_GET`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mJobId` | `u16` |  |  |
| 0x2 | `mPoint` | `u16` |  |  |
| 0x4 | `padding` | `u16` |  |  |

#### `rItemList::rParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rParam::PARAM`

A union of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mParam1` | `u16` |  |  |
| 0x2 | `mParam2` | `u16` |  |  |
| 0x4 | `mParam3` | `u16` |  |  |
| 0x0 | `mAp` | `rItemList::rParam::AP_GET` | 6 |  |
| 0x0 | `mJp` | `rItemList::rParam::JP_GET` | 6 |  |
| 0x0 | `mAbilityAssignment` | `rItemList::rParam::ABILITY_ASSIGNMENT` | 6 |  |
| 0x0 | `mSkillLearning` | `rItemList::rParam::SKILL_LEARNING` | 6 |  |
| 0x0 | `mAbilityLearning` | `rItemList::rParam::ABILITY_LEARNING` | 6 |  |

#### `rItemList::rParam::SKILL_LEARNING`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mJobId` | `u16` |  |  |
| 0x2 | `mSkillNo` | `u16` |  |  |
| 0x4 | `padding` | `u16` |  |  |

#### `rItemList::rProtectorParam`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModelTagId` | `u32` |  |  |
| 0xc | `mPowerRev` | `u32` |  |  |
| 0x10 | `mChance` | `u32` |  |  |
| 0x14 | `mDefense` | `u32` |  |  |
| 0x18 | `mMagicDefense` | `u32` |  |  |
| 0x1c | `mDurability` | `u32` |  |  |
| 0x20 | `mAttack` | `u32` |  |  |
| 0x24 | `mMagicAttack` | `u32` |  |  |
| 0x28 | `mpEquipParamS8List` | `rItemList::rEquipParamS8*` |  |  |
| 0x30 | `mWeight` | `u16` |  |  |
| 0x32 | `mMaxHpRev` | `u16` |  |  |
| 0x34 | `mMaxStRev` | `u16` |  |  |
| 0x36 | `mColorNo` | `u8` |  |  |
| 0x37 | `mSex` | `u8` |  |  |
| 0x38 | `mModelParts` | `u8` |  |  |
| 0x39 | `mEleSlot` | `u8` |  |  |
| 0x3a | `mEquipParamS8Num` | `u8` |  |  |

#### `rItemList::rProtectorParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rVsEnemyParam`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKindType` | `u8` |  |  |
| 0xa | `mParam` | `u16` |  |  |

#### `rItemList::rVsEnemyParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rWeaponParam`

A class of 72 bytes (0x48); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModelTagId` | `u32` |  |  |
| 0xc | `mPowerRev` | `u32` |  |  |
| 0x10 | `mChance` | `u32` |  |  |
| 0x14 | `mDefense` | `u32` |  |  |
| 0x18 | `mMagicDefense` | `u32` |  |  |
| 0x1c | `mDurability` | `u32` |  |  |
| 0x20 | `mAttack` | `u32` |  |  |
| 0x24 | `mMagicAttack` | `u32` |  |  |
| 0x28 | `mShieldStagger` | `u32` |  |  |
| 0x30 | `mpEquipParamS8List` | `rItemList::rEquipParamS8*` |  |  |
| 0x38 | `mWeight` | `u16` |  |  |
| 0x3a | `mMaxHpRev` | `u16` |  |  |
| 0x3c | `mMaxStRev` | `u16` |  |  |
| 0x3e | `mWepCategory` | `u8` |  |  |
| 0x3f | `mColorNo` | `u8` |  |  |
| 0x40 | `mSex` | `u8` |  |  |
| 0x41 | `mModelParts` | `u8` |  |  |
| 0x42 | `mEleSlot` | `u8` |  |  |
| 0x43 | `mPhysicalType` | `u8` |  |  |
| 0x44 | `mElementType` | `u8` |  |  |
| 0x45 | `mEquipParamS8Num` | `u8` |  |  |

#### `rItemList::rWeaponParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `nWeapon::WEAPON_CATEGORY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `HAND` | 0 |  |
| `WEPON_CATEGORY_TOP` | 1 |  |
| `SWORD` | 1 |  |
| `SHIELD` | 2 |  |
| `GSWORD` | 3 |  |
| `SHIELD_L` | 4 |  |
| `MACE` | 5 |  |
| `DAGGER` | 6 |  |
| `BOW` | 7 |  |
| `GUN` | 8 |  |
| `BOW_MG` | 9 |  |
| `QUIVER` | 10 |  |
| `WAND` | 11 |  |
| `WAND_DX` | 12 |  |
| `LANCE` | 13 |  |
| `WIRE` | 14 |  |
| `WEAPON_CATEGORY_NUM` | 15 |  |

#### `rItemList::ITEM_CATEGORY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CATEGORY_NONE` | 0 |  |
| `CATEGORY_USE_ITEM` | 1 |  |
| `CATEGORY_MATERIAL_ITEM` | 2 |  |
| `CATEGORY_ARMS` | 3 |  |
| `CATEGORY_KEY_ITEM` | 4 |  |
| `CATEGORY_JOB_ITEM` | 5 |  |
| `CATEGORY_FURNITURE` | 6 |  |
| `CATEGORY_CRAFT_RECIPE` | 7 |  |
| `CATEGORY_NUM` | 8 |  |

#### `rItemList::KIND_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `KIND_TYPE_NONE` | 0 |  |
| `KIND_TYPE_S8_START` | 1 |  |
| `KIND_TYPE_POISON_DEF` | 1 |  |
| `KIND_TYPE_SLOW_DEF` | 2 |  |
| `KIND_TYPE_OIL_DEF` | 3 |  |
| `KIND_TYPE_BLIND_DEF` | 4 |  |
| `KIND_TYPE_SLEEP_DEF` | 5 |  |
| `KIND_TYPE_WATER_DEF` | 6 |  |
| `KIND_TYPE_SEAL_DEF` | 7 |  |
| `KIND_TYPE_SOFTBODY_DEF` | 8 |  |
| `KIND_TYPE_STONE_DEF` | 9 |  |
| `KIND_TYPE_GOLD_DEF` | 10 |  |
| `KIND_TYPE_SPREAD_DEF` | 11 |  |
| `KIND_TYPE_FROZEN_DEF` | 12 |  |
| `KIND_TYPE_SHOCK_DEF` | 13 |  |
| `KIND_TYPE_SAINT_DEF` | 14 |  |
| `KIND_TYPE_SWOON_DEF` | 15 |  |
| `KIND_TYPE_CURSE_DEF` | 16 |  |
| `KIND_TYPE_DONW_FIRE` | 17 |  |
| `KIND_TYPE_DOWN_ICE` | 18 |  |
| `KIND_TYPE_DOWN_THUNDER` | 19 |  |
| `KIND_TYPE_DOWN_SAINT` | 20 |  |
| `KIND_TYPE_DOWN_BLIND` | 21 |  |
| `KIND_TYPE_DOWN_ATTACK` | 22 |  |
| `KIND_TYPE_DOWN_DEFENCE` | 23 |  |
| `KIND_TYPE_DOWN_MAGIC_AT` | 24 |  |
| `KIND_TYPE_DOWN_MAGIC_DEF` | 25 |  |
| `KIND_TYPE_EROSION_DEF` | 26 |  |
| `KIND_TYPE_ITEMSEAL_DEF` | 27 |  |
| `KIND_TYPE_S8_END` | 28 |  |
| `KIND_TYPE_S8_NUM` | 27 |  |
| `KIND_TYPE_U8_START` | 28 |  |
| `KIND_TYPE_SPIRIT` | 28 |  |
| `KIND_TYPE_SHIELD_STAMINA` | 29 |  |
| `KIND_TYPE_TSHIELD_STORAGE` | 30 |  |
| `KIND_TYPE_ARROW_NUM` | 31 |  |
| `KIND_TYPE_U8_END` | 32 |  |
| `KIND_TYPE_U8_NUM` | 4 |  |
| `KIND_TYPE_S16_START` | 32 |  |
| `KIND_TYPE_FIRE_ELE_DEF` | 32 |  |
| `KIND_TYPE_ICE_ELE_DEF` | 33 |  |
| `KIND_TYPE_THUNDER_ELE_DEF` | 34 |  |
| `KIND_TYPE_SAINT_ELE_DEF` | 35 |  |
| `KIND_TYPE_DARK_ELE_DEF` | 36 |  |
| `KIND_TYPE_S16_END` | 37 |  |
| `KIND_TYPE_S16_NUM` | 5 |  |
| `KIND_TYPE_U16_START` | 37 |  |
| `KIND_TYPE_POISON_SAV` | 37 |  |
| `KIND_TYPE_SLOW_SAV` | 38 |  |
| `KIND_TYPE_OIL_SAV` | 39 |  |
| `KIND_TYPE_BLIND_SAV` | 40 |  |
| `KIND_TYPE_SLEEP_SAV` | 41 |  |
| `KIND_TYPE_WATER_SAV` | 42 |  |
| `KIND_TYPE_SEAL_SAV` | 43 |  |
| `KIND_TYPE_SOFTBODY_SAV` | 44 |  |
| `KIND_TYPE_STONE_SAV` | 45 |  |
| `KIND_TYPE_GOLD_SAV` | 46 |  |
| `KIND_TYPE_SPRED_SAV` | 47 |  |
| `KIND_TYPE_FREEZE_SAV` | 48 |  |
| `KIND_TYPE_SHOCK_SAV` | 49 |  |
| `KIND_TYPE_CROSS_SAV` | 50 |  |
| `KIND_TYPE_DOWN_FIRE_SAV` | 51 |  |
| `KIND_TYPE_DOWN_ICE_SAV` | 52 |  |
| `KIND_TYPE_DOWN_THUNDER_SAV` | 53 |  |
| `KIND_TYPE_DOWN_SAINT_SAV` | 54 |  |
| `KIND_TYPE_DOWN_BLIND_SAV` | 55 |  |
| `KIND_TYPE_DOWN_ATTACK_SAV` | 56 |  |
| `KIND_TYPE_DOWN_DEF_SAV` | 57 |  |
| `KIND_TYPE_DOWN_MAGIC_SAV` | 58 |  |
| `KIND_TYPE_DOWN_MAGIC_DEF_SAV` | 59 |  |
| `KIND_TYPE_STAN_SAV` | 60 |  |
| `KIND_TYPE_U16_END` | 61 |  |
| `KIND_TYPE_U16_NUM` | 24 |  |

#### `rItemList::MATERIAL_CATEGORY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MATERIAL_CATEGORY_START` | 0 |  |
| `MATERIAL_CATEGORY_NONE` | 0 |  |
| `MATERIAL_CATEGORY_METAL` | 1 |  |
| `MATERIAL_CATEGORY_STONE` | 2 |  |
| `MATERIAL_CATEGORY_SAND` | 3 |  |
| `MATERIAL_CATEGORY_CLOTH` | 4 |  |
| `MATERIAL_CATEGORY_THREAD` | 5 |  |
| `MATERIAL_CATEGORY_WOOL` | 6 |  |
| `MATERIAL_CATEGORY_BARK` | 7 |  |
| `MATERIAL_CATEGORY_BONE` | 8 |  |
| `MATERIAL_CATEGORY_FANG` | 9 |  |
| `MATERIAL_CATEGORY_HORN` | 10 |  |
| `MATERIAL_CATEGORY_SHELL` | 11 |  |
| `MATERIAL_CATEGORY_WING` | 12 |  |
| `MATERIAL_CATEGORY_JEWEL` | 13 |  |
| `MATERIAL_CATEGORY_GRASS` | 14 |  |
| `MATERIAL_CATEGORY_FLOWER` | 15 |  |
| `MATERIAL_CATEGORY_NUTS` | 16 |  |
| `MATERIAL_CATEGORY_MUSHROOM` | 17 |  |
| `MATERIAL_CATEGORY_WOODCHIP` | 18 |  |
| `MATERIAL_CATEGORY_LIQUID` | 19 |  |
| `MATERIAL_CATEGORY_BANDEROLE` | 20 |  |
| `MATERIAL_CATEGORY_ALCHE` | 21 |  |
| `MATERIAL_CATEGORY_MEAT` | 22 |  |
| `MATERIAL_CATEGORY_OTHER` | 23 |  |
| `MATERIAL_CATEGORY_ELEMENT_WEP` | 24 |  |
| `MATERIAL_CATEGORY_ELEMENT_ARMOR` | 25 |  |
| `MATERIAL_CATEGORY_SPECIAL_WEP` | 26 |  |
| `MATERIAL_CATEGORY_SPECIAL_ARMOR` | 27 |  |
| `MATERIAL_CATEGORY_COLOR` | 28 |  |
| `MATERIAL_CATEGORY_APPRAISAL` | 29 |  |
| `MATERIAL_CATEGORY_SPECIALTY_GOODS` | 30 |  |
| `MATERIAL_CATEGORY_NUM` | 31 |  |

#### `rItemList::SEX_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SEX_TYPE_NONE` | 0 |  |
| `SEX_TYPE_BOTH` | 1 |  |
| `SEX_TYPE_MAN` | 2 |  |
| `SEX_TYPE_WOMAN` | 3 |  |
| `SEX_TYPE_NUM` | 4 |  |

#### `rItemList::USE_CATEGORY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `USE_CATEGORY_DUMMY` | 0 |  |
| `USE_CATEGORY_NONE` | 1 |  |
| `USE_CATEGORY_THROW` | 2 |  |
| `USE_CATEGORY_MINE` | 3 |  |
| `USE_CATEGORY_LUMBER` | 4 |  |
| `USE_CATEGORY_KEY` | 5 |  |
| `USE_CATEGORY_JOBITEM` | 6 |  |
| `USE_CATEGORY_UNUSE` | 7 |  |
| `USE_CATEGORY_DOOR_KEY` | 8 |  |
| `USE_CATEGORY_NUM` | 9 |  |

#### `rItemList::rItemParam::ELEMENT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ELEMENT_TYPE_NONE` | 0 |  |
| `ELEMENT_TYPE_FIRE` | 1 |  |
| `ELEMENT_TYPE_ICE` | 2 |  |
| `ELEMENT_TYPE_THUNDER` | 3 |  |
| `ELEMENT_TYPE_SAINT` | 4 |  |
| `ELEMENT_TYPE_DARK` | 5 |  |
| `ELEMENT_TYPE_NUM` | 6 |  |

#### `rItemList::rItemParam::EQUIP_SUB_CATEGORY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EQUIP_SUB_CATEGORY_NONE` | 0 |  |
| `EQUIP_SUB_CATEGORY_TOP` | 1 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_COMMON` | 1 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_RING` | 2 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_BRACELET` | 3 |  |
| `EQUIP_SUB_CATEGORY_JEWELRY_PIERCE` | 4 |  |
| `EQUIP_SUB_CATEGORY_MAX` | 5 |  |
| `EQUIP_SUB_CATEGORY_NUM` | 4 |  |

#### `rItemList::rItemParam::FLAG_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FLAG_TYPE_SELL` | 0 |  |
| `FLAG_TYPE_BAZAAR` | 1 |  |
| `FLAG_TYPE_UNUSE_LOBBY` | 2 |  |
| `FLAG_TYPE_USE_NPC` | 3 |  |
| `FLAG_TYPE_NUM` | 4 |  |

#### `rItemList::rItemParam::PHYSICAL_DEF_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PHYSICAL_DEF_TYPE_SWORD` | 0 |  |
| `PHYSICAL_DEF_TYPE_HIT` | 1 |  |
| `PHYSICAL_DEF_TYPE_ARROW` | 2 |  |
| `PHYSICAL_DEF_TYPE_NUM` | 3 |  |

#### `rItemList::rItemParam::PHYSICAL_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PHYSICAL_TYPE_SWORD` | 0 |  |
| `PHYSICAL_TYPE_HIT` | 1 |  |
| `PHYSICAL_TYPE_ARROW` | 2 |  |
| `PHYSICAL_TYPE_NUM` | 3 |  |

#### `rItemList::rParam::ELEMENT_PARAM_KIND`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `KIND_NONE_ELEMENT` | 0 |  |
| `WEIGHT_DOWN_ELEMENT` | 1 |  |
| `SpredSav_UP_ELEMENT` | 2 |  |
| `FreezeSav_UP_ELEMENT` | 3 |  |
| `ShockSav_UP_ELEMENT` | 4 |  |
| `CrossSav_UP_ELEMENT` | 5 |  |
| `BlindSav_UP_ELEMENT` | 6 |  |
| `ATTACK_UP_ELEMENT` | 7 |  |
| `MAGICATTACK_UP_ELEMENT` | 8 |  |
| `POWERREV_UP_ELEMENT` | 9 |  |
| `StanSav_UP_ELEMENT` | 10 |  |
| `PoisonSav_UP_ELEMENT` | 11 |  |
| `SlowSav_UP_ELEMENT` | 12 |  |
| `SleepSav_UP_ELEMENT` | 13 |  |
| `WaterSav_UP_ELEMENT` | 14 |  |
| `OilSav_UP_ELEMENT` | 15 |  |
| `SealSav_UP_ELEMENT` | 16 |  |
| `SoftBodySav_UP_ELEMENT` | 17 |  |
| `StoneSav_UP_ELEMENT` | 18 |  |
| `GoldSav_UP_ELEMENT` | 19 |  |
| `FallFireSav_UP_ELEMENT` | 20 |  |
| `FallIceSav_UP_ELEMENT` | 21 |  |
| `FallThunderSav_UP_ELEMENT` | 22 |  |
| `FallSaintSav_UP_ELEMENT` | 23 |  |
| `FallBlindSav_UP_ELEMENT` | 24 |  |
| `FallAttackSav_UP_ELEMENT` | 25 |  |
| `FallDefSav_UP_ELEMENT` | 26 |  |
| `FallMagicSav_UP_ELEMENT` | 27 |  |
| `FallMagicDefSav_UP_ELEMENT` | 28 |  |
| `DEFENCE_UP_ELEMENT` | 29 |  |
| `MAGICDEFENSE_UP_ELEMENT` | 30 |  |
| `DURABILITY_UP_ELEMENT` | 31 |  |
| `SPIRIT_UP_ELEMENT` | 32 |  |
| `HP_UP_ELEMENT` | 33 |  |
| `ST_UP_ELEMENT` | 34 |  |
| `ShinRyokuRev_UP_ELEMENT` | 35 |  |
| `FireEleDef_UP_ELEMENT` | 36 |  |
| `IceEleDef_UP_ELEMENT` | 37 |  |
| `ThunderEleDef_UP_ELEMENT` | 38 |  |
| `SaintEleDef_UP_ELEMENT` | 39 |  |
| `DarkEleDef_UP_ELEMENT` | 40 |  |
| `SpredDef_UP_ELEMENT` | 41 |  |
| `FreezeDef_UP_ELEMENT` | 42 |  |
| `ShockDef_UP_ELEMENT` | 43 |  |
| `CrossDef_UP_ELEMENT` | 44 |  |
| `BlindDef_UP_ELEMENT` | 45 |  |
| `PoisonDef_UP_ELEMENT` | 46 |  |
| `SlowDef_UP_ELEMENT` | 47 |  |
| `SleepDef_UP_ELEMENT` | 48 |  |
| `StanDef_UP_ELEMENT` | 49 |  |
| `WaterDef_UP_ELEMENT` | 50 |  |
| `OilDef_UP_ELEMENT` | 51 |  |
| `SealDef_UP_ELEMENT` | 52 |  |
| `CurseDef_UP_ELEMENT` | 53 |  |
| `SoftBodyDef_UP_ELEMENT` | 54 |  |
| `StoneDef_UP_ELEMENT` | 55 |  |
| `GoldDef_UP_ELEMENT` | 56 |  |
| `FallFireDef_UP_ELEMENT` | 57 |  |
| `FallIceDef_UP_ELEMENT` | 58 |  |
| `FallThunderDef_UP_ELEMENT` | 59 |  |
| `FallSaintDef_UP_ELEMENT` | 60 |  |
| `FallBlindDef_UP_ELEMENT` | 61 |  |
| `FallAttackDef_UP_ELEMENT` | 62 |  |
| `FallDefenceDef_UP_ELEMENT` | 63 |  |
| `FallMagicAttackDef_UP_ELEMENT` | 64 |  |
| `FallMagicDefenceDef_UP_ELEMENT` | 65 |  |
| `VsEm00_UP_ELEMENT` | 66 |  |
| `VsEm01_UP_ELEMENT` | 67 |  |
| `VsEm02_UP_ELEMENT` | 68 |  |
| `VsEm03_UP_ELEMENT` | 69 |  |
| `VsEm04_UP_ELEMENT` | 70 |  |
| `VsEm05_UP_ELEMENT` | 71 |  |
| `VsEm06_UP_ELEMENT` | 72 |  |
| `VsEm07_UP_ELEMENT` | 73 |  |
| `VsEm08_UP_ELEMENT` | 74 |  |
| `VsEm09_UP_ELEMENT` | 75 |  |
| `VsEm10_UP_ELEMENT` | 76 |  |
| `VsEm11_UP_ELEMENT` | 77 |  |
| `VsEm12_UP_ELEMENT` | 78 |  |
| `VsEm13_UP_ELEMENT` | 79 |  |
| `VsEm14_UP_ELEMENT` | 80 |  |
| `Color_ELEMENT` | 81 |  |
| `DASH_ST_UP` | 82 |  |
| `JUMP_UP` | 83 |  |
| `CLIME_SPD_UP` | 84 |  |
| `AWAKENING_WEIGHT_LIGHTRY` | 85 |  |
| `LOW_LV_EXP_UP` | 86 |  |
| `ABILITY` | 87 |  |
| `VsEm15_UP_ELEMENT` | 88 |  |
| `ELEMENT_PARAM_KIND_NUM` | 89 |  |

#### `rItemList::rParam::PARAM_KIND`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `KIND_NONE` | 0 |  |
| `HP_RECOVER` | 1 |  |
| `ST_RECOVER` | 2 |  |
| `POISON_CLEAR` | 3 |  |
| `SlOW_CLEAR` | 4 |  |
| `SLEEP_CLEAR` | 5 |  |
| `STAN_CLEAR` | 6 |  |
| `WATER_CLEAR` | 7 |  |
| `OIL_CLEAR` | 8 |  |
| `SEAL_CLEAR` | 9 |  |
| `SOFTBODY_CLEAR` | 10 |  |
| `STONE_CLEAR` | 11 |  |
| `GOLD_CLEAR` | 12 |  |
| `SPREAD_CLEAR` | 13 |  |
| `FREEZE_CLEAR` | 14 |  |
| `FALLFIRE_CLEAR` | 15 |  |
| `FALLICE_CLEAR` | 16 |  |
| `FALLTHUNDER_CLEAR` | 17 |  |
| `FALLSAINT_CLEAR` | 18 |  |
| `FALLBLIND_CLEAR` | 19 |  |
| `FALLATTACK_CLEAR` | 20 |  |
| `FALLDEF_CLEAR` | 21 |  |
| `FALLMAGIC_CLEAR` | 22 |  |
| `FALLMAGICDEF_CLEAR` | 23 |  |
| `ATTACK_UP` | 24 |  |
| `DEFENCE_UP` | 25 |  |
| `MAGICATTACK_UP` | 26 |  |
| `MAGICDEFENSE_UP` | 27 |  |
| `POWERREV_UP` | 28 |  |
| `DURABILITY_UP` | 29 |  |
| `SPIRIT_UP` | 30 |  |
| `HP_UP` | 31 |  |
| `ENDURANCE_UP` | 32 |  |
| `BLIND_CLEAR` | 33 |  |
| `REVIVAL_ONE` | 34 |  |
| `REVIVAL_THREE` | 35 |  |
| `LANTERN_ON` | 36 |  |
| `GOLD_CHANGE` | 110 |  |
| `RIM_CHANGE` | 111 |  |
| `DOGMA_CHANGE` | 112 |  |
| `MEDAL_POISON` | 113 |  |
| `MEDAL_SLEEP` | 114 |  |
| `MEDAL_STAN` | 115 |  |
| `MEDAL_FALLFIRE` | 116 |  |
| `MEDAL_FALLICE` | 117 |  |
| `MEDAL_FALLTHUNDER` | 118 |  |
| `MEDAL_FALLSAINT` | 119 |  |
| `MEDAL_FALLBLIND` | 120 |  |
| `MEDAL_SEAL` | 121 |  |
| `MEDAL_STONE` | 122 |  |
| `MEDAL_GOLD` | 123 |  |
| `CURRENCY` | 124 |  |
| `THUNDER_CLEAR` | 125 |  |
| `EROSION_CLEAR` | 126 |  |
| `EROSION_GUARD_UP` | 127 |  |
| `JOB_POINT` | 128 |  |
| `AREA_POINT` | 129 |  |
| `SKILL_LEARN` | 130 |  |
| `ABILITY_LEARN` | 131 |  |
| `PAWN_USE` | 132 |  |
| `KIND_NUM` | 133 |  |

#### `rItemList::rVsEnemyParam::EM_PHYLOGENY_KIND`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EM_PHYLOGENY_KIND_NONE` | 0 |  |
| `EM_PHYLOGENY_KIND_01` | 1 |  |
| `EM_PHYLOGENY_KIND_02` | 2 |  |
| `EM_PHYLOGENY_KIND_03` | 3 |  |
| `EM_PHYLOGENY_KIND_04` | 4 |  |
| `EM_PHYLOGENY_KIND_05` | 5 |  |
| `EM_PHYLOGENY_KIND_06` | 6 |  |
| `EM_PHYLOGENY_KIND_07` | 7 |  |
| `EM_PHYLOGENY_KIND_08` | 8 |  |
| `EM_PHYLOGENY_KIND_09` | 9 |  |
| `EM_PHYLOGENY_KIND_0A` | 10 |  |
| `EM_PHYLOGENY_KIND_0B` | 11 |  |
| `EM_PHYLOGENY_KIND_0C` | 12 |  |
| `EM_PHYLOGENY_KIND_0D` | 13 |  |
| `EM_PHYLOGENY_KIND_0E` | 14 |  |
| `EM_PHYLOGENY_KIND_0F` | 15 |  |
| `EM_PHYLOGENY_KIND_10` | 16 |  |
| `EM_PHYLOGENY_KIND_NUM` | 17 |  |

### Readers

- `cCraftParam::copyParam` (`shared/cItemParam.cpp`)
- `cCraftParam::getElementParam` (`shared/cItemParam.cpp`)
- `cCraftParam::setPlusParam` (`shared/cItemParam.cpp`)
- `cEquipData::calcAbilityElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcAttackUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcAwakeningWeightLightryElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcBlindDefUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcBlindSavUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcClimeSpdUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcColorElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcCrossDefUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcCrossSavUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcCurseDefUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcDarkEleDefUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcDashStUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcDefenceUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcDurabilityUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcFallAttackDefUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcFallAttackSavUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcFallBlindDefUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcFallBlindSavUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcFallDefSavUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcFallDefenceDefUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcFallFireDefUpElement` (`shared/cEquipData.cpp`)
- `cEquipData::calcFallFireSavUpElement` (`shared/cEquipData.cpp`)
- and 121 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/etc/itemlist.ipa` | 1,257,310 | `base/etc` |
| `base.arc:etc\itemlist` | 269,072 packed, 1,257,310 unpacked | `.` |
