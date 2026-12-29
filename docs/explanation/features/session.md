# Login, characters, servers and the lobby

How the client gets from its title screen to a character standing in a [stage](../../reference/glossary.md#stage): the title scene that connects to the login server, the menu scene that lists the characters and picks a game server, the hand-over to that server, and the [lobby](../../reference/glossary.md#lobby). The client holds the scenes and their order; the servers hold the accounts, the characters, the server list and the queue. For readers who know the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md); where the character arrives is the [stages page](world.md)'s.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../reference/glossary.md#stub), without a body: `aTitle::move`, `aMenu::move` and `moveDecideGameServer`, `cNetLoginServer::connectServerFlow`, `createCharacter` and `copyRecvCharacterDataFromList`.

## At a glance

| | Client side | Server side ([packets](../../reference/glossary.md#packet)) |
| --- | --- | --- |
| The title, the version check, the connection | `aTitle`, `uGUITitle`, `cNetLoginServer` | `L2C_CLIENT_CHALLENGE_RES`, `L2C_LOGIN_RES` (a one-time token) |
| The error texts, the game settings, the [GP](../../reference/glossary.md#gp) courses | | `L2C_GET_ERROR_MESSAGE_LIST_RES`, `GET_LOGIN_SETTING_RES`, `GP_COURSE_GET_INFO_RES` |
| The characters: who, how they look, what they wear | the character select's models (`uCharacterSelect`) | `L2C_GET_CHARACTER_LIST_RES` (`CDataCharacterListInfo`), `CREATE_CHARACTER_DATA_RES`, `DELETE_CHARACTER_INFO_RES` |
| The queue | | `L2C_DECIDE_CHARACTER_ID_RES`, `LOGIN_WAIT_NUM_NTC` (`m_unWaitNum`) |
| The game servers and the key to enter one | `uGUIServerSelect` | `L2C_GET_GAME_SERVER_LIST_RES` (`CDataGameServerListInfo`), `GET_GAME_SESSION_KEY_RES` |
| The character's state on arrival | | `S2C_LOGIN_RES`, `S2C_GET_CHARACTER_STATUS_NTC`, `GET_CHARACTER_BIN_SAVEDATA_RES` |
| The loading screen's tips | [rLoadingParam](../../reference/resource-classes/gui-and-text/rLoadingParam.md) (no file in the dump) | `S2C_LOADING_GET_INFO_RES` (`CDataLoadingInfoSchedule`) |
| The lobby and who is in it | `aLobby` | `S2C_LOBBY_JOIN_RES` (`CDataLobbyMemberInfo`), `LOBBY_CHAT_MSG_NOTICE` |

The client talks to two servers in turn: the login server (`nLoginSession`, `cNetLoginServer`), which knows the account and its characters, and a game server (`nUserSession`, `cNetGameServer`), which runs the world. The ELF holds no server code: everything said of the servers is *[inferred](../../reference/glossary.md#inferred)* from the packets' fields and what the client does with them.

## The construction

The way into the game is a chain of scenes, each a state machine that steps through its part, and two server clients that carry it. This section describes them in the order a player meets them.

The player first meets **`aTitle : cAreaExt`**, the title scene. Like every scene here it is a state machine, stepping through its part in `cArea::mRno`, and its `MOVE_R0_` enumerators read as the title's script *(the readings of this scene's and the next one's steps: inferred from the enumerators' names)*. It starts the weather and asks for the first options (`INIT` 0, `WEATHER_START` 1, `FIRST_OPTION` 2), shows the title (`TITLE` 3, ...), lets the player choose a server environment (`GET_SERVER_ENV_LIST` 8, `SELECT_SERVER_ENV` 9), offers two developers' ways in (`DEV_ACCOUNT` 10, `LOGIN_BACK_DOOR` 11), checks the version (`VER_CHECK` 12) and connects to the login server (`CONNECT_LOGIN_SERVER` 13). Once connected it fetches the error messages, the game's settings and the paid course (`GET_ERROR_MESSAGE_LIST` 14, `GET_GAME_SETTING` 15, `GET_CHARGE_INFO` 16), and moves on to the menu (`TO_MENU` 17). The longer steps have sub-steps of their own: the version check asks in three parts (`VER_CHECK_R1_TU_REQ`, `EXE_REQ`, `DATA_REQ`), and the connection connects, waits for the key, shakes hands and logs in (`CONNECT_LOGIN_R1_CONNECT_REQ`, `OPEN_KEY_WAIT`, `HAND_SHAKE_REQ`, `LOGIN_REQ`). The title's weather and movie are rendered (`loadResTitleWeather`, `updateTitleWeatherReturnMovie`), and its menu is `uGUITitle`.

The menu scene, **`aMenu : cAreaExt`**, takes the player from the character list to the lobby, and its steps follow the same order. It gets the characters and their details (`MOVE_R0_GET_CHAR_LIST_REQ` 1, `GET_CHAR_INFO_REQ` 3), loads their data (`DATA_LOAD` 5) and lets the player choose, watch the opening movie or create a character (`CHAR_SELECT` 6, `OP_MOVIE` 7, `CHAR_EDIT` 8). Then it prepares the choice and waits its turn (`PREPARE_DECIDE_CHAR_REQ` 11, `LOGIN_WAIT_REQ` 13), and hands over from one server to the other: it picks a game server, gets a session key, connects there and leaves the login server (`DECIDE_GAME_SERVER` 16, `GET_SESSION_KEY` 17, `CONNECT_GAME_SERVER` 18, `DISCONNECT_LOGIN_SERVER` 19). On the game server it fetches the settings, confirms the character, gets the stage list and the loading information (`GET_GAME_SETTING_REQ` 20, `DECIDE_CHAR_REQ` 22, `GET_STAGE_LIST_REQ` 24, `GET_LOADING_INFO_REQ` 26), and ends in the lobby (`TO_LOBBY` 32), with `SERVER_LIST_INIT` 28 and `TO_TITLE` 35 beside them. Three sub-machines run inside it: the movie (`MOVE_R1_MOVIE_*`), the tutorial stage (`MOVE_R1_TO_TUTORIAL_STAGE_*`) and the game server's connection, which repeats the login's four steps (`CONNECT_GAME_R1_CONNECT_REQ`, `OPEN_KEY_WAIT`, `HAND_SHAKE_REQ`, `LOGIN_REQ`).

Behind the scenes stand the two servers' clients. **`cNetLoginServer`** talks to the login server. It keeps the address and the one-time token it logs in with (`mSvAddr[32]`, `mSvPort`, `mReqLogin_OneTimeToken[32]`) and runs one flow per request (`mRno0`, `mRno1`, `mCommand`, `mError`). Its requests cover everything before the game server: `login(oneTimeToken)`, `clientChallenge`, `getErrorMessageList`, `getGameSetting`, `getGPCourseInfo`, the characters (`getCharacterList`, `createCharacter(cCharacterData*)`, `deleteCharacter(id)`, `decideCharacterId(characterId)`, `cancelDecideCharacterId`), the game servers (`getGameServerList`, `getGameSessionKey`) and `logout`. Of these, `getCharacterList`, `getGameSessionKey`, `getGameSetting`, `getGPCourseInfo` and `deleteCharacter` are rendered; `login`'s flow (`connectServerFlow`) and `createCharacter` are stubs.

**`cNetGameServer`** is the game server's client, the same object every feature's requests go through. For the session it connects and logs in (`connectServer`, `clientChallenge`, `login`), lists and changes servers (`getServerList`, `reqGetSessionKey`, `reqChangeServer`, `moveInServer`), joins and leaves the lobby (`joinLobbyRequest`, `leaveLobbyRequest`), and asks for the loading information, pings and logs out (`reqLoadingInfo`, `ping`, `logout`).

A few units draw these steps. **`uCharacterSelect`** shows the characters' models (`moveLoadArc`, `updateModel` and `createCamera` are rendered) and **`uGUICharacterSelect`** their list; **`uGUIServerSelectBase`** shows the servers (`setServerResult`, `updateWaitServer`, rendered); and **`uGUILoading`** is the loading screen.

The chain ends in **`aLobby : aStage`**, the scene of a lobby stage; its constructor sets `aStage::mStageType` to 1. Its `moveMain`, a proven body, does three things: it moves the [clan](../../reference/glossary.md#clan) base (`sClanKyoten::move`); when the game server says a party is to be made (`isCheckCreateParty`), it asks the session manager for a game session (`createGameSessionRequest`); and when `sGame::isReqJumpStageFromLobby` is set, it leaves for a stage. That game session is kept by **`nSessionManager`**, with 89 methods the class with the most code here, and by `MtNetSession`, which hold the session a party shares *(inferred from the names: the parties are another page's)*.

Grouped by class name, the feature has 22 classes, 14 of them menus and GUI. Of its packets this page keeps 50 packets (28 [S2C](../../reference/glossary.md#packet-direction), 5 C2S, 16 L2C, 1 C2L) of 99 the name tokens matched; the 49 dropped are other features' (`CHARACTER` names the jobs', equipment's, revival's and mail's packets) ([session packets](../../reference/session/packets.md)).

## From the title to a stage

This section follows a player from the title screen to a character standing in a stage, through the login server, the character list and the hand-over to a game server.

```mermaid
--8<-- "diagrams/feature-session-flow.mmd"
```

1. **The title** (`aTitle`, `MOVE_R0_TITLE`). The title shows its weather and menu. A development build may pick a server environment and an account (`GET_SERVER_ENV_LIST`, `DEV_ACCOUNT`, `LOGIN_BACK_DOOR`, and the input states `INPUT_ID_R2_USER_ID`) *(inferred from the names)*.
2. **The version check** (`MOVE_R0_VER_CHECK`, `aTitle::moveVerCheck`): the patcher `sHttpPatch` checks the executable's version (`reqExeVerCheck`), then the data's (`reqNormalVerCheck`), with 55 seconds for the two together. When it finds a new executable, the data's check is left out; an error is shown with the patcher's code. There are steps for a title update too (`VER_CHECK_R1_TU_REQ`), but the first step goes past them.
3. **The login server** (`MOVE_R0_CONNECT_LOGIN_SERVER`): connect, wait for the open key, hand-shake (`L2C_CLIENT_CHALLENGE_RES`: `m_ucPasswordSrcSize`, `m_ucPasswordEncSize`, `m_ucPasswordEnc[62]`), and log in with the platform's one-time token (`cNetLoginServer::login(oneTimeToken)`); `L2C_LOGIN_RES` answers with `m_wstrOnetimeToken`.
4. **The settings** (`GET_ERROR_MESSAGE_LIST`, `GET_GAME_SETTING`, `GET_CHARGE_INFO`): the error texts (`L2C_GET_ERROR_MESSAGE_LIST_RES`), the login settings (`GET_LOGIN_SETTING_RES`, `m_LoginSetting`), and the GP course table (`L2C_GP_COURSE_GET_INFO_RES`, see [the shops](shops.md#the-gacha-the-box-gacha-and-gp)). Then `TO_MENU`: the menu scene starts.
5. **The characters** (`aMenu`, `MOVE_R0_GET_CHAR_LIST_REQ`): `L2C_GET_CHARACTER_LIST_RES` sends `m_CharacterList : CDataCharacterListInfo[]`, each with `m_CharacterListElement` (`m_BaseInfo`, the community base info with the id and name; `m_usServerID`; `m_ucOnlineStatus`; `m_CurrentJobInfo` and `m_EntryJobInfo`), `m_EditInfo` (the look), `m_MatchingProfile`, `m_EquipList`, `m_GpCourseValidList`, `m_ucNextFlowType` and the clan's names. `copyRecvCharacterDataFromList` (a stub; locals `job`, `equip_type_tbl[3]`, `profile`, `lv`) copies one into the client's `cCharacterData` for the select screen's model.
6. **The choice** (`CHAR_SELECT`; `CHAR_EDIT` and `createCharacter` for a new one, `CREATE_CHARACTER_DATA_RES` and `NTC` with the new `m_unCharacterID`). A character whose `m_ucNextFlowType` is 2 is still in the prologue (`cNetLoginServer::isPrologueCharacter`, a proven [body](../../reference/glossary.md#body)) and goes through the opening movie and the tutorial stage (`MOVE_R1_TO_TUTORIAL_STAGE_*`) *(that 2 means the prologue is the function's name; the other values are not named in DWARF)*.
7. **The queue** (`PREPARE_DECIDE_CHAR_REQ`, `LOGIN_WAIT_REQ`): `C2L_DECIDE_CHARACTER_ID_REQ` sends `m_unCharacterID`, `m_unClientVersion`, `m_ucType`, `m_ucRotationServerID`, `m_unWaitNum` and `m_ucCounter`; `L2C_DECIDE_CHARACTER_ID_RES` and `LOGIN_WAIT_NUM_NTC` give the place in the queue (`m_unWaitNum`), and `DECIDE_CANCEL_CHARACTER_RES` answers a cancel.
8. **The game server** (`DECIDE_GAME_SERVER`, `GET_SESSION_KEY`): `L2C_GET_GAME_SERVER_LIST_RES` lists the servers (`CDataGameServerListInfo`: `m_usId`, `m_wstrName`, `m_wstrBrief`, the traffic `m_wstrTrafficName`, `m_unTrafficLevel`, `m_unMaxLoginNum`, `m_unLoginNum`, the address `m_wstrAddr`, `m_usPort`, `m_bIsHide`); `L2C_GET_GAME_SESSION_KEY_RES` gives `m_wstrSessionKey` and the chosen server's `m_usGameServerUniqueID`, or the login server names one itself (`L2C_NEXT_CONNECT_SERVER_NTC`, `m_GameServer`).
9. **The hand-over** (`CONNECT_GAME_SERVER`, `DISCONNECT_LOGIN_SERVER`): the client connects to the game server, hand-shakes (`S2C_CLIENT_CHALLENGE_RES`) and logs in with the session key (`C2S_LOGIN_REQ`: `m_wstrSessionKey`, `m_ucPlatform`, `m_unClientVersion`; `S2C_LOGIN_RES`), then logs out of the login server.
10. **The character's state** (`GET_GAME_SETTING_REQ`, `DECIDE_CHAR_REQ`, `GET_STAGE_LIST_REQ`, `GET_LOADING_INFO_REQ`): the game server sends the character (`S2C_GET_CHARACTER_STATUS_NTC`: `m_StatusInfo`, `m_JobParam`, `m_CharacterParam`, `m_EditInfo`, `m_EquipData`, `m_VisualEquipData`, `m_EquipJobItemList`; `GET_CHARACTER_BIN_SAVEDATA_RES`, 1,024 bytes the client keeps for it, `m_ucBin[1024]`), the stage list ([stages](world.md)) and the loading screen's tips (`S2C_LOADING_GET_INFO_RES`: `CDataLoadingInfoSchedule`, `m_wstrText`, `m_unImageId`, `m_unPriority`, a window `m_llBeginDateTime` to `m_llEndDateTime`).
11. **The lobby** (`TO_LOBBY`): `cNetGameServer::joinLobbyRequest`; `S2C_LOBBY_JOIN_RES` names the others there (`CDataLobbyMemberInfo`: `m_CommunityCharacterBaseInfo`, `m_unPawnId`, `m_ucPlatform`, `m_ucClientVersion`, `m_ucSessionStatus`, `m_ucOnlineStatus`), and `S2C_GET_LOBBY_PLAYER_CONTEXT_RES` and `NOTICE` each one's context. `aLobby::moveMain` runs the lobby until a jump to a stage.

A server change runs steps 8 to 11 again from the game server (`reqChangeServer`, `C2S_RESERVE_SERVER_REQ`: `m_usGameServerUniqueID`, `m_ucRotationServerID`; `S2C_MOVE_OUT_SERVER_RES` returns a new `m_wstrSessionKey`, which `C2S_MOVE_IN_SERVER_REQ` presents on the next server) *(the order is inferred from the members: the function that drives the change, `cNetGameServer::changeServerFlow`, is a stub)*. `reqChangeServer` stores the next server's address and port, from the prologue server's information when that is set, otherwise from the server list, and starts that flow; `moveInServer` sends the key. `L2C_EJECTION_NTC` and `S2C_EJECTION_NTC` (`m_wstrMessage`) put the client out; `PING_RES` keeps each connection alive.

## The resources

| Class | Files | Path | Who loads it |
| --- | --- | --- | --- |
| [rLoadingParam](../../reference/resource-classes/gui-and-text/rLoadingParam.md) | 0 | none in the dump | the loading screen (`mArray : cDataList[]`, each `mAreaNo` and up to `LIST_MAX = 5` `cData`: `mMsgIdx`, `mImgId`) |
| [rGUI](../../reference/resource-classes/gui-and-text/rGUI.md) | | the loading screen | `RES_ID_LOADING00_GUI` |

The session reads almost nothing from files: it has one resource class, `rLoadingParam`, with no file in the dump, and the server's loading schedules (`CDataLoadingInfoSchedule::m_unImageId`, `m_wstrText`) carry what its records would (an area's tips by message and image) *(inferred from the two sets of members)*. The title's weather, the character select's models and the lobby's stage are the [stages page](world.md)'s and the character editor's resources.

**Data classes.** Every class these files hold is nested in its resource class and documented in that class's data model: [`rLoadingParam::cData`](../../reference/resource-classes/gui-and-text/rLoadingParam.md#data-model), [`rLoadingParam::cDataList`](../../reference/resource-classes/gui-and-text/rLoadingParam.md#data-model).

## Types and categories

The session's enums are mostly the scenes' steps and the servers' kinds. They are DWARF's:

- **The scenes' steps**, `aTitle`'s and `aMenu`'s anonymous `MOVE_R0_` and `_R1_` enums (above): the only place the order of the login is named. `aLobby` has `MOVE_SEARCH_GAME_*`, `SAVE_NEXT_TITLE` 0, `SAVE_NEXT_MENU` 1 (where a logout returns to) and `MOVE_DIALOG_*`.
- **`sHttpPatch::ServerType`**, the largest enum grouped with the session by name (9 values), is despite its name a list of local version-up steps (`Local_VersionUp_010001` 0 to `Local_VersionUp_010006` 5, `MaxCursor` 6, `Local_Begin`, `Local_End`), which belong to the version check (step 2) *(inferred from the names)*; `cNetGameServer::PAWN_STATE` (8) and `SEARCH_TYPE` (7), the next largest, are the [pawns](../../reference/glossary.md#pawn)' and the search's.
- **`cSeedServerConnection::CONN_CONNECTED`**, the connection's state, which every request checks before it sends (`cNetGameServer::getShopGoodsList` is one such proven body: `mConnStatus == CONN_CONNECTED` and `isLoginSuccess()`).

## Client side and server side

Putting the pieces together, each side decides its own part of the session, as far as the evidence reaches.

- **The client decides** the order of the steps (its scenes' state machines), the version it reports (`m_unClientVersion`, `m_ucPlatform`), which character and which server the player picks from the lists, and what the select screen shows of a character from the list's data.
- **The login server decides** the account's characters and what they look like, whether a new one may be made, the queue and its length, the servers and their traffic, and which server the client goes to; **the game server** decides the character's whole state on arrival, the stage list, the tips and the lobby's members. The ELF holds no server code: all of it is *inferred* from the packets.
- **Where the evidence stops:** `aTitle::move` and `aMenu::move` are stubs, so the order is the enumerators'; `m_ucType` of the decide request and `m_ucNextFlowType`'s values other than 2 have no DWARF names.

## Two logins, step by step

Two logins make the rest concrete: a player who has a character, and one who makes a new one.

### A returning character

- `aTitle`: the version check, then `L2C_CLIENT_CHALLENGE_RES` and `L2C_LOGIN_RES`; the error texts, the settings, the GP course table.
- `aMenu`: `L2C_GET_CHARACTER_LIST_RES` with the character, whose `m_ucNextFlowType` is not 2; the select screen loads its model (`uCharacterSelect::moveLoadArc`); `C2L_DECIDE_CHARACTER_ID_REQ` with its id; `LOGIN_WAIT_NUM_NTC` counts down.
- `L2C_GET_GAME_SERVER_LIST_RES`, the player's choice, `L2C_GET_GAME_SESSION_KEY_RES`; `C2S_LOGIN_REQ` to the game server; `S2C_GET_CHARACTER_STATUS_NTC`; `S2C_LOBBY_JOIN_RES`, and the character stands in the lobby.

### A new character

- The same until the list, which has a free slot; `CHAR_EDIT` opens the character editor, and `cNetLoginServer::createCharacter(cCharacterData*)` sends it; `L2C_CREATE_CHARACTER_DATA_RES` (`m_unWaitNum`) and `NTC` (`m_unCharacterID`) answer.
- The new character's `m_ucNextFlowType` is 2, so after the game server's login the menu plays the opening movie (`MOVE_R0_OP_MOVIE`) and sends the character to the tutorial stage (`MOVE_R1_TO_TUTORIAL_STAGE_INIT`) instead of the lobby *(inferred from the enumerators and `isPrologueCharacter`; the tutorial's [quests](../../reference/glossary.md#quest) are the [quests page](quests.md)'s)*.

How the bytes of these logins travel, framed and encrypted, is on [The connection](../architecture/network/connection.md), and the login packets in their order on [Packets and requests](../architecture/network/packets.md#logging-in).

## Sources and method

- The classes, members, enums and parameter names: the exported headers, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`aTitle.h`, `aMenu.h`, `aLobby.h`, `cNetLoginServer.h`, `cNetGameServer.h`, `rLoadingParam.h`, `Protocol/PacketData/Server.h`, `Lobby.h`, `Loading.h`, `Character.h`, `Protocol/LoginSession/L2C.h`, `C2L.h`, `Protocol/UserSession/S2C.h`, `C2S.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The packets: DWARF's packet classes whose names belong to the feature.
