---
status: reconstructed
---

# rRageTable

When an enemy enrages: each record gives an HP band, as start and end percentages, the mind status the enemy enters and its longest duration in frames. The class lives in the enemy think (AI) code, `cpEnemyThink.h` *(the purpose is [inferred](../../glossary.md#inferred) from the member and class names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rag` |
| Version | `u32` at 0x0 = 257 (`getDataVersion()`; `cRage::DATA_VERSION` is a `u16` 257) |
| [DTI](../../glossary.md#dti) id | `0x49ceb024` |
| [Base chain](../../glossary.md#base-chain) | `rRageTable : rTbl2<cRage> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/cpEnemyThink.h`](/recompilation/src/DD_ONLINE/prog/cpEnemyThink.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 105 loose files; 105 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 105 of 105 files |
| Save | own 0; derived 105 of 105 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cRage>::load` (0x1a593f0), the default `loadCore` (0x1a59500), then `rRageTable::loadData` (0x475b10) per record, which reads four fields with `nDDOIO::readData` at their [DWARF](../../glossary.md#dwarf) width, 16 bytes on disk (`em015000.rag`: 2 records, 40 bytes; an empty table is 8 bytes). Of 64 sampled files, 51 hold two records and 5 none.

| Field | Type | Offset in `cRage` |
| --- | --- | --- |
| `mStatusStartHpPer` | `u32` | 0xc |
| `mStatusEndHpPer` | `u32` | 0x10 |
| `mMindStatus` | `u32` | 0x14 |
| `mMindStatusFrameMax` | `f32` | 0x18 |

The other members are runtime state, not in the file: `mEnable` (`bool`, 0x8), `mMindStatusForced` (`bool`, 0x1c), `mMindStatusFrame` (`f32`, 0x20) and `mNowMindStatus` (`u32`, 0x24).

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015000/obj/em/em015000/params/em015000.rag` (40 bytes): 2 records of `cRage` (40 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mEnable` | `mStatusStartHpPer` | `mStatusEndHpPer` | `mMindStatus` | `mMindStatusFrameMax` | `mMindStatusForced` | `mMindStatusFrame` | `mNowMindStatus` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| true | 85 | 65 | 1 | 0 | false | 0 | 0 |
| true | 30 | 10 | 1 | 0 | false | 0 | 0 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 8 values compared.

## Data model

When an enemy enrages: [`cRage`](../../data-classes/game-data-tables/cRage.md) bands of HP percentage in which the enemy enters `MIND_ANGER`, with the longest it stays so. 105 enemies carry a file. See [Enemy behaviour tables](../../../explanation/resources/enemy-behaviour-tables.md).

<!-- data-model:generated begin -->
The classes `rRageTable` holds its data in: 2 types with 8 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rRageTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cRage`](../../data-classes/game-data-tables/cRage.md) | The rage bands of one enemy, 105 files. | `MtObject` | 8 |
| `rRageTable::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rRageTable`

No data members.

### Nested types

#### `rRageTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cRage` | 8 | 40 | [`cRage`](../../data-classes/game-data-tables/cRage.md) |

### Readers

- `cpEnemyThink::setResourceRage` (`recompilation/src/DD_ONLINE/prog/cpEnemyThink.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rRageTable`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 196 records of `cRage` in 97 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 784 values compared in 97 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 97 | 196 | 1 | 2 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.rag` | 97 | 196 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEnable` | 0x8 | 196 | 1 |  |  | `true` (196) |
| `mStatusStartHpPer` | 0xc | 196 | 16 | `0` | `100` | `85` (64), `25` (38), `30` (24) |
| `mStatusEndHpPer` | 0x10 | 196 | 10 | `0` | `75` | `0` (81), `65` (59), `10` (14) |
| `mMindStatus` | 0x14 | 196 | 2 | `0` | `1` | `1` (190), `0` (6) |
| `mMindStatusFrameMax` | 0x18 | 196 | 4 | `0` | `7200` | `0` (184), `100` (6), `1800` (3) |
| `mMindStatusForced` | 0x1c | 196 | 1 |  |  | `false` (196) |
| `mMindStatusFrame` | 0x20 | 196 | 1 | `0` | `0` | `0` (196) |
| `mNowMindStatus` | 0x24 | 196 | 1 | `0` | `0` | `0` (196) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM015000/obj/em/em015000/params/em015000.rag`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 105 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 13 hits in 7 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 72 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015000/obj/em/em015000/params/em015000.rag` | 40 | `EM/EM015000/obj/em/em015000/params` |
| `nativePC/rom/EM/EM015706/obj/em/em015706/params/em015706.rag` | 8 | `EM/EM015706/obj/em/em015706/params` |
| `EM/EM015000.arc:obj\em\em015000\params\em015000` | 32 packed, 40 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015000/obj/em/em015000/params/em015000.rag.json`](/client/02030004-v2/EM/EM015000/obj/em/em015000/params/em015000.rag.json).
