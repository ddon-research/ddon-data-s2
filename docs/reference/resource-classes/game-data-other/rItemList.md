---
status: reconstructed
---

# rItemList

The item catalogue: every item with its kind and parameters, and the weapon, armour, enemy-specific and per-kind parameter lists the items point into, with an index from item id to record; one file of 1.2 MB *(inferred from the members and the file name `itemlist`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ipa` |
| Version | 58 (`DATA_VERSION`): `u32` at 0x4 after the magic `ipa\0` (0x617069); 58 in the one file |
| DTI id | `0x157388d3` |
| Base chain | `rItemList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rItemList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rItemList::load` (0x68ca10, a recorded body) reads the magic and the version (either wrong returns false), then six counts: items (`rItemParam`), item parameters (`rParam`), versus-enemy parameters (`rVsEnemyParam`), weapon parameters (`rWeaponParam`), armour parameters (`rProtectorParam`) and per-kind equipment parameters (`rEquipParamS8`). It allocates each array (16-byte aligned), then reads the records; a weapon's per-kind parameters come from the `rEquipParamS8` pool, which `rWeaponParam::load` takes with a use count *(how the item records point into the other pools is not examined here)*. The lists end in `mpParamList`, `mpVsParamList`, `mpWeaponParamList`, `mpProtectParamList` and `mpEquipParamS8List` (0x80 to 0xc0, each with its count), and `mpIndexTbl` (0xd0) with `mMaxId` maps an item id to its record *(inferred from the names)*.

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

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/etc/itemlist.ipa` | 1,257,310 | `base/etc` |
| `base.arc:etc\itemlist` | 269,072 packed, 1,257,310 unpacked | `.` |
