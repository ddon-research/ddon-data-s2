# Quest kinds, offers and releases

The [Quests](quests.md) page follows one quest through the client: its classes, its steps and its files. This page steps back to the quest system as a player meets it. The game has seven kinds of quest that a player can take, each held by its own manager in the client and each listed by its own packet; an NPC offers a quest only when the server has given that NPC something to say about it; and a clear can open parts of the game the character could not use before. A reader who serves quests to the 2.3 client needs all three, because the client does none of them on its own.

!!! warning "Partial"
    The managers, enums and packet names are [DWARF](../../reference/glossary.md#dwarf)'s. Which manager the client builds, and how a talk turns into an order window, come from [IDA](../../reference/glossary.md#ida)'s decompilation of the PS4 [ELF](../../reference/glossary.md#elf), which corroborates. The order of packets comes from runs of the real 2.3 client against a server and from season 3 captures; each statement says which.

## The kinds a player meets

The client keeps its quests in nine managers under `sQuestManagerExt`, one per `QUEST_TYPE` ([The construction](quests.md#the-construction)). Seen from the game, they are seven kinds of quest plus two that the player never takes directly. The picture puts each kind beside the place a player meets it, the manager that holds it in memory and the list the server sends to fill that manager. An arrow means "fills" or "leads to"; the dashed boxes are the two kinds that have no manager of their own.

![Seven rows, one per kind of quest. Main quests, through an NPC's talk, held by cMainQuestManager, filled by GET_MAIN_QUEST_LIST. Personal quests and trials, through an NPC's talk, held by cTutorialQuestManager, filled by GET_TUTORIAL_QUEST_LIST. World quests, through an area's NPCs, held by cSetQuestManager and cWorldSettingQuestManager, filled by GET_SET_QUEST_LIST and GET_WORLD_MANAGE_QUEST_LIST. Board quests, at the board of each base, cLightQuestManager, GET_LIGHT_QUEST_LIST. Pawn lot quests, through a pawn's talk, cPawnQuestManager, GET_LOT_QUEST_LIST. Grand Missions, through the Lestania News and the Entry Board, the two cycle managers, the cycle state list and the fort and raid notices. Extreme Missions, through NPCs and the Entry Board, cEndContentsManager, GET_END_CONTENTS_GROUP. Below, dashed: time-limited quests, a contents-board tab with no manager; and the large delivery of 2.3, its own talk state and packets. At the bottom: every manager orders, progresses and completes through the same packets.](../../diagrams/feature-quest-systems.svg)

**Main quests** (`QUEST_TYPE_MAIN`, `cMainQuestManager`) tell the story. A player takes the next one by talking to its NPC, and the client keeps it across stages and servers until its clear. **Personal quests and trials** (`TUTORIAL`, `cTutorialQuestManager`) are the tutorials and the vocation trials; they are ordered the same way, and `rTutorialQuestGroup` groups some of them for the order conditions. **World quests** (`SET`, `cSetQuestManager`) belong to one area and are ordered with `QUEST_ORDER`. Beside them, the **world-setting quests** (`WORLD_SETTING`, `cWorldSettingQuestManager`) are never seen as quests: they only switch the [layout flags](../../reference/glossary.md#layout-flag) and quest flags that dress a stage, which is why their archives hold placements and no text ([Quest numbers](quests.md#quest-numbers)).

**Board quests** (`LIGHT`, `cLightQuestManager`) are the game's ボードクエスト, offered on the board at each base. The official site of the time describes two sorts: hunts, which end when the enemies are defeated, and deliveries, which end once the items are put in the delivery box. Each board row (`cLightQuestInfo`) carries its target as an enemy, an item or an item delivery (`LIGHT_QUEST_TARGET`), with an enemy group, an item, a level and a count. The board's order goes through `uGUIQuestBoard::moveEvent` to `cLightQuestManager::requestOrderQuest`, and the board also offers to clear every board quest at once for [GP](../../reference/glossary.md#gp) (`requestGpCompleteLightQuest`, `LIGHT_QUEST_GP_COMPLETE`).

**Pawn lot quests** (`PAWN`, `cPawnQuestManager`) are offered by a [pawn](../../reference/glossary.md#pawn) in conversation (`cTalkStatePawnQuest`), drawn by lot (`LOT_QUEST_TYPE_PAWN`). A row is a hunt or a delivery. Their talk is the 57 `rPawnQuestTalk` files of the `8020` archives.

**Grand Missions** are the two cycle managers. `cCycle01QuestManager` holds the fort defence of Gritten Fort, with its war level and four sub-categories (`FORT_DEFENSE_NORMAL` to `SHRINE`); `cCycle04QuestManager` holds the raid bosses (`RAID_FOREST` to `RAID_ZULU_SECOND`). A cycle runs through four periods, `PREPARATION`, `HOLDING`, `RANKING` and `RECEIVING`, which match the four phases the players' wiki of the time names for a Grand Mission (preparation, the operation, the analysis of results and the reward distribution). The player enters one from the Lestania News or the [Entry board](entry-board.md), and the client reads its texts from `rCycleQuestInfo`. A third manager, `cCycleQuestSubCategoryManager`, is not a kind: it holds one sub-category's tasks inside either cycle.

**Extreme Missions** (`END_CONTENTS`, `cEndContentsManager`) are the timed missions given by a few NPCs and the Entry board. They are timed quests (`SV_QUEST_TYPE_TIME_GAIN`), with groups that include a time attack and a clan dungeon (`END_CONTENTS_GROUP`). The client asks for them through `cTalkStateEndQuest::routineGetInfo` and the contents executor, both reaching `GET_END_CONTENTS_GROUP`.

Two more lists have no manager. **Time-limited quests** are a tab of the contents board (`uGUIContentsBoard` tests `QUEST_TYPE_TIME_LIMITED`), filled by `GET_TIME_LIMITED_QUEST_LIST`. The **large delivery** (大口納品) is new in 2.3: the PC client has a packet group of its own for it, `INFINITY_DELIVERY`, with six requests and their answers, a talk state `cTalkStateInfinityDeliver` and a message file `ui\00_message\ui\infinity_delivery`, none of which the PS4 build 02020005 has. Japanese patch notes of season 3.2 only *add menus* for it, at an NPC and in the game menu's Quest entry, which suggests the event already ran before; which NPC opens it in 2.3 is open.

Every manager, whatever its kind, then uses the same three exchanges: an order (or an accepted talk), progress requests as checks pass, and the completion notice. The [Quest list reference](../../reference/quests/lists-and-orders.md) gives each list's handler.

## How an NPC offers a quest

A quest listed by the server is not yet offered by anyone. The client opens an NPC's order window only for a quest that holds **talk data** for that NPC: a `nQuest::cTalkData` with the NPC's number, kept in the quest's progress (`cQuestPersonalData::mTalkData`). When the player talks to an NPC, the talk's first state asks the quest manager whether any quest has talk data for this NPC (`sQuestManagerExt::isHaveEnableQuestTalk` and `getOnlyOneQuestTalkScheduleId`, both through `cQuestTask::getTalkData`); with none, the NPC says its own lines. With some, `setOrderUI` shows the order window if the talk data asks for it (`mIsDispOrderUI`). This comes from IDA's decompilation of the PS4 build.

Talk data is created in two places only (`cQuestPersonalData::addTalkData`): from the quest list's quest log, whose talk list (`m_QuestLog.m_QuestTalkInfoList`) the client copies when it registers the quest, and from the result command `QstTalkChg` (result 10), which a block runs to give an NPC a talk. The check that opens the window, `checkNpcTalkAndOrderUi` (check 26), only sets the window's flag on talk data that already exists; it creates none. Its sibling `checkNpcTouchAndOrderUi` (check 27) does create it. So a quest whose order block checks a talk with an NPC, and that gives that NPC no talk data, can never be ordered by talking: the NPC keeps its generic lines. A real 2.3 client showed exactly this for the third main quest until its list carried the talk: then Leo's talk opened the order window with the quest's name, its recommended level, its condition ("Clear main quest The Slumbering God") and its rewards, and Accept went on as the diagram shows.

The diagram follows that offer as the real 2.3 client sent it. Arrows are packets in time order, notes what the client does between them; no `QUEST_ORDER` packet goes out, because accepting lets the order block's check pass.

```mermaid
--8<-- "diagrams/feature-quest-offer.mmd"
```

When an order condition fails, the window still opens, and shows the failing condition in red with Accept greyed: a real 2.3 client showed this for the fourth main quest at Iris, whose condition is level 5 in any vocation. The NPC's minimap icon is then the red no-entry mark.

## A quest's state as the client keeps it

The client does not keep one state per quest. It keeps a task with three booleans (`mIsOrder`, `mIsClear`, `mIsCancel`) and, inside, processes with their own five statuses ([How a quest advances](quests.md#how-a-quest-advances)). Seen from the player, the states below follow from those booleans and the packets; the diagram is *[inferred](../../reference/glossary.md#inferred)* from them. An arrow is the event that moves a quest; red is the state in which the client refuses to go on.

```mermaid
--8<-- "diagrams/feature-quest-state.mmd"
```

A refused quest shows "can no longer progress" in the client's text, and returns to orderable only when the inputs of its order conditions change: a new list, a level, or the cleared list. The cleared list is the trap. The client fills its lists of cleared main and tutorial quests from the lobby's quest notice at login (`JOIN_LOBBY_QUEST_INFO_NTC`) and from `GET_QUEST_COMPLETE_LIST`, and a main quest cannot be cancelled (`nQuest::cGUIListData::isEnableCancel`). At logout a quest under way falls back to its last checkpoint, which the server decides.

## Rewards and the order of a clear

A clear arrives as a burst of notices before the completion itself ([A clear arrives in a fixed order](quests.md#listing-ordering-and-clearing)). In the season 3 captures, every quest clear that paid money did so with one item notice of update type 16 holding two wallet entries, gold and rim, each with the new balance and the amount added; main quests and a board quest used the same type. The job experience follows, the player's first and then one notice for each of the player's own pawns, all with the same amount for a main quest. A real 2.3 client run showed the chat lines that follow: "950 G obtained", "150 R obtained", "Gained 200 JP". Items that go to the reward box instead are counted by `REWARD_BOX_LIST_NUM_NTC` and collected later, each collection with an item notice of the same type 16.

## Releasing contents

Some parts of the game stay closed until a quest opens them: a menu entry, a facility, a kind of content. The client keeps them as a set of bits, the **released contents**, which the server fills at login and extends with `CHARACTER_CONTENTS_RELEASE_ELEMENT_NTC`. A quest can release one itself: its result command 81 (`resultReleaseAnnounce`) sets the bit and shows the announcement `RELEASE_CONTENT_<n>`. The 2.3 client knows 54 contents by name in `release_content.gmd`; a season 3 login of a new character already held 22. [Released contents](../../reference/released-contents.md) lists them with the menus each one greys out.

## What is still open

- Whether a board delivery clears through `DELIVER_ITEM` and `DECIDE_DELIVERY_ITEM` or through a progress request: the chain from the board to `uGUIQuestDelivery` is not traced.
- Which NPC opens the large delivery in 2.3, and whether an event of it ran in 2.3 at all.
- What the Extreme Mission groups `01` and `02` stand for, and the game's own name for the pawn lot quests.
- The packets a Grand Mission or an Extreme Mission exchanges once it starts: the season 3 captures hold only one or two streams of each, and no raid at all.

## Sources and method

The managers and the talk data come from the PS4 build's DWARF and IDA's decompilation (`sQuestManagerExt`'s constructor, `isHaveEnableQuestTalk`, `getTalkData`, `addTalkData`, `checkNpcTalkAndOrderUi` and the command tables), the 2.3 names from the PC client's strings. The order of the offer and the order windows come from runs of the real 2.3 client against a server; the rewards from the season 3 captures; the game's names from the official site of the time and the players' wikis. The PC client's large delivery is in its strings and packet list only.
