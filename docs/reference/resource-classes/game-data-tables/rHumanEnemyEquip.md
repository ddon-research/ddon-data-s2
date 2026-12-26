---
status: reconstructed
---

# rHumanEnemyEquip

The equipment lists of human enemies: each list has an id and the item ids of the main and sub weapon, the top and bottom wear, head, armour, hands, legs, an accessory and jewellery *([inferred](../../glossary.md#inferred) from the member and file names)*. A [rHumanEnemyPreset](rHumanEnemyPreset.md) names a list by `mEquipListId`. One file, `game_common/param/hmem/equiplist.hmeq`.

## At a glance

| | |
| --- | --- |
| Extension | `.hmeq` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cHumanEnemyEquip::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x1f533df3` |
| [Base chain](../../glossary.md#base-chain) | `rHumanEnemyEquip : rTbl2<cHumanEnemyEquip> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rHumanEnemyEquip.h`](/recompilation/src/DD_ONLINE/prog/rHumanEnemyEquip.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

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

`nativePC/rom/game_common/param/hmem/equiplist.hmeq` (2,516 bytes): 57 records of `cHumanEnemyEquip` (56 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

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

The first 8 of 11 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 627 values compared.

## Data model

What human enemies wear and wield: 57 [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md) lists of ten item ids, one per equipment slot; the items are human-enemy entries of the item list (`人敵用`, "for human enemies", with the model's name, as 9910 `ab210060`). A [preset](rHumanEnemyPreset.md) names a list. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rHumanEnemyEquip` holds its data in: 2 types with 11 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rHumanEnemyEquip.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md) | 57 equipment lists that presets name. | `MtObject` | 11 |
| `rHumanEnemyEquip::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rHumanEnemyEquip`

No data members.

### Nested types

#### `rHumanEnemyEquip::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cHumanEnemyEquip` | 11 | 56 | [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md) |

### Readers

- `cEquipData::setHumanEnemyEquip` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `sEnemyManager::createResource` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getHumanEnemyEquipData` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHumanEnemyEquip`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 57 records of `cHumanEnemyEquip` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 627 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 57 | 57 | 57 | 57 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/hmem/*.hmeq` | 1 | 57 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 57 | 57 | `2` | `68` | `13` (1), `14` (1), `15` (1) |
| `mMainWeaponId` | 0xc | 57 | 34 | `0` | `11392` (人敵用_wp311024_28 *(JP)*) | `0` (15), `10012` (人敵用_wp300000_1 *(JP)*) (2), `10017` (人敵用_wp303000_2 *(JP)*) (2) |
| `mSubWeaponId` | 0x10 | 57 | 10 | `0` | `11387` (人敵用_wp304021_28 *(JP)*) | `0` (46), `10014` (人敵用_wp301000_4 *(JP)*) (2), `10019` (人敵用_wp304000_1 *(JP)*) (2) |
| `mWearTopId` | 0x14 | 57 | 14 | `0` | `11203` (人敵用wb240020_1_1 *(JP)*) | `0` (25), `9929` (人敵用wb240024_0_0 *(JP)*) (9), `10041` (人敵用wb240003_0_0 *(JP)*) (6) |
| `mWearBottomId` | 0x18 | 57 | 11 | `0` | `11207` (人敵用wl250020_1_1 *(JP)*) | `0` (28), `9932` (人敵用wl250000_0_0 *(JP)*) (9), `9930` (人敵用wl250004_0_0 *(JP)*) (8) |
| `mHeadId` | 0x1c | 57 | 12 | `0` | `11184` (人敵用ah220030_1_1 *(JP)*) | `0` (39), `11184` (人敵用ah220030_1_1 *(JP)*) (4), `10003` (人敵用ah220030_0_0 *(JP)*) (2) |
| `mArmorId` | 0x20 | 57 | 28 | `0` | `11406` (人敵用np400015_7 *(JP)*) | `0` (21), `9910` (人敵用ab210060_0_0 *(JP)*) (5), `9909` (人敵用ab210061_0_0 *(JP)*) (4) |
| `mHandId` | 0x24 | 57 | 15 | `0` | `11193` (人敵用aa200027_1_1 *(JP)*) | `0` (31), `9872` (人敵用aa200024_0_0 *(JP)*) (9), `9865` (人敵用aa200009_0_0 *(JP)*) (2) |
| `mLegId` | 0x28 | 57 | 15 | `0` | `11198` (人敵用al230027_1_1 *(JP)*) | `0` (28), `10067` (人敵用al230002_0_1 *(JP)*) (9), `9923` (人敵用al230005_0_1 *(JP)*) (4) |
| `mAccessoryId` | 0x2c | 57 | 12 | `0` | `11209` (人敵用ac260010_1_1 *(JP)*) | `0` (38), `9916` (人敵用ac260062_0_0 *(JP)*) (5), `9911` (人敵用ac260010_0_0 *(JP)*) (2) |
| `mJewelry` | 0x30 | 57 | 1 | `0` | `0` | `0` (57) |

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/hmem/equiplist.hmeq`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/hmem/equiplist.hmeq` | 2,516 | `game_common/param/hmem` |
| `game_common.arc:param\hmem\equiplist` | 608 packed, 2,516 unpacked | `.` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/hmem/equiplist.hmeq.json`](/client/02030004-v2/game_common/param/hmem/equiplist.hmeq.json).
