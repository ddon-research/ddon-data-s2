// Reconstructed from the game's DWARF debug information.
#include <new>
#include "C2S.h"
#include "../PacketData/Achievement.h"
#include "../PacketData/AreaMaster.h"
#include "../PacketData/Character.h"
#include "../PacketData/CharacterCommon.h"
#include "../PacketData/CharacterEdit.h"
#include "../PacketData/CharacterParam.h"
#include "../PacketData/Cheat.h"
#include "../PacketData/Clan.h"
#include "../PacketData/Common.h"
#include "../PacketData/Community.h"
#include "../PacketData/Context.h"
#include "../PacketData/Craft.h"
#include "../PacketData/DispelItem.h"
#include "../PacketData/Enemy.h"
#include "../PacketData/EntryBoard.h"
#include "../PacketData/Item.h"
#include "../PacketData/ItemSort.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtStream.h"
#include "../../../../MT/MtString.h"
#include "../PacketData/Pawn.h"
#include "../PacketData/Quest.h"
#include "../PacketData/QuickParty.h"
#include "../PacketData/RaidBoss.h"
#include "../PacketData/Search.h"
#include "../PacketData/Server.h"
#include "../PacketData/Stage.h"
#include "../PacketData/SupportPoint.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ACTIVATE_JOB_ORDER_REQ::WritePacket(CPacket* pPacket, u8 in_JobID, u8 in_RewardType, u32 in_RewardNo, u8 in_RewardLv) {
    DDON_STUB("nUserSession::CPacket_C2S_ACTIVATE_JOB_ORDER_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_AREA_WARP_REQ::WritePacket(CPacket* pPacket, u32 in_CurrentAreaID, u32 in_WarpPointID, u32 in_Price) {
    DDON_STUB("nUserSession::CPacket_C2S_AREA_WARP_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_EXHIBIT_REQ::WritePacket(CPacket* pPacket, u8 in_StorageType, const char* in_strItemUID, u32 in_Num, u32 in_Price, u8 in_Flag) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_EXHIBIT_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_ItemIdList) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_PROCEEDS_REQ::WritePacket(CPacket* pPacket, u64 in_BazaarId, u32 in_ItemId, u16 in_Sequence, const MtTypedArray<CDataItemStorageIndicateNum>& in_ItemStorageIndicateNum) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_PROCEEDS_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BOX_GACHA_BUY_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_DrawId, u32 in_SettlementId, u32 in_Price) {
    DDON_STUB("nUserSession::CPacket_C2S_BOX_GACHA_BUY_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BUY_SHOP_GOODS_REQ::WritePacket(CPacket* pPacket, u32 in_GoodsIndex, u32 in_Num, u8 in_StorageType, u32 in_Price) {
    DDON_STUB("nUserSession::CPacket_C2S_BUY_SHOP_GOODS_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataChangeEquipJobItem>& in_ChangeCharacterEquipJobItemList) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID, u32 in_Rank, u32 in_Permission) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLIENT_CHALLENGE_REQ::WritePacket(CPacket* pPacket, u8 in_CommonKeySrcSize, const u8(&in_CommonKeyEnc)[259], u8 in_PasswordSrcSize, u8 in_PasswordEncSize, const u8(&in_PasswordEnc)[62]) {
    DDON_STUB("nUserSession::CPacket_C2S_CLIENT_CHALLENGE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ::WritePacket(CPacket* pPacket, u8 in_CraftType, u32 in_RecipeId, u32 in_ItemId, u32 in_PawnId, const MtTypedArray<CDataCommonU32>& in_AssistPawnIds, u32 in_CreateCount) {
    DDON_STUB("nUserSession::CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CRAFT_SKILL_UP_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_SkillType, u32 in_SkillLevel) {
    DDON_STUB("nUserSession::CPacket_C2S_CRAFT_SKILL_UP_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CRAFT_TIME_SAVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_ID, u8 in_Num, b8 in_IsInit) {
    DDON_STUB("nUserSession::CPacket_C2S_CRAFT_TIME_SAVE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ::WritePacket(CPacket* pPacket, u32 in_ProgressCharacterId, u32 in_QuestScheduleId, u16 in_ProcessNo) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DELIVER_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId, u16 in_ProcessNo, const MtTypedArray<CDataItemUIDList>& in_ItemUIDList) {
    DDON_STUB("nUserSession::CPacket_C2S_DELIVER_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENEMY_BREAK_REGION_NTC::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_SetId, u32 in_RegionNo) {
    DDON_STUB("nUserSession::CPacket_C2S_ENEMY_BREAK_REGION_NTC::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
    DDON_STUB("nUserSession::CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
    DDON_STUB("nUserSession::CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENEMY_KILL_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_SetId, u32 in_InnerId, f64 in_DropPosX, f32 in_DropPosY, f64 in_DropPosZ, b8 in_IsNoBattleReword, u32 in_RegionFlag) {
    DDON_STUB("nUserSession::CPacket_C2S_ENEMY_KILL_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ::WritePacket(CPacket* pPacket, u64 in_BoardID, const char* in_strPassword, const CEntryItemParam& in_Param) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ::WritePacket(CPacket* pPacket, u64 in_BoardID, u32 in_EntryID, const char* in_strPassword) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIds) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, u64 in_ID, u32 in_Offset, u32 in_Num, const CEntryBoardItemSearchParameter& in_SearchParam) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ::WritePacket(CPacket* pPacket, u64 in_BoardID, const char* in_strPassword, const CEntryItemParam& in_Param) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GACHA_BUY_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_DrawGroupId, u32 in_SettlementId, u32 in_Price) {
    DDON_STUB("nUserSession::CPacket_C2S_GACHA_BUY_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_SUPPLY_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID, u8 in_StorageType, const MtTypedArray<CDataSelectItemInfo>& in_SelectItemInfoList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_SUPPLY_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ::WritePacket(CPacket* pPacket, const char* in_strfilteringContentId, const MtTypedArray<CDataCommonU32>& in_AchievementId) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ::WritePacket(CPacket* pPacket, u8 in_Category, u32 in_Offset, s32 in_Num, const MtTypedArray<CDataCommonU32>& in_ItemList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_REQ::WritePacket(CPacket* pPacket, u32 in_CraftMainPawnID, u32 in_StorageType, u8 in_DebugFlag) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ::WritePacket(CPacket* pPacket, u8 in_Category, const MtTypedArray<CDataCommonU32>& in_ItemList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_REQ::WritePacket(CPacket* pPacket, u8 in_Category, u32 in_Offset, s32 in_Num) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_DROP_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_Id) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_DROP_ITEM_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_DROP_ITEM_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_Id, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_DROP_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ENEMY_SET_LIST_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u8 in_SubGroupId) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ENEMY_SET_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId, const char* in_strGatheringItemUID) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_GATHERING_ITEM_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_GATHERING_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ITEM_SET_LIST_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ITEM_SET_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_SortList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataGameItemStorage>& in_GameItemStorageList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_ListNo, const MtTypedArray<CDataGetRewardBoxItem>& in_GetRewardBoxItemList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PARTY_PAWN_DATA_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterId, u32 in_PawnId, b8 in_IsPawnProfile) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PARTY_PAWN_DATA_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIdList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REWARD_BOX_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_ListNo, const MtTypedArray<CDataGetRewardBoxItem>& in_GetRewardBoxItemList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REWARD_BOX_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU8>& in_StorageList) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ::WritePacket(CPacket* pPacket, u8 in_JobId, u8 in_JobValueType, u32 in_LineupId, u8 in_Num, u8 in_StorageType, u32 in_Price) {
    DDON_STUB("nUserSession::CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ::WritePacket(CPacket* pPacket, u32 in_KeyId, u32 in_QuestScheduleId, u16 in_ProcessNo, u16 in_SequenceNo, u16 in_BlockNo) {
    DDON_STUB("nUserSession::CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LEARN_ABILITY_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u32 in_AbilityID, u8 in_AbilityLv) {
    DDON_STUB("nUserSession::CPacket_C2S_LEARN_ABILITY_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LEARN_PAWN_ABILITY_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_AbilityID, u8 in_AbilityLv) {
    DDON_STUB("nUserSession::CPacket_C2S_LEARN_PAWN_ABILITY_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u32 in_SkillNo) {
    DDON_STUB("nUserSession::CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LEARN_PAWN_SKILL_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u32 in_SkillID, u8 in_SkillLv) {
    DDON_STUB("nUserSession::CPacket_C2S_LEARN_PAWN_SKILL_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LEARN_SKILL_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u32 in_SkillID, u8 in_SkillLv) {
    DDON_STUB("nUserSession::CPacket_C2S_LEARN_SKILL_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOBBY_CHAT_MSG_REQ::WritePacket(CPacket* pPacket, u8 in_Type, u32 in_TargetID, const char* in_strMessage) {
    DDON_STUB("nUserSession::CPacket_C2S_LOBBY_CHAT_MSG_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOBBY_DATA_MSG_REQ::WritePacket(CPacket* pPacket, u8 in_Type, u32 in_CharacterID, const MtMemoryStream& in_Data) {
    DDON_STUB("nUserSession::CPacket_C2S_LOBBY_DATA_MSG_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOGIN_REQ::WritePacket(CPacket* pPacket, const char* in_strSessionKey, u8 in_Platform, u32 in_ClientVersion) {
    DDON_STUB("nUserSession::CPacket_C2S_LOGIN_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId, u8 in_Type, u32 in_ReviveCost) {
    DDON_STUB("nUserSession::CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MAIL_SEND_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIdList, const char* in_strMailText) {
    DDON_STUB("nUserSession::CPacket_C2S_MAIL_SEND_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MOVE_IN_SERVER_REQ::WritePacket(CPacket* pPacket, const char* in_strSessionKey, u8 in_Platform, u32 in_ClientVersion) {
    DDON_STUB("nUserSession::CPacket_C2S_MOVE_IN_SERVER_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MOVE_ITEM_REQ::WritePacket(CPacket* pPacket, u8 in_SourceGameStorageType, const MtTypedArray<CDataMoveItemUIDFromTo>& in_ItemUIDList) {
    DDON_STUB("nUserSession::CPacket_C2S_MOVE_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_INVITE_REQ::WritePacket(CPacket* pPacket, u16 in_ServerId, u32 in_PartyId, u32 in_Sequence, u8 in_PartyJoinNum) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_INVITE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_SEARCH_REQ::WritePacket(CPacket* pPacket, const CPartySearchParameter& in_SearchParam) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_SEARCH_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_PawnRewardBoxId, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PL_TOUCH_OM_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId) {
    DDON_STUB("nUserSession::CPacket_C2S_PL_TOUCH_OM_NOTICE::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUEST_PROGRESS_REQ::WritePacket(CPacket* pPacket, u32 in_KeyId, u32 in_ProgressCharacterId, u32 in_QuestScheduleId, u16 in_ProcessNo) {
    DDON_STUB("nUserSession::CPacket_C2S_QUEST_PROGRESS_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_REQ::WritePacket(CPacket* pPacket, u32 in_ContentType, u32 in_Num, const CQuickPartyMatching& in_QuickPartyMatching) {
    DDON_STUB("nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ::WritePacket(CPacket* pPacket, u32 in_Id, const MtTypedArray<CDataCommonU32>& in_CharacterIdList) {
    DDON_STUB("nUserSession::CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Rank, u8 in_Num) {
    DDON_STUB("nUserSession::CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RANKING_DATA_RANK_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Rank, u8 in_Num) {
    DDON_STUB("nUserSession::CPacket_C2S_RANKING_DATA_RANK_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RENT_REGISTERED_PAWN_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, s32 in_RequestPawnId, u64 in_Updated, u32 in_RentalCost) {
    DDON_STUB("nUserSession::CPacket_C2S_RENT_REGISTERED_PAWN_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RESERVE_SERVER_REQ::WritePacket(CPacket* pPacket, u16 in_GameServerUniqueID, u8 in_Type, u8 in_RotationServerID, const MtTypedArray<CDataCommonU32>& in_ReserveInfoList) {
    DDON_STUB("nUserSession::CPacket_C2S_RESERVE_SERVER_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE::WritePacket(CPacket* pPacket, const MtMemoryStream& in_Data) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_BINARY_MSG_NOTICE::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIDList, const MtMemoryStream& in_Data) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_BINARY_MSG_NOTICE::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_QuestScheduleIdList) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_TELL_MSG_REQ::WritePacket(CPacket* pPacket, const CCommunityCharacterBaseInfo& in_CharacterInfo, const char* in_strMessage) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_TELL_MSG_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SERVER_UI_COMMAND_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Command, u32 in_ArgNum1, u32 in_ArgNum2) {
    DDON_STUB("nUserSession::CPacket_C2S_SERVER_UI_COMMAND_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_ABILITY_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u8 in_SlotNo, u32 in_AbilityID, u8 in_AbilityLv) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_ABILITY_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommunicationShortCut>& in_ShortcutList) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_CONTEXT_NOTICE::WritePacket(CPacket* pPacket, const CContextSetInfo& in_Context) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_CONTEXT_NOTICE::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_ITEM_SORTDATA_BIN_REQ::WritePacket(CPacket* pPacket, const CDataItemSort& in_SortData) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_ITEM_SORTDATA_BIN_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_MESSAGE_SET_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCharacterMsgSet>& in_MessageSetList) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_MESSAGE_SET_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_OFF_PAWN_SKILL_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_OFF_PAWN_SKILL_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_PAWN_ABILITY_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo, u32 in_AbilityID, u8 in_AbilityLv) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_PAWN_ABILITY_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_PAWN_PROFILE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId, const CArisenProfile& in_ProfileInfo, const char* in_strComment) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_PAWN_PROFILE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_PAWN_SKILL_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo, u32 in_SkillID, u8 in_SkillLv) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_PAWN_SKILL_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_SHORTCUT_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataShortCut>& in_ShortcutList) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_SHORTCUT_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_SKILL_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u8 in_SlotNo, u32 in_SkillID, u8 in_SkillLv) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_SKILL_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_ATTACH_ELEMENT_REQ::WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftElement>& in_CraftElementList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    DDON_STUB("nUserSession::CPacket_C2S_START_ATTACH_ELEMENT_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_CRAFT_REQ::WritePacket(CPacket* pPacket, u32 in_RecipeID, const MtTypedArray<CDataCraftMaterial>& in_CraftMaterialList, const char* in_strToppingUID, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList, u32 in_CreateCount) {
    DDON_STUB("nUserSession::CPacket_C2S_START_CRAFT_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_DETACH_ELEMENT_REQ::WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftElement>& in_CraftElementList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    DDON_STUB("nUserSession::CPacket_C2S_START_DETACH_ELEMENT_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ::WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, u8 in_Color, const MtTypedArray<CDataCraftColorant>& in_CraftColorantList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    DDON_STUB("nUserSession::CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_EQUIP_GRADE_UP_REQ::WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftMaterial>& in_CraftMaterialList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    DDON_STUB("nUserSession::CPacket_C2S_START_EQUIP_GRADE_UP_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_STAY_INN_REQ::WritePacket(CPacket* pPacket, u32 in_InnID, u32 in_Price, u32 in_HpMax, const MtTypedArray<CDataPawnHp>& in_PawnHpMaxList) {
    DDON_STUB("nUserSession::CPacket_C2S_STAY_INN_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ::WritePacket(CPacket* pPacket, u32 in_Price, u32 in_HpMax, const MtTypedArray<CDataPawnHp>& in_PawnHpMaxList) {
    DDON_STUB("nUserSession::CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SUPPORT_POINT_USE_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataUseSupportPoint>& in_UsePointList) {
    DDON_STUB("nUserSession::CPacket_C2S_SUPPORT_POINT_USE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_REQ::WritePacket(CPacket* pPacket, u32 in_PresetNo, u32 in_PawnID, u32 in_Type, const char* in_strPresetName) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, u8 in_UpdateType, const CEditInfo& in_EditInfo) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataPawnReaction>& in_PawnReactionList) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_WARP_REQ::WritePacket(CPacket* pPacket, u32 in_CurrentPointID, u32 in_DestPointID, u32 in_Price) {
    DDON_STUB("nUserSession::CPacket_C2S_WARP_REQ::WritePacket")
    return {};
}

