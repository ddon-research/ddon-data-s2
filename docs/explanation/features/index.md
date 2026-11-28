# Features

The game's major features, one page each: how a feature is built in the client, the classes that hold it, the resources it reads, its naming conventions and types, and what the client stores against what the server sends. Where the [game logic](../architecture/game-logic.md) page gives a feature one line, its page here follows it down to the files.

| Feature | What the page covers |
| --- | --- |
| [Quests](quests.md) | `sQuestManagerExt`, the quest managers per type, `cQuestTask` and its processes and commands; the placements on a stage (`rQuestList`); the quest archives `q%08d` and what their numbers' leading places group; the quest enums; a tutorial and a main quest followed file by file |
| [Pawns](pawns.md) | `sAIPawnSys`, `sAIPawnTalkMgr`, `sAIPawnNotice`, the thinking `cpPawnThink` and a pawn's context; the AI tables, the enemies' `.pep` and the pawn talk; the pawn packets (my pawns, hiring, the partner pawn, lost pawns, expeditions); an enemy file and a personality's talk followed file by file |
| [NPCs and dialogue](npcs.md) | `sNpcManager` and its ledger, `sTalkManager` and the talk states, `cpTalk` and `cTalkMsgData`; the conversations (`rMsgSet`) and their situation windows (`rSituationMsgCtrl`); what the NPC number names; why no packet names an NPC; Leo and Seneka followed file by file |

Each page marks as *inferred* every meaning that is not a DWARF name, an enumerator or a read in the code, and names its source. The reference tables beside them: [quest numbers](../../reference/quests/numbers.md), [quest enums](../../reference/quests/enums.md).
