# Clans

How the client shows and runs a [clan](../../reference/glossary.md#clan): the clan's two halves (what its members set and what the server keeps), joining by request, by invitation and by the scout board, the ranks and permissions, the emblem, and the clan base with its shop, concierge and partner [pawns](../../reference/glossary.md#pawn). Like a [party](parties.md), a clan lives on the server; every clan action is one request of the party page's mechanism (a `cNetGameServer` wrapper, a request slot that tracks the request, a reader, a handler). For readers who know the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The clan's 57 classes (the 43 clan menus of `cMenuBaseClan.h`, `cGUIClanExecutor`, the clan screens `uGUIClan*`, `sClanKyoten`, [`cEmblemColorTable`](../../reference/data-classes/gui-and-text/cEmblemColorTable.md)) hold 488 methods with code: 352 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 136 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). Of its 39 requests, 32 have a rendered wrapper; its 56 answers have 5 rendered `ReadPacket` bodies (`S2C_CLAN_BASE_GET_INFO_RES`, `S2C_CLAN_SET_MEMBER_RANK_NTC`, `S2C_CLAN_SHOP_BUY_ITEM_NTC` and the two shop lists) and all 56 readers are stubs. `sClanKyoten::initKyoten` is a stub, read here in [IDA](../../reference/glossary.md#ida) (corroboration only).

## At a glance

| | Client side | Server side ([packets](../../reference/glossary.md#packet)) |
| --- | --- | --- |
| The clan | the player's clan and the one being viewed (`cNetGameServer::mMyClanParam`, `mClanParam : CClanParam`), the member list (`mMyClanMemberList`) | `S2C_CLAN_GET_MY_INFO_RES` (`m_CreateParam : CDataClanParam`, `m_llLeaveTime`), `S2C_CLAN_GET_INFO_RES`, `S2C_CLAN_GET_MEMBER_LIST_RES`, `S2C_CLAN_JOIN_SELF_NTC` |
| What members set | the edit screens (`uGUIClanEditBase`, the 10 `cMenuEditClan*` menus) | `CDataClanUserParam`: name, short name, emblem, motto, active days and hours, characteristic, published, comment, board message |
| What the server keeps | | `CDataClanServerParam`: `m_unID`, level `m_usLv`, `m_usMemberNum`, the master, the points (`m_unTotalClanPoint`, `m_unMoneyClanPoint`, `m_unNextClanPoint`), the base's state |
| Ranks and permissions | | `CDataClanMemberInfo::m_unRank`, `m_unPermission`; `S2C_CLAN_SET_MEMBER_RANK_NTC` |
| The emblem | the colours ([rEmblemColorTable](../../reference/resource-classes/gui-and-text/rEmblemColorTable.md), 32 rows), the marks and bases (textures in the GUI archives) | the clan's four choices in `CDataClanUserParam` |
| The clan base | `sClanKyoten`: which parts of the base are open (`mbOpenLot[6]`), its pawns' and NPCs' talk | `S2C_CLAN_BASE_GET_INFO_RES`: the released functions and dungeons, the pawn expedition, the partner pawns, the concierge, the shop's names, the clan values |
| The clan shop | | `S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES`, `..._BUFF_ITEM_LIST_RES` (each item's price in clan points, level, prerequisites), `S2C_CLAN_POINT_ADD_NTC` |

So the client holds the clan's screens, its colour table and its copy of the clan; the server holds the clan itself, its members, ranks, points, level, history and what its base has bought.

## The construction

A clan has two halves in the client: what its members set, such as its name and emblem, and what the server keeps, such as its members and points. The diagram shows the objects that hold each.

```mermaid
--8<-- "diagrams/feature-clans-classes.mmd"
```

Everything about a clan comes from the server, so the client's record of it sits on the game server's client, **`cNetGameServer`**. It holds two clans, the player's own (`mMyClanParam`) and the one on screen (`mClanParam`), the members (`mMyClanMemberList : ClanMemberInfoVec`, `mClanMemberUpdate`), the clans that invited the player directly (`mClanDirectInvitedList`), the request being approved (`mClanApproveReqId`) and the search filter (`mClanFilterParam : CClanSearchParam`). For the screens, its connection also keeps whole answers to read later: the member list, the search, the join requests, the scout entries, the invitations, the base, the concierge, both shop lists and the history, ten members from `mpClanMemberListPacket` to `mpClanGetHistoryPacket`. When the rest of the game needs to know something about the clan, it asks `sNetworkExt`: `isClanMember(characterId)`, `isClanLeader()`, `isClanBaseInfoValid()`, `getClanFunctionInfo()`.

The clan itself travels in two halves, and the split is the one this section opened with (`Protocol/PacketData/Clan.h`, 27 `CData` classes). A `CDataClanParam` holds `m_ClanUserParam : CDataClanUserParam`, what the master and the members set and send back with `C2S_CLAN_CREATE_REQ(in_CreateParam)` and `C2S_CLAN_UPDATE_REQ(in_CreateParam)`, and `m_ClanServerParam : CDataClanServerParam`, what only the server writes. A member is a `CDataClanMemberInfo`: their rank and permissions (`m_unRank`, `m_unPermission`), when they joined, last logged in and left (`m_llCreated`, `m_llLastLoginTime`, `m_llLeaveTime`) and the character (`m_CharacterListElement`).

What a player does to a clan is done through menus, 43 classes in `cMenuBaseClan.h`. Most are one action each, such as `cMenuCreateClan`, `cMenuApplyClan`, `cMenuApproveClan`, `cMenuQuitClan`, `cMenuClanExpelMember`, `cMenuClanChangeMaster`, `cMenuClanSetMemberRank`, `cMenuClanAuthority`, `cMenuClanScoutEntry`, `cMenuInviteClan` and `cMenuClanDirectInvite`. Managers group them by purpose, each with a `MODE` (`cMenuClanApplyManager`, `cMenuClanInfoManager`), and a family of edit menus changes the clan's user half: its days and hours, motto, features, emblem, comment and message (`cMenuEditClanDay`, `...Hour`, `...Motto`, `...Feature`, `...Emblem`, `...Comment`, `...Message`), its name (`cMenuSetClanName`) and a member's nickname (`cMenuSetClanNickName`). `cGUIClanExecutor` runs the clan's GUI side in ten steps (`PR`).

The screens show the result. `uGUIClanStatus` is the clan's page, with tabs for its status, its members and its history (`TAB_STATUS`, `TAB_MEMBER`, `TAB_HISTORY`) and the member columns in `COLUMN_ID`. Beside it stand the search (`uGUIClanSearch`), the scouting (`uGUIClanScout`, `uGUIClanScoutEntry`), the editors (`uGUIClanEdit*`) and the emblem (`uGUIClanEmblem`). Emblems appear far beyond the clan's own screens, and so the base of every screen, `uGUIBase`, holds `mpEmblemColorTable : rEmblemColorTable*`.

The clan base is **`sClanKyoten : cSystem`** (`sClanKyoten.h`; *kyoten* means base). The [lobby](../../reference/glossary.md#lobby) drives it: `aLobby` calls its `initLobby`, `move` and `finalLobby` (rendered). On entering the base, `initKyoten(isClanK)` (a stub; IDA at 0x74a9d0) sets up the emblem textures (`sOmManager::cClanEmblemTextureCtrl::setup`) and creates a `uGUIClanEmblem`. Then, once the base's information has arrived (`isClanBaseInfoValid`), it opens each part of the base whose id, 1 to 5, is among the released functions (`CDataClanFunctionInfo::m_ReleaseIdList` into `mbOpenLot[1..5]`), and starts the base's pawns and shop. Its `move` does its work only in the base (`mbClanK`, rendered). The system also keeps what the pawns say there, by personality, for the pawn expedition and for the base (`mPawnExpeditionTalkData[9]`, `mPawnClanBaseTalkData[9]`). Whether the player may be offered the talk that releases the base is `isEnableReleaseTalk()` (rendered): true only for the clan's leader, while the base is not yet released and the server allows it (`m_bCanClanBaseRelease`).

## How a member joins

A player joins a clan in one of three ways, and each is a short chain of requests through the party page's mechanism (the request slots are those the wrappers' rendered bodies use):

1. **By request.** The player searches (`C2S_CLAN_SEARCH_REQ(in_SearchParam)`, request slot 282 (its index in the game server's table of pending requests, [Parties](parties.md) explains it); `S2C_CLAN_SEARCH_RES`: per clan its id, name, level, members, motto, emblem, master and creation time), applies (`C2S_CLAN_REGISTER_JOIN_REQ(in_ClanID)`, slot 283; the clan's officers get `S2C_CLAN_REGISTER_JOIN_NTC`) and can withdraw (`C2S_CLAN_CANCEL_JOIN_REQ`, slot 285). An officer lists the requests (`C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ`) and approves or denies (`C2S_CLAN_APPROVE_JOIN_REQ(in_RequestID, in_IsApprove)`, slot 287, from `allowClan` and `denyClan`); a denial reaches the player as `S2C_CLAN_JOIN_DISAPPROVE_NTC`.
2. **By direct invitation.** An officer invites a character (`C2S_CLAN_INVITE_REQ(in_CharacterId)`, slot 306); the character gets `S2C_CLAN_INVITE_NTC` (`m_unClanId`, `m_wstrClanName`, the inviter) and accepts (`C2S_CLAN_INVITE_ACCEPT_REQ(in_ClanId)`, slot 307).
3. **By the scout board.** A clanless player posts a scout entry (`C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ(in_Param)`, slot 296: `CDataClanScoutEntryParam` with the wished level, members, motto, days, hours, characteristic and a comment); clans search the entries (`..._SEARCH_REQ`, slot 298) and invite (`..._INVITE_REQ(in_ScoutEntryID)`, slot 300); the player sees the invitations (`..._GET_INVITED_LIST_REQ`, slot 303) and approves one (`..._APPROVE_INVITED_REQ(in_InviteID, in_IsApprove)`, slot 304).

Whichever way, the server sends the new member `S2C_CLAN_JOIN_SELF_NTC` (`m_ClanParam`, `m_SelfInfo`, `m_MemberList`) and the others `S2C_CLAN_JOIN_MEMBER_NTC`. The reader of the first (a stub; IDA at 0x3193c0) calls the rendered `ReadPacket`, then stores the clan and the members (`cNetGameServer::setMyClanParam`, `setMyClanMemberList`) and writes a line through `sChat` with a GUI message (IDA, read no further).

Leaving is `C2S_CLAN_LEAVE_MEMBER_REQ` (slot 290, `quitClan`); expelling `C2S_CLAN_EXPEL_MEMBER_REQ(in_CharacterID)` (slot 291); handing over the master `C2S_CLAN_NEGOTIATE_MASTER_REQ(in_CharacterID)` (slot 292); setting a rank and its permissions `C2S_CLAN_SET_MEMBER_RANK_REQ(in_CharacterID, in_Rank, in_Permission)`, which every member hears as `S2C_CLAN_SET_MEMBER_RANK_NTC` (`m_unClanID`, `m_unCharacterID`, `m_unRank`, `m_unPermission`; rendered).

## The clan base

A clan that has grown can open a base of its own, a place with a shop, a concierge and partner pawns. The clan's leader releases the base (`C2S_CLAN_BASE_RELEASE_REQ`, slot 545, once `isEnableReleaseTalk`), and the server says when it changes (`S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC`: `m_ucState`). `C2S_CLAN_BASE_GET_INFO_REQ` (slot 308) brings what the base holds, in `S2C_CLAN_BASE_GET_INFO_RES` (rendered): `m_FunctionInfo` and `m_DungeonInfo` (the released function and dungeon ids), `m_PawnExpeditionInfo` (`m_ucSallyStatus`, `m_ucGoldenSallyPrice`, `m_ucChargeSallyPrice`: the pawn expedition), `m_PartnerPawnInfo` (the player's and the members' partner pawns), `m_ConciergeInfo` (the concierge NPC and the NPCs to choose from, each with a price), `m_ShopLineupNameList` and `m_ClanValueInfoList` (`m_ucType`, `m_unValue`).

- **The shop** sells functions and buffs for clan points: the lists (`C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ`, slot 546, and `..._BUFF_ITEM_LIST_REQ`, slot 547) give per item a lineup id, the points it costs, the clan level it needs, the items it needs first (`m_RequireLineupId`) and what it does (`CDataClanShopFunctionInfo`, `CDataClanShopBuffInfo`: `m_unBuffID`, `m_ucBuffType`); buying is `C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ(in_LineupId)` (slot 548) or `..._BUY_BUFF_ITEM_REQ` (slot 549), and every member hears `S2C_CLAN_SHOP_BUY_ITEM_NTC` (what is bought now, the buyer's name, the points left; rendered). A bought function's id is what `initKyoten` reads to open a part of the base *([inferred](../../reference/glossary.md#inferred): the function ids and the base's open parts are the same `m_ReleaseIdList`)*.
- **The concierge**: `C2S_CLAN_CONCIERGE_GET_LIST_REQ` (slot 541) and `C2S_CLAN_CONCIERGE_UPDATE_REQ(in_NpcId, in_Price)` (slot 540) choose the base's NPC.
- **Points and level**: `S2C_CLAN_POINT_ADD_NTC` (`m_unClanPoint`, `m_unTotalClanPoint`, `m_unMoneyClanPoint`) and `S2C_CLAN_LEVEL_UP_NTC` (`m_unClanLV`, `m_unNextClanPoint`). How the members earn points is the server's.

## The resources

| Class | Files | Path | Who reads it |
| --- | --- | --- | --- |
| [rEmblemColorTable](../../reference/resource-classes/gui-and-text/rEmblemColorTable.md) | 1 (32 colours) | `ui/menu_cmn/ui/02_clan/emblemColorTable.ect` | `uGUIBase::mpEmblemColorTable` |
| the emblem textures | 33 marks in one folder (`emblem00_ID.tex` to `emblem32_ID.tex`), the two bases (`clan_emblembase00_ID.tex`, `..01_ID.tex`) in nine screens' archives | `ui/<screen>/ui/00_common/...` | the screens that draw an emblem (`clanemblem.gui` in 9 archives) |
| the clan screens | `ui/uGUIClanStatus.arc`, `uGUIClanSearch.arc`, `uGUIClanEdit.arc`, `uGUIClanEmblem.arc`, `uGUIEmblemEdit.arc`, `uGUIClanScout.arc`, `uGUIClanList.arc`, `uGUIClanShop.arc`: [rGUI](../../reference/resource-classes/gui-and-text/rGUI.md) layouts and [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) tables | `ui/<class>/...` | the `uGUIClan*` classes |
| the clan base | `clankyoten.arc` (a top-level archive) | `clankyoten/...` | the base [stage](../../reference/glossary.md#stage): `kyoten` is 拠点, "base", and stage 210 is クラン拠点, "Clan Hall", in the stage list ([stage names](../../reference/names/stages.md)) |

The counts come from the raw client's file names: 136 files whose path names a clan or an emblem. [ddon-extractor](../../reference/glossary.md#ddon-extractor) writes no JSON for rEmblemColorTable; its class page decodes the one file.

**Data classes.** The classes these files hold are under [GUI and text](../../reference/data-classes/gui-and-text/index.md) ([`nGUI::OBJECT`](../../reference/data-classes/gui-and-text/nGUI.OBJECT.md), [`nGUI::INSTANCE`](../../reference/data-classes/gui-and-text/nGUI.INSTANCE.md), [`nGUI::VARIABLE`](../../reference/data-classes/gui-and-text/nGUI.VARIABLE.md)).

## Naming

A clan is a number, `CDataClanServerParam::m_unID` (`in_ClanID` in the requests), with a name and a short name (`m_wstrName`, `m_wstrShortName`). The emblem is four small numbers: a mark (`m_ucEmblemMarkType`, `nNet::CLAN_EMBLEM_MARK`: default 1, max 20), a base shape (`m_ucEmblemBaseType`, `CLAN_EMBLEM_BASE`: max 20), and the base's main and sub colours (`m_ucEmblemBaseMainColor`, `m_ucEmblemBaseSubColor`, `CLAN_EMBLEM_COLOR`: main default 1, sub default 2, max 128). The colour table has 32 rows and the mark folder 33 textures; how a number picks a row or a texture is in stubs and not read here.

## Types and categories

The enums are DWARF's ([all of them, with the code that names each](../../reference/clans/enums.md)):

- **`nClan::E_CLAN_PERMISSION`** (12): `NONE`, `JOIN_REQUEST_OK`, `JOIN_REQUEST_NG`, `SCOUT_ENTRY_INVITE`, `MEMBER_KICK`, `MASTER_NEGOTIATE`, `STATUS_CHANGE`, `POSITION_SET`, `INVITE`, `SHOP_BUY`, `CONCIERGE_CHANGE`, `BASE_RELEASE`: what a rank may do, one value per officer action above. `m_unPermission` is a 32-bit field, which fits a bit per permission *(inferred)*.
- **What a clan says about itself** (`nNet`): `CLAN_DAY` (`EVERYDAY` 2, `WEEKDAY` 4, `WEEKEND` 8, `HOLIDAY` 16) and `CLAN_HOUR` (`ANYTIME` 2, `MORNING` 4, `DAYTIME` 8, `NIGHT` 16) are bit values, so a clan can name several; `CLAN_MOTTO` (up to 7) and `CLAN_FEATURE` (up to 23) are counts whose texts are the GUI's. They fill `m_unActiveDays`, `m_unActiveTime`, `m_unMotto` and `m_unCharacteristic`, and the same four are the search's and the scout entry's terms.
- **The emblem** (`CLAN_EMBLEM_MARK`, `CLAN_EMBLEM_BASE`, `CLAN_EMBLEM_COLOR`): above.
- **The screens**: `uGUIClanStatus::TAB_ID`, `uGUIClanStatusBase::MEMBER_DISP_MODE` and `COLUMN_ID`, `cMenuClanApplyManager::MODE` and `cMenuClanInfoManager::MODE`.

## Client side and server side

Putting the pieces together, each side decides its own part of a clan, as far as the evidence reaches.

- **The client decides** what its members type and choose (the user half of the clan), which screens show what, and, in the base, which parts to show open from the released ids.
- **The server decides** whether a clan may be created (`C2S_CLAN_CAN_CREATE_REQ`), its id, its level and points, who is in it and at what rank, what each rank may do, the history (`S2C_CLAN_GET_HISTORY_RES`: per entry a date, a type, a name and three values), what the shop offers and costs, what the base has bought, and the pawn expedition. The ELF holds no server code: how points are earned, the level thresholds and the shop's catalogue are outside it *(inferred from the members)*.
- **Where the evidence stops:** the readers are stubs; `CDataClanHistoryElement::m_ucType` and `CDataClanValueInfo::m_ucType` have no enum in DWARF; the partner pawns' requests (`C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ`, `..._DATA_GET_REQ(in_PawnID)`) have no rendered wrapper.

## Two clans, packet by packet

Two exchanges make the rest concrete, each followed packet by packet.

### Founding a clan

`C2S_CLAN_CAN_CREATE_REQ` asks whether the player may found one; `C2S_CLAN_CREATE_REQ(in_CreateParam)` sends the user half (the name, the short name, the emblem's four numbers, motto, days, hours, characteristic, published, comment, board message); `S2C_CLAN_CREATE_RES` returns the whole clan (`m_ClanParam`, both halves, the server's with its new `m_unID`, level and the founder as `m_MasterInfo`) and its first member list.

### A member buys a buff for the base

`C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ` (slot 547) brings `S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES` (rendered): the items (`m_BuffItemList`, each its lineup, price, level, icon, name, buffs and prerequisites), the clan's points and what is bought now (`m_ShopInfo`: `m_unClanPoint`, `m_CurrentFunctionList`, `m_CurrentBuffList`). A member whose rank allows `CLAN_PERMISSION_SHOP_BUY` sends `C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ(in_LineupId)` (slot 549); the answer gives the points left and the bought lineup (`S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES`: `m_unClanPoint`, `m_LineupBuffList`), and the others hear `S2C_CLAN_SHOP_BUY_ITEM_NTC`.

## Sources and method

- The classes, members, enums and parameter names: the exported headers under [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`cNetGameServer.h`, `cMenuBaseClan.h`, `cGUIClanExecutor.h`, `sClanKyoten.h`, `uGUIClan*.h`, `uGUIBase.h`, `nNet.h`, `rEmblemColorTable.h`, `Protocol/PacketData/Clan.h`, `Protocol/UserSession/S2C.h`); [the packets](../../reference/clans/packets.md) and [the enums](../../reference/clans/enums.md).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names. IDA 9.5's decompilation of the ELF on a private copy, read-only, for `initKyoten` and the join notice's reader.
- The files: the raw client's file names.
