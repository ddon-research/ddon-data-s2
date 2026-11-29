# Session packets

The [packets](../glossary.md#packet) of the login server (`nLoginSession`: L2C and C2L) and of the game server's session, the character's arrival and the [lobby](../glossary.md#lobby) (`nUserSession`), as the export's [DWARF](../glossary.md#dwarf) classes give them. The packets are chosen by the rule of the [shop packets](../shops/packets.md). The token `CHARACTER` over-matches most: the dropped list holds the job, equipment, revival, mail and chat packets. The [session page](../../explanation/features/session.md) gives the order they come in.

Every login-server class the export defines is here, the two error-message packets the name tokens missed included, except `L2C_GP_COURSE_GET_INFO_RES`, which is on the [shop packets](../shops/packets.md) page.

<!-- generated: 52 packets kept (1 C2L, 5 C2S, 18 L2C, 28 S2C), 49 candidates dropped -->

| Packet | Members (DWARF) | CData groups |
| --- | --- | --- |
| `C2L_DECIDE_CHARACTER_ID_REQ` | `m_unCharacterID`, `m_unClientVersion`, `m_ucType`, `m_ucRotationServerID`, `m_unWaitNum`, `m_ucCounter` |  |
| `C2S_LOBBY_CHAT_MSG_REQ` | `m_ucType`, `m_unTargetID`, `m_wstrMessage` |  |
| `C2S_LOGIN_REQ` | `m_wstrSessionKey`, `m_ucPlatform`, `m_unClientVersion` |  |
| `C2S_MOVE_IN_SERVER_REQ` | `m_wstrSessionKey`, `m_ucPlatform`, `m_unClientVersion` |  |
| `C2S_RESERVE_SERVER_REQ` | `m_usGameServerUniqueID`, `m_ucType`, `m_ucRotationServerID`, `m_ReserveInfoList` | Common |
| `C2S_SERVER_UI_COMMAND_REQ` | `m_unId`, `m_unCommand`, `m_unArgNum1`, `m_unArgNum2` |  |
| `L2C_CLIENT_CHALLENGE_RES` | `m_nResult`, `m_ucPasswordSrcSize`, `m_ucPasswordEncSize`, `m_ucPasswordEnc[62]` |  |
| `L2C_CREATE_CHARACTER_DATA_NTC` | `m_nResult`, `m_unCharacterID` |  |
| `L2C_CREATE_CHARACTER_DATA_RES` | `m_nResult`, `m_unWaitNum` |  |
| `L2C_DECIDE_CANCEL_CHARACTER_RES` | `m_nResult` |  |
| `L2C_DECIDE_CHARACTER_ID_RES` | `m_nResult`, `m_unCharacterID`, `m_unWaitNum` |  |
| `L2C_DELETE_CHARACTER_INFO_RES` | `m_nResult` |  |
| `L2C_EJECTION_NTC` | `m_wstrMessage` |  |
| `L2C_GET_CHARACTER_LIST_RES` | `m_nResult`, `m_CharacterList` | Character |
| `L2C_GET_ERROR_MESSAGE_LIST_NTC` | `m_ErrorMessage` | Message |
| `L2C_GET_ERROR_MESSAGE_LIST_RES` | `m_nResult` |  |
| `L2C_GET_GAME_SERVER_LIST_RES` | `m_nResult`, `m_GameServerListInfo` | Server |
| `L2C_GET_GAME_SESSION_KEY_RES` | `m_nResult`, `m_wstrSessionKey`, `m_usGameServerUniqueID` |  |
| `L2C_GET_LOGIN_SETTING_RES` | `m_nResult`, `m_LoginSetting` |  |
| `L2C_LOGIN_RES` | `m_nResult`, `m_wstrOnetimeToken` |  |
| `L2C_LOGIN_WAIT_NUM_NTC` | `m_unWaitNum` |  |
| `L2C_LOGOUT_RES` | `m_nResult` |  |
| `L2C_NEXT_CONNECT_SERVER_NTC` | `m_nResult`, `m_GameServer`, `m_ucCounter` |  |
| `L2C_PING_RES` | `m_nResult` |  |
| `S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE` | `m_CharacterReleaseElementList` | Character |
| `S2C_CLIENT_CHALLENGE_RES` | `m_nResult`, `m_ucPasswordSrcSize`, `m_ucPasswordEncSize`, `m_ucPasswordEnc[62]` |  |
| `S2C_EJECTION_NTC` | `m_wstrMessage` |  |
| `S2C_GET_CHARACTER_BINARY_STATUS_NTC` | `m_unCharacterID`, `m_unBinarySize`, `m_ucBinaryData[512]` |  |
| `S2C_GET_CHARACTER_BIN_SAVEDATA_RES` | `m_nResult`, `m_ucBin[1024]` |  |
| `S2C_GET_CHARACTER_HISTORY_INFO_NTC` | `m_unCharacterID`, `m_HistoryElementList` | Character |
| `S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC` | `m_unCharacterID`, `m_OrbStatusList`, `m_JobOrbStatusList` | CharacterCommon, JobOrbTree |
| `S2C_GET_CHARACTER_STATUS_NTC` | `m_unCharacterID`, `m_StatusInfo`, `m_JobParam`, `m_CharacterParam`, `m_EditInfo`, `m_EquipData`, `m_VisualEquipData`, `m_EquipJobItemList`, `m_bHideHead`, `m_bHideLantern`, `m_unJewelryNum` | Item |
| `S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE` | `m_unCharacterID`, `m_Context` |  |
| `S2C_GET_LOBBY_PLAYER_CONTEXT_RES` | `m_nResult`, `m_unCharacterID`, `m_Context` |  |
| `S2C_GET_LOGIN_ANNOUNCEMENT_RES` | `m_nResult`, `m_wstrMessage` |  |
| `S2C_GET_MY_CHARACTER_PROFILE_RES` | `m_nResult`, `m_HistoryElementList`, `m_wstrOnlineId`, `m_unAbilityCostMax`, `m_AchieveCategoryStatusList`, `m_OrbStatusList`, `m_JobOrbTreeStatusList` | Achievement, Character, CharacterCommon, JobOrbTree |
| `S2C_GET_RECENT_CHARACTER_LIST_RES` | `m_nResult`, `m_RecentCharacterList` | Community |
| `S2C_GET_SERVER_LIST_RES` | `m_nResult`, `m_ServerList` | Server |
| `S2C_LOADING_GET_INFO_RES` | `m_nResult`, `m_Info` | Loading |
| `S2C_LOBBY_CHAT_MSG_NOTICE` | `m_ucType`, `m_unHandleId`, `m_CharacterBaseInfo`, `m_wstrMessage` |  |
| `S2C_LOBBY_CHAT_MSG_RES` | `m_nResult` |  |
| `S2C_LOBBY_JOIN_RES` | `m_nResult`, `m_unCharacterID`, `m_LobbyMemberInfoList` | Lobby |
| `S2C_LOBBY_LEAVE_RES` | `m_nResult` |  |
| `S2C_LOGIN_RES` | `m_nResult`, `m_bIsCogLogin`, `m_wstrOnetimeToken` |  |
| `S2C_LOGOUT_RES` | `m_nResult` |  |
| `S2C_MOVE_IN_SERVER_RES` | `m_nResult` |  |
| `S2C_MOVE_OUT_SERVER_RES` | `m_nResult`, `m_wstrSessionKey` |  |
| `S2C_PING_RES` | `m_nResult` |  |
| `S2C_RESERVE_SERVER_RES` | `m_nResult`, `m_usGameServerUniqueID`, `m_ReserveInfoList` | Common |
| `S2C_SERVER_UI_COMMAND_RES` | `m_nResult` |  |
| `S2C_SESSION_STATUS_NTC` | `m_unCharacterID`, `m_ucSessionStatus` |  |
| `S2C_SET_CHARACTER_BIN_SAVEDATA_RES` | `m_nResult` |  |

Dropped: the name matched one of the broader tokens, but the payload is another feature's or carries no `CData`. A group of *none* means the packet carries no `CData` of a packet-data header; the last column names the page that lists it, or *none*.

| Packet | Payload group | Listed on |
| --- | --- | --- |
| `C2S_RANKING_DATA_CHARACTER_ID_REQ` | Common | none |
| `S2C_BAZAAR_GET_CHARACTER_LIST_RES` | Bazaar | [shops](../shops/packets.md) |
| `S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE` | Item | [other packets](../other-packets.md) |
| `S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES` | Item | [other packets](../other-packets.md) |
| `S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE` | Item | [other packets](../other-packets.md) |
| `S2C_CHANGE_CHARACTER_EQUIP_RES` | Item | [other packets](../other-packets.md) |
| `S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES` | Item | [other packets](../other-packets.md) |
| `S2C_CHARACTER_ADD_WALLET_POINT_NOTICE` | none | [other packets](../other-packets.md) |
| `S2C_CHARACTER_GOLDEN_REVIVE_RES` | none | [combat](../combat/packets.md) |
| `S2C_CHARACTER_JOB_EXP_UP_NOTICE` | none | [other packets](../other-packets.md) |
| `S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE` | none | [other packets](../other-packets.md) |
| `S2C_CHARACTER_JOB_LEVEL_UP_NOTICE` | none | [other packets](../other-packets.md) |
| `S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE` | none | [other packets](../other-packets.md) |
| `S2C_CHARACTER_PENALTY_REVIVE_RES` | none | [combat](../combat/packets.md) |
| `S2C_CHARACTER_POINT_REVIVE_RES` | none | [combat](../combat/packets.md) |
| `S2C_CHARACTER_REVIVE_NOTICE` | none | [combat](../combat/packets.md) |
| `S2C_CHARACTER_SEARCH_RES` | Community | [social](../social/packets.md) |
| `S2C_CHARACTER_SUB_WALLET_POINT_NOTICE` | none | [other packets](../other-packets.md) |
| `S2C_COG_GET_SESSION_KEY_RES` | none | [other packets](../other-packets.md) |
| `S2C_COG_LOGIN_SKIP_DISABLE_RES` | none | [other packets](../other-packets.md) |
| `S2C_COG_LOGIN_SKIP_FLAG_RES` | none | [other packets](../other-packets.md) |
| `S2C_COMMUNITY_CHARACTER_STATUS_GET_RES` | none | [social](../social/packets.md) |
| `S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC` | Community | [social](../social/packets.md) |
| `S2C_GAIN_CHARACTER_PARAM_NTC` | none | [other packets](../other-packets.md) |
| `S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC` | Achievement | [achievements](../achievements/tables.md) |
| `S2C_GET_CHARACTER_EQUIP_LIST_RES` | Item | [other packets](../other-packets.md) |
| `S2C_GET_CHARACTER_PROFILE_RES` | Community | [social](../social/packets.md) |
| `S2C_GET_CHARACTER_SKILL_INFO_NTC` | Skill | [other packets](../other-packets.md) |
| `S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES` | Pawn | [pawns](../pawns/files.md) |
| `S2C_GROUP_CHAT_INVITE_CHARACTER_NTC` | none | [social](../social/packets.md) |
| `S2C_GROUP_CHAT_INVITE_CHARACTER_RES` | none | [social](../social/packets.md) |
| `S2C_GROUP_CHAT_KICK_CHARACTER_NTC` | none | [social](../social/packets.md) |
| `S2C_GROUP_CHAT_KICK_CHARACTER_RES` | none | [social](../social/packets.md) |
| `S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC` | none | [social](../social/packets.md) |
| `S2C_GROUP_CHAT_LEAVE_CHARACTER_RES` | none | [social](../social/packets.md) |
| `S2C_JOIN_LOBBY_QUEST_INFO_NOTICE` | AreaMaster/Common/Quest | [other packets](../other-packets.md) |
| `S2C_PARTY_INVITE_CHARACTER_RES` | none | [parties](../parties/packets.md) |
| `S2C_PARTY_MEMBER_SESSION_STATUS_NTC` | none | [parties](../parties/packets.md) |
| `S2C_RANKING_DATA_CHARACTER_ID_RES` | Ranking | [achievements](../achievements/tables.md) |
| `S2C_SYSTEM_MAIL_DELETE_RES` | none | [social](../social/packets.md) |
| `S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES` | none | [social](../social/packets.md) |
| `S2C_SYSTEM_MAIL_GET_ITEM_RES` | Mail | [social](../social/packets.md) |
| `S2C_SYSTEM_MAIL_GET_LIST_DATA_RES` | Mail | [social](../social/packets.md) |
| `S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES` | none | [social](../social/packets.md) |
| `S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES` | none | [social](../social/packets.md) |
| `S2C_SYSTEM_MAIL_GET_TEXT_RES` | none | [social](../social/packets.md) |
| `S2C_SYSTEM_MAIL_SEND_NTC` | none | [social](../social/packets.md) |
| `S2C_UPDATE_CHARACTER_EDIT_PARAM_RES` | none | [other packets](../other-packets.md) |
| `S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE` | none | [other packets](../other-packets.md) |
