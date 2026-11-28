---
status: reconstructed
---

# rCycleQuestInfo

The cycle (recurring) content the quest board lists: per cycle and sub-cycle its name and info messages, the gathering NPC, stage and start position, and a list of situations with their name, state and detail messages *(inferred from the members and the folder `cycle_quest`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cqi` |
| Version | 2: `u32` at 0x4 after the magic `CQI\0` (0x495143); 2 in the one file |
| DTI id | `0x278f97c6` |
| Base chain | `rCycleQuestInfo : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCycleQuestInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rCycleQuestInfo::load` (0x65a400) reads the magic and the version (either wrong returns false), then `mCycleQuestInfo` (0x70) with `nDDOIO::readMtArray`: a count and that many `cCycleQuestInfo`, each by its own `load`: `mCycleNo`, `mCycleSubNo`, `mContentNameIdx`, `mContentInfoIdx`, `mGatherInfoIdx`, `mSituationInfo` (a counted list of `cCycleQuestSituationInfo`: `mSituationNo` and its name, state and detail indexes), `mGatherNpcId`, `mGatherStageNo`, `mGatherStartPos`. `rCycleQuestInfo::save` (0x65a320) writes the magic, the version, the count and each entry's `save`.

## Sample values

`nativePC/rom/game_common/ui/00_param/cycle_quest/cycle_quest_info.cqi` (1,060 bytes): 10 records in the extractor's `CycleQuestInfoList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/ui/00_param/cycle_quest/cycle_quest_info.cqi` | 1,060 | `game_common/ui/00_param/cycle_quest` |
| `game_common.arc:ui\00_param\cycle_quest\cycle_quest_info` | 224 packed, 1,060 unpacked | `.` |

How quests use this class: [Quests](../../../explanation/features/quests.md).
