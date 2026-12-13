# What a quest's author gives the client

A quest is written twice: once in the client's files, which nobody can change, and once in what a server sends, which is where a quest's author works. This page is for that author. It says what the client already holds for a quest, what it expects the server to send, and which of the client's rules make a quest that looks right on paper stall in the game. It builds on [Quests](quests.md), which follows one quest through the client, and on [Quest kinds, offers and releases](quest-kinds.md).

!!! warning "Partial"
    The packet classes and members are [DWARF](../../reference/glossary.md#dwarf)'s. What the client does with them, how talk data is made and when an enemy counts as found, comes from [IDA](../../reference/glossary.md#ida)'s decompilation of the PS4 [ELF](../../reference/glossary.md#elf), which corroborates. The cases where a quest stalled were seen in runs of the real 2.3 client against a server.

## Two halves of one quest

The picture puts the two halves side by side. On the left are the client's files for a quest: its placements on each stage, its NPCs' scripts, its texts and markers, the tables every quest shares, and the command tables built into the executable. In the middle is what the server sends for the same quest. On the right is what the player sees once both meet. A solid arrow is what one part causes in another; a dashed arrow is a constraint the files set on what the server may send.

![Three columns. The client's files: rQuestList per stage, with groups on layout flags; rAIFSM per NPC, which raises the quest's flags; the texts and talk by the quest's number; the markers and the stage list; the enemy, item and experience tables; the check and result command tables in the executable. What the server sends: the list entry with number, schedule, level, rewards and order conditions; the talk data that says which NPC offers it; the blocks of check and result commands; the flags and layout flags per block; the enemy sets with the quest's number; the clear with wallet, experience and releases. In the game: the NPC offers the quest; NPCs and objects appear; a check passes and the client sends progress; the rewards and the completion notice; and in red, a step that never ends. Dashed constraints: the layout flag numbers must exist in the placement files, the command ids must be 1 to 210, and an enemy set without the quest's number never counts as found.](../../diagrams/feature-quest-authoring.svg)

**What the client holds.** Every quest the game shipped has an archive named after its number, `q%08d`, with its placements, scripts, markers and texts ([The resources](quests.md#the-resources)). A server can only use quests whose number has such an archive: a number the client lacks loads no text and places nothing. The placements say which NPCs and objects stand on a stage under which [layout flag](../../reference/glossary.md#layout-flag), and the NPCs' scripts raise and test the quest's own flags. None of that can be changed from the server; it can only be switched on.

**What the server sends.** For each quest the server sends one list entry, a `CDataQuestList`, and, as the quest advances, its blocks. The diagram shows the parts an author fills in and how the client turns two of them into talk data. A filled diamond is a part of the packet; a dashed arrow is what the client makes from it.

```mermaid
--8<-- "diagrams/feature-quest-authoring-classes.mmd"
```

- **The entry** names the quest (`m_unQuestId`), its schedule (`m_unQuestScheduleId`, the server's number for this offer of the quest), its base level, gold, experience and rim, the NPC that orders it (`m_unOrderNpcId`), its [order conditions](../../reference/glossary.md#order-condition), its flags and layout flags, its enemies and its delivery items.
- **The quest log** inside the entry carries the announcements so far and the **talk list** (`m_QuestTalkInfoList`), one `CDataQuestTalkInfo` per NPC with a talk number.
- **The blocks** (`CDataQuestProcessState`) each hold groups of check commands and a list of result commands, each command an id and four parameters (`CDataQuestCommand`). The ids index the client's two tables: 210 checks and 98 results ([Check and result commands](../../reference/quests/lists-and-orders.md#check-and-result-commands)).

## The rules that make a quest stall

Each rule below was met in a real 2.3 client: the quest looked complete to the server and did not move in the game.

**An NPC offers a quest only through talk data.** The order window opens only for a quest holding talk data for the NPC spoken to, and talk data comes only from the quest log's talk list or from the result command `QstTalkChg` (result 10). A block that waits on a talk with the order window (check 26, `checkNpcTalkAndOrderUi`) needs one of the two for the same NPC, or the NPC keeps its own lines and the quest can never be taken by talking ([How an NPC offers a quest](quest-kinds.md#how-an-npc-offers-a-quest)).

**A layout flag shows only what the placement files hold.** A result command that turns on a layout flag makes the groups of the quest's `rQuestList` that name that flag appear; a flag no group names shows nothing, and a group whose erase flag goes off disappears ([The construction](quests.md#the-construction)). Turning flags off and on again in a different order hides an NPC that an earlier block had placed until the block that places it is sent again.

**An enemy counts as found only if it carries the quest's number.** The checks "enemy found" (check 36, `checkIsEnemyFound`) and its order variant (check 68, which also needs the quest's order conditions to pass) look on the given stage and layout group for an enemy whose quest number is the quest's own. It passes when such an enemy is in battle mode, that is when it has noticed the player and turned to fight, or when it is dead, either in its model or in its context (the record of the enemy that the server and the party share). Notices that only tell the client an enemy died (`ENEMY_DIE_NTC`) or a group was destroyed (`ENEMY_GROUP_DESTROY_NTC`) set neither, so a quest step that waits on "found" does not end when enemies are removed by such a notice before the player reaches them. A context notice that marks the enemy's context dead with the quest's number does satisfy it ([Enemies](enemies.md#when-an-enemy-counts-as-found)).

**An order condition is tested against the client's own lists.** A condition that needs a cleared quest reads the client's cleared lists, which only the lobby's quest notice and the complete list fill; a server that knows a quest is cleared and sends those lists empty leaves the next quest unorderable ([Listing, ordering and clearing](quests.md#listing-ordering-and-clearing)). A level condition shows in red in the order window and greys out Accept.

**A clear is a step, not a state.** The rewards, the experience and the completion notice arrive as the answer to the last progress request ([Rewards and the order of a clear](quest-kinds.md#rewards-and-the-order-of-a-clear)). A server that marks a quest cleared without sending them leaves the character without its rewards or its level.

**A release needs its announcement.** A content opened by a quest needs either the release notice or the result command 81, which also shows the announcement ([Releasing contents](quest-kinds.md#releasing-contents)).

## What an author can rely on

The client's side is fixed and the same for every quest of a kind, so a quest copied from the game's own data behaves as the original did once its list entry, talk list and blocks are sent in the original's order. The quest numbers tell the kind ([Quest numbers](quests.md#quest-numbers)), the placement files tell which flags place what, the NPC scripts tell which quest flags they raise, and the text files give the purposes that a block's announcement shows. What the files do not hold, and an author has to supply from other sources, is the order of the blocks and their commands: the client never had them.

## Sources and method

The packet members are DWARF's (`Protocol/PacketData/Quest.h`). The talk data's making and use, and the enemy-found check, are IDA's decompilation of the PS4 build (`addTalkData`, `getTalkData`, `checkNpcTalkAndOrderUi`, `checkIsEnemyFound`, `sContextManager::isDeadEnemy`, the handlers of the two enemy notices). The stalls were met in runs of the real 2.3 client against a server: an NPC with no talk data, an enemy-found step after enemies were removed by notice, the cleared list after a relog, and an NPC hidden by a flag step.
