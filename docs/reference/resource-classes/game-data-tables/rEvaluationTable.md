---
status: reconstructed
---

# rEvaluationTable

How enemies weigh their evaluation categories: each record gives a category, its maximum, the percentage it decays by, a correction and a lasting correction. One file for every enemy, `evaluation.evl` under `em_common` *([inferred](../../glossary.md#inferred) from the member names; `Hosei` and `Eizoku` read as the Japanese for "correction" and "lasting", and `Evalution` is [DWARF](../../glossary.md#dwarf)'s spelling)*.

## At a glance

| | |
| --- | --- |
| Extension | `.evl` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cEvaluationTable::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x331f8048` |
| [Base chain](../../glossary.md#base-chain) | `rEvaluationTable : rTbl2<cEvaluationTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEvaluationTable.h`](/recompilation/src/DD_ONLINE/prog/rEvaluationTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEvaluationTable>::load` (0x1a8ede0), the default `loadCore` (0x1a8eef0), then `rEvaluationTable::loadData` (0x672b20) per record, 20 bytes on disk (`evaluation.evl`: 7 records, 148 bytes), through `nDDOIO::readData` in member order:

| Field | Type | Offset in `cEvaluationTable` |
| --- | --- | --- |
| `mEvalutionCategory` | `u32` | 0x8 |
| `mEvalutionCategoryMax` | `u32` | 0xc |
| `mEvalutionCategoryDecPer` | `f32` | 0x10 |
| `mEvalutionCategoryHosei` | `f32` | 0x14 |
| `mEvalutionCategoryEizokuHosei` | `f32` | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/evaluation.evl` (148 bytes): 7 records of `cEvaluationTable` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mEvalutionCategory` | `mEvalutionCategoryMax` | `mEvalutionCategoryDecPer` | `mEvalutionCategoryHosei` | `mEvalutionCategoryEizokuHosei` |
| --- | --- | --- | --- | --- |
| 1 | 50 | 0.15 | 50 | 25 |
| 12 | 100 | 0.15 | 100 | 50 |
| 4 | 50 | 0 | 1 | 1 |
| 6 | 150 | 0 | 1 | 1 |
| 13 | 100 | 0 | 0.9 | 0.9 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 35 values compared.

## Data model

How an enemy rates what the players do to it, in seven categories: each [`cEvaluationTable`](../../data-classes/game-data-tables/cEvaluationTable.md) record is a category with its maximum, its decay and two corrections, in one file every enemy shares. Which deeds the categories count is not traced; see [Enemy behaviour tables](../../../explanation/resources/enemy-behaviour-tables.md).

<!-- data-model:generated begin -->
The classes `rEvaluationTable` holds its data in, from the DWARF layout records: 2 types with 5 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEvaluationTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEvaluationTable`](../../data-classes/game-data-tables/cEvaluationTable.md) | Seven categories shared by every enemy. | `MtObject` | 5 |
| `rEvaluationTable::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rEvaluationTable`

No data members.

### Nested types

#### `rEvaluationTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEvaluationTable` | 5 | 32 | [`cEvaluationTable`](../../data-classes/game-data-tables/cEvaluationTable.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cEvaluationName::cEvaluation::getCategoryData` (`shared/cEvaluation.cpp`)
- `cEvaluationName::cEvaluation::getCategoryMax` (`shared/cEvaluation.cpp`)
- `cEvaluationName::cEvaluation::setResource` (`shared/cEvaluation.cpp`)
- `cEvaluationTable::MyDTI::newInstance` (`rEvaluationTable/rEvaluationTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEvaluationTable/rEvaluationTable.cpp`)
- `getDataNum` (`rEvaluationTable/rEvaluationTable.cpp`)
- `load` (`rEvaluationTable/rEvaluationTable.cpp`)
- `loadCore` (`rEvaluationTable/rEvaluationTable.cpp`)
- `save` (`derived/rEvaluationTable.save.cpp`)
- `~rTbl2` (`rEvaluationTable/rEvaluationTable.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 7 records of `cEvaluationTable` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 35 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 7 | 7 | 7 | 7 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.evl` | 1 | 7 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEvalutionCategory` | 0x8 | 7 | 7 | `1` | `14` | `1` (1), `12` (1), `13` (1) |
| `mEvalutionCategoryMax` | 0xc | 7 | 4 | `50` | `500` | `100` (3), `50` (2), `150` (1) |
| `mEvalutionCategoryDecPer` | 0x10 | 7 | 2 | `0` | `0.15` | `0` (5), `0.15` (2) |
| `mEvalutionCategoryHosei` | 0x14 | 7 | 4 | `0.9` | `100` | `1` (4), `0.9` (1), `100` (1) |
| `mEvalutionCategoryEizokuHosei` | 0x18 | 7 | 4 | `0.9` | `50` | `1` (4), `0.9` (1), `25` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/evaluation.evl`.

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
| `nativePC/rom/em_common/obj/em/emParams/evaluation.evl` | 148 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\evaluation` | 80 packed, 148 unpacked | `.` |

**See also:** how the game uses this class in [Achievements, stamps and rankings](../../../explanation/features/achievements.md).
