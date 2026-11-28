---
status: reconstructed
---

# rQuestMarkerInfo

Where quest markers go on a stage: the stage number and a list of markers, each a group number, a unique id and a position; per stage for set objects, NPCs and others (`_marker_om`, `_marker_npc`, `_marker_ect`) and per quest *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qmi` |
| Version | 1: `u32` at 0x4 after the magic `QMI\0` (0x494d51); 1 in 64 of 64 sampled files |
| DTI id | `0x4a93202c` |
| Base chain | `rQuestMarkerInfo : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestMarkerInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1,086 loose; 1,086 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1,086 of 1,086 |
| Save | own 1,086 of 1,086 |
| Status | whole |

## Inner workings

`rQuestMarkerInfo::load` (0x6e26a0) reads the magic and the version (either wrong returns false), then `mStageNo` (0x70, `u32`) and `mInfoList` (0x78) with `nDDOIO::readMtArray`: a count and that many `cInfo` by their own `load` (`mGroupNo`, `mUniqueId`, `mPos` as an `MtVector3`). `rQuestMarkerInfo::save` (0x6e2760, a recorded body) writes the magic, 1, the stage number, the count and each entry's `save`.

## Sample values

`nativePC/rom/marker/st0100_marker/scr/st0100/etc/st0100_marker_ect.qmi` (9,876 bytes): 493 records in the extractor's `InfoList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `GroupNo` | `Pos` | `UniqueId` |
| --- | --- | --- |
| 0 | {X: -143808, Y: 1137.41, Z: -111713} | 0 |
| 1 | {X: -139582, Y: 2008.04, Z: -105188} | 0 |
| 2 | {X: -132744, Y: 1346.81, Z: -99041.6} | 0 |
| 3 | {X: -142539, Y: 1688.23, Z: -102815} | 0 |
| 4 | {X: -125171, Y: 1273.85, Z: -91821.3} | 0 |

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

How quests use this class: [Quests](../../../explanation/features/quests.md).
