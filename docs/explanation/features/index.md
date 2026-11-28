# Features

The game's major features, one page each: how a feature is built in the client, the classes that hold it, the resources it reads, its naming conventions and types, and what the client stores against what the server sends. Where the [game logic](../architecture/game-logic.md) page gives a feature one line, its page here follows it down to the files.

| Feature | What the page covers |
| --- | --- |
| [Quests](quests.md) | `sQuestManagerExt`, the quest managers per type, `cQuestTask` and its processes and commands; the placements on a stage (`rQuestList`); the quest archives `q%08d` and what their numbers' leading places group; the quest enums; a tutorial and a main quest followed file by file |
| [Jobs, skills and abilities](jobs.md) | where a character's jobs live (`cJobInfo[10]`, `cContextPlayerInfo`), what the job number names and its file formats, the per-job archives and tables, skills, abilities and dogma orb boards, the job change and its packets; the Fighter and the Sorcerer followed file by file |
| [Items, equipment and crafting](items.md) | `sItemManager`, the catalogue `rItemList` and its id index, the bags and storages, the equipment slots, `sCraftManager` and the recipes the server sends; item ids measured over the catalogue, weapon kinds by job and their archives `wp3CC`; a potion and a sword followed file by file |

Each page marks as *inferred* every meaning that is not a DWARF name, an enumerator or a read in the code, and names its source. The reference tables beside them: [quest numbers](../../reference/quests/numbers.md), [quest enums](../../reference/quests/enums.md).
