# Parties: packets

Every [packet](../glossary.md#packet) of the feature as [DWARF](../glossary.md#dwarf) declares it (the export's `Protocol/UserSession/S2C.h` and `cNetGameServer.h`), with the state of its code in the reconstruction. The explanation is [Parties](../../explanation/features/parties.md).

- **Members** are the packet class's data members in declaration order, without the two every packet has (`m_usError`, the answer's error code, and `m_bIsReceived`). Where *ReadPacket* is `rendered`, its body reads them in this order (the wire order); `inlined in its reader` means the [ELF](../glossary.md#elf) has no out-of-line `ReadPacket` and the reads sit inside `cSeedGameSvConnection::OnPacket_<name>`, whose body was not read for this page, so the order is the declaration's. `rendered` stands for a function with a body, `stub` for one without ([stub](../glossary.md#stub)).
- **Reader** is `cSeedGameSvConnection::OnPacket_<name>(CPacket*)`, which reads the packet, sets the request's status and calls the **handler**, `cNetGameServer::OnPacket_<name>(packet&)`; `none` means the ELF has no out-of-line copy of that function.
- A request is `cSeedGameSvConnection::Send_<name>`, whose parameters (DWARF's names) are the packet's fields; the *wrapper* is the `cNetGameServer` function that calls it, and the *request slot* the index it sets in `mStatus[]`, `mErrorCode[]` and `mComTimer[]`. The last column names [rendered bodies](../glossary.md#rendered-body) that call a function of the wrapper's name (a lead: a name match, not a resolved call). It was filled when fewer functions had bodies, so an empty cell is no proof that no caller exists.

A packet belongs to the feature whose data its payload carries; the packets named for this feature that carry another's are listed at the end.

### The server's packets (S2C)

| Packet | Members (DWARF, in declaration order) | ReadPacket | Reader (`cSeedGameSvConnection`) | Handler (`cNetGameServer`) |
| --- | --- | --- | --- | --- |
| `S2C_PARTY_BREAKUP_NTC` | (none) | inlined in its reader | rendered | none |
| `S2C_PARTY_BREAKUP_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_CHANGE_HOST_NTC` | `m_unCharacterID` | inlined in its reader | rendered | none |
| `S2C_PARTY_CHANGE_LEADER_NTC` | `m_unCharacterID` | inlined in its reader | rendered | rendered |
| `S2C_PARTY_CHANGE_LEADER_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_CREATE_RES` | `m_nResult`, `m_unPartyId`, `m_ullContentNumber` | inlined in its reader | rendered | rendered |
| `S2C_PARTY_GET_CONTENT_NUMBER_RES` | `m_nResult`, `m_unPartyId`, `m_ullContentNumber` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_ACCEPT_NTC` | `m_usServerId`, `m_unPartyId`, `m_unStageId`, `m_unPositionId`, `m_ucMemberIndex` | rendered | rendered | none |
| `S2C_PARTY_INVITE_CANCEL_NTC` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_CANCEL_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_CHARACTER_RES` | `m_nResult`, `m_usTimeoutSec`, `m_PartyInfo` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_ENTRY_CANCEL_NTC` | `m_unCharacterID` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_ENTRY_CANCEL_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_ENTRY_NTC` | `m_unCharacterID`, `m_unNowMember`, `m_unMaxMember` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_ENTRY_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_FAIL_NTC` | `m_nResult`, `m_usServerId`, `m_unPartyId` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_JOIN_MEMBER_NTC` | `m_MemberMinimum` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_NTC` | `m_PartyInfo`, `m_usTimeoutSec` | inlined in its reader | rendered | rendered |
| `S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC` | (none) | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_PREPARE_ACCEPT_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_REFUSE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_INVITE_RES` | `m_nResult`, `m_usTimeoutSec`, `m_usServerId`, `m_unPartyId` | rendered | rendered | none |
| `S2C_PARTY_JOIN_NTC` | `m_unLeaderCharacterID`, `m_unHostCharacterID`, `m_PartyMember` | inlined in its reader | rendered | rendered |
| `S2C_PARTY_JOIN_RES` | `m_nResult`, `m_ucMemberIndex`, `m_ullContentNumber`, `m_unPartyId` | rendered | rendered | none |
| `S2C_PARTY_LEAVE_NTC` | `m_unCharacterID` | inlined in its reader | rendered | stub |
| `S2C_PARTY_LEAVE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_MEMBER_KICK_NTC` | `m_ucMemberIndex` | inlined in its reader | rendered | rendered |
| `S2C_PARTY_MEMBER_KICK_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_MEMBER_LOST_NTC` | `m_ucMemberIndex` | inlined in its reader | rendered | rendered |
| `S2C_PARTY_MEMBER_SESSION_STATUS_NTC` | `m_unCharacterID`, `m_ucSessionStatus` | inlined in its reader | rendered | rendered |
| `S2C_PARTY_MEMBER_SET_VALUE_NTC` | `m_unCharacterId`, `m_ucIndex`, `m_ucValue` | inlined in its reader | rendered | none |
| `S2C_PARTY_MEMBER_SET_VALUE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_PARTY_SEARCH_RES` | `m_nResult`, `m_PartyList` | inlined in its reader | rendered | rendered |
| `S2C_PARTY_WARP_RES` | `m_nResult` | inlined in its reader | rendered | none |

### The client's requests (C2S)

| Packet | `Send_` parameters (DWARF) | Rendered wrapper | Request slot | Rendered bodies calling a function of the wrapper's name |
| --- | --- | --- | --- | --- |
| `C2S_GET_PARTY_MYPAWN_CONTEXT_REQ` | `u32` |  |  |  |
| `C2S_GET_PARTY_PLAYER_CONTEXT_REQ` | `u32` |  |  |  |
| `C2S_GET_PARTY_RENTED_PAWN_CONTEXT_REQ` | `u32` |  |  |  |
| `C2S_PARTY_BREAKUP_REQ` | (none) | `cNetGameServer::breakupParty` | 42 | `cMenuBreakupParty::moveBreakupParty` |
| `C2S_PARTY_CHANGE_LEADER_REQ` | `u32 in_CharacterID` | `cNetGameServer::changePartyLeader` | 43 | `MtNetMediator::changePartyLeader` |
| `C2S_PARTY_CREATE_REQ` | (none) | `cNetGameServer::createParty` | 28 |  |
| `C2S_PARTY_GET_CONTENT_NUMBER_REQ` | (none) |  |  |  |
| `C2S_PARTY_INVITE_CANCEL_REQ` | `u16 in_ServerId`, `u32 in_PartyId` | `cNetGameServer::cancelInviteParty` | 33 | `nSessionManager::cNetSessionManager::sendInviteCancel` |
| `C2S_PARTY_INVITE_CHARACTER_REQ` | `u32 in_CharacterId` | `cNetGameServer::inviteParty` | 32 |  |
| `C2S_PARTY_INVITE_ENTRY_CANCEL_REQ` | (none) |  |  |  |
| `C2S_PARTY_INVITE_ENTRY_REQ` | (none) | `cNetGameServer::entryInvite` | 48 | `cMenuReadyCheck::initEntryFlow` |
| `C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ` | (none) | `cNetGameServer::prepareAcceptInviteParty` | 35 |  |
| `C2S_PARTY_INVITE_REFUSE_REQ` | (none) | `cNetGameServer::refuseInviteParty` | 34 | `nSessionManager::cNetSessionManager::sendInviteDecline` |
| `C2S_PARTY_INVITE_REQ` | `u16 in_ServerId`, `u32 in_PartyId`, `u32 in_Sequence`, `u8 in_PartyJoinNum` | `cNetGameServer::inviteParty` | 31 |  |
| `C2S_PARTY_JOIN_REQ` | `u32 in_PartyId` |  |  |  |
| `C2S_PARTY_LEAVE_REQ` | (none) | `cNetGameServer::finalPartyFlow` | 40 | `nSessionManager::cNetSessionManager::finalFlow` |
| `C2S_PARTY_MEMBER_KICK_REQ` | `u8 in_MemberIndex` | `cNetGameServer::kickParty` | 41 |  |
| `C2S_PARTY_MEMBER_SET_VALUE_REQ` | `u8 in_Index`, `u8 in_Value` | `cNetGameServer::reqPartyMemberSetValue` | 30 |  |
| `C2S_PARTY_SEARCH_REQ` | `const CPartySearchParameter& in_SearchParam` | `cNetGameServer::searchParty` | 29 |  |
| `C2S_PARTY_WARP_REQ` | (none) | `cNetGameServer::partyWarp` | 267 | `uGUIRimWarp::requestPartyWarp` |

### The payload classes

| Class | Group | Members (DWARF) |
| --- | --- | --- |
| `CDataPartyListInfo` | `Party.h` | `m_unServerId`, `m_unPartyId`, `m_MemberList`, `m_unSequence`, `m_ullContentNumber` |
| `CDataPartyMember` | `Party.h` | `m_CharacterListElement`, `m_ucMemberType`, `m_nMemberIndex`, `m_unPawnId`, `m_bIsLeader`, `m_bIsPawn`, `m_bIsPlayEntry`, `m_ucJoinState`, `m_ucAnyValueList[8]`, `m_ucSessionStatus` |
| `CDataPartyMemberMaxNum` | `Party.h` | `m_unContentType`, `m_unNum` |
| `CDataPartyMemberMinimum` | `Party.h` | `m_CommunityCharacterBaseInfo`, `m_ucMemberType`, `m_nMemberIndex`, `m_unPawnId`, `m_bIsLeader`, `m_bIsPawn` |

### Packets a name token claimed and the payload gives elsewhere

- `C2S_GET_PARTY_PAWN_DATA_REQ`: a [pawn](../glossary.md#pawn)'s data (pawns)
- `C2S_JOIN_PARTY_MYPAWN_REQ`: a pawn joining (pawns)
- `C2S_JOIN_PARTY_RENTED_PAWN_REQ`: a pawn joining (pawns)
- `S2C_GET_PARTY_PAWN_DATA_RES`: a pawn's data (pawns)
- `S2C_GP_COURSE_END_PARTY_NTC`: the GP course (shops)
- `S2C_GP_COURSE_START_PARTY_NTC`: the GP course (shops)
- `S2C_JOIN_PARTY_MYPAWN_RES`: a pawn joining (pawns)
- `S2C_JOIN_PARTY_PAWN_NOTICE`: a pawn joining (pawns)
- `S2C_JOIN_PARTY_RENTED_PAWN_RES`: a pawn joining (pawns)
