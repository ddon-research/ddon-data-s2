# Features

The game's major features, one page each: how a feature is built in the client, the classes that hold it, the resources it reads, its naming conventions and types, and what the client stores against what the server sends. Where the [game logic](../architecture/game-logic.md) page gives a feature one line, its page here follows it down to the files.

| Feature | What the page covers |
| --- | --- |
| [Quests](quests.md) | `sQuestManagerExt`, the quest managers per type, `cQuestTask` and its processes and commands; the placements on a stage (`rQuestList`); the quest archives `q%08d` and what their numbers' leading places group; the quest enums; a tutorial and a main quest followed file by file |
| [Stages, travel and the area master](world.md) | `aStage`, `sAreaExt`, `sMarker`, `sOmManager`'s warps; the stage numbers, their types and their files; how a stage loads and how a jump and a warp reach it; the field areas, areas and lands; the area master's ranks and spots; a field and a lobby followed file by file |
| [Weather and time](weather.md) | the server's clock, weather and moon, `sGame`'s requests and `sWeatherManager`'s frame; each stage's sky, weather table and fog curves; the weather ids; why the stages' schedulers belong to the world; a stage with a sky and one without |
| [Parties](parties.md) | `cNetGameServer`'s party state and `cPartyMemberInfo`; the request mechanism every social feature uses (a wrapper, a request slot, a reader, a handler); creating, inviting, joining and leaving, packet by packet |
| [Entry board, quick party and raids](entry-board.md) | `cMenuContentsExecutor` and the board's menus; a recruitment's terms (`CDataEntryItemParam`), the ready check, the quick party's matching, the raid boss's notices; a post and a search followed packet by packet |
| [Clans](clans.md) | the clan's user and server halves, joining by request, invitation and scout board, ranks and permissions, the emblem and its colour table, `sClanKyoten`'s clan base, shop and concierge; founding a clan and buying a buff |
| [Friends, mail, chat and the Caplink](social.md) | `sChat` and the chat's channels on one packet, friends and the black list, user and system mail, the three profiles, `sCaplinkManager`'s separate web service; a whisper and a system mail |

Each page marks as *inferred* every meaning that is not a DWARF name, an enumerator or a read in the code, and names its source. The reference tables beside them: [quest numbers](../../reference/quests/numbers.md), [quest enums](../../reference/quests/enums.md), [stages, areas and warp points](../../reference/world/stages.md), [world and weather enums](../../reference/world/enums.md); the packets and enums of [parties](../../reference/parties/packets.md), [the entry board](../../reference/entry-board/packets.md), [clans](../../reference/clans/packets.md) and [the social features](../../reference/social/packets.md).
