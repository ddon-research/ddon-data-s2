# Quest numbers and their files

Every [quest](../glossary.md#quest) file of the [PC client](../glossary.md#pc-client)'s dump (build 02030004, [`client/02030004-v2/quest/`](/client/02030004-v2/quest/), one folder of JSON documents per quest archive), grouped by the leading digits of its quest number, with the evidence for what each group is. The quest number is the eight digits of an archive's name, `q%08d` (the format `cQuestResourceManager::cQuestResource::loadResource` and `init` pass to `MtString::format`); a quest's files are the entries of that archive.

!!! note "What is measured and what is inferred"
    The counts are measured over every file. The client code reads no meaning into the digits: no reconstructed body and no string of the [ELF](../glossary.md#elf) divides or compares a quest number by range, and the type a quest has in memory is the manager that holds it, which the server's list [packets](../glossary.md#packet) decide ([Quests](../../explanation/features/quests.md#types-and-categories)). So every meaning in the column *Group* below is *[inferred](../glossary.md#inferred)*, from the lists that name the quests, the text types their files carry, the classes their archives hold, and their names; each row gives its evidence.

Generated from the client's files (do not edit by hand), over 1,380 archives: 1,371 `q########` and 9 `qci_##_####`.

## What the leading digits mean

| Prefix | Archives | Group *(inferred)* | Evidence |
| --- | --- | --- | --- |
| `0000` | 30 | main quests, [season](../glossary.md#season) 1 (`QUEST_TYPE_MAIN`) | 29 in the quest history (`quest_history_001.qhd` lists only `00` numbers: 54 of 54); the only `QUEST_TYPE` values in the files, `SetQuestInfo` orders of quests 2 and 21, are `QUEST_TYPE_MAIN`; `00000001` is "Resolutions and Omens" |
| `0002` | 25 | main quests, season 2 (`QUEST_TYPE_MAIN`) | numbered in tens (`00020010` to `00020250`), all 25 in the history; "The Fate of Lestania" |
| `20aa` | 203 | world quests by region (`QUEST_TYPE_SET`) | 432 of the 433 `2` archives carry `QUEST_TEXT_TYPE_FIND_INFO` and `FIND_INFO_DETAIL`, the hint a discovered quest shows (no other group has them); the names pair "set quest" with "WQ": the packet `CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE` beside the member `sQuestManagerExt::mWQUnreleasedAreaList` and the refusal `RET_DIS_ORDER_CONDITION_TYPE_WQ_UNRELEASED_AREA`; the `aa` groups' names each name one region ("Beach Bandits", "Along the Faraway Sea" in `2001`); the fifth place splits each group in two, `0` (96) and `5` (107) |
| `2099`, `2100`, `2101` | 18, 100, 101 | world quests added later: `2101` names carry the tag `【2.2WQ】` ("2.2" world quest) and "Door of Treasures" | the same `FIND_INFO` texts; `2100`'s names start "High Difficulty:" or "Door of ..." |
| `2999` | 11 | test quests | named "クエスト検証用ID" ("quest verification ID") 1 to 9; no placement |
| `3020` | 40 | board quests of season 2 (light quests or the [clan](../glossary.md#clan) board) | only `NAME` and `ORDER` texts, like `40`; names such as "執務官からの依頼" ("a request from the officer") |
| `4000`, `4020` | 300, 198 | light quests, the quest board's (`QUEST_TYPE_LIGHT`) | only `NAME` and `ORDER` texts and no placement, as a board quest whose target the server gives (`CDataLightQuestList`); "Highway Security", "Area Order: Elan Demon Extermination", "＜ウィークリー＞" (weekly) |
| `5000`, `5010`, `5020` | 4, 11, 16 | end contents and time-attack trials (`QUEST_TYPE_END_CONTENTS`) | the only group with `QUEST_TEXT_TYPE_CONTENTS_DETAIL` (31 of 31); `5010` repeats `5000`'s names in steps of ten ("The Call of the Catacombs" at `50101000`, `50101010`, `50101020`), `5020` adds "・限界域" ("limit") variants |
| `6000` | 31 | tutorial quests: vocation trials, "Seeking the Master" (`QUEST_TYPE_TUTORIAL`) | 10 in `tutorialQuestGroup.tqg`, 13 in `jobTutorialQuestList.jtq` (all of both lists are `60` numbers), 17 open a tutorial guide (`tutorial_guide_list.tlt`'s `OpenQuestId`) |
| `6001` to `6012` | 2 or 3 each | region trials: `60rr` names one region per `rr` (01 Hidell Plains, 02 Breya Coast, ..., 12 Mergoda Ruins) | names "<region> Trial: ..." |
| `6020`, `6021` | 94, 32 | tutorial quests of season 2: partner [pawn](../glossary.md#pawn), skill augmentation, the new regions' trials | names; 1 in the tutorial group lists, 11 open a guide |
| `7000`, `7002` | 5, 4 | quests with placements and no text: world-setting quests *(QUEST_TYPE_WORLD_SETTING, `SV_QUEST_TYPE_WORLD_MANAGE`)* | 8 of 9 hold `rQuestList` files (10 or 11 [stages](../glossary.md#stage) each for `7000`) and none holds `rQuestTextData`: they place NPCs and objects but never show in a list |
| `8020` | 57 | pawn quests (`QUEST_TYPE_PAWN`) | every one of the 57, and no other archive, holds an `rPawnQuestTalk`; "ポーンクエスト-撮影50" ("pawn quest - photo 50") |
| `9000`, `9002` | 48, 18 | cycle contents: fort defence and raids (`QUEST_TYPE_CYCLE_01`, `CYCLE_04`) | the only group with `QUEST_TEXT_TYPE_GM_INFO` and `REWARD_NAME` (60 of 66); `900001xx` is "Battle for Gritten Fort" (fort defence, `CYCLE_CONTENTS_CATEGORY_FORT_DEFENSE`), `900204xx` a dragon; the sixth digit groups one contents and the last two number its stages |
| `qci_cc_ssss` | 9 | the cycle contents' info messages, by category and sub-category | the name is `qci_%02d_%04d` of (category, sub-category) (`cQuestContentResource::initContentCategory`); `01_1001` to `01_1004` are `CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_*`, `03_3002` to `03_3006` are `RAID_*`, and `03_3007` has no enumerator in this build |

The digit after the first is `0` for the first season's groups and `2` for most of the second's (`0002`, `3020`, `4020`, `5020`, `6020`, `7002`, `8020`, `9002`) *(inferred: the season 2 groups hold the season 2 names and regions; the PS4 ELF is build 02020005, the files 02030004)*.

## By the first digit

The columns: archives; the number range; archives holding an [rQuestList](../resource-classes/game-data-other/rQuestList.md) (placements), an [rAIFSM](../resource-classes/ai-and-fsm/rAIFSM.md), or only text (message packages, text data, conversations, pawn talk); and how many of each group's numbers appear in each list of `game_common/quest/` and the UI.

<!-- feature:quests-by-first-digit begin -->
| prefix | archives | ids | with rQuestList | with rAIFSM | text only | in QuestSequence | tutorial group | job tutorial | in history | opens a guide | FSM QuestType |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `0` | 55 | 00000001-00020250 | 52 | 35 | 3 | 52 | 0 | 0 | 54 | 25 | [0] |
| `2` | 433 | 20000000-29999999 | 138 | 14 | 294 | 165 | 0 | 0 | 0 | 0 |  |
| `3` | 40 | 30200001-30200040 | 0 | 0 | 40 | 0 | 0 | 0 | 0 | 0 |  |
| `4` | 498 | 40000001-40201048 | 0 | 0 | 498 | 0 | 0 | 0 | 0 | 0 |  |
| `5` | 31 | 50000001-50209000 | 2 | 1 | 29 | 2 | 0 | 0 | 0 | 4 |  |
| `6` | 182 | 60000001-60217004 | 85 | 66 | 97 | 85 | 11 | 14 | 0 | 35 |  |
| `7` | 9 | 70000001-70023001 | 8 | 3 | 1 | 8 | 0 | 0 | 0 | 0 |  |
| `8` | 57 | 80200000-80201050 | 0 | 0 | 57 | 0 | 0 | 0 | 0 | 0 |  |
| `9` | 66 | 90000100-90020403 | 9 | 10 | 47 | 9 | 0 | 0 | 0 | 10 |  |
<!-- feature:quests-by-first-digit end -->

## By the first four

The same columns, one row per four leading places of the number.

<!-- feature:quests-by-first-four begin -->
| prefix | archives | ids | with rQuestList | with rAIFSM | text only | in QuestSequence | tutorial group | job tutorial | in history | opens a guide | FSM QuestType |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `0000` | 30 | 00000001-00000030 | 28 | 18 | 2 | 28 | 0 | 0 | 29 | 15 | [0] |
| `0002` | 25 | 00020010-00020250 | 24 | 17 | 1 | 24 | 0 | 0 | 25 | 10 |  |
| `2000` | 29 | 20000000-20005013 | 13 | 0 | 16 | 21 | 0 | 0 | 0 | 0 |  |
| `2001` | 15 | 20010000-20015006 | 4 | 0 | 11 | 8 | 0 | 0 | 0 | 0 |  |
| `2002` | 23 | 20020000-20025010 | 11 | 0 | 12 | 13 | 0 | 0 | 0 | 0 |  |
| `2003` | 21 | 20030000-20035010 | 9 | 0 | 12 | 10 | 0 | 0 | 0 | 0 |  |
| `2004` | 19 | 20040000-20045008 | 9 | 0 | 10 | 12 | 0 | 0 | 0 | 0 |  |
| `2005` | 18 | 20050000-20055007 | 9 | 0 | 9 | 12 | 0 | 0 | 0 | 0 |  |
| `2006` | 10 | 20060000-20065005 | 4 | 0 | 6 | 5 | 0 | 0 | 0 | 0 |  |
| `2007` | 17 | 20070000-20075009 | 7 | 0 | 9 | 7 | 0 | 0 | 0 | 0 |  |
| `2008` | 19 | 20080000-20085010 | 6 | 0 | 13 | 8 | 0 | 0 | 0 | 0 |  |
| `2009` | 19 | 20090000-20095014 | 10 | 0 | 9 | 10 | 0 | 0 | 0 | 0 |  |
| `2010` | 13 | 20100000-20105008 | 4 | 0 | 9 | 4 | 0 | 0 | 0 | 0 |  |
| `2099` | 18 | 20990000-20995012 | 6 | 0 | 12 | 9 | 0 | 0 | 0 | 0 |  |
| `2100` | 100 | 21000000-21000099 | 17 | 0 | 83 | 17 | 0 | 0 | 0 | 0 |  |
| `2101` | 101 | 21013000-21017024 | 29 | 14 | 72 | 29 | 0 | 0 | 0 | 0 |  |
| `2999` | 11 | 29999989-29999999 | 0 | 0 | 11 | 0 | 0 | 0 | 0 | 0 |  |
| `3020` | 40 | 30200001-30200040 | 0 | 0 | 40 | 0 | 0 | 0 | 0 | 0 |  |
| `4000` | 300 | 40000001-40000300 | 0 | 0 | 300 | 0 | 0 | 0 | 0 | 0 |  |
| `4020` | 198 | 40200001-40201048 | 0 | 0 | 198 | 0 | 0 | 0 | 0 | 0 |  |
| `5000` | 4 | 50000001-50000004 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 |  |
| `5010` | 11 | 50101000-50105000 | 0 | 0 | 11 | 0 | 0 | 0 | 0 | 0 |  |
| `5020` | 16 | 50201000-50209000 | 2 | 1 | 14 | 2 | 0 | 0 | 0 | 4 |  |
| `6000` | 31 | 60000001-60000101 | 15 | 13 | 16 | 15 | 10 | 13 | 0 | 17 |  |
| `6001` | 2 | 60010001-60010002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 1 |  |
| `6002` | 3 | 60020001-60020003 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 2 |  |
| `6003` | 2 | 60030001-60030002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 2 |  |
| `6004` | 2 | 60040001-60040002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 1 |  |
| `6005` | 2 | 60050001-60050002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 1 |  |
| `6006` | 2 | 60060001-60060002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |  |
| `6007` | 2 | 60070001-60070002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |  |
| `6008` | 2 | 60080001-60080002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |  |
| `6009` | 2 | 60090001-60090002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |  |
| `6010` | 2 | 60100001-60100002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |  |
| `6011` | 2 | 60110001-60110002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |  |
| `6012` | 2 | 60120001-60120002 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |  |
| `6020` | 94 | 60200000-60209001 | 59 | 46 | 35 | 59 | 1 | 1 | 0 | 10 |  |
| `6021` | 32 | 60210000-60217004 | 11 | 7 | 21 | 11 | 0 | 0 | 0 | 1 |  |
| `7000` | 5 | 70000001-70004001 | 4 | 0 | 1 | 4 | 0 | 0 | 0 | 0 |  |
| `7002` | 4 | 70020001-70023001 | 4 | 3 | 0 | 4 | 0 | 0 | 0 | 0 |  |
| `8020` | 57 | 80200000-80201050 | 0 | 0 | 57 | 0 | 0 | 0 | 0 | 0 |  |
| `9000` | 48 | 90000100-90000425 | 3 | 10 | 35 | 3 | 0 | 0 | 0 | 6 |  |
| `9002` | 18 | 90020100-90020403 | 6 | 0 | 12 | 6 | 0 | 0 | 0 | 4 |  |
<!-- feature:quests-by-first-four end -->

## The lists that name quests

| List | Class | Numbers, by first two places | Numbers with no archive |
| --- | --- | --- | --- |
| `game_common/quest/QuestSequence.qsq` | [rQuestSequenceList](../resource-classes/game-data-tables/rQuestSequenceList.md) | 331: `00` 60, `20` 119, `21` 46, `50` 3, `60` 85, `70` 9, `90` 9 | 10: `5004`, `30010` to `30070` (seven), `50206000`, `70030001` |
| `game_common/quest/tutorialQuestGroup.tqg` | [rTutorialQuestGroup](../resource-classes/game-data-other/rTutorialQuestGroup.md) | 11, all `60` | none |
| `game_common/quest/jobTutorialQuestList.jtq` | [rJobTutorialQuestList](../resource-classes/game-data-other/rJobTutorialQuestList.md) | 14, all `60` | none |
| `ui/history/.../quest_history_001.qhd` | [rQuestHistoryData](../resource-classes/gui-and-text/rQuestHistoryData.md) | 54, all `00` | none |
| `tutorial_guide/.../tutorial_guide_list.tlt` (`OpenQuestId`) | [rTutorialList](../resource-classes/game-data-other/rTutorialList.md) | 74: `00` 25, `50` 4, `60` 35, `90` 10 | none |

`QuestSequence` holds every group that places units in the world: of the 294 archives with an `rQuestList`, every one with a number in a placing group is in it (52 of 52 `0`, 85 of 85 `6`, 8 of 8 `7`, 9 of 9 `9`), and 165 `2` numbers, more than the 138 with placements. Its `SeqNo` is the dense index a placed quest is known by elsewhere *(inferred: `sQuestManagerExt::cTouchOmInfo` holds a `mQuestSeq` beside a layout id and set number)*.

## Text types

The `Type` of every [rQuestTextData](../resource-classes/gui-and-text/rQuestTextData.md) entry (`nQuest::QUEST_TEXT_TYPE`), over the 1,355 files (one per archive, `ui/00_param/quest_text/q%08d_00.qtd`):

| Type | Entries |
| --- | --- |
| `QUEST_TEXT_TYPE_NAME` | 1,355 |
| `QUEST_TEXT_TYPE_ORDER` | 1,323 |
| `QUEST_TEXT_TYPE_PURPOSE` | 3,105 |
| `QUEST_TEXT_TYPE_FIND_INFO` | 432 |
| `QUEST_TEXT_TYPE_FIND_INFO_DETAIL` | 432 |
| `QUEST_TEXT_TYPE_CONTENTS_DETAIL` | 31 |
| `QUEST_TEXT_TYPE_REWARD_NAME` | 60 |
| `QUEST_TEXT_TYPE_GM_INFO` | 60 |
| `QUEST_TEXT_TYPE_SAY_PATTERN` | 18 |

Archives carrying each type, by the first place of the number:

| First | `NAME` | `ORDER` | `PURPOSE` | `FIND_INFO` | `FIND_INFO_DETAIL` | `CONTENTS_DETAIL` | `REWARD_NAME` | `GM_INFO` | `SAY_PATTERN` |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `0` | 55 | 55 | 53 | | | | | | |
| `2` | 433 | 432 | 431 | 432 | 432 | | | | |
| `3` | 40 | 40 | | | | | | | |
| `4` | 498 | 498 | | | | | | | |
| `5` | 31 | | 31 | | | 31 | | | |
| `6` | 181 | 181 | 180 | | | | | | 7 |
| `8` | 57 | 57 | 56 | | | | | | |
| `9` | 60 | 60 | 24 | | | | 60 | 60 | |

The `7` archives hold no text data.

## The type in the files

A quest's `QUEST_TYPE` is in no quest file. The one place a file states it is an FSM order, `cFSMOrderParamQuestInfo` (`mQuestType`, `mQuestId`; the extractor calls the container `SetQuestInfo`), and the whole dump holds five:

| File | `mQuestType` | `mQuestId` |
| --- | --- | --- |
| `quest/q00000021/quest/00000021/npc/n0007.fsm` | 0 (`QUEST_TYPE_MAIN`) | 21 |
| `quest/q00000021/quest/00000021/npc/n0008.fsm` | 0 | 21 |
| `quest/q00000021/quest/00000021/npc/n0506.fsm` | 0 | 21 |
| `quest/q00000021/quest/00000021/npc/n1019.fsm` | 0 | 21 |
| `stage/st0201/st0201/scr/st0201/fsm/fix_0001.fsm` | 0 | 2 |

Both quests are `0000` numbers, so the files agree with the main-quest reading of that group and say nothing about the others.

## Inside the placement files

Over the 479 [rQuestList](../resource-classes/game-data-other/rQuestList.md) files (`quest\%08d\q%08d_st%04d`, one per quest and stage; 142 stages in all):

- **Groups:** 1,201 `cQuestGroup`s. 1,181 have a `mCondition` and 20 have none (0); 871 have a `mEraseCondition` equal to their condition and 330 have none; none has a different one.
- **Sets:** 1,517 `cQuestSet`s, by `mKind` and the class of their set information: `5` with `cSetInfoNpc` 737; `3` with an object's set information 780 (`Om` 189, `OmText` 330, `OmWarp` 157, `OmBadStatus` 31, `OmDoor` 25, `OmBreakTarget` 19, `OmHeal` 6, `OmCtrl` 4, `OmHakuryuu` 4, `OmLever` 4, `OmRange` 4, `OmBowlOfLife` 3, `OmWall` 3, `OmTreasureBox` 1). That `5` is an NPC and `3` an object is *inferred* from the set information each carries; `rQuestList.h` declares no enum for `mKind`.
- **The quest number:** the files do not store it. `cQuestSet::mQuestId` is a member, but none of the 1,517 sets carries it in the extractor's reading; the number is the file's path, and `cQuestUnitManager::init(questId, stageNo, pRes)` takes it beside the resource.
