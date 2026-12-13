# Quest lists, order conditions and clears

What the client does with each [quest](../glossary.md#quest) list the server sends, which conditions it tests before it lets a quest be ordered, where it keeps the quests a character has cleared, and which check and result commands it runs on its own. A reader who serves quests to the client, or who follows a quest through the client in IDA, looks things up here; [Quests](../../explanation/features/quests.md#listing-ordering-and-clearing) explains how the parts fit together.

Every address is a function or table of the PS4 ELF (build 02020005), named by its symbols in [IDA](../glossary.md#ida). IDA corroborates; the class and member names are [DWARF](../glossary.md#dwarf)'s. A row marked *not seen in a real client* rests on the code alone.

## The quest kinds and their lists

The server names a quest's kind by the list it sends the quest in. The three kinds a character meets first share one shape: each list entry is a `CDataQuestList` with its process states, and each manager registers it through `cQuestManagerBase::registTask`, so the steps, `QUEST_PROGRESS` and the clear work the same way for all three. Only the list, the manager and the cleared list differ.

| Kind | List the server sends | Registered by | Ordered by | Cleared list |
| --- | --- | --- | --- | --- |
| Main (`QUEST_TYPE_MAIN`) | `S2C_GET_MAIN_QUEST_LIST_RES`, read by `sQuestManagerExt::callbackGetMainQuestList` 0x824720 | `cMainQuestManager::registTask` 0x2DAB40 | an NPC's talk (below); the client sends `QUEST_PROGRESS` on block 1 and no `QUEST_ORDER` | `mClearedMainQuestList` |
| Tutorial (`QUEST_TYPE_TUTORIAL`): the personal quests and the job trials, numbers from 60000001 | `S2C_GET_TUTORIAL_QUEST_LIST_RES` for the stage asked, read at 0x2EAD90 | `cTutorialQuestManager::registQuestList` 0x58DDE0 | as a main quest | `mClearedTutorialQuestList` |
| World, a set quest (`QUEST_TYPE_SET`), numbers from 20000000 | `S2C_GET_SET_QUEST_LIST_RES` for the distribute id asked, read at 0x2EA7D0 | `cSetQuestManager::registQuestList` 0x56C420; `cQuestTask::setSetQuestDetail` gives the task the distribute id as its area | `QUEST_ORDER`, answered with the process states | none: its clear counts for its area (below) |

- **A main quest is ordered by talk.** The check `checkNpcTalkAndOrderUi` (26) makes the NPC's talk show the order screen. The accept (`uGUIQuestInfo::eventDecide`, `sQuestManagerExt::reqQuestOrder` 0x81E2C0) only marks the quest's sync data, after which the check passes.
- **A main quest stays listed.** The client keeps a listed main quest across servers and stages, and drops it only at its completion (`sQuestManagerExt::callbackQuestComplete` 0x8226B0).
- **A world quest's clear counts for its area.** As a set quest's task clears (`cQuestTask::callbackClear` 0x5531C0), it reports its area to `sQuestManagerExt::notifyClearSetQuest` 0x80C640. The check `checkSetQuestClearNum` (32, 0x1AF0B0) tests that area, whatever the count. *Not seen in a real client.*
- **A [world-manage quest](../glossary.md#world-manage-quest)** (`SV_QUEST_TYPE_WORLD_MANAGE`, numbers from 70000000) places NPCs and objects and has no text. `S2C_GET_WORLD_MANAGE_QUEST_LIST_RES`, read at 0x2EB250, carries each one's [layout flags](#layout-flags).

## Order conditions

A list entry carries the quest's [order conditions](../glossary.md#order-condition), each `{ type, param01, param02 }` of `nQuest::ORDER_CONDITION_TYPE`. Before it lets a quest be ordered, the client tests them in `nQuest::getEnableOrderList` 0x62C8B0, which first calls `getEnableOrderList_0` 0x62CB00 for the conditions on the player's own character and party. The result is a bit set of `RET_DISABLE_ORDER_CONDITION_TYPE`; any bit set disables the order.

| Type | Enumerator | What the client tests | Bit when it fails |
| --- | --- | --- | --- |
| 1 | `MAX_LEVEL` | the highest level among the character's jobs | |
| 2 | `JOB_LEVEL` | a job's level | |
| 3 | `SOLO` | a party of one | |
| 6 | `MAIN_QUEST_CLEAR` | `sQuestManagerExt::isClearedMainQuest(param01)` 0x816250 | 0x10 |
| 7 | `TUTORIAL_QUEST_CLEAR` | `isClearedTutorialQuest(param01)` | 0x20 |
| 8 | `END_QUEST_CLEAR` | `isClearedEndContents(param01)` | 0x40 |
| 9 | `AREAMASTER_RANK` | the area master's rank of area `param01` is at least `param02` | 0x80 |
| 10 | `SOLO_WITH_PAWN` | the player alone, pawns allowed | 0x100 |
| 11 | `TUTOR_QUEST_GROUP_01` | `isClearedTutorialQuestGroup(1)`: any quest of group 1 cleared | 0x200 |
| 12 | `TUTOR_QUEST_GROUP_02` | `isClearedTutorialQuestGroup(2)` | 0x400 |
| 14 | `PARTNER_PAWN` | the partner pawn is in the party | 0x8000 |

The tutorial groups are `game_common/quest/tutorialQuestGroup.tqg`. Group 1 holds the job trials: 60000001, 60000005, 60000008 to 60000011, 60000017 to 60000019 and 60200050. Group 2 holds 60000016, "Crafted Token of the Heart".

**A failed condition shows twice.** While a condition fails, `cQuestTask::canProgress` 0x551E20 is false. The quest's minimap icon turns to the red no-entry mark, and `cQuestTask::move` 0x5516E0 writes system log 213, `syslog_quest_cannot_progress` ("… can no longer progress"). A real 2.3 client showed both for a main quest whose condition of type 6 failed.

## The cleared lists

`sQuestManagerExt` keeps the cleared main, tutorial and end-contents quests. The order conditions read these lists, so a list the server leaves empty makes every quest that waits on a clear unorderable.

| What writes them | When | Handler |
| --- | --- | --- |
| `S2C_QUEST_JOIN_LOBBY_QUEST_INFO_NTC`: `m_MainQuestIdList` and `m_TutorialQuestIdList` replace the lists | at login; nothing else fills them at a login | `sQuestManagerExt::callbackJoinLobbyQuestInfo` 0x825AC0, registered in `sQuestManagerExt`'s constructor |
| `S2C_GET_QUEST_COMPLETE_LIST_RES`, by its `m_ucQuestType` (an `SV_QUEST_TYPE`): type 3 the main quests, type 4 the tutorial quests | after a clear | `sQuestManagerExt::callbackGetQuestCompleteList` 0x817160 |
| `sQuestManagerExt::finalGame` 0x810890 | at the game's end | clears them |

The client asks `GET_QUEST_COMPLETE_LIST` (`requestGetQuestCompleteList` 0x8104C0) with type 9, `TIME_GAIN`, at every stage load (`sQuestManagerExt::loadStage`). It asks type 3 only after a main quest's clear, from `cMainQuestManager::callbackClear` (the call at 0x2DAD30), which also asks `GET_MAIN_QUEST_LIST` again. A real 2.3 client sent both: 18 bytes for type 9, and 22 and 26 bytes for type 3 with one and two quests.

## Check and result commands

A process's commands select their functions by number from two tables of 16-byte entries: `cQuestTask::cQuestProcess::pCheckfuncTable` at 0x237AC60 and `pResultfuncTable` at 0x237A630. DWARF does not name the tables; IDA does. Entry 0 of each is empty, so the check commands are numbered 1 to 210 and the result commands 1 to 98; the 211th `check*` function with code, `checkNewTalkNpcCore` 0x1ABC00, is a helper no entry holds, and `checkTalkNpcCore`, which the header declares, has no definition.

The client runs these commands without asking the server, so a server need not serve anything for them:

| Number | Command | Address | What it does |
| --- | --- | --- | --- |
| check 26 | `checkNpcTalkAndOrderUi` | 0x1AEA10 | sets the talk data's `mIsDispOrderUI`, so the NPC's talk shows the order screen (`setOrderUI` 0x827AF0) |
| check 32 | `checkSetQuestClearNum` | 0x1AF0B0 | a world quest of the area cleared |
| check 89 | `checkDiePlayer` | 0x1B17C0 | the player's own character is dead |
| check 107 | `checkIsLogin` | 0x1B1FD0 | the character has logged in |
| check 159 | `checkCraft` | 0x1B2E80 | returns true: a step that waits on a craft passes at once |
| result 37 | `resultDontSaveProcess` | 0x1B52F0 | returns true and does nothing |
| result 48 | `resultReturnCheckPoint` | 0x1B58E0 | sets the process's `mIsReturnCheckPoint`, which `executeProcess` 0x1AA450 reads |
| result 51 | `resultSetDiePlayerReturnPos` | 0x1B5B30 | sets where a dead player stands up (`sQuestManagerExt::setBarricade` with the stage, start position and scene) |
| result 55 | `resultResetCheckPoint` | 0x1B5F80 | does nothing |

The client keeps no checkpoint of its own across a relog: the process states in the lists decide where each process resumes.

## Layout flags

A [stage](../glossary.md#stage)'s quest groups stand while their [layout flag](../glossary.md#layout-flag) is on ([how a group stands](../../explanation/features/quests.md#the-construction)). The flags reach the client two ways:

- **In the lists.** Each `CDataQuestList` carries the quest's `QuestLayoutFlagList`, which `cQuestTask::setLayoutFlagSetInfoList` 0x54DE50 stores. A world-manage quest's entry carries the flags of what it places, such as Leo in the Audience Chamber (flag 1218 of 70000001).
- **By result commands.** A block's results turn flags on and off as the client receives the block: `resultQstLayoutFlagOn` (16) and `resultQstLayoutFlagOff` (17) on the quest's own flags, through `cQuestTask::onLayoutFlag` 0x54E0B0, and `resultWorldManageLayoutFlagOn` (41) and `resultWorldManageLayoutFlagOff` (42) on a world-manage quest's.

`cNetGameServer::getQuestLayoutFlag` 0x34EEF0 asks the server for a quest's flags.

## The packets of a clear

| Packet | Client code | What the client does |
| --- | --- | --- |
| `S2C_QUEST_COMPLETE_NOTICE` | read at 0x2ED1A0 | ends the quest; a main quest leaves its list (`callbackQuestComplete` 0x8226B0) and `cMainQuestManager::callbackClear` asks the lists again |
| `C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ` | sent at 0x19B8750 by `cNetGameServer::questCompleteFlagClear` 0x34ED10 | asks the server to drop the quest's "just completed" mark; the answer is read at 0x2ECEF0 |
| `S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE` | read at 0x2EC7E0 | a block's work list (`sQuestManagerExt::callbackQuestProgressWorkSave` 0x8232C0) |

The rewards come before `QUEST_COMPLETE_NOTICE`, in an item notice of their own ([Items](../../explanation/features/items.md#quest-rewards)).
