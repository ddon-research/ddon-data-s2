# Quests

A [quest](../../reference/glossary.md#quest) in Dragon's Dogma Online is split between two machines. The server owns the quest itself: which quests a character may see, the steps each one takes, the conditions that end a step and the rewards. The client owns what the player sees of it: the people and objects a quest puts on a [stage](../../reference/glossary.md#stage), what they say, the markers on the map and the quest's texts. This page follows a quest through the client, from the classes that hold it in memory, through the way it advances step by step, to the files it reads and the way its number names them. It assumes the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The bodies are only partly recovered. The quest system's units, that is every class whose source file names a quest, `nQuest`, the quest resources and the quest GUI, hold 3,367 methods with code: 2,344 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 1,023 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). The drivers that step a quest are among the stubs: `sQuestManagerExt::move`, `cQuestTask::move`, `cQuestTask::cQuestProcess::move` and `executeProcess`, `sSetManager::addQuestList` and `cQuestUnitManager::init`. Where this page tells what a driver does, it rests on the driver's local variables as DWARF records them, or on [IDA](../../reference/glossary.md#ida)'s decompilation of the ELF, which corroborates and is never a fact on its own; the text says which.

## At a glance

The table sorts a quest's parts by the side that supplies them. Most rows have an entry in only one column, which is the point of the split: the client holds the stage dressing and the words, the server holds the quest.

| | Client side (files) | Server side ([packets](../../reference/glossary.md#packet)) |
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

The two sides meet in one loop. The client checks the conditions it is sent and reports when one passes; the server answers with the next step.

## The construction

A quest lives in memory in two trees. The first, under the quest manager, holds the quest's progress: which step it is on and what it waits for. The second, under the set manager, holds what the quest has placed on the current stage. The diagram shows both, from the manager down to one command. A filled diamond is ownership (an array member or an embedded member), a plain arrow a pointer and an empty triangle inheritance; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-quest-classes.mmd"
```

At the top stands **`sQuestManagerExt : cSystem`** ([`DD_ONLINE/prog/sQuestManagerExt.h`](/recompilation/src/DD_ONLINE/prog/sQuestManagerExt.h)), a singleton the game steps once a frame at `120_MOVE_QUESTMANAGER`. It does not hold the quests itself. Instead it keeps one `cManagerInfo` (`mType : QUEST_TYPE`, `mpMgr : cQuestManagerBase*`) for each type of quest and one `cFunctionInfo` (`mType : FUNCTION_TYPE`, `mpFuncMgr`) for each service, and code finds the right one by its type (`getQuestManager(QUEST_TYPE)`). What it does hold is what concerns every quest at once: the cleared main, tutorial and end-contents quests (`mClearedMainQuestList`, `mClearedTutorialQuestList`, `mClearedEndContentsQuestList`), the enemies killed, the area bonuses and area-master ranks of 17 areas, the state of the cycle contents and the newspaper's lists of set quests.

**The quest managers** are where the quests are kept, one manager per `QUEST_TYPE`. Each is a `cQuestManagerBase : MtObject` with an array of tasks, `mQuestTask : MtTypedArray<cQuestTask>`. The manager's constructor registers nine of them (IDA's decompilation of `sQuestManagerExt::sQuestManagerExt` at 0x82c6d0; the class names are DWARF's):

| Manager | Quest type |
| --- | --- |
| `cMainQuestManager` | `QUEST_TYPE_MAIN` |
| `cSetQuestManager` | `SET` |
| `cLightQuestManager` | `LIGHT` |
| `cTutorialQuestManager` | `TUTORIAL` |
| `cCycle01QuestManager` | `CYCLE_01` |
| `cCycle04QuestManager` | `CYCLE_04` |
| `cWorldSettingQuestManager` | value 5, `QUEST_TYPE_NUM`, the same value as `QUEST_TYPE_WORLD_SETTING` |
| `cEndContentsManager` | `END_CONTENTS` |
| `cPawnQuestManager` | `PAWN` |

The two cycle managers share a base, `cCycleQuestManagerBase`. Three of the nine, `cMainQuestManager`, `cCycle01QuestManager` and `cWorldSettingQuestManager`, are known from DWARF (as a local variable's type, and `cMainQuestManager.h` as the file of a call) but are missing from the exported headers, because none of the resource classes the reconstruction starts from needs them.

**The services** do the work the managers share, one per `FUNCTION_TYPE`, each a `cQuestFunctionManagerBase`. The constructor registers thirteen. Some keep resources (`cQuestResourceManager`, `cQuestResourceLoadManager`, `cQuestMemoryPool`), some talk to the server (`cQuestSvRequestManager`, `cQuestSvNoticeManager`), and the rest cover markers, the active quest, deliveries, area release, the party, events and phases (`cQuestMarkerManager`, `cActiveQuestManager`, `cQuestDeliverManager`, `cAreaReleaseManager`, `cQuestPartyManager`, `cQuestEventManager`, `cQuestPhaseManager`) and `cPRTManager`.

Inside a manager, a quest is a **`cQuestTask : MtObject`** (`cQuestTask.h`): one quest a player has ordered or can order. It carries the quest's number (`mQuestId : nQuest::QUEST_ID`, a `u32` wrapped in an object), its schedule (`mScheduleId`) and its parameters (`mTaskParam : cQuestTaskParam`): the board and quest type, base level, area, rewards and order conditions, and whether it is a discovery, has a hint or opens a tutorial guide (`mIsDiscovery`, `mHasHint`, `mIsTutorialGuide`). It also keeps the quest's layout flags (`mLayoutFlagArray`), its delivery items and its object targets. Its progress it keeps twice, once for the player and once for the party leader (`mpMyData`, `mpLeaderData : cQuestPersonalData*`, chosen by `PERSONAL_DATA_TYPE`), because in a party the leader's progress is the one that counts.

A **`cQuestPersonalData`** is that progress. It holds the quest's processes (`mProcessList : cQuestProcess[]`), the purposes announced so far (`mAnnounceLog`), the talk data, and three sets of flags: the quest's own (`mQuestFlag`), those an NPC's script raised (`mQuestFlagFsm`) and the layout's (`mQuestLayoutFlag`). Three booleans say whether the quest is ordered, cleared or cancelled (`mIsOrder`, `mIsClear`, `mIsCancel`).

A **`cQuestTask::cQuestProcess`** is one strand of the quest; a quest may run several side by side. It knows its number (`mProcessNo`), its current block (`mCurrentBlockNo`), its status and its target enemies, and it has two lists of commands: the result commands it runs (`mResultCommandList : QuestCommandList`) and the groups of check commands it waits on (`mCheckCommandGourpList : QuestCommandGroupList`, a list of lists). Each command is an **`nQuest::cQuestCommand`**: an id (`m_usCommand : u16`) and four parameters (`m_nParam01` to `m_nParam04 : s32`), copied from the packet's `CDataQuestCommand` (`cQuestCommand::copy`).

The second tree, the placements, starts at the set manager, which keeps one **`cQuestUnitManager`** per quest on the current stage (`sSetManager::mQuestUnitMgr : MtTypedArray<cQuestUnitManager>`). When a quest comes to the stage, `sSetManager::addQuestList(questId)` builds the path `quest\%08d\q%08d_st%04d` from the quest's number (twice) and the stage's, loads that file as an [rQuestList](../../reference/resource-classes/game-data-other/rQuestList.md) and hands it to `cQuestUnitManager::init(questId, stageNo, pRes)`. This rests on IDA's decompilation of `addQuestList`; DWARF confirms the local variables `path[1024]` and `rQuestList* pRes`.

The file is a tree of its own: an **`rQuestList`** holds stages (`cQuestStage`, `mStageNo`), a stage holds groups (`cQuestGroup`: `mGroupNo`, `mCondition`, `mEraseCondition`), and a group holds sets (`cQuestSet`: `mKind`, `mUnitNo`, `mOmID`, `mpSetInfo`). The unit manager makes a `cQuestUnitGroup` for each group, and the group creates, for each set, either an object (`createOm` → `cOmControl`) or an NPC (`createNpc` → `uControlNpc`).

What decides when a group appears is its layout flag: **a group stands while its flag is on.** `cQuestUnitGroup::updateOm` (0x1c77b0) creates the set's object when `mCondition` is 0 or `sQuestManagerExt::isQuestLayoutFlag(mCondition, questId)` holds, and releases it when `mEraseCondition` is not 0 and that flag is off. The unit's id is `nLayout::createUniqueIDQuestSet(questId, stageNo, groupNo, unitNo)`. This again is IDA's decompilation, since the reconstruction's body is a stub. The files bear the rule out: 1,181 of the 1,201 groups name a condition, and 871 are erased on the same flag ([counts](../../reference/quests/numbers.md#inside-the-placement-files)).

## How a quest advances

This section follows one quest from the moment the server lists it to its completion. It is the heart of the split between the two sides: the server hands the client a step, the client runs it and waits, and the server decides what comes next. In the diagram, boxes are the client's states and the external ones the packets; the dotted edges are the placements the layout flags drive.

```mermaid
--8<-- "diagrams/feature-quest-life.mmd"
```

A process moves through five statuses, an enum DWARF gives, and each status has its own step function:

| Status | Value | Step function |
| --- | --- | --- |
| `STATUS_EXECUTE_COMMAND` | 0 | `moveExecuteCommand` |
| `STATUS_QUEST_PROGRESS` | 1 | `moveQuestProgress` |
| `STATUS_WAIT_PROGRESS` | 2 | `moveWaitProgress` |
| `STATUS_PROCESS_END` | 3 | `moveProcessEnd` |
| `STATUS_ERROR` | 4 | `moveError` |

The step functions are stubs or inlined copies (copies the compiler folded into their callers), so the order below is *[inferred](../../reference/glossary.md#inferred)* from their names, their local variables and the packets:

1. **The list.** The server sends the quests a character can see, one list per type. Each `CDataQuestList` names the quest (`m_unQuestId`), its key and schedule ids, its base level and rewards, its flags and layout flags, and its process states (`m_QuestProcessStateList`). The manager of that type keeps a `cQuestTask` for it.
2. **The order.** When the player takes the quest, the client sends `cQuestSvReqQuestOrder`, and `S2C_QUEST_ORDER_RES` answers with the process states. `setupProcessState(const CQuestProcessState*)` copies each into a `cQuestProcess`: its process, sequence and block numbers (`m_usProcessNo`, `m_usSequenceNo`, `m_usBlockNo`), its work values, its check command groups and its result commands.
3. **Execute.** The process first runs its result commands, the things that happen when a step begins. There are 98 `result*` functions, each taking the command's four parameters under DWARF's names; examples are `resultQstLayoutFlagOn(flagNo, ...)`, `resultEventExec(stageNo, eventNo, jumpStageNo, jumpStartPosNo)` and `resultHandItem(itemId, itemNum, ...)`; others set flags (`resultQstLayoutFlagOn(flagNo, ...)`, `resultMyQstFlagOn(flagNo, ...)`), jump stages (`resultStageJump(stageNo, startPos, ...)`), announce (`resultSetAnnounce(announceType, ...)`), add markers (`resultAddMarkerAtDest(stageNo, x, y, z)`) and shift phases (`resultShiftPhase(phaseId, ...)`). This is where the two trees meet: a layout flag a result turns on makes the matching groups of the quest's `rQuestList` appear (`resultQstLayoutFlagOn` calls `cQuestTask::onLayoutFlag`, a rendered body).
4. **Check.** The process then waits on its check commands, the conditions that end the step. There are 210 check commands, numbered 1 to 210 in the client's table (entry 0 is empty), such as `checkTalkNpc(stageNo, npcId, ...)`, `checkDieEnemy(stageNo, groupNo, setNo, ...)` and `checkHaveItem(itemId, itemNum, ...)`; others test a scene hit (`checkSceHitIn(stageNo, sceNo, ...)`), the stage (`checkStageNo(stageNo, ...)`), a flag (`checkMyQstFlagOn(flagNo, ...)`) or a cleared quest (`checkIsMainQuestClear(questId, ...)`). `checkDieEnemy` is rendered and shows how a check works: it is false on another stage, and otherwise asks `sSetManager` whether the set, or the whole group when `setNo` is negative, has been killed. The checks come as a list of lists, which suggests that one group of checks passing is enough *(inferred from the type `QuestCommandGroupList` and `executeCommandListGroup(cmdListGroup, pExecuteFunc)`; its copy is inlined)*.
5. **Progress.** When a check passes, `moveQuestProgress` tells the server through `cQuestSvReqQuestProgress` (its locals: `isSoloParty`, `isMainQuest`, `canProgress`, `canLeaderProgress` and the request), which goes out as `C2S_QUEST_PROGRESS_REQ` (`m_unKeyId`, `m_unQuestScheduleId`, `m_usProcessNo`, `m_unProgressCharacterId`). In a party only the leader's progress counts (`cQuestSvReqLeaderQuestProgress`, `mIsLeaderOnly`, `LEADER_ONLY_COMMAND_CHECK_TABLE`).
6. **The answer.** `S2C_QUEST_PROGRESS_RES` (`m_ucQuestProgressResult`, `m_QuestProcessStateList`), or `S2C_QUEST_PROGRESS_NOTICE` for a party member, carries the next blocks, and the process executes again (`callbackProgress(errorCode)`, whose locals walk the new `CQuestProcessState`s). A process with nothing left ends (`STATUS_PROCESS_END`), and the server's `S2C_QUEST_COMPLETE_NOTICE` closes the quest with its reward counts.

One link in this chain is missing: which command id selects which function. The dispatchers `executeCheckCommand(const cQuestCommand*)` and `executeResultCommand(const cQuestCommand*)` are an inlined copy and a stub, and DWARF does not name the table between them. IDA finds the two tables, `pCheckfuncTable` and `pResultfuncTable`, which select a function by the command's number; [the reference](../../reference/quests/lists-and-orders.md#check-and-result-commands) gives their addresses and the commands the client runs on its own. Of the 309 command functions with code (211 `check*`, the 210 commands and the helper `checkNewTalkNpcCore`, and 98 `result*`), 233 have rendered bodies and 76 are stubs.

The NPCs' own scripts take part in the loop too. A quest NPC's [rAIFSM](../../reference/resource-classes/ai-and-fsm/rAIFSM.md) both reads and writes the quest's flags: its orders check them (`checkMyQuestFlag`, 10 orders in `n0005.fsm` of quest 1) and raise them (`MainQstFlagOn`, 7), and the quest's checks then read what the script raised (`checkMyQstFlagOnFromFsm`, `cQuestPersonalData::mQuestFlagFsm`). So an NPC can move a quest on simply by finishing its own scene.

## Listing, ordering and clearing

This section tells how a character comes to see a quest, why the client may refuse to let it be ordered, and what the client remembers once it is cleared. It matters to anyone serving quests: the client holds no quest of its own, so every quest it shows, and every quest it refuses, follows from the lists the server sends. [Quest lists, order conditions and clears](../../reference/quests/lists-and-orders.md) gives every handler, condition and command with its address.

**Three kinds, one shape.** A main quest, a tutorial quest (the personal quests and the job trials) and a world quest (a set quest of one area) arrive in three lists, `GET_MAIN_QUEST_LIST`, `GET_TUTORIAL_QUEST_LIST` and `GET_SET_QUEST_LIST`. Each list entry is the same `CDataQuestList`, and each manager registers it through the same `cQuestManagerBase::registTask`, so the three run their steps alike; only the list, the way they are ordered and what their clear leaves behind differ. A main or tutorial quest is ordered by talking to its NPC: a check of the order block makes the talk show the order screen, and the accept lets the block's check pass, so the client goes straight on to `QUEST_PROGRESS`. A world quest is ordered with `QUEST_ORDER`. The client keeps a listed main quest across stages and servers and drops it only at its completion.

**The order conditions gate the order.** Each list entry carries the quest's [order conditions](../../reference/glossary.md#order-condition): a level, a party of one, a main or tutorial quest cleared, an area master's rank, any trial of a tutorial group cleared. The client tests them itself (`nQuest::getEnableOrderList`) before it lets the quest be ordered. A condition that fails turns the quest's icon to the red no-entry mark and makes the client write that the quest "can no longer progress".

**The cleared lists feed the conditions.** The client tests a cleared quest against its own lists of cleared main and tutorial quests (`sQuestManagerExt::mClearedMainQuestList`, `mClearedTutorialQuestList`). At login, only the lobby's quest notice fills them; later, the client asks the complete list again after each main quest's clear. The diagram shows the login. The arrows are packets between the server and the client, in time order from top to bottom.

```mermaid
--8<-- "diagrams/feature-quest-login-lists.mmd"
```

So a server that sends the lobby notice with empty lists leaves every quest that waits on a clear unorderable after a relog, even though the server itself knows the quest is cleared. A real 2.3 client showed this for main quest 3, which waits on quest 2.

**A clear arrives in a fixed order.** The rewards come first, then the completion. The diagram follows one main quest's clear as a season 3 recording shows it: the client's last progress request, the server's answers in their order, and the client's follow-up requests. The arrows are packets in time order. The 2.3 client has not yet been recorded clearing a quest on an original server, so the order is season 3's.

```mermaid
--8<-- "diagrams/feature-quest-clear.mmd"
```

The item notice before the completion carries the gold and rim as wallet entries, with update type 16 ([Items](items.md#quest-rewards)). `QUEST_COMPLETE_NOTICE` ends the quest. For a main quest, the client then asks its complete list and its main quest list again, which brings the next quest of the line. A world quest's clear instead counts for its area, which a tutorial quest's step can wait on.

## The resources

A quest reads many kinds of file, and almost all of them sit together. A quest's own files are in its archive, named `q%08d` after its number; the lists that span every quest are in `game_common`. The table gives every class a quest reads, with its path and the code that loads it.

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rQuestList](../../reference/resource-classes/game-data-other/rQuestList.md) | 479 in 294 archives | `quest\<8>\q<8>_st<4>` | `sSetManager::addQuestList` |
| [rAIFSM](../../reference/resource-classes/ai-and-fsm/rAIFSM.md) | 249 | `quest\<8>\npc\n<npc>[_st<stage>]`, named by a set's `FsmResource` | the NPC the set creates |
| [rQuestMarkerInfo](../../reference/resource-classes/game-data-other/rQuestMarkerInfo.md) | 660 | `quest\<8>\st<4>_marker_npc`, `_marker_om` | `cQuestMarkerManager` *(inferred from the class names)* |
| [rFieldAreaMarkerInfo](../../reference/resource-classes/stage-and-map/rFieldAreaMarkerInfo.md) | 175 | `quest\<8>\fa<3>_marker_npc`, `_marker_om` | the field map's markers *(inferred)* |
| [rQuestTextData](../../reference/resource-classes/gui-and-text/rQuestTextData.md) | 1,355 | `ui\00_param\quest_text\q<8>_00` | `cQuestResource::loadResource`, as `RES_ID_INFO_DETAIL_00` |
| [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) | 2,739 | `ui\00_message\quest_info\q<8>_00`, `ui\00_message\quest\q<8>`, `...\examine_message\quest\quest_examine_q<8>` | `loadResource` (`RES_ID_INFO_TEXT_00`), `loadMessageData`, `loadExmineData` |
| [rMsgSet](../../reference/resource-classes/gui-and-text/rMsgSet.md) | 1,375 | `ui\00_message\quest\q<8>`, `...\quest_examine_q<8>` | `cTalkMsgData` (`mpQuestMessageData`, `mpQuestExmineData`) |
| [rPawnQuestTalk](../../reference/resource-classes/game-data-other/rPawnQuestTalk.md) | 57 | the [pawn](../../reference/glossary.md#pawn) quests' talk | `loadResource`, as `RES_ID_PAWN_QUEST_TALK` |
| [rSoundStreamRequest](../../reference/resource-classes/sound/rSoundStreamRequest.md) | 46 | `sound\stream\quest\di\jp\q<8>\q<8>_n<npc>` | the voiced lines *(inferred from the path)* |
| [rQuestSequenceList](../../reference/resource-classes/game-data-tables/rQuestSequenceList.md) | 1 | `game_common\quest\QuestSequence` | `cQuestResourceManager::mpQuestSequence` |
| [rJobTutorialQuestList](../../reference/resource-classes/game-data-other/rJobTutorialQuestList.md) | 1 | `game_common\quest\jobTutorialQuestList` | `mpJobTutoQuestList` |
| [rTutorialQuestGroup](../../reference/resource-classes/game-data-other/rTutorialQuestGroup.md) | 1 | `game_common\quest\tutorialQuestGroup` | `mpTutoQuestGroup` (`getTutorialQuestGroup(groupId)`) |
| [rCycleQuestInfo](../../reference/resource-classes/game-data-other/rCycleQuestInfo.md) | 1, and 9 `qci_` archives of messages | `game_common\ui\00_param\cycle_quest\cycle_quest_info`; `qci_<2>_<4>` | `mpCycleQuestInfo`; `cQuestContentResource::initContentCategory` |
| [rJobMasterCtrl](../../reference/resource-classes/game-data-tables/rJobMasterCtrl.md) | | | `mpJobMasterCtrl` (`getJobMasterCtrlData(JobId)`) |
| [rQuestHistoryData](../../reference/resource-classes/gui-and-text/rQuestHistoryData.md) | 1 | `ui\history\history_data_001\...\quest_history_001` | the history screen |
| [rTutorialList](../../reference/resource-classes/game-data-other/rTutorialList.md) | 1 | `tutorial_guide\...\tutorial_guide_list`; each guide names the quest that opens it | the tutorial guide |

The texts and talk of a quest are loaded together, as one object per quest. `cQuestResourceManager` keeps up to 200 loaded quests (`mpQuestResource[200]`), each a `cQuestResource` that holds the quest's name package, its text data, its message and examine talk and its pawn talk. `cQuestResource::loadResource` asks `sArchiveManager` for each of them by the archive `q%08d` and a resource name: `RES_ID_INFO_TEXT_00`, `RES_ID_INFO_DETAIL_00` or `RES_ID_PAWN_QUEST_TALK`. The ELF also formats the names `RES_ID_Q%08d_GMD` and `RES_ID_Q%08d_00_GMD`. This comes from IDA's decompilation and the ELF's strings, since the reconstruction's bodies here are stubs. How a resource name maps to an entry of the archive is the archive's id list ([Archive](../../reference/formats/archive.md)).

**Data classes.** The classes these files hold are under [AI and FSM](../../reference/data-classes/ai-and-fsm/index.md) ([`cAIFSMNode`](../../reference/data-classes/ai-and-fsm/cAIFSMNode.md), [`cAIFSMNodeProcess`](../../reference/data-classes/ai-and-fsm/cAIFSMNodeProcess.md), [`cAIFSMCluster`](../../reference/data-classes/ai-and-fsm/cAIFSMCluster.md)), [Game data (other)](../../reference/data-classes/game-data-other/index.md) ([`cQuestSet`](../../reference/data-classes/game-data-other/cQuestSet.md), [`cQuestGroup`](../../reference/data-classes/game-data-other/cQuestGroup.md), [`cQuestStage`](../../reference/data-classes/game-data-other/cQuestStage.md)) and [Shared](../../reference/data-classes/shared/index.md) ([`cAIObject`](../../reference/data-classes/shared/cAIObject.md), [`nLayout::stLayoutID`](../../reference/data-classes/shared/nLayout.stLayoutID.md), [`cUIResource`](../../reference/data-classes/shared/cUIResource.md)), with classes in 3 more categories.

## Quest numbers

Every file of a quest is found through one number, `nQuest::QUEST_ID::mQuestId : u32`. The ELF builds three kinds of name from it: the archive `q%08d`, the placement `quest\%08d\q%08d_st%04d` and the cycle contents' messages `qci_%02d_%04d`. The files also show a convention the code never states: over the 1,371 numbered archives, the leading digits of the number group the quests by kind. The [numbers reference](../../reference/quests/numbers.md) has the counts per prefix and the evidence for each:

| Prefix | Archives | Group *(inferred; the quests' names, [quest names](../../reference/names/quests.md), bear it out for the trials `60`, the fort battles `9000` and the test quests `2999`)* |
| --- | --- | --- |
| `0000`, `0002` | 30, 25 | main quests of season 1 and season 2 |
| `20aa`, `2099`, `2100`, `2101` | 203, 18, 100, 101 | world quests, by region `aa` |
| `2999` | 11 | test quests |
| `3020`, `4000`, `4020` | 40, 300, 198 | quest-board (light) quests |
| `5000`, `5010`, `5020` | 4, 11, 16 | end contents |
| `6000`, `6001`-`6012`, `6020`, `6021` | 31, 25, 94, 32 | tutorials: [vocation](../../reference/glossary.md#job) trials, region trials `60rr`, season 2's |
| `7000`, `7002` | 5, 4 | world-setting quests: placements, no text |
| `8020` | 57 | pawn quests |
| `9000`, `9002` | 48, 18 | cycle contents (fort defence, raids) |

The client itself does not read these digits. No rendered body and no string in the ELF compares a quest number by range. A quest's type in memory is simply the manager that holds it, and the server decides that by the list it sends the quest in. The table is therefore the files' naming convention, not a rule of the client. It has been checked against every list that names a quest: the main quests are the only numbers in the quest history, the tutorial lists hold only `60` numbers, and the pawn talk is only in `8020`.

## Types and categories

The quest system sorts quests in several ways at once, and each sorting is an enum in `nQuest` that DWARF gives ([all of them, with their values and the code that names each](../../reference/quests/enums.md)). Two of them count the same quest types differently, one for the client and one for the server, which matters to anyone reading the packets.

- **`QUEST_TYPE`** is the client's numbering, and it selects a manager: `MAIN` 0, `SET` 1, `LIGHT` 2, `TUTORIAL` 3, `TIME_LIMITED` 4, `WORLD_SETTING` 5 (`QUEST_TYPE_NUM` is also 5: the first five are the types a player sees), `CYCLE_01` 6, `CYCLE_04` 7, `END_CONTENTS` 8, `CCYCLE_SUB_CATEGORY` 9, `PAWN` 10, `DEBUG_TOOL` 11. `cQuestTask::getQuestType` answers it, and the code branches on it. `cQuestTask::orderQuest` treats `SET` and `LIGHT` apart; `checkEmDieLight` tests `LIGHT` and `PAWN`, and `checkHaveItemAllBag` tests `LIGHT`; the cycle checks (`checkIsEndCycle`, `checkIsFailedCycle`, `checkIsInterruptCycle`) ask both cycle managers. A main quest cannot be cancelled: `nQuest::cGUIListData::isEnableCancel` is false for `MAIN`, in a body proven equivalent to the ELF's code.
- **`SV_QUEST_TYPE`** is the server's numbering, with other values: `LIGHT` 1, `SET` 2, `MAIN` 3, `TUTORIAL` 4, `TIME_LIMITED` 5, `CYCLE_CONTENTS` 6, `CYCLE_CONTENTS_QUEST` 7, `WORLD_MANAGE` 8, `TIME_GAIN` 9. A request carries it (`cQuestSvRequest::mQuestType`, and `sQuestManagerExt::requestGetQuestCompleteList(SV_QUEST_TYPE)`, which clears `mIsGetQuestClearList` for `SV_QUEST_TYPE_MAIN`), and `S2C_GET_QUEST_COMPLETE_LIST_RES` answers with its `m_ucQuestType`.
- **`QUEST_UI_DISP_TYPE`** is the GUI's grouping: `MAIN`, `SET`, `LIGHT`, `TUTORIAL`, `PAWN`.
- **`QUEST_TEXT_TYPE`** names the kind of each text in a quest's `.qtd`: `NAME`, `ORDER`, `PURPOSE`, `FIND_INFO`, `FIND_INFO_DETAIL`, `CONTENTS_DETAIL`, `REWARD_NAME`, `GM_INFO`, `SAY_PATTERN`. It is the one type every quest file carries, and which texts a quest has follows its group ([text types](../../reference/quests/numbers.md#text-types)).
- **The cycle contents** have a category (`CYCLE_CONTENTS_CATEGORY`: `FORT_DEFENSE` 1, `RAID_BOSS` 3), a sub-category (`FORT_DEFENSE_NORMAL` 1001 to `SHRINE` 1004, `RAID_FOREST` 3002 to `RAID_ZULU_SECOND` 3006), a type and a period. The `qci_` archives are named by category and sub-category, and one of them, `qci_03_3007`, has a sub-category this build's enum lacks.

The remaining enums describe who may take a quest and what it gives. **Order conditions** (`ORDER_CONDITION_TYPE`: maximum level, job level, solo, a main or tutorial quest cleared, area-master rank, partner pawn, ...) say who may order a quest, and `RET_DISABLE_ORDER_CONDITION_TYPE` is the bit set of reasons an order is refused. **Rewards** are typed by `QUEST_REWARD_TYPE` (fixed, select, random, repeat, ...). **Announcements** (`QUEST_ANNOUNCE_TYPE_ACCEPT`, `CLEAR`, `FAILED`, ...), **markers** (`MARKER_DISP_TYPE`) and **notices** (`NOTICE_TYPE`, 49 values from `TALK_END` 0 to `ONE_OFF_GHATER` 48, and `NOTICE_TYPE_MAX` 64) complete the set.

Tutorial quests show how a type and the files work together. They are a type in memory (`QUEST_TYPE_TUTORIAL`, held by `cTutorialQuestManager`), and the files also record which quests belong to it. `tutorialQuestGroup.tqg` puts 11 of them in two groups (of 10 and 1), for the order conditions `ORDER_CONDITION_TYPE_TUTOR_QUEST_GROUP_01` and `_02` *(inferred from the names)*; `jobTutorialQuestList.jtq` lists the 14 vocation trials (`cQuestResourceManager::getJobTutorialQuestNum`); and `sQuestManagerExt::mClearedTutorialQuestList` holds the ones cleared.

## Client side and server side

Putting the pieces together, each side decides its own part of a quest, as far as the evidence reaches.

**The client decides** what stands where on a stage once a flag is on (the `rQuestList` groups), what an NPC does and says (its FSM and its conversation), what the map marks, what text a quest shows and whether a check command passes. It also holds the order conditions and their messages (`ORDER_CONDITION_TYPE`, `cOrderCondition::loadConditionInfo`), which it tests before it asks the server *(inferred from `RET_DISABLE_ORDER_CONDITION_TYPE`, the reasons an order is refused)*.

**The server decides** which quests a character has and of which type (the lists), the steps and their conditions (the process states and their commands), the progress (it answers every `QUEST_PROGRESS_REQ`), the flags it sends and the rewards. The packets show how much of the conversation is the server's: 70 server-to-client packet classes in the exported headers have `QUEST` in their name, covering orders, progress, completion, cancelling, the lists of every type, the leader's progress, priority quests, the area hints and the schedule, against 45 client-to-server ones, the requests those answers reply to.

**The evidence stops** in three places. How the server picks the commands is outside the client. Which command id is which function is in a table DWARF does not name. And how a server reply reaches a manager is in the packet handlers, which are only partly recovered: `cNetGameServer`'s 59 quest methods with code have 53 rendered bodies (`getMainQuestList`, `getSetQuestList`, `getTutorialQuestList`, ...), but of the 823 `OnPacket_*` handlers (`cSeedGameSvConnection`, `cNetGameServer`) only 44 are proven equivalent to the ELF's code ([Network](../architecture/network/index.md)).

## Two quests, file by file

Two quests make the rest concrete: a short tutorial on one stage and the first main quest, which moves across two. Both show the same pattern, a handful of placements switched by flags, scripts that move the NPCs, and texts named by the quest's number.

### A tutorial quest: 60000001, "Fighter Tactics Trial: Break Attack"

Quest `60000001` is in group `6000`, a vocation trial: it is the first entry of `jobTutorialQuestList.jtq` and of group 1 in `tutorialQuestGroup.tqg`. Its archive `quest/q60000001.arc` holds ten entries:

| Entry | Class | Unpacked bytes |
| --- | --- | --- |
| `quest\60000001\q60000001_st0550` | rQuestList | 5,411 |
| `quest\60000001\npc\n0529_st550` | rAIFSM | 6,227 |
| `quest\60000001\st0550_marker_npc`, `_marker_om` | rQuestMarkerInfo | 56, 136 |
| `ui\00_param\quest_text\q60000001_00` | rQuestTextData | 100 |
| `ui\00_message\quest_info\q60000001_00` | rGUIMessage | 2,027 |
| `ui\00_message\quest\q60000001` | rGUIMessage, rMsgSet | 3,125, 1,308 |
| `ui\00_message\examine_message\quest\quest_examine_q60000001` | rGUIMessage, rMsgSet | 2,043, 690 |

Its texts (`q60000001_00.qtd`) give the story the player reads. The `NAME` is "Fighter Tactics Trial: Break Attack" and the `ORDER` "In order to learn the fundamentals of combat, challenge the trial of the Training Chapel". Nine `PURPOSE`s follow, from "Speak with Wilson in Training Chapel" through "Defeat the Cyclops" to "Report back to Renton in the White Dragon Temple". Each entry names its message by index (`MsgGmdIdx` 0 to 10).

Its placements (`q60000001_st0550.qst`, stage 550, the Training Chapel) put that story on the stage in eight groups. Group 1 (condition flag 163) places NPC 547, Wilson, with no script. Group 2 (flag 947) places NPC 529, an Arisen Corps soldier, with the script `quest\60000001\npc\n0529_st550`. Groups 3 to 8 each place the same message object (`mOmID` 522570, set information [`cSetInfoOmText`](../../reference/data-classes/stage-and-map/cSetInfoOmText.md), comment "クエスト指定メッセージOM", a message object the quest names) under flags 939, 926, 1635, 956, 1637 and 1638, each erased when its flag goes off. That one object stands for each purpose in turn is *inferred* from the six flags against the purposes.

The rest follows the same pattern. Its markers (`st0550_marker_npc.qmi`) put group 1 at (324.8, 1.4, -1199.9) and group 2 at (754.4, 1.5, -1253.3) on the stage "Training Chapel". Its script (`n0529_st550.fsm`) checks the quest's flag (`checkMyQuestFlag`, 3 orders), changes the NPC's thinking (`SetChangeThink`, 3) and walks it (`SetGoto`, `SetGotoTarget`), each order naming quest 60000001. In memory, `cTutorialQuestManager` holds its `cQuestTask` once the server lists it in `S2C_GET_TUTORIAL_QUEST_LIST_RES` (`m_unStageNo`, `m_TutorialQuestList`). Its steps, and so which flag turns on when, come with its process states from the server and are in no file.

### A main quest: 00000001, "Resolutions and Omens"

Quest `00000001` is in group `0000`. It is `SeqNo` 0 in `QuestSequence.qsq` and the first entry of the quest history (image 1, sort 1). Its archive is larger than the tutorial's, with 18 entries: two placements, six scripts, two marker files, the text data, three message packages, two conversations and two voiced lines.

Its texts set the scene: the `NAME` is "Resolutions and Omens", the `ORDER` "Gritten Fort is being raided by the Orc army / Join battle with Leo and Iris as reinforcements", and the two `PURPOSE`s "Make your way to Gritten Fort with Leo and Iris", then "Defeat all Orcs in the fort".

Its placements span two stages. On stage 101, two groups under flag 284 (and erased on 284) place NPC 5, Leo (script `quest\00000001\npc\n0005`, `ThinkIndex` 100, job level 1, at (-96330.4, 3369.0, -100313.2)), and NPC 6, Iris (`n0006`). On stage 423, one group under flag 1277 places Talcott (1901), Cyrus (1900), and Iris and Leo again, with their stage 417 scripts (`n0006_st417`, `n0005_st417`).

Its voice is one stream request per speaking NPC, `sound\stream\quest\di\jp\q00000001\q00000001_n0005` and `_n0006` *(inferred from the paths)*. Leo's script (`n0005.fsm`) shows an NPC driving the quest: among `SetGoto` (10), `SetChangeThink` (8), `SetMotion` (6) and `CallMessage` (6) orders it has 10 `checkMyQuestFlag` and 7 `MainQstFlagOn`, so Leo walks, talks and raises the quest's flags as the story moves on. In memory, `cMainQuestManager` holds the quest after `S2C_GET_MAIN_QUEST_LIST_RES` (`CDataMainQuestList`, whose `m_Param` is the quest's `CQuestList`), and once it is cleared it joins `sQuestManagerExt::mClearedMainQuestList`.

## Sources and method

The classes, members, enums and parameter names come from DWARF, through the exported headers under [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/): the managers (`sQuestManagerExt.h`, `cQuestManagerBase.h`, `cQuestResourceManager.h`), the task and its placements (`cQuestTask.h`, `cQuestUnitManager.h`, `rQuestList.h`), the enums (`nQuest.h`) and the packets (`Protocol/PacketData/Quest.h`, `Protocol/UserSession/S2C.h` and `C2S.h`). The bodies and their counts come from the reconstruction the [Home](../../index.md) page names.

The files are every file under the client's `quest/` folder and the lists of `game_common/quest/`, `ui/history/` and `tutorial_guide/`, read through [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s JSON. The extractor names some fields its own way (`SetQuestInfo`, `QuestSetInfoNpc`); this page gives DWARF's names where both exist.

IDA's decompilation of the PS4 ELF (the managers' registration, `addQuestList`, `updateOm`, `loadResource`) and the ELF's strings (the path formats) corroborate only.
