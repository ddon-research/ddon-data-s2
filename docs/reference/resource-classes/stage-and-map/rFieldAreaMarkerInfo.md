---
status: reconstructed
---

# rFieldAreaMarkerInfo

Marker positions in a field area: each a position with its [stage](../../glossary.md#stage), group and unique id. The field areas and the [quests](../../glossary.md#quest) both use them, for objects, NPCs and other kinds of markers *([inferred](../../glossary.md#inferred) from the members and from the file names, such as `_marker_om` and `_marker_npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fmi` |
| Version | 1 (`u32` at 0x4, after the magic `FMI\0`) |
| [DTI](../../glossary.md#dti) id | `0x1aa9cd93` |
| [Base chain](../../glossary.md#base-chain) | `rFieldAreaMarkerInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFieldAreaMarkerInfo.h`](/recompilation/src/DD_ONLINE/prog/rFieldAreaMarkerInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 191 loose files; 191 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 191 of 191 files |
| Save | own 191 of 191 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rFieldAreaMarkerInfo::load` (0x677c30) reads through an `MtDataReader`:

1. `u32` magic, 0x494D46 (`FMI\0`).
2. `u32` version, 1.
3. `mFieldAreaId`, a `u32`.
4. `mMarkerInfoList` through `nDDOIO::readMtArray`: a count, then `cMarkerInfo` entries, each read by its own `load` ([vtable slot](../../glossary.md#vtable-slot) 6, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches) into `mPos`, `mStageNo`, `mGroupNo` and `mUniqueId`.

`rFieldAreaMarkerInfo::save` (0x677cf0, a [recorded body](../../glossary.md#recorded-body)) writes the magic, the version, the id and the count, then calls each marker's `save`.

## Sample values

`nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_marker_ect.fmi` (11,848 bytes): 493 records in the extractor's `MarkerInfoArray` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `GroupNo` | `Pos` | `StageName` | `StageNo` | `UniqueId` |
| --- | --- | --- | --- | --- |
| 0 | {X: -143808, Y: 1137.41, Z: -111713} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |
| 1 | {X: -139582, Y: 2008.04, Z: -105188} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |
| 2 | {X: -132744, Y: 1346.81, Z: -99041.6} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |
| 3 | {X: -142539, Y: 1688.23, Z: -102815} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |
| 4 | {X: -125171, Y: 1273.85, Z: -91821.3} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |

## Data model

Field area marker info lists, per field area, the positions of things the map can point at: NPCs, scenery hit areas, return areas and objects, the four `RES_TYPE` kinds. Each marker names its stage, its layout group and its unique id, so it ties a point on the map to a unit a layout places.

<!-- data-model:generated begin -->
The classes `rFieldAreaMarkerInfo` holds its data in: 3 types with 4 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFieldAreaMarkerInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFieldAreaMarkerInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rFieldAreaMarkerInfo::cMarkerInfo` | A marker in a field area: a position in a stage, with its group and unique id. | `MtObject` | 4 |
| `rFieldAreaMarkerInfo::cMarkerInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rFieldAreaMarkerInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mMarkerInfoList` | `rFieldAreaMarkerInfo::MarkerInfoArray` | 32 | The markers. |
| 0x90 | `mFieldAreaId` | `u32` |  | The field area, 1 to 5 (`rFieldAreaList`). |

### Nested types

#### `rFieldAreaMarkerInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldAreaMarkerInfo::cMarkerInfo`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | The marker's position. |
| 0x20 | `mStageNo` | `s32` |  | The stage it is in. |
| 0x24 | `mGroupNo` | `u32` |  | The layout group of the thing marked *(inferred: the name)*. |
| 0x28 | `mUniqueId` | `u32` |  | The unique id of the thing marked, within its group *(inferred: the name)*. |

#### `rFieldAreaMarkerInfo::cMarkerInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rFieldAreaMarkerInfo::RES_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RES_TYPE_NPC` | 0 | Markers of NPCs: one of four resources per field area *(inferred: the name)*. |
| `RES_TYPE_SCE_HIT` | 1 | Markers of scenery hit areas *(inferred: the name)*. |
| `RES_TYPE_RETURNAREA` | 2 | Markers of return areas *(inferred: the name)*. |
| `RES_TYPE_OM` | 3 | Markers of objects *(inferred: the name)*. |
| `RES_TYPE_NUM` | 4 | The count of kinds. |

### Readers

- `cQuestMarkerManager::cMarkerData::setupMarkerAtEnemyEncountArea` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::cMarkerData::setupMarkerAtLayoutNpc` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::cMarkerData::setupMarkerAtLayoutOm` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::cMarkerData::setupMarkerAtScenario` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::move` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `sMarker::getFieldAreaMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::loadResourceFieldArea` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 1,471 records in 191 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 191 | 1,471 | 1 | 1 | 493 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/quest/q#/quest/#/*.fmi` | 175 | 466 |
| `nativePC/rom/FieldArea/FieldArea#_marker/etc/FieldArea/*.fmi` | 16 | 1,005 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `GroupNo` |  | 1,471 | 494 | `0` | `511` | `0` (261), `1` (204), `2` (86) |
| `Pos.X` |  | 1,471 | 1,389 | `-286022.6` | `113337.56` | `0.0` (5), `-19091.836` (4), `-35872.195` (3) |
| `Pos.Y` |  | 1,471 | 1,350 | `-16496.191` | `39982.83` | `0.0` (11), `15542.113` (5), `13242.279` (4) |
| `Pos.Z` |  | 1,471 | 1,393 | `-355683.66` | `201108.06` | `0.0` (5), `-31072.521` (4), `-12936.214` (3) |
| `StageName.En` |  | 1,471 | 10 |  |  | `"Lestania"` (864), `"Farana Plains"` (165), `"Elan Water Grove"` (107) |
| `StageName.Jp` |  | 1,471 | 10 |  |  | `"Lestania"` (864), `"Farana Plains"` (165), `"Elan Water Grove"` (107) |
| `StageNo` |  | 1,471 | 14 | `100` | `421` | `100` (864), `120` (144), `121` (107) |
| `UniqueId` |  | 1,471 | 152 | `0` | `8067` | `0` (911), `1` (230), `2` (62) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `MarkerInfo` | 1,471 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_marker_ect.fmi`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `FieldArea/FieldArea*_marker.arc` and `quest/q*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_marker_ect.fmi` | 11,848 | `FieldArea/FieldArea001_marker/etc/FieldArea` |
| `nativePC/rom/quest/q20000002/quest/20000002/fa001_marker_npc.fmi` | 40 | `quest/q20000002/quest/20000002` |
| `quest/q00000003.arc:quest\00000003\fa001_marker_npc` | 96 packed, 136 unpacked | `nativePC/rom/quest` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_marker_ect.fmi.json`](/client/02030004-v2/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_marker_ect.fmi.json).
