# About the game logic

Where the game's logic lives and what drives it: units on move lines, the character hierarchy, components such as the jobs, AI and state machines, [quests](../../reference/glossary.md#quest), parties and [pawns](../../reference/glossary.md#pawn). For readers who know the [frame order](main-loop/frame.md).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../reference/glossary.md#stub)): `cAIFSM::Core::move` and `cAIFSM::createCore`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## Areas: the application's scenes

The client runs one scene at a time, an area. `cArea : MtObject` ([`XFramework/cArea.h`](/recompilation/src/XFramework/cArea.h)) has `load`, `init`, `move` and `final`, a shader segment (`getShaderSegment`, `mpShaderArchive`) and a step number (`mRno`, split into four bytes). `sArea` keeps 512 `AreaInfo` records, each a name, a [DTI](../../reference/glossary.md#dti) and parent, child and sibling links, up to 8 live areas (`mpArea[8]`) and the area to jump to next (`mpJumpArea`).

The game's areas are in [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/): `aInit` and `aTitle` (both `cAreaExt`), `aStage` with `aLobby` and `aCharacterEditGame` below it, `aGame` and `aBase` (both `cArea`), and `aMenu`. The compile units add development areas (`aAutoCheck`, `aDDOBenchmark`, `aDevelopArea`, `aEquipCapture`, `aGUIShaderMake`, 20 `a*` units in all). A jump names its target by type: `sArea::jump` takes the target area's DTI and keeps it in `mpJumpArea`, and `AreaInfo` holds a DTI pointer per area. `sArea::move` steps the running areas from the outermost in, and once the innermost is ready it hands a pending jump to `setupArea`. `setupArea` ends the running areas that the target does not share, the innermost first, and creates the target's own. So a jump keeps the areas that both have in common. A jump to the area that is already running, as from one stage to the next, ends that area and creates it anew.

Three features follow these scenes further. [Login, characters, servers and the lobby](../features/session.md) takes the title and menu scenes step by step to the lobby; [Stages, travel and the area master](../features/world.md) shows how `aStage` loads a stage and how a jump or a warp reaches the next; and [Character creation](../features/character-creation.md) walks through `aCharacterEditGame`'s steps. The [features](../features/index.md) page lists every feature the game is built from.

## Units and move lines

Everything that exists in the world, and much that only takes part in the frame, is a unit. `cUnit : MtObject` ([`XFramework/cUnit.h`](/recompilation/src/XFramework/cUnit.h)) declares the four steps as virtual functions:

| Virtual | Vtable slot | Phase of `sUnit::MoveLine::ePhase` |
| --- | --- | --- |
| `move()` | 9 | `PHASE_MOVE` |
| `sync()` | 11 | `PHASE_SYNC` |
| `moveAfter()` | 10 | `PHASE_MOVEAFTER` |
| `draw(cDraw*)` | 12 | `PHASE_DRAW` |

A unit sits in a doubly linked list (`mpNextUnit`, `mpPrevUnit`) on one move line, a 7-bit field (`mMoveLine`). `sUnit` ([`XFramework/sUnit.h`](/recompilation/src/XFramework/sUnit.h)) holds the lines: `MOVE_LINE` runs from `LINE_0` to `LINE_63` (`MAX_MOVELINE = 64`, `NOT_CHAINED = 127`), and each `sUnit::MoveLine` has its own delta time, pause and draw flags and a parallel flag (`mParallel`, set by default in its reconstructed constructor). Units also belong to 64-bit unit groups (`mUnitGroup`, `getDefaultUnitGroup`), which `sUnit` can stop moving or drawing as a set (`isGroupMove`, `isGroupDraw`).

The diagram shows how `sUnit` holds the units and which virtual each pass calls. Each `sUnit::MoveLine` points to its first and last unit (`mpTop`, `mpBottom`), the units link to each other both ways, and each pass walks every line; an arrow is a pointer member, named on it.

![sUnit holding its 64 move lines; MoveLine 0 with mpTop pointing to the first of three units and mpBottom to the last, the units linked by mpNextUnit and mpPrevUnit; MoveLine 1 with two units; a note that a unit names its line in a 7-bit field; beside it the four passes with their vtable slots: move() slot 9 at 240, sync() slot 11 at 320, moveAfter() slot 10 at 330, draw(cDraw*) slot 12; below, the 64-bit unit groups.](../../diagrams/architecture-move-lines.svg)

## The character hierarchy

The game's world objects all derive from the framework's unit, and the next diagram shows how. An arrow points from a class to its base; every edge is DWARF inheritance, and the framework's classes are the four at the top.

```mermaid
--8<-- "diagrams/architecture-unit-hierarchy.mmd"
```

Legend: blue, XFramework ([`recompilation/src/XFramework/`](/recompilation/src/XFramework/)); green, the game ([`DD_ONLINE/prog`](/recompilation/src/DD_ONLINE/prog)).

Each level down the tree adds one thing a world object needs. `uCoord` gives it a position in the world, and `uModel` a model to draw ([Rendering](rendering/index.md)). The game's own model unit, `uDDOModel`, is where the game takes over: below it are the characters, weapons and armour (`uWeapon`, `uArmor`), animals (`uAnimal`), [shells](../../reference/glossary.md#shell) and the objects in the world (`uOmModel`, `uOmSimple`). A shell is what a unit fires or casts, such as an arrow, a homing shot or a spell's effect; `uShlBase` is the base of most of the 68 `uShl*` classes.

Among the characters, `uHuman` splits into the player (`uPlayer`) and the non-player humans (`uNpc`). Pawns are humans too *(inferred: no `uPawn` class exists; the pawn systems below work on `uHuman`)*. Enemies are not divided by class in the same way: their behaviour is written per enemy kind, in 93 `nEnemy*` compile units, most named by a six-digit enemy number, plain or in its second version (`nEnemy015201`, `nEnemyVer2_010100`: 29 of each), or by an action (`nEnemyAction015506`).

Each kind of character has a feature of its own: [NPCs and dialogue](../features/npcs.md) for `uNpc` and its conversations, [Pawns](../features/pawns.md) for the pawn systems that drive a `uHuman`, and [Enemies and spawning](../features/enemies.md) for how a stage's spawn point becomes an enemy unit. The weapons and armour a character carries are in [Items, equipment and crafting](../features/items.md).

## Components and jobs

Behaviour that a unit owns is often a component. `cpComponent : MtObject` is the base of 100 classes in the reconstructed headers, from the 140 `cp*` compile units. The ten [vocations](../../reference/glossary.md#job) are components: `cpJob01` to `cpJob10` derive from `cpJobBase : cpComponent`. Shells (`cpShlBase`, `cpShlCondition`, `cpShlSelector`), enemy parts (`cpContentsEnemy`, `cpEnemyBloodStain`) and controllers such as `cpCatchCtrl` and `cpReturnTerritory` follow the same pattern. That `cp` stands for a component part is *inferred* from the base class's name. The jobs' components, their skills and abilities and their files are in [Jobs, skills and abilities](../features/jobs.md); the components a hit passes through, from the damage to the status conditions and catches, are in [Combat](../features/combat.md).

## AI and state machines

| Layer | Classes | Where |
| --- | --- | --- |
| Framework AI | `sAI`, `cAI`, `cAIObject`, `cAIFSM : cAIObject`, `cAITask`, the services `cAISvFSM`, `cAISvPathFinding`, `cAISvDynamicPathFinding`, `cAISvOpenField`; resources `rAIFSM`, `rAIConditionTree`, `rAIWayPointGraph`, `rNavigationMesh` | `XFramework/` |
| Game AI | `sAIExt : sAI`, the pawn systems `sAIPawnSys`, `sAIPawnTalkMgr`, `sAIPawnNotice`, 33 `cFSM*` classes, `nFsm`, tables such as `rAIPawnOrder` and `rAIPawnSkillParamTbl` | [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |

`cAIFSM` runs a state machine whose nodes and transitions come from an `rAIFSM` resource (`cAIFSM::Core::createInfoFromResource`); `rAIFSM` is an [XFS](../../reference/formats/xfs.md) file. The frame steps AI at `MOVE_PROFILE_090_MOVE_AI` and again after the units (`340_MOVEAFTER_AI`), and pawn AI at `250_MOVE_AIPAWNNOTICE` and `260_MOVE_AIPAWNSYSTEM`. How the pawn systems think, talk and read their tables is in [Pawns](../features/pawns.md).

## Quests, parties and the server

The game's state of record is on the server: quests, parties, items and pawns arrive as [packets](../../reference/glossary.md#packet) ([Network](network/index.md)). On the client:

- **Quests:** `sQuestManagerExt` (a `cSystem`) and 56 `cQuest*` classes (`cQuestTask`, `cQuestSet`, `cQuestGroup`, `cQuestStage`), stepped at `120_MOVE_QUESTMANAGER`; quest lists come from resources (`rQuestList`, an [XFS](../../reference/glossary.md#xfs) file). In depth: [Quests](../features/quests.md).
- **Parties and sessions:** `cNetGameServer` carries the flows (`joinPartyFlow`) and the member records (`m_bIsLeader`, `m_bIsPawn`, `m_ucJoinState`). In depth: [Parties](../features/parties.md), and for the features built on the same requests, [Entry board, quick party and raids](../features/entry-board.md), [Clans](../features/clans.md) and [Friends, mail, chat and the Caplink](../features/social.md).
- **Managers of units:** `sPlayerManager`, `sEnemyManager`, `sNpcManager`, `sOmManager` and `sShlManager`, all `sUnitManager`.
- **Other game systems:** `sItemManager`, `sCraftManager`, `sBazaarManager`, `sReward`, `sMyRoom`, `sClanKyoten`, `sTalkManager`, `sEventManager`, `sScenario`, `sWeatherManager`, `sFlag`. Most have a feature page: the items and crafting in [Items, equipment and crafting](../features/items.md), the shops and the bazaar in [Shops, the bazaar, the gacha and GP](../features/shops.md), the room in [My Room](../features/my-room.md), the clan base in [Clans](../features/clans.md), the talk in [NPCs and dialogue](../features/npcs.md), the events and the scenario in [Events, cutscenes and the scenario](../features/events.md) and the weather in [Weather and time](../features/weather.md). The guides a quest opens are in [Tutorials and guides](../features/tutorials.md), and the achievement table and the rankings in [Achievements, stamps and rankings](../features/achievements.md).

How a server reply changes a quest or a party on the client is in `cNetGameServer`'s handlers; it is not described here.
