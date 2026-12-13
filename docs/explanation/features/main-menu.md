# The game menu and its systems

The game menu is where most of the game's systems meet the player: the character and its pawns, the quests, the map and travel, the party and clan, the mail and photos, the options and the online shop. This page walks the menu as the 2.3 client shows it, tab by tab, and says for each screen what the client asks the server when it opens and what it sends when the player acts. A server has to answer each of those requests before the screen works; a screen that waits for an answer that never comes is the most common way a menu breaks.

!!! warning "Partial"
    The screens and their openers are [DWARF](../../reference/glossary.md#dwarf)'s classes ([About the GUI](../architecture/gui.md)). The tabs, the keys and the packets each screen sends come from walking the menu in the real 2.3 client against a server, with the client's default key bindings; screens not walked are marked so.

## The tabs

Escape opens the game menu, `uGUIGameMenu`, which `sGUIExt::createGameMenu` makes the singleton menu ([Who opens a screen](../architecture/gui.md#who-opens-a-screen)). Its seven tabs run left to right, each a column of entries; the item bag has its own key. The diagram shows the tabs and their entries in the client's order. An arrow is "opens"; a dashed arrow leads to the in-game browser, which some entries open instead of a screen.

```mermaid
--8<-- "diagrams/feature-menu-tabs.mmd"
```

## What each screen asks for

A screen of the menu asks for its data when it opens, and sends nothing more until the player acts. The table lists the screens walked in the real 2.3 client with the requests each one sends; the packet names are the 2.3 client's, and every request expects its answer.

| Tab | Screen | Asks when it opens | Sends when the player acts |
| --- | --- | --- | --- |
| Character | Item Post | the item sort data, the post's list | |
| | Status and Equipment | the character's profile, the skill and ability lists of its job, the job's orb and dragon force data (nine requests) | `CHANGE_CHARACTER_EQUIP_REQ` on a change; nothing for the main weapon, which cannot be removed |
| | Party List | the main pawn list (`GET_MYPAWN_LIST`), the support pawns on their tab | player and party searches |
| | Pawn Order | | the order as a party binary message |
| | Achievements | the achievement progress and its three lists | |
| | Arisen Profile, Edit Profile | the profile, the job change list | the profile, the background, the online status, the matching profile |
| Quest | Lestania News | the warp news, the cycle contents' news, the set quests' information | |
| | Quest Log | `QUEST_LOG_INFO_REQ` | `SET_PRIORITY_QUEST_REQ` for the tracked quest |
| | Time Event | `SERVER_UI_COMMAND_REQ` | |
| | Job Training Log | the job change list, the job master's orders, the skills and abilities to release | |
| World | Area List | `GET_AREA_BASE_INFO_LIST_REQ` | |
| | Rift Teleport | the warp points and the favourite warp points | `AREA_WARP_REQ` (not walked) |
| Party | Community List, Group Chat | `COMMUNITY_CHARACTER_STATUS_GET_REQ` | |
| | Clan, Clan Management | the members' status, the clan's history | searches, the clan's lists of recruits, applications and invites, leaving |
| Communication | Mail | six mail lists | |
| | Photo Mode | | a notice as each photo is taken |
| Options | Game Config | | the online status, hiding head armour and lanterns, the profile's share range, the clan setting |
| | World Select | the server list (`GET_SERVER_LIST_REQ`) | |
| | Exit to Title | | the sequence below |
| Online Shop | GP Shop, GP Status | the GP detail, the course list and five more GP lists | the buy history |
| | Treasure Lot | `GACHA_LIST_REQ`, `BOX_GACHA_LIST_REQ` | |
| | Stamp Bonus | `STAMP_BONUS_GET_LIST_REQ` | |
| | Event Code | | `EVENT_CODE_INPUT_REQ` |

The item bag (`I`) sends a request per action: using an item (`USE_BAG_ITEM_REQ`), moving one (`MOVE_ITEM_REQ`), discarding (`CONSUME_STORAGE_ITEM_REQ`). Sorting the bag sends nothing at once: the sort order goes to the server as the bag closes (`SET_ITEM_SORTDATA_BIN_REQ`, 1,040 bytes) and comes back at the next world entry. The Arisen's shortcut list is the same: it is sent as the character next moves (`SET_SHORTCUT_LIST_REQ`).

Some entries need no request at all. The map, the tutorial list, key items, phrases and emotes open from the client's own data. The manual and the support entry open the [in-game browser](in-game-browser.md), whose address comes from the login settings, and the Caplink opens its own web service ([The Caplink](social.md#the-caplink)). The Entry Board's entry stays greyed until the content it belongs to is released ([Released contents](../../reference/released-contents.md)).

## Leaving the world

Exit to Title is the one menu action that closes the game connection, and it does so in a fixed order: the client first saves what only it holds, then leaves the party and the lobby, then logs out. The diagram shows the order the real 2.3 client sent. Arrows are packets in time order.

```mermaid
--8<-- "diagrams/feature-menu-exit.mmd"
```

The 1,024 bytes of the character's binary save data are the client's own settings that the server keeps for it and returns at the next login ([Login, characters, servers and the lobby](session.md#from-the-title-to-a-stage)). World Select leaves the same way, then reconnects through the server list.

## When a screen gets no answer

A screen that sent its request waits for the answer before it shows anything. When the server answers with an error, the client shows a dialog with the error's text and code and the screen stays as it was; when the server does not answer at all, the screen keeps waiting ([When a request fails](../architecture/network/errors.md)). In the real 2.3 client the photo albums' category request, left unanswered, left the albums screen empty, and the Caplink screen showed nothing without its service. A request answered with the error "not served" closes with a dialog and the player can go on.

## What is still open

- The screens not yet walked: dress equipment, the clan's member ranks and settings, the GP charge's address, the riftstone's registered, official and legend pawn lists, the area warp itself.
- The menu's own conditions: which entries a released content greys out is in [Released contents](../../reference/released-contents.md), but which entries depend on the stage kind or a party is not traced.

## Sources and method

The tabs, keys and packets come from walking every reachable screen of the game menu in the real 2.3 client against a server, each screen opened from the field with the default bindings, with the packets read from the server's recording of the session. The screen classes and their openers are DWARF's and the reconstruction's ([About the GUI](../architecture/gui.md)).
