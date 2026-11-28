# Features

The game's major features, one page each: how a feature is built in the client, the classes that hold it, the resources it reads, its naming conventions and types, and what the client stores against what the server sends. Where the [game logic](../architecture/game-logic.md) page gives a feature one line, its page here follows it down to the files.

| Feature | What the page covers |
| --- | --- |
| [Quests](quests.md) | `sQuestManagerExt`, the quest managers per type, `cQuestTask` and its processes and commands; the placements on a stage (`rQuestList`); the quest archives `q%08d` and what their numbers' leading places group; the quest enums; a tutorial and a main quest followed file by file |
| [Stages, travel and the area master](world.md) | `aStage`, `sAreaExt`, `sMarker`, `sOmManager`'s warps; the stage numbers, their types and their files; how a stage loads and how a jump and a warp reach it; the field areas, areas and lands; the area master's ranks and spots; a field and a lobby followed file by file |
| [Weather and time](weather.md) | the server's clock, weather and moon, `sGame`'s requests and `sWeatherManager`'s frame; each stage's sky, weather table and fog curves; the weather ids; why the stages' schedulers belong to the world; a stage with a sky and one without |

Each page marks as *inferred* every meaning that is not a DWARF name, an enumerator or a read in the code, and names its source. The reference tables beside them: [quest numbers](../../reference/quests/numbers.md), [quest enums](../../reference/quests/enums.md), [stages, areas and warp points](../../reference/world/stages.md), [world and weather enums](../../reference/world/enums.md).
