# Clans: packets

Every [packet](../glossary.md#packet) of the feature as [DWARF](../glossary.md#dwarf) declares it (the export's `Protocol/UserSession/S2C.h` and `cNetGameServer.h`), with the state of its code in the reconstruction. The explanation is [Clans](../../explanation/features/clans.md).

- **Members** are the packet class's data members in declaration order, without the two every packet has (`m_usError`, the answer's error code, and `m_bIsReceived`). Where *ReadPacket* is `rendered`, its body reads them in this order (the wire order); `inlined in its reader` means the [ELF](../glossary.md#elf) has no out-of-line `ReadPacket` and the reads sit inside `cSeedGameSvConnection::OnPacket_<name>`, whose body was not read for this page, so the order is the declaration's. `rendered` stands for a function with a body, `stub` for one without ([stub](../glossary.md#stub)).
- **Reader** is `cSeedGameSvConnection::OnPacket_<name>(CPacket*)`, which reads the packet, sets the request's status and calls the **handler**, `cNetGameServer::OnPacket_<name>(packet&)`; `none` means the ELF has no out-of-line copy of that function.
- A request is `cSeedGameSvConnection::Send_<name>`, whose parameters (DWARF's names) are the packet's fields; the *wrapper* is the `cNetGameServer` function that calls it, and the *request slot* the index it sets in `mStatus[]`, `mErrorCode[]` and `mComTimer[]`. The last column names [rendered bodies](../glossary.md#rendered-body) that call a function of the wrapper's name (a lead: a name match, not a resolved call). It was filled when fewer functions had bodies, so an empty cell is no proof that no caller exists.

A packet belongs to the feature whose data its payload carries; the packets named for this feature that carry another's are listed at the end.

### The server's packets (S2C)

| Packet | Members (DWARF, in declaration order) | ReadPacket | Reader (`cSeedGameSvConnection`) | Handler (`cNetGameServer`) |
| --- | --- | --- | --- | --- |
| `S2C_CLAN_APPROVE_JOIN_RES` | `m_nResult`, `m_unClanID` | inlined in its reader | rendered | none |
| `S2C_CLAN_BASE_GET_INFO_RES` | `m_nResult`, `m_FunctionInfo`, `m_DungeonInfo`, `m_PawnExpeditionInfo`, `m_PartnerPawnInfo`, `m_ConciergeInfo`, `m_ShopLineupNameList`, `m_ClanValueInfoList` | rendered | rendered | none |
| `S2C_CLAN_BASE_RELEASE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC` | `m_ucState` | inlined in its reader | rendered | none |
| `S2C_CLAN_CANCEL_JOIN_NTC` | `m_nRequestId` | inlined in its reader | rendered | none |
| `S2C_CLAN_CANCEL_JOIN_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_CONCIERGE_GET_LIST_RES` | `m_nResult`, `m_ConciergeItemList`, `m_unClanPoint` | inlined in its reader | rendered | none |
| `S2C_CLAN_CONCIERGE_UPDATE_RES` | `m_nResult`, `m_unNpcId`, `m_unClanPoint` | inlined in its reader | rendered | none |
| `S2C_CLAN_CREATE_RES` | `m_nResult`, `m_ClanParam`, `m_MemberList` | rendered | rendered | none |
| `S2C_CLAN_EXPEL_MEMBER_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_GET_HISTORY_RES` | `m_nResult`, `m_ClanHistoryList` | inlined in its reader | rendered | none |
| `S2C_CLAN_GET_INFO_RES` | `m_nResult`, `m_CreateParam` | inlined in its reader | rendered | rendered |
| `S2C_CLAN_GET_MEMBER_LIST_RES` | `m_nResult`, `m_MemberList` | inlined in its reader | rendered | none |
| `S2C_CLAN_GET_MEMBER_NUM_RES` | `m_nResult`, `m_usMemberNum` | inlined in its reader | rendered | none |
| `S2C_CLAN_GET_MY_INFO_RES` | `m_nResult`, `m_CreateParam`, `m_llLeaveTime` | rendered | stub | none |
| `S2C_CLAN_GET_MY_MEMBER_LIST_RES` | `m_nResult`, `m_MemberList` | inlined in its reader | rendered | none |
| `S2C_CLAN_INVITE_ACCEPT_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_INVITE_NTC` | `m_unClanId`, `m_wstrClanName`, `m_CharacterListElement` | inlined in its reader | rendered | none |
| `S2C_CLAN_INVITE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_JOIN_DISAPPROVE_NTC` | `m_JoinReq` | inlined in its reader | rendered | none |
| `S2C_CLAN_JOIN_MEMBER_NTC` | `m_unClanID`, `m_MemberInfo` | inlined in its reader | rendered | none |
| `S2C_CLAN_JOIN_NOTICE` | `m_unCharacterID` | inlined in its reader | rendered | none |
| `S2C_CLAN_JOIN_SELF_NTC` | `m_ClanParam`, `m_SelfInfo`, `m_MemberList` | rendered | rendered | none |
| `S2C_CLAN_LEAVE_MEMBER_NTC` | `m_unClanID`, `m_CharacterListElement` | inlined in its reader | rendered | none |
| `S2C_CLAN_LEAVE_MEMBER_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_LEVEL_UP_NTC` | `m_unClanLV`, `m_unNextClanPoint` | inlined in its reader | rendered | none |
| `S2C_CLAN_NEGOTIATE_MASTER_NTC` | `m_unClanID`, `m_MemberInfo` | inlined in its reader | rendered | none |
| `S2C_CLAN_NEGOTIATE_MASTER_RES` | `m_nResult`, `m_unMemberID` | inlined in its reader | rendered | none |
| `S2C_CLAN_PARTNER_PAWN_DATA_GET_RES` | `m_nResult`, `m_unPawnID`, `m_PawnInfo` | inlined in its reader | rendered | none |
| `S2C_CLAN_PARTNER_PAWN_LIST_GET_RES` | `m_nResult`, `m_MyPartnerPawnList`, `m_MemberPartnerPawnList` | inlined in its reader | rendered | none |
| `S2C_CLAN_POINT_ADD_NTC` | `m_unClanPoint`, `m_unTotalClanPoint`, `m_unMoneyClanPoint` | inlined in its reader | rendered | none |
| `S2C_CLAN_REGISTER_JOIN_NTC` | `m_CharacterListElement` | inlined in its reader | rendered | none |
| `S2C_CLAN_REGISTER_JOIN_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES` | `m_nResult`, `m_unInviteID` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC` | `m_unInviteId` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES` | `m_nResult`, `m_unInviteID` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_CANCEL_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC` | `m_unInviteId` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES` | `m_nResult`, `m_InviteInfo` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES` | `m_nResult`, `m_InviteInfo` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_GET_MY_RES` | `m_nResult`, `m_MyEntries` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_INVITE_NTC` | `m_unInviteID`, `m_ClanInfo` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_INVITE_RES` | `m_nResult`, `m_unScoutEntryID` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_REGISTER_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_SCOUT_ENTRY_SEARCH_RES` | `m_nResult`, `m_SearchResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_SEARCH_RES` | `m_nResult`, `m_ClanList` | inlined in its reader | rendered | none |
| `S2C_CLAN_SETTING_UPDATE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CLAN_SET_MEMBER_RANK_NTC` | `m_unClanID`, `m_unCharacterID`, `m_unRank`, `m_unPermission` | rendered | rendered | none |
| `S2C_CLAN_SET_MEMBER_RANK_RES` | `m_nResult`, `m_unMemberID`, `m_unRank` | inlined in its reader | rendered | none |
| `S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES` | `m_nResult`, `m_unClanPoint`, `m_LineupBuffList` | inlined in its reader | rendered | none |
| `S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES` | `m_nResult`, `m_unClanPoint`, `m_LineupFunctionList` | inlined in its reader | rendered | none |
| `S2C_CLAN_SHOP_BUY_ITEM_NTC` | `m_FunctionList`, `m_BuffList`, `m_ConciergeList`, `m_BuyerName`, `m_unClanPoint` | rendered | stub | none |
| `S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES` | `m_nResult`, `m_BuffItemList`, `m_unClanPoint`, `m_ShopInfo` | rendered | rendered | none |
| `S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES` | `m_nResult`, `m_FunctionItemList`, `m_unClanPoint`, `m_ShopInfo` | rendered | rendered | none |
| `S2C_CLAN_UPDATE_NTC` | (none) | inlined in its reader | rendered | none |
| `S2C_CLAN_UPDATE_RES` | `m_nResult` | inlined in its reader | rendered | none |

### The client's requests (C2S)

| Packet | `Send_` parameters (DWARF) | Rendered wrapper | Request slot | Rendered bodies calling a function of the wrapper's name |
| --- | --- | --- | --- | --- |
| `C2S_CLAN_APPROVE_JOIN_REQ` | `u32 in_RequestID`, `b8 in_IsApprove` | `cNetGameServer::allowClan`, `cNetGameServer::denyClan` | 287 |  |
| `C2S_CLAN_BASE_GET_INFO_REQ` | (none) | `cNetGameServer::getClanBaseInfo` | 308 | `cMenuGetClanBaseInfo::moveGetClanBaseInfo` |
| `C2S_CLAN_BASE_RELEASE_REQ` | (none) | `cNetGameServer::reqClanBaseRelease` | 545 |  |
| `C2S_CLAN_CANCEL_JOIN_REQ` | (none) | `cNetGameServer::cancelJoinClan` | 285 | `cMenuCancelApplyClan::moveCancelApplyClan` |
| `C2S_CLAN_CAN_CREATE_REQ` | (none) |  |  |  |
| `C2S_CLAN_CONCIERGE_GET_LIST_REQ` | (none) | `cNetGameServer::getClanConciergeList` | 541 |  |
| `C2S_CLAN_CONCIERGE_UPDATE_REQ` | `u32 in_NpcId`, `u32 in_Price` | `cNetGameServer::updateClanConcierge` | 540 |  |
| `C2S_CLAN_CREATE_REQ` | `const CClanUserParam& in_CreateParam` | `cNetGameServer::createClan` | 288 |  |
| `C2S_CLAN_EXPEL_MEMBER_REQ` | `u32 in_CharacterID` | `cNetGameServer::expelClanMember` | 291 |  |
| `C2S_CLAN_GET_HISTORY_REQ` | (none) | `cNetGameServer::getClanHistory` | 309 |  |
| `C2S_CLAN_GET_INFO_REQ` | `u32 in_ClanID` | `cNetGameServer::getClanInfo` | 294 |  |
| `C2S_CLAN_GET_MEMBER_LIST_REQ` | `u32 in_ClanID` | `cNetGameServer::getClanMemberList` | 289 | `uGUIRankingBoard::requestGetClanMember` |
| `C2S_CLAN_GET_MEMBER_NUM_REQ` | `u32 in_ClanID` |  |  |  |
| `C2S_CLAN_GET_MY_INFO_REQ` | (none) | `cNetGameServer::getMyClan` | 288 | `cMenuClanInfoDisp::moveClanInfoDisp`, `cMenuGetMyClan::moveGetMyClan` |
| `C2S_CLAN_GET_MY_MEMBER_LIST_REQ` | (none) | `cNetGameServer::getClanMemberList` | 289 | `uGUIRankingBoard::requestGetClanMember` |
| `C2S_CLAN_INVITE_ACCEPT_REQ` | `u32 in_ClanId` | `cNetGameServer::allowInviteClanDirect` | 307 | `cMenuClanApproveDirectInvite::moveClanApproveDirectInvite` |
| `C2S_CLAN_INVITE_REQ` | `u32 in_CharacterId` | `cNetGameServer::inviteClanDirect` | 306 |  |
| `C2S_CLAN_LEAVE_MEMBER_REQ` | (none) | `cNetGameServer::quitClan` | 290 | `cMenuQuitClan::moveQuitClan` |
| `C2S_CLAN_NEGOTIATE_MASTER_REQ` | `u32 in_CharacterID` | `cNetGameServer::changeClanMaster` | 292 |  |
| `C2S_CLAN_PARTNER_PAWN_DATA_GET_REQ` | `u32 in_PawnID` |  |  |  |
| `C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ` | (none) |  |  |  |
| `C2S_CLAN_REGISTER_JOIN_REQ` | `u32 in_ClanID` | `cNetGameServer::reqJoinClan` | 283 |  |
| `C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ` | `u32 in_InviteID`, `b8 in_IsApprove` | `cNetGameServer::allowInvitedClan`, `cNetGameServer::denyInvitedClan` | 304 | `cMenuApproveInvitedClan::moveApproveInvitedClan` |
| `C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ` | `u32 in_InviteID` | `cNetGameServer::cancelInviteClan` | 302 | `cMenuCancelInviteClan::moveCancelInviteClan` |
| `C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ` | (none) | `cNetGameServer::reqClanScoutEntryCancel` | 297 | `cMenuCancelClanScoutEntry::moveCancelClanScoutEntry` |
| `C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ` | (none) | `cNetGameServer::getClanInvitedList` | 303 |  |
| `C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ` | (none) | `cNetGameServer::getClanInviteList` | 301 |  |
| `C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ` | (none) | `cNetGameServer::getMyClanScoutEntry` | 299 | `cMenuGetMyScoutEntry::moveGetMyScoutEntry` |
| `C2S_CLAN_SCOUT_ENTRY_INVITE_REQ` | `u32 in_ScoutEntryID` | `cNetGameServer::inviteClan` | 300 |  |
| `C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ` | `const CClanScoutEntryParam& in_Param` | `cNetGameServer::reqClanScoutEntry` | 296 |  |
| `C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ` | (none) | `cNetGameServer::searchClanScoutEntry` | 298 |  |
| `C2S_CLAN_SEARCH_REQ` | `const CClanSearchParam& in_SearchParam` | `cNetGameServer::getClanList` | 282 |  |
| `C2S_CLAN_SETTING_UPDATE_REQ` | `b8 in_IsMemberNotice` | `cNetGameServer::updateClanSetting` | 305 | `sGame::initDecideCharacter` |
| `C2S_CLAN_SET_MEMBER_RANK_REQ` | `u32 in_CharacterID`, `u32 in_Rank`, `u32 in_Permission` | `cNetGameServer::setClanMemberRank` | 293 |  |
| `C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ` | `u32 in_LineupId` | `cNetGameServer::buyClanShopBuffItem` | 549 |  |
| `C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ` | `u32 in_LineupId` | `cNetGameServer::buyClanShopFunctionItem` | 548 |  |
| `C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ` | (none) | `cNetGameServer::getClanShopBuffItemList` | 547 |  |
| `C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ` | (none) | `cNetGameServer::getClanShopFunctionItemList` | 546 |  |
| `C2S_CLAN_UPDATE_REQ` | `const CClanUserParam& in_CreateParam` | `cNetGameServer::updateClan` | 288 |  |

### The payload classes

| Class | Group | Members (DWARF) |
| --- | --- | --- |
| `CDataBattleResultInfo` | `Clan.h` | `m_unEnemyId`, `m_unEnemyNum`, `m_unEnemyLevel` |
| `CDataClanConciergeInfo` | `Clan.h` | `m_unNpcId`, `m_ClanConciergeNpcList` |
| `CDataClanConciergeNpc` | `Clan.h` | `m_unNpcId`, `m_unPrice`, `m_bIsInit`, `m_unSortId` |
| `CDataClanDungeonInfo` | `Clan.h` | `m_ReleaseIdList` |
| `CDataClanFunctionInfo` | `Clan.h` | `m_ReleaseIdList` |
| `CDataClanHistoryElement` | `Clan.h` | `m_llDate`, `m_ucType`, `m_CharacterName`, `m_unValue1`, `m_unValue2`, `m_unValue3`, `m_wstrFreeText` |
| `CDataClanJoinRequest` | `Clan.h` | `m_unClanID`, `m_wstrClanName`, `m_CommunityCharacterBaseInfo`, `m_llCreated` |
| `CDataClanMemberInfo` | `Clan.h` | `m_unRank`, `m_llCreated`, `m_llLastLoginTime`, `m_llLeaveTime`, `m_unPermission`, `m_CharacterListElement` |
| `CDataClanParam` | `Clan.h` | `m_ClanUserParam`, `m_ClanServerParam` |
| `CDataClanPartnerPawnInfo` | `Clan.h` | `m_MyPartnerPawnList`, `m_MemberPartnerPawnList` |
| `CDataClanScoutEntryInviteInfo` | `Clan.h` | `m_unID`, `m_unClanID`, `m_wstrClanName`, `m_BaseInfo`, `m_llCreated` |
| `CDataClanScoutEntryParam` | `Clan.h` | `m_usLv`, `m_usMemberNum`, `m_unMotto`, `m_unActiveDays`, `m_unActiveTime`, `m_unCharacteristic`, `m_wstrComment` |
| `CDataClanScoutEntrySearchResult` | `Clan.h` | `m_CommunityCharacterBaseInfo`, `m_wstrComment` |
| `CDataClanSearchParam` | `Clan.h` | `m_ucNameSearchType`, `m_wstrName`, `m_usLv`, `m_usMemberNum`, `m_unMotto`, `m_unActiveDays`, `m_unActiveTime`, `m_unCharacteristic` |
| `CDataClanSearchResult` | `Clan.h` | `m_unClanID`, `m_wstrName`, `m_usLv`, `m_usMemberNum`, `m_unMotto`, `m_ucEmblemMarkType`, `m_ucEmblemBaseType`, `m_ucEmblemBaseMainColor`, `m_ucEmblemBaseSubColor`, `m_unMasterCharacterID`, `m_MasterCharacterName`, `m_llCreated` |
| `CDataClanServerParam` | `Clan.h` | `m_unID`, `m_usLv`, `m_usMemberNum`, `m_MasterInfo`, `m_bIsSystemRestriction`, `m_bIsClanBaseRelease`, `m_bCanClanBaseRelease`, `m_unTotalClanPoint`, `m_unMoneyClanPoint`, `m_unNextClanPoint` |
| `CDataClanShopBuffInfo` | `Clan.h` | `m_unBuffID`, `m_ucBuffType` |
| `CDataClanShopBuffItem` | `Clan.h` | `m_unLineupId`, `m_unRequireClanPoint`, `m_ucRequiredLevel`, `m_unIconID`, `m_wstrName`, `m_BuffInfo`, `m_RequireLineupId` |
| `CDataClanShopConciergeItem` | `Clan.h` | `m_unNpcId`, `m_unRequireClanPoint` |
| `CDataClanShopFunctionInfo` | `Clan.h` | `m_unFunctionID`, `m_ucFunctionType` |
| `CDataClanShopFunctionItem` | `Clan.h` | `m_unLineupId`, `m_unRequireClanPoint`, `m_ucRequiredLevel`, `m_unIconID`, `m_wstrName`, `m_FunctionInfo`, `m_RequireLineupId` |
| `CDataClanShopInfo` | `Clan.h` | `m_unClanPoint`, `m_CurrentFunctionList`, `m_CurrentBuffList` |
| `CDataClanShopLineupName` | `Clan.h` | `m_unLineupID`, `m_wstrName` |
| `CDataClanUserParam` | `Clan.h` | `m_wstrName`, `m_wstrShortName`, `m_ucEmblemMarkType`, `m_ucEmblemBaseType`, `m_ucEmblemBaseMainColor`, `m_ucEmblemBaseSubColor`, `m_unMotto`, `m_unActiveDays`, `m_unActiveTime`, `m_unCharacteristic`, `m_bIsPublish`, `m_wstrComment`, `m_wstrBoardMessage`, `m_llCreated` |
| `CDataClanValueInfo` | `Clan.h` | `m_ucType`, `m_unValue` |
| `CDataPawnExpeditionClanSallySpotInfo` | `Clan.h` | `m_unAreaID`, `m_unSpotID`, `m_unSallyNum` |
| `CDataPawnExpeditionInformation` | `Clan.h` | `m_ucSallyStatus`, `m_ucGoldenSallyPrice`, `m_ucChargeSallyPrice` |
