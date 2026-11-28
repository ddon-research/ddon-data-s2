---
status: reconstructed
---

# rStageList

The list of every stage in the game: per stage its number, type, recommended level, name message and a version *([inferred](../../glossary.md#inferred) from the members of `rStageList::Info`)*. One file, `base/scr/stage_list.slt`.

## At a glance

| | |
| --- | --- |
| Extension | `.slt` |
| Version | `DATA_VERSION` 34 (at 0x4, after the magic `slt\0`) |
| [DTI](../../glossary.md#dti) id | `0x21502841` |
| Base chain | `rStageList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 1 of 1 file |
| Save | 1 of 1 round-trips through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageList::load` (0x6c2940, a [recorded body](../../glossary.md#body)) reads through an `MtDataReader`:

1. `u32` magic, 0x746c73 (`slt\0`), and `u32` version, 34.
2. A `u32` count, then that many `Info` records by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`. An `Info` holds `mStageNo`, `mType` (`u32`), `mRecommendLevel` (`u8`), `mMessageId` and `mVersion` (`u32`).

`rStageList::save` (0x6c2b40, a recorded body) writes the same. `getInfo` and `getNum` give the records to the game.

## Sample values

`nativePC/rom/base/scr/stage_list.slt` (6,319 bytes): 371 records in the extractor's `StageListInfoList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `MessageId` | `RecommendLevel` | `StageId` | `StageName` | `StageNo` | `Type` | `TypeName` | `Version` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 1 | {En: "Lestania", Jp: "Lestania"} | 100 | 2 | "STAGE_TYPE_FIELD" | 256 |
| 1 | 0 | 2 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 1 | "STAGE_TYPE_LOBBY" | 256 |
| 2 | 0 | 3 | {En: "Audience Chamber", Jp: "Audience Chamber"} | 201 | 1 | "STAGE_TYPE_LOBBY" | 256 |
| 3 | 0 | 4 | {En: "Craft Room", Jp: "Craft Room"} | 202 | 1 | "STAGE_TYPE_LOBBY" | 8224 |
| 4 | 0 | 5 | {En: "Cave Harbor", Jp: "Cave Harbor"} | 203 | 1 | "STAGE_TYPE_LOBBY" | 256 |

## Data model

<!-- data-model:generated begin -->
The classes `rStageList` holds its data in, from the DWARF layout records: 3 types with 5 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rStageList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageList::Info` |  | `MtObject` | 5 |
| `rStageList::Info::MyDTI` |  | `MtDTI` | 0 |
| `rStageList::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rStageList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayInfo` | `rStageList::Info*` |  |  |
| 0x78 | `mArrayInfoNum` | `u32` |  |  |

### Nested types

#### `rStageList::Info`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u32` |  |  |
| 0xc | `mType` | `u32` |  |  |
| 0x10 | `mRecommendLevel` | `u8` |  |  |
| 0x14 | `mMessageId` | `u32` |  |  |
| 0x18 | `mVersion` | `u32` |  |  |

#### `rStageList::Info::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sAreaExt::convertStageIndex` (`shared/sAreaExt.cpp`)
- `sAreaExt::isExistStage` (`shared/sAreaExt.cpp`)
- `sAreaExt::jumpStage` (`shared/sAreaExt.cpp`)
- `sAreaExt::loadResource` (`shared/sAreaExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `base.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/scr/stage_list.slt` | 6,319 | `base/scr` |
| `base.arc:scr\stage_list` | 1,848 packed, 6,319 unpacked | `nativePC/rom` |
