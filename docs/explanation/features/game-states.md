# Game states and flags

At any moment the client is in many states at once: on a stage of some kind, perhaps in a party, with quests under way, perhaps watching an event, perhaps dead. This page sorts them. It asks, for each state, which variable of the client holds it, what decides it, and whether a server can see it in the packets. That last question matters to anyone who serves the client, because some states are told to the server by the client and some are decided by the server itself, and the two kinds deserve different trust.

!!! warning "Partial"
    The variables, predicates and enums are [DWARF](../../reference/glossary.md#dwarf)'s; what each predicate compares comes from [IDA](../../reference/glossary.md#ida)'s decompilation of the PS4 [ELF](../../reference/glossary.md#elf), checked by shape against the PC 2.3 client, and corroborates only. The counts of packets come from recordings of the real 2.3 client against a server and from season 3 captures.

## The kind of stage

The broadest state is the kind of [stage](../../reference/glossary.md#stage) the character stands on, because the client lets different things happen in a lobby, a field or a town. One number decides most of it: the stage's `mType` in the stage list, `rStageList` (`stage_list.slt`). `aStage::load` copies it into the stage's own `mStageType` once, and every later question reads that copy. The diagram shows where each kind comes from. A diamond is a source the client reads; an arrow is a value it takes from that source.

```mermaid
--8<-- "diagrams/feature-states-stage-kind.mmd"
```

No enum in DWARF names the values; the names below are those of the predicates that test them (`sAreaExt::isLobby`, `isField`, `isSafeArea`), and the counts are over the 371 rows of the 2.3 stage list:

| `mType` | Kind | Stages in 2.3 | What it changes |
| --- | --- | --- | --- |
| 0 | none | 3: the movie (150), the ending (151) and character creation (160) | no character is created there (`isDisableCreateCharacter`) |
| 1 | [lobby](../../reference/glossary.md#lobby) | 10, among them the White Dragon Temple (200), the Arisen's Room (211) and the Clan Hall (210) | the lobby music; no job actions |
| 2 | field | 11: Lestania (100 to 102) and the open fields | the field's rules (`isField`) |
| 3 | safe area | 55: the town interiors and houses | no job actions (`isJobActArea`) |
| 4 | everything else | 292, mostly dungeons; also any stage missing from the list | the default |

Finer kinds come from elsewhere. Each stage's own information file, `rStageInfo` (`.sti`, in the stage's archive), has a word of flag bits that the client tests one by one: my room (`0x4000`), the craft room (`0x100`), a solo stage (`0x80`), a party-only stage (`0x8000`), a large-party stage (`0x10`), a stage where pawns revive (`0x40`) and others. A few kinds are numbers written into the code: Lestania is stages 100 to 102, the training room is 212, and 48 stage numbers form the "houses" of the warp list. The clan base is the only kind the server decides: a stage is a clan base when its id is in the clan base list of the server's game settings (`m_ClanBaseStageList`; [Game settings](game-settings.md)).

No predicate exists for a dungeon, a town, an arena or an Extreme Mission as such: those are type 4 or type 3 stages that the client does not single out.

## The states inside the world

Beside the stage, the client keeps several states that change while the character stands on one stage. They do not form one state machine: an event plays in a lobby or a field, a quest progresses during an event, a party is independent of everything. The diagram shows the ones that pair up into an entry and an exit, each with the packet that marks it. A box is a state; an arrow is the packet or event that moves it; red is the state in which the character cannot act.

```mermaid
--8<-- "diagrams/feature-states-context.mmd"
```

| State | Held by (DWARF) | Marked by | Who decides it |
| --- | --- | --- | --- |
| An event or cutscene plays | `aStage::mEventBusy`, `mExecEventId` | `EVENT_START_NTC` from `aStage::move_event`, `EVENT_END_NTC` from `aStage::finishEvent` | the client tells the server |
| A quest is under way | `sQuestManagerExt::isActiveQuest`, `isPlayMainQuest` | `QUEST_ORDER`, `QUEST_PROGRESS`, `QUEST_COMPLETE_NTC` | the server |
| Timed content is playing | `sQuestManagerExt::isCycleContentsPlayNow` | `PLAY_ENTRY`, `PLAY_START`, `PLAY_END` | the server |
| In battle | `sSoundManager::mBattleState` (`NORMAL`, `BATTLE`, `WIN`, `ESCAPE`) | no packet | the client alone |
| Dead or dying | `uDDOModel::isDeadDying` | `CHARACTER_DEAD_NOTICE` from `cStateLiveInjured::move`; a revive request | the client tells; the server answers the revive |
| In a party | the session manager | `PARTY_CREATE`, `JOIN`, `LEAVE` | the server |
| In a menu, a shop, a talk | the GUI | no packet for opening or closing | the client alone |

Three things in the table surprise a reader who expects one state at a time.

**An event is a window, not a mode.** In recordings of the real 2.3 client, all 58 event windows were paired, start and end, and inside them the client kept sending its context, pings, party messages and quest progress. A quest step can end during an event.

**Battle has no packet.** The battle state drives the music and some GUI (`sGUIExt::isBattle`), and the client never sends it. The nearest packets are the enemy group entry and exit notices (`INSTANCE_ENEMY_GROUP_ENTRY` and `LEAVE`), which mean the player walked into or out of an enemy group's area, not that a fight began.

**A revive request is not proof of a death.** The client sends the penalty revive request not only after a death but also from `aStage::load` and `sGame::setContextStage`, at a stage load.

## Flags

The word *flag* means three different things in the client, and a server touches all three.

- **Quest flags** belong to one quest: its own (`cQuestPersonalData::mQuestFlag`), those an NPC's script raised (`mQuestFlagFsm`) and its layout flags (`mQuestLayoutFlag`), which decide which groups of the quest's placements stand on a stage. The server sends them in the quest list and its result commands set more ([Quests](quests.md#the-construction)).
- **Stage flags** are the `.sti` bits above and the map's own flags in `rStageMap` (`.smp`), fixed in the files.
- **Released contents** are a set of bits per character that opens menus and facilities ([Released contents](../../reference/released-contents.md)); the server fills them at login and a quest can add one.

## What a server can see

Put together, the states fall into two groups. The stage, the area, the party, the quests and the timed content are **decided by the server**: it places the character, answers the party and quest requests and starts the content, so it knows them without asking the client. The event and death states are **told by the client**: the server learns them only from the client's notices, which a modified client could leave out or invent. A server that wants to rule on what a client may do in a given state can trust the first group; the second is only an observation. Battle, menus and shops are neither: nothing on the wire marks them.

One more finding concerns the connection rather than the game. A new character plays its prologue before it reaches a channel, so the prologue's events, kills and quest progress arrive on the first game server connection, not on a channel's ([Packet flows](../architecture/network/flows.md)).

## Sources and method

The predicates and their bits are IDA's decompilation of the PS4 build (`rStageList::getStageType`, `sAreaExt::isLobby`, `isField`, `isSafeArea`, `isJobActArea`, `isLestaniaStage`, `isClanBaseArea`, the `aStage::is*Stage` family, `aStage::load`), matched by shape in the PC 2.3 client. The counts of stage kinds come from the 2.3 stage list. The packet counts come from recordings of the real 2.3 client (106 sessions) and the season 3 captures (125 streams), counted by packet name.
