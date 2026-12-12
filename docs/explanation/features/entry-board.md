# Entry board, quick party and raids

How the client finds strangers to play a content with: the entry board, where a player posts a recruitment for a scheduled content and others join it; the quick party, where the server matches players for a main [quest](../../reference/glossary.md#quest) or an area; and the raid boss's notices. All three end in a [party](parties.md) and use its request mechanism (a wrapper, a request slot, a reader, a handler); this page names their own classes, [packets](../../reference/glossary.md#packet) and steps. For readers who know the [game logic](../architecture/game-logic.md), the [network layers](../architecture/network/index.md) and [Quests](quests.md), whose cycle and end contents the board recruits for.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The matching's 22 classes (the 16 entry-board menus in `cMenuEntryBoard.h`, `uGUIEntryBoard`, `uGUIEntryBoardInfo`, `uGUIEntryBoardRecruit`, `uGUIEntryBoardPopRecruit`, `uGUIQuickParty`, `uGUIQuickPartyCancel`) hold 199 methods with code: 134 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 65 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). Its 18 requests have 9 rendered wrappers; its 35 answers have no out-of-line `ReadPacket` (each is inlined in its reader) and all 35 readers are stubs, so every member order on this page is DWARF's declaration order, not a read. The content chooser `cMenuContentsExecutor::initContentsExecutor` and `moveContentsExecutor` are stubs, read here in [IDA](../../reference/glossary.md#ida) (corroboration only).

## At a glance

| | Client side | Server side (packets) |
| --- | --- | --- |
| Which contents a board recruits for | the cycle and end contents' schedules ([Quests](quests.md)); the board's kind (`cMenuContentsExecutor::CONTENTS_TYPE`) | the boards' entries: `S2C_ENTRY_BOARD_ITEM_LIST_RES` (`m_ullID`, `m_EntryItemList`: `CDataEntryItem`) |
| A recruitment | the one being made or read (`nNet::stEntryBoardItemInfo`: `memberNum`, `memberNumMin`, `entryId`, `password[13]`, `comment[109]`, `pawn`, `jobLevelMin`, `jobLevelMax`) and the search filter (`mEntryBoardFilterParam : CEntryBoardItemSearchParameter`) | `CDataEntryItem`: `m_unID`, `m_Param : CDataEntryItemParam`, `m_EntryMemberList`, `m_usBoardRequiredAvgItemRank`, `m_usTimeOut`, `m_unLeaderPartyId` |
| Who joined and who is ready | `sNetworkExt::mEntryBoardReady` | `S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE` (`m_bEntryFlag`, `m_MemberData`: `m_usID`, `m_bIsReady`, `m_CharacterListElement`), `..._READY_NOTICE`, `..._UNREADY_NOTICE`, `..._LEAVE_NOTICE` (`m_unLeaveType`) |
| The quick party | the request (`mQuickPartyType : nNet::QUICK_MATCH_TYPE`, `mQuickPartySetting : CQuickPartyMatching`, `mQuickQuestName`) | `S2C_QUICK_PARTY_REGISTER_RES` (`m_usTimeoutSec`), `..._REGISTER_NTC` (`m_unPartyId`), `..._READY_NTC` (`m_unMaxMember`, `m_unPawnNum`, `m_usTimeoutSec`) |
| A raid boss | | `S2C_RAID_BOSS_NOTICE`, `..._INFO_NOTICE` (`m_unRaidBossID`, per region `m_unRagionNo`, `m_unVital`), `..._PLAY_START_NOTICE`, `..._POINT_NOTICE` |
| The screens and their words | `uGUIEntryBoard`, `uGUIEntryBoardInfo`, `uGUIEntryBoardRecruit`, `uGUIEntryBoardPopRecruit`, `uGUIEntryBoardSearch`, `uGUIQuickParty`: one `.gui` each, `uGUIQuickParty` with a `.gmd` | |

So the client holds the menus and its own draft and filter; the server holds the boards, every recruitment on them, who has joined, the timers, and the matching.

## The construction

The board is a set of menus over the party's request mechanism; its own classes are the menus and the terms they send. This section describes them from the menu that opens a board.

A board opens through **`cMenuContentsExecutor : cMenuBase`** (`cMenuEntryBoard.h`), the menu that starts a content. Its `initContentsExecutor(contentsType, openType, contentsScheduleId)` is told where the player came from: an NPC, the menu, the newspaper or an invitation (`CONTENTS_OPEN_TYPE`). Its body is a stub here, but IDA's decompilation (at 0x14d710) shows that each way in finds the board differently. A cycle content becomes `nNetSv::CONTENT_TYPE_CYCLE` and asks `sQuestManagerExt::setCycleContentEntryNpcId` for the board's NPC (`mNpcId`). From the menu, it takes the content type the quest manager noted, `sQuestManagerExt::mNowCallEntryBoardContentsType`. From an invitation, it reads a 64-bit value whose high half is the content type (3 cycle, 4 end) and whose low half is the schedule *([inferred](../../reference/glossary.md#inferred): IDA's reads of an `sNetworkExt` field; that this value is the board id `m_ullBoardID` is inferred from the shape)*. DWARF's locals name what it builds from them: `boardId : u64`, `scheduleId`, `contentType : nNetSv::E_CONTENT_TYPE`.

Once open, the board is 16 menu classes in `cMenuEntryBoard.h`, most of them rendered, and each is one request with its wait. Two are views: `cMenuEntryBoardItemList(boardId, solo)` lists a board's recruitments, and `cMenuEntryBoardItem(boardId, type, info, solo)` shows one, to create it, read it or join it (`TYPE`: `CREATE`, `INFO`, `JOIN`). The rest follow a recruitment's life *(who uses which: inferred from the names)*. The leader creates it, recreates it, edits its comment or lifts its password (`cMenuCreateEntryBoardItem`, `cMenuRecreateEntryBoardItem`, `cMenuEditCommentEntryBoardItem`, `cMenuReleasePassEntryBoardItem`); players join, leave or invite others (`cMenuJoinEntryBoardItem`, `cMenuLeaveEntryBoardItem`, `cMenuInviteEntryBoardItem`, `cMenuEntryBoardInvite`); the members and the open places are shown (`cMenuEntryBoardMember(MemberList, RecruitList, num)`, `cMenuEntryBoardRecruit`); and the recruitment is extended, readied, started or fetched (`cMenuExtendEntryBoardItem`, `cMenuReadyEntryBoardItem`, `cMenuStartEntryBoardItem`, `cMenuGetEntryBoardItem`).

What the leader sets travels in six `CData` classes (`Protocol/PacketData/EntryBoard.h`). The recruitment's terms are a **`CDataEntryItemParam`**: whether it has a password (`m_bPasswordOn`) and allows [pawns](../../reference/glossary.md#pawn) (`m_bPawnOn`), the job levels it takes (`m_nBottomEntryJobLevel`, `m_nTopEntryJobLevel`), the item rank it requires (`m_usRequiredItemRank`, `m_ucItemRankType`, `m_unItemRankCheckRoleType`), how many members it needs (`m_usMinEntryNum`, `m_usMaxEntryNum`), a comment, and the jobs wanted in each slot of the party (`m_EntryRecruitList`, each a `CDataEntryRecruitData` with `m_usID` and `m_EnableJobList`, a list of `CDataEntryRecruitJob` with one `m_ucjob` each). The other side, a player looking for a recruitment, fills a **`CDataEntryBoardItemSearchParameter`**: the groups, the leader's name, a rank range, a job, no password and an item-rank range.

Two neighbours use the same machinery. The quick party (`QuickParty.h`) has a matching record of its own: a `CDataQuickPartyMatching` carries two parameters and the wish for balanced jobs and levels (`m_unParam1`, `m_unParam2`, `m_bIsJobBalance`, `m_bIsLevelBalance`, `m_bIsLeader`), and `cNetGameServer` keeps the kind of quick party (`mQuickPartyType`), its setting and the quest's name. Its screens are `uGUIQuickParty` and `uGUIQuickPartyCancel` (in `uGUIPopPartyList.h`).

The raid boss (`RaidBoss.h`) is a boss with regions of its own. A `CDataRaidBossUnitInfo` names the boss and its regions (`m_unRaidBossID`, `m_RegionInfoList`), and each `CDataRaidBossRegionInfo` gives a region's number and remaining vitality (`m_unRagionNo`, `m_unVital`) *(inferred from the names)*. The notice and the start of a raid are cycle contents and sit in `Quest.h`: `CDataRaidBossNoticeData` and `CDataRaidBossPlayStartData`, with `m_unRaidBossType`, `m_unPlayTimeSec`, the clear-time bonuses and the region-break rewards. The client also sends `C2S_SET_RAID_BOSS_INFO_REQ(in_UploadInfo)`, a `CDataRaidBossUploadInfo`; DWARF declares that class but never defines it, and the PC client has no sender for this request among its 501 client packets, so its fields are still open.

## How a recruitment advances

This section follows a recruitment from its post to the party it becomes, then the two other routes into a content: the ready check and the quick party.

```mermaid
--8<-- "diagrams/feature-entry-board-flow.mmd"
```

1. **The content.** `cMenuContentsExecutor` fixes the content type and schedule (above).
2. **The list.** `cNetGameServer::getEntryBoardItemList(BoardID, Offset, Num)` (request slot 396, its index in the game server's table of pending requests, [Parties](parties.md) explains it; the packet adds the filter, `C2S_ENTRY_BOARD_ITEM_LIST_REQ(in_ID, in_Offset, in_Num, in_SearchParam)`) brings `S2C_ENTRY_BOARD_ITEM_LIST_RES`, kept whole as `mpEntryBoardItemListPacket`.
3. **Create or join.** The leader posts `C2S_ENTRY_BOARD_ITEM_CREATE_REQ(in_BoardID, in_strPassword, in_Param)` (`createEntryBoardItem(BoardID, Password, Param)`, slot 394) and gets the item back (`S2C_ENTRY_BOARD_ITEM_CREATE_RES`: `m_ullBoardID`, `m_EntryItem`); a player joins with `C2S_ENTRY_BOARD_ITEM_ENTRY_REQ(in_BoardID, in_EntryID, in_strPassword)`. A leader may change the terms (`..._INFO_CHANGE_REQ`), lock them (`..._INFO_LOCK_REQ`), extend the time (`..._EXTEND_TIMEOUT_REQ`, slot 402, from `cMenuExtendEntryBoardItem`), invite characters (`..._INVITE_REQ(in_CharacterIds)`), start early (`..._FORCE_START_REQ`, slot 401, from `cMenuStartEntryBoardItem`) or post again (`..._RECREATE_REQ`).
4. **The notices.** Members joining and leaving (`..._CHANGE_MEMBER_NOTICE`, `..._LEAVE_NOTICE`), the remaining time (`..._TIMEOUT_TIMER_NOTICE`), the count of members (`..._RESERVE_NOTICE`: `m_unNowMember`, `m_unMaxMember`, a full board *(inferred from the names)*) and the terms changing (`..._INFO_CHANGE_NTC`) come from the server.
5. **The ready check.** `S2C_ENTRY_BOARD_ITEM_READY_NOTICE` (`m_unMaxMember`, `m_usTimeOut`) asks every member; `cMenuReadyEntryBoardItem::moveReadyEntryBoardItem` (rendered) calls `readyEntryBoardItem()` once and then reads `mStatus[400]` each frame, returning success and setting `sNetworkExt::mEntryBoardReady` on `NET_STAT_SUCCESS` and cancelling on `NET_STAT_ERROR` once the error dialog closes. `..._UNREADY_NOTICE` cancels the check.
6. **The party.** `S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE` (no fields beyond the error) ends the board's part; the party's own notices follow ([Parties](parties.md)).

### The ready check

The entry board, the quick party and a party's own ready check share one menu, `cMenuReadyCheck::initEntryFlow` (rendered), which sends `C2S_PARTY_INVITE_ENTRY_REQ` (slot 48) or `C2S_QUICK_PARTY_ENTRY_REQ` (slot 57) by the way the party formed (`sNetworkExt::MATCH_TYPE`: `INVITE`, `QUICK`, `ENTRYBOARD`) *(the choice between them inferred from the two calls in one function)*.

### The quick party

The player registers for a main quest or an area (`nNet::QUICK_MATCH_TYPE`: `MAIN_QUEST`, `AREA`, `NEWSPAPER`): `C2S_QUICK_PARTY_REGISTER_REQ(in_ContentType, in_Num, in_QuickPartyMatching)` or, for a scheduled quest, `C2S_QUICK_PARTY_REGISTER_QUEST_REQ(in_QuestScheduleId, in_QuickPartyMatching)`. The server answers with a waiting time (`S2C_QUICK_PARTY_REGISTER_RES`: `m_usTimeoutSec`), names the party it found (`..._REGISTER_NTC`: `m_unPartyId`) and starts the ready check (`..._READY_NTC`: `m_unMaxMember`, `m_unPawnNum`, `m_usTimeoutSec`); each player enters (`C2S_QUICK_PARTY_ENTRY_REQ`, slot 57) or refuses (`C2S_QUICK_PARTY_REFUSE_NTC`), and `cNetSessionManager::cancelQuickMatch` withdraws (`C2S_QUICK_PARTY_CANCEL_NTC`). The content types `CONTENT_TYPE_QUICK_PARTY_MAIN_QUEST` and `_AREA` (`nNetSv::E_CONTENT_TYPE`) match the two kinds *(inferred from the names)*.

## The resources

The matching reads no data file of its own: its screens are GUI archives ([rGUI](../../reference/resource-classes/gui-and-text/rGUI.md) layouts, [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) words), and the contents it recruits for are the quests' ([`rCycleQuestInfo`](../../reference/resource-classes/game-data-other/rCycleQuestInfo.md) and the quest lists: [Quests](quests.md)). Measured in the raw client:

| Screen class | Archive | Files |
| --- | --- | --- |
| `uGUIEntryBoard`, `uGUIEntryBoardInfo`, `uGUIEntryBoardRecruit`, `uGUIEntryBoardPopRecruit`, `uGUIEntryBoardSearch` | `ui/<class>.arc` | one `.gui` each |
| `uGUIQuickParty` | `ui/uGUIQuickParty.arc` | a `.gui` and a `.gmd` |

A grouping by name would put [rDungeonMarker](../../reference/resource-classes/stage-and-map/rDungeonMarker.md) (2 files) here, but its members are a dungeon [stage](../../reference/glossary.md#stage)'s warp groups (`mWarpStageNo`, `mTargetStageNo`, `mTargetGroupNo`), a stage's file, which [Stages, travel and the area master](world.md) lists.

**Data classes.** The classes these files hold are under [GUI and text](../../reference/data-classes/gui-and-text/index.md) ([`nGUI::OBJECT`](../../reference/data-classes/gui-and-text/nGUI.OBJECT.md), [`nGUI::INSTANCE`](../../reference/data-classes/gui-and-text/nGUI.INSTANCE.md), [`nGUI::VARIABLE`](../../reference/data-classes/gui-and-text/nGUI.VARIABLE.md)).

## Types and categories

The enums are DWARF's ([all of them, with the code that names each](../../reference/entry-board/enums.md)):

- **`cMenuContentsExecutor::CONTENTS_TYPE`**: `NONE_CONTENTS_TYPE` -1, `CYCLE_CONTENTS_TYPE` 0, `END_CONTENTS_TYPE` 1: the two contents a board recruits for, the cycle contents and the end contents of [Quests](quests.md); **`CONTENTS_OPEN_TYPE`**: `NPC_OPEN`, `MENU_OPEN`, `NEWS_PAPER_OPEN`, `INVITATION_OPEN`, where the board was opened.
- **`cMenuEntryBoardItem::TYPE`**: `ENTRY_BOARD_ITEM_TYPE_CREATE`, `_INFO`, `_JOIN`, the three uses of one recruitment screen.
- **`nNet::QUICK_MATCH_TYPE`** (above) and **`nNetSv::PLAY_START_TYPE`**: `PLAY_START_NORMAL`, `PLAY_START_CYCLE_CONTENTS`.
- **`uGUIEntryBoardRecruit::JOB_ROLE`**: `ROLE_00` to `ROLE_02`, three roles a recruitment slot can ask for, unnamed in DWARF.
- **`uGUIEntryBoardInfo::CURSOR_STATE`** and **`DISP_STATE`**, and each screen's `PR` and guide bits: the screens' own states.

## Client side and server side

Putting the pieces together, each side decides its own part of the matching, as far as the evidence reaches.

- **The client decides** which content it opens a board for, what it shows, and what it asks: the terms of a recruitment, the filter of a search, ready or not.
- **The server decides** which boards and recruitments exist, who may join (the password, the level and item-rank terms are sent to it, `in_strPassword`, `in_Param`), how long a recruitment and a ready check last (`m_usTimeOut`, `m_usTimeoutSec`), when a board is full, which strangers a quick party matches and how many pawns fill it (`m_unPawnNum`), and a raid boss's vitality per region. The ELF holds no server code: the matching's rules are outside it *(inferred from the request and answer members)*.
- **Where the evidence stops:** all 35 readers are stubs, so the wire order of every answer is unread; the raid boss's upload payload has no definition in DWARF; the board's NPC and the cycle contents' schedules are the quest manager's ([Quests](quests.md)).

## Two recruitments, packet by packet

Two recruitments make the rest concrete, one from each side of the board.

### A leader posts and starts

1. `createEntryBoardItem(BoardID, Password, Param)` on slot 394: `C2S_ENTRY_BOARD_ITEM_CREATE_REQ` carries the board, the password and a `CDataEntryItemParam` (its job-level range, its minimum and maximum of members, and per slot the jobs it wants, `m_EntryRecruitList`).
2. `S2C_ENTRY_BOARD_ITEM_CREATE_RES` returns `m_ullBoardID` and the stored `CDataEntryItem` (its `m_unID`, the leader's party `m_unLeaderPartyId`, `m_usTimeOut`).
3. Each joiner arrives as `S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE` (`m_bEntryFlag` true, `m_MemberData`); the leader starts early with `C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ` (slot 401).
4. `S2C_ENTRY_BOARD_ITEM_READY_NOTICE` starts the ready check; every member's `cMenuReadyEntryBoardItem` answers (slot 400), and `S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE` makes the party.

### A player searches and joins

1. `getEntryBoardItemList(BoardID, Offset, Num)` on slot 396, with the filter `mEntryBoardFilterParam` (`m_unJob`, `m_unRankMin`, `m_unRankMax`, `m_bIsNoPassword`, ...).
2. `S2C_ENTRY_BOARD_ITEM_LIST_RES` lists the recruitments (`m_EntryItemList`), each with its members and terms; the screen shows them (`uGUIEntryBoard`, `uGUIEntryBoardInfo`).
3. `C2S_ENTRY_BOARD_ITEM_ENTRY_REQ(in_BoardID, in_EntryID, in_strPassword)` asks to join; `S2C_ENTRY_BOARD_ITEM_ENTRY_RES` answers with the item. Leaving is `C2S_ENTRY_BOARD_ITEM_LEAVE_REQ` (slot 398, `leaveEntryBoardItem`).

## Sources and method

- The classes, members, enums and parameter names: the exported headers under [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`cMenuEntryBoard.h`, `cNetGameServer.h`, `nNet.h`, `sNetworkExt.h`, `uGUIEntryBoard*.h`, `uGUIQuickParty.h`, `uGUIPopPartyList.h`, `Protocol/PacketData/EntryBoard.h`, `QuickParty.h`, `RaidBoss.h`, `Quest.h`, `Protocol/UserSession/S2C.h`); [the packets](../../reference/entry-board/packets.md) and [the enums](../../reference/entry-board/enums.md).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names. IDA 9.5's decompilation of the ELF on a private copy, read-only, for `initContentsExecutor`.
- The GUI files: the raw client's file names.
