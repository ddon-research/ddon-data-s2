---
status: reconstructed
---

# rEmBaseInfoSv

The enemy catalogue's category column: for each enemy id, its enemy category (388 enemies in the one file) *([inferred](../../glossary.md#inferred) from the member names; the `Sv` suffix suggests data shared with the server, which [DWARF](../../glossary.md#dwarf) does not state)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ebi_sv` |
| Version | `u32` at 0x0 = 8 (`getDataVersion()`, `cEmBaseInfoSv::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x48c6b0f2` |
| [Base chain](../../glossary.md#base-chain) | `rEmBaseInfoSv : rTbl2<cEmBaseInfoSv> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmBaseInfoSv.h`](/recompilation/src/DD_ONLINE/prog/rEmBaseInfoSv.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmBaseInfoSv>::load` (0x1a835a0), the default `loadCore` (0x1a836b0), then `rEmBaseInfoSv::loadData` (0x65c8e0) per record, 8 bytes on disk (the sample: 388 records, 3,112 bytes):

| Field | Type | Offset in `cEmBaseInfoSv` |
| --- | --- | --- |
| `mEnemyID` | `u32` | 0x8 |
| `mEmCategory` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/emBaseInfo.ebi_sv` (3,112 bytes): 388 records of `cEmBaseInfoSv` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mEnemyID` | `mEmCategory` |
| --- | --- |
| 65792 | 2 |
| 65793 | 2 |
| 65794 | 2 |
| 65795 | 2 |
| 65796 | 2 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 776 values compared. `mEnemyID` 65792 is 0x010100, the id the `EM/EM010100` folder is named for *(inferred from the folder names)*.

## Data model

An `rEmBaseInfoSv` (`em_common/obj/em/emParams/emBaseInfo.ebi_sv`) lists the 388 enemy ids with their category bits (`1 << nEnemy::EM_CATEGORY`): 65792 "Goblin" is demi-human, beasts, dragons, the undead kinds, the [erosion](../../glossary.md#erosion) and so on. The names resolve through `enemy_group.emg` ([rEnemyGroup](rEnemyGroup.md)).

<!-- data-model:generated begin -->
The classes `rEmBaseInfoSv` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmBaseInfoSv.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmBaseInfoSv`](../../data-classes/game-data-tables/cEmBaseInfoSv.md) | One enemy id and its categories. | `MtObject` | 2 |
| `rEmBaseInfoSv::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmBaseInfoSv`

No data members.

### Nested types

#### `rEmBaseInfoSv::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmBaseInfoSv` | 2 | 16 | [`cEmBaseInfoSv`](../../data-classes/game-data-tables/cEmBaseInfoSv.md) |

### Readers

- `sEnemyManager::createResource` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::isCategoryActive` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmBaseInfoSv`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 388 records of `cEmBaseInfoSv` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 776 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 388 | 388 | 388 | 388 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.ebi_sv` | 1 | 388 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEnemyID` | 0x8 | 388 | 388 | `65792` (Goblin) | `1048837` (Spirit Dragon Willmia) | `100096` (1), `100352` (Spider) (1), `102400` (Chicken) (1) |
| `mEmCategory` | 0xc | 388 | 17 | `2` | `131070` | `2` (50), `4096` (44), `4` (36) |

The names come from the game's message files (`enemy_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/emBaseInfo.ebi_sv`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/emBaseInfo.ebi_sv` | 3,112 | `em_common/obj/em/emParams` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/emBaseInfo.ebi_sv.json`](/client/02030004-v2/em_common/obj/em/emParams/emBaseInfo.ebi_sv.json).
