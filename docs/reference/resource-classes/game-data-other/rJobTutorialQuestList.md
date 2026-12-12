---
status: reconstructed
---

# rJobTutorialQuestList

The job tutorial [quests](../../glossary.md#quest): a list of quest ids *([inferred](../../glossary.md#inferred) from the member and the file name `jobTutorialQuestList`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jtq` |
| Version | 1: `u16` at 0x4 after the magic `JTQ\0` (0x51544a); the `u32` at 0x4 is 917,505 (0xe0001: version 1 and the low half of the count) in the one file |
| [DTI](../../glossary.md#dti) id | `0x39c5f515` |
| [Base chain](../../glossary.md#base-chain) | `rJobTutorialQuestList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rJobTutorialQuestList.h`](/recompilation/src/DD_ONLINE/prog/rJobTutorialQuestList.h) |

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

`rJobTutorialQuestList::load` (0x68ecd0) reads the magic (`u32`) and the version (`u16`, must be 1), then `mJobTutorialList` with `nDDOIO::readMtArray`: a `u32` count and that many `cQuestId` (`mQuestId`, `u32`). The one file is 66 bytes: 4 + 2 + 4 + 14 × 4. `rJobTutorialQuestList::save` (0x68ebe0) writes the magic, the `u16` version, the count and each quest id.

## Sample values

`nativePC/rom/game_common/quest/jobTutorialQuestList.jtq` (66 bytes): 14 records in the extractor's `JobTutorialQuestList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `QuestId` | `QuestName` |
| --- | --- |
| 60000001 | {En: "Fighter Tactics Trial: Break Attack", Jp: "Fighter Tactics Trial: Break Attack"} |
| 60000003 | {En: "Fighter Tactics Trial: A Stubborn Shield", Jp: "Fighter Tactics Trial: A Stubborn Shield"} |
| 60000004 | {En: "Priest Tactics Trial: Purification", Jp: "Priest Tactics Trial: Purification"} |
| 60000005 | {En: "Seeker Tactics Trial: A Whirlwind", Jp: "Seeker Tactics Trial: A Whirlwind"} |
| 60000006 | {En: "Shield Sage Tactics Trial: A Magick Shi…", Jp: "Shield Sage Tactics Trial: A Magick Shi…"} |

## Data model

The list of the job tutorial quests: 14 quest ids, the jobs' Tactics Trials (60000001 is "Fighter Tactics Trial: Break Attack", 60000004 "Priest Tactics Trial: Purification", the names resolved through the quest list). [Tutorials and guides](../../../explanation/features/tutorials.md) explains how they open.

<!-- data-model:generated begin -->
The classes `rJobTutorialQuestList` holds its data in: 4 types with 2 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rJobTutorialQuestList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`nQuest::QUEST_ID`](../../data-classes/game-data-other/nQuest.QUEST_ID.md) | A quest id. | `MtObject` | 1 |
| `rJobTutorialQuestList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rJobTutorialQuestList::cQuestId` | One job tutorial quest: 14 in the file, as 60000001 "Fighter Tactics Trial: Break Attack" *(names: ddon-extractor's quest lookup)*. | `MtObject` | 1 |
| `rJobTutorialQuestList::cQuestId::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rJobTutorialQuestList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mJobTutorialList` | `rJobTutorialQuestList::QuestIdArray` | 32 | The 14 job tutorial quests. |

### Nested types

#### `rJobTutorialQuestList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rJobTutorialQuestList::cQuestId`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mQuestId` | `u32` |  | The quest id, 600000nn: the jobs' Tactics Trials (60000004 is "Priest Tactics Trial: Purification"). |

#### `rJobTutorialQuestList::cQuestId::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nQuest::QUEST_ID` | 1 | 16 | [`nQuest::QUEST_ID`](../../data-classes/game-data-other/nQuest.QUEST_ID.md) |

### Readers

- `cCycleQuestManagerBase::getCycleContentsPeriodFromQuestId` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getMainTaskQuestId` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getQuestId` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getQuestTask` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::registMainTask` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestSubCategoryManager::getQuestId` (`recompilation/src/DD_ONLINE/prog/cCycleQuestSubCategoryManager.cpp`)
- `cCycleQuestSubCategoryManager::registMainTask` (`recompilation/src/DD_ONLINE/prog/cCycleQuestSubCategoryManager.cpp`)
- `cEndContentsManager::getDistEndContentsQuestId` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cEndContentsManager::getMainTaskQuestId` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cEndContentsManager::registMainTask` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cEndContentsManager::setPlayStartQuestId` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cFSMBase::stateUpdateMainQuestFlagOn` (`recompilation/src/DD_ONLINE/prog/cFSMBase.cpp`)
- `cGroupParam::isQuestLayoutFlag` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cLightQuestManager::addLightQuestInfo` (`recompilation/src/DD_ONLINE/prog/cLightQuestManager.cpp`)
- `cLightQuestManager::getLightQuestInfo` (`recompilation/src/DD_ONLINE/prog/cLightQuestManager.cpp`)
- `cQuestManagerBase::getQuestTask` (`recompilation/src/DD_ONLINE/prog/cQuestManagerBase.cpp`)
- `cQuestManagerBase::newInstanceTask` (`recompilation/src/DD_ONLINE/prog/cQuestManagerBase.cpp`)
- `cQuestManagerBase::registTask` (`recompilation/src/DD_ONLINE/prog/cQuestManagerBase.cpp`)
- `cQuestMarkerManager::cMarkerTask::getTargetQuestId` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::hasMarkerNpc` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::loadQuestSetMarker` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::releaseQuestSetMarker` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestResourceLoadManager::addQuestId` (`recompilation/src/DD_ONLINE/prog/cQuestResourceLoadManager.cpp`)
- `cQuestResourceLoadManager::cLoadTask::addQuestId` (`recompilation/src/DD_ONLINE/prog/cQuestResourceLoadManager.cpp`)
- `cQuestResourceManager::cQuestResource::init` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- and 81 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 14 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 14 | 14 | 14 | 14 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/quest/*.jtq` | 1 | 14 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `QuestId` |  | 14 | 14 | `60000001` (Fighter Tactics Trial: Break Attack) | `60200050` (Spirit Lancer Tactics Trial: A Spirit Lance) | `60000001` (Fighter Tactics Trial: Break Attack) (1), `60000003` (Fighter Tactics Trial: A Stubborn Shield) (1), `60000004` (Priest Tactics Trial: Purification) (1) |
| `QuestName.En` |  | 14 | 14 |  |  | `"Alchemist Tactics Trial: Alchemy"` (1), `"Element Archer Tactics Trial: A Magick B…"` (1), `"Fighter Tactics Trial: A Stubborn Shield"` (1) |
| `QuestName.Jp` |  | 14 | 14 |  |  | `"Alchemist Tactics Trial: Alchemy"` (1), `"Element Archer Tactics Trial: A Magick B…"` (1), `"Fighter Tactics Trial: A Stubborn Shield"` (1) |

The names come from the game's message files (`q60000001_00.gmd`, `q60000003_00.gmd`, `q60000004_00.gmd`, `q60200050_00.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `QuestId` | 14 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/quest/jobTutorialQuestList.jtq`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/quest/jobTutorialQuestList.jtq` | 66 | `game_common/quest` |
| `game_common.arc:quest\jobTutorialQuestList` | 56 packed, 66 unpacked | `.` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/quest/jobTutorialQuestList.jtq.json`](/client/02030004-v2/game_common/quest/jobTutorialQuestList.jtq.json).
