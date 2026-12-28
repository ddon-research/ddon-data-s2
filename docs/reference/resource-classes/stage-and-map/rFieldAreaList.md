---
status: reconstructed
---

# rFieldAreaList

The list of field areas: each with its id, a message index, the land and area it belongs to, and the [stages](../../glossary.md#stage) it contains *([inferred](../../glossary.md#inferred) from the member names `mFieldAreaId`, `mGmdIdx`, `mLandId`, `mAreaId`, `mStageNoList`, `mBelongStageNoList`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fal` |
| Version | 2 (`u32` at 0x4, after the magic `FAl\0`) |
| [DTI](../../glossary.md#dti) id | `0x4114ac4c` |
| [Base chain](../../glossary.md#base-chain) | `rFieldAreaList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFieldAreaList.h`](/recompilation/src/DD_ONLINE/prog/rFieldAreaList.h) |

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

`rFieldAreaList::load` (0x676a30, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader`:

1. `u32` magic, 0x6c4146 (`FAl\0`).
2. `u32` version, 2.
3. A `u32` count, then per `cFieldAreaInfo`: `mFieldAreaId` and `mGmdIdx` (`u32`), `mLandId` and `mAreaId` (`u16`), then `mStageNoList` and `mBelongStageNoList` through `nDDOIO::readMtArray` (a count, then one `s32` `mStageNo` per entry).

`rFieldAreaList::save` (0x676c70, a [harness-verified](../../glossary.md#harness-verified) body) writes the same fields in the same order. `mVersionId` (offset 0x50) is neither read nor written.

## Sample values

`nativePC/rom/game_common/etc/FieldArea/field_area_list.fal` (204 bytes): 5 records in the extractor's `FieldAreaInfoList` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `AreaId` | 0 | 12 | 12 | 0 | 0 |
| `BelongStageNoList` | [] | [6 entries] | [3 entries] | [] | [] |
| `FieldAreaId` | 1 | 2 | 3 | 4 | 5 |
| `FieldAreaName` | {En: "Lestania", Jp: "Lestania"} | {En: "Mergoda Lower Level", Jp: "Mergoda Lower Level"} | {En: "Mergoda Royal Palace Level", Jp: "Mergoda Royal Palace Level"} | {En: "Bloodbane Isle", Jp: "Bloodbane Isle"} | {En: "Phindym", Jp: "Phindym"} |
| `GmdIdx` | 0 | 1 | 2 | 3 | 4 |
| `LandId` | 1 | 1 | 1 | 2 | 3 |
| `LandName` | {En: "Lestania", Jp: "Lestania"} | {En: "Lestania", Jp: "Lestania"} | {En: "Lestania", Jp: "Lestania"} | {En: "Bloodbane Isle", Jp: "Bloodbane Isle"} | {En: "Phindym", Jp: "Phindym"} |
| `StageNoList` | [1 entries] | [1 entries] | [2 entries] | [5 entries] | [5 entries] |

The first 8 of 9 members.

## Data model

The field area list divides the world into its five field areas: [Lestania](../../glossary.md#lestania), Mergoda Lower Level, Mergoda Royal Palace Level, Bloodbane Isle and Phindym. Each names its field stages (Phindym's are Farana Plains, Elan Water Grove, Kingal Canyon and Morrow Forest), the stages that belong to it, its land and its name in `field_area_name.gmd`. [How a stage is put together](../../../explanation/resources/stage-structure.md) shows how lands, field areas and stages nest.

<!-- data-model:generated begin -->
The classes `rFieldAreaList` holds its data in: 5 types with 8 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFieldAreaList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFieldAreaList::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rFieldAreaList::cFieldAreaInfo` | A field area: the field stages it has, the stages inside it, its land and its name. | `MtObject` | 7 |
| `rFieldAreaList::cFieldAreaInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rFieldAreaList::cFieldAreaInfo::cStageNo` | One stage number. | `MtObject` | 1 |
| `rFieldAreaList::cFieldAreaInfo::cStageNo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rFieldAreaList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rFieldAreaList::cFieldAreaInfo*` |  | The field areas, 5 in `field_area_list.fal`. |
| 0x78 | `mArrayNum` | `u32` |  | Their count. |

### Nested types

#### `rFieldAreaList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldAreaList::cFieldAreaInfo`

A class of 88 bytes (0x58); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNoList` | `rFieldAreaList::cFieldAreaInfo::StageNoArray` | 32 | The area's field stages: 100 for Lestania; 120 to 124 (Farana Plains, Elan Water Grove, Kingal Canyon, Morrow Forest) for Phindym. |
| 0x28 | `mBelongStageNoList` | `rFieldAreaList::cFieldAreaInfo::StageNoArray` | 32 | The stages that belong to it: 602, 611, 621 and more (Specialist Trading Post, Mergodan Residence) for Mergoda Lower Level. |
| 0x48 | `mFieldAreaId` | `u32` |  | The field area's id, 1 to 5: Lestania, Mergoda Lower Level, Mergoda Royal Palace Level, Bloodbane Isle, Phindym. |
| 0x4c | `mGmdIdx` | `u32` |  | Its name's index in `field_area_name.gmd`, 0 to 4. |
| 0x50 | `mVersionId` | `u32` |  | The content version *(inferred: the name)*. |
| 0x54 | `mLandId` | `u16` |  | Its land (`rLandInfo`): 1 Lestania, 2 Bloodbane Isle, 3 Phindym. |
| 0x56 | `mAreaId` | `u16` |  | An area id, 0 or 12 (Mergoda Ruins). |

#### `rFieldAreaList::cFieldAreaInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldAreaList::cFieldAreaInfo::cStageNo`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `s32` |  | A stage-list number. |

#### `rFieldAreaList::cFieldAreaInfo::cStageNo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cQuestMarkerManager::callbackChangeFieldArea` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `sGUIExt::cMap::getStageNoDisplayedMap` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sMarker::changeFieldAreaResource` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::changeFieldAreaResourceFromStageNo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getFieldAreaInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getFieldAreaName` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::initGame` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::isLoadFieldAreaResource` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::loadResourceFieldArea` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 5 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 5 | 5 | 5 | 5 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/FieldArea/*.fal` | 1 | 5 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AreaId` |  | 5 | 2 | `0` | `12` (Mergoda Ruins) | `0` (3), `12` (Mergoda Ruins) (2) |
| `BelongStageNoList` |  | 3 | 1 |  |  | `[]` (3) |
| `FieldAreaId` |  | 5 | 5 | `1` | `5` | `1` (1), `2` (1), `3` (1) |
| `FieldAreaName.En` |  | 5 | 5 |  |  | `"Bloodbane Isle"` (1), `"Lestania"` (1), `"Mergoda Lower Level"` (1) |
| `FieldAreaName.Jp` |  | 5 | 5 |  |  | `"Bloodbane Isle"` (1), `"Lestania"` (1), `"Mergoda Lower Level"` (1) |
| `GmdIdx` |  | 5 | 5 | `0` | `4` | `0` (1), `1` (1), `2` (1) |
| `LandId` |  | 5 | 3 | `1` | `3` | `1` (3), `2` (1), `3` (1) |
| `LandName.En` |  | 5 | 3 |  |  | `"Lestania"` (3), `"Bloodbane Isle"` (1), `"Phindym"` (1) |
| `LandName.Jp` |  | 5 | 3 |  |  | `"Lestania"` (3), `"Bloodbane Isle"` (1), `"Phindym"` (1) |
| `StageNoList[].StageName.En` |  | 14 | 10 |  |  | `"Bloodbane Isle Summit"` (2), `"Bloodbane Isle"` (2), `"Farana Plains"` (2) |
| `StageNoList[].StageName.Jp` |  | 14 | 10 |  |  | `"Bloodbane Isle Summit"` (2), `"Bloodbane Isle"` (2), `"Farana Plains"` (2) |
| `StageNoList[].StageNo` |  | 14 | 14 | `100` | `421` | `100` (1), `110` (1), `111` (1) |
| `AreaName.En` |  | 2 | 1 |  |  | `"Mergoda Ruins"` (2) |
| `AreaName.Jp` |  | 2 | 1 |  |  | `"Mergoda Ruins"` (2) |
| `BelongStageNoList[].StageName.En` |  | 8 | 7 |  |  | `"Mergodan Residence"` (2), `"An Alchemist's Home"` (1), `"Elixir Refining Chamber"` (1) |
| `BelongStageNoList[].StageName.Jp` |  | 8 | 7 |  |  | `"Mergodan Residence"` (2), `"An Alchemist's Home"` (1), `"Elixir Refining Chamber"` (1) |
| `BelongStageNoList[].StageNo` |  | 9 | 9 | `578` | `843` | `578` (1), `602` (1), `611` (1) |

The names come from the game's message files (`area_list.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `FieldAreaInfo` | 5 |
| `StageNo` | 23 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/FieldArea/field_area_list.fal`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/FieldArea/field_area_list.fal` | 204 | `game_common/etc/FieldArea` |
| `game_common.arc:etc\FieldArea\field_area_list` | 112 packed, 204 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/FieldArea/field_area_list.fal.json`](/client/02030004-v2/game_common/etc/FieldArea/field_area_list.fal.json).
