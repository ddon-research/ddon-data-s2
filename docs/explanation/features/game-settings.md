# Game settings

Many of the game's limits are not in the client's files but in two lists of settings the servers send at login: how many characters an account may have, how high a job's level may go, what a revive costs, how long a player may stand idle. This page says which settings the 2.3 client reads, where it keeps each one, and what it does with a value larger than its own tables allow. A server that sends a value the client cannot use does not get an error: it gets a gauge stuck at full, an empty friend list or a pawn that cannot craft.

!!! warning "Partial"
    The packet members are [DWARF](../../reference/glossary.md#dwarf)'s. Where each value goes, and the one value the client caps, come from [IDA](../../reference/glossary.md#ida)'s decompilation of the PS4 [ELF](../../reference/glossary.md#elf), found again in the PC 2.3 client by its byte patterns; they corroborate only. A field "not read" is one whose decoder stores it and no other code in the decompilation uses it, which a copy of the whole structure could hide.

## Two lists, two servers

The login server sends the **login settings** (`L2C_GET_LOGIN_SETTING_RES`, `m_LoginSetting`), which the title scene keeps (`aTitle::moveGetGameSetting`). The game server sends the **game settings** (`S2C_GET_GAME_SETTING_RES`, `m_GameSetting`), which the menu scene keeps (`aMenu::move`). Several values appear in both lists, and the client reads only one copy of each. The diagram shows where each list arrives. Arrows are packets in time order; the notes name what the client takes from each.

```mermaid
--8<-- "diagrams/feature-settings-login.mmd"
```

The pawn counts are the exception to "the last list wins": the game settings set the main and support pawn maximums, and deciding the character (`DECIDE_CHARACTER_ID_RES`) replaces both with that character's own slot counts, which the pawn-slot extension notices change later. In the season 3 captures the game settings came first.

## What the client does with each value

| Value | From | Where the client keeps it | What bounds it in 2.3 |
| --- | --- | --- | --- |
| Characters per account | login | `sNetworkExt::mCharacterMaxNum` | none; the character select compares it with the count to show the "create" entry. The game settings' copy is not read |
| Friend list size | login | `setFriendListMax` | none; the friend list allocates arrays of this size, so 0 gives an empty list. The game copy is not read |
| Clan members | login | `setClanMemberMax` | none |
| Visual equipment on | login | each character's and pawn's equipment data (`mIsEquipVisual`) | a yes or no |
| Idle timeout | login | `mAFKLogoutTime`, in seconds | none; the client sets the away status after a fixed 600 s, warns in the chat 300 s before the end, then saves and logs out |
| URL list | login | read by `cGUIUtility::setURL` | the [in-game browser](in-game-browser.md)'s addresses, by type |
| Job level maximum | game | `sGame::mLimitJobLevel` (default 50) | the experience table: 80 rows in 2.3, so from level 80 the client reads no next level, needs no experience and shows the gauge full |
| Job point maximum | game | `sGame::mLimitJobPoint` (default 200,000) | none; at 85% the client warns, and at the maximum it says "You have reached the maximum amount of job points" |
| Craft level, craft skill level | game | `sGame::mLimitCraftLevel`, `mLimitCraftSkillLevel` (default 10) | used only to clamp each pawn's craft rank down: 0 clamps every pawn to rank 0, and the 2.3 tables end at 50 rows |
| Lobby member list | game | the session manager | **clamped**: the client keeps at most 100, whatever is sent |
| Play points, their level | game | the play point information | the gauge shows at most the maximum; play points count from the minimum job level |
| Revive GP (character, pawn, lost pawn) | game | read when the revive dialog opens | compared with the player's GP |
| Pawn creation and present items | game | `sGame::mPawnCreateItemID`, `Num` and the present's | a pawn's creation is refused when the bag holds fewer; the defaults are item 10133, ten of it |
| Clan base stages | game | read by `sAreaExt::isClanBaseArea` | stage ids from the stage list; an empty list makes no stage a clan base ([Game states and flags](game-states.md#the-kind-of-stage)) |

Seven values are decoded and never read: the clan level maximum, the equipment colour change grade, the history list size, the game settings' copies of the character count, friend list size and visual equipment, and the login settings' job level maximum. Any value is harmless there.

## Values from a later season

Season 3 servers sent larger values than the 2.3 client's tables reach, and the table above says what each does: a job level maximum of 120 lets levels 81 to 120 through with no experience data and a full gauge; a craft level of 70 passes the 2.3 craft tables and so caps nothing; a lobby list of 1,000 becomes 100. A server for the 2.3 client sends the 2.3 bounds: the job level maximum is 80, the length of `PlayerExpTable.exp`.

## Sources and method

The readers are the callers of `cNetGameServer::getGetGameSettingPacket` (nine) and `cNetLoginServer::getGetGameSettingPacket` (eleven) in IDA's decompilation of the PS4 build, with the stores found again in the PC 2.3 client by byte search; the defaults are the constructors of `sGame` and `sNetworkExt`. The table bounds are the 2.3 client's files: `PlayerExpTable.exp` (80 rows), `craft_exp.cee` (50 rows) and `craf_cap.ccp`. The season 3 values and the order of the lists come from the season 3 captures.
