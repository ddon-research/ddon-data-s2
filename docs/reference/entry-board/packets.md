# Entry board, quick party and raids: packets

Every [packet](../glossary.md#packet) of the feature as [DWARF](../glossary.md#dwarf) declares it (the export's `Protocol/UserSession/S2C.h` and `cNetGameServer.h`), with the state of its code in the reconstruction. The explanation is [Entry board, quick party and raids](../../explanation/features/entry-board.md).

- **Members** are the packet class's data members in declaration order, without the two every packet has (`m_usError`, the answer's error code, and `m_bIsReceived`). Where *ReadPacket* is `rendered`, its body reads them in this order (the wire order); `inlined in its reader` means the [ELF](../glossary.md#elf) has no out-of-line `ReadPacket` and the reads sit inside `cSeedGameSvConnection::OnPacket_<name>`, whose body was not read for this page, so the order is the declaration's. `rendered` stands for a function with a body, `stub` for one without ([stub](../glossary.md#stub)).
- **Reader** is `cSeedGameSvConnection::OnPacket_<name>(CPacket*)`, which reads the packet, sets the request's status and calls the **handler**, `cNetGameServer::OnPacket_<name>(packet&)`; `none` means the ELF has no out-of-line copy of that function.
- A request is `cSeedGameSvConnection::Send_<name>`, whose parameters (DWARF's names) are the packet's fields; the *wrapper* is the `cNetGameServer` function that calls it, and the *request slot* the index it sets in `mStatus[]`, `mErrorCode[]` and `mComTimer[]`. The last column names [rendered bodies](../glossary.md#rendered-body) that call a function of the wrapper's name (a lead: a name match, not a resolved call). It was filled when fewer functions had bodies, so an empty cell is no proof that no caller exists.

A packet belongs to the feature whose data its payload carries; the packets named for this feature that carry another's are listed at the end.

### The server's packets (S2C)

| Packet | Members (DWARF, in declaration order) | ReadPacket | Reader (`cSeedGameSvConnection`) | Handler (`cNetGameServer`) |
| --- | --- | --- | --- | --- |
| `S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE` | `m_bEntryFlag`, `m_MemberData` | inlined in its reader | rendered | rendered |
| `S2C_ENTRY_BOARD_ITEM_CREATE_RES` | `m_nResult`, `m_ullBoardID`, `m_EntryItem` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_ENTRY_RES` | `m_nResult`, `m_EntryItem` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES` | `m_nResult`, `m_usTimeOut` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_FORCE_START_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC` | `m_ullBoardID`, `m_EntryItemData` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES` | `m_nResult`, `m_EntryItemData` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES` | `m_nResult`, `m_ullBoardID`, `m_EntryItemData` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_INFO_RES` | `m_nResult`, `m_ullBoardID`, `m_EntryItemData` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_INVITE_NTC` | `m_Character`, `m_ullBoardID`, `m_unItemId` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_INVITE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE` | `m_unLeaveType` | inlined in its reader | rendered | rendered |
| `S2C_ENTRY_BOARD_ITEM_LEAVE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_LIST_RES` | `m_nResult`, `m_ullID`, `m_EntryItemList` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE` | (none) | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_READY_NOTICE` | `m_unMaxMember`, `m_usTimeOut` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_READY_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE` | `m_ullBoardID`, `m_EntryItem` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_RECREATE_RES` | `m_nResult`, `m_ullBoardID`, `m_EntryItem` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE` | `m_unNowMember`, `m_unMaxMember` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE` | `m_usTimeOut` | inlined in its reader | rendered | none |
| `S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE` | (none) | inlined in its reader | rendered | none |
| `S2C_QUICK_PARTY_CANCEL_NTC` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_QUICK_PARTY_ENTRY_NTC` | `m_unCharacterId` | inlined in its reader | rendered | none |
| `S2C_QUICK_PARTY_ENTRY_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_QUICK_PARTY_READY_NTC` | `m_unMaxMember`, `m_unPawnNum`, `m_usTimeoutSec` | inlined in its reader | rendered | none |
| `S2C_QUICK_PARTY_REGISTER_NTC` | `m_unPartyId` | inlined in its reader | rendered | none |
| `S2C_QUICK_PARTY_REGISTER_RES` | `m_nResult`, `m_usTimeoutSec` | inlined in its reader | rendered | none |
| `S2C_QUICK_PARTY_UNREADY_NTC` | (none) | inlined in its reader | rendered | none |
| `S2C_RAID_BOSS_INFO_NOTICE` | `m_RaidBossInfo` | inlined in its reader | rendered | none |
| `S2C_RAID_BOSS_NOTICE` | `m_RaidBossNoticeDataList`, `m_QuestContentsSituationInfoDetailList` | inlined in its reader | rendered | none |
| `S2C_RAID_BOSS_PLAY_START_NOTICE` | `m_RaidBossPlayStartData` | inlined in its reader | rendered | none |
| `S2C_RAID_BOSS_POINT_NOTICE` | `m_unCycleContentsScheduleId`, `m_QuestPointDetail` | inlined in its reader | rendered | none |
| `S2C_SET_RAID_BOSS_INFO_RES` | `m_nResult`, `m_unRaidBossID` | inlined in its reader | rendered | none |

### The client's requests (C2S)

| Packet | `Send_` parameters (DWARF) | Rendered wrapper | Request slot | Rendered bodies calling a function of the wrapper's name |
| --- | --- | --- | --- | --- |
| `C2S_ENTRY_BOARD_ITEM_CREATE_REQ` | `u64 in_BoardID`, `const char* in_strPassword`, `const CEntryItemParam& in_Param` | `cNetGameServer::createEntryBoardItem` | 394 |  |
| `C2S_ENTRY_BOARD_ITEM_ENTRY_REQ` | `u64 in_BoardID`, `u32 in_EntryID`, `const char* in_strPassword` | `cNetGameServer::joinEntryBoardItem` | 397 |  |
| `C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ` | (none) | `cNetGameServer::extendEntryBoardItem` | 402 | `cMenuExtendEntryBoardItem::moveExtendEntryBoardItem` |
| `C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ` | (none) | `cNetGameServer::startEntryBoardItem` | 401 | `cMenuStartEntryBoardItem::moveStartEntryBoardItem` |
| `C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ` | `const char* in_strPassword`, `const CEntryItemParam& in_Param` |  |  |  |
| `C2S_ENTRY_BOARD_ITEM_INFO_LOCK_REQ` | (none) |  |  |  |
| `C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ` | `b8 in_IsNotice` | `cNetGameServer::getEntryBoardItemInfo` | 399 |  |
| `C2S_ENTRY_BOARD_ITEM_INFO_REQ` | `u64 in_BoardID`, `u32 in_EntryID` | `cNetGameServer::getEntryBoardItemInfo` | 399 |  |
| `C2S_ENTRY_BOARD_ITEM_INVITE_REQ` | `const MtTypedArray<CDataCommonU32>& in_CharacterIds` | `cNetGameServer::inviteEntryBoardItem` | 405 |  |
| `C2S_ENTRY_BOARD_ITEM_LEAVE_REQ` | (none) | `cNetGameServer::leaveEntryBoardItem` | 398 |  |
| `C2S_ENTRY_BOARD_ITEM_LIST_REQ` | `u64 in_ID`, `u32 in_Offset`, `u32 in_Num`, `const CEntryBoardItemSearchParameter& in_SearchParam` | `cNetGameServer::getEntryBoardItemList` | 396 |  |
| `C2S_ENTRY_BOARD_ITEM_READY_REQ` | (none) | `cNetGameServer::readyEntryBoardItem` | 400 | `cMenuReadyEntryBoardItem::moveReadyEntryBoardItem` |
| `C2S_ENTRY_BOARD_ITEM_RECREATE_REQ` | `u64 in_BoardID`, `const char* in_strPassword`, `const CEntryItemParam& in_Param` | `cNetGameServer::recreateEntryBoardItem` | 395 |  |
| `C2S_QUICK_PARTY_CANCEL_NTC` | (none) | `cNetGameServer::reqQuickPartyCancel` |  | `nSessionManager::cNetSessionManager::cancelQuickMatch` |
| `C2S_QUICK_PARTY_ENTRY_REQ` | (none) | `cNetGameServer::reqQuickPartyEntry` | 57 | `cMenuReadyCheck::initEntryFlow` |
| `C2S_QUICK_PARTY_REFUSE_NTC` | (none) | `cNetGameServer::reqQuickPartyRefuse` |  |  |
| `C2S_QUICK_PARTY_REGISTER_REQ` | `u32 in_ContentType`, `u32 in_Num`, `const CQuickPartyMatching& in_QuickPartyMatching` | `cNetGameServer::reqQuickPartyRegister` | 55 |  |
| `C2S_SET_RAID_BOSS_INFO_REQ` | `const CRaidBossUploadInfo& in_UploadInfo` |  |  |  |

### The payload classes

| Class | Group | Members (DWARF) |
| --- | --- | --- |
| `CDataEntryBoardItemSearchParameter` | `EntryBoard.h` | `m_SearchGroups`, `m_wstrFirstName`, `m_wstrLastName`, `m_bRankSetting`, `m_unRankMin`, `m_unRankMax`, `m_unJob`, `m_bIsNoPassword`, `m_unRequiredItemRankMin`, `m_unRequiredItemRankMax` |
| `CDataEntryItem` | `EntryBoard.h` | `m_unID`, `m_Param`, `m_EntryMemberList`, `m_usBoardRequiredAvgItemRank`, `m_usTimeOut`, `m_unLeaderPartyId` |
| `CDataEntryItemParam` | `EntryBoard.h` | `m_bPasswordOn`, `m_bPawnOn`, `m_nBottomEntryJobLevel`, `m_nTopEntryJobLevel`, `m_usRequiredItemRank`, `m_ucItemRankType`, `m_unItemRankCheckRoleType`, `m_usMinEntryNum`, `m_usMaxEntryNum`, `m_wstrComment`, `m_EntryRecruitList` |
| `CDataEntryMemberData` | `EntryBoard.h` | `m_usID`, `m_bIsReady`, `m_CharacterListElement` |
| `CDataEntryRecruitData` | `EntryBoard.h` | `m_usID`, `m_EnableJobList` |
| `CDataEntryRecruitJob` | `EntryBoard.h` | `m_ucjob` |
| `CDataQuickPartyMatching` | `QuickParty.h` | `m_unParam1`, `m_unParam2`, `m_bIsJobBalance`, `m_bIsLevelBalance`, `m_bIsLeader` |
| `CDataRaidBossRegionInfo` | `RaidBoss.h` | `m_unRagionNo`, `m_unVital` |
| `CDataRaidBossUnitInfo` | `RaidBoss.h` | `m_unRaidBossID`, `m_RegionInfoList` |
