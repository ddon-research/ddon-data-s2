---
status: reconstructed
---

# rAreaInfoStage

A table that assigns each [stage](../../glossary.md#stage) number to an area id: which area a stage lies in *([inferred](../../glossary.md#inferred) from the member names `mStageNo` and `mAreaId`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ars` |
| Version | 2 (`u32` at 0x4, after the magic `ARS\0`) |
| [DTI](../../glossary.md#dti) id | `0x71827b54` |
| [Base chain](../../glossary.md#base-chain) | `rAreaInfoStage : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaInfoStage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | 1 of 1 [round-trip](../../glossary.md#round-trip) through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rAreaInfoStage::load` (0x645010) reads through an `MtDataReader`:

1. `u32` magic, 0x535241 (`ARS\0`).
2. `u32` version, 2.
3. `mAreaInfoStage`, an `MtTypedArray<cAreaInfoStage>`, through `nDDOIO::readMtArray`: a `u32` count, then per entry `mStageNo` and `mAreaId` (`u32` each).

`rAreaInfoStage::save` (0x644f10, an [approximate body](../../glossary.md#approximate-body)) writes the same fields in the same order.

## Sample values

`nativePC/rom/game_common/scr/area_stage_list.ars` (2,356 bytes): 293 records in the extractor's `AreaInfoStageList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaId` | `AreaName` | `StageName` | `StageNo` |
| --- | --- | --- | --- |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | {En: "Lestania", Jp: "Lestania"} | 100 |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | {En: "Battlefield outside Gritten Fort", Jp: "Battlefield outside Gritten Fort"} | 101 |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | "" | 102 |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | {En: "Audience Chamber", Jp: "Audience Chamber"} | 201 |

## Data model

Area info stage pairs each stage with the area it lies in. The names show this much; the evidence stops at them.

<!-- data-model:generated begin -->
The classes `rAreaInfoStage` holds its data in, from the DWARF layout records: 3 types with 2 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rAreaInfoStage.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rAreaInfoStage::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rAreaInfoStage::cAreaInfoStage` | A stage and the area it lies in. | `MtObject` | 2 |
| `rAreaInfoStage::cAreaInfoStage::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rAreaInfoStage`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mAreaInfoStage` | `MtTypedArray<rAreaInfoStage::cAreaInfoStage>` | 32 | The pairs. |

### Nested types

#### `rAreaInfoStage::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rAreaInfoStage::cAreaInfoStage`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u32` |  | The stage, a stage-list number. |
| 0xc | `mAreaId` | `u32` |  | Its area *(inferred: the name)*. |

#### `rAreaInfoStage::cAreaInfoStage::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `nDDOIO::readMtArray` (`rAreaInfoStage/rAreaInfoStage.cpp`)
- `~MtTypedArray` (`rAreaInfoStage/rAreaInfoStage.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/area_stage_list.ars` | 2,356 | `game_common/scr` |
| `game_common.arc:scr\area_stage_list` | 632 packed, 2,356 unpacked | `nativePC/rom` |
