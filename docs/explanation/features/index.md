# Features

The game's major features, one page each: how a feature is built in the client, the classes that hold it, the resources it reads, its naming conventions and types, and what the client stores against what the server sends. Where the [game logic](../architecture/game-logic.md) page gives a feature one line, its page here follows it down to the files.

| Feature | What the page covers |
| --- | --- |
| [Quests](quests.md) | `sQuestManagerExt`, the quest managers per type, `cQuestTask` and its processes and commands; the placements on a stage (`rQuestList`); the quest archives `q%08d` and what their numbers' leading places group; the quest enums; a tutorial and a main quest followed file by file |
| [Enemies and spawning](enemies.md) | `sEnemyManager`, the enemy table `EM_BASIC_INFO` and the unit classes; how a layout's spawn point becomes the enemy the server names (`S2C_GET_ENEMY_SET_LIST_RES`, `cGroupParam`, `rLayoutPreset`); the archives `EM%06X` and their tables; what the id's bytes group; erosion and human enemies; a Goblin and a human enemy followed file by file |
| [Combat](combat.md) | `cpHpDamageCtrl` and the damage formula, the body's regions, the status conditions (`cpOcdCtrl`, the five banks of condition ids), catches, the player's death, revival, the death penalty and the lantern; the damage and condition tables |

Each page marks as *inferred* every meaning that is not a DWARF name, an enumerator or a read in the code, and names its source. The reference tables beside them: [quest numbers](../../reference/quests/numbers.md), [quest enums](../../reference/quests/enums.md); [enemy ids](../../reference/enemies/ids.md), [enemy files](../../reference/enemies/files.md), [enemy enums](../../reference/enemies/enums.md), [enemy packets](../../reference/enemies/packets.md); [combat files](../../reference/combat/files.md), [combat enums](../../reference/combat/enums.md), [death, revival and lantern packets](../../reference/combat/packets.md).
