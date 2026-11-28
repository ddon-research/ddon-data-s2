---
icon: lucide/brain
---

# AI and FSM

State machines ([rAIFSM](../ai-and-fsm/rAIFSM.md) and its condition trees), the [pawns](../../glossary.md#pawn)' AI tables (orders, skills, automatic words and motions), the pawns' action catalogue and priority rules ([rPawnAIAction](../ai-and-fsm/rPawnAIAction.md), [rPriorityThink](../ai-and-fsm/rPriorityThink.md)), sensors, waypoints and the thinking data of enemies ([rkThinkData](../ai-and-fsm/rkThinkData.md)). 16 classes ([resource graph](../../glossary.md#resource-graph)): the 14 [roots](../../glossary.md#root), and two classes that live inside other files or resources.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rAIConditionTree](rAIConditionTree.md) | `.cdt` (inside `.fsm`) | partial | the condition trees an FSM's links test |
| [rAIFSM](rAIFSM.md) | `.fsm` | reconstructed | state machines for events, [quests](../../glossary.md#quest) and set objects |
| [rAIPathConsecutive](rAIPathConsecutive.md) | none found | partial | a [stage](../../glossary.md#stage)'s grid of AI path cells |
| [rAIPawnActNoSwitch](rAIPawnActNoSwitch.md) | `.pas` | reconstructed | enemy action to pawn action |
| [rAIPawnAutoMotionTbl](rAIPawnAutoMotionTbl.md) | `.pam` | reconstructed | motions a pawn plays on its own |
| [rAIPawnAutoWordTbl](rAIPawnAutoWordTbl.md) | `.paw` | reconstructed | what a pawn says on its own, per personality |
| [rAIPawnEmParam](rAIPawnEmParam.md) | `.pep` | reconstructed | how pawns treat one enemy |
| [rAIPawnOrder](rAIPawnOrder.md) | `.pao` | reconstructed | the orders players give pawns |
| [rAIPawnSkillParamTbl](rAIPawnSkillParamTbl.md) | `.aps` | reconstructed | when a pawn may use a skill |
| [rAISensor](rAISensor.md) | `.sn2` | reconstructed | a character's sensor volumes |
| [rFreeF32Tbl](rFreeF32Tbl.md) | `.f2p` | reconstructed | tagged float values (pawn and weather settings) |
| [rkThinkData](rkThinkData.md) | `.pen` | reconstructed | an enemy's thinking tables |
| [rPawnAIAction](rPawnAIAction.md) | `.paa` | partial | the pawns' action catalogue |
| [rPriorityThink](rPriorityThink.md) | `.ptk` | partial | the pawns' priority rules (out of scope) |
| [rWaypoint](rWaypoint.md) | `.wpt` | reconstructed | a stage's waypoint graph |
| [rWaypoint2](rWaypoint2.md) | `.wp2` | reconstructed | a waypoint graph with eight-point routes |
