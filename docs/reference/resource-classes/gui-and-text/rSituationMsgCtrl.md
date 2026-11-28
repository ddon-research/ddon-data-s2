---
status: reconstructed
---

# rSituationMsgCtrl

When an NPC's or pawn's message groups apply: per group serial, the quest that starts the window and the quest that ends it, each with a flag for whether its start or its end counts; one file per NPC and per pawn talk set *(inferred from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.smc` |
| Version | 2: `u32` at 0x4 after the magic `SMC\0` (0x434d53); 2 in 64 of 64 sampled files |
| DTI id | `0x11349ea6` |
| Base chain | `rSituationMsgCtrl : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSituationMsgCtrl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 577 loose; 577 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 577 of 577 |
| Save | own 577 of 577 |
| Status | whole |

## Inner workings

`rSituationMsgCtrl::load` (0x6bc2a0) reads the magic and the version (either wrong returns false), then `mArray` (0x70) with `nDDOIO::readMtArray`: a count and that many `cSituationData` (`mGroupSerial`, `mStartQuestId`, `mIsStartQuestIdStart`, `mEndQuestId`, `mIsEndQuestIdStart`). `rSituationMsgCtrl::save` (0x6bc350) writes the magic, the version and the array with `nDDOIO::writeMtArray`. The group serials name groups of the [rMsgSet](rMsgSet.md) beside it *(inferred from the shared folders and names)*.

## Sample values

`nativePC/rom/clankyoten/ui/00_message/pawn/clan/ppm001.smc` (264 bytes): 18 records in the extractor's `SituationMsgCtrl` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `EndQuestId` | `GroupSerial` | `IsEndQuestIdStart` | `IsStartQuestIdStart` | `StartQuestId` |
| --- | --- | --- | --- | --- |
| 0 | 19911 | false | false | 0 |
| 0 | 19912 | false | false | 0 |
| 0 | 19913 | false | false | 0 |
| 0 | 19914 | false | false | 0 |
| 0 | 19915 | false | false | 0 |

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

How NPCs use this class: [NPCs and dialogue](../../../explanation/features/npcs.md#the-resources).
