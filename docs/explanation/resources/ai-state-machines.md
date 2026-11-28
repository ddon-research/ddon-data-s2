# AI state machines and pawn behaviour

How the game scripts the behaviour of NPCs, events and set objects with state machines, and how the tables that steer [pawns](../../reference/glossary.md#pawn) and enemies fit beside them. For readers who know the [resource lifecycle](lifecycle.md); the fields are on the [AI and FSM data class pages](../../reference/data-classes/ai-and-fsm/cAIFSMNode.md) and the resource pages they link.

!!! note "Evidence"
    The classes and fields are [DWARF](../../reference/glossary.md#dwarf)'s, and the way a node finds its processes is the reconstructed `cAIFSMNodeProcess::setup`. The counts are the 1,826 `.fsm` files of the [PC client](../../reference/glossary.md#pc-client), build 02030004, as [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s export decodes them. The kinds of process parameter outside DWARF's 27 `cFSMOrderParam` classes are ddon-extractor's and are marked *[inferred](../../reference/glossary.md#inferred)* where they are used.

## A script is a machine of states

When an NPC walks to the gate, turns to the player and says a line, or when an event fades the screen, moves the camera and starts a [quest](../../reference/glossary.md#quest), the game is running an `.fsm` file ([rAIFSM](../../reference/resource-classes/ai-and-fsm/rAIFSM.md)). The file is an [XFS](../../reference/glossary.md#xfs) object tree, so the load builds the objects directly from it; what it describes is a **state machine**. At any moment one state, a **node**, is current. The node says what to do while it is current and when to move on.

The machine nests:

- A **cluster** holds the nodes and names the one it starts in (`mInitialStateId`). Every file has one root cluster; a node can hold a whole sub-cluster, a smaller machine that runs while that node is current. 604 of the 2,430 clusters in the files are such sub-clusters.
- A **node** lists its **processes**, the things it does, and its **links**, the ways out. 21,115 nodes hold 30,186 processes and 19,053 links; the median file has 8 nodes, the largest 84.
- A **link** names the node it leads to and a condition. The conditions are trees in the file's embedded [rAIConditionTree](../../reference/resource-classes/ai-and-fsm/rAIConditionTree.md): a tree compares variables of the machine's owner, such as "has the motion ended" or "has the player read the message".

Whose variables those are is the file's `mOwnerObjectName`: `cFSMUnit` (1,579 files), a unit in the world, or `cFSMEvent` (190), an event, and a few `cFSMOrder` and `cFSMCamEv` files. The conditions the files test most are the unit's `IsEndSetMotion` (5,716 times), `EventFlag` (2,735) and `CountState` (2,088), and the event's `IsEndMessage` (1,761).

## What a node does

A process names a **process container** by name, and the container supplies the code: `cAIFSMNodeProcess::setup` looks up the container's `update`, `state`, `exit`, `statuschange`, `export` and `import` processes by name and keeps them. The process also carries the container's **parameters**, an object whose class depends on the container. So a process is a call: the container is the function, the parameters its arguments.

The 58 container names in the files show what the scripts do. Motion and posture dominate:

| Container | Processes | What it does *(inferred: the name and its parameters)* |
| --- | --- | --- |
| `SetMotion` | 10,941 | plays a motion: bank, motion, blend and frames |
| `SetNeck` | 3,065 | turns the head toward a target |
| `SetHeadCtrl` | 2,797 | switches head control |
| `CallMessage` | 2,379 | shows a message of a quest's text, for a time |
| `EventFlagOn` | 1,528 | sets an event flag |
| `SetDispUnit` | 1,088 | shows or hides units of a layout group |
| `SetMotionGoto` | 909 | moves while playing a motion |
| `SetAction` | 888 | starts an action |
| `SetChangeThink` | 627 | changes how the unit thinks |
| `checkMyQuestFlag` | 506 | tests a quest flag |

and 48 more, among them `SetLayout`, `Camera`, `SetEnemy`, `BGMRequest`, `SetFade` and `SetWaypoint(Quest)`. A process's parameters are typed by its container: 27 of the parameter classes have DWARF layouts, the `cFSMOrderParam` family (`cFSMOrderParamSetEnemy`, `cFSMOrderParamCallEvent`, `cFSMOrderParamSetLayout`, `cFSMOrderParamCamera` and more); the unit- and base-parameter kinds ddon-extractor reads for the other containers (`SetMotion`'s, `CallMessage`'s) are not in this [ELF](../../reference/glossary.md#elf)'s DWARF.

A node's `mSetting` says how it moves on: on 20,878 nodes it is the default, `SET_AFTER_TRANSITION_CHECK` (the links are checked after the move in, *inferred: the name*); 231 also allow a transition from any state once. A node with `mExistConditionTrainsitionFromAll` can be entered from every other node when its condition holds (260 nodes), the way a script breaks off when something happens. The machine reads ids the way the rest of the game does: a quest id names the quest whose name is the first message of its `q<id>_00.gmd`, a [stage](../../reference/glossary.md#stage) number a stage of the stage list ([GUI layouts and game text](gui-layouts.md#text-a-package-and-an-index)).

## Pawns and enemies: tables, not scripts

Combat behaviour is not scripted this way. Pawns choose among actions by tables of weights and ranges, and the tables split the decision:

| Table | What it decides |
| --- | --- |
| [rPawnAIAction](../../reference/resource-classes/ai-and-fsm/rPawnAIAction.md) | which battle action to take: target range, stamina bands, ally HP, jobs, interruptions |
| [rAIPawnSkillParamTbl](../../reference/resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md) | how to use a skill: its range box and the input it stands for |
| [rAIPawnEmParam](../../reference/resource-classes/ai-and-fsm/rAIPawnEmParam.md) | what works against an enemy: weak and useless action groups, parts to aim at |
| [rAIPawnActNoSwitch](../../reference/resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md) | which pawn action answers an enemy action |
| [rAIPawnOrder](../../reference/resource-classes/ai-and-fsm/rAIPawnOrder.md) | what a player's order does to the pawn's actions |
| [rPriorityThink](../../reference/resource-classes/ai-and-fsm/rPriorityThink.md) | which thinking entry wins, by priority |
| [rAIPawnAutoMotionTbl](../../reference/resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md), [rAIPawnAutoWordTbl](../../reference/resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md) | the gestures and lines a pawn offers on its own, by situation and personality |

Enemies think through [rkThinkData](../../reference/resource-classes/ai-and-fsm/rkThinkData.md) rows (ranges of distance, angle and height, condition functions and the action they pick), sense through [rAISensor](../../reference/resource-classes/ai-and-fsm/rAISensor.md) spheres on their joints, and walk [rWaypoint](../../reference/resource-classes/ai-and-fsm/rWaypoint.md) networks. What these tables are for rests on their DWARF names and ddon-extractor's enum names; the pages mark each meaning. [Pawns](../features/pawns.md), [Enemies](../features/enemies.md) and [Events](../features/events.md) describe the same behaviour from the player's side.
