# Friends, mail, chat and the Caplink: packets

Every [packet](../glossary.md#packet) of the feature as [DWARF](../glossary.md#dwarf) declares it (the export's `Protocol/UserSession/S2C.h` and `cNetGameServer.h`), with the state of its code in the reconstruction. The explanation is [Friends, mail, chat and the Caplink](../../explanation/features/social.md).

- **Members** are the packet class's data members in declaration order, without the two every packet has (`m_usError`, the answer's error code, and `m_bIsReceived`). Where *ReadPacket* is `rendered`, its body reads them in this order (the wire order); `inlined in its reader` means the [ELF](../glossary.md#elf) has no out-of-line `ReadPacket` and the reads sit inside `cSeedGameSvConnection::OnPacket_<name>`, whose body was not read for this page, so the order is the declaration's. `rendered` stands for a function with a body, `stub` for one without ([stub](../glossary.md#stub)).
- **Reader** is `cSeedGameSvConnection::OnPacket_<name>(CPacket*)`, which reads the packet, sets the request's status and calls the **handler**, `cNetGameServer::OnPacket_<name>(packet&)`; `none` means the ELF has no out-of-line copy of that function.
- A request is `cSeedGameSvConnection::Send_<name>`, whose parameters (DWARF's names) are the packet's fields; the *wrapper* is the `cNetGameServer` function that calls it, and the *request slot* the index it sets in `mStatus[]`, `mErrorCode[]` and `mComTimer[]`. The last column names [rendered bodies](../glossary.md#rendered-body) that call a function of the wrapper's name (a lead: a name match, not a resolved call). It was filled when fewer functions had bodies, so an empty cell is no proof that no caller exists.

A packet belongs to the feature whose data its payload carries; the packets named for this feature that carry another's are listed at the end.

### The server's packets (S2C)

| Packet | Members (DWARF, in declaration order) | ReadPacket | Reader (`cSeedGameSvConnection`) | Handler (`cNetGameServer`) |
| --- | --- | --- | --- | --- |
| `S2C_ADD_BLACK_LIST_RES` | `m_nResult`, `m_CharacterBaseInfo` | inlined in its reader | rendered | none |
| `S2C_APPLY_FRIEND_NOTICE` | `m_ApprovingFriendInfo` | inlined in its reader | rendered | none |
| `S2C_APPLY_FRIEND_RES` | `m_nResult`, `m_ApplingFriendInfo` | inlined in its reader | rendered | none |
| `S2C_APPROVE_FRIEND_NOTICE` | `m_bIsApproved`, `m_FriendInfo` | inlined in its reader | rendered | none |
| `S2C_APPROVE_FRIEND_RES` | `m_nResult`, `m_FriendInfo` | inlined in its reader | rendered | none |
| `S2C_CANCEL_FRIEND_APPLICATION_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_CHARACTER_SEARCH_RES` | `m_nResult`, `m_CharacterList` | inlined in its reader | rendered | none |
| `S2C_COMMUNITY_CHARACTER_STATUS_GET_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC` | `m_UpdateCharacterList`, `m_UpdateMatchinfProfileList` | inlined in its reader | rendered | rendered |
| `S2C_GET_BLACK_LIST_RES` | `m_nResult`, `m_BlackList` | inlined in its reader | rendered | rendered |
| `S2C_GET_CHARACTER_PROFILE_RES` | `m_nResult`, `m_unCharacterID`, `m_CharacterName`, `m_ucJob`, `m_ucJobLevel`, `m_ClanParam`, `m_unClanMemberRank`, `m_JobLevelList`, `m_MatchingProfile`, `m_ArisenProfile`, `m_wstrOnlineId` | rendered | stub | none |
| `S2C_GET_FRIEND_LIST_RES` | `m_nResult`, `m_FriendInfoList`, `m_ApplyingCharacterList`, `m_ApprovingCharacterList` | rendered | rendered | rendered |
| `S2C_GET_MATCHING_PROFILE_RES` | `m_nResult`, `m_MatchingProfile`, `m_ucJob`, `m_unLevel` | rendered | rendered | none |
| `S2C_GET_MESSAGE_SET_RES` | `m_nResult`, `m_MessageSetList` | inlined in its reader | rendered | none |
| `S2C_GET_MY_CHARACTER_PROFILE_RES` | `m_nResult`, `m_HistoryElementList`, `m_wstrOnlineId`, `m_unAbilityCostMax`, `m_AchieveCategoryStatusList`, `m_OrbStatusList`, `m_JobOrbTreeStatusList` | rendered | rendered | none |
| `S2C_GROUP_CHAT_BREAKUP_GROUP_NTC` | `m_ullGroupID` | inlined in its reader | rendered | none |
| `S2C_GROUP_CHAT_GET_MEMBER_LIST_RES` | `m_nResult`, `m_GroupMemberList` | inlined in its reader | rendered | rendered |
| `S2C_GROUP_CHAT_INVITE_CHARACTER_NTC` | `m_ullGroupID`, `m_InviterInfo`, `m_VisitorInfo` | rendered | rendered | rendered |
| `S2C_GROUP_CHAT_INVITE_CHARACTER_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_GROUP_CHAT_KICK_CHARACTER_NTC` | `m_ullGroupID`, `m_unKickerID`, `m_unKickedCharacterID` | inlined in its reader | rendered | rendered |
| `S2C_GROUP_CHAT_KICK_CHARACTER_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC` | `m_ullGroupID`, `m_unLeaveCharacterID` | inlined in its reader | rendered | rendered |
| `S2C_GROUP_CHAT_LEAVE_CHARACTER_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_LOBBY_CHAT_MSG_NOTICE` | `m_ucType`, `m_unHandleId`, `m_CharacterBaseInfo`, `m_wstrMessage` | rendered | rendered | none |
| `S2C_LOBBY_CHAT_MSG_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_MAIL_DELETE_RES` | `m_nResult`, `m_ullId` | inlined in its reader | rendered | none |
| `S2C_MAIL_GET_LIST_DATA_RES` | `m_nResult`, `m_MailInfo` | inlined in its reader | rendered | rendered |
| `S2C_MAIL_GET_LIST_FOOT_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_MAIL_GET_LIST_HEAD_RES` | `m_nResult`, `m_unNum` | inlined in its reader | rendered | none |
| `S2C_MAIL_GET_TEXT_RES` | `m_nResult`, `m_ullId`, `m_wstrMailText` | inlined in its reader | rendered | rendered |
| `S2C_MAIL_SEND_NTC` | `m_MailInfo` | inlined in its reader | rendered | none |
| `S2C_MAIL_SEND_RES` | `m_nResult`, `m_CharacterIdList` | inlined in its reader | rendered | none |
| `S2C_REGISTER_FAVORITE_FRIEND_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_REMOVE_BLACK_LIST_RES` | `m_nResult`, `m_unRemoveCharacterID` | inlined in its reader | rendered | none |
| `S2C_REMOVE_FRIEND_NTC` | `m_unCharacterId` | inlined in 2 | rendered | none |
| `S2C_REMOVE_FRIEND_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_SET_ARISEN_PROFILE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_SET_MATCHING_PROFILE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_SET_MESSAGE_SET_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_SYSTEM_MAIL_DELETE_RES` | `m_nResult`, `m_ullId` | inlined in its reader | rendered | none |
| `S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES` | `m_nResult`, `m_ullId`, `m_AttachmentList` | rendered | rendered | stub |
| `S2C_SYSTEM_MAIL_GET_ITEM_RES` | `m_nResult`, `m_ullId`, `m_AttachmentList` | inlined in its reader | rendered | rendered |
| `S2C_SYSTEM_MAIL_GET_LIST_DATA_RES` | `m_nResult`, `m_MailInfo` | inlined in its reader | rendered | rendered |
| `S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES` | `m_nResult`, `m_unNum` | inlined in its reader | rendered | none |
| `S2C_SYSTEM_MAIL_GET_TEXT_RES` | `m_nResult`, `m_ullId`, `m_MailTextInfo` | inlined in its reader | rendered | rendered |
| `S2C_SYSTEM_MAIL_SEND_NTC` | `m_MailInfo` | inlined in its reader | rendered | none |
| `S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES` | `m_nResult` | inlined in its reader | rendered | none |
| `S2C_UPDATE_MATCHING_PROFILE_NOTICE` | `m_MatchingProfile` | inlined in its reader | rendered | none |

### The client's requests (C2S)

| Packet | `Send_` parameters (DWARF) | Rendered wrapper | Request slot | Rendered bodies calling a function of the wrapper's name |
| --- | --- | --- | --- | --- |
| `C2S_ADD_BLACK_LIST_REQ` | `const CCommunityCharacterBaseInfo& in_CharacterInfo` | `cNetGameServer::addBlackList` | 447 |  |
| `C2S_APPLY_FRIEND_REQ` | `u32 in_CharacterID` | `cNetGameServer::applyFriend` | 312 |  |
| `C2S_APPROVE_FRIEND_REQ` | `u32 in_CharacterID`, `u8 in_IsApproved` | `cNetGameServer::approveFriend` | 314 |  |
| `C2S_CANCEL_FRIEND_APPLICATION_REQ` | `u32 in_CharacterID` | `cNetGameServer::cancelFriend` | 313 | `cMenuCancelFriend::moveCancelFriend` |
| `C2S_CHARACTER_SEARCH_REQ` | `const CCharacterSearchParam& in_SearchParam` | `cNetGameServer::searchCharacter` | 273 |  |
| `C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ` | `u32 in_Type` | `cNetGameServer::reqUpdateCommunityCharacterStatus` | 494 |  |
| `C2S_GET_ARISEN_PROFILE_REQ` | (none) |  |  |  |
| `C2S_GET_BLACK_LIST_REQ` | (none) | `cNetGameServer::getBlackList` | 446 |  |
| `C2S_GET_CHARACTER_PROFILE_REQ` | `u32 in_CharacterID` | `cNetGameServer::getCharacterProfile` | 18 |  |
| `C2S_GET_FRIEND_LIST_REQ` | (none) | `cNetGameServer::getFriendList` | 311 | `MtNet::PS4Psn::Context::getFriendList`, `sNetwork::getFriendList` |
| `C2S_GET_MATCHING_PROFILE_REQ` | `u32 in_CharacterID` |  |  |  |
| `C2S_GET_MESSAGE_SET_REQ` | (none) |  |  |  |
| `C2S_GET_MY_CHARACTER_PROFILE_REQ` | (none) | `cNetGameServer::getCharacterProfileMySelf` | 19 |  |
| `C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ` | `u64 in_GroupID` | `cNetGameServer::getGroupChatMemberList` | 441 |  |
| `C2S_GROUP_CHAT_INVITE_CHARACTER_REQ` | `u64 in_GroupID`, `u32 in_CharacterID` | `cNetGameServer::inviteGroupChat` | 442 |  |
| `C2S_GROUP_CHAT_KICK_CHARACTER_REQ` | `u64 in_GroupID`, `u32 in_CharacterID` | `cNetGameServer::kickGroupChat` | 443 |  |
| `C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ` | `u64 in_GroupID` | `cNetGameServer::leaveGroupChat` | 444 | `cMenuLeaveGroupChat::moveLeaveGroupChat` |
| `C2S_LOBBY_CHAT_MSG_REQ` | `u8 in_Type`, `u32 in_TargetID`, `const char* in_strMessage` | `cNetGameServer::sendChatMessage` | 25 |  |
| `C2S_MAIL_DELETE_REQ` | `u64 in_Id` | `cNetGameServer::deleteMail` | 417 |  |
| `C2S_MAIL_GET_LIST_DATA_REQ` | `u32 in_Offset`, `u32 in_Num` | `cNetGameServer::getMailListData` | 414 |  |
| `C2S_MAIL_GET_LIST_FOOT_REQ` | (none) | `cNetGameServer::getMailListFoot` | 415 |  |
| `C2S_MAIL_GET_LIST_HEAD_REQ` | (none) | `cNetGameServer::getMailListHead` | 413 |  |
| `C2S_MAIL_GET_TEXT_REQ` | `u64 in_Id` | `cNetGameServer::getMailData` | 416 |  |
| `C2S_MAIL_SEND_REQ` | `const MtTypedArray<CDataCommonU32>& in_CharacterIdList`, `const char* in_strMailText` | `cNetGameServer::sendMail` | 418 |  |
| `C2S_REGISTER_FAVORITE_FRIEND_REQ` | `u32 in_FriendNo`, `b8 in_IsFavorite` | `cNetGameServer::setFavoriteFriend` | 316 |  |
| `C2S_REMOVE_BLACK_LIST_REQ` | `u32 in_CharacterId` | `cNetGameServer::removeBlackList` | 448 |  |
| `C2S_REMOVE_FRIEND_REQ` | `u32 in_FriendNo` | `cNetGameServer::removeFriend` | 315 |  |
| `C2S_SET_ARISEN_PROFILE_REQ` | `const CArisenProfile& in_ArisenProfile` | `cNetGameServer::setArisenProfile` | 464 |  |
| `C2S_SET_MATCHING_PROFILE_REQ` | `const CMatchingProfile& in_MatchingProfile` | `cNetGameServer::setMatchingProfile` | 271 |  |
| `C2S_SET_MESSAGE_SET_REQ` | `const MtTypedArray<CDataCharacterMsgSet>& in_MessageSetList` | `cNetGameServer::setMessageSetList` | 280 |  |
| `C2S_SYSTEM_MAIL_DELETE_REQ` | `u64 in_Id` | `cNetGameServer::deleteSysMail` | 425 |  |
| `C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ` | `u64 in_Id` | `cNetGameServer::getSysMailItemAll` | 424 |  |
| `C2S_SYSTEM_MAIL_GET_ITEM_REQ` | `u64 in_Id`, `const MtTypedArray<CDataCommonU64>& in_AttachmentIdList` |  |  |  |
| `C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ` | `u32 in_Offset`, `u32 in_Num` | `cNetGameServer::getSysMailListData` | 420 |  |
| `C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ` | (none) | `cNetGameServer::getSysMailListFoot` | 421 |  |
| `C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ` | (none) | `cNetGameServer::getSysMailListHead` | 419 |  |
| `C2S_SYSTEM_MAIL_GET_TEXT_REQ` | `u64 in_Id` | `cNetGameServer::getSysMailData` | 422 |  |
| `C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ` | `u8 in_CharacterShareRange`, `u8 in_PawnShareRange` | `cNetGameServer::updateArisenProfileShareRange` | 467 |  |

### The payload classes

| Class | Group | Members (DWARF) |
| --- | --- | --- |
| `CDataCharacterListElement` | `Community.h` | `m_BaseInfo`, `m_usServerID`, `m_ucOnlineStatus`, `m_CurrentJobInfo`, `m_EntryJobInfo`, `m_wstrMatchingPlofile` |
| `CDataCharacterName` | `Community.h` | `m_wstrFirstName`, `m_wstrLastName` |
| `CDataCharacterSearchParameter` | `Search.h` | `m_unJob`, `m_unExpMin`, `m_unExpMax`, `m_ucLevelMin`, `m_ucLevelMax`, `m_usItemRankMin`, `m_usItemRankMax` |
| `CDataCommunityCharacterBaseInfo` | `Community.h` | `m_unCharacterID`, `m_CharacterName`, `m_wstrClanName` |
| `CDataErrorMessage` | `Message.h` | `m_unMessageID`, `m_unErrorID`, `m_wstrMessage`, `m_wstrDevelopMessage` |
| `CDataFriendInfo` | `Community.h` | `m_CharacterListElement`, `m_ucPendingStatus`, `m_unFriendNo`, `m_bFavorite` |
| `CDataJobBaseInfo` | `Community.h` | `m_ucJob`, `m_ucLv` |
| `CDataMailAttachmentInfo` | `Mail.h` | `m_ullAttachmentId`, `m_bIsReceived` |
| `CDataMailAttachmentList` | `Mail.h` | `m_ItemList`, `m_GPList`, `m_OptionCourseList`, `m_LegendPawnList` |
| `CDataMailGPInfo` | `Mail.h` | `m_AttachmentInfo`, `m_unNum`, `m_unType` |
| `CDataMailInfo` | `Mail.h` | `m_ullId`, `m_ucState`, `m_ucItemState`, `m_BaseInfo`, `m_wstrSenderName`, `m_wstrMailText`, `m_llSenderDate` |
| `CDataMailItemInfo` | `Mail.h` | `m_AttachmentInfo`, `m_unItemId`, `m_usNum` |
| `CDataMailLegendPawnInfo` | `Mail.h` | `m_AttachmentInfo`, `m_unPawnId`, `m_wstrName` |
| `CDataMailOptionCourseInfo` | `Mail.h` | `m_AttachmentInfo`, `m_unOptionCourseId`, `m_unOptionCourseLineupId`, `m_unTime` |
| `CDataMailTextInfo` | `Mail.h` | `m_wstrText`, `m_MailAttachmentList` |
| `CDataNGWordInfo` | `Message.h` | `m_wstrText`, `m_bIsName`, `m_bIsChat` |
| `CDataPartySearchParameter` | `Search.h` | `m_unObjectiveType1`, `m_unPlayStyle`, `m_CharacterParam` |
| `CDataPawnSearchParameter` | `Search.h` | `m_ucCraftRankMin`, `m_ucCraftRankMax`, `m_CraftSkillList`, `m_ucSex`, `m_OwnerCharacterName`, `m_PawnName`, `m_CharacterParam`, `m_bIsFriend`, `m_bIsClan` |
| `CDataQuickMatchSearchParameter` | `Search.h` | `m_unObjectiveType1`, `m_unObjectiveType2`, `m_bIsPawnJoin`, `m_bIsPartyBalance`, `m_bIsLevelBalance` |
| `CDataSameLetterInfo` | `Message.h` | `m_SameLetterList` |
| `CDataUpdateMatchingProfileInfo` | `Community.h` | `m_unCharacterID`, `m_wstrComment` |

### Packets a name token claimed and the payload gives elsewhere

- `C2S_SET_PAWN_PROFILE_COMMENT_REQ`: a [pawn](../glossary.md#pawn)'s profile, `in_PawnId` (pawns)
- `C2S_SET_PAWN_PROFILE_REQ`: a pawn's profile, `in_PawnId` (pawns)
- `S2C_GET_PAWN_PROFILE_NOTICE`: a pawn's profile, `CPawnProfile` (pawns)
- `S2C_SET_PAWN_PROFILE_COMMENT_RES`: a pawn's profile (pawns)
- `S2C_SET_PAWN_PROFILE_RES`: a pawn's profile (pawns)
