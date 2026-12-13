# Parties

How the client forms and keeps a party: who holds the members, how an invitation, a join, a leave and a kick travel to the server and back, which [packets](../../reference/glossary.md#packet) carry the party, and what the client cannot know. A party has no file of its own: the client holds menus and a list of members, and the server holds the party. The request and answer mechanism described here is the same for every feature on the [entry board](entry-board.md), [clans](clans.md) and [social](social.md) pages. For readers who know the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The party's 13 classes (the party menus in `cMenuBase.h`, `uGUIPartyList`, `uGUIPopPartyList`, `uGUIPopPartyMember`, `cPartyMemberInfo`, `CDataClientPartyListInfo`) hold 157 methods with code: 94 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 63 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). The flows live in `cNetGameServer`: its 20 party requests have 12 rendered wrappers, but all 34 of its party answers are read by stubs (`cSeedGameSvConnection::OnPacket_S2C_PARTY_*`), and only 3 of them (`S2C_PARTY_INVITE_RES`, `S2C_PARTY_INVITE_ACCEPT_NTC`, `S2C_PARTY_JOIN_RES`) have a rendered `ReadPacket`. Where this page tells what a stub does, it cites [IDA](../../reference/glossary.md#ida)'s decompilation of the ELF (corroboration only, never a fact on its own) and says so.

## At a glance

| | Client side | Server side (packets) |
| --- | --- | --- |
| Who is in the party | `cNetGameServer::mPartyMemberInfoVec`, a `cPartyMemberInfo` per member, filled from the server's lists | `S2C_PARTY_JOIN_NTC` (`m_unLeaderCharacterID`, `m_unHostCharacterID`, `m_PartyMember`: `CDataPartyMember`), `S2C_PARTY_LEAVE_NTC`, `S2C_PARTY_MEMBER_KICK_NTC`, `S2C_PARTY_MEMBER_LOST_NTC` |
| The party's identity | `mJoinPartyId`, `mPartyContentNumber`, `mLeaderCharacterId`, `mSelfMemberIndex` | `S2C_PARTY_CREATE_RES`, `S2C_PARTY_JOIN_RES` (`m_unPartyId`, `m_ullContentNumber`, `m_ucMemberIndex`) |
| Invitations | the invitation in progress (`mInvitePartyId`, `mInviteSequenceId`, `mInvitePartyNum`, `mInviteServerNo`, `mInvitedTimeOutFrame`, `mInvitedStageNo`, `mInvitedPosNo`) | `S2C_PARTY_INVITE_NTC` (`m_PartyInfo`, `m_usTimeoutSec`), `S2C_PARTY_INVITE_ACCEPT_NTC` (server, party, [stage](../../reference/glossary.md#stage) and position to go to), `S2C_PARTY_INVITE_FAIL_NTC` |
| Searching | the filter (`mPartyFilterParam : CPartySearchParameter`: objective, play style, job, levels, item ranks) | `S2C_PARTY_SEARCH_RES` (`m_PartyList`: `CDataPartyListInfo`) |
| The menus and their words | the party screen `uGUIPartyList` (`ui/uGUIPartyList.arc`: a `.gui` layout and a `.gmd` message table), the pop-ups `uGUIPopPartyList`, `uGUIPopPartyMember` | |

So the client holds a copy of the member list and the state of its own pending request; the server decides who may join, assigns the party id and the member indices, and tells every member about every change.

## The construction

The client keeps the party in the object that talks to the game server, so the party's state and the requests that change it sit side by side. The diagram shows where the members are kept and which object sends and receives. A filled diamond is ownership, the plain arrow a pointer or a call; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-parties-classes.mmd"
```

The party lives in **`cNetGameServer`** (`cNetGameServer.h`), the game server's client. It holds the members (`mPartyMemberInfoVec : cPartyMemberInfoVec`) and, when the player searches, the parties found (`mPartyListInfoVec`). The party's identity is its id and content number (`mJoinPartyId`, `mRecvPartyId`, `mPartyContentNumber`). The client follows who leads, including a change of leader in progress (`mLeaderCharacterId`, `mLeaderChangeCharacterId`, `mOldLeaderCharacterId`), and where the player stands in the list (`mSelfMemberIndex`). A few members hold the operations that take time: a kick in progress (`mKickMemberIndex`), an invitation (`mInvite*`, `mIsInviteAccept`, `mIsInviteAcceptNotice`, `mInviteTargetLeaderName`) and whether the player is joining (`mIsJoinParty`).

The same object tracks every request it has sent, for the party and for every other feature. Each kind of request has a *request slot*, its own index into three arrays of 563 entries: the request's state (`mStatus[563] : sNetworkExt::NET_STAT`), its error (`mErrorCode[563] : nError::ERROR_CODE`) and its timer (`mComTimer[563]`). `getStatus(comId)` answers a slot's state, and the other feature pages cite a request by its slot.

The packets themselves pass through the connection, **`cSeedGameSvConnection`** (`mpConnection`). It has one `Send_C2S_<name>` per request, whose DWARF parameters are the packet's fields: `Send_C2S_PARTY_INVITE_REQ(in_ServerId, in_PartyId, in_Sequence, in_PartyJoinNum)` sends an invitation, `Send_C2S_PARTY_MEMBER_KICK_REQ(in_MemberIndex)` a kick. For each answer there is an `OnPacket_S2C_<name>(CPacket*)`, which reads the packet and calls `cNetGameServer::OnPacket_S2C_<name>(packet&)`. Some answers are kept whole for later reads, such as `mpPartyInviteJoinMemberPacket` (`S2C_PARTY_INVITE_JOIN_MEMBER_NTC`) and `mpPartyQuestProgressInfoPacket`.

Each member is a **`cPartyMemberInfo : MtObject`** (`cNetGameServer.h`). The character comes as a list element (`m_CharacterListElement`: the character's id, name, [clan](../../reference/glossary.md#clan) name, server, online status and jobs). The rest places the member in the party: their [pawn](../../reference/glossary.md#pawn) id and index (`m_unPawnId`, `m_nMemberIndex`), their kind (`m_ucMemberType`), their session and join state (`m_ucSessionStatus`, `m_ucJoinState`, an `nParty::E_JOIN_STATE`), and flags for the leader, a pawn, and an entry by play or by invitation (`m_bIsLeader`, `m_bIsPawn`, `m_bIsPlayEntry`, `m_bIsInviteEntry`). A pawn is a member like any other, told apart by `m_bIsPawn` and `m_unPawnId`. The client adds what only it needs: whether the member is connected (`mIsConnect`) and how far they are in sync (`mIsSync[8]`, one flag per `nNetSv::PARTY_SYNC_FLAG`, read and set by `isSync` and `setIsSync`).

What the server sends is four `CData` classes (`Protocol/PacketData/Party.h`). A **`CDataPartyMember`** is the member as the server sends it, the same fields as `cPartyMemberInfo` without the client's flags, plus `m_ucAnyValueList[8]`. A **`CDataPartyListInfo`** is one party in a search result (`m_unServerId`, `m_unPartyId`, `m_MemberList`, `m_unSequence`, `m_ullContentNumber`), and a **`CDataPartyMemberMinimum`** a member's name and index, for the invitation list. The fourth, **`CDataPartyMemberMaxNum`**, gives a party size per content type (`m_unContentType`, `m_unNum`), though no packet class in `S2C.h` carries it.

On screen, the party is a set of menus. **`cMenuPartyManager`** (`cMenuBase.h`) opens the party screen on one of its tabs (`PARTY_MANAGER_TAB`: the list, the main pawn, the support pawns, the party search and the character search), and `cMenuPartyList`, `cMenuPartyMemberList`, `cMenuPartyReq`, `cMenuSimplePartyReq`, `cMenuJoinPartyFlow` and `cMenuBreakupParty` are its steps. **`uGUIPartyList`** draws them. Its `TAB_ID` mirrors the manager's tabs, and its `MODE` (17 states, `MODE_NUM` 17) is the screen's state on each tab, in the same three steps every time: waiting for the server, an empty answer and a list (`MODE_PARTY_SEARCH_WAIT`, `_NONE`, `_LIST`).

Beside the game server works the session layer, **`nSessionManager::cNetSessionManager`**. Creating a party starts there: `cNetGameServer::createParty` first clears the session manager's eight party request records (`clearPartyReqInfo(0)` to `(7)`, rendered). The session manager's `sendInviteCancel`, `sendInviteDecline` and `finalFlow` are the callers of the invitation's cancel, its refusal and the leave.

## How a request advances

Every party action, and every action of the social features, travels the same way: a wrapper records the request, sends it, and waits for the answer that a reader stores and a handler acts on. This section follows the simplest, creating a party, from the menu to the party existing. In the diagram, boxes are the client's steps, the external ones the server and its packets.

```mermaid
--8<-- "diagrams/feature-parties-request.mmd"
```

1. **The wrapper.** `cNetGameServer::createParty()` (rendered) clears the session manager's request records and the kept invitation list, sets `mStatus[28]` to `NET_STAT_ERROR` and `mErrorCode[28]` to `ERROR_CODE_CLIENT_REQ_ERROR`, and reserves a network error dialog for slot 28. Every wrapper does the same with its own slot (the party's: 28 create, 30 set a member value, 32 invite a character, 33 cancel an invitation, 34 refuse, 35 prepare to accept, 40 leave, 41 kick, 42 break up, 43 change the leader, 48 the ready check, 267 the party warp; [all of them](../../reference/parties/packets.md#the-clients-requests-c2s)).
2. **The send.** When `mpConnection` exists, is `CONN_CONNECTED` and has logged in, the wrapper calls `Send_C2S_PARTY_CREATE_REQ()`. A send writes the packet into a `CPacket` and calls `Send` (`Send_C2S_PARTY_JOIN_REQ(in_PartyId)`, rendered: a 16-bit placeholder for the length, two 16-bit header values, then `in_PartyId`; the length is written over the placeholder last). On success the slot becomes `NET_STAT_REQ`, the reserved dialog is cancelled and `mComTimer[28]` starts at 0; otherwise the wrapper returns false and the error stays.
3. **The answer's reader.** `cSeedGameSvConnection::OnPacket_S2C_PARTY_CREATE_RES` (a stub; IDA at 0x2df970) reads `m_usError`, `m_nResult`, `m_unPartyId` and `m_ullContentNumber`, stores the error (or, when it is 0, the result) in `mErrorCode[28]`, sets `mStatus[28]` to `NET_STAT_SUCCESS` when that is 0 and to `NET_STAT_ERROR` with a network error dialog otherwise, then calls the handler.
4. **The handler.** `cNetGameServer::OnPacket_S2C_PARTY_CREATE_RES` (a stub; IDA at 0x36c910) on a result of 0 makes the player the leader (`mSelfMemberIndex` 0, `mLeaderCharacterId` from `mLobbyCharacterId`), stores `mJoinPartyId` and `mPartyContentNumber`, tells the game (`sGame::callbackEntryParty(memberIndex)`) and sets `mIsJoinParty`.
5. **The menu.** The menu that asked reads its slot on every frame until it leaves `NET_STAT_REQ`: `cMenuReadyEntryBoardItem::moveReadyEntryBoardItem` (rendered) calls its wrapper once, then reads `mStatus[400]`, returning success on `NET_STAT_SUCCESS` and cancelling on `NET_STAT_ERROR` once the error dialog closes. The `*_WAIT` modes of `uGUIPartyList` are that wait on the party screen *([inferred](../../reference/glossary.md#inferred) from the names)*.
6. **The notices.** What changes the party for everyone comes unasked: `S2C_PARTY_JOIN_NTC`'s reader (a stub; IDA at 0x2e1410) drops the notice while the client is preparing to return and has neither joined nor a create (slot 28) or join (slot 37) pending, and otherwise reads it and calls `cNetGameServer::OnPacket_S2C_PARTY_JOIN_NTC` (IDA at 0x36d330), which adds each member to the user list (`addUserListFromPartyMember`) and replaces the member list (`setPartyMemberInfoList(leaderCharacterId, hostCharacterId, list, isClear)`, clearing it first when a create is pending); an empty list clears `mPartyMemberInfoVec`. Leaves, kicks, losses, leader and host changes and session states each have their notice ([the packets](../../reference/parties/packets.md)).

### A member's value

One request has no menu behind it. `cNetGameServer::reqPartyMemberSetValue` sends `C2S_PARTY_MEMBER_SET_VALUE_REQ` (index u8, value u8; sent at 0x19B2160, slot 30), and a real 2.3 client sends it twice, about 0.1 s apart, around a quest step that starts an event with NPCs. The answer's reader (`OnPacket_S2C_PARTY_MEMBER_SET_VALUE_RES` 0x2E23E0) only stores the error in slot 30, with a network error dialog when it is not 0: an unserved request shows that dialog over the event. The notice `S2C_PARTY_MEMBER_SET_VALUE_NTC` (0x2E24F0) carries a character id, an index and a value; its reader finds the member by character id and, for an index from 1 to 7, stores whether the value is non-zero in that member's entry. What the values mean is not in the client's names. A server that answers the request with error 0 and the notice, as a real 2.3 client confirmed, shows no dialog.

## An invitation

An invitation involves three players' clients at once, the inviter's, the invited player's and the party's, so it shows how the server relays a request. The packets name the steps; their order here follows the members and the request slots *(inferred: the readers are stubs)*:

1. The leader invites a character: `C2S_PARTY_INVITE_CHARACTER_REQ(in_CharacterId)` (slot 32, `cNetGameServer::inviteParty`, a stub); the server answers `S2C_PARTY_INVITE_CHARACTER_RES` (`m_nResult`, `m_usTimeoutSec`, `m_PartyInfo`).
2. The invited player receives `S2C_PARTY_INVITE_NTC` (`m_PartyInfo : CDataPartyListInfo`, `m_usTimeoutSec`); the client keeps it (`mInvitePartyListInfo`, `mInvitedTimeOutFrame`).
3. The invited player prepares to accept (`C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ`, slot 35) or refuses (`C2S_PARTY_INVITE_REFUSE_REQ`, slot 34, from `cNetSessionManager::sendInviteDecline`); the leader can cancel (`C2S_PARTY_INVITE_CANCEL_REQ(in_ServerId, in_PartyId)`, slot 33).
4. On acceptance the server sends `S2C_PARTY_INVITE_ACCEPT_NTC` (`m_usServerId`, `m_unPartyId`, `m_unStageId`, `m_unPositionId`, `m_ucMemberIndex`; its `ReadPacket` rendered, so the wire order is known): the party may be on another server and another stage, and the client follows it there (`mInvitedStageNo`, `mInvitedPosNo`) *(inferred from the members)*. A failure is `S2C_PARTY_INVITE_FAIL_NTC` (`m_nResult`, `m_usServerId`, `m_unPartyId`).
5. The join: `C2S_PARTY_JOIN_REQ(in_PartyId)` and `S2C_PARTY_JOIN_RES` (`m_nResult`, `m_ucMemberIndex`, `m_ullContentNumber`, `m_unPartyId`; rendered), then every member's `S2C_PARTY_JOIN_NTC`.

The ready check before a content (`C2S_PARTY_INVITE_ENTRY_REQ`, slot 48, from `cMenuReadyCheck::initEntryFlow`; `S2C_PARTY_INVITE_ENTRY_NTC`: `m_unCharacterID`, `m_unNowMember`, `m_unMaxMember`) is the same check the entry board and the quick party use ([entry board](entry-board.md#the-ready-check)).

## The resources

The party reads no data file of its own. Its screens are GUI archives, one per screen class, each a layout ([rGUI](../../reference/resource-classes/gui-and-text/rGUI.md), `.gui`) and its words ([rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md), `.gmd`), measured in the raw client:

| Screen class | Archive | Files |
| --- | --- | --- |
| `uGUIPartyList` | `ui/uGUIPartyList.arc` | a `.gui` and a `.gmd` |
| `uGUIPopPartyList` | `ui/uGUIPopPartyList.arc` | a `.gui` and a `.gmd` |
| `uGUIPopPartyMember` | `ui/uGUIPopPartyMember.arc` | a `.gui` and a `.gmd` |

**Data classes.** The classes these files hold are under [GUI and text](../../reference/data-classes/gui-and-text/index.md) ([`nGUI::OBJECT`](../../reference/data-classes/gui-and-text/nGUI.OBJECT.md), [`nGUI::INSTANCE`](../../reference/data-classes/gui-and-text/nGUI.INSTANCE.md), [`nGUI::VARIABLE`](../../reference/data-classes/gui-and-text/nGUI.VARIABLE.md)).

## Types and categories

The enums are DWARF's ([all of them, with the code that names each](../../reference/parties/enums.md)):

- **`nParty::E_JOIN_STATE`**: `NONE`, `PREPARE`, `ON`, a member's join state (`m_ucJoinState`), so a member can be in the list before being in the party.
- **`nNetSv::E_CONTENT_TYPE`**: `NORMAL` 1, `WORLD_QUEST`, `CYCLE`, `END`, `ENTRY_DEBUG`, `QUICK_PARTY_MAIN_QUEST`, `QUICK_PARTY_AREA`, `LARGE` 8: the kinds of content a party plays, the type `CDataPartyMemberMaxNum::m_unContentType` and the quick party's `C2S_QUICK_PARTY_REGISTER_REQ(in_ContentType, ...)` carry *(inferred from the parameter names)*.
- **`nNetSv::PARTY_SYNC_FLAG`**: `PARTY_SYNC_01` to `_07`, the seven things a member's `mIsSync[]` tracks; DWARF names them only by number.
- **`cNetGameServer::SEARCH_TYPE`**: `PARTY`, `QUICK`, `CHARACTER`, `PAWN`, `CLAN`, `ENTRY_BOARD`, the six searches the game server runs, each with its filter member (`mPartyFilterParam`, `mQuickFilterParam`, `mCharacterFilterParam`, `mPawnFilterParam`, `mClanFilterParam`, `mEntryBoardFilterParam`).
- **`cMenuPartyManager::PARTY_MANAGER_TAB`** and **`uGUIPartyList::TAB_ID`**: the party screen's five tabs; **`uGUIPartyList::MODE`**: the screen's 17 states.
- **`sNetworkExt::MATCH_TYPE`**: `INVITE`, `QUICK`, `ENTRYBOARD`, the three ways a party forms.

## Client side and server side

Putting the pieces together, each side decides its own part of a party, as far as the evidence reaches.

- **The client decides** when to ask (the menus), what it shows while it waits, and whether to drop a notice that comes at the wrong time (the join notice's guard above). It refuses to send while the connection is down or not logged in, and shows an error for any answer whose error or result is not 0.
- **The server decides** everything about the party itself: whether a party may be created or joined, its id and content number, the member indices, who leads and who hosts, who is kicked and when a member is lost, how long an invitation lasts (`m_usTimeoutSec`), what a search finds. The ELF holds no server code: the rules behind a refusal (`m_nResult`) and the meaning of each result value are outside it *(inferred from the request and answer members)*.
- **Where the evidence stops:** the 34 readers and most handlers are stubs; the steps above that cite IDA are read only as far as written, and `m_ucAnyValueList[8]` (set by `C2S_PARTY_MEMBER_SET_VALUE_REQ(in_Index, in_Value)`, slot 30) has no meaning in the client's names.

## Two requests, packet by packet

Two requests make the mechanism concrete, each followed packet by packet.

### Creating a party

`cNetGameServer::createParty()` uses slot 28 and sends `C2S_PARTY_CREATE_REQ` with no fields. The server answers `S2C_PARTY_CREATE_RES`: after the error, a 32-bit `m_nResult`, a 32-bit `m_unPartyId` and a 64-bit `m_ullContentNumber` (the reader's order, IDA at 0x2df970). On a result of 0 the player is member 0 and the leader, and the game is told (`sGame::callbackEntryParty`). The member list itself comes with the next `S2C_PARTY_JOIN_NTC`, whose reader the create's pending slot lets through.

### Leaving a party

`cNetGameServer::finalPartyFlow()` (rendered) is a small state machine on `mFlow[1].mRno0`: in step 0 or 1 it sends `C2S_PARTY_LEAVE_REQ` on slot 40 and moves to step 2 on success, or to step 4 when the connection is down or the send fails. The server answers `S2C_PARTY_LEAVE_RES` (`m_nResult`) and tells the others `S2C_PARTY_LEAVE_NTC` (`m_unCharacterID`). The session manager starts it (`cNetSessionManager::finalFlow`).

## Sources and method

- The classes, members, enums and parameter names: the exported headers under [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`cNetGameServer.h`, `cMenuBase.h`, `nNet.h`, `sNetworkExt.h`, `uGUIPartyList.h`, `uGUIPopPartyList.h`, `uGUIPopPartyMember.h`, `Protocol/PacketData/Party.h`, `Protocol/UserSession/S2C.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- IDA 9.5's decompilation of the ELF on a private copy of the database, read-only, for the stubs named above.
- The GUI files: the raw client's file names.
