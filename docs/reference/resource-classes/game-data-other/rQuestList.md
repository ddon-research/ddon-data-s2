---
status: reconstructed
---

# rQuestList

A [quest](../../glossary.md#quest)'s placements on one [stage](../../glossary.md#stage): per stage, groups of quest sets, each set a unit, its set information, kind, object id, the quest and layout it belongs to and whether it is shown, with conditions for appearing and being erased; one file per quest and stage (`qNNNNNNNN_stNNNN`) *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qst` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 117 (`DATA_VERSION`, whose value [DWARF](../../glossary.md#dwarf) does not give); `u16` at 0x6 is 117 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x7284daf5` |
| [Base chain](../../glossary.md#base-chain) | `rQuestList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 479 loose; 479 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 479 of 479 |
| Save | own 476 of 479; derived 479 of 479 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rQuestList::load` (0x6b7c60) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, DATA_VERSION, this, MODE_STATE)`; `rQuestList::save` (0x6b7cf0) is its mirror, `serializeBinary(out, DATA_VERSION, this, MODE_STATE, nullptr)`. The properties fill `mbNoDelete` (0x70) and `mQuestStage` (0x78): `cQuestStage` (`mStageNo`, `mQuestGrp`), `cQuestGroup` (`mQusetSet`, `mComment`, `mGroupNo`, `mCondition`, `mEraseCondition`) and `cQuestSet` (`mpUnit`, `mpSetInfo`, `mSetID`, `mKind`, `mUnitNo`, `mOmID`, `mComment`, `mQuestId`, `mLayoutId`, `mIsDisp`). The set information can name an FSM by path, which is how quest NPCs get their [rAIFSM](../ai-and-fsm/rAIFSM.md) *(inferred from the paths, `quest\<id>\npc\nNNNN`)*.

## Sample values

`nativePC/rom/quest/q00000001/quest/00000001/q00000001_st0101.qst` (2,144 bytes): 1 record in the extractor's `QuestStageList` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `QuestGrp` | [2 entries] |
| `StageName` | {En: "Battlefield outside Gritten Fort", Jp: "Battlefield outside Gritten Fort"} |
| `StageNo` | 101 |

## Data model

A quest's placements: for each stage it uses, the groups of units the quest puts there, each `cQuestSet` holding a set-info of any kind, the same classes a [stage layout](../../../explanation/resources/stage-layouts.md) uses. In `q00000001_st0101.qst`, quest 1 places Leo (NPC 5) in stage 101 with the FSM script `quest\00000001\npc\n0005`; a group shows and disappears on its conditions. [Quests](../../../explanation/features/quests.md) explains the rest.

<!-- data-model:generated begin -->
The classes `rQuestList` holds its data in, from the DWARF layout records: 6 types with 22 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rQuestList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rQuestList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rQuestList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mbNoDelete` | `bool` |  | The list stays loaded. *(inferred: the name)* |
| 0x78 | `mQuestStage` | `MtTypedArray<cQuestStage>` | 32 | The stages the quest places units in: `q00000001_st0101.qst` holds stage 101 with two groups. |

### Nested types

#### `rQuestList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cQuestGroup` | 5 | 64 | [`cQuestGroup`](../../data-classes/game-data-other/cQuestGroup.md) |
| `cQuestSet` | 10 | 64 | [`cQuestSet`](../../data-classes/game-data-other/cQuestSet.md) |
| `cQuestStage` | 2 | 48 | [`cQuestStage`](../../data-classes/game-data-other/cQuestStage.md) |
| `cSetInfo` | 0 | 8 | [`cSetInfo`](../../data-classes/layout/cSetInfo.md) |
| `nLayout::stLayoutID` | 5 | 4 | [`nLayout::stLayoutID`](../../data-classes/shared/nLayout.stLayoutID.md) |

### Readers

- `cGroupParam::searchLayoutID` (`shared/rLayoutGroupParam.cpp`)
- `cQuestGroup::MyDTI::newInstance` (`rQuestList/rQuestList.cpp`)
- `cQuestSet::MyDTI::newInstance` (`rQuestList/rQuestList.cpp`)
- `cQuestStage::MyDTI::newInstance` (`rQuestList/rQuestList.cpp`)
- `cQuestTask::cLayoutFlagInfo::cSetInfo::~cSetInfo` (`shared/cQuestTask.cpp`)
- `cQuestUnitGroup::createNpc` (`shared/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::createOm` (`shared/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::updateNpc` (`shared/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::updateOm` (`shared/cQuestUnitManager.cpp`)
- `cQuestUnitManager::cQuestUnitManager` (`shared/cQuestUnitManager.cpp`)
- `cQuestUnitManager::init` (`shared/cQuestUnitManager.cpp`)
- `cSetInfoCharacter::copy` (`rLayout/cSetInfoCharacter.cpp`)
- `cSetInfoCoord::copy` (`shared/cSetInfoCoord.cpp`)
- `cSetInfoEnemy::copy` (`rLayout/cSetInfoEnemy.cpp`)
- `cSetInfoGeneralPoint::copy` (`rLayout/cSetInfoGeneralPoint.cpp`)
- `cSetInfoNpc::copy` (`rLayout/cSetInfoNpc.cpp`)
- `cSetInfoOm::copy` (`shared/cSetInfoOm.cpp`)
- `cSetInfoOmBadStatus::copy` (`shared/cSetInfoOm.cpp`)
- `cSetInfoOmBlock::copy` (`shared/cSetInfoOm.cpp`)
- `cSetInfoOmBoard::copy` (`shared/cSetInfoOm.cpp`)
- `cSetInfoOmBowlOfLife::copy` (`shared/cSetInfoOm.cpp`)
- `cSetInfoOmBreakTarget::copy` (`shared/cSetInfoOm.cpp`)
- `cSetInfoOmCtrl::copy` (`shared/cSetInfoOm.cpp`)
- `cSetInfoOmDoor::copy` (`shared/cSetInfoOm.cpp`)
- `cSetInfoOmElfSW::copy` (`shared/cSetInfoOm.cpp`)
- and 31 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rAIFSM](../ai-and-fsm/rAIFSM.md) | path: 12 references in 7 of 24 sampled files (for example `quest\00000001\npc\n0005`) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 479 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 54 in 11 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 173 in `lng_jpn.lrc` |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)); paths inside are game paths without [extension](../../glossary.md#extension), backslash-separated.

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/quest/q00000001/quest/00000001/q00000001_st0101.qst` | 2,144 | `quest/q00000001/quest/00000001` |
| `nativePC/rom/quest/q60000006/quest/60000006/q60000006_st0100.qst` | 1,815 | `quest/q60000006/quest/60000006` |
| `quest/q00000001.arc:quest\00000001\q00000001_st0101` | 752 packed, 2,144 unpacked | `quest` |

How quests use this class: [Quests](../../../explanation/features/quests.md).
