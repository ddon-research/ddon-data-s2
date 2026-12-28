---
status: reconstructed
---

# rQuestMarkerInfo

Where [quest](../../glossary.md#quest) markers go on a [stage](../../glossary.md#stage): the stage number and a list of markers, each a group number, a unique id and a position; per stage for set objects, NPCs and others (`_marker_om`, `_marker_npc`, `_marker_ect`) and per quest *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qmi` |
| Version | 1: `u32` at 0x4 after the magic `QMI\0` (0x494d51); 1 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x4a93202c` |
| [Base chain](../../glossary.md#base-chain) | `rQuestMarkerInfo : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rQuestMarkerInfo.h`](/recompilation/src/DD_ONLINE/prog/rQuestMarkerInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1,086 loose; 1,086 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1,086 of 1,086 files |
| Save | own 1,086 of 1,086 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rQuestMarkerInfo::load` (0x6e26a0) reads the magic and the version (either wrong returns false), then `mStageNo` (0x70, `u32`) and `mInfoList` (0x78) with `nDDOIO::readMtArray`: a count and that many `cInfo` by their own `load` (`mGroupNo`, `mUniqueId`, `mPos` as an `MtVector3`). `rQuestMarkerInfo::save` (0x6e2760, a [recorded body](../../glossary.md#recorded-body)) writes the magic, 1, the stage number, the count and each entry's `save`.

## Sample values

`nativePC/rom/marker/st0100_marker/scr/st0100/etc/st0100_marker_ect.qmi` (9,876 bytes): 493 records in the extractor's `InfoList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `GroupNo` | `Pos` | `UniqueId` |
| --- | --- | --- |
| 0 | {X: -143808, Y: 1137.41, Z: -111713} | 0 |
| 1 | {X: -139582, Y: 2008.04, Z: -105188} | 0 |
| 2 | {X: -132744, Y: 1346.81, Z: -99041.6} | 0 |
| 3 | {X: -142539, Y: 1688.23, Z: -102815} | 0 |
| 4 | {X: -125171, Y: 1273.85, Z: -91821.3} | 0 |

## Data model

The points a stage's quest markers can stand on *(inferred: the class name and the positions)*: one file per stage and marker set (1,086 files), each point a number and a world position. `st0100_marker_ect.qmi` holds 493 points of stage 100, [Lestania](../../glossary.md#lestania), the field (the name resolves through the stage list).

<!-- data-model:generated begin -->
The classes `rQuestMarkerInfo` holds its data in: 3 types with 3 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rQuestMarkerInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rQuestMarkerInfo::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rQuestMarkerInfo::cInfo` | One marker point of a stage: 493 in `st0100_marker_ect.qmi` (stage 100, Lestania). | `MtObject` | 3 |
| `rQuestMarkerInfo::cInfo::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rQuestMarkerInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mStageNo` | `u32` |  | The stage the markers are in: 100 is Lestania, the field *(name: the stage list through ddon-extractor)*. |
| 0x78 | `mInfoList` | `MtTypedArray<rQuestMarkerInfo::cInfo>` | 32 | The marker points, 1,086 files. |

### Nested types

#### `rQuestMarkerInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rQuestMarkerInfo::cInfo`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGroupNo` | `u32` |  | The marker's number, one per point (0 to 492 in the Lestania file). *(values)* |
| 0xc | `mUniqueId` | `u32` |  | A second id, 0 in every point of the Lestania file. *(inferred: the name)* |
| 0x10 | `mPos` | `MtVector3` | 16 | The marker's world position. *(inferred: the name)* |

#### `rQuestMarkerInfo::cInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rQuestMarkerInfo::RES_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RES_TYPE_NPC` | 0 |  |
| `RES_TYPE_SCE_HIT` | 1 |  |
| `RES_TYPE_RETURNAREA` | 2 |  |
| `RES_TYPE_OM` | 3 |  |
| `RES_TYPE_NUM` | 4 |  |

### Readers

- `cQuestMarkerManager::cMarkerData::setupMarkerAtEnemyEncountArea` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::cMarkerData::setupMarkerAtLayoutNpc` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::cMarkerData::setupMarkerAtLayoutOm` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::cMarkerData::setupMarkerAtScenario` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::cQuestSetMarkerInfoStage::move` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `sMarker::getStageMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::loadResourceStage` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 4,837 records in 1,086 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1,086 | 4,837 | 0 | 2 | 493 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/quest/q#/quest/#/*.qmi` | 660 | 1,542 |
| `nativePC/rom/marker/st#_marker/scr/st#/etc/*.qmi` | 426 | 3,295 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `GroupNo` |  | 4,837 | 494 | `0` | `511` | `0` (875), `1` (809), `2` (417) |
| `Pos.X` |  | 4,837 | 4,182 | `-286022.6` | `113337.56` | `0.0` (73), `-4508.9473` (48), `4545.232` (48) |
| `Pos.Y` |  | 4,837 | 3,627 | `-16496.191` | `39982.83` | `0.0` (125), `-1500.0001` (102), `9166.5` (53) |
| `Pos.Z` |  | 4,837 | 4,201 | `-355683.66` | `201108.06` | `0.0` (59), `-11998.544` (36), `6310.4004` (24) |
| `UniqueId` |  | 4,837 | 497 | `0` | `9010` | `0` (2,798), `1` (887), `2` (220) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `QuestMarkerInfoInfo` | 4,837 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/marker/st0100_marker/scr/st0100/etc/st0100_marker_ect.qmi`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 1,086 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 118 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 500 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/marker/st0100_marker/scr/st0100/etc/st0100_marker_ect.qmi` | 9,876 | `marker/st0100_marker/scr/st0100/etc` |
| `nativePC/rom/quest/q20080001/quest/20080001/st0508_marker_om.qmi` | 36 | `quest/q20080001/quest/20080001` |
| `quest/q00000001.arc:quest\00000001\st0101_marker_npc` | 56 packed, 56 unpacked | `quest` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/marker/st0100_marker/scr/st0100/etc/st0100_marker_ect.qmi.json`](/client/02030004-v2/marker/st0100_marker/scr/st0100/etc/st0100_marker_ect.qmi.json).
