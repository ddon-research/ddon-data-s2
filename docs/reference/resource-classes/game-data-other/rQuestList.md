---
status: reconstructed
---

# rQuestList

A quest's placements on one stage: per stage, groups of quest sets, each set a unit, its set information, kind, object id, the quest and layout it belongs to and whether it is shown, with conditions for appearing and being erased; one file per quest and stage (`qNNNNNNNN_stNNNN`) *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qst` |
| Version | XFS 15, minor version 117 (`DATA_VERSION`, whose value DWARF does not give); `u16` at 0x6 is 117 in 64 of 64 sampled files |
| DTI id | `0x7284daf5` |
| Base chain | `rQuestList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 479 loose; 479 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 479 of 479 |
| Save | own 476 of 479; derived 479 of 479 |
| Status | whole |

## Inner workings

`rQuestList::load` (0x6b7c60) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, DATA_VERSION, this, MODE_STATE)`; `rQuestList::save` (0x6b7cf0) is its mirror, `serializeBinary(out, DATA_VERSION, this, MODE_STATE, nullptr)`. The properties fill `mbNoDelete` (0x70) and `mQuestStage` (0x78): `cQuestStage` (`mStageNo`, `mQuestGrp`), `cQuestGroup` (`mQusetSet`, `mComment`, `mGroupNo`, `mCondition`, `mEraseCondition`) and `cQuestSet` (`mpUnit`, `mpSetInfo`, `mSetID`, `mKind`, `mUnitNo`, `mOmID`, `mComment`, `mQuestId`, `mLayoutId`, `mIsDisp`). The set information can name an FSM by path, which is how quest NPCs get their [rAIFSM](../ai-and-fsm/rAIFSM.md) *(inferred from the paths, `quest\<id>\npc\nNNNN`)*.

## Sample values

`nativePC/rom/quest/q00000001/quest/00000001/q00000001_st0101.qst` (2,144 bytes): 1 record in the extractor's `QuestStageList` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `QuestGrp` | [2 entries] |
| `StageName` | {En: "Battlefield outside Gritten Fort", Jp: "Battlefield outside Gritten Fort"} |
| `StageNo` | 101 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rAIFSM](../ai-and-fsm/rAIFSM.md) | path: 12 references in 7 of 24 sampled files (for example `quest\00000001\npc\n0005`) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 479 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 54 in 11 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 173 in `lng_jpn.lrc` |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)); paths inside are game paths without extension, backslash-separated.

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/quest/q00000001/quest/00000001/q00000001_st0101.qst` | 2,144 | `quest/q00000001/quest/00000001` |
| `nativePC/rom/quest/q60000006/quest/60000006/q60000006_st0100.qst` | 1,815 | `quest/q60000006/quest/60000006` |
| `quest/q00000001.arc:quest\00000001\q00000001_st0101` | 752 packed, 2,144 unpacked | `quest` |

How quests use this class: [Quests](../../../explanation/features/quests.md).
