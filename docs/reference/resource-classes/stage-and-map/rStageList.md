---
status: reconstructed
---

# rStageList

The list of every [stage](../../glossary.md#stage) in the game: per stage its number, type, recommended level, name message and a version *([inferred](../../glossary.md#inferred) from the members of `rStageList::Info`)*. One file, `base/scr/stage_list.slt`.

## At a glance

| | |
| --- | --- |
| Extension | `.slt` |
| Version | `DATA_VERSION` 34 (at 0x4, after the magic `slt\0`) |
| [DTI](../../glossary.md#dti) id | `0x21502841` |
| [Base chain](../../glossary.md#base-chain) | `rStageList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageList.h`](/recompilation/src/DD_ONLINE/prog/rStageList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageList::load` (0x6c2940, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic, 0x746c73 (`slt\0`), and `u32` version, 34.
2. A `u32` count, then that many `Info` records by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`. An `Info` holds `mStageNo`, `mType` (`u32`), `mRecommendLevel` (`u8`), `mMessageId` and `mVersion` (`u32`).

`rStageList::save` (0x6c2b40, a recorded body) writes the same. `getInfo` and `getNum` give the records to the game.

## Sample values

`nativePC/rom/base/scr/stage_list.slt` (6,319 bytes): 371 records in the extractor's `StageListInfoList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `MessageId` | `RecommendLevel` | `StageId` | `StageName` | `StageNo` | `Type` | `TypeName` | `Version` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 1 | {En: "Lestania", Jp: "Lestania"} | 100 | 2 | "STAGE_TYPE_FIELD" | 256 |
| 1 | 0 | 2 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 1 | "STAGE_TYPE_LOBBY" | 256 |
| 2 | 0 | 3 | {En: "Audience Chamber", Jp: "Audience Chamber"} | 201 | 1 | "STAGE_TYPE_LOBBY" | 256 |
| 3 | 0 | 4 | {En: "Craft Room", Jp: "Craft Room"} | 202 | 1 | "STAGE_TYPE_LOBBY" | 8224 |
| 4 | 0 | 5 | {En: "Cave Harbor", Jp: "Cave Harbor"} | 203 | 1 | "STAGE_TYPE_LOBBY" | 256 |

## Data model

The stage list is the table every other stage table keys into: 371 stages, each with its number (100, 200, … 9001), a type, a recommended level, a version and the index of its name in `stage_list.gmd`. That index is how the game names a stage: stage 100 is [Lestania](../../glossary.md#lestania), 200 The White Dragon Temple, 201 the Audience Chamber. ddon-extractor names the types (a lead): most stages, 292, are dungeons, 55 are safe areas, 11 are fields and 10 are [lobbies](../../glossary.md#lobby). See [How a stage is put together](../../../explanation/resources/stage-structure.md).

<!-- data-model:generated begin -->
The classes `rStageList` holds its data in: 3 types with 5 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageList::Info` | One stage of the game: its number, type, recommended level, name and version. | `MtObject` | 5 |
| `rStageList::Info::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageList::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayInfo` | `rStageList::Info*` |  | The stage records, 371 in `base/scr/stage_list.slt`. |
| 0x78 | `mArrayInfoNum` | `u32` |  | Their count. |

### Nested types

#### `rStageList::Info`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u32` |  | The stage number every other table keys on: 100 (Lestania) to 9001. |
| 0xc | `mType` | `u32` |  | The stage's type, by ddon-extractor's names (a lead): 0 none, 1 lobby (10), 2 field (11), 3 safe area (55), 4 dungeon (292). |
| 0x10 | `mRecommendLevel` | `u8` |  | The recommended level, 0 (218 stages) to 80. |
| 0x14 | `mMessageId` | `u32` |  | The stage's name: an index into `ui/gui_cmn/ui/00_message/common/stage_list.gmd` (0 → Lestania). |
| 0x18 | `mVersion` | `u32` |  | The content version the stage belongs to: 256 (178), 512, 258, 8240, 8224 *(inferred: the name)*. |

#### `rStageList::Info::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cZoneUnitCtrl::isOmContentsArrayCheck` (`recompilation/src/DD_ONLINE/prog/cZoneUnitCtrl.cpp`)
- `sAreaExt::convertStageIndex` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::getRecommendLevel` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::isExistStage` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::jumpStage` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::loadResource` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 371 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 371 | 371 | 371 | 371 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/scr/*.slt` | 1 | 371 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `MessageId` |  | 371 | 371 | `0` | `370` | `0` (1), `1` (1), `10` (1) |
| `RecommendLevel` |  | 371 | 57 | `0` | `80` | `0` (218), `75` (11), `68` (9) |
| `StageId` |  | 371 | 371 | `1` | `472` | `1` (1), `10` (1), `100` (1) |
| `StageName.En` |  | 371 | 332 |  |  | `"House"` (15), `"Ancient Place of Rituals"` (4), `"Gritten Fort"` (4) |
| `StageName.Jp` |  | 371 | 332 |  |  | `"House"` (15), `"Ancient Place of Rituals"` (4), `"Gritten Fort"` (4) |
| `StageNo` |  | 371 | 371 | `0` (st0000 テストステージ *(JP)*) | `9001` (クラン拠点ボードクエスト用検証部屋 *(JP)*) | `0` (st0000 テストステージ *(JP)*) (1), `1` (st0001 裏読み検証ステージ *(JP)*) (1), `10` (st0010 背景検証部屋 *(JP)*) (1) |
| `Type` |  | 371 | 5 | `0` | `4` | `4` (292), `3` (55), `2` (11) |
| `TypeName` |  | 371 | 5 |  |  | `"STAGE_TYPE_DUNGEON"` (292), `"STAGE_TYPE_SAFE_AREA"` (55), `"STAGE_TYPE_FIELD"` (11) |
| `Version` |  | 371 | 8 | `256` | `8240` | `256` (178), `512` (37), `258` (36) |

The names come from the game's message files (`stage_list.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `StageListInfo` | 371 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/scr/stage_list.slt`.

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

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/scr/stage_list.slt.json`](/client/02030004-v2/base/scr/stage_list.slt.json).
