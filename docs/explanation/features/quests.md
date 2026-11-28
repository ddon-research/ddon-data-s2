# Quests

How a quest is built in the client: the classes that hold it, how it advances, the files it reads, how its number names its files, its types, and what the client stores against what the server sends. For readers who know the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network.md).

!!! warning "Partial"
    The classes, members, enums and parameter names are DWARF's. The quest system's units in the reconstruction bundle of 2026-11-28 (`output_2026-11-28_031_merge663`: every class whose unit names a quest, `nQuest`, the quest resources and the quest GUI) hold 3,367 methods with code, of which 2,344 have rendered bodies and 1,023 are stubs. The drivers are stubs: `sQuestManagerExt::move`, `cQuestTask::move`, `cQuestTask::cQuestProcess::move` and `executeProcess`, `sSetManager::addQuestList` and `cQuestUnitManager::init`. Where this page tells what a driver does, it cites the driver's DWARF locals or IDA's decompilation of the ELF (corroboration only, never a fact on its own), and says so.

## At a glance

| | Client side (files) | Server side (packets) |
| --- | --- | --- |
| Which quests exist, their type, order state, schedule | | the quest lists: `S2C_GET_MAIN_QUEST_LIST_RES`, `..._SET_QUEST_LIST_RES`, `..._LIGHT_QUEST_LIST_RES`, `..._TUTORIAL_QUEST_LIST_RES` and the others, a `CDataQuestList` per quest |
| The quest's steps and their conditions | | the process states, `CDataQuestProcessState`: each with its check and result commands (`CDataQuestCommand`) |
| Rewards, level, gold, experience | | `CDataQuestList` (`m_unBaseLevel`, `m_unBaseGold`, `m_FixedRewardItemList`, ...) and `S2C_QUEST_COMPLETE_NOTICE` |
| Flags: the quest's, its layout's | | `CDataQuestFlag`, `CDataQuestLayoutFlag` in the lists; result commands set more on the client |
| Names and texts | `rQuestTextData` (`.qtd`) and its message package `rGUIMessage` (`.gmd`) | the message ids `m_unNameMsgId`, `m_unDetailMsgId` |
| Conversations, examine texts, voice | `rMsgSet` (`.mss`), `rGUIMessage`, `rSoundStreamRequest`, `rPawnQuestTalk` | |
| What stands in the world: NPCs, objects, their scripts | `rQuestList` (`.qst`) per stage, `rAIFSM` (`.fsm`) per NPC | which layout flags are on |
| Map markers | `rQuestMarkerInfo` (`.qmi`), `rFieldAreaMarkerInfo` (`.fmi`) | the commands that add a marker |
| Lists and groupings | `QuestSequence.qsq`, `tutorialQuestGroup.tqg`, `jobTutorialQuestList.jtq`, `quest_history_001.qhd`, `tutorial_guide_list.tlt`, `cycle_quest_info.cqi` | |

So the client holds the stage dressing and the words, and the server holds the quest: its steps, its conditions, its state and its rewards. The client checks the conditions it is sent and reports when one passes; the server answers with the next step.

## The construction

The question the diagram answers: which objects hold a quest in memory, from the manager down to one command, and which hold its placements on a stage? A filled diamond is ownership (an array member or an embedded member), the plain arrow a pointer, and the empty triangle inheritance; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-quest-classes.mmd"
```

- **`sQuestManagerExt : cSystem`** (`DD_ONLINE/prog/sQuestManagerExt.h`), the singleton, stepped at `120_MOVE_QUESTMANAGER`. It keeps one `cManagerInfo` (`mType : QUEST_TYPE`, `mpMgr : cQuestManagerBase*`) per quest type and one `cFunctionInfo` (`mType : FUNCTION_TYPE`, `mpFuncMgr`) per service, and finds them by type (`getQuestManager(QUEST_TYPE)`). It also holds what concerns every quest: the cleared main, tutorial and end-contents quests (`mClearedMainQuestList`, `mClearedTutorialQuestList`, `mClearedEndContentsQuestList`), the killed enemies, the area bonuses and area-master ranks of 17 areas, the cycle contents' state and the newspaper's set-quest lists.
- **The quest managers**, one per `QUEST_TYPE`, all `cQuestManagerBase : MtObject` with `mQuestTask : MtTypedArray<cQuestTask>`. Its constructor registers nine (IDA's decompilation of `sQuestManagerExt::sQuestManagerExt` at 0x82c6d0; the class names are DWARF's): `cMainQuestManager` for `QUEST_TYPE_MAIN`, `cSetQuestManager` (`SET`), `cLightQuestManager` (`LIGHT`), `cTutorialQuestManager` (`TUTORIAL`), `cCycle01QuestManager` (`CYCLE_01`), `cCycle04QuestManager` (`CYCLE_04`), `cWorldSettingQuestManager` (value 5, `QUEST_TYPE_NUM`, the same value as `QUEST_TYPE_WORLD_SETTING`), `cEndContentsManager` (`END_CONTENTS`) and `cPawnQuestManager` (`PAWN`). `cCycle01QuestManager` and `cCycle04QuestManager` share `cCycleQuestManagerBase`. `cMainQuestManager`, `cCycle01QuestManager` and `cWorldSettingQuestManager` are in DWARF (a local's type, `cMainQuestManager.h` as a call's file) but not in the exported headers, whose roots do not reach them.
- **The services**, one per `FUNCTION_TYPE`, all `cQuestFunctionManagerBase`: `cPRTManager`, `cQuestMemoryPool`, `cQuestMarkerManager`, `cActiveQuestManager`, `cQuestResourceManager`, `cQuestResourceLoadManager`, `cQuestSvRequestManager`, `cQuestSvNoticeManager`, `cQuestDeliverManager`, `cAreaReleaseManager`, `cQuestPartyManager`, `cQuestEventManager` and `cQuestPhaseManager`, the thirteen the constructor registers.
- **`cQuestTask : MtObject`** (`cQuestTask.h`), one quest a player has or can order: its number (`mQuestId : nQuest::QUEST_ID`, a `u32` in an object), its schedule (`mScheduleId`), its parameters (`mTaskParam : cQuestTaskParam`: board and quest type, base level, area, rewards, order conditions, `mIsDiscovery`, `mHasHint`, `mIsTutorialGuide`), its layout flags (`mLayoutFlagArray`), its delivery items, its object targets, and two personal records, mine and the party leader's (`mpMyData`, `mpLeaderData : cQuestPersonalData*`, selected by `PERSONAL_DATA_TYPE`).
- **`cQuestPersonalData`** holds the progress: the processes (`mProcessList : cQuestProcess[]`), the announced purposes (`mAnnounceLog`), the talk data, and three flag sets, the quest's (`mQuestFlag`), those an FSM raised (`mQuestFlagFsm`) and the layout's (`mQuestLayoutFlag`), with `mIsOrder`, `mIsClear` and `mIsCancel`.
- **`cQuestTask::cQuestProcess`**, one strand of the quest: its number (`mProcessNo`), its current block (`mCurrentBlockNo`), its status, its target enemies, and two command lists, the result commands to run (`mResultCommandList : QuestCommandList`) and the groups of check commands to wait on (`mCheckCommandGourpList : QuestCommandGroupList`, a list of lists).
- **`nQuest::cQuestCommand`**, one command: an id (`m_usCommand : u16`) and four parameters (`m_nParam01` to `m_nParam04 : s32`), copied from the packet's `CDataQuestCommand` (`cQuestCommand::copy`).

The placements are a second tree, under the set manager:

- **`sSetManager::mQuestUnitMgr : MtTypedArray<cQuestUnitManager>`**, one per quest on the current stage. `sSetManager::addQuestList(questId)` builds the path `quest\%08d\q%08d_st%04d` from the quest number (twice) and the stage number, loads it as an [rQuestList](../../reference/resource-classes/game-data-other/rQuestList.md) and gives it to `cQuestUnitManager::init(questId, stageNo, pRes)` (IDA's decompilation of `addQuestList`; DWARF gives the locals `path[1024]` and `rQuestList* pRes`).
- **`rQuestList`** → `cQuestStage` (`mStageNo`) → `cQuestGroup` (`mGroupNo`, `mCondition`, `mEraseCondition`) → `cQuestSet` (`mKind`, `mUnitNo`, `mOmID`, `mpSetInfo`). `cQuestUnitManager` makes a `cQuestUnitGroup` per group, which creates an object (`createOm` → `cOmControl`) or an NPC (`createNpc` → `uControlNpc`) per set.
- **A group stands while its layout flag is on.** `cQuestUnitGroup::updateOm` (0x1c77b0) creates the set's object when `mCondition` is 0 or `sQuestManagerExt::isQuestLayoutFlag(mCondition, questId)` holds, and releases it when `mEraseCondition` is not 0 and its flag is off; the unit's id is `nLayout::createUniqueIDQuestSet(questId, stageNo, groupNo, unitNo)` (IDA's decompilation; the bundle's body is a stub). In the files, 1,181 of the 1,201 groups name a condition and 871 erase on the same flag ([counts](../../reference/quests/numbers.md#inside-the-placement-files)).

## How a quest advances

The question: what happens between a quest arriving from the server and its completion? Boxes are the client's states, the external ones the packets; the dotted edges are the placements the layout flags drive.

```mermaid
--8<-- "diagrams/feature-quest-life.mmd"
```

A process steps through `cQuestTask::cQuestProcess`'s statuses, an enum DWARF gives: `STATUS_EXECUTE_COMMAND` (0), `STATUS_QUEST_PROGRESS` (1), `STATUS_WAIT_PROGRESS` (2), `STATUS_PROCESS_END` (3) and `STATUS_ERROR` (4), with one step function each (`moveExecuteCommand`, `moveQuestProgress`, `moveWaitProgress`, `moveProcessEnd`, `moveError`). The order of the steps below is *inferred* from those names, the locals and the packets, since the step functions are stubs or inlined copies:

1. **The list.** The server sends the quests a character can see, a list per type; each `CDataQuestList` names the quest (`m_unQuestId`), its key and schedule ids, its base level and rewards, its flags and layout flags, and its process states (`m_QuestProcessStateList`). The manager of that type keeps a `cQuestTask` for it.
2. **The order.** Ordering goes through `cQuestSvReqQuestOrder`; `S2C_QUEST_ORDER_RES` answers with the process states. `setupProcessState(const CQuestProcessState*)` copies each into a `cQuestProcess`: its process, sequence and block numbers (`m_usProcessNo`, `m_usSequenceNo`, `m_usBlockNo`), its work values, its check command groups and its result commands.
3. **Execute.** The process runs its result commands: 98 `result*` functions, each taking the command's four parameters under DWARF names, such as `resultQstLayoutFlagOn(flagNo, ...)`, `resultMyQstFlagOn(flagNo, ...)`, `resultEventExec(stageNo, eventNo, jumpStageNo, jumpStartPosNo)`, `resultStageJump(stageNo, startPos, ...)`, `resultHandItem(itemId, itemNum, ...)`, `resultSetAnnounce(announceType, ...)`, `resultAddMarkerAtDest(stageNo, x, y, z)`, `resultShiftPhase(phaseId, ...)`. A layout flag a result turns on makes the matching groups of the quest's `rQuestList` appear (`resultQstLayoutFlagOn` calls `cQuestTask::onLayoutFlag`, a rendered body).
4. **Check.** It then waits on its check commands: 212 `check*` functions, such as `checkTalkNpc(stageNo, npcId, ...)`, `checkDieEnemy(stageNo, groupNo, setNo, ...)`, `checkHaveItem(itemId, itemNum, ...)`, `checkSceHitIn(stageNo, sceNo, ...)`, `checkStageNo(stageNo, ...)`, `checkMyQstFlagOn(flagNo, ...)`, `checkIsMainQuestClear(questId, ...)`. `checkDieEnemy` is rendered: it is false on another stage, and otherwise asks `sSetManager` whether the set, or the whole group when `setNo` is negative, has been killed. A list of lists suggests that one group of checks passing is enough *(inferred from the type `QuestCommandGroupList` and `executeCommandListGroup(cmdListGroup, pExecuteFunc)`; its copy is inlined)*.
5. **Progress.** When a check passes, `moveQuestProgress` sends `cQuestSvReqQuestProgress` (its locals: `isSoloParty`, `isMainQuest`, `canProgress`, `canLeaderProgress`, and the request), which becomes `C2S_QUEST_PROGRESS_REQ` (`m_unKeyId`, `m_unQuestScheduleId`, `m_usProcessNo`, `m_unProgressCharacterId`). In a party only the leader's progress counts (`cQuestSvReqLeaderQuestProgress`, `mIsLeaderOnly`, `LEADER_ONLY_COMMAND_CHECK_TABLE`).
6. **The answer.** `S2C_QUEST_PROGRESS_RES` (`m_ucQuestProgressResult`, `m_QuestProcessStateList`) or `S2C_QUEST_PROGRESS_NOTICE` for a party member carries the next blocks, and the process executes again (`callbackProgress(errorCode)`, whose locals walk the new `CQuestProcessState`s). A process with nothing left ends (`STATUS_PROCESS_END`); the server's `S2C_QUEST_COMPLETE_NOTICE` closes the quest with its reward counts.

Which command id selects which function is not in DWARF: the dispatchers `executeCheckCommand(const cQuestCommand*)` and `executeResultCommand(const cQuestCommand*)` are an inlined copy and a stub, so the id to function table is not described here. The 310 command functions with code split into 233 rendered bodies and 76 stubs (`quest_bodies.py`).

The NPCs' scripts take part: a quest NPC's [rAIFSM](../../reference/resource-classes/ai-and-fsm/rAIFSM.md) orders check the quest's flags (`checkMyQuestFlag`, 10 orders in `n0005.fsm` of quest 1) and raise flags (`MainQstFlagOn`, 7), which the quest's checks read (`checkMyQstFlagOnFromFsm`, `cQuestPersonalData::mQuestFlagFsm`).

## The resources

Every class a quest reads, with its path. A quest's own files sit in its archive, `q%08d`; the lists in `game_common`.

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rQuestList](../../reference/resource-classes/game-data-other/rQuestList.md) | 479 in 294 archives | `quest\<8>\q<8>_st<4>` | `sSetManager::addQuestList` |
| [rAIFSM](../../reference/resource-classes/ai-and-fsm/rAIFSM.md) | 249 | `quest\<8>\npc\n<npc>[_st<stage>]`, named by a set's `FsmResource` | the NPC the set creates |
| [rQuestMarkerInfo](../../reference/resource-classes/game-data-other/rQuestMarkerInfo.md) | 660 | `quest\<8>\st<4>_marker_npc`, `_marker_om` | `cQuestMarkerManager` *(inferred from the class names)* |
| [rFieldAreaMarkerInfo](../../reference/resource-classes/stage-and-map/rFieldAreaMarkerInfo.md) | 175 | `quest\<8>\fa<3>_marker_npc`, `_marker_om` | the field map's markers *(inferred)* |
| [rQuestTextData](../../reference/resource-classes/gui-and-text/rQuestTextData.md) | 1,355 | `ui\00_param\quest_text\q<8>_00` | `cQuestResource::loadResource`, as `RES_ID_INFO_DETAIL_00` |
| [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) | 2,739 | `ui\00_message\quest_info\q<8>_00`, `ui\00_message\quest\q<8>`, `...\examine_message\quest\quest_examine_q<8>` | `loadResource` (`RES_ID_INFO_TEXT_00`), `loadMessageData`, `loadExmineData` |
| [rMsgSet](../../reference/resource-classes/gui-and-text/rMsgSet.md) | 1,375 | `ui\00_message\quest\q<8>`, `...\quest_examine_q<8>` | `cTalkMsgData` (`mpQuestMessageData`, `mpQuestExmineData`) |
| [rPawnQuestTalk](../../reference/resource-classes/game-data-other/rPawnQuestTalk.md) | 57 | the pawn quests' talk | `loadResource`, as `RES_ID_PAWN_QUEST_TALK` |
| [rSoundStreamRequest](../../reference/resource-classes/sound/rSoundStreamRequest.md) | 46 | `sound\stream\quest\di\jp\q<8>\q<8>_n<npc>` | the voiced lines *(inferred from the path)* |
| [rQuestSequenceList](../../reference/resource-classes/game-data-tables/rQuestSequenceList.md) | 1 | `game_common\quest\QuestSequence` | `cQuestResourceManager::mpQuestSequence` |
| [rJobTutorialQuestList](../../reference/resource-classes/game-data-other/rJobTutorialQuestList.md) | 1 | `game_common\quest\jobTutorialQuestList` | `mpJobTutoQuestList` |
| [rTutorialQuestGroup](../../reference/resource-classes/game-data-other/rTutorialQuestGroup.md) | 1 | `game_common\quest\tutorialQuestGroup` | `mpTutoQuestGroup` (`getTutorialQuestGroup(groupId)`) |
| [rCycleQuestInfo](../../reference/resource-classes/game-data-other/rCycleQuestInfo.md) | 1, and 9 `qci_` archives of messages | `game_common\ui\00_param\cycle_quest\cycle_quest_info`; `qci_<2>_<4>` | `mpCycleQuestInfo`; `cQuestContentResource::initContentCategory` |
| [rJobMasterCtrl](../../reference/resource-classes/game-data-tables/rJobMasterCtrl.md) | | | `mpJobMasterCtrl` (`getJobMasterCtrlData(JobId)`) |
| [rQuestHistoryData](../../reference/resource-classes/gui-and-text/rQuestHistoryData.md) | 1 | `ui\history\history_data_001\...\quest_history_001` | the history screen |
| [rTutorialList](../../reference/resource-classes/game-data-other/rTutorialList.md) | 1 | `tutorial_guide\...\tutorial_guide_list`; each guide names the quest that opens it | the tutorial guide |

`cQuestResourceManager` keeps up to 200 loaded quests (`mpQuestResource[200]`), each a `cQuestResource` holding the quest's name package, its text data, its message and examine talk and its pawn talk. `cQuestResource::loadResource` asks `sArchiveManager` for each by the archive `q%08d` and a resource name, `RES_ID_INFO_TEXT_00`, `RES_ID_INFO_DETAIL_00` or `RES_ID_PAWN_QUEST_TALK`; the ELF also formats `RES_ID_Q%08d_GMD` and `RES_ID_Q%08d_00_GMD` (IDA's decompilation and the ELF's strings; the bundle's bodies are stubs). How a resource name maps to an archive entry is the archive's id list ([Archive](../../reference/formats/archive.md)).

## Quest numbers

A quest is one number, `nQuest::QUEST_ID::mQuestId : u32`, and its files are named by it in three formats from the ELF: the archive `q%08d`, the placement `quest\%08d\q%08d_st%04d` and the cycle contents' messages `qci_%02d_%04d`. Over the 1,371 numbered archives, the leading places of the number group the quests by kind; the [numbers reference](../../reference/quests/numbers.md) has the counts per prefix and the evidence for each:

| Prefix | Archives | Group *(inferred; the quests' names, [quest names](../../reference/names/quests.md), bear it out for the trials `60`, the fort battles `9000` and the test quests `2999`)* |
| --- | --- | --- |
| `0000`, `0002` | 30, 25 | main quests of season 1 and season 2 |
| `20aa`, `2099`, `2100`, `2101` | 203, 18, 100, 101 | world quests, by region `aa` |
| `2999` | 11 | test quests |
| `3020`, `4000`, `4020` | 40, 300, 198 | quest-board (light) quests |
| `5000`, `5010`, `5020` | 4, 11, 16 | end contents |
| `6000`, `6001`-`6012`, `6020`, `6021` | 31, 25, 94, 32 | tutorials: vocation trials, region trials `60rr`, season 2's |
| `7000`, `7002` | 5, 4 | world-setting quests: placements, no text |
| `8020` | 57 | pawn quests |
| `9000`, `9002` | 48, 18 | cycle contents (fort defence, raids) |

The client does not decode these places. No rendered body and no ELF string compares a quest number by range; a quest's type in memory is the manager that holds it, and the server decides that by the list it sends the quest in. The table is the files' naming convention, checked against every list that names a quest (the main quests are the only numbers in the quest history; the tutorial lists hold only `60` numbers; the pawn talk is only in `8020`), not a rule the client applies.

## Types and categories

The enums are DWARF's, in `nQuest` ([all of them, with their values and the code that names each](../../reference/quests/enums.md)):

- **`QUEST_TYPE`** selects a manager: `MAIN` 0, `SET` 1, `LIGHT` 2, `TUTORIAL` 3, `TIME_LIMITED` 4, `WORLD_SETTING` 5 (`QUEST_TYPE_NUM` also 5: the first five are the types a player sees), `CYCLE_01` 6, `CYCLE_04` 7, `END_CONTENTS` 8, `CCYCLE_SUB_CATEGORY` 9, `PAWN` 10, `DEBUG_TOOL` 11. `cQuestTask::getQuestType` answers it, and code branches on it: `cQuestTask::orderQuest` treats `SET` and `LIGHT` apart, `checkEmDieLight` tests `LIGHT` and `PAWN` and `checkHaveItemAllBag` `LIGHT`, the cycle checks (`checkIsEndCycle`, `checkIsFailedCycle`, `checkIsInterruptCycle`) ask both cycle managers, and a main quest cannot be cancelled (`nQuest::cGUIListData::isEnableCancel` is false for `MAIN`, a body the oracle proves).
- **`SV_QUEST_TYPE`** is the server's numbering, with other values: `LIGHT` 1, `SET` 2, `MAIN` 3, `TUTORIAL` 4, `TIME_LIMITED` 5, `CYCLE_CONTENTS` 6, `CYCLE_CONTENTS_QUEST` 7, `WORLD_MANAGE` 8, `TIME_GAIN` 9. A request carries it (`cQuestSvRequest::mQuestType`, `sQuestManagerExt::requestGetQuestCompleteList(SV_QUEST_TYPE)`, which clears `mIsGetQuestClearList` for `SV_QUEST_TYPE_MAIN`), and `S2C_GET_QUEST_COMPLETE_LIST_RES` answers with its `m_ucQuestType`.
- **`QUEST_UI_DISP_TYPE`** is the GUI's: `MAIN`, `SET`, `LIGHT`, `TUTORIAL`, `PAWN`.
- **`QUEST_TEXT_TYPE`** is the kind of each text in a quest's `.qtd`: `NAME`, `ORDER`, `PURPOSE`, `FIND_INFO`, `FIND_INFO_DETAIL`, `CONTENTS_DETAIL`, `REWARD_NAME`, `GM_INFO`, `SAY_PATTERN`. It is the one type every quest file carries, and which ones a quest has follows its group ([text types](../../reference/quests/numbers.md#text-types)).
- **The cycle contents** have a category (`CYCLE_CONTENTS_CATEGORY`: `FORT_DEFENSE` 1, `RAID_BOSS` 3), a sub-category (`FORT_DEFENSE_NORMAL` 1001 to `SHRINE` 1004, `RAID_FOREST` 3002 to `RAID_ZULU_SECOND` 3006), a type and a period; the `qci_` archives are named by category and sub-category, and one of them, `qci_03_3007`, has a sub-category this build's enum lacks.
- **Order conditions** (`ORDER_CONDITION_TYPE`: max level, job level, solo, main or tutorial quest cleared, area-master rank, partner pawn, ...) say who may order a quest; `RET_DISABLE_ORDER_CONDITION_TYPE` is the bit set of reasons an order is refused. **Rewards** are typed by `QUEST_REWARD_TYPE` (fixed, select, random, repeat, ...). **Announcements** (`QUEST_ANNOUNCE_TYPE_ACCEPT`, `CLEAR`, `FAILED`, ...), **markers** (`MARKER_DISP_TYPE`) and **notices** (`NOTICE_TYPE`, 49 values from `TALK_END` 0 to `ONE_OFF_GHATER` 48, and `NOTICE_TYPE_MAX` 64) complete the set.

Tutorial quests, then, are a type (`QUEST_TYPE_TUTORIAL`, `cTutorialQuestManager`) whose membership the files also record: `tutorialQuestGroup.tqg` puts 11 of them in two groups (10 and 1), for the order conditions `ORDER_CONDITION_TYPE_TUTOR_QUEST_GROUP_01` and `_02` *(inferred from the names)*, `jobTutorialQuestList.jtq` lists the 14 vocation trials (`cQuestResourceManager::getJobTutorialQuestNum`), and `sQuestManagerExt::mClearedTutorialQuestList` holds the cleared ones.

## Client side and server side

What each side decides, as far as the evidence reaches:

- **The client decides** what stands where on a stage once a flag is on (the `rQuestList` groups), what an NPC does and says (its FSM, its conversation), what the map marks, what text a quest shows, and whether a check command passes; it holds the order conditions and their messages (`ORDER_CONDITION_TYPE`, `cOrderCondition::loadConditionInfo`), which it tests before asking *(inferred from `RET_DISABLE_ORDER_CONDITION_TYPE`, the reasons an order is refused)*.
- **The server decides** which quests exist for a character and of which type (the lists), the steps and their conditions (the process states and their commands), the progress (it answers every `QUEST_PROGRESS_REQ`), the flags it sends, and the rewards. 65 S2C packet classes of the exported headers have `QUEST` in their name (orders, progress, completion, cancel, the lists of every type, the leader's progress, priority quests, the area hints, the schedule); the C2S side holds only 5 of them, since the exported headers have 86 of DWARF's 528 C2S classes (the reconstructor's packet census, `specs/031-hybrid-reconstruction/research/packet-census-0/report.md`).
- **Where the evidence stops:** how the server picks the commands is outside the client; which command id is which function is in a table DWARF does not name; and how a server reply reaches a manager is in the handlers, of which `cNetGameServer`'s 59 quest methods with code have 53 rendered bodies (`getMainQuestList`, `getSetQuestList`, `getTutorialQuestList`, ...) while of the 823 `OnPacket_*` handlers (`cSeedGameSvConnection`, `cNetGameServer`) the packet census found 44 proven equivalent ([Network](../architecture/network.md)).

## Two quests, file by file

### A tutorial quest: 60000001, "Fighter Tactics Trial: Break Attack"

Number `60000001`: group `6000`, a vocation trial, the first entry of `jobTutorialQuestList.jtq` and of group 1 in `tutorialQuestGroup.tqg`. Its archive `quest/q60000001.arc` holds ten entries:

| Entry | Class | Unpacked bytes |
| --- | --- | --- |
| `quest\60000001\q60000001_st0550` | rQuestList | 5,411 |
| `quest\60000001\npc\n0529_st550` | rAIFSM | 6,227 |
| `quest\60000001\st0550_marker_npc`, `_marker_om` | rQuestMarkerInfo | 56, 136 |
| `ui\00_param\quest_text\q60000001_00` | rQuestTextData | 100 |
| `ui\00_message\quest_info\q60000001_00` | rGUIMessage | 2,027 |
| `ui\00_message\quest\q60000001` | rGUIMessage, rMsgSet | 3,125, 1,308 |
| `ui\00_message\examine_message\quest\quest_examine_q60000001` | rGUIMessage, rMsgSet | 2,043, 690 |

- **Its texts** (`q60000001_00.qtd`): `NAME` "Fighter Tactics Trial: Break Attack"; `ORDER` "In order to learn the fundamentals of combat, challenge the trial of the Training Chapel"; nine `PURPOSE`s, from "Speak with Wilson in Training Chapel" through "Defeat the Cyclops" to "Report back to Renton in the White Dragon Temple". Each entry names its message by index (`MsgGmdIdx` 0 to 10).
- **Its placements** (`q60000001_st0550.qst`, stage 550, the Training Chapel): eight groups. Group 1 (condition flag 163) places NPC 547, Wilson, with no FSM; group 2 (flag 947) NPC 529, an Arisen Corps soldier, with the FSM `quest\60000001\npc\n0529_st550`; groups 3 to 8 each place the same message object (`mOmID` 522570, set information `cSetInfoOmText`, comment "クエスト指定メッセージOM", a message object the quest names) under flags 939, 926, 1635, 956, 1637 and 1638, each erased when its flag goes off. One object per purpose, shown in turn, is *inferred* from the six flags against the purposes.
- **Its markers** (`st0550_marker_npc.qmi`): group 1 at (324.8, 1.4, -1199.9) and group 2 at (754.4, 1.5, -1253.3), the stage "Training Chapel".
- **Its script** (`n0529_st550.fsm`): orders that check the quest's flag (`checkMyQuestFlag`, 3), turn the NPC's thinking (`SetChangeThink`, 3) and walk it (`SetGoto`, `SetGotoTarget`), each naming quest 60000001.
- **In memory:** `cTutorialQuestManager` holds its `cQuestTask` once the server lists it in `S2C_GET_TUTORIAL_QUEST_LIST_RES` (`m_unStageNo`, `m_TutorialQuestList`); its steps, and so which flag turns on when, come with its process states and are in no file.

### A main quest: 00000001, "Resolutions and Omens"

Number `00000001`: group `0000`, `SeqNo` 0 in `QuestSequence.qsq`, the first entry of the quest history (image 1, sort 1). Its archive holds 18 entries: two placements, six FSMs, two marker files, the text data, three message packages, two conversations and two voiced lines.

- **Its texts:** `NAME` "Resolutions and Omens"; `ORDER` "Gritten Fort is being raided by the Orc army / Join battle with Leo and Iris as reinforcements"; `PURPOSE` "Make your way to Gritten Fort with Leo and Iris", then "Defeat all Orcs in the fort".
- **Its placements:** stage 101, two groups under flag 284 (erased on 284): NPC 5, Leo (FSM `quest\00000001\npc\n0005`, `ThinkIndex` 100, job level 1, at (-96330.4, 3369.0, -100313.2)), and NPC 6, Iris (`n0006`). Stage 423, one group under flag 1277: Talcott (1901), Cyrus (1900), and Iris and Leo again with their stage 417 scripts (`n0006_st417`, `n0005_st417`).
- **Its voice:** `sound\stream\quest\di\jp\q00000001\q00000001_n0005` and `_n0006`, one stream request per speaking NPC *(inferred from the paths)*.
- **Its script** (`n0005.fsm`): 10 `checkMyQuestFlag` and 7 `MainQstFlagOn` orders among `SetGoto` (10), `SetChangeThink` (8), `SetMotion` (6) and `CallMessage` (6): Leo walks, talks and raises the quest's flags as the story moves on.
- **In memory:** `cMainQuestManager` holds it after `S2C_GET_MAIN_QUEST_LIST_RES` (`CDataMainQuestList`, whose `m_Param` is the quest's `CQuestList`); once cleared, it joins `sQuestManagerExt::mClearedMainQuestList`.

## Sources and method

- The classes, members, enums and parameter names: the exported headers, `recompilation/src/DD_ONLINE/prog/` (`sQuestManagerExt.h`, `cQuestTask.h`, `cQuestManagerBase.h`, `nQuest.h`, `rQuestList.h`, `cQuestUnitManager.h`, `cQuestResourceManager.h`, `Protocol/PacketData/Quest.h`, `Protocol/UserSession/S2C.h` and `C2S.h`).
- The bodies: the reconstruction bundle `output_2026-11-28_031_merge663`; the counts by `quest_bodies.py`.
- The files: every file under the dump's `quest/` and the lists of `game_common/quest/`, `ui/history/` and `tutorial_guide/`, through ddon-extractor's JSON; the counts by `quest_files.py`. The extractor names some fields its own way (`SetQuestInfo`, `QuestSetInfoNpc`); this page gives DWARF's names where both exist.
- Corroboration only: IDA's decompilation of the PS4 ELF (the managers' registration, `addQuestList`, `updateOm`, `loadResource`) and the ELF's strings (the path formats).
- The scripts are in the reconstructor's `specs/031-hybrid-reconstruction/research/scripts/quest-feature-1/`.
