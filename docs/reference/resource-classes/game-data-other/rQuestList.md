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
| Header | [`recompilation/src/DD_ONLINE/prog/rQuestList.h`](/recompilation/src/DD_ONLINE/prog/rQuestList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 479 loose; 479 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 479 of 479 files |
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
The classes `rQuestList` holds its data in: 6 types with 22 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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
| `cSetInfo` | 0 | 8 | [`cSetInfo`](../../data-classes/stage-and-map/cSetInfo.md) |
| `nLayout::stLayoutID` | 5 | 4 | [`nLayout::stLayoutID`](../../data-classes/shared/nLayout.stLayoutID.md) |

### Readers

- `cCamImpBase::calcTargetPos` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamImpBase::getCameraTarget` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamImpLock::calcTargetPos` (`recompilation/src/DD_ONLINE/prog/cCameraGameLock.cpp`)
- `cEnemyThinkName::cEnemyThink::checkActiveEnemyCountL` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cEnemyThinkName::cEnemyThink::checkActiveEnemyCountS` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cEnemyThinkName::cEnemyThink::checkReminderCount` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cFSMCamEv::stateUpdateStartQuake` (`recompilation/src/DD_ONLINE/prog/cFSMCamEv.cpp`)
- `cFSMOrder::stateUpdateChangeBattleThink` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cFSMOrder::stateUpdateSetEffect` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cFSMOrder::stateUpdateStartQuake` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cGroupParam::searchLayoutID` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cLayoutSetGeneralPoint::setLayoutUnit` (`recompilation/src/DD_ONLINE/prog/cLayoutSetGeneralPoint.cpp`)
- `cOmControl::InputLot::InputLot` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cQuestTask::cLayoutFlagInfo::cLayoutFlagInfo` (`recompilation/src/DD_ONLINE/prog/cQuestTask.cpp`)
- `cQuestTask::cLayoutFlagInfo::cSetInfo::~cSetInfo` (`recompilation/src/DD_ONLINE/prog/cQuestTask.cpp`)
- `cQuestTask::cQuestProcess::checkEmHpLess` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cQuestTask::cQuestProcess::checkEmHpNotLess` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cQuestUnitGroup::createNpc` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::createOm` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::move` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::updateNpc` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::updateOm` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitManager::cQuestUnitManager` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitManager::init` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cSetInfoCharacter::copy` (`recompilation/src/DD_ONLINE/prog/cSetInfoCharacter.cpp`)
- and 50 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 479 records in 479 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 479 | 479 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/quest/q#/quest/#/*.qst` | 479 | 479 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `QuestGrp[].Comment` |  | 1,201 | 436 |  |  | `""` (487), `"OM"` (59), `"OMー証"` (14) |
| `QuestGrp[].Condition` |  | 1,201 | 1,006 | `0` | `5420` | `0` (20), `1104` (8), `1098` (5) |
| `QuestGrp[].EraseCondition` |  | 1,201 | 726 | `0` | `5420` | `0` (330), `1104` (8), `1098` (5) |
| `QuestGrp[].GroupNo` |  | 1,201 | 16 | `0` | `15` | `1` (397), `2` (192), `0` (125) |
| `QuestGrp[].QuestSet[].Comment` |  | 1,517 | 97 |  |  | `"Npc"` (537), `"クエスト指定メッセージOM"` (330), `"お一人様用ワープ"` (96) |
| `QuestGrp[].QuestSet[].Kind` |  | 1,517 | 2 | `3` | `5` | `3` (780), `5` (737) |
| `QuestGrp[].QuestSet[].OmID` |  | 1,517 | 70 | `0` | `610000` | `0` (758), `522570` (330), `522157` (96) |
| `QuestGrp[].QuestSet[].SetInfo.ClothType` |  | 737 | 2 | `0` | `1` | `0` (685), `1` (52) |
| `QuestGrp[].QuestSet[].SetInfo.DefNPCMotCategory` |  | 737 | 6 | `0` | `6` | `0` (519), `4` (158), `1` (51) |
| `QuestGrp[].QuestSet[].SetInfo.DefNPCMotNo` |  | 737 | 48 | `-1` | `120` | `-1` (522), `49` (27), `46` (26) |
| `QuestGrp[].QuestSet[].SetInfo.DisableLedgerFinger` |  | 737 | 1 |  |  | `false` (737) |
| `QuestGrp[].QuestSet[].SetInfo.DisableScrAdj` |  | 737 | 2 |  |  | `false` (725), `true` (12) |
| `QuestGrp[].QuestSet[].SetInfo.DisableTouchAction` |  | 737 | 2 |  |  | `false` (731), `true` (6) |
| `QuestGrp[].QuestSet[].SetInfo.DispElseQuestTalk` |  | 737 | 2 |  |  | `false` (625), `true` (112) |
| `QuestGrp[].QuestSet[].SetInfo.FsmResource.Fsmname` |  | 737 | 226 |  |  | `""` (503), `"quest\00000014\npc\n0504"` (3), `"quest\00020130\npc\n0020"` (3) |
| `QuestGrp[].QuestSet[].SetInfo.FsmResource.Fsmtype` |  | 737 | 1 | `0` | `0` | `0` (737) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Angle.X` |  | 737 | 14 | `-1.110335` | `1.353329` | `-0.0` (595), `0.0` (130), `-0.004354` (1) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Angle.Y` |  | 737 | 609 | `-3.141593` | `3.141593` | `0.0` (65), `-3.141593` (9), `-1.570796` (8) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Angle.Z` |  | 737 | 10 | `-0.238002` | `3.141593` | `0.0` (727), `3.141593` (2), `-0.017698` (1) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.AreaHitNo` |  | 737 | 1 | `-1` | `-1` | `-1` (737) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Name` |  | 737 | 2 |  |  | `""` (597), `"Npc"` (140) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Position.X` |  | 737 | 667 | `-261864.9` | `103353.99` | `324.77448` (9), `-1996.47` (6), `797.5083` (6) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Position.Y` |  | 737 | 482 | `-4530.759` | `37831.883` | `9166.5` (54), `9165.0` (38), `1.47292` (16) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Position.Z` |  | 737 | 667 | `-348165.62` | `180670.66` | `-1199.8785` (9), `-1303.9055` (6), `-267.15128` (6) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Scale.X` |  | 737 | 1 | `1.0` | `1.0` | `1.0` (737) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Scale.Y` |  | 737 | 1 | `1.0` | `1.0` | `1.0` (737) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Scale.Z` |  | 737 | 1 | `1.0` | `1.0` | `1.0` (737) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.UnitID` |  | 737 | 2 | `-1` | `0` | `-1` (597), `0` (140) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCharacter.Version` |  | 737 | 4 | `0` | `513` | `0` (729), `257` (6), `256` (1) |
| `QuestGrp[].QuestSet[].SetInfo.IsAttand` |  | 737 | 1 |  |  | `false` (737) |
| `QuestGrp[].QuestSet[].SetInfo.IsCommunicate` |  | 737 | 1 |  |  | `false` (737) |
| `QuestGrp[].QuestSet[].SetInfo.IsForceListTalk` |  | 737 | 2 |  |  | `false` (731), `true` (6) |
| `QuestGrp[].QuestSet[].SetInfo.JobLv` |  | 737 | 13 | `0` | `80` | `0` (624), `10` (36), `40` (16) |
| `QuestGrp[].QuestSet[].SetInfo.Lantern` |  | 737 | 3 | `0` | `3` | `0` (706), `3` (28), `2` (3) |
| `QuestGrp[].QuestSet[].SetInfo.NpcId` |  | 737 | 137 | `2` | `4954` | `13` (67), `21` (63), `20` (61) |
| `QuestGrp[].QuestSet[].SetInfo.NpcName.En` |  | 737 | 118 |  |  | `"Lise"` (69), `"Elliot"` (65), `"Gurdolin"` (63) |
| `QuestGrp[].QuestSet[].SetInfo.NpcName.Jp` |  | 737 | 118 |  |  | `"Lise"` (69), `"Elliot"` (65), `"Gurdolin"` (63) |
| `QuestGrp[].QuestSet[].SetInfo.ThinkIndex` |  | 737 | 40 | `0` | `1080` | `0` (577), `109` (23), `106` (14) |
| `QuestGrp[].QuestSet[].UnitNo` |  | 1,517 | 16 | `0` | `15` | `1` (832), `0` (288), `2` (184) |
| `StageName.En` |  | 477 | 132 |  |  | `"Lestania"` (93), `"Audience Chamber"` (51), `"Elan Water Grove"` (20) |
| `StageName.Jp` |  | 477 | 132 |  |  | `"Lestania"` (93), `"Audience Chamber"` (51), `"Elan Water Grove"` (20) |
| `StageNo` |  | 479 | 142 | `0` | `952` | `100` (93), `201` (51), `121` (20) |
| `QuestGrp` |  | 17 | 1 |  |  | `[]` (17) |
| `QuestGrp[].QuestSet[].SetInfo.AreaMasterNo` |  | 189 | 1 | `0` | `0` | `0` (189) |
| `QuestGrp[].QuestSet[].SetInfo.AreaReleaseNo` |  | 189 | 1 | `0` | `0` | `0` (189) |
| `QuestGrp[].QuestSet[].SetInfo.AreaReleaseOFF` |  | 189 | 1 |  |  | `false` (189) |
| `QuestGrp[].QuestSet[].SetInfo.AreaReleaseON` |  | 189 | 1 |  |  | `false` (189) |
| `QuestGrp[].QuestSet[].SetInfo.BreakGroup` |  | 189 | 1 | `0` | `0` | `0` (189) |
| `QuestGrp[].QuestSet[].SetInfo.BreakID` |  | 189 | 1 | `0` | `0` | `0` (189) |
| `QuestGrp[].QuestSet[].SetInfo.BreakKind` |  | 189 | 1 | `3` | `3` | `3` (189) |
| `QuestGrp[].QuestSet[].SetInfo.DisableEffect` |  | 189 | 2 |  |  | `false` (188), `true` (1) |
| `QuestGrp[].QuestSet[].SetInfo.DisableOnlyEffect` |  | 189 | 1 |  |  | `false` (189) |
| `QuestGrp[].QuestSet[].SetInfo.EnableSyncLight` |  | 189 | 1 |  |  | `false` (189) |
| `QuestGrp[].QuestSet[].SetInfo.EnableZone` |  | 189 | 2 |  |  | `true` (154), `false` (35) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCoord.Angle.X` |  | 189 | 12 | `-0.20944` | `1.5643` | `0.0` (94), `-0.0` (83), `-0.004372` (2) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCoord.Angle.Y` |  | 189 | 83 | `-3.141593` | `3.141592` | `0.0` (79), `-1.570796` (15), `-3.141593` (6) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCoord.Angle.Z` |  | 189 | 9 | `-1.075876` | `0.063756` | `0.0` (181), `-0.034886` (1), `-0.122162` (1) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCoord.AreaHitNo` |  | 189 | 1 | `-1` | `-1` | `-1` (189) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCoord.Name` |  | 189 | 24 |  |  | `""` (141), `"om510381"` (5), `"om522542"` (5) |
| `QuestGrp[].QuestSet[].SetInfo.InfoCoord.Position.X` |  | 189 | 152 | `-222820.2` | `38108.715` | `0.0` (9), `-11.854336` (3), `-5543.2266` (3) |

And 135 fields more.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `FSMRelate` | 737 |
| `QuestGroup` | 1,201 |
| `QuestSet` | 1,517 |
| `QuestSetInfoCoord` | 1,517 |
| `QuestSetInfoNpc` | 737 |
| `QuestSetInfoOm` | 780 |
| `QuestSetInfoOmBadStatus` | 31 |
| `QuestSetInfoOmBowlOfLife` | 3 |
| `QuestSetInfoOmBreakTarget` | 19 |
| `QuestSetInfoOmCtrl` | 4 |
| `QuestSetInfoOmCtrlLinkParam` | 16 |
| `QuestSetInfoOmDoor` | 25 |
| `QuestSetInfoOmHakuryuu` | 4 |
| `QuestSetInfoOmHeal` | 6 |
| `QuestSetInfoOmLever` | 4 |
| `QuestSetInfoOmRange` | 4 |
| `QuestSetInfoOmText` | 330 |
| `QuestSetInfoOmTreasureBox` | 1 |
| `QuestSetInfoOmWall` | 3 |
| `QuestSetInfoOmWarp` | 157 |
| `QuestStage` | 479 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/quest/q00000001/quest/00000001/q00000001_st0101.qst`.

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

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/quest/q00000001/quest/00000001/q00000001_st0101.qst.json`](/client/02030004-v2/quest/q00000001/quest/00000001/q00000001_st0101.qst.json).
