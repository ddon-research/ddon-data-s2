---
status: reconstructed
---

# rSituationMsgCtrl

When an NPC's or [pawn](../../glossary.md#pawn)'s message groups apply: per group serial, the [quest](../../glossary.md#quest) that starts the window and the quest that ends it, each with a flag for whether its start or its end counts; one file per NPC and per pawn talk set *([inferred](../../glossary.md#inferred) from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.smc` |
| Version | 2: `u32` at 0x4 after the magic `SMC\0` (0x434d53); 2 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x11349ea6` |
| [Base chain](../../glossary.md#base-chain) | `rSituationMsgCtrl : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSituationMsgCtrl.h`](/recompilation/src/DD_ONLINE/prog/rSituationMsgCtrl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 577 loose; 577 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 577 of 577 files |
| Save | own 577 of 577 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSituationMsgCtrl::load` (0x6bc2a0) reads the magic and the version (either wrong returns false), then `mArray` (0x70) with `nDDOIO::readMtArray`: a count and that many `cSituationData` (`mGroupSerial`, `mStartQuestId`, `mIsStartQuestIdStart`, `mEndQuestId`, `mIsEndQuestIdStart`). `rSituationMsgCtrl::save` (0x6bc350) writes the magic, the version and the array with `nDDOIO::writeMtArray`. The group serials name groups of the [rMsgSet](rMsgSet.md) beside it *(inferred from the shared folders and names)*.

## Sample values

`nativePC/rom/clankyoten/ui/00_message/pawn/clan/ppm001.smc` (264 bytes): 18 records in the extractor's `SituationMsgCtrl` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `EndQuestId` | `GroupSerial` | `IsEndQuestIdStart` | `IsStartQuestIdStart` | `StartQuestId` |
| --- | --- | --- | --- | --- |
| 0 | 19911 | false | false | 0 |
| 0 | 19912 | false | false | 0 |
| 0 | 19913 | false | false | 0 |
| 0 | 19914 | false | false | 0 |
| 0 | 19915 | false | false | 0 |

## Data model

When an NPC's talks are said: each entry names a talk of the NPC's `.mss` and the quests that open and close it, so an NPC says different things as the story moves on. 577 files, one per NPC talk set. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rSituationMsgCtrl` holds its data in: 3 types with 5 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSituationMsgCtrl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSituationMsgCtrl::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rSituationMsgCtrl::cSituationData` | When one talk may be said: the quests that open and close it. *(inferred)* | `MtObject` | 5 |
| `rSituationMsgCtrl::cSituationData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rSituationMsgCtrl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rSituationMsgCtrl::cSituationData>` | 32 | The talks' conditions. |

### Nested types

#### `rSituationMsgCtrl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSituationMsgCtrl::cSituationData`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGroupSerial` | `u32` |  | The talk, by `rMsgSet::cMsgGroup::mGroupSerial` in the `.mss` beside the file. *(inferred: the name and the paired file names)* |
| 0xc | `mStartQuestId` | `u32` |  | The quest from which the talk is said, 0 for always; a quest id whose name is `q<id>_00.gmd`'s first message. *(inferred)* |
| 0x10 | `mIsStartQuestIdStart` | `bool` |  | Whether the talk starts when that quest starts, rather than when it is cleared. *(inferred: the name)* |
| 0x14 | `mEndQuestId` | `u32` |  | The quest after which the talk is no longer said, 0 for never. *(inferred)* |
| 0x18 | `mIsEndQuestIdStart` | `bool` |  | Whether it ends when that quest starts, rather than when it is cleared. *(inferred: the name)* |

#### `rSituationMsgCtrl::cSituationData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpTalk::loadMsgData` (`recompilation/src/DD_ONLINE/prog/cpTalk.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 3,987 records in 577 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 577 | 3,987 | 1 | 5 | 68 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/npc/n#/ui/#_message/npc/base/*.smc` | 553 | 3,691 |
| `nativePC/rom/clankyoten/ui/#_message/pawn/clan/*.smc` | 16 | 184 |
| `nativePC/rom/npc/npc_common/ui/#_message/pawn/*.smc` | 8 | 112 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `EndQuestId` |  | 3,987 | 54 | `0` | `20250` | `0` (3,526), `20210` (21), `20170` (19) |
| `GroupSerial` |  | 3,987 | 3,987 | `8916` | `23166` | `10000` (1), `10001` (1), `10002` (1) |
| `IsEndQuestIdStart` |  | 3,987 | 2 |  |  | `false` (3,934), `true` (53) |
| `IsStartQuestIdStart` |  | 3,987 | 2 |  |  | `false` (3,945), `true` (42) |
| `StartQuestId` |  | 3,987 | 53 | `0` | `20240` (Reason and Bonds) | `0` (3,526), `20170` (The Village of Soldiers) (23), `20210` (The Spirit Land) (17) |
| `EndQuestName.En` |  | 461 | 53 |  |  | `"The Spirit Land"` (21), `"The Village of Soldiers"` (19), `"Be Forevermore, White Dragon"` (12) |
| `EndQuestName.Jp` |  | 461 | 53 |  |  | `"The Spirit Land"` (21), `"The Village of Soldiers"` (19), `"Be Forevermore, White Dragon"` (12) |
| `StartQuestName.En` |  | 461 | 52 |  |  | `"The Village of Soldiers"` (23), `"The Spirit Land"` (17), `"The Darkness of the Heart"` (13) |
| `StartQuestName.Jp` |  | 461 | 52 |  |  | `"The Village of Soldiers"` (23), `"The Spirit Land"` (17), `"The Darkness of the Heart"` (13) |

The names come from the game's message files (`q00020170_00.gmd`, `q00020210_00.gmd`, `q00020240_00.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `SituationData` | 3,987 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/clankyoten/ui/00_message/pawn/clan/ppm001.smc`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 577 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 50 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 451 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/clankyoten/ui/00_message/pawn/clan/ppm001.smc` | 264 | `clankyoten/ui/00_message/pawn/clan` |
| `nativePC/rom/npc/n1400/ui/00_message/npc/base/n1400.smc` | 68 | `npc/n1400/ui/00_message/npc/base` |
| `npc/n0001.arc:ui\00_message\npc\base\n0001` | 240 packed, 670 unpacked | `npc` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md#the-resources) and [Tutorials and guides](../../../explanation/features/tutorials.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/clankyoten/ui/00_message/pawn/clan/ppm001.smc.json`](/client/02030004-v2/clankyoten/ui/00_message/pawn/clan/ppm001.smc.json).
