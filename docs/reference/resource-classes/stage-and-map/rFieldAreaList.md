---
status: reconstructed
---

# rFieldAreaList

The list of field areas: each with its id, a message index, the land and area it belongs to, and the stages it contains *([inferred](../../glossary.md#inferred) from the member names `mFieldAreaId`, `mGmdIdx`, `mLandId`, `mAreaId`, `mStageNoList`, `mBelongStageNoList`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fal` |
| Version | 2 (`u32` at 0x4, after the magic `FAl\0`) |
| [DTI](../../glossary.md#dti) id | `0x4114ac4c` |
| Base chain | `rFieldAreaList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFieldAreaList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | 1 of 1 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rFieldAreaList::load` (0x676a30, a [harness-verified body](../../glossary.md#body)) reads through an `MtDataReader`:

1. `u32` magic, 0x6c4146 (`FAl\0`).
2. `u32` version, 2.
3. A `u32` count, then per `cFieldAreaInfo`: `mFieldAreaId` and `mGmdIdx` (`u32`), `mLandId` and `mAreaId` (`u16`), then `mStageNoList` and `mBelongStageNoList` through `nDDOIO::readMtArray` (a count, then one `s32` `mStageNo` per entry).

`rFieldAreaList::save` (0x676c70, a harness-verified body) writes the same fields in the same order. `mVersionId` (offset 0x50) is neither read nor written.

## Sample values

`nativePC/rom/game_common/etc/FieldArea/field_area_list.fal` (204 bytes): 5 records in the extractor's `FieldAreaInfoList` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

<!-- data-model:generated begin -->
The classes `rFieldAreaList` holds its data in, from the DWARF layout records: 5 types with 8 fields, 5 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rFieldAreaList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFieldAreaList::MyDTI` |  | `MtDTI` | 0 |
| `rFieldAreaList::cFieldAreaInfo` |  | `MtObject` | 7 |
| `rFieldAreaList::cFieldAreaInfo::MyDTI` |  | `MtDTI` | 0 |
| `rFieldAreaList::cFieldAreaInfo::cStageNo` |  | `MtObject` | 1 |
| `rFieldAreaList::cFieldAreaInfo::cStageNo::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rFieldAreaList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rFieldAreaList::cFieldAreaInfo*` |  |  |
| 0x78 | `mArrayNum` | `u32` |  |  |

### Nested types

#### `rFieldAreaList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldAreaList::cFieldAreaInfo`

A class of 88 bytes (0x58); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNoList` | `rFieldAreaList::cFieldAreaInfo::StageNoArray` | 32 |  |
| 0x28 | `mBelongStageNoList` | `rFieldAreaList::cFieldAreaInfo::StageNoArray` | 32 |  |
| 0x48 | `mFieldAreaId` | `u32` |  |  |
| 0x4c | `mGmdIdx` | `u32` |  |  |
| 0x50 | `mVersionId` | `u32` |  |  |
| 0x54 | `mLandId` | `u16` |  |  |
| 0x56 | `mAreaId` | `u16` |  |  |

#### `rFieldAreaList::cFieldAreaInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldAreaList::cFieldAreaInfo::cStageNo`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `s32` |  |  |

#### `rFieldAreaList::cFieldAreaInfo::cStageNo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cQuestMarkerManager::callbackChangeFieldArea` (`shared/cQuestMarkerManager.cpp`)
- `nDDOIO::readMtArray` (`shared/rFieldAreaList.cpp`)
- `sGUIExt::cMap::getStageNoDisplayedMap` (`shared/sGUIExt.cpp`)
- `sMarker::getFieldAreaInfo` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getFieldAreaName` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::initGame` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::isLoadFieldAreaResource` (`rCharacterEditCameraParam/sMarker.cpp`)
- `~MtTypedArray` (`shared/rFieldAreaList.cpp`)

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
| `nativePC/rom/game_common/etc/FieldArea/field_area_list.fal` | 204 | `game_common/etc/FieldArea` |
| `game_common.arc:etc\FieldArea\field_area_list` | 112 packed, 204 unpacked | `nativePC/rom` |
