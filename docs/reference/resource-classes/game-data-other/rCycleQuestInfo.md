---
status: reconstructed
---

# rCycleQuestInfo

The cycle (recurring) content the [quest](../../glossary.md#quest) board lists: per cycle and sub-cycle its name and info messages, the gathering NPC, [stage](../../glossary.md#stage) and start position, and a list of situations with their name, state and detail messages *([inferred](../../glossary.md#inferred) from the members and the folder `cycle_quest`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cqi` |
| Version | 2: `u32` at 0x4 after the magic `CQI\0` (0x495143); 2 in the one file |
| [DTI](../../glossary.md#dti) id | `0x278f97c6` |
| [Base chain](../../glossary.md#base-chain) | `rCycleQuestInfo : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCycleQuestInfo.h`](/recompilation/src/DD_ONLINE/prog/rCycleQuestInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCycleQuestInfo::load` (0x65a400) reads the magic and the version (either wrong returns false), then `mCycleQuestInfo` (0x70) with `nDDOIO::readMtArray`: a count and that many `cCycleQuestInfo`, each by its own `load`: `mCycleNo`, `mCycleSubNo`, `mContentNameIdx`, `mContentInfoIdx`, `mGatherInfoIdx`, `mSituationInfo` (a counted list of `cCycleQuestSituationInfo`: `mSituationNo` and its name, state and detail indexes), `mGatherNpcId`, `mGatherStageNo`, `mGatherStartPos`. `rCycleQuestInfo::save` (0x65a320) writes the magic, the version, the count and each entry's `save`.

## Sample values

`nativePC/rom/game_common/ui/00_param/cycle_quest/cycle_quest_info.cqi` (1,060 bytes): 10 records in the extractor's `CycleQuestInfoList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `ContentInfoIdx` | 1 | 1 | 1 | 1 | 1 |
| `ContentNameIdx` | 0 | 0 | 0 | 0 | 0 |
| `CycleNo` | 1 | 1 | 3 | 3 | 3 |
| `CycleSubNo` | 1001 | 1002 | 3002 | 3003 | 3004 |
| `GatherInfoIdx` | 2 | 2 | 2 | 2 | 2 |
| `GatherNpcId` | 1027 | 1035 | 1017 | 1020 | 1025 |
| `GatherNpcName` | {En: "Alan", Jp: "Alan"} | {En: "Zerkin", Jp: "Zerkin"} | {En: "Logan", Jp: "Logan"} | {En: "Hancock", Jp: "Hancock"} | {En: "Cornelia", Jp: "Cornelia"} |
| `GatherStageName` | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | {En: "Cave Harbor", Jp: "Cave Harbor"} | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} |

The first 8 of 11 members.

## Data model

The cycle contents: 10 entries, each with the NPC to meet and the stage to meet in, and its situations, each a set of texts. The ids resolve through the game's own tables: cycle content 1001 is met with Alan (NPC 1027) at The White Dragon Temple (stage 200), 1002 with Zerkin (1035) at Cave Harbor (203), as ddon-extractor's lookups of the NPC ledger and the stage list show.

<!-- data-model:generated begin -->
The classes `rCycleQuestInfo` holds its data in: 5 types with 13 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCycleQuestInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rCycleQuestInfo::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rCycleQuestInfo::cCycleQuestInfo` | One cycle content (an Extreme Mission cycle): 10 in the one file, each with its gathering NPC and stage, as cycle 1's first: NPC 1027 Alan at stage 200, The White Dragon Temple *(names: ddon-extractor's NPC and stage lookups)*. | `MtObject` | 9 |
| `rCycleQuestInfo::cCycleQuestInfo::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rCycleQuestInfo::cCycleQuestSituationInfo` | One situation of a cycle content: its name, state and detail texts. | `MtObject` | 4 |
| `rCycleQuestInfo::cCycleQuestSituationInfo::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rCycleQuestInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mCycleQuestInfo` | `MtTypedArray<rCycleQuestInfo::cCycleQuestInfo>` | 32 | The 10 cycle contents. |

### Nested types

#### `rCycleQuestInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rCycleQuestInfo::cCycleQuestInfo`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCycleNo` | `u32` |  | The cycle (1 to 3 in the file). *(inferred: the name)* |
| 0xc | `mCycleSubNo` | `u32` |  | The content within the cycle, cycle × 1000 + n (1001, 1002, 3002). *(values)* |
| 0x10 | `mContentNameIdx` | `u32` |  | The message number of the content's name. *(inferred: the name)* |
| 0x14 | `mContentInfoIdx` | `u32` |  | The message number of its description. *(inferred: the name)* |
| 0x18 | `mGatherInfoIdx` | `u32` |  | The message number of the gathering text. *(inferred: the name)* |
| 0x20 | `mSituationInfo` | `MtTypedArray<rCycleQuestInfo::cCycleQuestSituationInfo>` | 32 | The content's situations (10 for 1001). |
| 0x40 | `mGatherNpcId` | `u32` |  | The NPC to meet, an NPC ledger id: 1027 is Alan, 1035 Zerkin *(names: the NPC ledger through ddon-extractor)*. |
| 0x44 | `mGatherStageNo` | `u32` |  | The stage to meet in: 200 The White Dragon Temple, 203 Cave Harbor *(names: the stage list through ddon-extractor)*. |
| 0x48 | `mGatherStartPos` | `u32` |  | The start position in that stage. *(inferred: the name)* |

#### `rCycleQuestInfo::cCycleQuestInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rCycleQuestInfo::cCycleQuestSituationInfo`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSituationNo` | `u32` |  | The situation's number, from 1. *(inferred: the name)* |
| 0xc | `mSituationNameIdx` | `u32` |  | The message number of its name. *(inferred: the name)* |
| 0x10 | `mSituationStateIdx` | `u32` |  | The message number of its state. *(inferred: the name)* |
| 0x14 | `mSituationDetailIdx` | `u32` |  | The message number of its detail. *(inferred: the name)* |

#### `rCycleQuestInfo::cCycleQuestSituationInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cQuestResourceManager::getCycleContentsGatherStageNo` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::getCycleContentsInfo` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::getCycleContentsName` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::getCycleContentsOrderPlace` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::initGame` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 10 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 10 | 10 | 10 | 10 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/ui/#_param/cycle_quest/*.cqi` | 1 | 10 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ContentInfoIdx` |  | 10 | 1 | `1` | `1` | `1` (10) |
| `ContentNameIdx` |  | 10 | 1 | `0` | `0` | `0` (10) |
| `CycleNo` |  | 10 | 2 | `1` | `3` | `3` (6), `1` (4) |
| `CycleSubNo` |  | 10 | 10 | `1001` | `3007` | `1001` (1), `1002` (1), `1003` (1) |
| `GatherInfoIdx` |  | 10 | 1 | `2` | `2` | `2` (10) |
| `GatherNpcId` |  | 10 | 9 | `503` | `2513` | `1017` (2), `1016` (1), `1020` (1) |
| `GatherNpcName.En` |  | 10 | 9 |  |  | `"Logan"` (2), `"Alan"` (1), `"Cornelia"` (1) |
| `GatherNpcName.Jp` |  | 10 | 9 |  |  | `"Logan"` (2), `"Alan"` (1), `"Cornelia"` (1) |
| `GatherStageName.En` |  | 10 | 3 |  |  | `"The White Dragon Temple"` (6), `"Cave Harbor"` (2), `"Dana Centrum"` (2) |
| `GatherStageName.Jp` |  | 10 | 3 |  |  | `"The White Dragon Temple"` (6), `"Cave Harbor"` (2), `"Dana Centrum"` (2) |
| `GatherStageNo` |  | 10 | 3 | `200` | `930` | `200` (6), `203` (2), `930` (2) |
| `GatherStartPos` |  | 10 | 8 | `1` | `63` | `52` (2), `6` (2), `1` (1) |
| `SituationInfo[].SituationDetailIdx` |  | 43 | 10 | `5` | `32` | `5` (10), `8` (10), `11` (6) |
| `SituationInfo[].SituationNameIdx` |  | 43 | 10 | `3` | `30` | `3` (10), `6` (10), `12` (6) |
| `SituationInfo[].SituationNo` |  | 43 | 10 | `1` | `12` | `3` (10), `6` (10), `1` (6) |
| `SituationInfo[].SituationStateIdx` |  | 43 | 10 | `4` | `31` | `4` (10), `7` (10), `10` (6) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `CycleQuestInfo` | 10 |
| `CycleQuestSituationInfo` | 43 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/ui/00_param/cycle_quest/cycle_quest_info.cqi`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/ui/00_param/cycle_quest/cycle_quest_info.cqi` | 1,060 | `game_common/ui/00_param/cycle_quest` |
| `game_common.arc:ui\00_param\cycle_quest\cycle_quest_info` | 224 packed, 1,060 unpacked | `.` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Entry board, quick party and raids](../../../explanation/features/entry-board.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/ui/00_param/cycle_quest/cycle_quest_info.cqi.json`](/client/02030004-v2/game_common/ui/00_param/cycle_quest/cycle_quest_info.cqi.json).
