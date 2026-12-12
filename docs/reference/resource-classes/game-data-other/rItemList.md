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
| [Base chain](../../glossary.md#base-chain) | `rItemList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rItemList.h`](/recompilation/src/DD_ONLINE/prog/rItemList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rItemList::load` (0x68ca10, a [recorded body](../../glossary.md#recorded-body)) reads the magic and the version (either wrong returns false), then six counts: items (`rItemParam`), item parameters (`rParam`), versus-enemy parameters (`rVsEnemyParam`), weapon parameters (`rWeaponParam`), armour parameters (`rProtectorParam`) and per-kind equipment parameters (`rEquipParamS8`). It allocates each array (16-byte aligned), then reads the records; a weapon's per-kind parameters come from the `rEquipParamS8` pool, which `rWeaponParam::load` takes with a use count *(how the item records point into the other pools is not examined here)*. The lists end in `mpParamList`, `mpVsParamList`, `mpWeaponParamList`, `mpProtectParamList` and `mpEquipParamS8List` (0x80 to 0xc0, each with its count), and `mpIndexTbl` (0xd0) with `mMaxId` maps an item id to its record *(inferred from the names)*.

An `rParam` holds a kind type and a 6-byte union whose form the kind picks *(inferred)* (AP or JP gained, an ability assignment, a skill or ability learned, or three plain values). An `rWeaponParam` holds the model tag, power, chance, physical and magic defence and attack, durability, shield stagger, weight, HP and stamina bonuses, category, colour, sex, model parts, element slot, physical and element types and more.

`rItemList::save` (0x68ce50) writes the same counts and records back.

## Sample values

`nativePC/rom/base/etc/itemlist.ipa` (1,257,310 bytes): 13,459 records in the extractor's `ItemParamList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

`rItemList` is the item catalogue: every item the game knows, what kind it is and what it does. One record, `rItemList::rItemParam`, stands for each of the 13,459 items, keyed by an item id the rest of the game names it by (a [quest](../../glossary.md#quest) reward, a shop's goods, a gathering list). The record carries what every item has (its name's message number, category, price, stack size, rank, level and job limits, icon) and points into five shared pools for what only some items have: the effects of usable items (`rParam`: 200 HP for a Healing Potion), bonuses against enemy families (`rVsEnemyParam`), and for the 11,683 pieces of equipment a weapon or an armour record (`rWeaponParam`, `rProtectorParam`) whose small bonuses (`rEquipParamS8`: a resistance, an inflicted status) sit in a fifth pool. A weapon's or armour's `mModelTagId` names the archive its model comes from, which is how an item becomes something a character wears ([Equipment parts](../../../explanation/resources/equipment-parts.md)). How the game uses the catalogue, from the bags to crafting, is on [Items, equipment and crafting](../../../explanation/features/items.md).

<!-- data-model:generated begin -->
The classes `rItemList` holds its data in: 26 types with 247 fields; of the types, its own code names 17 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rItemList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rItemList::MyDTI` | The run-time type record of the class; no data from the file. | `MtDTI` | 0 |
| `rItemList::rEquipParamS32` | A 32-bit form of the equipment bonus; the load never builds one. *(inferred: no read of it in `rItemList::load`)* | `MtObject` | 3 |
| `rItemList::rEquipParamS32::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rItemList::rEquipParamS8` | A small equipment bonus (a resistance, an inflicted status, a slayer bonus; `KIND_TYPE`): 6,386 in the file, shared by the weapons and the armour. | `MtObject` | 3 |
| `rItemList::rEquipParamS8::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rItemList::rItemParam` | One item of the catalogue: 13,459 in the file, ids 34 to 17,154, each read by `rItemParam::load`. 11,683 are equipment, 1,224 materials, 330 consumables, the rest key, job, furniture, recipe and other items. | `MtObject` | 22 |
| `rItemList::rItemParam::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rItemList::rItemParamXml` | The flat, editor-side form of an item, every value in one record; no file reads it. *(inferred: the name and no read in `load`)* | `MtObject` | 132 |
| `rItemList::rItemParamXml::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rItemList::rParam` | An effect of a usable item (HP or stamina recovered, a status cleared, AP or JP gained, a skill or ability learned): 1,120 in the file, one pool the items point into. | `MtObject` | 2 |
| `rItemList::rParam::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rItemList::rProtectorParam` | The combat data of armour, clothing and accessories (equipment categories 3 to 12): 6,840 in the file. | `MtObject` | 17 |
| `rItemList::rProtectorParam::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rItemList::rVsEnemyParam` | A bonus against one enemy family (`EM_PHYLOGENY_KIND`): 973 in the file. | `MtObject` | 2 |
| `rItemList::rVsEnemyParam::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rItemList::rWeaponParam` | The combat data of a weapon (equipment categories 1 and 2, main and sub weapon): 4,843 in the file. | `MtObject` | 21 |
| `rItemList::rWeaponParam::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rItemList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpItemList` | `rItemList::rItemParam*` |  | The 13,459 item records, in file order. *(read: `load`)* |
| 0x78 | `mArrayDataNum` | `u32` |  | The number of item records, the first count of the file. *(read: `load`)* |
| 0x80 | `mpParamList` | `rItemList::rParam*` |  | The pool of usable-item effects (`rParam`), 1,120 records. *(read: `load`)* |
| 0x88 | `mArrayParamDataNum` | `u32` |  | The size of the effect pool. *(read: `load`)* |
| 0x90 | `mpVsParamList` | `rItemList::rVsEnemyParam*` |  | The pool of enemy-family bonuses, 973 records. *(read: `load`)* |
| 0x98 | `mArrayVsParamDataNum` | `u32` |  | The size of the enemy-family pool. *(read: `load`)* |
| 0xa0 | `mpWeaponParamList` | `rItemList::rWeaponParam*` |  | The pool of weapon records, 4,843. *(read: `load`)* |
| 0xa8 | `mArrayWeaponParamDataNum` | `u32` |  | The size of the weapon pool. *(read: `load`)* |
| 0xb0 | `mpProtectParamList` | `rItemList::rProtectorParam*` |  | The pool of armour records, 6,840. *(read: `load`)* |
| 0xb8 | `mArrayProtectParamDataNum` | `u32` |  | The size of the armour pool. *(read: `load`)* |
| 0xc0 | `mpEquipParamS8List` | `rItemList::rEquipParamS8*` |  | The pool of equipment bonuses, 6,386; each weapon or armour record takes a run of it. *(read: `load`)* |
| 0xc8 | `mArrayEquipParamS8DataNum` | `u32` |  | The size of the bonus pool. *(read: `load`)* |
| 0xd0 | `mpIndexTbl` | `u16*` |  | The item id → record index table, `mMaxId` + 1 entries, 0xffff where no item has the id; built by `createIndexTable`, read by `getItemList(id)`. |
| 0xd8 | `mMaxId` | `u32` |  | The largest item id, 17,154 in this file. *(read: `createIndexTable`)* |

### Nested types

#### `rItemList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rEquipParamS32`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKindType` | `u8` |  | The bonus kind (`KIND_TYPE`). *(inferred: as `rEquipParamS8`)* |
| 0x9 | `mForm` | `u8` |  | Which member of the value union holds the value. *(inferred: as `rEquipParamS8`)* |
| 0xc | `mValue` | `rItemList::rEquipParamS32::PARAM` | 4 | The bonus value. *(inferred: as `rEquipParamS8`)* |

#### `rItemList::rEquipParamS32::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rEquipParamS32::PARAM`

A union of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `anonymous_type` |  | An unnamed struct of the union: the value with its padding. |
| 0x0 | `mValueS32` | `s32` |  | The value read as signed. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | An unnamed struct of the union: the value with its padding. |
| 0x0 | `mValueU32` | `u32` |  | The value read as unsigned. |

#### `rItemList::rEquipParamS8`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKindType` | `u8` |  | The bonus kind, a `KIND_TYPE` enumerator: resistances (1 to 27), inflicted statuses and slayer bonuses; kind 60 is the most common (2,750 of 6,386). *(read: `rEquipParamS8::load`)* |
| 0x9 | `mForm` | `u8` |  | `FORM_TYPE`: which member of `mValue` the load fills, s8 (0), u8 (1), s16 (2) or u16 (3); over the file 1,592, 1,232, 149 and 3,413. *(read: `rEquipParamS8::load`)* |
| 0xa | `mValue` | `rItemList::rEquipParamS8::PARAM` | 2 | The bonus's size, 1 or 2 bytes in the file as `mForm` says. *(read: `rEquipParamS8::load`)* |

#### `rItemList::rEquipParamS8::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rEquipParamS8::PARAM`

A union of 2 bytes (0x2); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `anonymous_type` |  | An unnamed struct of the union: one form of the value with its padding. |
| 0x0 | `mValueS8` | `s8` |  | The value when `mForm` is `FORM_TYPE_S8`. |
| 0x1 | `mPaddingS8` | `u8` |  | Unused byte beside the s8 value. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | An unnamed struct of the union: one form of the value with its padding. |
| 0x0 | `mValueU8` | `u8` |  | The value when `mForm` is `FORM_TYPE_U8`. |
| 0x1 | `mPaddingU8` | `u8` |  | Unused byte beside the u8 value. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | An unnamed struct of the union: one form of the value with its padding. |
| 0x0 | `mValueS16` | `s16` |  | The value when `mForm` is `FORM_TYPE_S16`. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | An unnamed struct of the union: one form of the value with its padding. |
| 0x0 | `mValueU16` | `u16` |  | The value when `mForm` is `FORM_TYPE_U16`. |

#### `rItemList::rItemParam`

A class of 104 bytes (0x68); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemId` | `u32` |  | The item id other data names the item by (quest rewards, shops, gathering lists); unique, 34 to 17,154. *(read: `getItemList` through `mpIndexTbl`)* |
| 0xc | `mNameId` | `u32` |  | The message number of the item's name and description in the item-name and item-info GMDs: `getItemName` and `getItemInfo` look it up (item 34, name 0: "Healing Potion"). |
| 0x10 | `mCategory2` | `rItemList::rItemParam::SUB_CATEGORY` | 4 | The sub-category union: for equipment the equipment category (byte 0) and sub-category (bytes 2 and 3), else the use or material category. *(read: `getEquipCategory`, `getEquipSubCategory`)* |
| 0x14 | `mPrice` | `u32` |  | The item's price. *(inferred: the name; 7 for a Healing Potion)* |
| 0x18 | `mSortNo` | `u32` |  | The item's place in the default sort order of item lists. *(read: the sorts of `sItemManager::cSortParam`)* |
| 0x1c | `mNameSortNo` | `u32` |  | The item's place when lists sort by name. *(read: `sItemManager::cSortParam::sortByName`)* |
| 0x20 | `mAttackStatus` | `u32` |  | The status a thrown item inflicts. *(inferred: the name; read by `cHumanActItemThrow::init`)* |
| 0x24 | `mIsUseJob` | `u32` |  | A bit per job that may use the item, bit n for job n (`getUseJob(jobType)`); 0 means any job (ddon-extractor's names: 2 is Fighter). |
| 0x28 | `mpItemParamList` | `rItemList::rParam*` |  | The item's effects, a run of `mParamNum` records in the effect pool. *(read: `rItemParam::load`)* |
| 0x30 | `mParamNum` | `u32` |  | The number of effects. *(read: `rItemParam::load`)* |
| 0x38 | `mpVsEmList` | `rItemList::rVsEnemyParam*` |  | The item's enemy-family bonuses, a run in the pool. *(read: `rItemParam::load`)* |
| 0x40 | `mVsEmNum` | `u32` |  | The number of enemy-family bonuses. *(read: `rItemParam::load`)* |
| 0x48 | `mpWeaponParam` | `rItemList::rWeaponParam*` |  | The weapon record, set when the item is a weapon (`isWeaponElement`), else null. *(read: `rItemParam::load`)* |
| 0x50 | `mpProtectorParam` | `rItemList::rProtectorParam*` |  | The armour record, set when the item is armour (`isProtectorElement`), else null. *(read: `rItemParam::load`)* |
| 0x58 | `mFlag` | `u16` |  | `FLAG_TYPE` bits: sellable (12,939 items), bazaar (615), not usable in the lobby (12), usable by NPCs (584). |
| 0x5a | `mIconNo` | `u16` |  | The icon's number in the item icon sheet. *(inferred: the name)* |
| 0x5c | `mIsUseLv` | `u16` |  | The level needed to use or equip the item, 0 to 80. *(read: `getUseLv`)* |
| 0x5e | `mCategory` | `u8` |  | The item category, `ITEM_CATEGORY`: 1 use (330), 2 material (1,224), 3 equipment (11,683), 4 key (21), 5 job (19), 6 furniture (90), 7 recipe (58); the file also holds 8, 9, 10 and 12, past `CATEGORY_NUM`, which ddon-extractor names profile background, edit parts, emotion and pawn talk. *(read: `getEquipCategory` tests 3)* |
| 0x5f | `mStackMax` | `u8` |  | How many fit in one stack: 1 (11,880 items), 10, 50, 99 or 255. *(read: `getStackMax`)* |
| 0x60 | `mRank` | `u8` |  | The item's rank, 0 to 75. *(read: `getRank`)* |
| 0x61 | `mGrade` | `u8` |  | The enhancement grade of an equipment item, 0 to 4 in nearly all (4,790 at 0). *(read: `getGrade`; `cGUIUtility::setupGradeIcon`)* |
| 0x62 | `mIconColNo` | `u8` |  | The icon's colour variant. *(inferred: the name)* |

#### `rItemList::rItemParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rItemParam::SUB_CATEGORY`

A union of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `anonymous_type` |  | The unnamed struct of the equipment form: `mEquipCategory`, `_padding`, `mEquipSubCategory`. |
| 0x0 | `mEquipCategory` | `u8` |  | For an equipment item, the equipment slot category: 1 main weapon (4,171), 2 sub weapon (672), 3 helm, 4 body armour, 5 body clothing, 6 arms, 7 legs armour, 8 legs clothing, 9 accessory, 10 jewellery, 11 lantern, 12 costume (ddon-extractor's names); `getEquipCategory` maps 12 to 4. |
| 0x1 | `_padding` | `u8` |  | Unused byte. |
| 0x2 | `mEquipSubCategory` | `u16` |  | `EQUIP_SUB_CATEGORY` of an equipment item. *(read: `getEquipSubCategory`)* |
| 0x0 | `mUseCategory` | `rItemList::USE_CATEGORY` |  | The use category of a consumable (`USE_CATEGORY`). |
| 0x0 | `mMaterialCategory` | `rItemList::MATERIAL_CATEGORY` |  | The material category of a material (`MATERIAL_CATEGORY`). *(read: `getMaterialCategory`)* |
| 0x0 | `mCategory` | `u32` |  | The whole union read as one `u32`. *(read: `rItemParam::load`)* |

#### `rItemList::rItemParamXml`

A class of 352 bytes (0x160); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemId` | `u32` |  | As `rItemParam::mItemId`. |
| 0xc | `mNameId` | `u32` |  | As `rItemParam::mNameId`. |
| 0x10 | `mCategory` | `rItemList::ITEM_CATEGORY` |  | As `rItemParam::mCategory`. |
| 0x14 | `mMaterialCategory` | `rItemList::MATERIAL_CATEGORY` |  | As `SUB_CATEGORY::mMaterialCategory`. |
| 0x18 | `mPrice` | `u32` |  | As `rItemParam::mPrice`. |
| 0x1c | `mIsSell` | `bool` |  | `FLAG_TYPE_SELL` as a bool. |
| 0x1d | `mIsBazaar` | `bool` |  | `FLAG_TYPE_BAZAAR` as a bool. |
| 0x1e | `mStackMax` | `u8` |  | As `rItemParam::mStackMax`. |
| 0x1f | `mRank` | `u8` |  | As `rItemParam::mRank`. |
| 0x20 | `mGrade` | `u8` |  | As `rItemParam::mGrade`. |
| 0x21 | `mIconColNo` | `u8` |  | As `rItemParam::mIconColNo`. |
| 0x22 | `mIconNo` | `u16` |  | As `rItemParam::mIconNo`. |
| 0x24 | `mArrowNum` | `u8` |  | The arrows a quiver holds. *(inferred: the name)* |
| 0x25 | `mTShieldStorage` | `u8` |  | A storage value of a shield. *(inferred: the name)* |
| 0x28 | `mSortNo` | `u32` |  | As `rItemParam::mSortNo`. |
| 0x2c | `mNameSortNo` | `u32` |  | As `rItemParam::mNameSortNo`. |
| 0x30 | `mUseType` | `rItemList::USE_CATEGORY` |  | As `SUB_CATEGORY::mUseCategory`. |
| 0x34 | `mAttackStatus` | `u32` |  | As `rItemParam::mAttackStatus`. |
| 0x38 | `mIsUnUseLobby` | `bool` |  | `FLAG_TYPE_UNUSE_LOBBY` as a bool. |
| 0x3c | `mWepCategory` | `nWeapon::WEAPON_CATEGORY` |  | As `rWeaponParam::mWepCategory`. |
| 0x40 | `mEquip` | `u8` |  | The equipment category. *(inferred: the name)* |
| 0x41 | `mPhysicalType` | `u8` |  | As `rWeaponParam::mPhysicalType`. |
| 0x42 | `mElementType` | `u8` |  | As `rWeaponParam::mElementType`. |
| 0x43 | `mEleSlot` | `u8` |  | As the weapon's or armour's `mEleSlot`. |
| 0x44 | `mIsJob01` | `bool` |  | Job 1 may use it: one bit of `rItemParam::mIsUseJob` as a bool. *(inferred: the name)* |
| 0x45 | `mIsJob02` | `bool` |  | Job 2 may use it. *(inferred: the name)* |
| 0x46 | `mIsJob03` | `bool` |  | Job 3 may use it. *(inferred: the name)* |
| 0x47 | `mIsJob04` | `bool` |  | Job 4 may use it. *(inferred: the name)* |
| 0x48 | `mIsJob05` | `bool` |  | Job 5 may use it. *(inferred: the name)* |
| 0x49 | `mIsJob06` | `bool` |  | Job 6 may use it. *(inferred: the name)* |
| 0x4a | `mIsJob07` | `bool` |  | Job 7 may use it. *(inferred: the name)* |
| 0x4b | `mIsJob08` | `bool` |  | Job 8 may use it. *(inferred: the name)* |
| 0x4c | `mIsJob09` | `bool` |  | Job 9 may use it. *(inferred: the name)* |
| 0x4d | `mIsJob10` | `bool` |  | Job 10 may use it. *(inferred: the name)* |
| 0x4e | `mIsUseLv` | `u16` |  | As `rItemParam::mIsUseLv`. |
| 0x50 | `mWeight` | `u16` |  | As the weapon's or armour's `mWeight`. |
| 0x52 | `mIsUseNpc` | `bool` |  | `FLAG_TYPE_USE_NPC` as a bool. |
| 0x53 | `mColorNo` | `u8` |  | As the weapon's or armour's `mColorNo`. |
| 0x54 | `mSex` | `u8` |  | As the weapon's or armour's `mSex`. |
| 0x55 | `mModelParts` | `u8` |  | As the weapon's or armour's `mModelParts`. |
| 0x56 | `mShieldStamina` | `u8` |  | The stamina a shield's block costs. *(inferred: the name)* |
| 0x58 | `mModelTagId` | `u32` |  | As the weapon's or armour's `mModelTagId`. |
| 0x5c | `mAttack` | `u32` |  | As the weapon's `mAttack`. |
| 0x60 | `mMagicAttack` | `u32` |  | As the weapon's `mMagicAttack`. |
| 0x64 | `mPowerRev` | `u32` |  | As the weapon's `mPowerRev`. |
| 0x68 | `mShieldStagger` | `u32` |  | As the weapon's `mShieldStagger`. |
| 0x6c | `mVsEm00` | `u16` |  | The bonus against enemy family 0x00 (`EM_PHYLOGENY_KIND`), flat. *(inferred: the name)* |
| 0x6e | `mVsEm01` | `u16` |  | The bonus against enemy family 0x01. *(inferred: the name)* |
| 0x70 | `mVsEm02` | `u16` |  | The bonus against enemy family 0x02. *(inferred: the name)* |
| 0x72 | `mVsEm03` | `u16` |  | The bonus against enemy family 0x03. *(inferred: the name)* |
| 0x74 | `mVsEm04` | `u16` |  | The bonus against enemy family 0x04. *(inferred: the name)* |
| 0x76 | `mVsEm05` | `u16` |  | The bonus against enemy family 0x05. *(inferred: the name)* |
| 0x78 | `mVsEm06` | `u16` |  | The bonus against enemy family 0x06. *(inferred: the name)* |
| 0x7a | `mVsEm07` | `u16` |  | The bonus against enemy family 0x07. *(inferred: the name)* |
| 0x7c | `mVsEm08` | `u16` |  | The bonus against enemy family 0x08. *(inferred: the name)* |
| 0x7e | `mVsEm09` | `u16` |  | The bonus against enemy family 0x09. *(inferred: the name)* |
| 0x80 | `mVsEm0a` | `u16` |  | The bonus against enemy family 0x0a. *(inferred: the name)* |
| 0x82 | `mVsEm0b` | `u16` |  | The bonus against enemy family 0x0b. *(inferred: the name)* |
| 0x84 | `mVsEm0c` | `u16` |  | The bonus against enemy family 0x0c. *(inferred: the name)* |
| 0x86 | `mVsEm0d` | `u16` |  | The bonus against enemy family 0x0d. *(inferred: the name)* |
| 0x88 | `mVsEm0e` | `u16` |  | The bonus against enemy family 0x0e. *(inferred: the name)* |
| 0x8a | `mVsEm0f` | `u16` |  | The bonus against enemy family 0x0f. *(inferred: the name)* |
| 0x8c | `mSpirit` | `u8` |  | A spirit value. *(inferred: the name)* |
| 0x8e | `mPoisonSav` | `u16` |  | The poison an attack inflicts (save). *(inferred: the name; `KIND_TYPE` has the same statuses)* |
| 0x90 | `mSlowSav` | `u16` |  | The torpor an attack inflicts. *(inferred: the name)* |
| 0x92 | `mOilSav` | `u16` |  | The tar an attack inflicts. *(inferred: the name)* |
| 0x94 | `mBlindSav` | `u16` |  | The blindness an attack inflicts. *(inferred: the name)* |
| 0x96 | `mSleepSav` | `u16` |  | The sleep an attack inflicts. *(inferred: the name)* |
| 0x98 | `mWaterSav` | `u16` |  | The drenching an attack inflicts. *(inferred: the name)* |
| 0x9a | `mSealSav` | `u16` |  | The skill stifling an attack inflicts. *(inferred: the name)* |
| 0x9c | `mSoftBodySav` | `u16` |  | The frailty an attack inflicts. *(inferred: the name)* |
| 0x9e | `mStoneSav` | `u16` |  | The petrification an attack inflicts. *(inferred: the name)* |
| 0xa0 | `mGoldSav` | `u16` |  | The gold status an attack inflicts. *(inferred: the name)* |
| 0xa2 | `mSpredSav` | `u16` |  | The fire spread an attack inflicts. *(inferred: the name)* |
| 0xa4 | `mFreezeSav` | `u16` |  | The freezing an attack inflicts. *(inferred: the name)* |
| 0xa6 | `mShockSav` | `u16` |  | The shock an attack inflicts. *(inferred: the name)* |
| 0xa8 | `mCrossSav` | `u16` |  | The holy drain an attack inflicts. *(inferred: the name and ddon-extractor's kind order)* |
| 0xaa | `mStanSav` | `u16` |  | The knock-out an attack inflicts. *(inferred: the name)* |
| 0xac | `mFallFireSav` | `u16` |  | The fire-resistance-down an attack inflicts. *(inferred: the name)* |
| 0xae | `mFallIceSav` | `u16` |  | The ice-resistance-down an attack inflicts. *(inferred: the name)* |
| 0xb0 | `mFallThunderSav` | `u16` |  | The lightning-resistance-down an attack inflicts. *(inferred: the name)* |
| 0xb2 | `mFallSaintSav` | `u16` |  | The holy-resistance-down an attack inflicts. *(inferred: the name)* |
| 0xb4 | `mFallBlindSav` | `u16` |  | The dark-resistance-down an attack inflicts. *(inferred: the name and ddon-extractor's kind order)* |
| 0xb6 | `mFallAttackSav` | `u16` |  | The attack-down an attack inflicts. *(inferred: the name)* |
| 0xb8 | `mFallDefSav` | `u16` |  | The defence-down an attack inflicts. *(inferred: the name)* |
| 0xba | `mFallMagicSav` | `u16` |  | The magic-attack-down an attack inflicts. *(inferred: the name)* |
| 0xbc | `mFallMagicDefSav` | `u16` |  | The magic-defence-down an attack inflicts. *(inferred: the name)* |
| 0xc0 | `mChance` | `u32` |  | As the equipment's `mChance`. |
| 0xc4 | `mDefense` | `u32` |  | As the equipment's `mDefense`. |
| 0xc8 | `mMagicDefense` | `u32` |  | As the equipment's `mMagicDefense`. |
| 0xcc | `mDurability` | `u32` |  | As the equipment's `mDurability`. |
| 0xd0 | `mMaxHpRev` | `u16` |  | As the equipment's `mMaxHpRev`. |
| 0xd2 | `mMaxStRev` | `u16` |  | As the equipment's `mMaxStRev`. |
| 0xd4 | `mFireEleDef` | `s16` |  | Fire resistance. *(inferred: the name)* |
| 0xd6 | `mIceEleDef` | `s16` |  | Ice resistance. *(inferred: the name)* |
| 0xd8 | `mThunderEleDef` | `s16` |  | Lightning resistance. *(inferred: the name)* |
| 0xda | `mSaintEleDef` | `s16` |  | Holy resistance. *(inferred: the name)* |
| 0xdc | `mDarkEleDef` | `s16` |  | Dark resistance. *(inferred: the name)* |
| 0xde | `mPoisonDef` | `s8` |  | Poison resistance (`KIND_TYPE_POISON_DEF`). *(inferred: the name)* |
| 0xdf | `mSlowDef` | `s8` |  | Torpor resistance (`KIND_TYPE_SLOW_DEF`). *(inferred: the name)* |
| 0xe0 | `mOilDef` | `s8` |  | Tar resistance (`KIND_TYPE_OIL_DEF`). *(inferred: the name)* |
| 0xe1 | `mBlindDef` | `s8` |  | Blindness resistance (`KIND_TYPE_BLIND_DEF`). *(inferred: the name)* |
| 0xe2 | `mSleepDef` | `s8` |  | Sleep resistance (`KIND_TYPE_SLEEP_DEF`). *(inferred: the name)* |
| 0xe3 | `mWaterDef` | `s8` |  | Drenching resistance (`KIND_TYPE_WATER_DEF`). *(inferred: the name)* |
| 0xe4 | `mSealDef` | `s8` |  | Skill-stifling resistance (`KIND_TYPE_SEAL_DEF`). *(inferred: the name)* |
| 0xe5 | `mSoftBodyDef` | `s8` |  | Frailty resistance. *(inferred: the name)* |
| 0xe6 | `mStoneDef` | `s8` |  | Petrification resistance. *(inferred: the name)* |
| 0xe7 | `mGoldDef` | `s8` |  | Gold-status resistance. *(inferred: the name)* |
| 0xe8 | `mSpredDef` | `s8` |  | Fire-spread resistance. *(inferred: the name)* |
| 0xe9 | `mFreezeDef` | `s8` |  | Freezing resistance. *(inferred: the name)* |
| 0xea | `mShockDef` | `s8` |  | Shock resistance. *(inferred: the name)* |
| 0xeb | `mCrossDef` | `s8` |  | Holy-drain resistance. *(inferred: the name)* |
| 0xec | `mStanDef` | `s8` |  | Knock-out resistance. *(inferred: the name)* |
| 0xed | `mCurseDef` | `s8` |  | Curse resistance. *(inferred: the name)* |
| 0xee | `mFallFireDef` | `s8` |  | Resistance to fire-resistance-down. *(inferred: the name)* |
| 0xef | `mFallIceDef` | `s8` |  | Resistance to ice-resistance-down. *(inferred: the name)* |
| 0xf0 | `mFallThunderDef` | `s8` |  | Resistance to lightning-resistance-down. *(inferred: the name)* |
| 0xf1 | `mFallSaintDef` | `s8` |  | Resistance to holy-resistance-down. *(inferred: the name)* |
| 0xf2 | `mFallBlindDef` | `s8` |  | Resistance to dark-resistance-down. *(inferred: the name)* |
| 0xf3 | `mFallAttackDef` | `s8` |  | Resistance to attack-down. *(inferred: the name)* |
| 0xf4 | `mFallDefenceDef` | `s8` |  | Resistance to defence-down. *(inferred: the name)* |
| 0xf5 | `mFallMagicAttackDef` | `s8` |  | Resistance to magic-attack-down. *(inferred: the name)* |
| 0xf6 | `mFallMagicDefenceDef` | `s8` |  | Resistance to magic-defence-down. *(inferred: the name)* |
| 0xf7 | `mErosionDef` | `s8` |  | Corruption (erosion) resistance. *(inferred: the name)* |
| 0xf8 | `mItemSealDef` | `s8` |  | Item-seal resistance. *(inferred: the name)* |
| 0xf9 | `mEquipSubCategory` | `u8` |  | As `SUB_CATEGORY::mEquipSubCategory`. |
| 0x100 | `mpItemParamList` | `rItemList::rParam*` |  | As `rItemParam::mpItemParamList`. |
| 0x108 | `mParamNum` | `u32` |  | As `rItemParam::mParamNum`. |
| 0x110 | `mItemParamList` | `MtTypedArray<rItemList::rParam>` | 32 | The effects held in an array. *(inferred: the type)* |
| 0x130 | `mpVsEmList` | `rItemList::rVsEnemyParam*` |  | As `rItemParam::mpVsEmList`. |
| 0x138 | `mVsEmNum` | `u32` |  | As `rItemParam::mVsEmNum`. |
| 0x140 | `mVsEmList` | `MtTypedArray<rItemList::rVsEnemyParam>` | 32 | The enemy-family bonuses held in an array. *(inferred: the type)* |

#### `rItemList::rItemParamXml::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rParam`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKindType` | `s16` |  | The effect kind, `PARAM_KIND` (1 `HP_RECOVER`, 2 `ST_RECOVER`, the clears, …); 87 and 131 are the most common. *(read: `rParam::load`)* |
| 0xa | `mParam` | `rItemList::rParam::PARAM` | 6 | The effect's three values, read through the union member the kind picks. *(read: `rParam::load`)* |

#### `rItemList::rParam::ABILITY_ASSIGNMENT`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mAbilityNo` | `u16` |  | The augment (ability) number. *(inferred: the name)* |
| 0x2 | `mLv` | `u16` |  | The ability's level. *(inferred: the name)* |
| 0x4 | `padding` | `u16` |  | Unused. |

#### `rItemList::rParam::ABILITY_LEARNING`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mAbilityNo` | `u16` |  | The ability the item teaches. *(inferred: the name)* |
| 0x2 | `padding1` | `u16` |  | Unused. |
| 0x4 | `padding2` | `u16` |  | Unused. |

#### `rItemList::rParam::AP_GET`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mAreaId` | `u16` |  | The area whose area points the item gives. *(inferred: the name)* |
| 0x2 | `mPoint` | `u16` |  | The area points given. *(inferred: the name)* |
| 0x4 | `padding` | `u16` |  | Unused. |

#### `rItemList::rParam::JP_GET`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mJobId` | `u16` |  | The job whose job points the item gives. *(inferred: the name)* |
| 0x2 | `mPoint` | `u16` |  | The job points given. *(inferred: the name)* |
| 0x4 | `padding` | `u16` |  | Unused. |

#### `rItemList::rParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rParam::PARAM`

A union of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `anonymous_type` |  | The unnamed struct of the three plain values `mParam1` to `mParam3`. |
| 0x0 | `mParam1` | `u16` |  | The first value, as read; for `HP_RECOVER` the HP restored (200 for a Healing Potion, 350 for a Superior one). *(values: ddon-extractor's export)* |
| 0x2 | `mParam2` | `u16` |  | The second value, as read. |
| 0x4 | `mParam3` | `u16` |  | The third value, as read. |
| 0x0 | `mAp` | `rItemList::rParam::AP_GET` | 6 | The values seen as area points gained. |
| 0x0 | `mJp` | `rItemList::rParam::JP_GET` | 6 | The values seen as job points gained. |
| 0x0 | `mAbilityAssignment` | `rItemList::rParam::ABILITY_ASSIGNMENT` | 6 | The values seen as an ability assignment. |
| 0x0 | `mSkillLearning` | `rItemList::rParam::SKILL_LEARNING` | 6 | The values seen as a skill learned. |
| 0x0 | `mAbilityLearning` | `rItemList::rParam::ABILITY_LEARNING` | 6 | The values seen as an ability learned. |

#### `rItemList::rParam::SKILL_LEARNING`

A struct of 6 bytes (0x6); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mJobId` | `u16` |  | The job whose skill the item teaches. *(inferred: the name)* |
| 0x2 | `mSkillNo` | `u16` |  | The skill number. *(inferred: the name)* |
| 0x4 | `padding` | `u16` |  | Unused. |

#### `rItemList::rProtectorParam`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModelTagId` | `u32` |  | The armour's model tag: the archive of its model; `getItemListByArcTagNo` finds the item by it. |
| 0xc | `mPowerRev` | `u32` |  | A strength bonus. *(inferred: the name)* |
| 0x10 | `mChance` | `u32` |  | A critical-chance bonus. *(inferred: the name)* |
| 0x14 | `mDefense` | `u32` |  | Physical defence. *(inferred: the name)* |
| 0x18 | `mMagicDefense` | `u32` |  | Magic defence. *(inferred: the name)* |
| 0x1c | `mDurability` | `u32` |  | Durability. *(inferred: the name)* |
| 0x20 | `mAttack` | `u32` |  | Physical attack. *(inferred: the name)* |
| 0x24 | `mMagicAttack` | `u32` |  | Magic attack. *(inferred: the name)* |
| 0x28 | `mpEquipParamS8List` | `rItemList::rEquipParamS8*` |  | The armour's bonuses, a run of `mEquipParamS8Num` in the bonus pool, null when none. *(read: `rItemParam::load`)* |
| 0x30 | `mWeight` | `u16` |  | The equipment weight. *(read: `getWight`)* |
| 0x32 | `mMaxHpRev` | `u16` |  | A maximum-HP bonus. *(inferred: the name)* |
| 0x34 | `mMaxStRev` | `u16` |  | A maximum-stamina bonus. *(inferred: the name)* |
| 0x36 | `mColorNo` | `u8` |  | The colour variant of the model. *(read: `getMaterialColNo`)* |
| 0x37 | `mSex` | `u8` |  | `SEX_TYPE`: who may wear it, both, men or women. *(read: `getSex`)* |
| 0x38 | `mModelParts` | `u8` |  | The model part number within the tag. *(read: `getModelParts`)* |
| 0x39 | `mEleSlot` | `u8` |  | The number of crest (element) slots. *(read: `getEleSlot`)* |
| 0x3a | `mEquipParamS8Num` | `u8` |  | The number of bonuses. *(read: `rProtectorParam::load`)* |

#### `rItemList::rProtectorParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rVsEnemyParam`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKindType` | `u8` |  | The enemy family, `EM_PHYLOGENY_KIND` (the 16 families' names: ddon-extractor's demi-human, beast, ogre, undead, skeleton, winged, giant, …). *(read: `rVsEnemyParam::load`)* |
| 0xa | `mParam` | `u16` |  | The bonus against that family. *(inferred: the name)* |

#### `rItemList::rVsEnemyParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rItemList::rWeaponParam`

A class of 72 bytes (0x48); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModelTagId` | `u32` |  | The weapon's model tag: the archive of its model; `getItemListByArcTagNo` finds the item by it. |
| 0xc | `mPowerRev` | `u32` |  | A strength bonus. *(inferred: the name)* |
| 0x10 | `mChance` | `u32` |  | A critical-chance bonus. *(inferred: the name)* |
| 0x14 | `mDefense` | `u32` |  | Physical defence. *(inferred: the name)* |
| 0x18 | `mMagicDefense` | `u32` |  | Magic defence. *(inferred: the name)* |
| 0x1c | `mDurability` | `u32` |  | Durability. *(inferred: the name)* |
| 0x20 | `mAttack` | `u32` |  | Physical attack (121 for the first Bronze Sword). *(inferred: the name)* |
| 0x24 | `mMagicAttack` | `u32` |  | Magic attack. *(inferred: the name)* |
| 0x28 | `mShieldStagger` | `u32` |  | The stagger a shield causes. *(inferred: the name)* |
| 0x30 | `mpEquipParamS8List` | `rItemList::rEquipParamS8*` |  | The weapon's bonuses, a run of `mEquipParamS8Num` in the bonus pool, null when none. *(read: `rItemParam::load`)* |
| 0x38 | `mWeight` | `u16` |  | The equipment weight. *(read: `getWight`)* |
| 0x3a | `mMaxHpRev` | `u16` |  | A maximum-HP bonus. *(inferred: the name)* |
| 0x3c | `mMaxStRev` | `u16` |  | A maximum-stamina bonus. *(inferred: the name)* |
| 0x3e | `mWepCategory` | `u8` |  | The weapon kind, `nWeapon::WEAPON_CATEGORY` (1 sword to 13 lance; no quiver or wire in the file). *(read: `getWepCategory`)* |
| 0x3f | `mColorNo` | `u8` |  | The colour variant of the model. *(read: `getMaterialColNo`)* |
| 0x40 | `mSex` | `u8` |  | `SEX_TYPE`: who may hold it. *(read: `getSex`)* |
| 0x41 | `mModelParts` | `u8` |  | The model part number within the tag. *(read: `getModelParts`)* |
| 0x42 | `mEleSlot` | `u8` |  | The number of crest (element) slots. *(read: `getEleSlot`)* |
| 0x43 | `mPhysicalType` | `u8` |  | The physical damage type; `getPhysicalType` maps 0 to 3 through a table (to `PHYSICAL_TYPE`). |
| 0x44 | `mElementType` | `u8` |  | The element the weapon deals, `ELEMENT_TYPE`. *(read: `getElementType`)* |
| 0x45 | `mEquipParamS8Num` | `u8` |  | The number of bonuses. *(read: `rWeaponParam::load`)* |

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
| `CATEGORY_NONE` | 0 | No category. |
| `CATEGORY_USE_ITEM` | 1 | A consumable: 330 items. |
| `CATEGORY_MATERIAL_ITEM` | 2 | A crafting material: 1,224 items. |
| `CATEGORY_ARMS` | 3 | Equipment: 11,683 items, each with a weapon or an armour record. |
| `CATEGORY_KEY_ITEM` | 4 | A key item: 21. |
| `CATEGORY_JOB_ITEM` | 5 | A job item: 19. |
| `CATEGORY_FURNITURE` | 6 | Furniture: 90. |
| `CATEGORY_CRAFT_RECIPE` | 7 | A crafting recipe: 58. |
| `CATEGORY_NUM` | 8 | The count of the enumerators; the file still holds 8 (20 items), 9 (4), 10 (5) and 12 (5). |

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
| `FLAG_TYPE_SELL` | 0 | Bit 0 of `mFlag`: the item sells; 12,939 items. |
| `FLAG_TYPE_BAZAAR` | 1 | Bit 1: tradable on the bazaar; 615. |
| `FLAG_TYPE_UNUSE_LOBBY` | 2 | Bit 2: not usable in the lobby; 12. |
| `FLAG_TYPE_USE_NPC` | 3 | Bit 3: usable by NPCs; 584. |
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
| `EM_PHYLOGENY_KIND_01` | 1 | Demi-human *(ddon-extractor's name)* |
| `EM_PHYLOGENY_KIND_02` | 2 | Beast *(ddon-extractor)*; 50 records |
| `EM_PHYLOGENY_KIND_03` | 3 | Ogre (kizin) *(ddon-extractor)* |
| `EM_PHYLOGENY_KIND_04` | 4 | Undead (zombie) *(ddon-extractor)*; 20 records |
| `EM_PHYLOGENY_KIND_05` | 5 | Skeleton *(ddon-extractor)*; 20 records |
| `EM_PHYLOGENY_KIND_06` | 6 | Winged *(ddon-extractor)*; 45 records |
| `EM_PHYLOGENY_KIND_07` | 7 | Giant *(ddon-extractor)* |
| `EM_PHYLOGENY_KIND_08` | 8 | Soft body *(ddon-extractor)* |
| `EM_PHYLOGENY_KIND_09` | 9 | Ghost *(ddon-extractor)*; 45 records |
| `EM_PHYLOGENY_KIND_0A` | 10 | Curse *(ddon-extractor)* |
| `EM_PHYLOGENY_KIND_0B` | 11 | Art evil *(ddon-extractor)*; 100 records |
| `EM_PHYLOGENY_KIND_0C` | 12 | Human *(ddon-extractor)* |
| `EM_PHYLOGENY_KIND_0D` | 13 | Alchemy *(ddon-extractor)*; 55 records |
| `EM_PHYLOGENY_KIND_0E` | 14 | Dragon *(ddon-extractor)*; 195 records |
| `EM_PHYLOGENY_KIND_0F` | 15 | Evil *(ddon-extractor)*; 148 records |
| `EM_PHYLOGENY_KIND_10` | 16 | Erosion (corrupted) *(ddon-extractor)*; 295 records |
| `EM_PHYLOGENY_KIND_NUM` | 17 |  |

### Readers

- `cCraftParam::copyParam` (`recompilation/src/DD_ONLINE/prog/cItemParam.cpp`)
- `cCraftParam::getElementParam` (`recompilation/src/DD_ONLINE/prog/cItemParam.cpp`)
- `cCraftParam::setPlusParam` (`recompilation/src/DD_ONLINE/prog/cItemParam.cpp`)
- `cEquipData::calcAbilityElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcAttackUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcAwakeningWeightLightryElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcBlindDefUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcBlindSavUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcClimeSpdUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcColorElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcCrossDefUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcCrossSavUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcCurseDefUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcDarkEleDefUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcDashStUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcDefenceUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcDurabilityUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcFallAttackDefUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcFallAttackSavUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcFallBlindDefUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcFallBlindSavUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcFallDefSavUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcFallDefenceDefUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcFallFireDefUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `cEquipData::calcFallFireSavUpElement` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- and 119 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 13,459 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 13,459 | 13,459 | 13,459 | 13,459 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/etc/*.ipa` | 1 | 13,459 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AttackStatus` |  | 13,459 | 9 | `0` | `10` | `0` (13,451), `10` (1), `2` (1) |
| `Category` |  | 13,459 | 28 | `0` | `30` | `1` (4,493), `4` (1,599), `3` (1,310) |
| `CategoryName` |  | 13,459 | 45 |  |  | `"EQUIP_CATEGORY_WEP_MAIN"` (4,171), `"EQUIP_CATEGORY_ARMOR_BODY"` (1,576), `"EQUIP_CATEGORY_ARMOR_HELM"` (1,295) |
| `Flag` |  | 13,459 | 7 | `0` | `11` | `1` (11,837), `3` (614), `9` (475) |
| `FlagTypes` |  | 13,459 | 7 |  |  | `["FLAG_TYPE_SELL"]` (11,837), `["FLAG_TYPE_SELL", "FLAG_TYPE_BAZAAR"]` (614), `["FLAG_TYPE_SELL", "FLAG_TYPE_USE_NPC"]` (475) |
| `Grade` |  | 13,459 | 7 | `0` | `9` | `0` (4,790), `4` (2,270), `3` (2,133) |
| `IconColNo` |  | 13,459 | 35 | `0` | `127` | `10` (2,818), `8` (1,109), `9` (1,103) |
| `IconNo` |  | 13,459 | 1,599 | `0` | `1836` | `0` (716), `1048` (448), `1047` (182) |
| `IsUseJob` |  | 13,459 | 19 | `0` | `2046` | `2046` (2,579), `0` (2,050), `1036` (884) |
| `IsUseJobType` |  | 13,459 | 18 |  |  | `["FIGHTER", "SEEKER", "HUNTER", "PRIEST", "SHIELD_SAGE", "SORCERER", …]` (2,640), `["ANY"]` (2,050), `["FIGHTER", "WARRIOR"]` (884) |
| `IsUseLv` |  | 13,459 | 67 | `0` | `80` | `1` (2,715), `0` (1,757), `60` (567) |
| `ItemCategory` |  | 13,459 | 11 | `1` | `12` | `3` (11,683), `2` (1,224), `1` (330) |
| `ItemCategoryName` |  | 13,459 | 11 |  |  | `"ITEM_CATEGORY_EQUIP"` (11,683), `"ITEM_CATEGORY_MATERIAL"` (1,224), `"ITEM_CATEGORY_USE"` (330) |
| `ItemId` |  | 13,459 | over 10,000 | `34` (Healing Potion) | `17154` (老甲晶のリング *(JP)*) | `100` (Brise-épéé) (1), `10000` (Strike Rod) (1), `10001` (Strike Rod) (1) |
| `ItemIndex` |  | 13,459 | over 10,000 | `0` | `13458` | `0` (1), `1` (1), `10` (1) |
| `ItemInfo.En` |  | 13,459 | 804 |  |  | `""` (11,887), `"対象のアビリティと同等の効果を得る  効果は重複しない"` (305), `"A crest that grants a slayer effect  whe…"` (60) |
| `ItemInfo.Jp` |  | 13,459 | 804 |  |  | `""` (11,887), `"対象のアビリティと同等の効果を得る  効果は重複しない"` (305), `"A crest that grants a slayer effect  whe…"` (60) |
| `ItemName.En` |  | 13,459 | 4,968 |  |  | `"Chilly Cane"` (15), `"Conspicuous Rusted Archistaff"` (15), `"Conspicuous Rusted Bow"` (15) |
| `ItemName.Jp` |  | 13,459 | 4,968 |  |  | `"Chilly Cane"` (15), `"Conspicuous Rusted Archistaff"` (15), `"Conspicuous Rusted Bow"` (15) |
| `ItemParamList[].KindType` |  | 1,120 | 105 | `1` | `132` | `87` (305), `131` (138), `1` (41) |
| `ItemParamList[].KindTypeName` |  | 1,120 | 136 |  |  | `"ABILITY"` (305), `"ABILITY_LEARN"` (138), `"HP_RECOVER"` (31) |
| `ItemParamList[].Parameters` |  | 1,120 | 544 |  |  | `[0, 0, 0]` (105), `[15, 0, 0]` (53), `[5, 0, 0]` (48) |
| `NameId` |  | 13,459 | over 10,000 | `0` | `13458` | `0` (1), `1` (1), `10` (1) |
| `NameSortNo` |  | 13,459 | over 10,000 | `0` | `15996` | `0` (93), `1000` (1), `10000` (1) |
| `ParamNum` |  | 13,459 | 11 | `0` | `18` | `0` (12,522), `1` (837), `2` (71) |
| `Price` |  | 13,459 | 362 | `0` | `1000000` | `0` (1,419), `5000` (639), `100` (543) |
| `Rank` |  | 13,459 | 30 | `0` | `75` | `12` (1,276), `0` (922), `1` (856) |
| `SortNo` |  | 13,459 | over 10,000 | `0` | `15983` | `1` (1), `100` (1), `10000` (1) |
| `StackMax` |  | 13,459 | 5 | `1` | `255` | `1` (11,880), `99` (1,427), `10` (97) |
| `SubCategory` |  | 13,459 | 5 | `0` | `4` | `0` (13,243), `1` (135), `4` (35) |
| `SubCategoryName` |  | 13,459 | 5 |  |  | `"EQUIP_SUB_CATEGORY_NONE"` (13,243), `"EQUIP_SUB_CATEGORY_JEWELRY_COMMON"` (135), `"EQUIP_SUB_CATEGORY_JEWELRY_EARRING"` (35) |
| `VsEmList` |  | 12,701 | 1 |  |  | `[]` (12,701) |
| `VsEmNum` |  | 13,459 | 3 | `0` | `2` | `0` (12,701), `1` (543), `2` (215) |
| `ItemParamList` |  | 12,522 | 1 |  |  | `[]` (12,522) |
| `WeaponParam.Attack` |  | 4,843 | 1,354 | `0` | `2432` | `0` (791), `187` (19), `148` (17) |
| `WeaponParam.Chance` |  | 4,843 | 5 | `0` | `10` | `0` (3,903), `10` (800), `5` (138) |
| `WeaponParam.ColorNo` |  | 4,843 | 12 | `0` | `29` | `23` (1,103), `3` (844), `4` (746) |
| `WeaponParam.Defense` |  | 4,843 | 1 | `0` | `0` | `0` (4,843) |
| `WeaponParam.Durability` |  | 4,843 | 1 | `0` | `0` | `0` (4,843) |
| `WeaponParam.EleSlot` |  | 4,843 | 5 | `0` | `4` | `1` (3,160), `0` (802), `4` (626) |
| `WeaponParam.ElementType` |  | 4,843 | 6 | `0` | `5` | `0` (4,400), `4` (185), `2` (108) |
| `WeaponParam.ElementTypeName` |  | 4,843 | 6 |  |  | `"ELEMENT_TYPE_NONE"` (4,400), `"ELEMENT_TYPE_HOLY"` (185), `"ELEMENT_TYPE_ICE"` (108) |
| `WeaponParam.EquipParamS8List[].Form` |  | 4,596 | 2 | `1` | `3` | `3` (3,413), `1` (1,183) |
| `WeaponParam.EquipParamS8List[].FormType` |  | 4,596 | 2 |  |  | `"FORM_TYPE_U16"` (3,413), `"FORM_TYPE_U8"` (1,183) |
| `WeaponParam.EquipParamS8List[].KindType` |  | 4,596 | 22 | `29` | `60` | `60` (2,750), `30` (471), `31` (458) |
| `WeaponParam.EquipParamS8List[].KindTypeName` |  | 4,596 | 22 |  |  | `"INFLICT_THUNDER_RES_DOWN"` (2,750), `"BLOCKING_STAMINA_REDUCTION"` (471), `"MAX_FORCE_STOCK"` (458) |
| `WeaponParam.EquipParamS8List[].Parameter` |  | 4,596 | 27 | `1` | `100` | `15` (2,687), `20` (232), `25` (231) |
| `WeaponParam.EquipParamS8Num` |  | 4,843 | 6 | `0` | `5` | `1` (1,807), `0` (1,792), `2` (979) |
| `WeaponParam.MagicAttack` |  | 4,843 | 1,336 | `0` | `2432` | `0` (993), `235` (20), `230` (17) |
| `WeaponParam.MagicDefense` |  | 4,843 | 1 | `0` | `0` | `0` (4,843) |
| `WeaponParam.MaxHpRev` |  | 4,843 | 1 | `0` | `0` | `0` (4,843) |
| `WeaponParam.MaxStRev` |  | 4,843 | 1 | `0` | `0` | `0` (4,843) |
| `WeaponParam.ModelParts` |  | 4,843 | 1 | `0` | `0` | `0` (4,843) |
| `WeaponParam.ModelTagId` |  | 4,843 | 449 | `0` | `1122` | `644` (55), `647` (55), `670` (50) |
| `WeaponParam.PhysicalType` |  | 4,843 | 4 | `0` | `3` | `2` (2,552), `1` (1,365), `3` (892) |
| `WeaponParam.PhysicalTypeName` |  | 4,843 | 4 |  |  | `"SHOT"` (2,552), `"BLUNT"` (1,365), `"BLUNT_SHOT"` (892) |
| `WeaponParam.PowerRev` |  | 4,843 | 508 | `0` | `887` | `0` (787), `301` (46), `286` (43) |
| `WeaponParam.Sex` |  | 4,843 | 1 | `1` | `1` | `1` (4,843) |
| `WeaponParam.SexName` |  | 4,843 | 1 |  |  | `"SEX_TYPE_BOTH"` (4,843) |
| `WeaponParam.ShieldStagger` |  | 4,843 | 249 | `0` | `500` | `0` (4,053), `156` (19), `272` (16) |

And 30 fields more.

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `ItemListEquipParam` | 6,386 |
| `ItemListItemParam` | 13,459 |
| `ItemListParam` | 1,120 |
| `ItemListProtectorParam` | 6,840 |
| `ItemListVsEnemyParam` | 973 |
| `ItemListWeaponParam` | 4,843 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/etc/itemlist.ipa`.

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

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md) and [Shops, the bazaar, the gacha and GP](../../../explanation/features/shops.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/etc/itemlist.ipa.json`](/client/02030004-v2/base/etc/itemlist.ipa.json).
