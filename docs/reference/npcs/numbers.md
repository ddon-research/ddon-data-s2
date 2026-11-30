# NPC numbers and their files

The NPC number, where the client's files carry it, the NPC ledger by number range, the functions an NPC can run, and the conversation files. The explanation is on [NPCs and dialogue](../../explanation/features/npcs.md).

!!! note "What is measured and what is inferred"
    The counts are measured over every file of the [PC client](../glossary.md#pc-client)'s dump (build 02030004) through [ddon-extractor](../glossary.md#ddon-extractor)'s JSON. The member names are [DWARF](../glossary.md#dwarf)'s. The names of the ledger's values (`UNIT_TYPE_*`, `FUNC_ID_*`, `INST_TYPE_*`, `VOICE_TYPE_*`) and of the conversation group types (`MSG_GROUP_TYPE_*`) are ddon-extractor's: DWARF has no enum for them, so they are *[inferred](../glossary.md#inferred)* names for the numbers. The function ids' talk states are an [ELF](../glossary.md#elf) table read through IDA (corroboration), with DWARF's `nTalk::TALK_STATE` enumerators.

Generated from the client's files; do not edit by hand.

## The number

An NPC is one number. DWARF types it `u32` in the ledger (`rNpcLedgerList::cItem::mNpcId`), the meeting places (`cNpcMeetingPlace::mNpcId`), a conversation group (`rMsgSet::cMsgGroup::mNpcId`) and a voice request (`cVoiceReqTbl::mNpcId`), and `s32` in the talk component (`cpTalk::mNpcId`); every `sNpcManager` query takes it (`getNpcName(u32 NpcId)`, `getNpcVoiceType`, `isHaveFunction(NpcId, FunctionId)`, `getMeetingPlace(NpcId)`). Its file formats in the ELF are `n%04d` (the archive `npc\n%04d`), `ui\00_message\npc\base\n%04d` (the base conversation), `obj\np\np400000\edit\n%04d_%02d` (a look), `event\st%04d\ev%03d\fsm\n%04d` (an event script) and `%s_n%04d` (a [quest](../glossary.md#quest)'s voice).

The ledger (`npc/npc_common/etc/npc/npc.nll`) lists 704 NPCs, numbers 0 to 9012, no number twice.

## The number ranges

| Numbers | NPCs | Unit types (ddon-extractor's names) |
| --- | --- | --- |
| `0000`-`0999` | 113 | `UNIT_TYPE_NONE` 92, `UNIT_TYPE_HUMAN_SP` 10, `UNIT_TYPE_HUMAN_PRIVATE_MOT` 6, `UNIT_TYPE_ENEMY` 4, `UNIT_TYPE_OM` 1 |
| `1000`-`1999` | 151 | `UNIT_TYPE_NONE` 143, `UNIT_TYPE_HUMAN_SP` 8 |
| `2000`-`2999` | 85 | `UNIT_TYPE_NONE` 67, `UNIT_TYPE_ENEMY` 16, `UNIT_TYPE_HUMAN_SP` 2 |
| `4000`-`4999` | 84 | `UNIT_TYPE_NONE` 69, `UNIT_TYPE_HUMAN_SP` 10, `UNIT_TYPE_HUMAN_PRIVATE_MOT` 3, `UNIT_TYPE_ENEMY` 2 |
| `5000`-`5999` | 28 | `UNIT_TYPE_NONE` 27, `UNIT_TYPE_CLAN_MANAGER` 1 |
| `6000`-`6999` | 16 | `UNIT_TYPE_EVENT_PL_MYSELF` 8, `UNIT_TYPE_EVENT_PL_COMMON` 8 |
| `7000`-`7999` | 61 | `UNIT_TYPE_CRAFT_WAIT` 20, `UNIT_TYPE_CLAN_MEMBER_PAWN` 15, `UNIT_TYPE_CRAFT_SMITH` 8, `UNIT_TYPE_CRAFT_DESK` 8, `UNIT_TYPE_CRAFT_COOK` 8, `UNIT_TYPE_NONE` 1, `UNIT_TYPE_CLAN_MY_PAWN` 1 |
| `8000`-`8999` | 153 | `UNIT_TYPE_PAWN` 100, `UNIT_TYPE_NONE` 53 |
| `9000`-`9999` | 13 | `UNIT_TYPE_RESCUE_PAWN` 10, `UNIT_TYPE_NONE` 1, `UNIT_TYPE_SECOND_PAWN_TYPE` 1, `UNIT_TYPE_HUMAN` 1 |

No ledger number starts with 3. What the ranges hold *(inferred from the unit types and the names, the code's few range tests aside)*:

- **`0000`-`0999`** the story's people: Leo (5), Iris (6), Joseph (4), the White Dragon (1); **`1000`-`2999`** the towns' services, numbered by place in hundreds (1000 Emilia, the adventure organizer; 1200 Walter, a material shop; 1300 Laura, an item shop; 1500 Gray, an inn; 1800 Oswald and 1900 Cyrus, equipment); **`4000`-`4999`** [season](../glossary.md#season) 2's (4500 Rudolfo, a job master; 4702 Ophelia and 4757 Diadora, revival power); **`5000`-`5999`** speakers for conversations: 5100 is "ポーン会話用ノーマル" ("for pawn conversation, normal"), the speaker of the stray [pawns](../glossary.md#pawn)' talk `pNNNN`, and 5000 to 5003 have no name.
- **`6000`-`6999`** event stand-ins for the player (`UNIT_TYPE_EVENT_PL_*`, "自分中心 デモ枠", "self, demo slot").
- **`7000`-`7999`** craft stations and pawns at them (7000 "クラフトリーダー", craft leader), the partner pawn (7100), the [clan](../glossary.md#clan) base's pawn slots (7200, "クラン拠点用ポーン枠").
- **`8000`-`8099`** the stray pawns (野良ポーン, "nora pawns"): 100 of `UNIT_TYPE_PAWN`; `8100`, `8101` the generic man and woman.
- **`9000`-`9009`** the rescue pawns (救出ポーン): `sNpcManager::isHaveFunction(NpcId)` returns true for `NpcId - 9000 <= 9` and for 4702, and `isHaveFunction(NpcId, 37)` gives those ten function 37, the pawn revive ([rendered bodies](../glossary.md#rendered-body), the body oracle reports them).
- **7100** is the partner pawn: `sNpcManager::getNpcName(7100)` returns the name of the player's partner pawn from the network data (`sGame::mPartnerPawnId`) before it falls back to the ledger (IDA's decompilation; the bundle's body is a [stub](../glossary.md#stub)).

## Where the number recurs

Distinct NPC numbers in each place, and how many of them the ledger lists:

| Where | Pattern | Numbers | In the ledger |
| --- | --- | --- | --- |
| the NPC's archive | `npc/nNNNN.arc` | 563 | 563 |
| its base conversation | `npc/nNNNN.arc`: `ui/00_message/npc/base/nNNNN.{gmd,mss,smc}` | 553 | 553 |
| its looks | `obj/np/npNNNNNN/edit/nNNNN_NN.ned` ([rNpcEditData](../resource-classes/game-data-other/rNpcEditData.md)) | 393 | 393 |
| quest placements | an [rQuestList](../resource-classes/game-data-other/rQuestList.md) set's `NpcId` | 137 | 137 |
| quest conversations | an rMsgSet group's `NpcId` in a quest archive | 292 | 292 |
| quest scripts | `quest/NNNNNNNN/npc/nNNNN[_stNNN].fsm` ([rAIFSM](../resource-classes/ai-and-fsm/rAIFSM.md)) | 48 | 47 |
| event scripts | `event/stNNNN/evNNN/fsm/nNNNN[a,b].fsm` | 97 | 97 |
| quest voices | `sound/stream/quest/di/jp/qNNNNNNNN/qNNNNNNNN_nNNNN` | 22 | 22 |
| combat voices | `sound/se/hm/np/nNNNN/vo/...` | 38 | 38 |
| voiced notes | `sound/stream/note/jp/n/nNNNN/nNNNN` | 38 | 38 |
| meeting places | `NpcMeetingPlace.nmp` | 13 | 13 |

Every NPC archive is a ledger NPC; 553 of the 563 hold the base conversation triple and the other 10 only looks and voices. One quest script number is not in the ledger. A quest script's name is the NPC's number, so a quest's `quest\<8>\npc\n<npc>` names the NPC it drives ([Quests](../../explanation/features/quests.md#the-resources)).

## The functions

A ledger entry lists its institutions (`cItem::mInstitutionList`): a function id (`cInstitution::mInstitutionId`), a parameter (`mInstitutionParam`) and the conditions that open it (`mInstitutionOpenList`, each a type and a flag number). 150 of the 704 NPCs run 209 institutions; 47 institutions have an open condition (46 of type 1, which the extractor calls `INST_TYPE_OPEN`, and 1 of another type). `sNpcManager::isEnableFunction` reads it: a type-1 condition opens the function while the player's quest flag `mFlagNo` is on, another type while it is off (`isMyQuestFlag(flagNo) ^ (type != 1)`); function 12 also needs the NPC's cycle contents in their holding period, 43 in their receiving period, 21 the [area master](../glossary.md#area-master) enabled, 22 the job master's state, 55 and 56 the clan's pawn expedition state, and 50 a released content (`nNpc::FuncReleaseTable`) (IDA's decompilation; the bundle's body is a stub, DWARF gives its locals `pData`, `jobId`, `pMgr : cCycleQuestSubCategoryManager*`).

A function id becomes a talk state through `nTalk::funcId2TalkState`, which walks a 54-pair table in the ELF (`TALK_STATE_CONVERT_FUNC_ID_TABLE`); the talk state names are DWARF's `nTalk::TALK_STATE`:

<!-- names:npc-functions begin -->
| Function id | Talk state (`funcId2TalkState`) | ddon-extractor's name | Institutions | For example |
| --- | --- | --- | --- | --- |
| 3 | `TALK_STATE_SHOP_GENERAL` | `FUNC_ID_SHOP_GENERAL` | 25 | 12 Fabio, 509 Peddler, 559 Dirith, 1012 Nancy |
| 4 | `TALK_STATE_SHOP_ITEM` | `FUNC_ID_SHOP_ITEM` | 13 | 910 Jonas, 1006 Vicelot, 1010 Tonio, 1039 Moana |
| 5 | `TALK_STATE_SHOP_EQUIP` | `FUNC_ID_SHOP_EQUIP` | 10 | 1001 Colette, 1002 Ferguson, 1303 Eterna, 1401 Yanks |
| 6 | `TALK_STATE_SHOP_MATERIAL` | `FUNC_ID_SHOP_MATERIAL` | 6 | 1005 Kittredge, 1032 Gilliam, 1200 Walter, 1400 Miranda |
| 7 | `TALK_STATE_INN` | `FUNC_ID_INN` | 23 | 559 Dirith, 1024 Barton, 1046 Lluvia, 1202 Harold |
| 8 | `TALK_STATE_SHOP_WEAPON` | - | 0 |  |
| 9 | `TALK_STATE_SHOP_ARMOR` | - | 0 |  |
| 10 | `TALK_STATE_SKILL_ABILITY` | `FUNC_ID_SKILL_ABILITY` | 17 | 1202 Harold, 1302 Federico, 1402 Barclay, 1500 Gray |
| 11 | `TALK_STATE_JOB_CHANGE` | `FUNC_ID_JOB_CHANGE` | 3 | 1028 Archibald, 1046 Lluvia, 2502 Audran |
| 12 | `TALK_STATE_GRAND_MISSION` | `FUNC_ID_GRAND_MISSION` | 9 | 503 Travers, 1016 Duke, 1017 Logan, 1020 Hancock |
| 13 | `TALK_STATE_PARTY_MAKE` | `FUNC_ID_PARTY_MAKE` | 16 | 1000 Emilia, 1212 Chloe, 1310 Nathaniel, 1411 Alma |
| 14 | `TALK_STATE_CLAN_MAKE` | `FUNC_ID_CLAN_MAKE` | 1 | 1011 Kibiza |
| 15 | `TALK_STATE_CRAFT` | `FUNC_ID_CRAFT` | 1 | 1026 Sonia |
| 16 | `TALK_STATE_BEAUTY_PARLOR` | `FUNC_ID_BEAUTY_PARLOR` | 1 | 1004 Morris |
| 17 | `TALK_STATE_NEWS_PAPER` | `FUNC_ID_NEWS_PAPER` | 1 | 1013 Seneka |
| 18 | `TALK_STATE_ORB_PL_POWER_UP` | `FUNC_ID_ORB_PL_POWER_UP` | 1 | 1 The White Dragon |
| 19 | `TALK_STATE_ORB_CREST` | `FUNC_ID_ORB_CREST` | 2 | 2102 Alvar, 2504 Flannan |
| 20 | `TALK_STATE_ORB_MATERIAL` | `FUNC_ID_ORB_MATERIAL` | 1 | 2000 Gilstan |
| 21 | `TALK_STATE_AREA_MASTER` | `FUNC_ID_AREA_MASTER` | 17 | 549 Bertrand, 1205 O'Neill, 1313 Alfred, 1412 Patricia |
| 22 | `TALK_STATE_JOB_MASTER` | `FUNC_ID_JOB_MASTER` | 10 | 10 Theodor, 11 Vanessa, 1809 Oliver, 2107 Camus |
| 24 | `TALK_STATE_BAZAAR` | `FUNC_ID_BAZAAR` | 4 | 1007 Owen, 1008 Mel, 1009 Joanna, 1033 McCormick |
| 25 | `TALK_STATE_ITEM_BOX` | - | 0 |  |
| 26 | `TALK_STATE_DELIVERY_BOX` | - | 0 |  |
| 27 | `TALK_STATE_RIM_STONE` | - | 0 |  |
| 28 | `TALK_STATE_WARP_AREA` | - | 0 |  |
| 29 | `TALK_STATE_WARP_STAGE` | - | 0 |  |
| 30 | `TALK_STATE_WARP_GOLD_DRAGON` | - | 0 |  |
| 31 | `TALK_STATE_BOARD_LIGHT_QUEST` | - | 0 |  |
| 32 | `TALK_STATE_BOARD_EVENT_QUEST` | - | 0 |  |
| 33 | `TALK_STATE_BOARD_RANKING` | - | 0 |  |
| 34 | `TALK_STATE_WARP_BOUTO` | - | 0 |  |
| 35 | `TALK_STATE_WARP_DANGEON` | - | 0 |  |
| 36 | `TALK_STATE_HISTORY` | `FUNC_ID_HISTORY` | 1 | 4 Joseph |
| 37 | `TALK_STATE_PAWN_REVIVE` | - | 0 |  |
| 39 | `TALK_STATE_END_QUEST` | `FUNC_ID_END_QUEST` | 2 | 550 Isaac, 1013 Seneka |
| 40 | `TALK_STATE_REVIVAL_RECOVER` | `FUNC_ID_REVIVAL_RECOVER` | 2 | 4702 Ophelia, 4757 Diadora |
| 41 | `TALK_STATE_ITEM_BOX_EXT` | - | 0 |  |
| 42 | `TALK_STATE_STAMP_BONUS` | `FUNC_ID_STAMP_BONUS` | 1 | 4702 Ophelia |
| 43 | `TALK_STATE_ACCEPT_REWARD` | `FUNC_ID_ACCEPT_REWARD` | 6 | 1017 Logan, 1020 Hancock, 1025 Cornelia, 1027 Alan |
| 44 | `TALK_STATE_GACHA` | `FUNC_ID_GACHA` | 1 | 1030 Cameron |
| 45 | `TALK_STATE_SECOND_PAWN` | `FUNC_ID_SECOND_PAWN` | 1 | 9011 Second Pawn |
| 46 | `TALK_STATE_RECOVER_WEAK` | `FUNC_ID_RECOVER_WEAK` | 23 | 559 Dirith, 1024 Barton, 1046 Lluvia, 1202 Harold |
| 47 | `TALK_STATE_CREATE_MY_PAWN` | `FUNC_ID_CREATE_MY_PAWN` | 1 | 1 The White Dragon |
| 48 | `TALK_STATE_APPRAISE` | `FUNC_ID_APPRAISE` | 1 | 4706 Gregory |
| 49 | `TALK_STATE_PARTNER_PAWN` | - | 0 |  |
| 50 | `TALK_STATE_ORB_PL_POWER_UP2` | `FUNC_ID_ORB_PL_POWER_UP2` | 1 | 1 The White Dragon |
| 51 | `TALK_STATE_ACHIEVEMENT` | `FUNC_ID_ACHIEVEMENT` | 1 | 4726 Julia |
| 54 | `TALK_STATE_BOX_GACHA` | - | 0 |  |
| 55 | `TALK_STATE_PAWN_EXPEDITION_SALLY` | `FUNC_ID_PAWN_EXPEDITION_SALLY` | 1 | 7150 自宅用ポーン枠２ *(JP)* |
| 56 | `TALK_STATE_PAWN_EXPEDITION_REWARD` | `FUNC_ID_PAWN_EXPEDITION_REWARD` | 1 | 7150 自宅用ポーン枠２ *(JP)* |
| 57 | `TALK_STATE_PP_SHOP` | `FUNC_ID_PP_SHOP` | 1 | 1029 Renton |
| 58 | `TALK_STATE_CLAN_BASE_MANAGE` | `FUNC_ID_CLAN_BASE_MANAGE` | 2 | 1043 Sebastian, 1044 Mary |
| 59 | `TALK_STATE_TRANING_ROOM` | `FUNC_ID_TRAINING_ROOM` | 1 | 4728 Charles |
| 60 | `TALK_STATE_CLAN_DUNGEON` | `FUNC_ID_CLAN_DUNGEON` | 1 | 1045 パリスハルト *(JP)* |
<!-- names:npc-functions end -->

The function ids the ledger never uses (8, 9, 25 to 35, 37, 41, 49, 54) are reached another way: 37, the pawn revive, the rendered `isHaveFunction` gives the rescue pawns 9000 to 9009 by number; the warps, boards and boxes belong to objects rather than NPCs *(inferred from the names)*. The talk state values run from 10 to 66 and skip 57, 64 and 65 (`UNLOCK_JOB`, `PAWN_QUEST`, `CLAN_BASE_RELEASE`), which no function id reaches: `nTalk::getNextState` enters `PAWN_QUEST` from `PARTNER_PAWN` and `CLAN_BASE_RELEASE` from the start of a talk (IDA's decompilation).

## The meeting places

`NpcMeetingPlace.nmp` places 13 NPCs, all in the ledger, each at a [stage](../glossary.md#stage) and a start position: 8 in the White Dragon Temple (stage 200: 1027 Alan, 1017 Logan, 1020 Hancock, 1025 Cornelia, 1013 Seneka, 1016 Duke, 550 Isaac, 1042 Seabell), 2 in Cave Harbor (203: 1035 Zerkin, 503 Travers), 1 in the Clan Hall (210: 1045) and 2 in Dana Centrum (930: 2513 Deleen, 2512 Riagan). `sNpcManager::getMeetingPlace(NpcId)` returns the record (a rendered body); where the game sends the player to it is *inferred* from the members (`mStageNo`, `mStartPosNo`).

## The conversations

Of [rMsgSet](../resource-classes/gui-and-text/rMsgSet.md)'s 15 path patterns (4,655 files), 6 are NPC and world dialogue (2,365 files); the other 9 are the pawns' ([Pawn files](../pawns/files.md#the-pawns-conversations)).

| Archive pattern | Files | Path pattern | Loader |
| --- | --- | --- | --- |
| `npc/nNNNN.arc` | 553 | `ui/00_message/npc/base/nNNNN.mss` | the NPC's base talk, `ui\00_message\npc\base\n%04d` |
| `quest/qNNNNNNNN.arc` | 642 | `ui/00_message/quest/qNNNNNNNN.mss` | the quest's conversations ([Quests](../../explanation/features/quests.md#the-resources)) |
| `quest/qNNNNNNNN.arc` | 733 | `ui/00_message/examine_message/quest/quest_examine_qNNNNNNNN.mss` | the quest's examine texts |
| `stage/stNNNN/stNNNN.arc` | 220 | `ui/00_message/examine_message/stage/stage_examine_stNNNN.mss` | a stage's examine texts |
| `event/stNNNN/stNNNNevNNN.arc` | 216 | `ui/00_message/event/stNNNN/evNNN.mss` | an event's conversation (`cTalkMsgData::setVoiceReqTblFromEvent(StageNo, EventNo)`) |
| `game_common.arc` | 1 | `ui/00_message/examine_message/common/common_examine.mss` | the common examine texts |

The base talk is a triple in the NPC's archive: the message package (`.gmd`, [rGUIMessage](../resource-classes/gui-and-text/rGUIMessage.md)), the conversation (`.mss`) and its situation control (`.smc`, [rSituationMsgCtrl](../resource-classes/gui-and-text/rSituationMsgCtrl.md)), 553 of each.

### The situation files

553 situation files hold 3,691 entries; 3,690 name a group of the same NPC's `.mss` (`cSituationData::mGroupSerial`). 461 entries in 53 files carry a quest window, a start and an end quest; the other 3,230 carry none, and `cpTalk::getSituationTalkIdx` skips an entry whose start quest is 0 (IDA's decompilation). Every window quest is a main quest: of the 922 window quest ids (each window has a start and an end), 468 are `0000` numbers and 454 `0002` ([quest numbers](../quests/numbers.md)). 42 windows open when their start quest is ordered rather than cleared (`mIsStartQuestIdStart`), 53 close when their end quest is ordered (`mIsEndQuestIdStart`). The NPCs with the most windows: 4 Joseph (57), 3 Klaus (56), 1 the White Dragon (29), 12 Fabio and 11 Vanessa (27 each), 8 Heinz (26), 5 Leo (17).

### The base talk's groups

The groups of the 553 base conversations by `cMsgGroup::mGroupType`, with ddon-extractor's names: `MSG_GROUP_TYPE_NONE` 2,225; `REV_FINAL` 460; `NORMAL` 360; `CRAFT_BLOCK` 247; `EX_TALK` 59; `JM_LEVEL_UP`, `GET_REWARD`, `PW_EXPEDITION_SALLY` and `PW_EXPEDITION_SALLY_NO_COST` 23 each; `INTERVAL_TALK`, `PAWN_UNION`, `INN` and `INN_FREE` 17 each; `NORA_PAWN`, `PAWN_CRAFT_WAIT` and `PAWN_CRAFT_WORK` 12 each; and 38 more of the 54 types with fewer, 15 of them values the extractor has no name for (59 to 67, 77, 79 to 83). The situation windows point at those `REV_FINAL` groups: 460 of the 461 windowed entries name a `REV_FINAL` group and 1 an `EX_TALK` one (Leo's 17 windows are 17 of his 28 groups) *(the type's name is the extractor's)*. `cTalkMsgData::setDispGrpNoFromGrpType(GrpType, IsChkHistory, IsForceUseGrp)` picks a group of the given type at random, skipping the ones already shown when `IsChkHistory` is set (IDA's decompilation; the bundle's body is a stub).
