---
status: reconstructed
---

# rTutorialQuestGroup

Groups of tutorial [quests](../../glossary.md#quest): per group its id and the quest ids it holds *([inferred](../../glossary.md#inferred) from the members and the file name `tutorialQuestGroup`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tqg` |
| Version | 1: `u16` at 0x4 after the magic `TQG\0` (0x475154) |
| [DTI](../../glossary.md#dti) id | `0x03576e7e` |
| [Base chain](../../glossary.md#base-chain) | `rTutorialQuestGroup : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rTutorialQuestGroup.h`](/recompilation/src/DD_ONLINE/prog/rTutorialQuestGroup.h) |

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

`rTutorialQuestGroup::load` (0x70f350, a [rendered body](../../glossary.md#rendered-body)) reads the magic as a `u32` and the version as a `u16` (either wrong returns false), then `mGroups` (0x70, `MtTypedArray<cGroup>`) with `nDDOIO::readMtArray`. Each `cGroup` has its own `load` and `save` ([vtable slots](../../glossary.md#vtable-slot) 7 and 6, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches) and holds `mQuestIds` (0x8, `MtTypedArray<cQuestId>`) and `mGroupId` (0x28, `u32`); each `cQuestId` holds `mId` (0x8, `u32`). `rTutorialQuestGroup::save` (0x70f270, a [recorded body](../../glossary.md#recorded-body)) writes the magic, the `u16` 1, the group count and each group's `save`.

## Sample values

`nativePC/rom/game_common/quest/tutorialQuestGroup.tqg` (70 bytes): 2 records in the extractor's `TutorialQuestGroupList` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `GroupId` | `QuestIdArray` |
| --- | --- |
| 1 | [10 entries] |
| 2 | [1 entries] |

## Data model

Groups of tutorial quests: two groups, the first with 10 Tactics Trials (60000001 "Fighter Tactics Trial: Break Attack", 60000017 "Priest Tactics Trial: Break Attack", …).

<!-- data-model:generated begin -->
The classes `rTutorialQuestGroup` holds its data in: 5 types with 3 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rTutorialQuestGroup.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rTutorialQuestGroup::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rTutorialQuestGroup::cGroup` | A group of tutorial quests: 2 in the file, group 1 with 10 Tactics Trials. | `MtObject` | 2 |
| `rTutorialQuestGroup::cGroup::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rTutorialQuestGroup::cGroup::cQuestId` | A quest of the group. | `MtObject` | 1 |
| `rTutorialQuestGroup::cGroup::cQuestId::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rTutorialQuestGroup`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mGroups` | `rTutorialQuestGroup::GroupArray` | 32 | The groups. |

### Nested types

#### `rTutorialQuestGroup::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTutorialQuestGroup::cGroup`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mQuestIds` | `rTutorialQuestGroup::cGroup::QuestIdArray` | 32 | The group's quests (10 in group 1, 1 in group 2). |
| 0x28 | `mGroupId` | `u32` |  | The group's id, 1 and 2. |

#### `rTutorialQuestGroup::cGroup::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTutorialQuestGroup::cGroup::cQuestId`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | A quest id: 60000001 "Fighter Tactics Trial: Break Attack", 60000017 "Priest Tactics Trial: Break Attack" *(names: ddon-extractor)*. |

#### `rTutorialQuestGroup::cGroup::cQuestId::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cQuestResourceManager::getTutorialQuestGroup` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::initGame` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `sQuestManagerExt::isClearedTutorialQuestGroup` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 2 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 2 | 2 | 2 | 2 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/quest/*.tqg` | 1 | 2 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `GroupId` |  | 2 | 2 | `1` | `2` | `1` (1), `2` (1) |
| `QuestIdArray[].QuestId` |  | 11 | 11 | `60000001` | `60200050` | `60000001` (1), `60000005` (1), `60000008` (1) |
| `QuestIdArray[].QuestName.En` |  | 11 | 11 |  |  | `"Alchemist Tactics Trial: Alchemy"` (1), `"Crafted Token of the Heart"` (1), `"Element Archer Tactics Trial: A Magick B…"` (1) |
| `QuestIdArray[].QuestName.Jp` |  | 11 | 11 |  |  | `"Alchemist Tactics Trial: Alchemy"` (1), `"Crafted Token of the Heart"` (1), `"Element Archer Tactics Trial: A Magick B…"` (1) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `QuestId` | 11 |
| `TutorialQuestGroup` | 2 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/quest/tutorialQuestGroup.tqg`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/quest/tutorialQuestGroup.tqg` | 70 | `game_common/quest` |
| `game_common.arc:quest\tutorialQuestGroup` | 56 packed, 70 unpacked | `.` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/quest/tutorialQuestGroup.tqg.json`](/client/02030004-v2/game_common/quest/tutorialQuestGroup.tqg.json).
