---
status: reconstructed
---

# rHumanEnemyEquip

The equipment lists of human enemies: each list has an id and the item ids of the main and sub weapon, the top and bottom wear, head, armour, hands, legs, an accessory and jewellery *(inferred from the member and file names)*. A [rHumanEnemyPreset](rHumanEnemyPreset.md) names a list by `mEquipListId`. One file, `game_common/param/hmem/equiplist.hmeq`.

## At a glance

| | |
| --- | --- |
| Extension | `.hmeq` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cHumanEnemyEquip::DATA_VERSION`) |
| DTI id | `0x1f533df3` |
| Base chain | `rHumanEnemyEquip : rTbl2<cHumanEnemyEquip> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyEquip.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cHumanEnemyEquip>::load` (0x1a94300), the default `loadCore` (0x1a94410), then `rHumanEnemyEquip::loadData` (0x67e890) per record, 44 bytes on disk (the one file: 57 records, 2,516 bytes): eleven `u32` through `nDDOIO::readData`, in member order:

| Field | Offset in `cHumanEnemyEquip` |
| --- | --- |
| `mId` | 0x8 |
| `mMainWeaponId`, `mSubWeaponId` | 0xc, 0x10 |
| `mWearTopId`, `mWearBottomId` | 0x14, 0x18 |
| `mHeadId`, `mArmorId`, `mHandId`, `mLegId` | 0x1c to 0x28 |
| `mAccessoryId`, `mJewelry` | 0x2c, 0x30 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/hmem/equiplist.hmeq` (2,516 bytes): 57 records of `cHumanEnemyEquip` (56 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mId` | 2 | 13 | 14 | 15 | 16 |
| `mMainWeaponId` | 10012 | 10021 | 10023 | 10025 | 10017 |
| `mSubWeaponId` | 10014 | 0 | 0 | 0 | 10019 |
| `mWearTopId` | 10041 | 9924 | 9924 | 10041 | 10041 |
| `mWearBottomId` | 9525 | 9930 | 9930 | 0 | 0 |
| `mHeadId` | 0 | 10003 | 10003 | 10005 | 0 |
| `mArmorId` | 9526 | 0 | 9903 | 0 | 0 |
| `mHandId` | 9528 | 0 | 9865 | 9867 | 9868 |

The first 8 of 11 members. ddon-extractor's JSON agrees on all 627 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/hmem/equiplist.hmeq` | 2,516 | `game_common/param/hmem` |
| `game_common.arc:param\hmem\equiplist` | 608 packed, 2,516 unpacked | `.` |
