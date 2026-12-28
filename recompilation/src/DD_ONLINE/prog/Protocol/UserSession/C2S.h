#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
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

// Forward declarations
class CDataAchieveRewardCommon;
class CDataArisenProfile;
class CDataC2SChangeCharacterEquipInfo;
class CDataChangeEquipJobItem;
class CDataCharacterMsgSet;
class CDataCharacterSearchParam;
class CDataCheatInfo;
class CDataClanScoutEntryParam;
class CDataClanSearchParam;
class CDataClanUserParam;
class CDataCommonU32;
class CDataCommonU64;
class CDataCommonU8;
class CDataCommunicationShortCut;
class CDataCommunityCharacterBaseInfo;
class CDataContextSetBase;
class CDataContextSetInfo;
class CDataCraftColorant;
class CDataCraftElement;
class CDataCraftMaterial;
class CDataCraftSupportPawnID;
class CDataDebugEnemySetPresetReq;
class CDataEditInfo;
class CDataEntryBoardItemSearchParameter;
class CDataEntryItemParam;
class CDataFurnitureLayoutData;
class CDataGameItemStorage;
class CDataGatheringItemGetRequest;
class CDataGetDispelItem;
class CDataGetRewardBoxItem;
class CDataItemSort;
class CDataItemStorageIndicateNum;
class CDataItemUIDList;
class CDataJobExpMode;
class CDataMasterInfo;
class CDataMatchingProfile;
class CDataMoveItemUIDFromTo;
class CDataOmData;
class CDataOrderConditionInfo;
class CDataPartnerPawnReward;
class CDataPartySearchParameter;
class CDataPawnFeedback;
class CDataPawnHp;
class CDataPawnInfo;
class CDataPawnReaction;
class CDataPawnSearchParameter;
class CDataQuickPartyMatching;
class CDataRaidBossUploadInfo;
class CDataSelectItemInfo;
class CDataShortCut;
class CDataStageLayoutID;
class CDataStorageItemUIDList;
class CDataUseSupportPoint;
class CDataWorldInfo;
class CPacket;
class MtMemoryStream;
class MtString;

// Declarations
namespace nUserSession { class CPacket_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ; }
namespace nUserSession { class CPacket_C2S_ACTIVATE_JOB_ORDER_REQ; }
namespace nUserSession { class CPacket_C2S_ADD_BLACK_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_APPLY_FRIEND_REQ; }
namespace nUserSession { class CPacket_C2S_APPROVE_FRIEND_REQ; }
namespace nUserSession { class CPacket_C2S_AREA_CHANGE_REQ; }
namespace nUserSession { class CPacket_C2S_AREA_RANK_UP_REQ; }
namespace nUserSession { class CPacket_C2S_AREA_WARP_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_CANCEL_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_EXHIBIT_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_GET_CHARACTER_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_GET_ITEM_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_PROCEEDS_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ; }
namespace nUserSession { class CPacket_C2S_BAZAAR_RE_EXHIBIT_REQ; }
namespace nUserSession { class CPacket_C2S_BOX_GACHA_BUY_REQ; }
namespace nUserSession { class CPacket_C2S_BOX_GACHA_DRAW_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_BOX_GACHA_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_BOX_GACHA_RESET_REQ; }
namespace nUserSession { class CPacket_C2S_BUY_AREA_QUEST_HINT_REQ; }
namespace nUserSession { class CPacket_C2S_BUY_SHOP_GOODS_REQ; }
namespace nUserSession { class CPacket_C2S_CANCEL_CRAFT_REQ; }
namespace nUserSession { class CPacket_C2S_CANCEL_FRIEND_APPLICATION_REQ; }
namespace nUserSession { class CPacket_C2S_CANCEL_PRIORITY_QUEST_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_CAP_TO_GP_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_CHARACTER_EQUIP_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_JOB_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_PAWN_EQUIP_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_PAWN_JOB_REQ; }
namespace nUserSession { class CPacket_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ; }
namespace nUserSession { class CPacket_C2S_CHARACTER_DEAD_NOTICE; }
namespace nUserSession { class CPacket_C2S_CHARACTER_DOWN_CANCEL_NOTICE; }
namespace nUserSession { class CPacket_C2S_CHARACTER_DOWN_NOTICE; }
namespace nUserSession { class CPacket_C2S_CHARACTER_GOLDEN_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_CHARACTER_PENALTY_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_CHARACTER_POINT_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_CHARACTER_SEARCH_REQ; }
namespace nUserSession { class CPacket_C2S_CHARACTER_START_BAD_STATUS_NOTICE; }
namespace nUserSession { class CPacket_C2S_CHARGE_REVIVE_POINT_REQ; }
namespace nUserSession { class CPacket_C2S_CHECK_QUEST_DISTRIBUTION_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_APPROVE_JOIN_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_BASE_GET_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_BASE_RELEASE_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_CANCEL_JOIN_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_CONCIERGE_GET_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_CONCIERGE_UPDATE_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_CREATE_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_EXPEL_MEMBER_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_GET_HISTORY_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_GET_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_GET_MEMBER_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_GET_MEMBER_NUM_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_GET_MY_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_GET_MY_MEMBER_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_INVITE_ACCEPT_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_INVITE_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_LEAVE_MEMBER_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_NEGOTIATE_MASTER_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_PARTNER_PAWN_DATA_GET_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_REGISTER_JOIN_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SEARCH_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SETTING_UPDATE_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_CLAN_UPDATE_REQ; }
namespace nUserSession { class CPacket_C2S_CLIENT_CHALLENGE_REQ; }
namespace nUserSession { class CPacket_C2S_COG_GET_ID_REQ; }
namespace nUserSession { class CPacket_C2S_COG_GET_SESSION_KEY_REQ; }
namespace nUserSession { class CPacket_C2S_COG_LOGIN_SKIP_DISABLE_REQ; }
namespace nUserSession { class CPacket_C2S_COG_LOGIN_SKIP_FLAG_REQ; }
namespace nUserSession { class CPacket_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ; }
namespace nUserSession { class CPacket_C2S_CONSUME_STORAGE_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ; }
namespace nUserSession { class CPacket_C2S_CRAFT_SKILL_UP_REQ; }
namespace nUserSession { class CPacket_C2S_CRAFT_TIME_SAVE_REQ; }
namespace nUserSession { class CPacket_C2S_CREATE_MYPAWN_REQ; }
namespace nUserSession { class CPacket_C2S_CYCLE_CONTENTS_PLAY_END_REQ; }
namespace nUserSession { class CPacket_C2S_CYCLE_CONTENTS_PLAY_START_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_ADD_JOB_ORDER_PROGRESS_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_ENEMY_SET_PRESET_FIX_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_GET_QUEST_FLAG_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_GET_QUEST_LAYOUT_FLAG_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_MAIN_QUEST_JUMP_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_PROB_DROP_CANCEL_SET; }
namespace nUserSession { class CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_QUEST_LAYOUT_FLAG_SET; }
namespace nUserSession { class CPacket_C2S_DEBUG_QUEST_RESET_ALL_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_QUEST_RESET_REQ; }
namespace nUserSession { class CPacket_C2S_DEBUG_SET_QUEST_FLAG_REQ; }
namespace nUserSession { class CPacket_C2S_DECIDE_CHARACTER_ID_REQ; }
namespace nUserSession { class CPacket_C2S_DECIDE_DELIVERY_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_DELETE_FAVORITE_PAWN_REQ; }
namespace nUserSession { class CPacket_C2S_DELETE_MYPAWN_REQ; }
namespace nUserSession { class CPacket_C2S_DELIVER_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_DLC_GET_BOUGHT_REQ; }
namespace nUserSession { class CPacket_C2S_DLC_GET_HISTORY_REQ; }
namespace nUserSession { class CPacket_C2S_DLC_USE_REQ; }
namespace nUserSession { class CPacket_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ; }
namespace nUserSession { class CPacket_C2S_END_RETURN_PREPARE_NOTICE; }
namespace nUserSession { class CPacket_C2S_ENEMY_BREAK_REGION_NTC; }
namespace nUserSession { class CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE; }
namespace nUserSession { class CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE; }
namespace nUserSession { class CPacket_C2S_ENEMY_KILL_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_INFO_LOCK_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_READY_REQ; }
namespace nUserSession { class CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ; }
namespace nUserSession { class CPacket_C2S_EVENT_CODE_INPUT_REQ; }
namespace nUserSession { class CPacket_C2S_EVENT_END_NTC; }
namespace nUserSession { class CPacket_C2S_EVENT_START_NTC; }
namespace nUserSession { class CPacket_C2S_EXCHANGE_DISPEL_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ; }
namespace nUserSession { class CPacket_C2S_FAVORITE_WARP_REQ; }
namespace nUserSession { class CPacket_C2S_FURNITURE_LAYOUT_REQ; }
namespace nUserSession { class CPacket_C2S_FURNITURE_LIST_GET_REQ; }
namespace nUserSession { class CPacket_C2S_GACHA_BUY_REQ; }
namespace nUserSession { class CPacket_C2S_GACHA_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GAME_TIME_GET_BASEINFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ABILITY_COST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ACQUIRABLE_NORMAL_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ALL_ORB_ELEMENT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_BASE_INFO_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_BONUS_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_INFO_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_MASTER_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_POINT_DEBUG_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_QUEST_HINT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_RELEASE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_SUPPLY_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_SUPPLY_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AREA_WARP_POINT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_BLACK_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CAP_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CHARACTER_EQUIP_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CHARACTER_PROFILE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CHEAT_INFO_RES; }
namespace nUserSession { class CPacket_C2S_GET_COMMUNICATION_SHORTCUT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_PRODUCT_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_PRODUCT_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_PROGRESS_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_RECIPE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CRAFT_SETTING_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CURRENT_SET_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CURRENT_SET_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CYCLE_CONTENTS_REWARD_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_DISPEL_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_DISPEL_ITEM_SETTING_REQ; }
namespace nUserSession { class CPacket_C2S_GET_DROP_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_DROP_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_GET_DROP_ITEM_SET_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_END_CONTENTS_GROUP_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ENEMY_SET_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_EQUIP_PRESET_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_FAVORITE_PAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_FRIEND_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_GAME_SETTING_REQ; }
namespace nUserSession { class CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_GATHERING_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_GET_GP_DETAIL_REQ; }
namespace nUserSession { class CPacket_C2S_GET_GP_PERIOD_REQ; }
namespace nUserSession { class CPacket_C2S_GET_GP_REQ; }
namespace nUserSession { class CPacket_C2S_GET_INSTANT_KEY_VALUE_STR_REQ; }
namespace nUserSession { class CPacket_C2S_GET_INSTANT_KEY_VALUE_UL_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ITEM_SET_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_JOB_CHANGE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ; }
namespace nUserSession { class CPacket_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LEARNED_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LEARNED_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LEGEND_PAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LIGHT_QUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LOGIN_ANNOUNCEMENT_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LOST_PAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_LOT_QUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_MAIN_QUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_MATCHING_PROFILE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_MESSAGE_SET_REQ; }
namespace nUserSession { class CPacket_C2S_GET_MYPAWN_DATA_REQ; }
namespace nUserSession { class CPacket_C2S_GET_MYPAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_MY_CHARACTER_PROFILE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_NORA_PAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_REQ; }
namespace nUserSession { class CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_OFFICIAL_PAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ; }
namespace nUserSession { class CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PARTY_PAWN_DATA_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_ABILITY_COST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_EQUIP_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_HISTORY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_SET_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_SET_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PAWN_TOTAL_SCORE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PLAY_POINT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_POST_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PRESET_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_PRIORITY_QUEST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_QUEST_COMPLETE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_QUEST_DETAIL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_QUEST_LAYOUT_FLAG_REQ; }
namespace nUserSession { class CPacket_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_QUEST_SCHEDULE_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REAL_TIME_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RECENT_CHARACTER_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REGISTERED_PAWN_DATA_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REGISTERED_PAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RELEASE_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RELEASE_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RELEASE_WARP_POINT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RENTED_PAWN_DATA_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RENTED_PAWN_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_RETURN_LOCATION_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REVIVE_POINT_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REWARD_BOX_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REWARD_BOX_LIST_NUM_REQ; }
namespace nUserSession { class CPacket_C2S_GET_REWARD_BOX_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SCREEN_SHOT_CATEGORY_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SERVER_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SET_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SET_CONTEXT_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SET_QUEST_INFO_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SET_QUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SET_SKILL_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SHOP_GOODS_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SHORTCUT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_SPOT_INFO_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_STAGE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_STAY_PRICE_REQ; }
namespace nUserSession { class CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_TUTORIAL_QUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_USER_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_WARP_POINT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GET_WORLD_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GP_COURSE_GET_VALID_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ; }
namespace nUserSession { class CPacket_C2S_GP_EDIT_GET_GP_PRICE_REQ; }
namespace nUserSession { class CPacket_C2S_GP_EDIT_GET_VOICE_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_DISPLAY_BUY_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_GET_BUY_HISTORY_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_GET_COURSE_LINEUP_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_GET_ITEM_LINEUP_REQ; }
namespace nUserSession { class CPacket_C2S_GP_SHOP_GET_PAWN_LINEUP_REQ; }
namespace nUserSession { class CPacket_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ; }
namespace nUserSession { class CPacket_C2S_GROUP_CHAT_KICK_CHARACTER_REQ; }
namespace nUserSession { class CPacket_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ; }
namespace nUserSession { class CPacket_C2S_HP_RECOVERY_CHARACTER_COMPLETE_NOTICE; }
namespace nUserSession { class CPacket_C2S_HP_RECOVERY_COMPLETE_NOTICE; }
namespace nUserSession { class CPacket_C2S_HP_RECOVERY_PAWN_COMPLETE_NOTICE; }
namespace nUserSession { class CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ; }
namespace nUserSession { class CPacket_C2S_JOIN_PARTY_MYPAWN_REQ; }
namespace nUserSession { class CPacket_C2S_JOIN_PARTY_RENTED_PAWN_REQ; }
namespace nUserSession { class CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ; }
namespace nUserSession { class CPacket_C2S_LEARN_ABILITY_REQ; }
namespace nUserSession { class CPacket_C2S_LEARN_NORMAL_SKILL_REQ; }
namespace nUserSession { class CPacket_C2S_LEARN_PAWN_ABILITY_REQ; }
namespace nUserSession { class CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ; }
namespace nUserSession { class CPacket_C2S_LEARN_PAWN_SKILL_REQ; }
namespace nUserSession { class CPacket_C2S_LEARN_SKILL_REQ; }
namespace nUserSession { class CPacket_C2S_LIGHT_QUEST_GP_COMPLETE_REQ; }
namespace nUserSession { class CPacket_C2S_LOADING_GET_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_LOBBY_CHAT_MSG_REQ; }
namespace nUserSession { class CPacket_C2S_LOBBY_DATA_MSG_REQ; }
namespace nUserSession { class CPacket_C2S_LOBBY_JOIN_REQ; }
namespace nUserSession { class CPacket_C2S_LOBBY_LEAVE_REQ; }
namespace nUserSession { class CPacket_C2S_LOGIN_REQ; }
namespace nUserSession { class CPacket_C2S_LOGOUT_REQ; }
namespace nUserSession { class CPacket_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_LOST_PAWN_POINT_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_LOST_PAWN_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_MAIL_DELETE_REQ; }
namespace nUserSession { class CPacket_C2S_MAIL_GET_LIST_DATA_REQ; }
namespace nUserSession { class CPacket_C2S_MAIL_GET_LIST_FOOT_REQ; }
namespace nUserSession { class CPacket_C2S_MAIL_GET_LIST_HEAD_REQ; }
namespace nUserSession { class CPacket_C2S_MAIL_GET_TEXT_REQ; }
namespace nUserSession { class CPacket_C2S_MAIL_SEND_REQ; }
namespace nUserSession { class CPacket_C2S_MASTER_THROW_REQ; }
namespace nUserSession { class CPacket_C2S_MOVE_IN_SERVER_REQ; }
namespace nUserSession { class CPacket_C2S_MOVE_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_MOVE_OUT_SERVER_REQ; }
namespace nUserSession { class CPacket_C2S_MY_ROOM_BGM_UPDATE_REQ; }
namespace nUserSession { class CPacket_C2S_MY_ROOM_RELEASE_REQ; }
namespace nUserSession { class CPacket_C2S_NG_WORD_GET_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ; }
namespace nUserSession { class CPacket_C2S_PARTNER_PAWN_SET_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_BREAKUP_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_CHANGE_LEADER_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_CREATE_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_GET_CONTENT_NUMBER_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_INVITE_CANCEL_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_INVITE_CHARACTER_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_INVITE_ENTRY_CANCEL_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_INVITE_ENTRY_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_INVITE_REFUSE_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_INVITE_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_JOIN_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_LEAVE_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_MEMBER_KICK_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_MEMBER_SET_VALUE_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_SEARCH_REQ; }
namespace nUserSession { class CPacket_C2S_PARTY_WARP_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_DEAD_NOTICE; }
namespace nUserSession { class CPacket_C2S_PAWN_DOWN_CANCEL_NOTICE; }
namespace nUserSession { class CPacket_C2S_PAWN_DOWN_NOTICE; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_EXPEDITION_SALLY_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_GOLDEN_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_LIKABILITY_REWARD_GET_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_LOST_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_POINT_REVIVE_REQ; }
namespace nUserSession { class CPacket_C2S_PAWN_START_BAD_STATUS_NOTICE; }
namespace nUserSession { class CPacket_C2S_PHOTO_GET_AUTH_ADDRESS_REQ; }
namespace nUserSession { class CPacket_C2S_PHOTO_TAKE_NTC; }
namespace nUserSession { class CPacket_C2S_PING_REQ; }
namespace nUserSession { class CPacket_C2S_PLAY_END_REQ; }
namespace nUserSession { class CPacket_C2S_PLAY_ENTRY_CANCEL_REQ; }
namespace nUserSession { class CPacket_C2S_PLAY_ENTRY_REQ; }
namespace nUserSession { class CPacket_C2S_PLAY_INTERRUPT_ANSWER_REQ; }
namespace nUserSession { class CPacket_C2S_PLAY_INTERRUPT_REQ; }
namespace nUserSession { class CPacket_C2S_PLAY_START_REQ; }
namespace nUserSession { class CPacket_C2S_PLAY_START_TIMER_REQ; }
namespace nUserSession { class CPacket_C2S_PL_TOUCH_OM_NOTICE; }
namespace nUserSession { class CPacket_C2S_PRESENT_FOR_PARTNER_PAWN_REQ; }
namespace nUserSession { class CPacket_C2S_PRT_READY_SET_RETURN_SESSION; }
namespace nUserSession { class CPacket_C2S_QUEST_CANCEL_REQ; }
namespace nUserSession { class CPacket_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ; }
namespace nUserSession { class CPacket_C2S_QUEST_LOG_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_QUEST_ORDER_REQ; }
namespace nUserSession { class CPacket_C2S_QUEST_PROGRESS_REQ; }
namespace nUserSession { class CPacket_C2S_QUICK_PARTY_CANCEL_NTC; }
namespace nUserSession { class CPacket_C2S_QUICK_PARTY_ENTRY_REQ; }
namespace nUserSession { class CPacket_C2S_QUICK_PARTY_REFUSE_NTC; }
namespace nUserSession { class CPacket_C2S_QUICK_PARTY_REGISTER_QUEST_REQ; }
namespace nUserSession { class CPacket_C2S_QUICK_PARTY_REGISTER_REQ; }
namespace nUserSession { class CPacket_C2S_RANKING_BOARD_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ; }
namespace nUserSession { class CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ; }
namespace nUserSession { class CPacket_C2S_RANKING_DATA_RANK_REQ; }
namespace nUserSession { class CPacket_C2S_REGISTER_FAVORITE_FRIEND_REQ; }
namespace nUserSession { class CPacket_C2S_REGISTER_FAVORITE_WARP_REQ; }
namespace nUserSession { class CPacket_C2S_REGISTER_PRESET_ABILITY_REQ; }
namespace nUserSession { class CPacket_C2S_RELEASE_JOB_ORB_ELEMENT_REQ; }
namespace nUserSession { class CPacket_C2S_RELEASE_ORB_ELEMENT_REQ; }
namespace nUserSession { class CPacket_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ; }
namespace nUserSession { class CPacket_C2S_RELEASE_WARP_POINT_REQ; }
namespace nUserSession { class CPacket_C2S_REMOVE_BLACK_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_REMOVE_FRIEND_REQ; }
namespace nUserSession { class CPacket_C2S_RENTAL_PAWN_LOST_REQ; }
namespace nUserSession { class CPacket_C2S_RENT_REGISTERED_PAWN_REQ; }
namespace nUserSession { class CPacket_C2S_REPORT_JOB_ORDER_PROGRESS_REQ; }
namespace nUserSession { class CPacket_C2S_REPORT_SITE_GET_ADDRESS_REQ; }
namespace nUserSession { class CPacket_C2S_RESERVE_SERVER_REQ; }
namespace nUserSession { class CPacket_C2S_RESET_CRAFTPOINT_REQ; }
namespace nUserSession { class CPacket_C2S_RESET_JOBPOINT_REQ; }
namespace nUserSession { class CPacket_C2S_RETURN_RENTED_PAWN_REQ; }
namespace nUserSession { class CPacket_C2S_SELL_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE; }
namespace nUserSession { class CPacket_C2S_SEND_BINARY_MSG_NOTICE; }
namespace nUserSession { class CPacket_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_SEND_TELL_MSG_REQ; }
namespace nUserSession { class CPacket_C2S_SERVER_UI_COMMAND_REQ; }
namespace nUserSession { class CPacket_C2S_SET_ABILITY_REQ; }
namespace nUserSession { class CPacket_C2S_SET_ARISEN_PROFILE_REQ; }
namespace nUserSession { class CPacket_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ; }
namespace nUserSession { class CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_SET_CONTEXT_BASE_NOTICE; }
namespace nUserSession { class CPacket_C2S_SET_CONTEXT_NOTICE; }
namespace nUserSession { class CPacket_C2S_SET_FAVORITE_PAWN_REQ; }
namespace nUserSession { class CPacket_C2S_SET_INSTANT_KEY_VALUE_STR_REQ; }
namespace nUserSession { class CPacket_C2S_SET_INSTANT_KEY_VALUE_UL_REQ; }
namespace nUserSession { class CPacket_C2S_SET_ITEM_SORTDATA_BIN_REQ; }
namespace nUserSession { class CPacket_C2S_SET_MATCHING_PROFILE_REQ; }
namespace nUserSession { class CPacket_C2S_SET_MESSAGE_SET_REQ; }
namespace nUserSession { class CPacket_C2S_SET_OBJECTIVE_REQ; }
namespace nUserSession { class CPacket_C2S_SET_OFF_ABILITY_REQ; }
namespace nUserSession { class CPacket_C2S_SET_OFF_PAWN_ABILITY_REQ; }
namespace nUserSession { class CPacket_C2S_SET_OFF_PAWN_SKILL_REQ; }
namespace nUserSession { class CPacket_C2S_SET_OFF_SKILL_REQ; }
namespace nUserSession { class CPacket_C2S_SET_OM_INSTANT_KEY_VALUE_REQ; }
namespace nUserSession { class CPacket_C2S_SET_ONLINE_STATUS_REQ; }
namespace nUserSession { class CPacket_C2S_SET_PAWN_ABILITY_REQ; }
namespace nUserSession { class CPacket_C2S_SET_PAWN_PROFILE_COMMENT_REQ; }
namespace nUserSession { class CPacket_C2S_SET_PAWN_PROFILE_REQ; }
namespace nUserSession { class CPacket_C2S_SET_PAWN_SKILL_REQ; }
namespace nUserSession { class CPacket_C2S_SET_PRESET_ABILITY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_SET_PRESET_ABILITY_NAME_REQ; }
namespace nUserSession { class CPacket_C2S_SET_PRIORITY_QUEST_REQ; }
namespace nUserSession { class CPacket_C2S_SET_RAID_BOSS_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_SET_SHORTCUT_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_SET_SKILL_REQ; }
namespace nUserSession { class CPacket_C2S_SET_WORLD_INFO_REQ; }
namespace nUserSession { class CPacket_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ; }
namespace nUserSession { class CPacket_C2S_STAMP_BONUS_CHECK_REQ; }
namespace nUserSession { class CPacket_C2S_STAMP_BONUS_GET_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_STAMP_BONUS_RECIEVE_REQ; }
namespace nUserSession { class CPacket_C2S_START_ATTACH_ELEMENT_REQ; }
namespace nUserSession { class CPacket_C2S_START_CRAFT_REQ; }
namespace nUserSession { class CPacket_C2S_START_DETACH_ELEMENT_REQ; }
namespace nUserSession { class CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ; }
namespace nUserSession { class CPacket_C2S_START_EQUIP_GRADE_UP_REQ; }
namespace nUserSession { class CPacket_C2S_STAY_INN_REQ; }
namespace nUserSession { class CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ; }
namespace nUserSession { class CPacket_C2S_SUPPORT_POINT_GET_RATE_REQ; }
namespace nUserSession { class CPacket_C2S_SUPPORT_POINT_USE_REQ; }
namespace nUserSession { class CPacket_C2S_SYSTEM_MAIL_DELETE_REQ; }
namespace nUserSession { class CPacket_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_SYSTEM_MAIL_GET_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ; }
namespace nUserSession { class CPacket_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ; }
namespace nUserSession { class CPacket_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ; }
namespace nUserSession { class CPacket_C2S_SYSTEM_MAIL_GET_TEXT_REQ; }
namespace nUserSession { class CPacket_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_TRANING_ROOM_SET_ENEMY_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_EQUIP_PRESET_NAME_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_EQUIP_PRESET_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_EXP_MODE_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_LAST_BASE_NTC; }
namespace nUserSession { class CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_UPDATE_PAWN_SHARE_RANGE_REQ; }
namespace nUserSession { class CPacket_C2S_URL_GET_LIST_REQ; }
namespace nUserSession { class CPacket_C2S_USER_LIST_MAX_NUM_REQ; }
namespace nUserSession { class CPacket_C2S_USE_BAG_ITEM_REQ; }
namespace nUserSession { class CPacket_C2S_USE_JOB_ITEMS_REQ; }
namespace nUserSession { class CPacket_C2S_WARP_END_NTC; }
namespace nUserSession { class CPacket_C2S_WARP_REQ; }
namespace nUserSession { class CPacket_C2S_WEATHER_FORECAST_GET_REQ; }

// Type aliases from DWARF
using CArisenProfile = CDataArisenProfile;
using CCharacterSearchParam = CDataCharacterSearchParam;
using CClanScoutEntryParam = CDataClanScoutEntryParam;
using CClanSearchParam = CDataClanSearchParam;
using CClanUserParam = CDataClanUserParam;
using CCommunityCharacterBaseInfo = CDataCommunityCharacterBaseInfo;
using CContextSetBase = CDataContextSetBase;
using CContextSetInfo = CDataContextSetInfo;
using CEditInfo = CDataEditInfo;
using CEntryBoardItemSearchParameter = CDataEntryBoardItemSearchParameter;
using CEntryItemParam = CDataEntryItemParam;
using CMatchingProfile = CDataMatchingProfile;
using COmData = CDataOmData;
using CPartySearchParameter = CDataPartySearchParameter;
using CPawnInfo = CDataPawnInfo;
using CPawnSearchParameter = CDataPawnSearchParameter;
using CQuickPartyMatching = CDataQuickPartyMatching;
using CRaidBossUploadInfo = CDataRaidBossUploadInfo;
using CStageLayoutID = CDataStageLayoutID;
using CWorldInfo = CDataWorldInfo;
using __uint64_t = long unsigned int;
using b8 = bool;
using f32 = float;
using f64 = double;
using s32 = int;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

namespace nUserSession {
    class CPacket_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ
    {
    public:
        CPacket_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ
    {
    public:
        CPacket_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ
    {
    public:
        CPacket_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ
    {
    public:
        CPacket_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ
    {
    public:
        CPacket_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataAchieveRewardCommon>& in_RewardList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataAchieveRewardCommon>& RewardList() const;
        MtTypedArray<CDataAchieveRewardCommon>& RewardList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataAchieveRewardCommon> m_RewardList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ACTIVATE_JOB_ORDER_REQ
    {
    public:
        CPacket_C2S_ACTIVATE_JOB_ORDER_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_JobID, u8 in_RewardType, u32 in_RewardNo, u8 in_RewardLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(252)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_JobID) != 0) {
                            if (::nPacket::Write(*pPacket, in_RewardType) != 0) {
                                if (::nPacket::Write(*pPacket, in_RewardNo) != 0) {
                                    if (::nPacket::Write(*pPacket, in_RewardLv) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 JobID() const;
        u8 RewardType() const;
        u32 RewardNo() const;
        u8 RewardLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJobID;  // offset: 0x2
        u8 m_ucRewardType;  // offset: 0x3
        u32 m_unRewardNo;  // offset: 0x4
        u8 m_ucRewardLv;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ADD_BLACK_LIST_REQ
    {
    public:
        CPacket_C2S_ADD_BLACK_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const CCommunityCharacterBaseInfo& in_CharacterInfo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CCommunityCharacterBaseInfo& CharacterInfo() const;
        CCommunityCharacterBaseInfo& CharacterInfo();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CCommunityCharacterBaseInfo m_CharacterInfo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x38
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_APPLY_FRIEND_REQ
    {
    public:
        CPacket_C2S_APPLY_FRIEND_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_APPROVE_FRIEND_REQ
    {
    public:
        CPacket_C2S_APPROVE_FRIEND_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID, u8 in_IsApproved);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        u8 IsApproved() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        u8 m_ucIsApproved;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_AREA_CHANGE_REQ
    {
    public:
        CPacket_C2S_AREA_CHANGE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_StageId, u32 in_JumpType);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 StageId() const;
        u32 JumpType() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unStageId;  // offset: 0x4
        u32 m_unJumpType;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_AREA_RANK_UP_REQ
    {
    public:
        CPacket_C2S_AREA_RANK_UP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_AREA_WARP_REQ
    {
    public:
        CPacket_C2S_AREA_WARP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CurrentAreaID, u32 in_WarpPointID, u32 in_Price) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(168)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CurrentAreaID) != 0) {
                            if (::nPacket::Write(*pPacket, in_WarpPointID) != 0) {
                                if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CurrentAreaID() const;
        u32 WarpPointID() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCurrentAreaID;  // offset: 0x4
        u32 m_unWarpPointID;  // offset: 0x8
        u32 m_unPrice;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_CANCEL_REQ
    {
    public:
        CPacket_C2S_BAZAAR_CANCEL_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_BazaarId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 BazaarId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullBazaarId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_EXHIBIT_REQ
    {
    public:
        CPacket_C2S_BAZAAR_EXHIBIT_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_StorageType, const char* in_strItemUID, u32 in_Num, u32 in_Price, u8 in_Flag) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(433)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_StorageType) != 0) {
                            if (::nPacket::Write(*pPacket, in_strItemUID) != 0) {
                                if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                    if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                        if (::nPacket::Write(*pPacket, in_Flag) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 StorageType() const;
        const char* ItemUID() const;
        u32 Num() const;
        u32 Price() const;
        u8 Flag() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucStorageType;  // offset: 0x2
        MtString m_wstrItemUID;  // offset: 0x8
        u32 m_unNum;  // offset: 0x10
        u32 m_unPrice;  // offset: 0x14
        u8 m_ucFlag;  // offset: 0x18
        bool m_bIsReceived;  // offset: 0x19
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_GET_CHARACTER_LIST_REQ
    {
    public:
        CPacket_C2S_BAZAAR_GET_CHARACTER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ
    {
    public:
        CPacket_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ
    {
    public:
        CPacket_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ItemId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ItemId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unItemId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_GET_ITEM_INFO_REQ
    {
    public:
        CPacket_C2S_BAZAAR_GET_ITEM_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ItemId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ItemId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unItemId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_ItemIdList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(430)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_ItemIdList.::MtArray::mLength;
                        if (in_ItemIdList.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_ItemIdList.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommonU32>& ItemIdList() const;
        MtTypedArray<CDataCommonU32>& ItemIdList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommonU32> m_ItemIdList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ
    {
    public:
        CPacket_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ItemId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ItemId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unItemId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_PROCEEDS_REQ
    {
    public:
        CPacket_C2S_BAZAAR_PROCEEDS_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_BazaarId, u32 in_ItemId, u16 in_Sequence, const MtTypedArray<CDataItemStorageIndicateNum>& in_ItemStorageIndicateNum) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(436)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_BazaarId) == 0) {
                            b3_11 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_ItemId) == 0) {
                                b3_11 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_Sequence) == 0) {
                                    b3_11 = 0;
                                } else {
                                    u32 v0_11 = in_ItemStorageIndicateNum.::MtArray::mLength;
                                    if (in_ItemStorageIndicateNum.::MtArray::mBufsiz < v0_11) {
                                        b3_11 = 0;
                                    } else {
                                        int t0 = ::nPacket::Write(*pPacket, v0_11);
                                        if (t0 > 0) {
                                            if (v0_11 != 0) {
                                                for (unsigned int i0_3 = 0;;) {
                                                    MtObject* t1 = in_ItemStorageIndicateNum.::MtArray::mpArray[i0_3];
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataItemStorageIndicateNum*>(t1)->m_unItemNum) != 0) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataItemStorageIndicateNum*>(t1)->m_ucStorageType) != 0) {
                                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        }
                                                    }
                                                    if (v0_11 != (i0_3 + 1u)) {
                                                        i0_3 = i0_3 + 1u;
                                                    } else {
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                        if (t0 == 0) {
                                            b3_11 = 0;
                                        } else {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            b3_11 = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 BazaarId() const;
        u32 ItemId() const;
        u16 Sequence() const;
        const MtTypedArray<CDataItemStorageIndicateNum>& ItemStorageIndicateNum() const;
        MtTypedArray<CDataItemStorageIndicateNum>& ItemStorageIndicateNum();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullBazaarId;  // offset: 0x8
        u32 m_unItemId;  // offset: 0x10
        u16 m_usSequence;  // offset: 0x14
        MtTypedArray<CDataItemStorageIndicateNum> m_ItemStorageIndicateNum;  // offset: 0x18
        bool m_bIsReceived;  // offset: 0x38
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ
    {
    public:
        CPacket_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BAZAAR_RE_EXHIBIT_REQ
    {
    public:
        CPacket_C2S_BAZAAR_RE_EXHIBIT_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_BazaarId, u32 in_Price);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 BazaarId() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullBazaarId;  // offset: 0x8
        u32 m_unPrice;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BOX_GACHA_BUY_REQ
    {
    public:
        CPacket_C2S_BOX_GACHA_BUY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Id, u32 in_DrawId, u32 in_SettlementId, u32 in_Price) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(545)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Id) != 0) {
                            if (::nPacket::Write(*pPacket, in_DrawId) != 0) {
                                if (::nPacket::Write(*pPacket, in_SettlementId) != 0) {
                                    if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Id() const;
        u32 DrawId() const;
        u32 SettlementId() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unId;  // offset: 0x4
        u32 m_unDrawId;  // offset: 0x8
        u32 m_unSettlementId;  // offset: 0xc
        u32 m_unPrice;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BOX_GACHA_DRAW_INFO_REQ
    {
    public:
        CPacket_C2S_BOX_GACHA_DRAW_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Id);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Id() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BOX_GACHA_LIST_REQ
    {
    public:
        CPacket_C2S_BOX_GACHA_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BOX_GACHA_RESET_REQ
    {
    public:
        CPacket_C2S_BOX_GACHA_RESET_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Id);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Id() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BUY_AREA_QUEST_HINT_REQ
    {
    public:
        CPacket_C2S_BUY_AREA_QUEST_HINT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID, u32 in_QuestScheduleID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        u32 QuestScheduleID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        u32 m_unQuestScheduleID;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_BUY_SHOP_GOODS_REQ
    {
    public:
        CPacket_C2S_BUY_SHOP_GOODS_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_GoodsIndex, u32 in_Num, u8 in_StorageType, u32 in_Price) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(228)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_GoodsIndex) != 0) {
                            if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                if (::nPacket::Write(*pPacket, in_StorageType) != 0) {
                                    if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 GoodsIndex() const;
        u32 Num() const;
        u8 StorageType() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unGoodsIndex;  // offset: 0x4
        u32 m_unNum;  // offset: 0x8
        u8 m_ucStorageType;  // offset: 0xc
        u32 m_unPrice;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CANCEL_CRAFT_REQ
    {
    public:
        CPacket_C2S_CANCEL_CRAFT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CraftMainPawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CraftMainPawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCraftMainPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CANCEL_FRIEND_APPLICATION_REQ
    {
    public:
        CPacket_C2S_CANCEL_FRIEND_APPLICATION_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CANCEL_PRIORITY_QUEST_REQ
    {
    public:
        CPacket_C2S_CANCEL_PRIORITY_QUEST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_CAP_TO_GP_REQ
    {
    public:
        CPacket_C2S_CHANGE_CAP_TO_GP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ChangeListID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ChangeListID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unChangeListID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ
    {
    public:
        CPacket_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataChangeEquipJobItem>& in_ChangeCharacterEquipJobItemList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataChangeEquipJobItem>& ChangeCharacterEquipJobItemList() const;
        MtTypedArray<CDataChangeEquipJobItem>& ChangeCharacterEquipJobItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataChangeEquipJobItem> m_ChangeCharacterEquipJobItemList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_CHARACTER_EQUIP_REQ
    {
    public:
        CPacket_C2S_CHANGE_CHARACTER_EQUIP_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& ChangeCharacterEquipList() const;
        MtTypedArray<CDataC2SChangeCharacterEquipInfo>& ChangeCharacterEquipList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataC2SChangeCharacterEquipInfo> m_ChangeCharacterEquipList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ
    {
    public:
        CPacket_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& ChangeCharacterEquipList() const;
        MtTypedArray<CDataC2SChangeCharacterEquipInfo>& ChangeCharacterEquipList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataC2SChangeCharacterEquipInfo> m_ChangeCharacterEquipList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_JOB_REQ
    {
    public:
        CPacket_C2S_CHANGE_JOB_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_JobID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 JobID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJobID;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ
    {
    public:
        CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataChangeEquipJobItem>& in_ChangeCharacterEquipJobItemList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(314)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_PawnID) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_ChangeCharacterEquipJobItemList.::MtArray::mLength;
                            if (in_ChangeCharacterEquipJobItemList.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            MtObject* t1 = in_ChangeCharacterEquipJobItemList.::MtArray::mpArray[i0_10];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataChangeEquipJobItem*>(t1)->m_wstrEquipJobItemUID) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataChangeEquipJobItem*>(t1)->m_ucEquipSlotNo) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                }
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        const MtTypedArray<CDataChangeEquipJobItem>& ChangeCharacterEquipJobItemList() const;
        MtTypedArray<CDataChangeEquipJobItem>& ChangeCharacterEquipJobItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        MtTypedArray<CDataChangeEquipJobItem> m_ChangeCharacterEquipJobItemList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_PAWN_EQUIP_REQ
    {
    public:
        CPacket_C2S_CHANGE_PAWN_EQUIP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& ChangeCharacterEquipList() const;
        MtTypedArray<CDataC2SChangeCharacterEquipInfo>& ChangeCharacterEquipList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        MtTypedArray<CDataC2SChangeCharacterEquipInfo> m_ChangeCharacterEquipList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_PAWN_JOB_REQ
    {
    public:
        CPacket_C2S_CHANGE_PAWN_JOB_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_JobID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 JobID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucJobID;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ
    {
    public:
        CPacket_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& ChangeCharacterEquipList() const;
        MtTypedArray<CDataC2SChangeCharacterEquipInfo>& ChangeCharacterEquipList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        MtTypedArray<CDataC2SChangeCharacterEquipInfo> m_ChangeCharacterEquipList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARACTER_DEAD_NOTICE
    {
    public:
        CPacket_C2S_CHARACTER_DEAD_NOTICE();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARACTER_DOWN_CANCEL_NOTICE
    {
    public:
        CPacket_C2S_CHARACTER_DOWN_CANCEL_NOTICE();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARACTER_DOWN_NOTICE
    {
    public:
        CPacket_C2S_CHARACTER_DOWN_NOTICE();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARACTER_GOLDEN_REVIVE_REQ
    {
    public:
        CPacket_C2S_CHARACTER_GOLDEN_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_HpMax);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 HpMax() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unHpMax;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARACTER_PENALTY_REVIVE_REQ
    {
    public:
        CPacket_C2S_CHARACTER_PENALTY_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_HpMax);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 HpMax() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unHpMax;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARACTER_POINT_REVIVE_REQ
    {
    public:
        CPacket_C2S_CHARACTER_POINT_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_HpMax);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 HpMax() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unHpMax;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARACTER_SEARCH_REQ
    {
    public:
        CPacket_C2S_CHARACTER_SEARCH_REQ();
        s32 WritePacket(CPacket* pPacket, const CCharacterSearchParam& in_SearchParam);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CCharacterSearchParam& SearchParam() const;
        CCharacterSearchParam& SearchParam();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CCharacterSearchParam m_SearchParam;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x20
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARACTER_START_BAD_STATUS_NOTICE
    {
    public:
        CPacket_C2S_CHARACTER_START_BAD_STATUS_NOTICE();
        s32 WritePacket(CPacket* pPacket, u32 in_StatusID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 StatusID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unStatusID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHARGE_REVIVE_POINT_REQ
    {
    public:
        CPacket_C2S_CHARGE_REVIVE_POINT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CHECK_QUEST_DISTRIBUTION_REQ
    {
    public:
        CPacket_C2S_CHECK_QUEST_DISTRIBUTION_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_APPROVE_JOIN_REQ
    {
    public:
        CPacket_C2S_CLAN_APPROVE_JOIN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_RequestID, b8 in_IsApprove);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 RequestID() const;
        b8 IsApprove() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unRequestID;  // offset: 0x4
        b8 m_bIsApprove;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_BASE_GET_INFO_REQ
    {
    public:
        CPacket_C2S_CLAN_BASE_GET_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_BASE_RELEASE_REQ
    {
    public:
        CPacket_C2S_CLAN_BASE_RELEASE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_CANCEL_JOIN_REQ
    {
    public:
        CPacket_C2S_CLAN_CANCEL_JOIN_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_CONCIERGE_GET_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_CONCIERGE_GET_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_CONCIERGE_UPDATE_REQ
    {
    public:
        CPacket_C2S_CLAN_CONCIERGE_UPDATE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_NpcId, u32 in_Price);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 NpcId() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unNpcId;  // offset: 0x4
        u32 m_unPrice;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_CREATE_REQ
    {
    public:
        CPacket_C2S_CLAN_CREATE_REQ();
        s32 WritePacket(CPacket* pPacket, const CClanUserParam& in_CreateParam);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CClanUserParam& CreateParam() const;
        CClanUserParam& CreateParam();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CClanUserParam m_CreateParam;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x50
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_EXPEL_MEMBER_REQ
    {
    public:
        CPacket_C2S_CLAN_EXPEL_MEMBER_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_GET_HISTORY_REQ
    {
    public:
        CPacket_C2S_CLAN_GET_HISTORY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_GET_INFO_REQ
    {
    public:
        CPacket_C2S_CLAN_GET_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ClanID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ClanID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unClanID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_GET_MEMBER_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_GET_MEMBER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ClanID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ClanID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unClanID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_GET_MEMBER_NUM_REQ
    {
    public:
        CPacket_C2S_CLAN_GET_MEMBER_NUM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ClanID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ClanID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unClanID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_GET_MY_INFO_REQ
    {
    public:
        CPacket_C2S_CLAN_GET_MY_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_GET_MY_MEMBER_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_GET_MY_MEMBER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_INVITE_ACCEPT_REQ
    {
    public:
        CPacket_C2S_CLAN_INVITE_ACCEPT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ClanId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ClanId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unClanId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_INVITE_REQ
    {
    public:
        CPacket_C2S_CLAN_INVITE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_LEAVE_MEMBER_REQ
    {
    public:
        CPacket_C2S_CLAN_LEAVE_MEMBER_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_NEGOTIATE_MASTER_REQ
    {
    public:
        CPacket_C2S_CLAN_NEGOTIATE_MASTER_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_PARTNER_PAWN_DATA_GET_REQ
    {
    public:
        CPacket_C2S_CLAN_PARTNER_PAWN_DATA_GET_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ
    {
    public:
        CPacket_C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_REGISTER_JOIN_REQ
    {
    public:
        CPacket_C2S_CLAN_REGISTER_JOIN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ClanID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ClanID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unClanID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_InviteID, b8 in_IsApprove);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 InviteID() const;
        b8 IsApprove() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unInviteID;  // offset: 0x4
        b8 m_bIsApprove;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_InviteID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 InviteID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unInviteID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ScoutEntryID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ScoutEntryID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unScoutEntryID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ();
        s32 WritePacket(CPacket* pPacket, const CClanScoutEntryParam& in_Param);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CClanScoutEntryParam& Param() const;
        CClanScoutEntryParam& Param();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CClanScoutEntryParam m_Param;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ
    {
    public:
        CPacket_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SEARCH_REQ
    {
    public:
        CPacket_C2S_CLAN_SEARCH_REQ();
        s32 WritePacket(CPacket* pPacket, const CClanSearchParam& in_SearchParam);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CClanSearchParam& SearchParam() const;
        CClanSearchParam& SearchParam();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CClanSearchParam m_SearchParam;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x38
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SETTING_UPDATE_REQ
    {
    public:
        CPacket_C2S_CLAN_SETTING_UPDATE_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_IsMemberNotice);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 IsMemberNotice() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bIsMemberNotice;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ
    {
    public:
        CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID, u32 in_Rank, u32 in_Permission) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(378)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Rank) != 0) {
                                if (::nPacket::Write(*pPacket, in_Permission) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        u32 Rank() const;
        u32 Permission() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        u32 m_unRank;  // offset: 0x8
        u32 m_unPermission;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ
    {
    public:
        CPacket_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_LineupId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 LineupId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unLineupId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ
    {
    public:
        CPacket_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_LineupId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 LineupId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unLineupId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLAN_UPDATE_REQ
    {
    public:
        CPacket_C2S_CLAN_UPDATE_REQ();
        s32 WritePacket(CPacket* pPacket, const CClanUserParam& in_CreateParam);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CClanUserParam& CreateParam() const;
        CClanUserParam& CreateParam();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CClanUserParam m_CreateParam;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x50
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CLIENT_CHALLENGE_REQ
    {
    public:
        CPacket_C2S_CLIENT_CHALLENGE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_CommonKeySrcSize, const u8(&in_CommonKeyEnc)[259], u8 in_PasswordSrcSize, u8 in_PasswordEncSize, const u8(&in_PasswordEnc)[62]) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(485)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CommonKeySrcSize) != 0) {
                            for (u32 t0 = 0; t0 < 259u; ++t0) {
                                if (::nPacket::Write(*pPacket, in_CommonKeyEnc[t0]) == 0) {
                                    return 0;
                                }
                            }
                            if (::nPacket::Write(*pPacket, in_PasswordSrcSize) != 0) {
                                if (::nPacket::Write(*pPacket, in_PasswordEncSize) != 0) {
                                    for (u32 t1 = 0; t1 < 62u; ++t1) {
                                        if (::nPacket::Write(*pPacket, in_PasswordEnc[t1]) == 0) {
                                            return 0;
                                        }
                                    }
                                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 CommonKeySrcSize() const;
        auto CommonKeyEnc() -> u8(&)[259];
        u8 PasswordSrcSize() const;
        u8 PasswordEncSize() const;
        auto PasswordEnc() -> u8(&)[62];
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucCommonKeySrcSize;  // offset: 0x2
        u8 m_ucCommonKeyEnc[259];  // offset: 0x3
        u8 m_ucPasswordSrcSize;  // offset: 0x106
        u8 m_ucPasswordEncSize;  // offset: 0x107
        u8 m_ucPasswordEnc[62];  // offset: 0x108
        bool m_bIsReceived;  // offset: 0x146
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_COG_GET_ID_REQ
    {
    public:
        CPacket_C2S_COG_GET_ID_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_COG_GET_SESSION_KEY_REQ
    {
    public:
        CPacket_C2S_COG_GET_SESSION_KEY_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_Update);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 Update() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bUpdate;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_COG_LOGIN_SKIP_DISABLE_REQ
    {
    public:
        CPacket_C2S_COG_LOGIN_SKIP_DISABLE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_COG_LOGIN_SKIP_FLAG_REQ
    {
    public:
        CPacket_C2S_COG_LOGIN_SKIP_FLAG_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ
    {
    public:
        CPacket_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Type);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Type() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unType;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CONSUME_STORAGE_ITEM_REQ
    {
    public:
        CPacket_C2S_CONSUME_STORAGE_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataStorageItemUIDList>& in_ConsumeItemList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataStorageItemUIDList>& ConsumeItemList() const;
        MtTypedArray<CDataStorageItemUIDList>& ConsumeItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataStorageItemUIDList> m_ConsumeItemList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ
    {
    public:
        CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_CraftType, u32 in_RecipeId, u32 in_ItemId, u32 in_PawnId, const MtTypedArray<CDataCommonU32>& in_AssistPawnIds, u32 in_CreateCount) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(553)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_CraftType) == 0) {
                            b3_11 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_RecipeId) == 0) {
                                b3_11 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_ItemId) == 0) {
                                    b3_11 = 0;
                                } else {
                                    if (::nPacket::Write(*pPacket, in_PawnId) == 0) {
                                        b3_11 = 0;
                                    } else {
                                        u32 v0_10 = in_AssistPawnIds.::MtArray::mLength;
                                        if (in_AssistPawnIds.::MtArray::mBufsiz < v0_10) {
                                            b3_11 = 0;
                                        } else {
                                            int t0 = ::nPacket::Write(*pPacket, v0_10);
                                            if (t0 > 0) {
                                                if (v0_10 != 0) {
                                                    for (unsigned int i0_9 = 0;;) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_AssistPawnIds.::MtArray::mpArray[i0_9])->m_unvalue) != 0) {
                                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        }
                                                        if (v0_10 != (i0_9 + 1u)) {
                                                            i0_9 = i0_9 + 1u;
                                                        } else {
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                            if (t0 == 0) {
                                                b3_11 = 0;
                                            } else {
                                                if (::nPacket::Write(*pPacket, in_CreateCount) == 0) {
                                                    b3_11 = 0;
                                                } else {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                    b3_11 = 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 CraftType() const;
        u32 RecipeId() const;
        u32 ItemId() const;
        u32 PawnId() const;
        const MtTypedArray<CDataCommonU32>& AssistPawnIds() const;
        MtTypedArray<CDataCommonU32>& AssistPawnIds();
        u32 CreateCount() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucCraftType;  // offset: 0x2
        u32 m_unRecipeId;  // offset: 0x4
        u32 m_unItemId;  // offset: 0x8
        u32 m_unPawnId;  // offset: 0xc
        MtTypedArray<CDataCommonU32> m_AssistPawnIds;  // offset: 0x10
        u32 m_unCreateCount;  // offset: 0x30
        bool m_bIsReceived;  // offset: 0x34
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CRAFT_SKILL_UP_REQ
    {
    public:
        CPacket_C2S_CRAFT_SKILL_UP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_SkillType, u32 in_SkillLevel) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(351)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_SkillType) != 0) {
                                if (::nPacket::Write(*pPacket, in_SkillLevel) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u32 SkillType() const;
        u32 SkillLevel() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u32 m_unSkillType;  // offset: 0x8
        u32 m_unSkillLevel;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CRAFT_TIME_SAVE_REQ
    {
    public:
        CPacket_C2S_CRAFT_TIME_SAVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_ID, u8 in_Num, b8 in_IsInit) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(516)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_ID) != 0) {
                                if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                    if (::nPacket::Write(*pPacket, in_IsInit) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 ID() const;
        u8 Num() const;
        b8 IsInit() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucID;  // offset: 0x8
        u8 m_ucNum;  // offset: 0x9
        b8 m_bIsInit;  // offset: 0xa
        bool m_bIsReceived;  // offset: 0xb
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CREATE_MYPAWN_REQ
    {
    public:
        CPacket_C2S_CREATE_MYPAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo, const CPawnInfo& in_PawnInfo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        const CPawnInfo& PawnInfo() const;
        CPawnInfo& PawnInfo();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        CPawnInfo m_PawnInfo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x238
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CYCLE_CONTENTS_PLAY_END_REQ
    {
    public:
        CPacket_C2S_CYCLE_CONTENTS_PLAY_END_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_CYCLE_CONTENTS_PLAY_START_REQ
    {
    public:
        CPacket_C2S_CYCLE_CONTENTS_PLAY_START_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CycleContentsScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCycleContentsScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_ADD_JOB_ORDER_PROGRESS_REQ
    {
    public:
        CPacket_C2S_DEBUG_ADD_JOB_ORDER_PROGRESS_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_JobID, u8 in_Type, u32 in_ID, u32 in_Rank, u32 in_Num);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 JobID() const;
        u8 Type() const;
        u32 ID() const;
        u32 Rank() const;
        u32 Num() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJobID;  // offset: 0x2
        u8 m_ucType;  // offset: 0x3
        u32 m_unID;  // offset: 0x4
        u32 m_unRank;  // offset: 0x8
        u32 m_unNum;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_REQ
    {
    public:
        CPacket_C2S_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId, s32 in_Point);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CycleContentsScheduleId() const;
        s32 Point() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCycleContentsScheduleId;  // offset: 0x4
        s32 m_nPoint;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_ENEMY_SET_PRESET_FIX_REQ
    {
    public:
        CPacket_C2S_DEBUG_ENEMY_SET_PRESET_FIX_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataDebugEnemySetPresetReq>& in_DebugEnemySetPresetReqList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataDebugEnemySetPresetReq>& DebugEnemySetPresetReqList() const;
        MtTypedArray<CDataDebugEnemySetPresetReq>& DebugEnemySetPresetReqList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataDebugEnemySetPresetReq> m_DebugEnemySetPresetReqList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_GET_QUEST_FLAG_REQ
    {
    public:
        CPacket_C2S_DEBUG_GET_QUEST_FLAG_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_GET_QUEST_LAYOUT_FLAG_REQ
    {
    public:
        CPacket_C2S_DEBUG_GET_QUEST_LAYOUT_FLAG_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_MAIN_QUEST_JUMP_REQ
    {
    public:
        CPacket_C2S_DEBUG_MAIN_QUEST_JUMP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_PROB_DROP_CANCEL_SET
    {
    public:
        CPacket_C2S_DEBUG_PROB_DROP_CANCEL_SET();
        s32 WritePacket(CPacket* pPacket, b8 in_value);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 value() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bvalue;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ
    {
    public:
        CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ProgressCharacterId, u32 in_QuestScheduleId, u16 in_ProcessNo) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(331)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_ProgressCharacterId) != 0) {
                            if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                                if (::nPacket::Write(*pPacket, in_ProcessNo) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ProgressCharacterId() const;
        u32 QuestScheduleId() const;
        u16 ProcessNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unProgressCharacterId;  // offset: 0x4
        u32 m_unQuestScheduleId;  // offset: 0x8
        u16 m_usProcessNo;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0xe
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_QUEST_LAYOUT_FLAG_SET
    {
    public:
        CPacket_C2S_DEBUG_QUEST_LAYOUT_FLAG_SET();
        s32 WritePacket(CPacket* pPacket, u32 in_FlagNo, b8 in_value);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 FlagNo() const;
        b8 value() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unFlagNo;  // offset: 0x4
        b8 m_bvalue;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_QUEST_RESET_ALL_REQ
    {
    public:
        CPacket_C2S_DEBUG_QUEST_RESET_ALL_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_QuestType);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 QuestType() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucQuestType;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_QUEST_RESET_REQ
    {
    public:
        CPacket_C2S_DEBUG_QUEST_RESET_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DEBUG_SET_QUEST_FLAG_REQ
    {
    public:
        CPacket_C2S_DEBUG_SET_QUEST_FLAG_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_FlagNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 FlagNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unFlagNo;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DECIDE_CHARACTER_ID_REQ
    {
    public:
        CPacket_C2S_DECIDE_CHARACTER_ID_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DECIDE_DELIVERY_ITEM_REQ
    {
    public:
        CPacket_C2S_DECIDE_DELIVERY_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId, u16 in_ProcessNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        u16 ProcessNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        u16 m_usProcessNo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xa
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DELETE_FAVORITE_PAWN_REQ
    {
    public:
        CPacket_C2S_DELETE_FAVORITE_PAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DELETE_MYPAWN_REQ
    {
    public:
        CPacket_C2S_DELETE_MYPAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo, b8 in_IsKeepEquip);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        b8 IsKeepEquip() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        b8 m_bIsKeepEquip;  // offset: 0x3
        bool m_bIsReceived;  // offset: 0x4
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DELIVER_ITEM_REQ
    {
    public:
        CPacket_C2S_DELIVER_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId, u16 in_ProcessNo, const MtTypedArray<CDataItemUIDList>& in_ItemUIDList) {
            s32 b3_12;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(328)) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_12 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_QuestScheduleId) == 0) {
                            b3_12 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_ProcessNo) == 0) {
                                b3_12 = 0;
                            } else {
                                u32 v0_3 = in_ItemUIDList.::MtArray::mLength;
                                if (in_ItemUIDList.::MtArray::mBufsiz < v0_3) {
                                    b3_12 = 0;
                                } else {
                                    int t0 = ::nPacket::Write(*pPacket, v0_3);
                                    if (t0 > 0) {
                                        if (v0_3 != 0) {
                                            for (unsigned int i0_11 = 0;;) {
                                                MtObject* t1 = in_ItemUIDList.::MtArray::mpArray[i0_11];
                                                if (::nPacket::Write(*pPacket, static_cast<CDataItemUIDList*>(t1)->m_wstrUID) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataItemUIDList*>(t1)->m_unNum) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                    }
                                                }
                                                if (v0_3 != (i0_11 + 1u)) {
                                                    i0_11 = i0_11 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t0 == 0) {
                                        b3_12 = 0;
                                    } else {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        b3_12 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_12;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        u16 ProcessNo() const;
        const MtTypedArray<CDataItemUIDList>& ItemUIDList() const;
        MtTypedArray<CDataItemUIDList>& ItemUIDList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        u16 m_usProcessNo;  // offset: 0x8
        MtTypedArray<CDataItemUIDList> m_ItemUIDList;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DLC_GET_BOUGHT_REQ
    {
    public:
        CPacket_C2S_DLC_GET_BOUGHT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DLC_GET_HISTORY_REQ
    {
    public:
        CPacket_C2S_DLC_GET_HISTORY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_DLC_USE_REQ
    {
    public:
        CPacket_C2S_DLC_USE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_UseDLCLineupID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 UseDLCLineupID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unUseDLCLineupID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ
    {
    public:
        CPacket_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_END_RETURN_PREPARE_NOTICE
    {
    public:
        CPacket_C2S_END_RETURN_PREPARE_NOTICE();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENEMY_BREAK_REGION_NTC
    {
    public:
        CPacket_C2S_ENEMY_BREAK_REGION_NTC();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_SetId, u32 in_RegionNo) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(143)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_SetId) != 0) {
                                        if (::nPacket::Write(*pPacket, in_RegionNo) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        u32 SetId() const;
        u32 RegionNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        u32 m_unSetId;  // offset: 0x20
        u32 m_unRegionNo;  // offset: 0x24
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE
    {
    public:
        CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(140)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x20
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE
    {
    public:
        CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(141)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x20
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENEMY_KILL_REQ
    {
    public:
        CPacket_C2S_ENEMY_KILL_REQ();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_SetId, u32 in_InnerId, f64 in_DropPosX, f32 in_DropPosY, f64 in_DropPosZ, b8 in_IsNoBattleReword, u32 in_RegionFlag) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(142)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_SetId) != 0) {
                                        if (::nPacket::Write(*pPacket, in_InnerId) != 0) {
                                            if (::nPacket::Write(*pPacket, in_DropPosX) != 0) {
                                                if (::nPacket::Write(*pPacket, in_DropPosY) != 0) {
                                                    if (::nPacket::Write(*pPacket, in_DropPosZ) != 0) {
                                                        if (::nPacket::Write(*pPacket, in_IsNoBattleReword) != 0) {
                                                            if (::nPacket::Write(*pPacket, in_RegionFlag) != 0) {
                                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                                return 1;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        u32 SetId() const;
        u32 InnerId() const;
        f64 DropPosX() const;
        f32 DropPosY() const;
        f64 DropPosZ() const;
        b8 IsNoBattleReword() const;
        u32 RegionFlag() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        u32 m_unSetId;  // offset: 0x20
        u32 m_unInnerId;  // offset: 0x24
        f64 m_dDropPosX;  // offset: 0x28
        f32 m_fDropPosY;  // offset: 0x30
        f64 m_dDropPosZ;  // offset: 0x38
        b8 m_bIsNoBattleReword;  // offset: 0x40
        u32 m_unRegionFlag;  // offset: 0x44
        bool m_bIsReceived;  // offset: 0x48
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_BoardID, const char* in_strPassword, const CEntryItemParam& in_Param) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(406)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_BoardID) != 0) {
                            if (::nPacket::Write(*pPacket, in_strPassword) != 0) {
                                if (::nPacket::Write(*pPacket, in_Param) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 BoardID() const;
        const char* Password() const;
        const CEntryItemParam& Param() const;
        CEntryItemParam& Param();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullBoardID;  // offset: 0x8
        MtString m_wstrPassword;  // offset: 0x10
        CEntryItemParam m_Param;  // offset: 0x18
        bool m_bIsReceived;  // offset: 0x60
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_BoardID, u32 in_EntryID, const char* in_strPassword) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(408)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_BoardID) != 0) {
                            if (::nPacket::Write(*pPacket, in_EntryID) != 0) {
                                if (::nPacket::Write(*pPacket, in_strPassword) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 BoardID() const;
        u32 EntryID() const;
        const char* Password() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullBoardID;  // offset: 0x8
        u32 m_unEntryID;  // offset: 0x10
        MtString m_wstrPassword;  // offset: 0x18
        bool m_bIsReceived;  // offset: 0x20
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strPassword, const CEntryItemParam& in_Param);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* Password() const;
        const CEntryItemParam& Param() const;
        CEntryItemParam& Param();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrPassword;  // offset: 0x8
        CEntryItemParam m_Param;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x58
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_INFO_LOCK_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_INFO_LOCK_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_IsNotice);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 IsNotice() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bIsNotice;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_INFO_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_BoardID, u32 in_EntryID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 BoardID() const;
        u32 EntryID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullBoardID;  // offset: 0x8
        u32 m_unEntryID;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIds) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(417)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_CharacterIds.::MtArray::mLength;
                        if (in_CharacterIds.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIds.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommonU32>& CharacterIds() const;
        MtTypedArray<CDataCommonU32>& CharacterIds();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommonU32> m_CharacterIds;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_ID, u32 in_Offset, u32 in_Num, const CEntryBoardItemSearchParameter& in_SearchParam) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(405)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_ID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Offset) != 0) {
                                if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                    if (::nPacket::Write(*pPacket, in_SearchParam) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 ID() const;
        u32 Offset() const;
        u32 Num() const;
        const CEntryBoardItemSearchParameter& SearchParam() const;
        CEntryBoardItemSearchParameter& SearchParam();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullID;  // offset: 0x8
        u32 m_unOffset;  // offset: 0x10
        u32 m_unNum;  // offset: 0x14
        CEntryBoardItemSearchParameter m_SearchParam;  // offset: 0x18
        bool m_bIsReceived;  // offset: 0x70
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_READY_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_READY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ
    {
    public:
        CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_BoardID, const char* in_strPassword, const CEntryItemParam& in_Param) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(407)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_BoardID) != 0) {
                            if (::nPacket::Write(*pPacket, in_strPassword) != 0) {
                                if (::nPacket::Write(*pPacket, in_Param) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 BoardID() const;
        const char* Password() const;
        const CEntryItemParam& Param() const;
        CEntryItemParam& Param();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullBoardID;  // offset: 0x8
        MtString m_wstrPassword;  // offset: 0x10
        CEntryItemParam m_Param;  // offset: 0x18
        bool m_bIsReceived;  // offset: 0x60
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_EVENT_CODE_INPUT_REQ
    {
    public:
        CPacket_C2S_EVENT_CODE_INPUT_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strCode);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* Code() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrCode;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_EVENT_END_NTC
    {
    public:
        CPacket_C2S_EVENT_END_NTC();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_EVENT_START_NTC
    {
    public:
        CPacket_C2S_EVENT_START_NTC();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_EXCHANGE_DISPEL_ITEM_REQ
    {
    public:
        CPacket_C2S_EXCHANGE_DISPEL_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataGetDispelItem>& in_GetDispelItemList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataGetDispelItem>& GetDispelItemList() const;
        MtTypedArray<CDataGetDispelItem>& GetDispelItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataGetDispelItem> m_GetDispelItemList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ
    {
    public:
        CPacket_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ();
        s32 WritePacket(CPacket* pPacket, const COmData& in_Data);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const COmData& Data() const;
        COmData& Data();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        COmData m_Data;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x18
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_FAVORITE_WARP_REQ
    {
    public:
        CPacket_C2S_FAVORITE_WARP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_SlotNo, u32 in_AreaID, u32 in_Price);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 SlotNo() const;
        u32 AreaID() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unSlotNo;  // offset: 0x4
        u32 m_unAreaID;  // offset: 0x8
        u32 m_unPrice;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_FURNITURE_LAYOUT_REQ
    {
    public:
        CPacket_C2S_FURNITURE_LAYOUT_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataFurnitureLayoutData>& in_LayoutList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataFurnitureLayoutData>& LayoutList() const;
        MtTypedArray<CDataFurnitureLayoutData>& LayoutList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataFurnitureLayoutData> m_LayoutList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_FURNITURE_LIST_GET_REQ
    {
    public:
        CPacket_C2S_FURNITURE_LIST_GET_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GACHA_BUY_REQ
    {
    public:
        CPacket_C2S_GACHA_BUY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Id, u32 in_DrawGroupId, u32 in_SettlementId, u32 in_Price) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(459)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Id) != 0) {
                            if (::nPacket::Write(*pPacket, in_DrawGroupId) != 0) {
                                if (::nPacket::Write(*pPacket, in_SettlementId) != 0) {
                                    if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Id() const;
        u32 DrawGroupId() const;
        u32 SettlementId() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unId;  // offset: 0x4
        u32 m_unDrawGroupId;  // offset: 0x8
        u32 m_unSettlementId;  // offset: 0xc
        u32 m_unPrice;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GACHA_LIST_REQ
    {
    public:
        CPacket_C2S_GACHA_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GAME_TIME_GET_BASEINFO_REQ
    {
    public:
        CPacket_C2S_GAME_TIME_GET_BASEINFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ABILITY_COST_REQ
    {
    public:
        CPacket_C2S_GET_ABILITY_COST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ACQUIRABLE_NORMAL_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_ACQUIRABLE_NORMAL_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_JobID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 JobID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJobID;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ALL_ORB_ELEMENT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_ALL_ORB_ELEMENT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_UnitType, u8 in_PageNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 UnitType() const;
        u8 PageNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucUnitType;  // offset: 0x2
        u8 m_ucPageNo;  // offset: 0x3
        bool m_bIsReceived;  // offset: 0x4
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_BASE_INFO_LIST_REQ
    {
    public:
        CPacket_C2S_GET_AREA_BASE_INFO_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_BONUS_LIST_REQ
    {
    public:
        CPacket_C2S_GET_AREA_BONUS_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_INFO_LIST_REQ
    {
    public:
        CPacket_C2S_GET_AREA_INFO_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_MASTER_INFO_REQ
    {
    public:
        CPacket_C2S_GET_AREA_MASTER_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_POINT_DEBUG_REQ
    {
    public:
        CPacket_C2S_GET_AREA_POINT_DEBUG_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID, u32 in_Point);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        u32 Point() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        u32 m_unPoint;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_QUEST_HINT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_AREA_QUEST_HINT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_RELEASE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_AREA_RELEASE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_SUPPLY_INFO_REQ
    {
    public:
        CPacket_C2S_GET_AREA_SUPPLY_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_SUPPLY_REQ
    {
    public:
        CPacket_C2S_GET_AREA_SUPPLY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID, u8 in_StorageType, const MtTypedArray<CDataSelectItemInfo>& in_SelectItemInfoList) {
            s32 b3_12;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(241)) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_12 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_AreaID) == 0) {
                            b3_12 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_StorageType) == 0) {
                                b3_12 = 0;
                            } else {
                                u32 v0_3 = in_SelectItemInfoList.::MtArray::mLength;
                                if (in_SelectItemInfoList.::MtArray::mBufsiz < v0_3) {
                                    b3_12 = 0;
                                } else {
                                    int t0 = ::nPacket::Write(*pPacket, v0_3);
                                    if (t0 > 0) {
                                        if (v0_3 != 0) {
                                            for (unsigned int i0_11 = 0;;) {
                                                MtObject* t1 = in_SelectItemInfoList.::MtArray::mpArray[i0_11];
                                                if (::nPacket::Write(*pPacket, static_cast<CDataSelectItemInfo*>(t1)->m_unIndex) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataSelectItemInfo*>(t1)->m_ucNum) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                    }
                                                }
                                                if (v0_3 != (i0_11 + 1u)) {
                                                    i0_11 = i0_11 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t0 == 0) {
                                        b3_12 = 0;
                                    } else {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        b3_12 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_12;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        u8 StorageType() const;
        const MtTypedArray<CDataSelectItemInfo>& SelectItemInfoList() const;
        MtTypedArray<CDataSelectItemInfo>& SelectItemInfoList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        u8 m_ucStorageType;  // offset: 0x8
        MtTypedArray<CDataSelectItemInfo> m_SelectItemInfoList;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AREA_WARP_POINT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_AREA_WARP_POINT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CurrentAreaID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CurrentAreaID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCurrentAreaID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ
    {
    public:
        CPacket_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_BLACK_LIST_REQ
    {
    public:
        CPacket_C2S_GET_BLACK_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ
    {
    public:
        CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strfilteringContentId, const MtTypedArray<CDataCommonU32>& in_AchievementId) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(541)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_strfilteringContentId) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_AchievementId.::MtArray::mLength;
                            if (in_AchievementId.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_AchievementId.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* filteringContentId() const;
        const MtTypedArray<CDataCommonU32>& AchievementId() const;
        MtTypedArray<CDataCommonU32>& AchievementId();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrfilteringContentId;  // offset: 0x8
        MtTypedArray<CDataCommonU32> m_AchievementId;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CAP_REQ
    {
    public:
        CPacket_C2S_GET_CAP_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CHARACTER_EQUIP_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CHARACTER_EQUIP_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CHARACTER_PROFILE_REQ
    {
    public:
        CPacket_C2S_GET_CHARACTER_PROFILE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CHEAT_INFO_RES
    {
    public:
        CPacket_C2S_GET_CHEAT_INFO_RES();
        s32 WritePacket(CPacket* pPacket, s32 in_Result, const MtTypedArray<CDataCheatInfo>& in_Info);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        s32 Result() const;
        const MtTypedArray<CDataCheatInfo>& Info() const;
        MtTypedArray<CDataCheatInfo>& Info();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        s32 m_nResult;  // offset: 0x4
        MtTypedArray<CDataCheatInfo> m_Info;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_COMMUNICATION_SHORTCUT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_COMMUNICATION_SHORTCUT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Category, u32 in_Offset, s32 in_Num, const MtTypedArray<CDataCommonU32>& in_ItemList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(537)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_Category) == 0) {
                            b3_11 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_Offset) == 0) {
                                b3_11 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_Num) == 0) {
                                    b3_11 = 0;
                                } else {
                                    u32 v0_10 = in_ItemList.::MtArray::mLength;
                                    if (in_ItemList.::MtArray::mBufsiz < v0_10) {
                                        b3_11 = 0;
                                    } else {
                                        int t0 = ::nPacket::Write(*pPacket, v0_10);
                                        if (t0 > 0) {
                                            if (v0_10 != 0) {
                                                for (unsigned int i0_3 = 0;;) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_ItemList.::MtArray::mpArray[i0_3])->m_unvalue) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                    }
                                                    if (v0_10 != (i0_3 + 1u)) {
                                                        i0_3 = i0_3 + 1u;
                                                    } else {
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                        if (t0 == 0) {
                                            b3_11 = 0;
                                        } else {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            b3_11 = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Category() const;
        u32 Offset() const;
        s32 Num() const;
        const MtTypedArray<CDataCommonU32>& ItemList() const;
        MtTypedArray<CDataCommonU32>& ItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucCategory;  // offset: 0x2
        u32 m_unOffset;  // offset: 0x4
        s32 m_nNum;  // offset: 0x8
        MtTypedArray<CDataCommonU32> m_ItemList;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_PRODUCT_INFO_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_PRODUCT_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CraftMainPawnID, u8 in_DebugFlag);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CraftMainPawnID() const;
        u8 DebugFlag() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCraftMainPawnID;  // offset: 0x4
        u8 m_ucDebugFlag;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_PRODUCT_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_PRODUCT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CraftMainPawnID, u32 in_StorageType, u8 in_DebugFlag) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(345)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CraftMainPawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_StorageType) != 0) {
                                if (::nPacket::Write(*pPacket, in_DebugFlag) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CraftMainPawnID() const;
        u32 StorageType() const;
        u8 DebugFlag() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCraftMainPawnID;  // offset: 0x4
        u32 m_unStorageType;  // offset: 0x8
        u8 m_ucDebugFlag;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0xd
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_PROGRESS_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_PROGRESS_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Category, const MtTypedArray<CDataCommonU32>& in_ItemList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(536)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_Category) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_ItemList.::MtArray::mLength;
                            if (in_ItemList.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_ItemList.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Category() const;
        const MtTypedArray<CDataCommonU32>& ItemList() const;
        MtTypedArray<CDataCommonU32>& ItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucCategory;  // offset: 0x2
        MtTypedArray<CDataCommonU32> m_ItemList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_RECIPE_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_RECIPE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Category, u32 in_Offset, s32 in_Num) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(535)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Category) != 0) {
                            if (::nPacket::Write(*pPacket, in_Offset) != 0) {
                                if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Category() const;
        u32 Offset() const;
        s32 Num() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucCategory;  // offset: 0x2
        u32 m_unOffset;  // offset: 0x4
        s32 m_nNum;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CRAFT_SETTING_REQ
    {
    public:
        CPacket_C2S_GET_CRAFT_SETTING_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CURRENT_SET_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CURRENT_SET_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CURRENT_SET_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CURRENT_SET_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CycleContentsScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCycleContentsScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CycleContentsScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCycleContentsScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CycleContentsScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCycleContentsScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CycleContentsScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCycleContentsScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CYCLE_CONTENTS_REWARD_REQ
    {
    public:
        CPacket_C2S_GET_CYCLE_CONTENTS_REWARD_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CycleContentsScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCycleContentsScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CycleContentsScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCycleContentsScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_DISPEL_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_GET_DISPEL_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Category);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Category() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucCategory;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_DISPEL_ITEM_SETTING_REQ
    {
    public:
        CPacket_C2S_GET_DISPEL_ITEM_SETTING_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_DROP_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_GET_DROP_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_Id) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(148)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_Id) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        u32 Id() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        u32 m_unId;  // offset: 0x20
        bool m_bIsReceived;  // offset: 0x24
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_DROP_ITEM_REQ
    {
    public:
        CPacket_C2S_GET_DROP_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_Id, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
            s32 b3_12;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(149)) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_12 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) == 0) {
                            b3_12 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) == 0) {
                                b3_12 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) == 0) {
                                    b3_12 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_Id) == 0) {
                                        b3_12 = 0;
                                    } else {
                                        u32 v0_3 = in_GatheringItemGetRequestList.::MtArray::mLength;
                                        if (in_GatheringItemGetRequestList.::MtArray::mBufsiz < v0_3) {
                                            b3_12 = 0;
                                        } else {
                                            int t0 = ::nPacket::Write(*pPacket, v0_3);
                                            if (t0 > 0) {
                                                if (v0_3 != 0) {
                                                    for (unsigned int i0_11 = 0;;) {
                                                        MtObject* t1 = in_GatheringItemGetRequestList.::MtArray::mpArray[i0_11];
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulID) != 0) {
                                                            if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulNum) != 0) {
                                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                            }
                                                        }
                                                        if (v0_3 != (i0_11 + 1u)) {
                                                            i0_11 = i0_11 + 1u;
                                                        } else {
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                            if (t0 == 0) {
                                                b3_12 = 0;
                                            } else {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                b3_12 = 1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_12;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        u32 Id() const;
        const MtTypedArray<CDataGatheringItemGetRequest>& GatheringItemGetRequestList() const;
        MtTypedArray<CDataGatheringItemGetRequest>& GatheringItemGetRequestList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        u32 m_unId;  // offset: 0x20
        MtTypedArray<CDataGatheringItemGetRequest> m_GatheringItemGetRequestList;  // offset: 0x28
        bool m_bIsReceived;  // offset: 0x48
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_DROP_ITEM_SET_LIST_REQ
    {
    public:
        CPacket_C2S_GET_DROP_ITEM_SET_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x20
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_END_CONTENTS_GROUP_REQ
    {
    public:
        CPacket_C2S_GET_END_CONTENTS_GROUP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_GroupID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 GroupID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unGroupID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ENEMY_SET_LIST_REQ
    {
    public:
        CPacket_C2S_GET_ENEMY_SET_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u8 in_SubGroupId) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(139)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_SubGroupId) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        u8 SubGroupId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        u8 m_ucSubGroupId;  // offset: 0x20
        bool m_bIsReceived;  // offset: 0x21
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_EQUIP_PRESET_LIST_REQ
    {
    public:
        CPacket_C2S_GET_EQUIP_PRESET_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_FAVORITE_PAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_FAVORITE_PAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_FRIEND_LIST_REQ
    {
    public:
        CPacket_C2S_GET_FRIEND_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_GAME_SETTING_REQ
    {
    public:
        CPacket_C2S_GET_GAME_SETTING_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId, const char* in_strGatheringItemUID) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(145)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_PosId) != 0) {
                                        if (::nPacket::Write(*pPacket, in_strGatheringItemUID) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        u32 PosId() const;
        const char* GatheringItemUID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        u32 m_unPosId;  // offset: 0x20
        MtString m_wstrGatheringItemUID;  // offset: 0x28
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_GATHERING_ITEM_REQ
    {
    public:
        CPacket_C2S_GET_GATHERING_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
            s32 b3_12;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(146)) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_12 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) == 0) {
                            b3_12 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) == 0) {
                                b3_12 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) == 0) {
                                    b3_12 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_PosId) == 0) {
                                        b3_12 = 0;
                                    } else {
                                        u32 v0_3 = in_GatheringItemGetRequestList.::MtArray::mLength;
                                        if (in_GatheringItemGetRequestList.::MtArray::mBufsiz < v0_3) {
                                            b3_12 = 0;
                                        } else {
                                            int t0 = ::nPacket::Write(*pPacket, v0_3);
                                            if (t0 > 0) {
                                                if (v0_3 != 0) {
                                                    for (unsigned int i0_11 = 0;;) {
                                                        MtObject* t1 = in_GatheringItemGetRequestList.::MtArray::mpArray[i0_11];
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulID) != 0) {
                                                            if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulNum) != 0) {
                                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                            }
                                                        }
                                                        if (v0_3 != (i0_11 + 1u)) {
                                                            i0_11 = i0_11 + 1u;
                                                        } else {
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                            if (t0 == 0) {
                                                b3_12 = 0;
                                            } else {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                b3_12 = 1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_12;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        u32 PosId() const;
        const MtTypedArray<CDataGatheringItemGetRequest>& GatheringItemGetRequestList() const;
        MtTypedArray<CDataGatheringItemGetRequest>& GatheringItemGetRequestList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        u32 m_unPosId;  // offset: 0x20
        MtTypedArray<CDataGatheringItemGetRequest> m_GatheringItemGetRequestList;  // offset: 0x28
        bool m_bIsReceived;  // offset: 0x48
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_GP_DETAIL_REQ
    {
    public:
        CPacket_C2S_GET_GP_DETAIL_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_IsAll);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 IsAll() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bIsAll;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_GP_PERIOD_REQ
    {
    public:
        CPacket_C2S_GET_GP_PERIOD_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_GP_REQ
    {
    public:
        CPacket_C2S_GET_GP_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_INSTANT_KEY_VALUE_STR_REQ
    {
    public:
        CPacket_C2S_GET_INSTANT_KEY_VALUE_STR_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strKey);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* Key() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrKey;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_INSTANT_KEY_VALUE_UL_REQ
    {
    public:
        CPacket_C2S_GET_INSTANT_KEY_VALUE_UL_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Key);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Key() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unKey;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ITEM_SET_LIST_REQ
    {
    public:
        CPacket_C2S_GET_ITEM_SET_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(144)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x20
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ
    {
    public:
        CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_SortList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(506)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_SortList.::MtArray::mLength;
                        if (in_SortList.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_SortList.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommonU32>& SortList() const;
        MtTypedArray<CDataCommonU32>& SortList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommonU32> m_SortList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ
    {
    public:
        CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataGameItemStorage>& in_GameItemStorageList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(509)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_GameItemStorageList.::MtArray::mLength;
                        if (in_GameItemStorageList.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataGameItemStorage*>(in_GameItemStorageList.::MtArray::mpArray[i0_10])->m_ucStorageType) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataGameItemStorage>& GameItemStorageList() const;
        MtTypedArray<CDataGameItemStorage>& GameItemStorageList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataGameItemStorage> m_GameItemStorageList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_JOB_CHANGE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_JOB_CHANGE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ
    {
    public:
        CPacket_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_JobID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 JobID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJobID;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ
    {
    public:
        CPacket_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LEARNED_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_LEARNED_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LEARNED_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_LEARNED_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LEGEND_PAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_LEGEND_PAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LIGHT_QUEST_LIST_REQ
    {
    public:
        CPacket_C2S_GET_LIGHT_QUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_BaseID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 BaseID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unBaseID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LOGIN_ANNOUNCEMENT_REQ
    {
    public:
        CPacket_C2S_GET_LOGIN_ANNOUNCEMENT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LOST_PAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_LOST_PAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_LOT_QUEST_LIST_REQ
    {
    public:
        CPacket_C2S_GET_LOT_QUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_LotQuestType);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 LotQuestType() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unLotQuestType;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ
    {
    public:
        CPacket_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_MAIN_QUEST_LIST_REQ
    {
    public:
        CPacket_C2S_GET_MAIN_QUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_MATCHING_PROFILE_REQ
    {
    public:
        CPacket_C2S_GET_MATCHING_PROFILE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_MESSAGE_SET_REQ
    {
    public:
        CPacket_C2S_GET_MESSAGE_SET_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_MYPAWN_DATA_REQ
    {
    public:
        CPacket_C2S_GET_MYPAWN_DATA_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo, s32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        s32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        s32 m_nPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_MYPAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_MYPAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_MY_CHARACTER_PROFILE_REQ
    {
    public:
        CPacket_C2S_GET_MY_CHARACTER_PROFILE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_NORA_PAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_NORA_PAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ
    {
    public:
        CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ListNo, const MtTypedArray<CDataGetRewardBoxItem>& in_GetRewardBoxItemList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(327)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_ListNo) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_GetRewardBoxItemList.::MtArray::mLength;
                            if (in_GetRewardBoxItemList.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataGetRewardBoxItem*>(in_GetRewardBoxItemList.::MtArray::mpArray[i0_10])->m_wstrUID) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ListNo() const;
        const MtTypedArray<CDataGetRewardBoxItem>& GetRewardBoxItemList() const;
        MtTypedArray<CDataGetRewardBoxItem>& GetRewardBoxItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unListNo;  // offset: 0x4
        MtTypedArray<CDataGetRewardBoxItem> m_GetRewardBoxItemList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_REQ
    {
    public:
        CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ
    {
    public:
        CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_OFFICIAL_PAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_OFFICIAL_PAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ
    {
    public:
        CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_REQ
    {
    public:
        CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Key);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Key() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unKey;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ
    {
    public:
        CPacket_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PARTY_PAWN_DATA_REQ
    {
    public:
        CPacket_C2S_GET_PARTY_PAWN_DATA_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterId, u32 in_PawnId, b8 in_IsPawnProfile) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(53)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CharacterId) != 0) {
                            if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                                if (::nPacket::Write(*pPacket, in_IsPawnProfile) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterId() const;
        u32 PawnId() const;
        b8 IsPawnProfile() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterId;  // offset: 0x4
        u32 m_unPawnId;  // offset: 0x8
        b8 m_bIsPawnProfile;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0xd
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ
    {
    public:
        CPacket_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_ABILITY_COST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_ABILITY_COST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_EQUIP_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_EQUIP_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_HISTORY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_HISTORY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_SET_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_SET_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_SET_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_SET_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 Job() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucJob;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PAWN_TOTAL_SCORE_REQ
    {
    public:
        CPacket_C2S_GET_PAWN_TOTAL_SCORE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ
    {
    public:
        CPacket_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PLAY_POINT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PLAY_POINT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_POST_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_GET_POST_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PRESET_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_PRESET_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_PRIORITY_QUEST_REQ
    {
    public:
        CPacket_C2S_GET_PRIORITY_QUEST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_QUEST_COMPLETE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_QUEST_COMPLETE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_QuestType);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 QuestType() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucQuestType;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_QUEST_DETAIL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_QUEST_DETAIL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_QUEST_LAYOUT_FLAG_REQ
    {
    public:
        CPacket_C2S_GET_QUEST_LAYOUT_FLAG_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_FlagNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 FlagNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unFlagNo;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ
    {
    public:
        CPacket_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_QUEST_SCHEDULE_INFO_REQ
    {
    public:
        CPacket_C2S_GET_QUEST_SCHEDULE_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REAL_TIME_REQ
    {
    public:
        CPacket_C2S_GET_REAL_TIME_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RECENT_CHARACTER_LIST_REQ
    {
    public:
        CPacket_C2S_GET_RECENT_CHARACTER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ
    {
    public:
        CPacket_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REGISTERED_PAWN_DATA_REQ
    {
    public:
        CPacket_C2S_GET_REGISTERED_PAWN_DATA_REQ();
        s32 WritePacket(CPacket* pPacket, s32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        s32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        s32 m_nPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ
    {
    public:
        CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIdList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(47)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_CharacterIdList.::MtArray::mLength;
                        if (in_CharacterIdList.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIdList.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommonU32>& CharacterIdList() const;
        MtTypedArray<CDataCommonU32>& CharacterIdList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommonU32> m_CharacterIdList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REGISTERED_PAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_REGISTERED_PAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const CPawnSearchParameter& in_SearchParam);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CPawnSearchParameter& SearchParam() const;
        CPawnSearchParameter& SearchParam();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CPawnSearchParameter m_SearchParam;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x90
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RELEASE_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_RELEASE_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RELEASE_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_RELEASE_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RELEASE_WARP_POINT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_RELEASE_WARP_POINT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RENTED_PAWN_DATA_REQ
    {
    public:
        CPacket_C2S_GET_RENTED_PAWN_DATA_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo, s32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        s32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        s32 m_nPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RENTED_PAWN_LIST_REQ
    {
    public:
        CPacket_C2S_GET_RENTED_PAWN_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_RETURN_LOCATION_REQ
    {
    public:
        CPacket_C2S_GET_RETURN_LOCATION_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ
    {
    public:
        CPacket_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REVIVE_POINT_REQ
    {
    public:
        CPacket_C2S_GET_REVIVE_POINT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REWARD_BOX_ITEM_REQ
    {
    public:
        CPacket_C2S_GET_REWARD_BOX_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ListNo, const MtTypedArray<CDataGetRewardBoxItem>& in_GetRewardBoxItemList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(324)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_ListNo) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_GetRewardBoxItemList.::MtArray::mLength;
                            if (in_GetRewardBoxItemList.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataGetRewardBoxItem*>(in_GetRewardBoxItemList.::MtArray::mpArray[i0_10])->m_wstrUID) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ListNo() const;
        const MtTypedArray<CDataGetRewardBoxItem>& GetRewardBoxItemList() const;
        MtTypedArray<CDataGetRewardBoxItem>& GetRewardBoxItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unListNo;  // offset: 0x4
        MtTypedArray<CDataGetRewardBoxItem> m_GetRewardBoxItemList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REWARD_BOX_LIST_NUM_REQ
    {
    public:
        CPacket_C2S_GET_REWARD_BOX_LIST_NUM_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_REWARD_BOX_LIST_REQ
    {
    public:
        CPacket_C2S_GET_REWARD_BOX_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SCREEN_SHOT_CATEGORY_REQ
    {
    public:
        CPacket_C2S_GET_SCREEN_SHOT_CATEGORY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SERVER_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SERVER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SET_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SET_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SET_CONTEXT_REQ
    {
    public:
        CPacket_C2S_GET_SET_CONTEXT_REQ();
        s32 WritePacket(CPacket* pPacket, const CContextSetBase& in_ContextBase);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CContextSetBase& ContextBase() const;
        CContextSetBase& ContextBase();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CContextSetBase m_ContextBase;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SET_QUEST_INFO_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SET_QUEST_INFO_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_DistributeID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 DistributeID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unDistributeID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SET_QUEST_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SET_QUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_DistributeID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 DistributeID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unDistributeID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SET_SKILL_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SET_SKILL_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SHOP_GOODS_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SHOP_GOODS_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ShopID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ShopID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unShopID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SHORTCUT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SHORTCUT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_SPOT_INFO_LIST_REQ
    {
    public:
        CPacket_C2S_GET_SPOT_INFO_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_STAGE_LIST_REQ
    {
    public:
        CPacket_C2S_GET_STAGE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_STAY_PRICE_REQ
    {
    public:
        CPacket_C2S_GET_STAY_PRICE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_InnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 InnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unInnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU8>& in_StorageList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(78)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_StorageList.::MtArray::mLength;
                        if (in_StorageList.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommonU8*>(in_StorageList.::MtArray::mpArray[i0_10])->m_ucvalue) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommonU8>& StorageList() const;
        MtTypedArray<CDataCommonU8>& StorageList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommonU8> m_StorageList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ
    {
    public:
        CPacket_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_TUTORIAL_QUEST_LIST_REQ
    {
    public:
        CPacket_C2S_GET_TUTORIAL_QUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_StageNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 StageNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unStageNo;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_USER_LIST_REQ
    {
    public:
        CPacket_C2S_GET_USER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_WARP_POINT_LIST_REQ
    {
    public:
        CPacket_C2S_GET_WARP_POINT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CurrentPointID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CurrentPointID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCurrentPointID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_WORLD_INFO_REQ
    {
    public:
        CPacket_C2S_GET_WORLD_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_WorldID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 WorldID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unWorldID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ
    {
    public:
        CPacket_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ
    {
    public:
        CPacket_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_COURSE_GET_VALID_LIST_REQ
    {
    public:
        CPacket_C2S_GP_COURSE_GET_VALID_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ
    {
    public:
        CPacket_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AvailableId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AvailableId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAvailableId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_EDIT_GET_GP_PRICE_REQ
    {
    public:
        CPacket_C2S_GP_EDIT_GET_GP_PRICE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_EDIT_GET_VOICE_LIST_REQ
    {
    public:
        CPacket_C2S_GP_EDIT_GET_VOICE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_LineupId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 LineupId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unLineupId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_LineupId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 LineupId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unLineupId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_DISPLAY_BUY_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_DISPLAY_BUY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_DisplayLineupId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 DisplayLineupId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unDisplayLineupId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_DisplayID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 DisplayID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unDisplayID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_GET_BUY_HISTORY_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_GET_BUY_HISTORY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_GET_COURSE_LINEUP_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_GET_COURSE_LINEUP_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_GET_ITEM_LINEUP_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_GET_ITEM_LINEUP_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GP_SHOP_GET_PAWN_LINEUP_REQ
    {
    public:
        CPacket_C2S_GP_SHOP_GET_PAWN_LINEUP_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ
    {
    public:
        CPacket_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_GroupID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 GroupID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullGroupID;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ
    {
    public:
        CPacket_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_GroupID, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 GroupID() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullGroupID;  // offset: 0x8
        u32 m_unCharacterID;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GROUP_CHAT_KICK_CHARACTER_REQ
    {
    public:
        CPacket_C2S_GROUP_CHAT_KICK_CHARACTER_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_GroupID, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 GroupID() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullGroupID;  // offset: 0x8
        u32 m_unCharacterID;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ
    {
    public:
        CPacket_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_GroupID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 GroupID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullGroupID;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_HP_RECOVERY_CHARACTER_COMPLETE_NOTICE
    {
    public:
        CPacket_C2S_HP_RECOVERY_CHARACTER_COMPLETE_NOTICE();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_HP_RECOVERY_COMPLETE_NOTICE
    {
    public:
        CPacket_C2S_HP_RECOVERY_COMPLETE_NOTICE();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_HP_RECOVERY_PAWN_COMPLETE_NOTICE
    {
    public:
        CPacket_C2S_HP_RECOVERY_PAWN_COMPLETE_NOTICE();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ
    {
    public:
        CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_JobId, u8 in_JobValueType, u32 in_LineupId, u8 in_Num, u8 in_StorageType, u32 in_Price) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(568)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_JobId) != 0) {
                            if (::nPacket::Write(*pPacket, in_JobValueType) != 0) {
                                if (::nPacket::Write(*pPacket, in_LineupId) != 0) {
                                    if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                        if (::nPacket::Write(*pPacket, in_StorageType) != 0) {
                                            if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                return 1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 JobId() const;
        u8 JobValueType() const;
        u32 LineupId() const;
        u8 Num() const;
        u8 StorageType() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJobId;  // offset: 0x2
        u8 m_ucJobValueType;  // offset: 0x3
        u32 m_unLineupId;  // offset: 0x4
        u8 m_ucNum;  // offset: 0x8
        u8 m_ucStorageType;  // offset: 0x9
        u32 m_unPrice;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ
    {
    public:
        CPacket_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_JobId, u8 in_JobValueType);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 JobId() const;
        u8 JobValueType() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJobId;  // offset: 0x2
        u8 m_ucJobValueType;  // offset: 0x3
        bool m_bIsReceived;  // offset: 0x4
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_JOIN_PARTY_MYPAWN_REQ
    {
    public:
        CPacket_C2S_JOIN_PARTY_MYPAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_JOIN_PARTY_RENTED_PAWN_REQ
    {
    public:
        CPacket_C2S_JOIN_PARTY_RENTED_PAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ
    {
    public:
        CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_KeyId, u32 in_QuestScheduleId, u16 in_ProcessNo, u16 in_SequenceNo, u16 in_BlockNo) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(98)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_KeyId) != 0) {
                            if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                                if (::nPacket::Write(*pPacket, in_ProcessNo) != 0) {
                                    if (::nPacket::Write(*pPacket, in_SequenceNo) != 0) {
                                        if (::nPacket::Write(*pPacket, in_BlockNo) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 KeyId() const;
        u32 QuestScheduleId() const;
        u16 ProcessNo() const;
        u16 SequenceNo() const;
        u16 BlockNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unKeyId;  // offset: 0x4
        u32 m_unQuestScheduleId;  // offset: 0x8
        u16 m_usProcessNo;  // offset: 0xc
        u16 m_usSequenceNo;  // offset: 0xe
        u16 m_usBlockNo;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x12
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LEARN_ABILITY_REQ
    {
    public:
        CPacket_C2S_LEARN_ABILITY_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job, u32 in_AbilityID, u8 in_AbilityLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(192)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Job) != 0) {
                            if (::nPacket::Write(*pPacket, in_AbilityID) != 0) {
                                if (::nPacket::Write(*pPacket, in_AbilityLv) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        u32 AbilityID() const;
        u8 AbilityLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        u32 m_unAbilityID;  // offset: 0x4
        u8 m_ucAbilityLv;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LEARN_NORMAL_SKILL_REQ
    {
    public:
        CPacket_C2S_LEARN_NORMAL_SKILL_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job, u32 in_SkillNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        u32 SkillNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        u32 m_unSkillNo;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LEARN_PAWN_ABILITY_REQ
    {
    public:
        CPacket_C2S_LEARN_PAWN_ABILITY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_AbilityID, u8 in_AbilityLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(195)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_AbilityID) != 0) {
                                if (::nPacket::Write(*pPacket, in_AbilityLv) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u32 AbilityID() const;
        u8 AbilityLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u32 m_unAbilityID;  // offset: 0x8
        u8 m_ucAbilityLv;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0xd
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ
    {
    public:
        CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u32 in_SkillNo) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(193)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Job) != 0) {
                                if (::nPacket::Write(*pPacket, in_SkillNo) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 Job() const;
        u32 SkillNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucJob;  // offset: 0x8
        u32 m_unSkillNo;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LEARN_PAWN_SKILL_REQ
    {
    public:
        CPacket_C2S_LEARN_PAWN_SKILL_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u32 in_SkillID, u8 in_SkillLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(194)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Job) != 0) {
                                if (::nPacket::Write(*pPacket, in_SkillID) != 0) {
                                    if (::nPacket::Write(*pPacket, in_SkillLv) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 Job() const;
        u32 SkillID() const;
        u8 SkillLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucJob;  // offset: 0x8
        u32 m_unSkillID;  // offset: 0xc
        u8 m_ucSkillLv;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x11
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LEARN_SKILL_REQ
    {
    public:
        CPacket_C2S_LEARN_SKILL_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job, u32 in_SkillID, u8 in_SkillLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(191)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Job) != 0) {
                            if (::nPacket::Write(*pPacket, in_SkillID) != 0) {
                                if (::nPacket::Write(*pPacket, in_SkillLv) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        u32 SkillID() const;
        u8 SkillLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        u32 m_unSkillID;  // offset: 0x4
        u8 m_ucSkillLv;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LIGHT_QUEST_GP_COMPLETE_REQ
    {
    public:
        CPacket_C2S_LIGHT_QUEST_GP_COMPLETE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_BaseID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 BaseID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unBaseID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOADING_GET_INFO_REQ
    {
    public:
        CPacket_C2S_LOADING_GET_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOBBY_CHAT_MSG_REQ
    {
    public:
        CPacket_C2S_LOBBY_CHAT_MSG_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Type, u32 in_TargetID, const char* in_strMessage) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(15)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Type) != 0) {
                            if (::nPacket::Write(*pPacket, in_TargetID) != 0) {
                                if (::nPacket::Write(*pPacket, in_strMessage) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Type() const;
        u32 TargetID() const;
        const char* Message() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucType;  // offset: 0x2
        u32 m_unTargetID;  // offset: 0x4
        MtString m_wstrMessage;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOBBY_DATA_MSG_REQ
    {
    public:
        CPacket_C2S_LOBBY_DATA_MSG_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Type, u32 in_CharacterID, const MtMemoryStream& in_Data) {
            s32 size;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(17)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Type) != 0) {
                            if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                                size = const_cast<MtMemoryStream&>(in_Data).getPosition();
                                if (::nPacket::Write(*pPacket, size) != 0) {
                                    if (::nPacket::Write(*pPacket, static_cast<const u8*>(const_cast<MtMemoryStream&>(in_Data).getBuffer()), size) != 0) {
                                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Type() const;
        u32 CharacterID() const;
        const MtMemoryStream& Data() const;
        MtMemoryStream& Data();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucType;  // offset: 0x2
        u32 m_unCharacterID;  // offset: 0x4
        MtMemoryStream m_Data;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOBBY_JOIN_REQ
    {
    public:
        CPacket_C2S_LOBBY_JOIN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID, u32 in_UserListMaxNum);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        u32 UserListMaxNum() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        u32 m_unUserListMaxNum;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOBBY_LEAVE_REQ
    {
    public:
        CPacket_C2S_LOBBY_LEAVE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOGIN_REQ
    {
    public:
        CPacket_C2S_LOGIN_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strSessionKey, u8 in_Platform, u32 in_ClientVersion) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(2)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_strSessionKey) != 0) {
                            if (::nPacket::Write(*pPacket, in_Platform) != 0) {
                                if (::nPacket::Write(*pPacket, in_ClientVersion) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* SessionKey() const;
        u8 Platform() const;
        u32 ClientVersion() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrSessionKey;  // offset: 0x8
        u8 m_ucPlatform;  // offset: 0x10
        u32 m_unClientVersion;  // offset: 0x14
        bool m_bIsReceived;  // offset: 0x18
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOGOUT_REQ
    {
    public:
        CPacket_C2S_LOGOUT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ
    {
    public:
        CPacket_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOST_PAWN_POINT_REVIVE_REQ
    {
    public:
        CPacket_C2S_LOST_PAWN_POINT_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOST_PAWN_REVIVE_REQ
    {
    public:
        CPacket_C2S_LOST_PAWN_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ
    {
    public:
        CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId, u8 in_Type, u32 in_ReviveCost) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(66)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                            if (::nPacket::Write(*pPacket, in_Type) != 0) {
                                if (::nPacket::Write(*pPacket, in_ReviveCost) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        u8 Type() const;
        u32 ReviveCost() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        u8 m_ucType;  // offset: 0x8
        u32 m_unReviveCost;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MAIL_DELETE_REQ
    {
    public:
        CPacket_C2S_MAIL_DELETE_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_Id);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 Id() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MAIL_GET_LIST_DATA_REQ
    {
    public:
        CPacket_C2S_MAIL_GET_LIST_DATA_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Offset, u32 in_Num);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Offset() const;
        u32 Num() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unOffset;  // offset: 0x4
        u32 m_unNum;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MAIL_GET_LIST_FOOT_REQ
    {
    public:
        CPacket_C2S_MAIL_GET_LIST_FOOT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MAIL_GET_LIST_HEAD_REQ
    {
    public:
        CPacket_C2S_MAIL_GET_LIST_HEAD_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MAIL_GET_TEXT_REQ
    {
    public:
        CPacket_C2S_MAIL_GET_TEXT_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_Id);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 Id() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MAIL_SEND_REQ
    {
    public:
        CPacket_C2S_MAIL_SEND_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIdList, const char* in_strMailText) {
            s32 b3_10;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_10 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(446)) == 0) {
                    b3_10 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_10 = 0;
                    } else {
                        u32 v0_9 = in_CharacterIdList.::MtArray::mLength;
                        if (in_CharacterIdList.::MtArray::mBufsiz < v0_9) {
                            b3_10 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIdList.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_10 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_strMailText) == 0) {
                                    b3_10 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_10 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_10;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommonU32>& CharacterIdList() const;
        MtTypedArray<CDataCommonU32>& CharacterIdList();
        const char* MailText() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommonU32> m_CharacterIdList;  // offset: 0x8
        MtString m_wstrMailText;  // offset: 0x28
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MASTER_THROW_REQ
    {
    public:
        CPacket_C2S_MASTER_THROW_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataMasterInfo>& in_Info);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataMasterInfo>& Info() const;
        MtTypedArray<CDataMasterInfo>& Info();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataMasterInfo> m_Info;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MOVE_IN_SERVER_REQ
    {
    public:
        CPacket_C2S_MOVE_IN_SERVER_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strSessionKey, u8 in_Platform, u32 in_ClientVersion) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(5)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_strSessionKey) != 0) {
                            if (::nPacket::Write(*pPacket, in_Platform) != 0) {
                                if (::nPacket::Write(*pPacket, in_ClientVersion) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* SessionKey() const;
        u8 Platform() const;
        u32 ClientVersion() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrSessionKey;  // offset: 0x8
        u8 m_ucPlatform;  // offset: 0x10
        u32 m_unClientVersion;  // offset: 0x14
        bool m_bIsReceived;  // offset: 0x18
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MOVE_ITEM_REQ
    {
    public:
        CPacket_C2S_MOVE_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SourceGameStorageType, const MtTypedArray<CDataMoveItemUIDFromTo>& in_ItemUIDList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(81)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_SourceGameStorageType) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_ItemUIDList.::MtArray::mLength;
                            if (in_ItemUIDList.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            MtObject* t1 = in_ItemUIDList.::MtArray::mpArray[i0_10];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_wstrUID) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_unNum) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_ucSrcStorageType) != 0) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_ucDstStorageType) != 0) {
                                                            if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_usSlotNo) != 0) {
                                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SourceGameStorageType() const;
        const MtTypedArray<CDataMoveItemUIDFromTo>& ItemUIDList() const;
        MtTypedArray<CDataMoveItemUIDFromTo>& ItemUIDList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSourceGameStorageType;  // offset: 0x2
        MtTypedArray<CDataMoveItemUIDFromTo> m_ItemUIDList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MOVE_OUT_SERVER_REQ
    {
    public:
        CPacket_C2S_MOVE_OUT_SERVER_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MY_ROOM_BGM_UPDATE_REQ
    {
    public:
        CPacket_C2S_MY_ROOM_BGM_UPDATE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_BgmAcquirementNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 BgmAcquirementNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unBgmAcquirementNo;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_MY_ROOM_RELEASE_REQ
    {
    public:
        CPacket_C2S_MY_ROOM_RELEASE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_NG_WORD_GET_LIST_REQ
    {
    public:
        CPacket_C2S_NG_WORD_GET_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_VersionNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 VersionNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullVersionNo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ
    {
    public:
        CPacket_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTNER_PAWN_SET_REQ
    {
    public:
        CPacket_C2S_PARTNER_PAWN_SET_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_BREAKUP_REQ
    {
    public:
        CPacket_C2S_PARTY_BREAKUP_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_CHANGE_LEADER_REQ
    {
    public:
        CPacket_C2S_PARTY_CHANGE_LEADER_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_CREATE_REQ
    {
    public:
        CPacket_C2S_PARTY_CREATE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_GET_CONTENT_NUMBER_REQ
    {
    public:
        CPacket_C2S_PARTY_GET_CONTENT_NUMBER_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_INVITE_CANCEL_REQ
    {
    public:
        CPacket_C2S_PARTY_INVITE_CANCEL_REQ();
        s32 WritePacket(CPacket* pPacket, u16 in_ServerId, u32 in_PartyId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u16 ServerId() const;
        u32 PartyId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u16 m_usServerId;  // offset: 0x2
        u32 m_unPartyId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_INVITE_CHARACTER_REQ
    {
    public:
        CPacket_C2S_PARTY_INVITE_CHARACTER_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_INVITE_ENTRY_CANCEL_REQ
    {
    public:
        CPacket_C2S_PARTY_INVITE_ENTRY_CANCEL_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_INVITE_ENTRY_REQ
    {
    public:
        CPacket_C2S_PARTY_INVITE_ENTRY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ
    {
    public:
        CPacket_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_INVITE_REFUSE_REQ
    {
    public:
        CPacket_C2S_PARTY_INVITE_REFUSE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_INVITE_REQ
    {
    public:
        CPacket_C2S_PARTY_INVITE_REQ();
        s32 WritePacket(CPacket* pPacket, u16 in_ServerId, u32 in_PartyId, u32 in_Sequence, u8 in_PartyJoinNum) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(22)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_ServerId) != 0) {
                            if (::nPacket::Write(*pPacket, in_PartyId) != 0) {
                                if (::nPacket::Write(*pPacket, in_Sequence) != 0) {
                                    if (::nPacket::Write(*pPacket, in_PartyJoinNum) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u16 ServerId() const;
        u32 PartyId() const;
        u32 Sequence() const;
        u8 PartyJoinNum() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u16 m_usServerId;  // offset: 0x2
        u32 m_unPartyId;  // offset: 0x4
        u32 m_unSequence;  // offset: 0x8
        u8 m_ucPartyJoinNum;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0xd
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_JOIN_REQ
    {
    public:
        CPacket_C2S_PARTY_JOIN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PartyId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PartyId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPartyId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_LEAVE_REQ
    {
    public:
        CPacket_C2S_PARTY_LEAVE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_MEMBER_KICK_REQ
    {
    public:
        CPacket_C2S_PARTY_MEMBER_KICK_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_MemberIndex);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 MemberIndex() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucMemberIndex;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_MEMBER_SET_VALUE_REQ
    {
    public:
        CPacket_C2S_PARTY_MEMBER_SET_VALUE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Index, u8 in_Value);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Index() const;
        u8 Value() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucIndex;  // offset: 0x2
        u8 m_ucValue;  // offset: 0x3
        bool m_bIsReceived;  // offset: 0x4
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_SEARCH_REQ
    {
    public:
        CPacket_C2S_PARTY_SEARCH_REQ();
        s32 WritePacket(CPacket* pPacket, const CPartySearchParameter& in_SearchParam) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(35)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_SearchParam.m_unObjectiveType1) != 0) {
                            if (::nPacket::Write(*pPacket, in_SearchParam.m_unPlayStyle) != 0) {
                                if (::nPacket::Write(*pPacket, in_SearchParam.m_CharacterParam) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CPartySearchParameter& SearchParam() const;
        CPartySearchParameter& SearchParam();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CPartySearchParameter m_SearchParam;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x38
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PARTY_WARP_REQ
    {
    public:
        CPacket_C2S_PARTY_WARP_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_DEAD_NOTICE
    {
    public:
        CPacket_C2S_PAWN_DEAD_NOTICE();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_DOWN_CANCEL_NOTICE
    {
    public:
        CPacket_C2S_PAWN_DOWN_CANCEL_NOTICE();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_DOWN_NOTICE
    {
    public:
        CPacket_C2S_PAWN_DOWN_NOTICE();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Price);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucPrice;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Price);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucPrice;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnRewardBoxId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnRewardBoxId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnRewardBoxId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnRewardBoxId, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(563)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_PawnRewardBoxId) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_GatheringItemGetRequestList.::MtArray::mLength;
                            if (in_GatheringItemGetRequestList.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            MtObject* t1 = in_GatheringItemGetRequestList.::MtArray::mpArray[i0_10];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulID) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulNum) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                }
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnRewardBoxId() const;
        const MtTypedArray<CDataGatheringItemGetRequest>& GatheringItemGetRequestList() const;
        MtTypedArray<CDataGatheringItemGetRequest>& GatheringItemGetRequestList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnRewardBoxId;  // offset: 0x4
        MtTypedArray<CDataGatheringItemGetRequest> m_GatheringItemGetRequestList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_EXPEDITION_SALLY_REQ
    {
    public:
        CPacket_C2S_PAWN_EXPEDITION_SALLY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_AreaId, u32 in_SpotId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 AreaId() const;
        u32 SpotId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unAreaId;  // offset: 0x4
        u32 m_unSpotId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_GOLDEN_REVIVE_REQ
    {
    public:
        CPacket_C2S_PAWN_GOLDEN_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId, u32 in_HpMax);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        u32 HpMax() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        u32 m_unHpMax;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ
    {
    public:
        CPacket_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_LIKABILITY_REWARD_GET_REQ
    {
    public:
        CPacket_C2S_PAWN_LIKABILITY_REWARD_GET_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataPartnerPawnReward>& in_RewardUidList, u64 in_UpdateHairUid);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataPartnerPawnReward>& RewardUidList() const;
        MtTypedArray<CDataPartnerPawnReward>& RewardUidList();
        u64 UpdateHairUid() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataPartnerPawnReward> m_RewardUidList;  // offset: 0x8
        u64 m_ullUpdateHairUid;  // offset: 0x28
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ
    {
    public:
        CPacket_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_LOST_REQ
    {
    public:
        CPacket_C2S_PAWN_LOST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_POINT_REVIVE_REQ
    {
    public:
        CPacket_C2S_PAWN_POINT_REVIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId, u32 in_HpMax);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        u32 HpMax() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        u32 m_unHpMax;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PAWN_START_BAD_STATUS_NOTICE
    {
    public:
        CPacket_C2S_PAWN_START_BAD_STATUS_NOTICE();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_StatusID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u32 StatusID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u32 m_unStatusID;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PHOTO_GET_AUTH_ADDRESS_REQ
    {
    public:
        CPacket_C2S_PHOTO_GET_AUTH_ADDRESS_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PHOTO_TAKE_NTC
    {
    public:
        CPacket_C2S_PHOTO_TAKE_NTC();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PING_REQ
    {
    public:
        CPacket_C2S_PING_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCheatInfo>& in_Info);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCheatInfo>& Info() const;
        MtTypedArray<CDataCheatInfo>& Info();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCheatInfo> m_Info;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PLAY_END_REQ
    {
    public:
        CPacket_C2S_PLAY_END_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PLAY_ENTRY_CANCEL_REQ
    {
    public:
        CPacket_C2S_PLAY_ENTRY_CANCEL_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PLAY_ENTRY_REQ
    {
    public:
        CPacket_C2S_PLAY_ENTRY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PLAY_INTERRUPT_ANSWER_REQ
    {
    public:
        CPacket_C2S_PLAY_INTERRUPT_ANSWER_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_IsInterrupt);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 IsInterrupt() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bIsInterrupt;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PLAY_INTERRUPT_REQ
    {
    public:
        CPacket_C2S_PLAY_INTERRUPT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PLAY_START_REQ
    {
    public:
        CPacket_C2S_PLAY_START_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PLAY_START_TIMER_REQ
    {
    public:
        CPacket_C2S_PLAY_START_TIMER_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PL_TOUCH_OM_NOTICE
    {
    public:
        CPacket_C2S_PL_TOUCH_OM_NOTICE();
        s32 WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(150)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_PosId) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CStageLayoutID& LayoutId() const;
        CStageLayoutID& LayoutId();
        u32 PosId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CStageLayoutID m_LayoutId;  // offset: 0x8
        u32 m_unPosId;  // offset: 0x20
        bool m_bIsReceived;  // offset: 0x24
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PRESENT_FOR_PARTNER_PAWN_REQ
    {
    public:
        CPacket_C2S_PRESENT_FOR_PARTNER_PAWN_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataItemUIDList>& in_ItemUIDList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataItemUIDList>& ItemUIDList() const;
        MtTypedArray<CDataItemUIDList>& ItemUIDList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataItemUIDList> m_ItemUIDList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_PRT_READY_SET_RETURN_SESSION
    {
    public:
        CPacket_C2S_PRT_READY_SET_RETURN_SESSION();
        s32 WritePacket(CPacket* pPacket, b8 in_IsReturnSession);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 IsReturnSession() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bIsReturnSession;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUEST_CANCEL_REQ
    {
    public:
        CPacket_C2S_QUEST_CANCEL_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ
    {
    public:
        CPacket_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUEST_LOG_INFO_REQ
    {
    public:
        CPacket_C2S_QUEST_LOG_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUEST_ORDER_REQ
    {
    public:
        CPacket_C2S_QUEST_ORDER_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUEST_PROGRESS_REQ
    {
    public:
        CPacket_C2S_QUEST_PROGRESS_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_KeyId, u32 in_ProgressCharacterId, u32 in_QuestScheduleId, u16 in_ProcessNo) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(97)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_KeyId) != 0) {
                            if (::nPacket::Write(*pPacket, in_ProgressCharacterId) != 0) {
                                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                                    if (::nPacket::Write(*pPacket, in_ProcessNo) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 KeyId() const;
        u32 ProgressCharacterId() const;
        u32 QuestScheduleId() const;
        u16 ProcessNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unKeyId;  // offset: 0x4
        u32 m_unProgressCharacterId;  // offset: 0x8
        u32 m_unQuestScheduleId;  // offset: 0xc
        u16 m_usProcessNo;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x12
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUICK_PARTY_CANCEL_NTC
    {
    public:
        CPacket_C2S_QUICK_PARTY_CANCEL_NTC();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUICK_PARTY_ENTRY_REQ
    {
    public:
        CPacket_C2S_QUICK_PARTY_ENTRY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUICK_PARTY_REFUSE_NTC
    {
    public:
        CPacket_C2S_QUICK_PARTY_REFUSE_NTC();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUICK_PARTY_REGISTER_QUEST_REQ
    {
    public:
        CPacket_C2S_QUICK_PARTY_REGISTER_QUEST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId, const CQuickPartyMatching& in_QuickPartyMatching);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        const CQuickPartyMatching& QuickPartyMatching() const;
        CQuickPartyMatching& QuickPartyMatching();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        CQuickPartyMatching m_QuickPartyMatching;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x20
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_QUICK_PARTY_REGISTER_REQ
    {
    public:
        CPacket_C2S_QUICK_PARTY_REGISTER_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ContentType, u32 in_Num, const CQuickPartyMatching& in_QuickPartyMatching) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(37)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_ContentType) != 0) {
                            if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_unParam1) != 0) {
                                    if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_unParam2) != 0) {
                                        if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_bIsJobBalance) != 0) {
                                            if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_bIsLevelBalance) != 0) {
                                                if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_bIsLeader) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                    return 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ContentType() const;
        u32 Num() const;
        const CQuickPartyMatching& QuickPartyMatching() const;
        CQuickPartyMatching& QuickPartyMatching();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unContentType;  // offset: 0x4
        u32 m_unNum;  // offset: 0x8
        CQuickPartyMatching m_QuickPartyMatching;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RANKING_BOARD_LIST_REQ
    {
    public:
        CPacket_C2S_RANKING_BOARD_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ
    {
    public:
        CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Id, const MtTypedArray<CDataCommonU32>& in_CharacterIdList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(457)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_Id) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_CharacterIdList.::MtArray::mLength;
                            if (in_CharacterIdList.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIdList.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Id() const;
        const MtTypedArray<CDataCommonU32>& CharacterIdList() const;
        MtTypedArray<CDataCommonU32>& CharacterIdList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unId;  // offset: 0x4
        MtTypedArray<CDataCommonU32> m_CharacterIdList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ
    {
    public:
        CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Rank, u8 in_Num) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(456)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Id) != 0) {
                            if (::nPacket::Write(*pPacket, in_Rank) != 0) {
                                if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Id() const;
        u32 Rank() const;
        u8 Num() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unId;  // offset: 0x4
        u32 m_unRank;  // offset: 0x8
        u8 m_ucNum;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0xd
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RANKING_DATA_RANK_REQ
    {
    public:
        CPacket_C2S_RANKING_DATA_RANK_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Rank, u8 in_Num) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(455)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Id) != 0) {
                            if (::nPacket::Write(*pPacket, in_Rank) != 0) {
                                if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Id() const;
        u32 Rank() const;
        u8 Num() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unId;  // offset: 0x4
        u32 m_unRank;  // offset: 0x8
        u8 m_ucNum;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0xd
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_REGISTER_FAVORITE_FRIEND_REQ
    {
    public:
        CPacket_C2S_REGISTER_FAVORITE_FRIEND_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_FriendNo, b8 in_IsFavorite);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 FriendNo() const;
        b8 IsFavorite() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unFriendNo;  // offset: 0x4
        b8 m_bIsFavorite;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_REGISTER_FAVORITE_WARP_REQ
    {
    public:
        CPacket_C2S_REGISTER_FAVORITE_WARP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_SlotNo, u32 in_WarpPointID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 SlotNo() const;
        u32 WarpPointID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unSlotNo;  // offset: 0x4
        u32 m_unWarpPointID;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_REGISTER_PRESET_ABILITY_REQ
    {
    public:
        CPacket_C2S_REGISTER_PRESET_ABILITY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_PresetNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 PresetNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucPresetNo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RELEASE_JOB_ORB_ELEMENT_REQ
    {
    public:
        CPacket_C2S_RELEASE_JOB_ORB_ELEMENT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ElementID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ElementID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unElementID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RELEASE_ORB_ELEMENT_REQ
    {
    public:
        CPacket_C2S_RELEASE_ORB_ELEMENT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ElementID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ElementID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unElementID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ
    {
    public:
        CPacket_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_ElementID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u32 ElementID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u32 m_unElementID;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RELEASE_WARP_POINT_REQ
    {
    public:
        CPacket_C2S_RELEASE_WARP_POINT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_WarpPointID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 WarpPointID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unWarpPointID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_REMOVE_BLACK_LIST_REQ
    {
    public:
        CPacket_C2S_REMOVE_BLACK_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_REMOVE_FRIEND_REQ
    {
    public:
        CPacket_C2S_REMOVE_FRIEND_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_FriendNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 FriendNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unFriendNo;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RENTAL_PAWN_LOST_REQ
    {
    public:
        CPacket_C2S_RENTAL_PAWN_LOST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RENT_REGISTERED_PAWN_REQ
    {
    public:
        CPacket_C2S_RENT_REGISTERED_PAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo, s32 in_RequestPawnId, u64 in_Updated, u32 in_RentalCost) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(49)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                            if (::nPacket::Write(*pPacket, in_RequestPawnId) != 0) {
                                if (::nPacket::Write(*pPacket, in_Updated) != 0) {
                                    if (::nPacket::Write(*pPacket, in_RentalCost) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        s32 RequestPawnId() const;
        u64 Updated() const;
        u32 RentalCost() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        s32 m_nRequestPawnId;  // offset: 0x4
        u64 m_ullUpdated;  // offset: 0x8
        u32 m_unRentalCost;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_REPORT_JOB_ORDER_PROGRESS_REQ
    {
    public:
        CPacket_C2S_REPORT_JOB_ORDER_PROGRESS_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_JobID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 JobID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJobID;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_REPORT_SITE_GET_ADDRESS_REQ
    {
    public:
        CPacket_C2S_REPORT_SITE_GET_ADDRESS_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RESERVE_SERVER_REQ
    {
    public:
        CPacket_C2S_RESERVE_SERVER_REQ();
        s32 WritePacket(CPacket* pPacket, u16 in_GameServerUniqueID, u8 in_Type, u8 in_RotationServerID, const MtTypedArray<CDataCommonU32>& in_ReserveInfoList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(20)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_GameServerUniqueID) == 0) {
                            b3_11 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_Type) == 0) {
                                b3_11 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_RotationServerID) == 0) {
                                    b3_11 = 0;
                                } else {
                                    u32 v0_10 = in_ReserveInfoList.::MtArray::mLength;
                                    if (in_ReserveInfoList.::MtArray::mBufsiz < v0_10) {
                                        b3_11 = 0;
                                    } else {
                                        int t0 = ::nPacket::Write(*pPacket, v0_10);
                                        if (t0 > 0) {
                                            if (v0_10 != 0) {
                                                for (unsigned int i0_3 = 0;;) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_ReserveInfoList.::MtArray::mpArray[i0_3])->m_unvalue) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                    }
                                                    if (v0_10 != (i0_3 + 1u)) {
                                                        i0_3 = i0_3 + 1u;
                                                    } else {
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                        if (t0 == 0) {
                                            b3_11 = 0;
                                        } else {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            b3_11 = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u16 GameServerUniqueID() const;
        u8 Type() const;
        u8 RotationServerID() const;
        const MtTypedArray<CDataCommonU32>& ReserveInfoList() const;
        MtTypedArray<CDataCommonU32>& ReserveInfoList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u16 m_usGameServerUniqueID;  // offset: 0x2
        u8 m_ucType;  // offset: 0x4
        u8 m_ucRotationServerID;  // offset: 0x5
        MtTypedArray<CDataCommonU32> m_ReserveInfoList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RESET_CRAFTPOINT_REQ
    {
    public:
        CPacket_C2S_RESET_CRAFTPOINT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RESET_JOBPOINT_REQ
    {
    public:
        CPacket_C2S_RESET_JOBPOINT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_SkillID, u8 in_SkillLv, u32 in_AbilityID, u8 in_AbilityLv, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 SkillID() const;
        u8 SkillLv() const;
        u32 AbilityID() const;
        u8 AbilityLv() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unSkillID;  // offset: 0x4
        u8 m_ucSkillLv;  // offset: 0x8
        u32 m_unAbilityID;  // offset: 0xc
        u8 m_ucAbilityLv;  // offset: 0x10
        u32 m_unPawnID;  // offset: 0x14
        bool m_bIsReceived;  // offset: 0x18
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_RETURN_RENTED_PAWN_REQ
    {
    public:
        CPacket_C2S_RETURN_RENTED_PAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo, const MtTypedArray<CDataPawnFeedback>& in_PawnFeedbackList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        const MtTypedArray<CDataPawnFeedback>& PawnFeedbackList() const;
        MtTypedArray<CDataPawnFeedback>& PawnFeedbackList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        MtTypedArray<CDataPawnFeedback> m_PawnFeedbackList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SELL_ITEM_REQ
    {
    public:
        CPacket_C2S_SELL_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataStorageItemUIDList>& in_SellItemList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataStorageItemUIDList>& SellItemList() const;
        MtTypedArray<CDataStorageItemUIDList>& SellItemList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataStorageItemUIDList> m_SellItemList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE
    {
    public:
        CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE();
        s32 WritePacket(CPacket* pPacket, const MtMemoryStream& in_Data) {
            s32 size;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(129)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        size = const_cast<MtMemoryStream&>(in_Data).getPosition();
                        if (::nPacket::Write(*pPacket, size) != 0) {
                            if (::nPacket::Write(*pPacket, static_cast<const u8*>(const_cast<MtMemoryStream&>(in_Data).getBuffer()), size) != 0) {
                                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                return 1;
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtMemoryStream& Data() const;
        MtMemoryStream& Data();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtMemoryStream m_Data;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SEND_BINARY_MSG_NOTICE
    {
    public:
        CPacket_C2S_SEND_BINARY_MSG_NOTICE();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIDList, const MtMemoryStream& in_Data) {
            s32 size;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(130)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        u32 t0 = in_CharacterIDList.mLength;
                        if (t0 <= in_CharacterIDList.mBufsiz) {
                            s32 t1 = ::nPacket::Write(*pPacket, t0);
                            if (t1 > 0 && t0 != 0) {
                                for (u32 t2 = 0; t2 < t0; ++t2) {
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIDList.mpArray[t2])->m_unvalue) != 0) {
                                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                    }
                                }
                            }
                            if (t1 != 0) {
                                size = const_cast<MtMemoryStream&>(in_Data).getPosition();
                                if (::nPacket::Write(*pPacket, size) != 0) {
                                    if (::nPacket::Write(*pPacket, static_cast<const u8*>(const_cast<MtMemoryStream&>(in_Data).getBuffer()), size) != 0) {
                                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommonU32>& CharacterIDList() const;
        MtTypedArray<CDataCommonU32>& CharacterIDList();
        const MtMemoryStream& Data() const;
        MtMemoryStream& Data();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommonU32> m_CharacterIDList;  // offset: 0x8
        MtMemoryStream m_Data;  // offset: 0x28
        bool m_bIsReceived;  // offset: 0x50
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ
    {
    public:
        CPacket_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataOrderConditionInfo>& in_OrderConditionInfoList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataOrderConditionInfo>& OrderConditionInfoList() const;
        MtTypedArray<CDataOrderConditionInfo>& OrderConditionInfoList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataOrderConditionInfo> m_OrderConditionInfoList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ
    {
    public:
        CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_QuestScheduleIdList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(134)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_QuestScheduleIdList.::MtArray::mLength;
                        if (in_QuestScheduleIdList.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_QuestScheduleIdList.::MtArray::mpArray[i0_10])->m_unvalue) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommonU32>& QuestScheduleIdList() const;
        MtTypedArray<CDataCommonU32>& QuestScheduleIdList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommonU32> m_QuestScheduleIdList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SEND_TELL_MSG_REQ
    {
    public:
        CPacket_C2S_SEND_TELL_MSG_REQ();
        s32 WritePacket(CPacket* pPacket, const CCommunityCharacterBaseInfo& in_CharacterInfo, const char* in_strMessage) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(16)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CharacterInfo.m_unCharacterID) != 0) {
                            if (::nPacket::Write(*pPacket, in_CharacterInfo.m_CharacterName.m_wstrFirstName) != 0) {
                                if (::nPacket::Write(*pPacket, in_CharacterInfo.m_CharacterName.m_wstrLastName) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    if (::nPacket::Write(*pPacket, in_CharacterInfo.m_wstrClanName) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        if (::nPacket::Write(*pPacket, in_strMessage) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CCommunityCharacterBaseInfo& CharacterInfo() const;
        CCommunityCharacterBaseInfo& CharacterInfo();
        const char* Message() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CCommunityCharacterBaseInfo m_CharacterInfo;  // offset: 0x8
        MtString m_wstrMessage;  // offset: 0x38
        bool m_bIsReceived;  // offset: 0x40
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SERVER_UI_COMMAND_REQ
    {
    public:
        CPacket_C2S_SERVER_UI_COMMAND_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Command, u32 in_ArgNum1, u32 in_ArgNum2) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(542)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Id) != 0) {
                            if (::nPacket::Write(*pPacket, in_Command) != 0) {
                                if (::nPacket::Write(*pPacket, in_ArgNum1) != 0) {
                                    if (::nPacket::Write(*pPacket, in_ArgNum2) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Id() const;
        u32 Command() const;
        u32 ArgNum1() const;
        u32 ArgNum2() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unId;  // offset: 0x4
        u32 m_unCommand;  // offset: 0x8
        u32 m_unArgNum1;  // offset: 0xc
        u32 m_unArgNum2;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_ABILITY_REQ
    {
    public:
        CPacket_C2S_SET_ABILITY_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job, u8 in_SlotNo, u32 in_AbilityID, u8 in_AbilityLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(203)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Job) != 0) {
                            if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_AbilityID) != 0) {
                                    if (::nPacket::Write(*pPacket, in_AbilityLv) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        u8 SlotNo() const;
        u32 AbilityID() const;
        u8 AbilityLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        u8 m_ucSlotNo;  // offset: 0x3
        u32 m_unAbilityID;  // offset: 0x4
        u8 m_ucAbilityLv;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_ARISEN_PROFILE_REQ
    {
    public:
        CPacket_C2S_SET_ARISEN_PROFILE_REQ();
        s32 WritePacket(CPacket* pPacket, const CArisenProfile& in_ArisenProfile);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CArisenProfile& ArisenProfile() const;
        CArisenProfile& ArisenProfile();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CArisenProfile m_ArisenProfile;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ
    {
    public:
        CPacket_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ();
        s32 WritePacket(CPacket* pPacket, const u8(&in_Bin)[1024]);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        auto Bin() -> u8(&)[1024];
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucBin[1024];  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x402
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ
    {
    public:
        CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommunicationShortCut>& in_ShortcutList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(359)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_ShortcutList.::MtArray::mLength;
                        if (in_ShortcutList.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        MtObject* t1 = in_ShortcutList.::MtArray::mpArray[i0_10];
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_unPageNo) != 0) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_unButtonNo) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_ucType) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_ucCategory) != 0) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_unId) != 0) {
                                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCommunicationShortCut>& ShortcutList() const;
        MtTypedArray<CDataCommunicationShortCut>& ShortcutList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCommunicationShortCut> m_ShortcutList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_CONTEXT_BASE_NOTICE
    {
    public:
        CPacket_C2S_SET_CONTEXT_BASE_NOTICE();
        s32 WritePacket(CPacket* pPacket, const CContextSetBase& in_ContextBase);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CContextSetBase& ContextBase() const;
        CContextSetBase& ContextBase();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CContextSetBase m_ContextBase;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_CONTEXT_NOTICE
    {
    public:
        CPacket_C2S_SET_CONTEXT_NOTICE();
        s32 WritePacket(CPacket* pPacket, const CContextSetInfo& in_Context) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(427)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Context.m_Base.m_unID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Context.m_Base.m_unUniqueID) != 0) {
                                if (::nPacket::Write(*pPacket, in_Context.m_Base.m_nStageNo) != 0) {
                                    if (::nPacket::Write(*pPacket, in_Context.m_Base.m_nEncountArea) != 0) {
                                        if (::nPacket::Write(*pPacket, in_Context.m_Base.m_nMasterIndex) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            if (::nPacket::Write(*pPacket, in_Context.m_Additional) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                return 1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CContextSetInfo& Context() const;
        CContextSetInfo& Context();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CContextSetInfo m_Context;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x320
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_FAVORITE_PAWN_REQ
    {
    public:
        CPacket_C2S_SET_FAVORITE_PAWN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_INSTANT_KEY_VALUE_STR_REQ
    {
    public:
        CPacket_C2S_SET_INSTANT_KEY_VALUE_STR_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strKey, const char* in_strValue);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* Key() const;
        const char* Value() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrKey;  // offset: 0x8
        MtString m_wstrValue;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x18
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_INSTANT_KEY_VALUE_UL_REQ
    {
    public:
        CPacket_C2S_SET_INSTANT_KEY_VALUE_UL_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Key, u32 in_Value);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Key() const;
        u32 Value() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unKey;  // offset: 0x4
        u32 m_unValue;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_ITEM_SORTDATA_BIN_REQ
    {
    public:
        CPacket_C2S_SET_ITEM_SORTDATA_BIN_REQ();
        s32 WritePacket(CPacket* pPacket, const CDataItemSort& in_SortData) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(507)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_SortData.m_ucStorageType) != 0) {
                            for (u32 t0 = 0; t0 < 1024u; ++t0) {
                                if (::nPacket::Write(*pPacket, in_SortData.m_ucBin[t0]) == 0) {
                                    return 0;
                                }
                            }
                            *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CDataItemSort& SortData() const;
        CDataItemSort& SortData();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CDataItemSort m_SortData;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x418
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_MATCHING_PROFILE_REQ
    {
    public:
        CPacket_C2S_SET_MATCHING_PROFILE_REQ();
        s32 WritePacket(CPacket* pPacket, const CMatchingProfile& in_MatchingProfile);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CMatchingProfile& MatchingProfile() const;
        CMatchingProfile& MatchingProfile();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CMatchingProfile m_MatchingProfile;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x40
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_MESSAGE_SET_REQ
    {
    public:
        CPacket_C2S_SET_MESSAGE_SET_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataCharacterMsgSet>& in_MessageSetList) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(361)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        u32 t0 = in_MessageSetList.mLength;
                        if (t0 <= in_MessageSetList.mBufsiz) {
                            s32 t1 = ::nPacket::Write(*pPacket, t0);
                            if (t1 > 0) {
                                for (u32 t2 = 0; t2 < t0; ++t2) {
                                    ::nPacket::Write(*pPacket, *static_cast<CDataCharacterMsgSet*>(in_MessageSetList.mpArray[t2]));
                                }
                            }
                            if (t1 != 0) {
                                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                return 1;
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataCharacterMsgSet>& MessageSetList() const;
        MtTypedArray<CDataCharacterMsgSet>& MessageSetList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataCharacterMsgSet> m_MessageSetList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_OBJECTIVE_REQ
    {
    public:
        CPacket_C2S_SET_OBJECTIVE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_No, u8 in_Type);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 No() const;
        u8 Type() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucNo;  // offset: 0x2
        u8 m_ucType;  // offset: 0x3
        bool m_bIsReceived;  // offset: 0x4
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_OFF_ABILITY_REQ
    {
    public:
        CPacket_C2S_SET_OFF_ABILITY_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_OFF_PAWN_ABILITY_REQ
    {
    public:
        CPacket_C2S_SET_OFF_PAWN_ABILITY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_SlotNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 SlotNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucSlotNo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_OFF_PAWN_SKILL_REQ
    {
    public:
        CPacket_C2S_SET_OFF_PAWN_SKILL_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(208)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Job) != 0) {
                                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 Job() const;
        u8 SlotNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucJob;  // offset: 0x8
        u8 m_ucSlotNo;  // offset: 0x9
        bool m_bIsReceived;  // offset: 0xa
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_OFF_SKILL_REQ
    {
    public:
        CPacket_C2S_SET_OFF_SKILL_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job, u8 in_SlotNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        u8 SlotNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        u8 m_ucSlotNo;  // offset: 0x3
        bool m_bIsReceived;  // offset: 0x4
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_OM_INSTANT_KEY_VALUE_REQ
    {
    public:
        CPacket_C2S_SET_OM_INSTANT_KEY_VALUE_REQ();
        s32 WritePacket(CPacket* pPacket, const COmData& in_Data);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const COmData& Data() const;
        COmData& Data();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        COmData m_Data;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x18
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_ONLINE_STATUS_REQ
    {
    public:
        CPacket_C2S_SET_ONLINE_STATUS_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_StatusID, b8 in_IsSaveSetting);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 StatusID() const;
        b8 IsSaveSetting() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucStatusID;  // offset: 0x2
        b8 m_bIsSaveSetting;  // offset: 0x3
        bool m_bIsReceived;  // offset: 0x4
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_PAWN_ABILITY_REQ
    {
    public:
        CPacket_C2S_SET_PAWN_ABILITY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo, u32 in_AbilityID, u8 in_AbilityLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(205)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Job) != 0) {
                                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                                    if (::nPacket::Write(*pPacket, in_AbilityID) != 0) {
                                        if (::nPacket::Write(*pPacket, in_AbilityLv) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 Job() const;
        u8 SlotNo() const;
        u32 AbilityID() const;
        u8 AbilityLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucJob;  // offset: 0x8
        u8 m_ucSlotNo;  // offset: 0x9
        u32 m_unAbilityID;  // offset: 0xc
        u8 m_ucAbilityLv;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x11
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_PAWN_PROFILE_COMMENT_REQ
    {
    public:
        CPacket_C2S_SET_PAWN_PROFILE_COMMENT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId, const char* in_strComment);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        const char* Comment() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        MtString m_wstrComment;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_PAWN_PROFILE_REQ
    {
    public:
        CPacket_C2S_SET_PAWN_PROFILE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnId, const CArisenProfile& in_ProfileInfo, const char* in_strComment) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(265)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                            if (::nPacket::Write(*pPacket, in_ProfileInfo.m_ucBackgroundID) != 0) {
                                if (::nPacket::Write(*pPacket, in_ProfileInfo.m_Title.m_unUid) != 0) {
                                    if (::nPacket::Write(*pPacket, in_ProfileInfo.m_Title.m_unIndex) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        if (::nPacket::Write(*pPacket, in_ProfileInfo.m_usMotionID) != 0) {
                                            if (::nPacket::Write(*pPacket, in_ProfileInfo.m_unMotionFrameNo) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                if (::nPacket::Write(*pPacket, in_strComment) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                    return 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnId() const;
        const CArisenProfile& ProfileInfo() const;
        CArisenProfile& ProfileInfo();
        const char* Comment() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnId;  // offset: 0x4
        CArisenProfile m_ProfileInfo;  // offset: 0x8
        MtString m_wstrComment;  // offset: 0x30
        bool m_bIsReceived;  // offset: 0x38
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_PAWN_SKILL_REQ
    {
    public:
        CPacket_C2S_SET_PAWN_SKILL_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo, u32 in_SkillID, u8 in_SkillLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(204)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Job) != 0) {
                                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                                    if (::nPacket::Write(*pPacket, in_SkillID) != 0) {
                                        if (::nPacket::Write(*pPacket, in_SkillLv) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 Job() const;
        u8 SlotNo() const;
        u32 SkillID() const;
        u8 SkillLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucJob;  // offset: 0x8
        u8 m_ucSlotNo;  // offset: 0x9
        u32 m_unSkillID;  // offset: 0xc
        u8 m_ucSkillLv;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x11
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_PRESET_ABILITY_LIST_REQ
    {
    public:
        CPacket_C2S_SET_PRESET_ABILITY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_PresetNo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 PresetNo() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucPresetNo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_PRESET_ABILITY_NAME_REQ
    {
    public:
        CPacket_C2S_SET_PRESET_ABILITY_NAME_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_PresetNo, const char* in_strPresetName);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 PresetNo() const;
        const char* PresetName() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucPresetNo;  // offset: 0x2
        MtString m_wstrPresetName;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_PRIORITY_QUEST_REQ
    {
    public:
        CPacket_C2S_SET_PRIORITY_QUEST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_QuestScheduleId);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 QuestScheduleId() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unQuestScheduleId;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_RAID_BOSS_INFO_REQ
    {
    public:
        CPacket_C2S_SET_RAID_BOSS_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, const CRaidBossUploadInfo& in_UploadInfo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CRaidBossUploadInfo& UploadInfo() const;
        CRaidBossUploadInfo& UploadInfo();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CRaidBossUploadInfo m_UploadInfo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x40
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_SHORTCUT_LIST_REQ
    {
    public:
        CPacket_C2S_SET_SHORTCUT_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataShortCut>& in_ShortcutList) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(357)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        u32 t0 = in_ShortcutList.mLength;
                        if (t0 <= in_ShortcutList.mBufsiz) {
                            s32 t1 = ::nPacket::Write(*pPacket, t0);
                            if (t1 > 0) {
                                for (u32 t2 = 0; t2 < t0; ++t2) {
                                    ::nPacket::Write(*pPacket, *static_cast<CDataShortCut*>(in_ShortcutList.mpArray[t2]));
                                }
                            }
                            if (t1 != 0) {
                                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                return 1;
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataShortCut>& ShortcutList() const;
        MtTypedArray<CDataShortCut>& ShortcutList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataShortCut> m_ShortcutList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_SKILL_REQ
    {
    public:
        CPacket_C2S_SET_SKILL_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_Job, u8 in_SlotNo, u32 in_SkillID, u8 in_SkillLv) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(202)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_Job) != 0) {
                            if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_SkillID) != 0) {
                                    if (::nPacket::Write(*pPacket, in_SkillLv) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 Job() const;
        u8 SlotNo() const;
        u32 SkillID() const;
        u8 SkillLv() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucJob;  // offset: 0x2
        u8 m_ucSlotNo;  // offset: 0x3
        u32 m_unSkillID;  // offset: 0x4
        u8 m_ucSkillLv;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SET_WORLD_INFO_REQ
    {
    public:
        CPacket_C2S_SET_WORLD_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_WorldID, const CWorldInfo& in_WorldInfo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 WorldID() const;
        const CWorldInfo& WorldInfo() const;
        CWorldInfo& WorldInfo();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unWorldID;  // offset: 0x4
        CWorldInfo m_WorldInfo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x68
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ
    {
    public:
        CPacket_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_STAMP_BONUS_CHECK_REQ
    {
    public:
        CPacket_C2S_STAMP_BONUS_CHECK_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_STAMP_BONUS_GET_LIST_REQ
    {
    public:
        CPacket_C2S_STAMP_BONUS_GET_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_STAMP_BONUS_RECIEVE_REQ
    {
    public:
        CPacket_C2S_STAMP_BONUS_RECIEVE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_BonusType);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 BonusType() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucBonusType;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_START_ATTACH_ELEMENT_REQ
    {
    public:
        CPacket_C2S_START_ATTACH_ELEMENT_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftElement>& in_CraftElementList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
            s32 b6_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b6_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(348)) == 0) {
                    b6_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b6_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_strEquipItemUID) == 0) {
                            b6_11 = 0;
                        } else {
                            u32 v0_11 = in_CraftElementList.::MtArray::mLength;
                            if (in_CraftElementList.::MtArray::mBufsiz < v0_11) {
                                b6_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_11);
                                if (t0 > 0) {
                                    if (v0_11 != 0) {
                                        for (unsigned int i0_9 = 0;;) {
                                            MtObject* t1 = in_CraftElementList.::MtArray::mpArray[i0_9];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCraftElement*>(t1)->m_wstrItemUID) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCraftElement*>(t1)->m_ucSlotNo) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                }
                                            }
                                            if (v0_11 != (i0_9 + 1u)) {
                                                i0_9 = i0_9 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 != 0) {
                                    if (::nPacket::Write(*pPacket, in_CraftMainPawnID) == 0) {
                                        b6_11 = 0;
                                    } else {
                                        u32 v3_10 = in_CraftSupportPawnIDList.::MtArray::mLength;
                                        if (in_CraftSupportPawnIDList.::MtArray::mBufsiz < v3_10) {
                                            b6_11 = 0;
                                        } else {
                                            int t2 = ::nPacket::Write(*pPacket, v3_10);
                                            if (t2 > 0) {
                                                if (v3_10 != 0) {
                                                    for (unsigned int i3_9 = 0;;) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.::MtArray::mpArray[i3_9])->m_unPawnID) != 0) {
                                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        }
                                                        if (v3_10 != (i3_9 + 1u)) {
                                                            i3_9 = i3_9 + 1u;
                                                        } else {
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                            if (t2 == 0) {
                                                b6_11 = 0;
                                            } else {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                b6_11 = 1;
                                            }
                                        }
                                    }
                                } else {
                                    b6_11 = 0;
                                }
                            }
                        }
                    }
                }
            }
            return b6_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* EquipItemUID() const;
        const MtTypedArray<CDataCraftElement>& CraftElementList() const;
        MtTypedArray<CDataCraftElement>& CraftElementList();
        u32 CraftMainPawnID() const;
        const MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList() const;
        MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrEquipItemUID;  // offset: 0x8
        MtTypedArray<CDataCraftElement> m_CraftElementList;  // offset: 0x10
        u32 m_unCraftMainPawnID;  // offset: 0x30
        MtTypedArray<CDataCraftSupportPawnID> m_CraftSupportPawnIDList;  // offset: 0x38
        bool m_bIsReceived;  // offset: 0x58
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_START_CRAFT_REQ
    {
    public:
        CPacket_C2S_START_CRAFT_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_RecipeID, const MtTypedArray<CDataCraftMaterial>& in_CraftMaterialList, const char* in_strToppingUID, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList, u32 in_CreateCount) {
            s32 b6_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b6_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(343)) == 0) {
                    b6_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b6_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_RecipeID) == 0) {
                            b6_11 = 0;
                        } else {
                            u32 v0_11 = in_CraftMaterialList.::MtArray::mLength;
                            if (in_CraftMaterialList.::MtArray::mBufsiz < v0_11) {
                                b6_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_11);
                                if (t0 > 0) {
                                    if (v0_11 != 0) {
                                        for (unsigned int i0_9 = 0;;) {
                                            MtObject* t1 = in_CraftMaterialList.::MtArray::mpArray[i0_9];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCraftMaterial*>(t1)->m_wstrItemUID) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCraftMaterial*>(t1)->m_unItemNum) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                }
                                            }
                                            if (v0_11 != (i0_9 + 1u)) {
                                                i0_9 = i0_9 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 != 0) {
                                    if (::nPacket::Write(*pPacket, in_strToppingUID) == 0) {
                                        b6_11 = 0;
                                    } else {
                                        if (::nPacket::Write(*pPacket, in_CraftMainPawnID) == 0) {
                                            b6_11 = 0;
                                        } else {
                                            u32 v3_10 = in_CraftSupportPawnIDList.::MtArray::mLength;
                                            if (in_CraftSupportPawnIDList.::MtArray::mBufsiz < v3_10) {
                                                b6_11 = 0;
                                            } else {
                                                int t2 = ::nPacket::Write(*pPacket, v3_10);
                                                if (t2 > 0) {
                                                    if (v3_10 != 0) {
                                                        for (unsigned int i3_9 = 0;;) {
                                                            if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.::MtArray::mpArray[i3_9])->m_unPawnID) != 0) {
                                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                            }
                                                            if (v3_10 != (i3_9 + 1u)) {
                                                                i3_9 = i3_9 + 1u;
                                                            } else {
                                                                break;
                                                            }
                                                        }
                                                    }
                                                }
                                                if (t2 == 0) {
                                                    b6_11 = 0;
                                                } else {
                                                    if (::nPacket::Write(*pPacket, in_CreateCount) == 0) {
                                                        b6_11 = 0;
                                                    } else {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        b6_11 = 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    b6_11 = 0;
                                }
                            }
                        }
                    }
                }
            }
            return b6_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 RecipeID() const;
        const MtTypedArray<CDataCraftMaterial>& CraftMaterialList() const;
        MtTypedArray<CDataCraftMaterial>& CraftMaterialList();
        const char* ToppingUID() const;
        u32 CraftMainPawnID() const;
        const MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList() const;
        MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList();
        u32 CreateCount() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unRecipeID;  // offset: 0x4
        MtTypedArray<CDataCraftMaterial> m_CraftMaterialList;  // offset: 0x8
        MtString m_wstrToppingUID;  // offset: 0x28
        u32 m_unCraftMainPawnID;  // offset: 0x30
        MtTypedArray<CDataCraftSupportPawnID> m_CraftSupportPawnIDList;  // offset: 0x38
        u32 m_unCreateCount;  // offset: 0x58
        bool m_bIsReceived;  // offset: 0x5c
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_START_DETACH_ELEMENT_REQ
    {
    public:
        CPacket_C2S_START_DETACH_ELEMENT_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftElement>& in_CraftElementList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
            s32 b6_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b6_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(349)) == 0) {
                    b6_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b6_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_strEquipItemUID) == 0) {
                            b6_11 = 0;
                        } else {
                            u32 v0_11 = in_CraftElementList.::MtArray::mLength;
                            if (in_CraftElementList.::MtArray::mBufsiz < v0_11) {
                                b6_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_11);
                                if (t0 > 0) {
                                    if (v0_11 != 0) {
                                        for (unsigned int i0_9 = 0;;) {
                                            MtObject* t1 = in_CraftElementList.::MtArray::mpArray[i0_9];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCraftElement*>(t1)->m_wstrItemUID) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCraftElement*>(t1)->m_ucSlotNo) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                }
                                            }
                                            if (v0_11 != (i0_9 + 1u)) {
                                                i0_9 = i0_9 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 != 0) {
                                    if (::nPacket::Write(*pPacket, in_CraftMainPawnID) == 0) {
                                        b6_11 = 0;
                                    } else {
                                        u32 v3_10 = in_CraftSupportPawnIDList.::MtArray::mLength;
                                        if (in_CraftSupportPawnIDList.::MtArray::mBufsiz < v3_10) {
                                            b6_11 = 0;
                                        } else {
                                            int t2 = ::nPacket::Write(*pPacket, v3_10);
                                            if (t2 > 0) {
                                                if (v3_10 != 0) {
                                                    for (unsigned int i3_9 = 0;;) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.::MtArray::mpArray[i3_9])->m_unPawnID) != 0) {
                                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        }
                                                        if (v3_10 != (i3_9 + 1u)) {
                                                            i3_9 = i3_9 + 1u;
                                                        } else {
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                            if (t2 == 0) {
                                                b6_11 = 0;
                                            } else {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                b6_11 = 1;
                                            }
                                        }
                                    }
                                } else {
                                    b6_11 = 0;
                                }
                            }
                        }
                    }
                }
            }
            return b6_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* EquipItemUID() const;
        const MtTypedArray<CDataCraftElement>& CraftElementList() const;
        MtTypedArray<CDataCraftElement>& CraftElementList();
        u32 CraftMainPawnID() const;
        const MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList() const;
        MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrEquipItemUID;  // offset: 0x8
        MtTypedArray<CDataCraftElement> m_CraftElementList;  // offset: 0x10
        u32 m_unCraftMainPawnID;  // offset: 0x30
        MtTypedArray<CDataCraftSupportPawnID> m_CraftSupportPawnIDList;  // offset: 0x38
        bool m_bIsReceived;  // offset: 0x58
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ
    {
    public:
        CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, u8 in_Color, const MtTypedArray<CDataCraftColorant>& in_CraftColorantList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(350)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_strEquipItemUID) != 0) {
                            if (::nPacket::Write(*pPacket, in_Color) != 0) {
                                u32 t0 = in_CraftColorantList.mLength;
                                if (t0 <= in_CraftColorantList.mBufsiz) {
                                    s32 t1 = ::nPacket::Write(*pPacket, t0);
                                    if (t1 > 0 && t0 != 0) {
                                        for (u32 t2 = 0; t2 < t0; ++t2) {
                                            CDataCraftColorant* t3 = static_cast<CDataCraftColorant*>(in_CraftColorantList.mpArray[t2]);
                                            if (::nPacket::Write(*pPacket, t3->m_wstrItemUID) != 0) {
                                                if (::nPacket::Write(*pPacket, t3->m_ucItemNum) != 0) {
                                                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                                }
                                            }
                                        }
                                    }
                                    if (t1 == 0) {
                                        return 0;
                                    }
                                    if (::nPacket::Write(*pPacket, in_CraftMainPawnID) != 0) {
                                        u32 t4 = in_CraftSupportPawnIDList.mLength;
                                        if (t4 <= in_CraftSupportPawnIDList.mBufsiz) {
                                            s32 t5 = ::nPacket::Write(*pPacket, t4);
                                            if (t5 > 0 && t4 != 0) {
                                                for (u32 t6 = 0; t6 < t4; ++t6) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.mpArray[t6])->m_unPawnID) != 0) {
                                                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                                    }
                                                }
                                            }
                                            if (t5 != 0) {
                                                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                                return 1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* EquipItemUID() const;
        u8 Color() const;
        const MtTypedArray<CDataCraftColorant>& CraftColorantList() const;
        MtTypedArray<CDataCraftColorant>& CraftColorantList();
        u32 CraftMainPawnID() const;
        const MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList() const;
        MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrEquipItemUID;  // offset: 0x8
        u8 m_ucColor;  // offset: 0x10
        MtTypedArray<CDataCraftColorant> m_CraftColorantList;  // offset: 0x18
        u32 m_unCraftMainPawnID;  // offset: 0x38
        MtTypedArray<CDataCraftSupportPawnID> m_CraftSupportPawnIDList;  // offset: 0x40
        bool m_bIsReceived;  // offset: 0x60
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_START_EQUIP_GRADE_UP_REQ
    {
    public:
        CPacket_C2S_START_EQUIP_GRADE_UP_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftMaterial>& in_CraftMaterialList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
            s32 b6_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b6_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(347)) == 0) {
                    b6_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b6_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_strEquipItemUID) == 0) {
                            b6_11 = 0;
                        } else {
                            u32 v0_11 = in_CraftMaterialList.::MtArray::mLength;
                            if (in_CraftMaterialList.::MtArray::mBufsiz < v0_11) {
                                b6_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_11);
                                if (t0 > 0) {
                                    if (v0_11 != 0) {
                                        for (unsigned int i0_9 = 0;;) {
                                            MtObject* t1 = in_CraftMaterialList.::MtArray::mpArray[i0_9];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCraftMaterial*>(t1)->m_wstrItemUID) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCraftMaterial*>(t1)->m_unItemNum) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                }
                                            }
                                            if (v0_11 != (i0_9 + 1u)) {
                                                i0_9 = i0_9 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 != 0) {
                                    if (::nPacket::Write(*pPacket, in_CraftMainPawnID) == 0) {
                                        b6_11 = 0;
                                    } else {
                                        u32 v3_10 = in_CraftSupportPawnIDList.::MtArray::mLength;
                                        if (in_CraftSupportPawnIDList.::MtArray::mBufsiz < v3_10) {
                                            b6_11 = 0;
                                        } else {
                                            int t2 = ::nPacket::Write(*pPacket, v3_10);
                                            if (t2 > 0) {
                                                if (v3_10 != 0) {
                                                    for (unsigned int i3_9 = 0;;) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.::MtArray::mpArray[i3_9])->m_unPawnID) != 0) {
                                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        }
                                                        if (v3_10 != (i3_9 + 1u)) {
                                                            i3_9 = i3_9 + 1u;
                                                        } else {
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                            if (t2 == 0) {
                                                b6_11 = 0;
                                            } else {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                b6_11 = 1;
                                            }
                                        }
                                    }
                                } else {
                                    b6_11 = 0;
                                }
                            }
                        }
                    }
                }
            }
            return b6_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* EquipItemUID() const;
        const MtTypedArray<CDataCraftMaterial>& CraftMaterialList() const;
        MtTypedArray<CDataCraftMaterial>& CraftMaterialList();
        u32 CraftMainPawnID() const;
        const MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList() const;
        MtTypedArray<CDataCraftSupportPawnID>& CraftSupportPawnIDList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrEquipItemUID;  // offset: 0x8
        MtTypedArray<CDataCraftMaterial> m_CraftMaterialList;  // offset: 0x10
        u32 m_unCraftMainPawnID;  // offset: 0x30
        MtTypedArray<CDataCraftSupportPawnID> m_CraftSupportPawnIDList;  // offset: 0x38
        bool m_bIsReceived;  // offset: 0x58
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_STAY_INN_REQ
    {
    public:
        CPacket_C2S_STAY_INN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_InnID, u32 in_Price, u32 in_HpMax, const MtTypedArray<CDataPawnHp>& in_PawnHpMaxList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(231)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_InnID) == 0) {
                            b3_11 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_Price) == 0) {
                                b3_11 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_HpMax) == 0) {
                                    b3_11 = 0;
                                } else {
                                    u32 v0_11 = in_PawnHpMaxList.::MtArray::mLength;
                                    if (in_PawnHpMaxList.::MtArray::mBufsiz < v0_11) {
                                        b3_11 = 0;
                                    } else {
                                        int t0 = ::nPacket::Write(*pPacket, v0_11);
                                        if (t0 > 0) {
                                            if (v0_11 != 0) {
                                                for (unsigned int i0_3 = 0;;) {
                                                    MtObject* t1 = in_PawnHpMaxList.::MtArray::mpArray[i0_3];
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataPawnHp*>(t1)->m_unPawnId) != 0) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataPawnHp*>(t1)->m_unHp) != 0) {
                                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        }
                                                    }
                                                    if (v0_11 != (i0_3 + 1u)) {
                                                        i0_3 = i0_3 + 1u;
                                                    } else {
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                        if (t0 == 0) {
                                            b3_11 = 0;
                                        } else {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                            b3_11 = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 InnID() const;
        u32 Price() const;
        u32 HpMax() const;
        const MtTypedArray<CDataPawnHp>& PawnHpMaxList() const;
        MtTypedArray<CDataPawnHp>& PawnHpMaxList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unInnID;  // offset: 0x4
        u32 m_unPrice;  // offset: 0x8
        u32 m_unHpMax;  // offset: 0xc
        MtTypedArray<CDataPawnHp> m_PawnHpMaxList;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ
    {
    public:
        CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Price, u32 in_HpMax, const MtTypedArray<CDataPawnHp>& in_PawnHpMaxList) {
            s32 b3_12;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(236)) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_12 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_Price) == 0) {
                            b3_12 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_HpMax) == 0) {
                                b3_12 = 0;
                            } else {
                                u32 v0_3 = in_PawnHpMaxList.::MtArray::mLength;
                                if (in_PawnHpMaxList.::MtArray::mBufsiz < v0_3) {
                                    b3_12 = 0;
                                } else {
                                    int t0 = ::nPacket::Write(*pPacket, v0_3);
                                    if (t0 > 0) {
                                        if (v0_3 != 0) {
                                            for (unsigned int i0_11 = 0;;) {
                                                MtObject* t1 = in_PawnHpMaxList.::MtArray::mpArray[i0_11];
                                                if (::nPacket::Write(*pPacket, static_cast<CDataPawnHp*>(t1)->m_unPawnId) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataPawnHp*>(t1)->m_unHp) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                    }
                                                }
                                                if (v0_3 != (i0_11 + 1u)) {
                                                    i0_11 = i0_11 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t0 == 0) {
                                        b3_12 = 0;
                                    } else {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        b3_12 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return b3_12;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Price() const;
        u32 HpMax() const;
        const MtTypedArray<CDataPawnHp>& PawnHpMaxList() const;
        MtTypedArray<CDataPawnHp>& PawnHpMaxList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPrice;  // offset: 0x4
        u32 m_unHpMax;  // offset: 0x8
        MtTypedArray<CDataPawnHp> m_PawnHpMaxList;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SUPPORT_POINT_GET_RATE_REQ
    {
    public:
        CPacket_C2S_SUPPORT_POINT_GET_RATE_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SUPPORT_POINT_USE_REQ
    {
    public:
        CPacket_C2S_SUPPORT_POINT_USE_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataUseSupportPoint>& in_UsePointList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(505)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        u32 v0_9 = in_UsePointList.::MtArray::mLength;
                        if (in_UsePointList.::MtArray::mBufsiz < v0_9) {
                            b3_11 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_9);
                            if (t0 > 0) {
                                if (v0_9 != 0) {
                                    for (unsigned int i0_10 = 0;;) {
                                        MtObject* t1 = in_UsePointList.::MtArray::mpArray[i0_10];
                                        if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_ucStatusType) != 0) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_ucCharType) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_ucJobType) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_unUsePoint) != 0) {
                                                        if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_unCharID) != 0) {
                                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        if (v0_9 != (i0_10 + 1u)) {
                                            i0_10 = i0_10 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_11 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                b3_11 = 1;
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataUseSupportPoint>& UsePointList() const;
        MtTypedArray<CDataUseSupportPoint>& UsePointList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataUseSupportPoint> m_UsePointList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SYSTEM_MAIL_DELETE_REQ
    {
    public:
        CPacket_C2S_SYSTEM_MAIL_DELETE_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_Id);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 Id() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ
    {
    public:
        CPacket_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_Id);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 Id() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SYSTEM_MAIL_GET_ITEM_REQ
    {
    public:
        CPacket_C2S_SYSTEM_MAIL_GET_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_Id, const MtTypedArray<CDataCommonU64>& in_AttachmentIdList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 Id() const;
        const MtTypedArray<CDataCommonU64>& AttachmentIdList() const;
        MtTypedArray<CDataCommonU64>& AttachmentIdList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullId;  // offset: 0x8
        MtTypedArray<CDataCommonU64> m_AttachmentIdList;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x30
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ
    {
    public:
        CPacket_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_Offset, u32 in_Num);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 Offset() const;
        u32 Num() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unOffset;  // offset: 0x4
        u32 m_unNum;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ
    {
    public:
        CPacket_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ
    {
    public:
        CPacket_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_SYSTEM_MAIL_GET_TEXT_REQ
    {
    public:
        CPacket_C2S_SYSTEM_MAIL_GET_TEXT_REQ();
        s32 WritePacket(CPacket* pPacket, u64 in_Id);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u64 Id() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u64 m_ullId;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ
    {
    public:
        CPacket_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_TRANING_ROOM_SET_ENEMY_REQ
    {
    public:
        CPacket_C2S_TRANING_ROOM_SET_ENEMY_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_ID, u32 in_LV);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 ID() const;
        u32 LV() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unID;  // offset: 0x4
        u32 m_unLV;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0xc
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ
    {
    public:
        CPacket_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_CharacterShareRange, u8 in_PawnShareRange);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 CharacterShareRange() const;
        u8 PawnShareRange() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucCharacterShareRange;  // offset: 0x2
        u8 m_ucPawnShareRange;  // offset: 0x3
        bool m_bIsReceived;  // offset: 0x4
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ
    {
    public:
        CPacket_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_UpdateType, const CEditInfo& in_EditInfo);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 UpdateType() const;
        const CEditInfo& EditInfo() const;
        CEditInfo& EditInfo();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucUpdateType;  // offset: 0x2
        CEditInfo m_EditInfo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x90
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_EQUIP_PRESET_NAME_REQ
    {
    public:
        CPacket_C2S_UPDATE_EQUIP_PRESET_NAME_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PresetNo, const char* in_strPresetName);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PresetNo() const;
        const char* PresetName() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPresetNo;  // offset: 0x4
        MtString m_wstrPresetName;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_EQUIP_PRESET_REQ
    {
    public:
        CPacket_C2S_UPDATE_EQUIP_PRESET_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PresetNo, u32 in_PawnID, u32 in_Type, const char* in_strPresetName) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(320)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_PresetNo) != 0) {
                            if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                                if (::nPacket::Write(*pPacket, in_Type) != 0) {
                                    if (::nPacket::Write(*pPacket, in_strPresetName) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PresetNo() const;
        u32 PawnID() const;
        u32 Type() const;
        const char* PresetName() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPresetNo;  // offset: 0x4
        u32 m_unPawnID;  // offset: 0x8
        u32 m_unType;  // offset: 0xc
        MtString m_wstrPresetName;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x18
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_EXP_MODE_REQ
    {
    public:
        CPacket_C2S_UPDATE_EXP_MODE_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataJobExpMode>& in_UpdateExpModeList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataJobExpMode>& UpdateExpModeList() const;
        MtTypedArray<CDataJobExpMode>& UpdateExpModeList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataJobExpMode> m_UpdateExpModeList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ
    {
    public:
        CPacket_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_Hide);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 Hide() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bHide;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ
    {
    public:
        CPacket_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_Hide);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 Hide() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bHide;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ
    {
    public:
        CPacket_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_Hide);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 Hide() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bHide;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ
    {
    public:
        CPacket_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ();
        s32 WritePacket(CPacket* pPacket, b8 in_Hide);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        b8 Hide() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        b8 m_bHide;  // offset: 0x2
        bool m_bIsReceived;  // offset: 0x3
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_LAST_BASE_NTC
    {
    public:
        CPacket_C2S_UPDATE_LAST_BASE_NTC();
        s32 WritePacket(CPacket* pPacket, u32 in_BaseID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 BaseID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unBaseID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ
    {
    public:
        CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_SlotNo, u8 in_UpdateType, const CEditInfo& in_EditInfo) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(481)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                            if (::nPacket::Write(*pPacket, in_UpdateType) != 0) {
                                if (::nPacket::Write(*pPacket, in_EditInfo) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 SlotNo() const;
        u8 UpdateType() const;
        const CEditInfo& EditInfo() const;
        CEditInfo& EditInfo();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucSlotNo;  // offset: 0x2
        u8 m_ucUpdateType;  // offset: 0x3
        CEditInfo m_EditInfo;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x90
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ
    {
    public:
        CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataPawnReaction>& in_PawnReactionList) {
            s32 b3_11;
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, static_cast<u16>(68)) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_PawnID) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_9 = in_PawnReactionList.::MtArray::mLength;
                            if (in_PawnReactionList.::MtArray::mBufsiz < v0_9) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_9);
                                if (t0 > 0) {
                                    if (v0_9 != 0) {
                                        for (unsigned int i0_10 = 0;;) {
                                            MtObject* t1 = in_PawnReactionList.::MtArray::mpArray[i0_10];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataPawnReaction*>(t1)->m_ucReactionType) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataPawnReaction*>(t1)->m_unMotionNo) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                                }
                                            }
                                            if (v0_9 != (i0_10 + 1u)) {
                                                i0_10 = i0_10 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
            return b3_11;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        const MtTypedArray<CDataPawnReaction>& PawnReactionList() const;
        MtTypedArray<CDataPawnReaction>& PawnReactionList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        MtTypedArray<CDataPawnReaction> m_PawnReactionList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_UPDATE_PAWN_SHARE_RANGE_REQ
    {
    public:
        CPacket_C2S_UPDATE_PAWN_SHARE_RANGE_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_ShareRange);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 PawnID() const;
        u8 ShareRange() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unPawnID;  // offset: 0x4
        u8 m_ucShareRange;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x9
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_URL_GET_LIST_REQ
    {
    public:
        CPacket_C2S_URL_GET_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_USER_LIST_MAX_NUM_REQ
    {
    public:
        CPacket_C2S_USER_LIST_MAX_NUM_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_MaxNum);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 MaxNum() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unMaxNum;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_USE_BAG_ITEM_REQ
    {
    public:
        CPacket_C2S_USE_BAG_ITEM_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strUID, u32 in_Num);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* UID() const;
        u32 Num() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrUID;  // offset: 0x8
        u32 m_unNum;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x14
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_USE_JOB_ITEMS_REQ
    {
    public:
        CPacket_C2S_USE_JOB_ITEMS_REQ();
        s32 WritePacket(CPacket* pPacket, const MtTypedArray<CDataItemUIDList>& in_ItemUIDList);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const MtTypedArray<CDataItemUIDList>& ItemUIDList() const;
        MtTypedArray<CDataItemUIDList>& ItemUIDList();
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtTypedArray<CDataItemUIDList> m_ItemUIDList;  // offset: 0x8
        bool m_bIsReceived;  // offset: 0x28
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_WARP_END_NTC
    {
    public:
        CPacket_C2S_WARP_END_NTC();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_WARP_REQ
    {
    public:
        CPacket_C2S_WARP_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CurrentPointID, u32 in_DestPointID, u32 in_Price) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(162)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CurrentPointID) != 0) {
                            if (::nPacket::Write(*pPacket, in_DestPointID) != 0) {
                                if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CurrentPointID() const;
        u32 DestPointID() const;
        u32 Price() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCurrentPointID;  // offset: 0x4
        u32 m_unDestPointID;  // offset: 0x8
        u32 m_unPrice;  // offset: 0xc
        bool m_bIsReceived;  // offset: 0x10
    };
}  // namespace nUserSession

namespace nUserSession {
    class CPacket_C2S_WEATHER_FORECAST_GET_REQ
    {
    public:
        CPacket_C2S_WEATHER_FORECAST_GET_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nUserSession

inline nUserSession::CPacket_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ::CPacket_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ::CPacket_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ::CPacket_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ::CPacket_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_ACTIVATE_JOB_ORDER_REQ::CPacket_C2S_ACTIVATE_JOB_ORDER_REQ() {
    this->m_ucRewardLv = 0;
    this->m_bIsReceived = false;
    this->m_usError = 0;
    this->m_ucJobID = 0;
    this->m_ucRewardType = 0;
    this->m_unRewardNo = 0;
}

inline nUserSession::CPacket_C2S_APPLY_FRIEND_REQ::CPacket_C2S_APPLY_FRIEND_REQ() {
}

inline nUserSession::CPacket_C2S_APPROVE_FRIEND_REQ::CPacket_C2S_APPROVE_FRIEND_REQ() {
}

inline nUserSession::CPacket_C2S_AREA_CHANGE_REQ::CPacket_C2S_AREA_CHANGE_REQ() {
}

inline nUserSession::CPacket_C2S_AREA_RANK_UP_REQ::CPacket_C2S_AREA_RANK_UP_REQ() {
}

inline nUserSession::CPacket_C2S_BAZAAR_CANCEL_REQ::CPacket_C2S_BAZAAR_CANCEL_REQ() {
}

inline nUserSession::CPacket_C2S_BAZAAR_GET_CHARACTER_LIST_REQ::CPacket_C2S_BAZAAR_GET_CHARACTER_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ::CPacket_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ() {
}

inline nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ::CPacket_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_INFO_REQ::CPacket_C2S_BAZAAR_GET_ITEM_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ::CPacket_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ() {
}

inline nUserSession::CPacket_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ::CPacket_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ() {
}

inline nUserSession::CPacket_C2S_BAZAAR_RE_EXHIBIT_REQ::CPacket_C2S_BAZAAR_RE_EXHIBIT_REQ() {
}

inline nUserSession::CPacket_C2S_BOX_GACHA_DRAW_INFO_REQ::CPacket_C2S_BOX_GACHA_DRAW_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_BOX_GACHA_LIST_REQ::CPacket_C2S_BOX_GACHA_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_BOX_GACHA_RESET_REQ::CPacket_C2S_BOX_GACHA_RESET_REQ() {
}

inline nUserSession::CPacket_C2S_BUY_AREA_QUEST_HINT_REQ::CPacket_C2S_BUY_AREA_QUEST_HINT_REQ() {
}

inline nUserSession::CPacket_C2S_BUY_SHOP_GOODS_REQ::CPacket_C2S_BUY_SHOP_GOODS_REQ() {
    this->m_usError = 0;
    this->m_unGoodsIndex = 0;
    this->m_unNum = 0;
    this->m_ucStorageType = 0;
    this->m_unPrice = 0;
    this->m_bIsReceived = false;
}

inline nUserSession::CPacket_C2S_CANCEL_CRAFT_REQ::CPacket_C2S_CANCEL_CRAFT_REQ() {
}

inline nUserSession::CPacket_C2S_CANCEL_FRIEND_APPLICATION_REQ::CPacket_C2S_CANCEL_FRIEND_APPLICATION_REQ() {
}

inline nUserSession::CPacket_C2S_CANCEL_PRIORITY_QUEST_REQ::CPacket_C2S_CANCEL_PRIORITY_QUEST_REQ() {
}

inline nUserSession::CPacket_C2S_CHANGE_CAP_TO_GP_REQ::CPacket_C2S_CHANGE_CAP_TO_GP_REQ() {
}

inline nUserSession::CPacket_C2S_CHANGE_JOB_REQ::CPacket_C2S_CHANGE_JOB_REQ() {
}

inline nUserSession::CPacket_C2S_CHANGE_PAWN_JOB_REQ::CPacket_C2S_CHANGE_PAWN_JOB_REQ() {
}

inline nUserSession::CPacket_C2S_CHARACTER_DEAD_NOTICE::CPacket_C2S_CHARACTER_DEAD_NOTICE() {
}

inline nUserSession::CPacket_C2S_CHARACTER_DOWN_CANCEL_NOTICE::CPacket_C2S_CHARACTER_DOWN_CANCEL_NOTICE() {
}

inline nUserSession::CPacket_C2S_CHARACTER_DOWN_NOTICE::CPacket_C2S_CHARACTER_DOWN_NOTICE() {
}

inline nUserSession::CPacket_C2S_CHARACTER_GOLDEN_REVIVE_REQ::CPacket_C2S_CHARACTER_GOLDEN_REVIVE_REQ() {
}

inline nUserSession::CPacket_C2S_CHARACTER_PENALTY_REVIVE_REQ::CPacket_C2S_CHARACTER_PENALTY_REVIVE_REQ() {
}

inline nUserSession::CPacket_C2S_CHARACTER_POINT_REVIVE_REQ::CPacket_C2S_CHARACTER_POINT_REVIVE_REQ() {
}

inline nUserSession::CPacket_C2S_CHARACTER_START_BAD_STATUS_NOTICE::CPacket_C2S_CHARACTER_START_BAD_STATUS_NOTICE() {
}

inline nUserSession::CPacket_C2S_CHARGE_REVIVE_POINT_REQ::CPacket_C2S_CHARGE_REVIVE_POINT_REQ() {
}

inline nUserSession::CPacket_C2S_CHECK_QUEST_DISTRIBUTION_REQ::CPacket_C2S_CHECK_QUEST_DISTRIBUTION_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_APPROVE_JOIN_REQ::CPacket_C2S_CLAN_APPROVE_JOIN_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_BASE_GET_INFO_REQ::CPacket_C2S_CLAN_BASE_GET_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_BASE_RELEASE_REQ::CPacket_C2S_CLAN_BASE_RELEASE_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_CANCEL_JOIN_REQ::CPacket_C2S_CLAN_CANCEL_JOIN_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_CONCIERGE_GET_LIST_REQ::CPacket_C2S_CLAN_CONCIERGE_GET_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_CONCIERGE_UPDATE_REQ::CPacket_C2S_CLAN_CONCIERGE_UPDATE_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_EXPEL_MEMBER_REQ::CPacket_C2S_CLAN_EXPEL_MEMBER_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_GET_HISTORY_REQ::CPacket_C2S_CLAN_GET_HISTORY_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_GET_INFO_REQ::CPacket_C2S_CLAN_GET_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ::CPacket_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_GET_MEMBER_LIST_REQ::CPacket_C2S_CLAN_GET_MEMBER_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_GET_MEMBER_NUM_REQ::CPacket_C2S_CLAN_GET_MEMBER_NUM_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_GET_MY_INFO_REQ::CPacket_C2S_CLAN_GET_MY_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ::CPacket_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_GET_MY_MEMBER_LIST_REQ::CPacket_C2S_CLAN_GET_MY_MEMBER_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_INVITE_ACCEPT_REQ::CPacket_C2S_CLAN_INVITE_ACCEPT_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_INVITE_REQ::CPacket_C2S_CLAN_INVITE_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_LEAVE_MEMBER_REQ::CPacket_C2S_CLAN_LEAVE_MEMBER_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_NEGOTIATE_MASTER_REQ::CPacket_C2S_CLAN_NEGOTIATE_MASTER_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_PARTNER_PAWN_DATA_GET_REQ::CPacket_C2S_CLAN_PARTNER_PAWN_DATA_GET_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ::CPacket_C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_REGISTER_JOIN_REQ::CPacket_C2S_CLAN_REGISTER_JOIN_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SETTING_UPDATE_REQ::CPacket_C2S_CLAN_SETTING_UPDATE_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ::CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ() {
    this->m_usError = 0;
    this->m_bIsReceived = false;
    this->m_unPermission = 0;
    this->m_unCharacterID = 0;
    this->m_unRank = 0;
}

inline nUserSession::CPacket_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ::CPacket_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ::CPacket_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ::CPacket_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ::CPacket_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_COG_GET_ID_REQ::CPacket_C2S_COG_GET_ID_REQ() {
}

inline nUserSession::CPacket_C2S_COG_GET_SESSION_KEY_REQ::CPacket_C2S_COG_GET_SESSION_KEY_REQ() {
}

inline nUserSession::CPacket_C2S_COG_LOGIN_SKIP_DISABLE_REQ::CPacket_C2S_COG_LOGIN_SKIP_DISABLE_REQ() {
}

inline nUserSession::CPacket_C2S_COG_LOGIN_SKIP_FLAG_REQ::CPacket_C2S_COG_LOGIN_SKIP_FLAG_REQ() {
}

inline nUserSession::CPacket_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ::CPacket_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ() {
}

inline nUserSession::CPacket_C2S_CRAFT_SKILL_UP_REQ::CPacket_C2S_CRAFT_SKILL_UP_REQ() {
    this->m_usError = 0;
    this->m_bIsReceived = false;
    this->m_unSkillLevel = 0;
    this->m_unPawnID = 0;
    this->m_unSkillType = 0;
}

inline nUserSession::CPacket_C2S_CYCLE_CONTENTS_PLAY_END_REQ::CPacket_C2S_CYCLE_CONTENTS_PLAY_END_REQ() {
}

inline nUserSession::CPacket_C2S_CYCLE_CONTENTS_PLAY_START_REQ::CPacket_C2S_CYCLE_CONTENTS_PLAY_START_REQ() {
}

inline nUserSession::CPacket_C2S_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_REQ::CPacket_C2S_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_REQ() {
}

inline nUserSession::CPacket_C2S_DEBUG_GET_QUEST_FLAG_REQ::CPacket_C2S_DEBUG_GET_QUEST_FLAG_REQ() {
}

inline nUserSession::CPacket_C2S_DEBUG_GET_QUEST_LAYOUT_FLAG_REQ::CPacket_C2S_DEBUG_GET_QUEST_LAYOUT_FLAG_REQ() {
}

inline nUserSession::CPacket_C2S_DEBUG_MAIN_QUEST_JUMP_REQ::CPacket_C2S_DEBUG_MAIN_QUEST_JUMP_REQ() {
}

inline nUserSession::CPacket_C2S_DEBUG_PROB_DROP_CANCEL_SET::CPacket_C2S_DEBUG_PROB_DROP_CANCEL_SET() {
}

inline nUserSession::CPacket_C2S_DEBUG_QUEST_LAYOUT_FLAG_SET::CPacket_C2S_DEBUG_QUEST_LAYOUT_FLAG_SET() {
}

inline nUserSession::CPacket_C2S_DEBUG_QUEST_RESET_ALL_REQ::CPacket_C2S_DEBUG_QUEST_RESET_ALL_REQ() {
}

inline nUserSession::CPacket_C2S_DEBUG_QUEST_RESET_REQ::CPacket_C2S_DEBUG_QUEST_RESET_REQ() {
}

inline nUserSession::CPacket_C2S_DEBUG_SET_QUEST_FLAG_REQ::CPacket_C2S_DEBUG_SET_QUEST_FLAG_REQ() {
}

inline nUserSession::CPacket_C2S_DECIDE_CHARACTER_ID_REQ::CPacket_C2S_DECIDE_CHARACTER_ID_REQ() {
}

inline nUserSession::CPacket_C2S_DECIDE_DELIVERY_ITEM_REQ::CPacket_C2S_DECIDE_DELIVERY_ITEM_REQ() {
}

inline nUserSession::CPacket_C2S_DELETE_FAVORITE_PAWN_REQ::CPacket_C2S_DELETE_FAVORITE_PAWN_REQ() {
}

inline nUserSession::CPacket_C2S_DELETE_MYPAWN_REQ::CPacket_C2S_DELETE_MYPAWN_REQ() {
}

inline nUserSession::CPacket_C2S_DLC_GET_BOUGHT_REQ::CPacket_C2S_DLC_GET_BOUGHT_REQ() {
}

inline nUserSession::CPacket_C2S_DLC_GET_HISTORY_REQ::CPacket_C2S_DLC_GET_HISTORY_REQ() {
}

inline nUserSession::CPacket_C2S_DLC_USE_REQ::CPacket_C2S_DLC_USE_REQ() {
}

inline nUserSession::CPacket_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ::CPacket_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ() {
}

inline nUserSession::CPacket_C2S_END_RETURN_PREPARE_NOTICE::CPacket_C2S_END_RETURN_PREPARE_NOTICE() {
}

inline nUserSession::CPacket_C2S_ENEMY_BREAK_REGION_NTC::CPacket_C2S_ENEMY_BREAK_REGION_NTC() {
    this->m_usError = 0;
    this->m_unSetId = 0;
    this->m_unRegionNo = 0;
    this->m_bIsReceived = false;
}

inline nUserSession::CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE::CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE() {
    this->m_usError = 0;
    this->m_bIsReceived = false;
}

inline nUserSession::CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE::CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE() {
    this->m_usError = 0;
    this->m_bIsReceived = false;
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ() {
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ() {
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_LOCK_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_LOCK_REQ() {
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ() {
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ() {
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_READY_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_READY_REQ() {
}

inline nUserSession::CPacket_C2S_EVENT_END_NTC::CPacket_C2S_EVENT_END_NTC() {
}

inline nUserSession::CPacket_C2S_EVENT_START_NTC::CPacket_C2S_EVENT_START_NTC() {
}

inline nUserSession::CPacket_C2S_FURNITURE_LIST_GET_REQ::CPacket_C2S_FURNITURE_LIST_GET_REQ() {
}

inline nUserSession::CPacket_C2S_GACHA_LIST_REQ::CPacket_C2S_GACHA_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GAME_TIME_GET_BASEINFO_REQ::CPacket_C2S_GAME_TIME_GET_BASEINFO_REQ() {
}

inline nUserSession::CPacket_C2S_GET_ABILITY_COST_REQ::CPacket_C2S_GET_ABILITY_COST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ::CPacket_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_ACQUIRABLE_NORMAL_SKILL_LIST_REQ::CPacket_C2S_GET_ACQUIRABLE_NORMAL_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ::CPacket_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ::CPacket_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_ALL_ORB_ELEMENT_LIST_REQ::CPacket_C2S_GET_ALL_ORB_ELEMENT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_BASE_INFO_LIST_REQ::CPacket_C2S_GET_AREA_BASE_INFO_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_BONUS_LIST_REQ::CPacket_C2S_GET_AREA_BONUS_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_INFO_LIST_REQ::CPacket_C2S_GET_AREA_INFO_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_MASTER_INFO_REQ::CPacket_C2S_GET_AREA_MASTER_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_POINT_DEBUG_REQ::CPacket_C2S_GET_AREA_POINT_DEBUG_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_QUEST_HINT_LIST_REQ::CPacket_C2S_GET_AREA_QUEST_HINT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_RELEASE_LIST_REQ::CPacket_C2S_GET_AREA_RELEASE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_SUPPLY_INFO_REQ::CPacket_C2S_GET_AREA_SUPPLY_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AREA_WARP_POINT_LIST_REQ::CPacket_C2S_GET_AREA_WARP_POINT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ::CPacket_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_BLACK_LIST_REQ::CPacket_C2S_GET_BLACK_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CAP_REQ::CPacket_C2S_GET_CAP_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ::CPacket_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CHARACTER_EQUIP_LIST_REQ::CPacket_C2S_GET_CHARACTER_EQUIP_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CHARACTER_PROFILE_REQ::CPacket_C2S_GET_CHARACTER_PROFILE_REQ() {
}

inline nUserSession::CPacket_C2S_GET_COMMUNICATION_SHORTCUT_LIST_REQ::CPacket_C2S_GET_COMMUNICATION_SHORTCUT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ::CPacket_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ::CPacket_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_INFO_REQ::CPacket_C2S_GET_CRAFT_PRODUCT_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_REQ::CPacket_C2S_GET_CRAFT_PRODUCT_REQ() {
    this->m_usError = 0;
    this->m_ucDebugFlag = 0;
    this->m_bIsReceived = false;
    this->m_unCraftMainPawnID = 0;
    this->m_unStorageType = 0;
}

inline nUserSession::CPacket_C2S_GET_CRAFT_PROGRESS_LIST_REQ::CPacket_C2S_GET_CRAFT_PROGRESS_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CRAFT_SETTING_REQ::CPacket_C2S_GET_CRAFT_SETTING_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CURRENT_SET_ABILITY_LIST_REQ::CPacket_C2S_GET_CURRENT_SET_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CURRENT_SET_SKILL_LIST_REQ::CPacket_C2S_GET_CURRENT_SET_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ::CPacket_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ::CPacket_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ::CPacket_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ::CPacket_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ::CPacket_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_REWARD_REQ::CPacket_C2S_GET_CYCLE_CONTENTS_REWARD_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ::CPacket_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ::CPacket_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_DISPEL_ITEM_LIST_REQ::CPacket_C2S_GET_DISPEL_ITEM_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_DISPEL_ITEM_SETTING_REQ::CPacket_C2S_GET_DISPEL_ITEM_SETTING_REQ() {
}

inline nUserSession::CPacket_C2S_GET_DROP_ITEM_LIST_REQ::CPacket_C2S_GET_DROP_ITEM_LIST_REQ() {
    this->m_usError = 0;
    this->m_unId = 0;
    this->m_bIsReceived = false;
}

inline nUserSession::CPacket_C2S_GET_END_CONTENTS_GROUP_REQ::CPacket_C2S_GET_END_CONTENTS_GROUP_REQ() {
}

inline nUserSession::CPacket_C2S_GET_EQUIP_PRESET_LIST_REQ::CPacket_C2S_GET_EQUIP_PRESET_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_FAVORITE_PAWN_LIST_REQ::CPacket_C2S_GET_FAVORITE_PAWN_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ::CPacket_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ::CPacket_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_FRIEND_LIST_REQ::CPacket_C2S_GET_FRIEND_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_GAME_SETTING_REQ::CPacket_C2S_GET_GAME_SETTING_REQ() {
}

inline nUserSession::CPacket_C2S_GET_GP_DETAIL_REQ::CPacket_C2S_GET_GP_DETAIL_REQ() {
}

inline nUserSession::CPacket_C2S_GET_GP_PERIOD_REQ::CPacket_C2S_GET_GP_PERIOD_REQ() {
}

inline nUserSession::CPacket_C2S_GET_GP_REQ::CPacket_C2S_GET_GP_REQ() {
}

inline nUserSession::CPacket_C2S_GET_INSTANT_KEY_VALUE_UL_REQ::CPacket_C2S_GET_INSTANT_KEY_VALUE_UL_REQ() {
}

inline nUserSession::CPacket_C2S_GET_JOB_CHANGE_LIST_REQ::CPacket_C2S_GET_JOB_CHANGE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ::CPacket_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ() {
}

inline nUserSession::CPacket_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ::CPacket_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ::CPacket_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LEARNED_ABILITY_LIST_REQ::CPacket_C2S_GET_LEARNED_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ::CPacket_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LEARNED_SKILL_LIST_REQ::CPacket_C2S_GET_LEARNED_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LEGEND_PAWN_LIST_REQ::CPacket_C2S_GET_LEGEND_PAWN_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LIGHT_QUEST_LIST_REQ::CPacket_C2S_GET_LIGHT_QUEST_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LOGIN_ANNOUNCEMENT_REQ::CPacket_C2S_GET_LOGIN_ANNOUNCEMENT_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LOST_PAWN_LIST_REQ::CPacket_C2S_GET_LOST_PAWN_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_LOT_QUEST_LIST_REQ::CPacket_C2S_GET_LOT_QUEST_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ::CPacket_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_GET_MAIN_QUEST_LIST_REQ::CPacket_C2S_GET_MAIN_QUEST_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_MATCHING_PROFILE_REQ::CPacket_C2S_GET_MATCHING_PROFILE_REQ() {
}

inline nUserSession::CPacket_C2S_GET_MESSAGE_SET_REQ::CPacket_C2S_GET_MESSAGE_SET_REQ() {
}

inline nUserSession::CPacket_C2S_GET_MYPAWN_DATA_REQ::CPacket_C2S_GET_MYPAWN_DATA_REQ() {
}

inline nUserSession::CPacket_C2S_GET_MYPAWN_LIST_REQ::CPacket_C2S_GET_MYPAWN_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_MY_CHARACTER_PROFILE_REQ::CPacket_C2S_GET_MY_CHARACTER_PROFILE_REQ() {
}

inline nUserSession::CPacket_C2S_GET_NORA_PAWN_LIST_REQ::CPacket_C2S_GET_NORA_PAWN_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_REQ::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_REQ() {
}

inline nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_OFFICIAL_PAWN_LIST_REQ::CPacket_C2S_GET_OFFICIAL_PAWN_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ() {
}

inline nUserSession::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_REQ::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_REQ() {
}

inline nUserSession::CPacket_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ::CPacket_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ::CPacket_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_ABILITY_COST_REQ::CPacket_C2S_GET_PAWN_ABILITY_COST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_EQUIP_LIST_REQ::CPacket_C2S_GET_PAWN_EQUIP_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_HISTORY_LIST_REQ::CPacket_C2S_GET_PAWN_HISTORY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ::CPacket_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ::CPacket_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ::CPacket_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ::CPacket_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_SET_ABILITY_LIST_REQ::CPacket_C2S_GET_PAWN_SET_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_SET_SKILL_LIST_REQ::CPacket_C2S_GET_PAWN_SET_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PAWN_TOTAL_SCORE_REQ::CPacket_C2S_GET_PAWN_TOTAL_SCORE_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ::CPacket_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PLAY_POINT_LIST_REQ::CPacket_C2S_GET_PLAY_POINT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_POST_ITEM_LIST_REQ::CPacket_C2S_GET_POST_ITEM_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PRESET_ABILITY_LIST_REQ::CPacket_C2S_GET_PRESET_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_PRIORITY_QUEST_REQ::CPacket_C2S_GET_PRIORITY_QUEST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_QUEST_COMPLETE_LIST_REQ::CPacket_C2S_GET_QUEST_COMPLETE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_QUEST_DETAIL_LIST_REQ::CPacket_C2S_GET_QUEST_DETAIL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_QUEST_LAYOUT_FLAG_REQ::CPacket_C2S_GET_QUEST_LAYOUT_FLAG_REQ() {
}

inline nUserSession::CPacket_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ::CPacket_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_QUEST_SCHEDULE_INFO_REQ::CPacket_C2S_GET_QUEST_SCHEDULE_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_GET_REAL_TIME_REQ::CPacket_C2S_GET_REAL_TIME_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RECENT_CHARACTER_LIST_REQ::CPacket_C2S_GET_RECENT_CHARACTER_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ::CPacket_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_DATA_REQ::CPacket_C2S_GET_REGISTERED_PAWN_DATA_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RELEASE_ABILITY_LIST_REQ::CPacket_C2S_GET_RELEASE_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ::CPacket_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RELEASE_SKILL_LIST_REQ::CPacket_C2S_GET_RELEASE_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RELEASE_WARP_POINT_LIST_REQ::CPacket_C2S_GET_RELEASE_WARP_POINT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RENTED_PAWN_DATA_REQ::CPacket_C2S_GET_RENTED_PAWN_DATA_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RENTED_PAWN_LIST_REQ::CPacket_C2S_GET_RENTED_PAWN_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_RETURN_LOCATION_REQ::CPacket_C2S_GET_RETURN_LOCATION_REQ() {
}

inline nUserSession::CPacket_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ::CPacket_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ() {
}

inline nUserSession::CPacket_C2S_GET_REVIVE_POINT_REQ::CPacket_C2S_GET_REVIVE_POINT_REQ() {
}

inline nUserSession::CPacket_C2S_GET_REWARD_BOX_LIST_NUM_REQ::CPacket_C2S_GET_REWARD_BOX_LIST_NUM_REQ() {
}

inline nUserSession::CPacket_C2S_GET_REWARD_BOX_LIST_REQ::CPacket_C2S_GET_REWARD_BOX_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SCREEN_SHOT_CATEGORY_REQ::CPacket_C2S_GET_SCREEN_SHOT_CATEGORY_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SERVER_LIST_REQ::CPacket_C2S_GET_SERVER_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SET_ABILITY_LIST_REQ::CPacket_C2S_GET_SET_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SET_QUEST_INFO_LIST_REQ::CPacket_C2S_GET_SET_QUEST_INFO_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SET_QUEST_LIST_REQ::CPacket_C2S_GET_SET_QUEST_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ::CPacket_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SET_SKILL_LIST_REQ::CPacket_C2S_GET_SET_SKILL_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SHOP_GOODS_LIST_REQ::CPacket_C2S_GET_SHOP_GOODS_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SHORTCUT_LIST_REQ::CPacket_C2S_GET_SHORTCUT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_SPOT_INFO_LIST_REQ::CPacket_C2S_GET_SPOT_INFO_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_STAGE_LIST_REQ::CPacket_C2S_GET_STAGE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_STAY_PRICE_REQ::CPacket_C2S_GET_STAY_PRICE_REQ() {
}

inline nUserSession::CPacket_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ::CPacket_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_TUTORIAL_QUEST_LIST_REQ::CPacket_C2S_GET_TUTORIAL_QUEST_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_USER_LIST_REQ::CPacket_C2S_GET_USER_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_WARP_POINT_LIST_REQ::CPacket_C2S_GET_WARP_POINT_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GET_WORLD_INFO_REQ::CPacket_C2S_GET_WORLD_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ::CPacket_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ::CPacket_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GP_COURSE_GET_VALID_LIST_REQ::CPacket_C2S_GP_COURSE_GET_VALID_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ::CPacket_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ() {
}

inline nUserSession::CPacket_C2S_GP_EDIT_GET_GP_PRICE_REQ::CPacket_C2S_GP_EDIT_GET_GP_PRICE_REQ() {
}

inline nUserSession::CPacket_C2S_GP_EDIT_GET_VOICE_LIST_REQ::CPacket_C2S_GP_EDIT_GET_VOICE_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_REQ::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_BUY_REQ::CPacket_C2S_GP_SHOP_DISPLAY_BUY_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ::CPacket_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ::CPacket_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_GET_BUY_HISTORY_REQ::CPacket_C2S_GP_SHOP_GET_BUY_HISTORY_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ::CPacket_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_GET_COURSE_LINEUP_REQ::CPacket_C2S_GP_SHOP_GET_COURSE_LINEUP_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_GET_ITEM_LINEUP_REQ::CPacket_C2S_GP_SHOP_GET_ITEM_LINEUP_REQ() {
}

inline nUserSession::CPacket_C2S_GP_SHOP_GET_PAWN_LINEUP_REQ::CPacket_C2S_GP_SHOP_GET_PAWN_LINEUP_REQ() {
}

inline nUserSession::CPacket_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ::CPacket_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ::CPacket_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ() {
}

inline nUserSession::CPacket_C2S_GROUP_CHAT_KICK_CHARACTER_REQ::CPacket_C2S_GROUP_CHAT_KICK_CHARACTER_REQ() {
}

inline nUserSession::CPacket_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ::CPacket_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ() {
}

inline nUserSession::CPacket_C2S_HP_RECOVERY_CHARACTER_COMPLETE_NOTICE::CPacket_C2S_HP_RECOVERY_CHARACTER_COMPLETE_NOTICE() {
}

inline nUserSession::CPacket_C2S_HP_RECOVERY_COMPLETE_NOTICE::CPacket_C2S_HP_RECOVERY_COMPLETE_NOTICE() {
}

inline nUserSession::CPacket_C2S_HP_RECOVERY_PAWN_COMPLETE_NOTICE::CPacket_C2S_HP_RECOVERY_PAWN_COMPLETE_NOTICE() {
}

inline nUserSession::CPacket_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ::CPacket_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ() {
}

inline nUserSession::CPacket_C2S_JOIN_PARTY_MYPAWN_REQ::CPacket_C2S_JOIN_PARTY_MYPAWN_REQ() {
}

inline nUserSession::CPacket_C2S_JOIN_PARTY_RENTED_PAWN_REQ::CPacket_C2S_JOIN_PARTY_RENTED_PAWN_REQ() {
}

inline nUserSession::CPacket_C2S_LEARN_NORMAL_SKILL_REQ::CPacket_C2S_LEARN_NORMAL_SKILL_REQ() {
}

inline nUserSession::CPacket_C2S_LEARN_PAWN_ABILITY_REQ::CPacket_C2S_LEARN_PAWN_ABILITY_REQ() {
    this->m_usError = 0;
    this->m_ucAbilityLv = 0;
    this->m_bIsReceived = false;
    this->m_unPawnID = 0;
    this->m_unAbilityID = 0;
}

inline nUserSession::CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ::CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ() {
    this->m_usError = 0;
    this->m_unPawnID = 0;
    this->m_ucJob = 0;
    this->m_unSkillNo = 0;
    this->m_bIsReceived = false;
}

inline nUserSession::CPacket_C2S_LEARN_PAWN_SKILL_REQ::CPacket_C2S_LEARN_PAWN_SKILL_REQ() {
    this->m_usError = 0;
    this->m_unPawnID = 0;
    this->m_ucJob = 0;
    this->m_unSkillID = 0;
    this->m_ucSkillLv = 0;
    this->m_bIsReceived = false;
}

inline nUserSession::CPacket_C2S_LIGHT_QUEST_GP_COMPLETE_REQ::CPacket_C2S_LIGHT_QUEST_GP_COMPLETE_REQ() {
}

inline nUserSession::CPacket_C2S_LOADING_GET_INFO_REQ::CPacket_C2S_LOADING_GET_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_LOBBY_JOIN_REQ::CPacket_C2S_LOBBY_JOIN_REQ() {
}

inline nUserSession::CPacket_C2S_LOBBY_LEAVE_REQ::CPacket_C2S_LOBBY_LEAVE_REQ() {
}

inline nUserSession::CPacket_C2S_LOGOUT_REQ::CPacket_C2S_LOGOUT_REQ() {
}

inline nUserSession::CPacket_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ::CPacket_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ() {
}

inline nUserSession::CPacket_C2S_LOST_PAWN_POINT_REVIVE_REQ::CPacket_C2S_LOST_PAWN_POINT_REVIVE_REQ() {
}

inline nUserSession::CPacket_C2S_LOST_PAWN_REVIVE_REQ::CPacket_C2S_LOST_PAWN_REVIVE_REQ() {
}

inline nUserSession::CPacket_C2S_MAIL_DELETE_REQ::CPacket_C2S_MAIL_DELETE_REQ() {
}

inline nUserSession::CPacket_C2S_MAIL_GET_LIST_DATA_REQ::CPacket_C2S_MAIL_GET_LIST_DATA_REQ() {
}

inline nUserSession::CPacket_C2S_MAIL_GET_LIST_FOOT_REQ::CPacket_C2S_MAIL_GET_LIST_FOOT_REQ() {
}

inline nUserSession::CPacket_C2S_MAIL_GET_LIST_HEAD_REQ::CPacket_C2S_MAIL_GET_LIST_HEAD_REQ() {
}

inline nUserSession::CPacket_C2S_MAIL_GET_TEXT_REQ::CPacket_C2S_MAIL_GET_TEXT_REQ() {
}

inline nUserSession::CPacket_C2S_MOVE_OUT_SERVER_REQ::CPacket_C2S_MOVE_OUT_SERVER_REQ() {
}

inline nUserSession::CPacket_C2S_MY_ROOM_BGM_UPDATE_REQ::CPacket_C2S_MY_ROOM_BGM_UPDATE_REQ() {
}

inline nUserSession::CPacket_C2S_MY_ROOM_RELEASE_REQ::CPacket_C2S_MY_ROOM_RELEASE_REQ() {
}

inline nUserSession::CPacket_C2S_NG_WORD_GET_LIST_REQ::CPacket_C2S_NG_WORD_GET_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ::CPacket_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ() {
}

inline nUserSession::CPacket_C2S_PARTNER_PAWN_SET_REQ::CPacket_C2S_PARTNER_PAWN_SET_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_BREAKUP_REQ::CPacket_C2S_PARTY_BREAKUP_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_CHANGE_LEADER_REQ::CPacket_C2S_PARTY_CHANGE_LEADER_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_CREATE_REQ::CPacket_C2S_PARTY_CREATE_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_GET_CONTENT_NUMBER_REQ::CPacket_C2S_PARTY_GET_CONTENT_NUMBER_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_INVITE_CANCEL_REQ::CPacket_C2S_PARTY_INVITE_CANCEL_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_INVITE_CHARACTER_REQ::CPacket_C2S_PARTY_INVITE_CHARACTER_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_INVITE_ENTRY_CANCEL_REQ::CPacket_C2S_PARTY_INVITE_ENTRY_CANCEL_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_INVITE_ENTRY_REQ::CPacket_C2S_PARTY_INVITE_ENTRY_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ::CPacket_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_INVITE_REFUSE_REQ::CPacket_C2S_PARTY_INVITE_REFUSE_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_JOIN_REQ::CPacket_C2S_PARTY_JOIN_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_LEAVE_REQ::CPacket_C2S_PARTY_LEAVE_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_MEMBER_KICK_REQ::CPacket_C2S_PARTY_MEMBER_KICK_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_MEMBER_SET_VALUE_REQ::CPacket_C2S_PARTY_MEMBER_SET_VALUE_REQ() {
}

inline nUserSession::CPacket_C2S_PARTY_WARP_REQ::CPacket_C2S_PARTY_WARP_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_DEAD_NOTICE::CPacket_C2S_PAWN_DEAD_NOTICE() {
}

inline nUserSession::CPacket_C2S_PAWN_DOWN_CANCEL_NOTICE::CPacket_C2S_PAWN_DOWN_CANCEL_NOTICE() {
}

inline nUserSession::CPacket_C2S_PAWN_DOWN_NOTICE::CPacket_C2S_PAWN_DOWN_NOTICE() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ::CPacket_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ::CPacket_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ::CPacket_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ::CPacket_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_SALLY_REQ::CPacket_C2S_PAWN_EXPEDITION_SALLY_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_GOLDEN_REVIVE_REQ::CPacket_C2S_PAWN_GOLDEN_REVIVE_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ::CPacket_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ::CPacket_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_LOST_REQ::CPacket_C2S_PAWN_LOST_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_POINT_REVIVE_REQ::CPacket_C2S_PAWN_POINT_REVIVE_REQ() {
}

inline nUserSession::CPacket_C2S_PAWN_START_BAD_STATUS_NOTICE::CPacket_C2S_PAWN_START_BAD_STATUS_NOTICE() {
}

inline nUserSession::CPacket_C2S_PHOTO_GET_AUTH_ADDRESS_REQ::CPacket_C2S_PHOTO_GET_AUTH_ADDRESS_REQ() {
}

inline nUserSession::CPacket_C2S_PHOTO_TAKE_NTC::CPacket_C2S_PHOTO_TAKE_NTC() {
}

inline nUserSession::CPacket_C2S_PLAY_END_REQ::CPacket_C2S_PLAY_END_REQ() {
}

inline nUserSession::CPacket_C2S_PLAY_ENTRY_CANCEL_REQ::CPacket_C2S_PLAY_ENTRY_CANCEL_REQ() {
}

inline nUserSession::CPacket_C2S_PLAY_ENTRY_REQ::CPacket_C2S_PLAY_ENTRY_REQ() {
}

inline nUserSession::CPacket_C2S_PLAY_INTERRUPT_ANSWER_REQ::CPacket_C2S_PLAY_INTERRUPT_ANSWER_REQ() {
}

inline nUserSession::CPacket_C2S_PLAY_INTERRUPT_REQ::CPacket_C2S_PLAY_INTERRUPT_REQ() {
}

inline nUserSession::CPacket_C2S_PLAY_START_REQ::CPacket_C2S_PLAY_START_REQ() {
}

inline nUserSession::CPacket_C2S_PLAY_START_TIMER_REQ::CPacket_C2S_PLAY_START_TIMER_REQ() {
}

inline nUserSession::CPacket_C2S_PRT_READY_SET_RETURN_SESSION::CPacket_C2S_PRT_READY_SET_RETURN_SESSION() {
}

inline nUserSession::CPacket_C2S_QUEST_CANCEL_REQ::CPacket_C2S_QUEST_CANCEL_REQ() {
}

inline nUserSession::CPacket_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ::CPacket_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ() {
}

inline nUserSession::CPacket_C2S_QUEST_LOG_INFO_REQ::CPacket_C2S_QUEST_LOG_INFO_REQ() {
}

inline nUserSession::CPacket_C2S_QUEST_ORDER_REQ::CPacket_C2S_QUEST_ORDER_REQ() {
}

inline nUserSession::CPacket_C2S_QUICK_PARTY_CANCEL_NTC::CPacket_C2S_QUICK_PARTY_CANCEL_NTC() {
}

inline nUserSession::CPacket_C2S_QUICK_PARTY_ENTRY_REQ::CPacket_C2S_QUICK_PARTY_ENTRY_REQ() {
}

inline nUserSession::CPacket_C2S_QUICK_PARTY_REFUSE_NTC::CPacket_C2S_QUICK_PARTY_REFUSE_NTC() {
}

inline nUserSession::CPacket_C2S_RANKING_BOARD_LIST_REQ::CPacket_C2S_RANKING_BOARD_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ::CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ() {
    this->m_usError = 0;
    this->m_ucNum = 0;
    this->m_bIsReceived = false;
    this->m_unId = 0;
    this->m_unRank = 0;
}

inline nUserSession::CPacket_C2S_RANKING_DATA_RANK_REQ::CPacket_C2S_RANKING_DATA_RANK_REQ() {
    this->m_usError = 0;
    this->m_ucNum = 0;
    this->m_bIsReceived = false;
    this->m_unId = 0;
    this->m_unRank = 0;
}

inline nUserSession::CPacket_C2S_REGISTER_FAVORITE_FRIEND_REQ::CPacket_C2S_REGISTER_FAVORITE_FRIEND_REQ() {
}

inline nUserSession::CPacket_C2S_REGISTER_FAVORITE_WARP_REQ::CPacket_C2S_REGISTER_FAVORITE_WARP_REQ() {
}

inline nUserSession::CPacket_C2S_REGISTER_PRESET_ABILITY_REQ::CPacket_C2S_REGISTER_PRESET_ABILITY_REQ() {
}

inline nUserSession::CPacket_C2S_RELEASE_JOB_ORB_ELEMENT_REQ::CPacket_C2S_RELEASE_JOB_ORB_ELEMENT_REQ() {
}

inline nUserSession::CPacket_C2S_RELEASE_ORB_ELEMENT_REQ::CPacket_C2S_RELEASE_ORB_ELEMENT_REQ() {
}

inline nUserSession::CPacket_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ::CPacket_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ() {
}

inline nUserSession::CPacket_C2S_RELEASE_WARP_POINT_REQ::CPacket_C2S_RELEASE_WARP_POINT_REQ() {
}

inline nUserSession::CPacket_C2S_REMOVE_BLACK_LIST_REQ::CPacket_C2S_REMOVE_BLACK_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_REMOVE_FRIEND_REQ::CPacket_C2S_REMOVE_FRIEND_REQ() {
}

inline nUserSession::CPacket_C2S_RENTAL_PAWN_LOST_REQ::CPacket_C2S_RENTAL_PAWN_LOST_REQ() {
}

inline nUserSession::CPacket_C2S_RENT_REGISTERED_PAWN_REQ::CPacket_C2S_RENT_REGISTERED_PAWN_REQ() {
    this->m_usError = 0;
    this->m_ucSlotNo = 0;
    this->m_bIsReceived = false;
    this->m_nRequestPawnId = 0;
    this->m_ullUpdated = 0;
    this->m_unRentalCost = 0;
}

inline nUserSession::CPacket_C2S_REPORT_JOB_ORDER_PROGRESS_REQ::CPacket_C2S_REPORT_JOB_ORDER_PROGRESS_REQ() {
}

inline nUserSession::CPacket_C2S_REPORT_SITE_GET_ADDRESS_REQ::CPacket_C2S_REPORT_SITE_GET_ADDRESS_REQ() {
}

inline nUserSession::CPacket_C2S_RESET_CRAFTPOINT_REQ::CPacket_C2S_RESET_CRAFTPOINT_REQ() {
}

inline nUserSession::CPacket_C2S_SERVER_UI_COMMAND_REQ::CPacket_C2S_SERVER_UI_COMMAND_REQ() {
    this->m_usError = 0;
    this->m_bIsReceived = false;
    this->m_unArgNum1 = 0;
    this->m_unArgNum2 = 0;
    this->m_unId = 0;
    this->m_unCommand = 0;
}

inline nUserSession::CPacket_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ::CPacket_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ() {
}

inline nUserSession::CPacket_C2S_SET_FAVORITE_PAWN_REQ::CPacket_C2S_SET_FAVORITE_PAWN_REQ() {
}

inline nUserSession::CPacket_C2S_SET_INSTANT_KEY_VALUE_UL_REQ::CPacket_C2S_SET_INSTANT_KEY_VALUE_UL_REQ() {
}

inline nUserSession::CPacket_C2S_SET_OBJECTIVE_REQ::CPacket_C2S_SET_OBJECTIVE_REQ() {
}

inline nUserSession::CPacket_C2S_SET_OFF_ABILITY_REQ::CPacket_C2S_SET_OFF_ABILITY_REQ() {
}

inline nUserSession::CPacket_C2S_SET_OFF_PAWN_ABILITY_REQ::CPacket_C2S_SET_OFF_PAWN_ABILITY_REQ() {
}

inline nUserSession::CPacket_C2S_SET_OFF_PAWN_SKILL_REQ::CPacket_C2S_SET_OFF_PAWN_SKILL_REQ() {
    this->m_usError = 0;
    this->m_bIsReceived = false;
    this->m_ucJob = 0;
    this->m_ucSlotNo = 0;
    this->m_unPawnID = 0;
}

inline nUserSession::CPacket_C2S_SET_OFF_SKILL_REQ::CPacket_C2S_SET_OFF_SKILL_REQ() {
}

inline nUserSession::CPacket_C2S_SET_ONLINE_STATUS_REQ::CPacket_C2S_SET_ONLINE_STATUS_REQ() {
}

inline nUserSession::CPacket_C2S_SET_PRESET_ABILITY_LIST_REQ::CPacket_C2S_SET_PRESET_ABILITY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_SET_PRIORITY_QUEST_REQ::CPacket_C2S_SET_PRIORITY_QUEST_REQ() {
}

inline nUserSession::CPacket_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ::CPacket_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ() {
}

inline nUserSession::CPacket_C2S_STAMP_BONUS_CHECK_REQ::CPacket_C2S_STAMP_BONUS_CHECK_REQ() {
}

inline nUserSession::CPacket_C2S_STAMP_BONUS_GET_LIST_REQ::CPacket_C2S_STAMP_BONUS_GET_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_STAMP_BONUS_RECIEVE_REQ::CPacket_C2S_STAMP_BONUS_RECIEVE_REQ() {
}

inline nUserSession::CPacket_C2S_SUPPORT_POINT_GET_RATE_REQ::CPacket_C2S_SUPPORT_POINT_GET_RATE_REQ() {
}

inline nUserSession::CPacket_C2S_SYSTEM_MAIL_DELETE_REQ::CPacket_C2S_SYSTEM_MAIL_DELETE_REQ() {
}

inline nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ::CPacket_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ() {
}

inline nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ::CPacket_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ() {
}

inline nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ::CPacket_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ() {
}

inline nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ::CPacket_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ() {
}

inline nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_TEXT_REQ::CPacket_C2S_SYSTEM_MAIL_GET_TEXT_REQ() {
}

inline nUserSession::CPacket_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ::CPacket_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_TRANING_ROOM_SET_ENEMY_REQ::CPacket_C2S_TRANING_ROOM_SET_ENEMY_REQ() {
}

inline nUserSession::CPacket_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ::CPacket_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ() {
}

inline nUserSession::CPacket_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ::CPacket_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ() {
}

inline nUserSession::CPacket_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ::CPacket_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ() {
}

inline nUserSession::CPacket_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ::CPacket_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ() {
}

inline nUserSession::CPacket_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ::CPacket_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ() {
}

inline nUserSession::CPacket_C2S_UPDATE_LAST_BASE_NTC::CPacket_C2S_UPDATE_LAST_BASE_NTC() {
}

inline nUserSession::CPacket_C2S_UPDATE_PAWN_SHARE_RANGE_REQ::CPacket_C2S_UPDATE_PAWN_SHARE_RANGE_REQ() {
}

inline nUserSession::CPacket_C2S_URL_GET_LIST_REQ::CPacket_C2S_URL_GET_LIST_REQ() {
}

inline nUserSession::CPacket_C2S_USER_LIST_MAX_NUM_REQ::CPacket_C2S_USER_LIST_MAX_NUM_REQ() {
}

inline nUserSession::CPacket_C2S_WARP_END_NTC::CPacket_C2S_WARP_END_NTC() {
}

inline nUserSession::CPacket_C2S_WARP_REQ::CPacket_C2S_WARP_REQ() {
    this->m_usError = 0;
    this->m_bIsReceived = false;
    this->m_unPrice = 0;
    this->m_unCurrentPointID = 0;
    this->m_unDestPointID = 0;
}

inline nUserSession::CPacket_C2S_WEATHER_FORECAST_GET_REQ::CPacket_C2S_WEATHER_FORECAST_GET_REQ() {
}

inline s32 nUserSession::CPacket_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(272)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(270)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(273)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(271)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ::CPacket_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataAchieveRewardCommon>& in_RewardList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(274)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_RewardList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_ADD_BLACK_LIST_REQ::CPacket_C2S_ADD_BLACK_LIST_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_ADD_BLACK_LIST_REQ::WritePacket(CPacket* pPacket, const CCommunityCharacterBaseInfo& in_CharacterInfo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(181)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterInfo) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_APPLY_FRIEND_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(174)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_APPROVE_FRIEND_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID, u8 in_IsApproved) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(175)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    if (::nPacket::Write(*pPacket, in_IsApproved) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_AREA_CHANGE_REQ::WritePacket(CPacket* pPacket, u32 in_StageId, u32 in_JumpType) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(138)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_StageId) != 0) {
                    if (::nPacket::Write(*pPacket, in_JumpType) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_AREA_RANK_UP_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(239)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AreaID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_AREA_WARP_REQ::CPacket_C2S_AREA_WARP_REQ() : m_usError(0), m_unCurrentAreaID(0), m_unWarpPointID(0), m_unPrice(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_BAZAAR_CANCEL_REQ::WritePacket(CPacket* pPacket, u64 in_BazaarId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(435)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BazaarId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_BAZAAR_EXHIBIT_REQ::CPacket_C2S_BAZAAR_EXHIBIT_REQ() : m_usError(0), m_ucStorageType(0), m_unNum(0), m_unPrice(0), m_ucFlag(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_BAZAAR_GET_CHARACTER_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(429)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(440)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_ItemId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(432)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ItemId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_ItemId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(431)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ItemId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ::CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ::WritePacket(CPacket* pPacket, u32 in_ItemId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(438)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ItemId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_BAZAAR_PROCEEDS_REQ::CPacket_C2S_BAZAAR_PROCEEDS_REQ() : m_usError(0), m_ullBazaarId(0), m_unItemId(0), m_usSequence(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(437)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_BAZAAR_RE_EXHIBIT_REQ::WritePacket(CPacket* pPacket, u64 in_BazaarId, u32 in_Price) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(434)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BazaarId) != 0) {
                    if (::nPacket::Write(*pPacket, in_Price) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_BOX_GACHA_BUY_REQ::CPacket_C2S_BOX_GACHA_BUY_REQ() : m_usError(0), m_unId(0), m_unDrawId(0), m_unSettlementId(0), m_unPrice(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_BOX_GACHA_DRAW_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_Id) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(547)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_BOX_GACHA_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(544)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_BOX_GACHA_RESET_REQ::WritePacket(CPacket* pPacket, u32 in_Id) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(546)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_BUY_AREA_QUEST_HINT_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID, u32 in_QuestScheduleID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(247)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AreaID) != 0) {
                    if (::nPacket::Write(*pPacket, in_QuestScheduleID) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CANCEL_CRAFT_REQ::WritePacket(CPacket* pPacket, u32 in_CraftMainPawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(346)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CraftMainPawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CANCEL_FRIEND_APPLICATION_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(178)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CANCEL_PRIORITY_QUEST_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(107)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHANGE_CAP_TO_GP_REQ::WritePacket(CPacket* pPacket, u32 in_ChangeListID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(286)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ChangeListID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ::CPacket_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataChangeEquipJobItem>& in_ChangeCharacterEquipJobItemList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(313)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ChangeCharacterEquipJobItemList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CHANGE_CHARACTER_EQUIP_REQ::CPacket_C2S_CHANGE_CHARACTER_EQUIP_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CHANGE_CHARACTER_EQUIP_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(308)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ChangeCharacterEquipList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ::CPacket_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(309)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ChangeCharacterEquipList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHANGE_JOB_REQ::WritePacket(CPacket* pPacket, u8 in_JobID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(403)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_JobID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ::CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ() : m_usError(0), m_unPawnID(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_REQ::CPacket_C2S_CHANGE_PAWN_EQUIP_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(311)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_ChangeCharacterEquipList) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHANGE_PAWN_JOB_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_JobID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(404)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_JobID) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ::CPacket_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(312)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_ChangeCharacterEquipList) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHARACTER_DEAD_NOTICE::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(466)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHARACTER_DOWN_CANCEL_NOTICE::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(465)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHARACTER_DOWN_NOTICE::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(464)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHARACTER_GOLDEN_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_HpMax) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(468)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_HpMax) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHARACTER_PENALTY_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_HpMax) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(469)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_HpMax) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHARACTER_POINT_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_HpMax) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(467)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_HpMax) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CHARACTER_SEARCH_REQ::CPacket_C2S_CHARACTER_SEARCH_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CHARACTER_SEARCH_REQ::WritePacket(CPacket* pPacket, const CCharacterSearchParam& in_SearchParam) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(519)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SearchParam.m_wstrFirstName) != 0) {
                    if (::nPacket::Write(*pPacket, in_SearchParam.m_wstrLastName) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHARACTER_START_BAD_STATUS_NOTICE::WritePacket(CPacket* pPacket, u32 in_StatusID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(423)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_StatusID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHARGE_REVIVE_POINT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(476)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CHECK_QUEST_DISTRIBUTION_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(100)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_APPROVE_JOIN_REQ::WritePacket(CPacket* pPacket, u32 in_RequestID, b8 in_IsApprove) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(374)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_RequestID) != 0) {
                    if (::nPacket::Write(*pPacket, in_IsApprove) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_BASE_GET_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(394)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_BASE_RELEASE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(395)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_CANCEL_JOIN_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(371)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_CONCIERGE_GET_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(550)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_CONCIERGE_UPDATE_REQ::WritePacket(CPacket* pPacket, u32 in_NpcId, u32 in_Price) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(549)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_NpcId) != 0) {
                    if (::nPacket::Write(*pPacket, in_Price) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CLAN_CREATE_REQ::CPacket_C2S_CLAN_CREATE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CLAN_CREATE_REQ::WritePacket(CPacket* pPacket, const CClanUserParam& in_CreateParam) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(364)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CreateParam) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_EXPEL_MEMBER_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(376)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_GET_HISTORY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(393)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_GET_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_ClanID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(369)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ClanID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(372)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_GET_MEMBER_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_ClanID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(366)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ClanID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_GET_MY_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(392)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(373)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_GET_MY_MEMBER_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(367)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_INVITE_ACCEPT_REQ::WritePacket(CPacket* pPacket, u32 in_ClanId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(382)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ClanId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_INVITE_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(381)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_LEAVE_MEMBER_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(375)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_NEGOTIATE_MASTER_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(377)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_REGISTER_JOIN_REQ::WritePacket(CPacket* pPacket, u32 in_ClanID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(370)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ClanID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ::WritePacket(CPacket* pPacket, u32 in_InviteID, b8 in_IsApprove) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(391)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_InviteID) != 0) {
                    if (::nPacket::Write(*pPacket, in_IsApprove) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ::WritePacket(CPacket* pPacket, u32 in_InviteID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(389)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_InviteID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(384)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(390)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(388)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(385)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ::WritePacket(CPacket* pPacket, u32 in_ScoutEntryID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(387)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ScoutEntryID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ::CPacket_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ::WritePacket(CPacket* pPacket, const CClanScoutEntryParam& in_Param) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(383)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Param) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(386)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CLAN_SEARCH_REQ::CPacket_C2S_CLAN_SEARCH_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CLAN_SEARCH_REQ::WritePacket(CPacket* pPacket, const CClanSearchParam& in_SearchParam) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(368)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SearchParam) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SETTING_UPDATE_REQ::WritePacket(CPacket* pPacket, b8 in_IsMemberNotice) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(380)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_IsMemberNotice) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_LineupId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(399)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LineupId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_LineupId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(398)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LineupId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(397)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(396)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CLAN_UPDATE_REQ::CPacket_C2S_CLAN_UPDATE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CLAN_UPDATE_REQ::WritePacket(CPacket* pPacket, const CClanUserParam& in_CreateParam) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(365)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CreateParam) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CLIENT_CHALLENGE_REQ::CPacket_C2S_CLIENT_CHALLENGE_REQ() : m_usError(0), m_ucCommonKeySrcSize(0), m_ucCommonKeyEnc(), m_ucPasswordSrcSize(0), m_ucPasswordEncSize(0), m_ucPasswordEnc(), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_COG_GET_ID_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(287)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_COG_GET_SESSION_KEY_REQ::WritePacket(CPacket* pPacket, b8 in_Update) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(501)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Update) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ::WritePacket(CPacket* pPacket, u32 in_Type) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(502)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Type) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CONSUME_STORAGE_ITEM_REQ::CPacket_C2S_CONSUME_STORAGE_ITEM_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_CONSUME_STORAGE_ITEM_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataStorageItemUIDList>& in_ConsumeItemList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(79)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ConsumeItemList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ::CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ() : m_usError(0), m_ucCraftType(0), m_unRecipeId(0), m_unItemId(0), m_unPawnId(0), m_unCreateCount(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_CRAFT_TIME_SAVE_REQ::CPacket_C2S_CRAFT_TIME_SAVE_REQ() : m_usError(0), m_unPawnID(0), m_ucID(0), m_ucNum(0), m_bIsInit(false), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_CREATE_MYPAWN_REQ::CPacket_C2S_CREATE_MYPAWN_REQ() : m_usError(0), m_ucSlotNo(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_CREATE_MYPAWN_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, const CPawnInfo& in_PawnInfo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(42)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_PawnInfo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CYCLE_CONTENTS_PLAY_END_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(121)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_CYCLE_CONTENTS_PLAY_START_REQ::WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(120)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CycleContentsScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_DEBUG_MAIN_QUEST_JUMP_REQ::WritePacket(CPacket* pPacket, u32 in_QuestId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(332)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ::CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ() : m_usError(0), m_unProgressCharacterId(0), m_unQuestScheduleId(0), m_usProcessNo(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_DEBUG_QUEST_RESET_ALL_REQ::WritePacket(CPacket* pPacket, u8 in_QuestType) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(334)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestType) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_DEBUG_QUEST_RESET_REQ::WritePacket(CPacket* pPacket, u32 in_QuestId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(333)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_DECIDE_CHARACTER_ID_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(12)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_DECIDE_DELIVERY_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId, u16 in_ProcessNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(329)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    if (::nPacket::Write(*pPacket, in_ProcessNo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_DELETE_FAVORITE_PAWN_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(58)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_DELETE_MYPAWN_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, b8 in_IsKeepEquip) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(43)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_IsKeepEquip) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_DELIVER_ITEM_REQ::CPacket_C2S_DELIVER_ITEM_REQ() : m_usError(0), m_unQuestScheduleId(0), m_usProcessNo(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_DLC_GET_BOUGHT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(495)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_DLC_GET_HISTORY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(497)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_DLC_USE_REQ::WritePacket(CPacket* pPacket, u32 in_UseDLCLineupID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(496)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_UseDLCLineupID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(102)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_END_RETURN_PREPARE_NOTICE::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(498)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_ENEMY_KILL_REQ::CPacket_C2S_ENEMY_KILL_REQ() : m_usError(0), m_unSetId(0), m_unInnerId(0), m_dDropPosX(0.0), m_fDropPosY(0.0f), m_dDropPosZ(0.0), m_bIsNoBattleReword(false), m_unRegionFlag(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ() : m_usError(0), m_ullBoardID(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ() : m_usError(0), m_ullBoardID(0), m_unEntryID(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(414)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(411)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ::WritePacket(CPacket* pPacket, const char* in_strPassword, const CEntryItemParam& in_Param) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(416)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_strPassword) != 0) {
                    if (::nPacket::Write(*pPacket, in_Param) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ::WritePacket(CPacket* pPacket, b8 in_IsNotice) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(413)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_IsNotice) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_REQ::WritePacket(CPacket* pPacket, u64 in_BoardID, u32 in_EntryID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(412)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BoardID) != 0) {
                    if (::nPacket::Write(*pPacket, in_EntryID) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(409)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ() : m_usError(0), m_ullID(0), m_unOffset(0), m_unNum(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_READY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(410)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ::CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ() : m_usError(0), m_ullBoardID(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_EVENT_CODE_INPUT_REQ::CPacket_C2S_EVENT_CODE_INPUT_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_EVENT_CODE_INPUT_REQ::WritePacket(CPacket* pPacket, const char* in_strCode) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(493)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_strCode) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_EVENT_END_NTC::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(172)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_EVENT_START_NTC::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(171)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_EXCHANGE_DISPEL_ITEM_REQ::CPacket_C2S_EXCHANGE_DISPEL_ITEM_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_EXCHANGE_DISPEL_ITEM_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataGetDispelItem>& in_GetDispelItemList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(511)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_GetDispelItemList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ::CPacket_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ::WritePacket(CPacket* pPacket, const COmData& in_Data) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(158)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Data.m_ulKey) != 0) {
                    if (::nPacket::Write(*pPacket, in_Data.m_ulValue) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_FURNITURE_LAYOUT_REQ::CPacket_C2S_FURNITURE_LAYOUT_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_FURNITURE_LAYOUT_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataFurnitureLayoutData>& in_LayoutList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(522)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutList) != 0) {
                    pPacket->Update();
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_FURNITURE_LIST_GET_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(521)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GACHA_BUY_REQ::CPacket_C2S_GACHA_BUY_REQ() : m_usError(0), m_unId(0), m_unDrawGroupId(0), m_unSettlementId(0), m_unPrice(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GACHA_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(458)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GAME_TIME_GET_BASEINFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(503)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_ABILITY_COST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(225)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ::WritePacket(CPacket* pPacket, u8 in_Job) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(189)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ::WritePacket(CPacket* pPacket, u8 in_Job) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(188)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ::WritePacket(CPacket* pPacket, u8 in_JobID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(539)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_JobID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_AREA_BASE_INFO_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(249)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_AREA_BONUS_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(95)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_AREA_INFO_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(131)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_AREA_MASTER_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(237)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AreaID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_AREA_QUEST_HINT_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(246)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AreaID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_AREA_SUPPLY_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(240)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AreaID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_AREA_SUPPLY_REQ::CPacket_C2S_GET_AREA_SUPPLY_REQ() : m_usError(0), m_unAreaID(0), m_ucStorageType(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GET_AREA_WARP_POINT_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_CurrentAreaID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(167)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CurrentAreaID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(262)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_BLACK_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(180)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ::CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ() : m_usError(0), m_bIsReceived(false) {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_GET_CAP_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(284)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(285)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CHARACTER_EQUIP_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(307)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CHARACTER_PROFILE_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(260)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_CHEAT_INFO_RES::CPacket_C2S_GET_CHEAT_INFO_RES() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_GET_CHEAT_INFO_RES::WritePacket(CPacket* pPacket, s32 in_Result, const MtTypedArray<CDataCheatInfo>& in_Info) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(514)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Result) != 0) {
                    if (::nPacket::Write(*pPacket, in_Info) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ::CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ() : m_usError(0), m_ucCategory(0), m_unOffset(0), m_nNum(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(518)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(548)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_CraftMainPawnID, u8 in_DebugFlag) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(344)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CraftMainPawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_DebugFlag) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CRAFT_PROGRESS_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(342)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ::CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ() : m_usError(0), m_ucCategory(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_REQ::CPacket_C2S_GET_CRAFT_RECIPE_REQ() {
    m_usError = 0;
    m_ucCategory = 0;
    m_unOffset = 0;
    m_nNum = 0;
    m_bIsReceived = false;
}

inline s32 nUserSession::CPacket_C2S_GET_CRAFT_SETTING_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(515)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CURRENT_SET_SKILL_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(214)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(124)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CycleContentsScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(94)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(123)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CycleContentsScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(122)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CycleContentsScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(125)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CycleContentsScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_CycleContentsScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(112)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CycleContentsScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(111)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_DISPEL_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, u8 in_Category) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(510)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Category) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_DISPEL_ITEM_SETTING_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(543)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_DROP_ITEM_REQ::CPacket_C2S_GET_DROP_ITEM_REQ() : m_usError(0), m_unId(0), m_bIsReceived(false) {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_GET_END_CONTENTS_GROUP_REQ::WritePacket(CPacket* pPacket, u32 in_GroupID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(89)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_GroupID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_ENEMY_SET_LIST_REQ::CPacket_C2S_GET_ENEMY_SET_LIST_REQ() : m_usError(0), m_ucSubGroupId(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GET_EQUIP_PRESET_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(319)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_FAVORITE_PAWN_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(56)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(163)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AreaID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(73)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_FRIEND_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(173)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_GAME_SETTING_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(8)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ::CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ() : m_usError(0), m_unPosId(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_GET_GATHERING_ITEM_REQ::CPacket_C2S_GET_GATHERING_ITEM_REQ() : m_usError(0), m_unPosId(0), m_bIsReceived(false) {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_GET_GP_DETAIL_REQ::WritePacket(CPacket* pPacket, b8 in_IsAll) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(282)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_IsAll) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_GP_PERIOD_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(283)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_GP_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(281)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_ITEM_SET_LIST_REQ::CPacket_C2S_GET_ITEM_SET_LIST_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ::CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ::CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GET_JOB_CHANGE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(402)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ::WritePacket(CPacket* pPacket, u8 in_JobID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(250)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_JobID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(538)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(245)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LEARNED_ABILITY_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(198)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(196)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LEARNED_SKILL_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(197)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LEGEND_PAWN_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(60)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LIGHT_QUEST_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_BaseID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(82)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BaseID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LOGIN_ANNOUNCEMENT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(4)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LOST_PAWN_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(62)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_LOT_QUEST_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_LotQuestType) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(86)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LotQuestType) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(91)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_MAIN_QUEST_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(84)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_MYPAWN_DATA_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, s32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(45)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_MYPAWN_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(44)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_MY_CHARACTER_PROFILE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(261)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_NORA_PAWN_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(72)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ() : m_usError(0), m_unListNo(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(325)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_OFFICIAL_PAWN_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(59)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(157)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(259)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_PARTY_PAWN_DATA_REQ::CPacket_C2S_GET_PARTY_PAWN_DATA_REQ() : m_usError(0), m_unCharacterId(0), m_unPawnId(0), m_bIsPawnProfile(false), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(330)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_ABILITY_COST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(226)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_EQUIP_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(310)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_HISTORY_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(70)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(201)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(199)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(200)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(257)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_SET_ABILITY_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(213)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_SET_SKILL_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(212)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Job) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PAWN_TOTAL_SCORE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(71)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(235)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PLAY_POINT_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(566)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_POST_ITEM_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(80)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PRESET_ABILITY_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(222)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_PRIORITY_QUEST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(108)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_QUEST_COMPLETE_LIST_REQ::WritePacket(CPacket* pPacket, u8 in_QuestType) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(105)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestType) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_QUEST_DETAIL_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(104)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_QUEST_LAYOUT_FLAG_REQ::WritePacket(CPacket* pPacket, u32 in_FlagNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(110)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_FlagNo) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(132)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_QUEST_SCHEDULE_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(90)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_REAL_TIME_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(11)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RECENT_CHARACTER_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(179)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(92)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_DATA_REQ::WritePacket(CPacket* pPacket, s32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(48)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ::CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_REQ::CPacket_C2S_GET_REGISTERED_PAWN_LIST_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_REQ::WritePacket(CPacket* pPacket, const CPawnSearchParameter& in_SearchParam) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(46)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SearchParam) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RELEASE_ABILITY_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(219)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(255)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RELEASE_SKILL_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(218)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RELEASE_WARP_POINT_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(160)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RENTED_PAWN_DATA_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, s32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(51)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RENTED_PAWN_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(50)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_RETURN_LOCATION_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(269)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(475)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_REWARD_BOX_ITEM_REQ::CPacket_C2S_GET_REWARD_BOX_ITEM_REQ() : m_usError(0), m_unListNo(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GET_REWARD_BOX_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(322)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SCREEN_SHOT_CATEGORY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(508)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SERVER_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(7)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SET_ABILITY_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(211)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_SET_CONTEXT_REQ::CPacket_C2S_GET_SET_CONTEXT_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_GET_SET_CONTEXT_REQ::WritePacket(CPacket* pPacket, const CContextSetBase& in_ContextBase) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(425)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ContextBase) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SET_QUEST_INFO_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_DistributeID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(93)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_DistributeID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SET_QUEST_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_DistributeID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(83)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_DistributeID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(109)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SET_SKILL_LIST_REQ::WritePacket(CPacket* pPacket, u8 in_Job) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(210)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SHOP_GOODS_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_ShopID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(227)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ShopID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_SPOT_INFO_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(248)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AreaID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_STAGE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(137)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_STAY_PRICE_REQ::WritePacket(CPacket* pPacket, u32 in_InnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(230)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_InnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ::CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(87)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_TUTORIAL_QUEST_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_StageNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(85)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_StageNo) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_WARP_POINT_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_CurrentPointID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(161)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CurrentPointID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_WORLD_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_WorldID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(9)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_WorldID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(88)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(298)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_COURSE_GET_VALID_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(299)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ::WritePacket(CPacket* pPacket, u32 in_AvailableId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(300)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AvailableId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_EDIT_GET_GP_PRICE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(304)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_EDIT_GET_VOICE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(303)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_REQ::WritePacket(CPacket* pPacket, u32 in_LineupId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(305)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LineupId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ::WritePacket(CPacket* pPacket, u32 in_LineupId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(306)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LineupId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_BUY_REQ::WritePacket(CPacket* pPacket, u32 in_DisplayLineupId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(290)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_DisplayLineupId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ::WritePacket(CPacket* pPacket, u32 in_DisplayID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(289)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_DisplayID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(288)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_SHOP_GET_BUY_HISTORY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(296)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(297)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ::WritePacket(CPacket* pPacket, u64 in_GroupID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(183)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_GroupID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ::WritePacket(CPacket* pPacket, u64 in_GroupID, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(184)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_GroupID) != 0) {
                    if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GROUP_CHAT_KICK_CHARACTER_REQ::WritePacket(CPacket* pPacket, u64 in_GroupID, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(186)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_GroupID) != 0) {
                    if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ::WritePacket(CPacket* pPacket, u64 in_GroupID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(185)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_GroupID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_HP_RECOVERY_COMPLETE_NOTICE::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(232)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ::CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ() : m_usError(0), m_ucJobId(0), m_ucJobValueType(0), m_unLineupId(0), m_ucNum(0), m_ucStorageType(0), m_unPrice(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ::WritePacket(CPacket* pPacket, u8 in_JobId, u8 in_JobValueType) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(567)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_JobId) != 0) {
                    if (::nPacket::Write(*pPacket, in_JobValueType) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_JOIN_PARTY_MYPAWN_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(54)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_JOIN_PARTY_RENTED_PAWN_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(55)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ::CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ() : m_usError(0), m_unKeyId(0), m_unQuestScheduleId(0), m_usProcessNo(0), m_usSequenceNo(0), m_usBlockNo(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_LEARN_ABILITY_REQ::CPacket_C2S_LEARN_ABILITY_REQ() : m_usError(0), m_ucJob(0), m_unAbilityID(0), m_ucAbilityLv(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_LEARN_NORMAL_SKILL_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u32 in_SkillNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(190)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    if (::nPacket::Write(*pPacket, in_SkillNo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_LEARN_SKILL_REQ::CPacket_C2S_LEARN_SKILL_REQ() {
    m_usError = 0;
    m_ucJob = 0;
    m_unSkillID = 0;
    m_ucSkillLv = 0;
    m_bIsReceived = false;
}

inline s32 nUserSession::CPacket_C2S_LIGHT_QUEST_GP_COMPLETE_REQ::WritePacket(CPacket* pPacket, u32 in_BaseID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(99)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BaseID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_LOADING_GET_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(484)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_LOBBY_CHAT_MSG_REQ::CPacket_C2S_LOBBY_CHAT_MSG_REQ() : m_usError(0), m_ucType(0), m_unTargetID(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_LOBBY_JOIN_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID, u32 in_UserListMaxNum) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(13)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    if (::nPacket::Write(*pPacket, in_UserListMaxNum) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_LOBBY_LEAVE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(14)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_LOGIN_REQ::CPacket_C2S_LOGIN_REQ() : m_usError(0), m_ucPlatform(0), m_unClientVersion(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_LOGOUT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(3)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(65)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_LOST_PAWN_POINT_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(64)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_LOST_PAWN_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(63)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ::CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ() {
    m_usError = 0;
    m_unPawnId = 0;
    m_ucType = 0;
    m_unReviveCost = 0;
    m_bIsReceived = false;
}

inline s32 nUserSession::CPacket_C2S_MAIL_DELETE_REQ::WritePacket(CPacket* pPacket, u64 in_Id) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(445)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_MAIL_GET_LIST_DATA_REQ::WritePacket(CPacket* pPacket, u32 in_Offset, u32 in_Num) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(442)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Offset) != 0) {
                    if (::nPacket::Write(*pPacket, in_Num) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_MAIL_GET_LIST_FOOT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(443)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_MAIL_GET_LIST_HEAD_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(441)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_MAIL_GET_TEXT_REQ::WritePacket(CPacket* pPacket, u64 in_Id) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(444)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_MAIL_SEND_REQ::CPacket_C2S_MAIL_SEND_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_MASTER_THROW_REQ::CPacket_C2S_MASTER_THROW_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_MASTER_THROW_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataMasterInfo>& in_Info) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(428)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Info) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_MOVE_IN_SERVER_REQ::CPacket_C2S_MOVE_IN_SERVER_REQ() : m_usError(0), m_ucPlatform(0), m_unClientVersion(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_MOVE_ITEM_REQ::CPacket_C2S_MOVE_ITEM_REQ() : m_usError(0), m_ucSourceGameStorageType(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_MOVE_OUT_SERVER_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(6)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_MY_ROOM_BGM_UPDATE_REQ::WritePacket(CPacket* pPacket, u32 in_BgmAcquirementNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(523)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BgmAcquirementNo) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_MY_ROOM_RELEASE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(520)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(533)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTNER_PAWN_SET_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(526)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_BREAKUP_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(33)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_CHANGE_LEADER_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(34)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_CREATE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(21)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_INVITE_CANCEL_REQ::WritePacket(CPacket* pPacket, u16 in_ServerId, u32 in_PartyId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(24)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ServerId) != 0) {
                    if (::nPacket::Write(*pPacket, in_PartyId) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_INVITE_CHARACTER_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(23)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_INVITE_ENTRY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(27)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(26)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_INVITE_REFUSE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(25)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_PARTY_INVITE_REQ::CPacket_C2S_PARTY_INVITE_REQ() : m_usError(0), m_usServerId(0), m_unPartyId(0), m_unSequence(0), m_ucPartyJoinNum(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_PARTY_JOIN_REQ::WritePacket(CPacket* pPacket, u32 in_PartyId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(29)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PartyId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_LEAVE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(31)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_MEMBER_KICK_REQ::WritePacket(CPacket* pPacket, u8 in_MemberIndex) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(32)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_MemberIndex) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PARTY_MEMBER_SET_VALUE_REQ::WritePacket(CPacket* pPacket, u8 in_Index, u8 in_Value) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(36)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Index) != 0) {
                    if (::nPacket::Write(*pPacket, in_Value) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_PARTY_SEARCH_REQ::CPacket_C2S_PARTY_SEARCH_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_PARTY_WARP_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(166)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_DEAD_NOTICE::WritePacket(CPacket* pPacket, u32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(472)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_DOWN_CANCEL_NOTICE::WritePacket(CPacket* pPacket, u32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(471)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_DOWN_NOTICE::WritePacket(CPacket* pPacket, u32 in_PawnId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(470)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(560)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ::WritePacket(CPacket* pPacket, u8 in_Price) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(558)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Price) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ::WritePacket(CPacket* pPacket, u8 in_Price) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(556)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Price) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(555)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnRewardBoxId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(562)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnRewardBoxId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ() : m_usError(0), m_unPawnRewardBoxId(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(561)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(554)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(559)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_SALLY_REQ::WritePacket(CPacket* pPacket, u32 in_AreaId, u32 in_SpotId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(557)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_AreaId) != 0) {
                    if (::nPacket::Write(*pPacket, in_SpotId) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_GOLDEN_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId, u32 in_HpMax) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(474)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    if (::nPacket::Write(*pPacket, in_HpMax) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(532)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_PAWN_LIKABILITY_REWARD_GET_REQ::CPacket_C2S_PAWN_LIKABILITY_REWARD_GET_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_PAWN_LIKABILITY_REWARD_GET_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataPartnerPawnReward>& in_RewardUidList, u64 in_UpdateHairUid) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(531)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_RewardUidList) != 0) {
                    if (::nPacket::Write(*pPacket, in_UpdateHairUid) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(530)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_LOST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(61)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PAWN_POINT_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId, u32 in_HpMax) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(473)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    if (::nPacket::Write(*pPacket, in_HpMax) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PHOTO_GET_AUTH_ADDRESS_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(483)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PHOTO_TAKE_NTC::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(482)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_PING_REQ::CPacket_C2S_PING_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_PING_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCheatInfo>& in_Info) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(1)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Info) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PLAY_END_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(119)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PLAY_ENTRY_CANCEL_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(114)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PLAY_ENTRY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(113)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PLAY_INTERRUPT_ANSWER_REQ::WritePacket(CPacket* pPacket, b8 in_IsInterrupt) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(118)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_IsInterrupt) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PLAY_INTERRUPT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(117)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PLAY_START_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(115)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PLAY_START_TIMER_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(116)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_PL_TOUCH_OM_NOTICE::CPacket_C2S_PL_TOUCH_OM_NOTICE() : m_usError(0), m_unPosId(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_PRESENT_FOR_PARTNER_PAWN_REQ::CPacket_C2S_PRESENT_FOR_PARTNER_PAWN_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_PRESENT_FOR_PARTNER_PAWN_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataItemUIDList>& in_ItemUIDList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(534)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ItemUIDList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_PRT_READY_SET_RETURN_SESSION::WritePacket(CPacket* pPacket, b8 in_IsReturnSession) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(135)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_IsReturnSession) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_QUEST_CANCEL_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(101)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(103)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_QUEST_LOG_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(136)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_QUEST_ORDER_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(96)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_QUEST_PROGRESS_REQ::CPacket_C2S_QUEST_PROGRESS_REQ() : m_usError(0), m_unKeyId(0), m_unProgressCharacterId(0), m_unQuestScheduleId(0), m_usProcessNo(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_QUICK_PARTY_CANCEL_NTC::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(39)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_QUICK_PARTY_ENTRY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(40)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_QUICK_PARTY_REFUSE_NTC::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(41)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_QUEST_REQ::CPacket_C2S_QUICK_PARTY_REGISTER_QUEST_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_QUEST_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId, const CQuickPartyMatching& in_QuickPartyMatching) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(38)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    if (::nPacket::Write(*pPacket, in_QuickPartyMatching) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_REQ::CPacket_C2S_QUICK_PARTY_REGISTER_REQ() : m_usError(0), m_unContentType(0), m_unNum(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_RANKING_BOARD_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(454)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ::CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ() : m_usError(0), m_unId(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_REGISTER_FAVORITE_FRIEND_REQ::WritePacket(CPacket* pPacket, u32 in_FriendNo, b8 in_IsFavorite) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(177)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_FriendNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_IsFavorite) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_REGISTER_FAVORITE_WARP_REQ::WritePacket(CPacket* pPacket, u32 in_SlotNo, u32 in_WarpPointID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(165)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_WarpPointID) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_REGISTER_PRESET_ABILITY_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_PresetNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(220)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_PresetNo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_RELEASE_JOB_ORB_ELEMENT_REQ::WritePacket(CPacket* pPacket, u32 in_ElementID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(540)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ElementID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_RELEASE_ORB_ELEMENT_REQ::WritePacket(CPacket* pPacket, u32 in_ElementID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(256)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ElementID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_ElementID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(258)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_ElementID) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_RELEASE_WARP_POINT_REQ::WritePacket(CPacket* pPacket, u32 in_WarpPointID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(159)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_WarpPointID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_REMOVE_BLACK_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(182)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_REMOVE_FRIEND_REQ::WritePacket(CPacket* pPacket, u32 in_FriendNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(176)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_FriendNo) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_RENTAL_PAWN_LOST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(67)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_REPORT_JOB_ORDER_PROGRESS_REQ::WritePacket(CPacket* pPacket, u8 in_JobID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(251)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_JobID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_REPORT_SITE_GET_ADDRESS_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(491)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_RESERVE_SERVER_REQ::CPacket_C2S_RESERVE_SERVER_REQ() : m_usError(0), m_usGameServerUniqueID(0), m_ucType(0), m_ucRotationServerID(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_RESET_CRAFTPOINT_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(513)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_RETURN_RENTED_PAWN_REQ::CPacket_C2S_RETURN_RENTED_PAWN_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_RETURN_RENTED_PAWN_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, const MtTypedArray<CDataPawnFeedback>& in_PawnFeedbackList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(52)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_PawnFeedbackList) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SELL_ITEM_REQ::CPacket_C2S_SELL_ITEM_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_SELL_ITEM_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataStorageItemUIDList>& in_SellItemList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(229)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SellItemList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE::CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE() : m_usError(0), m_Data(4096, MtMemoryStream::MODE_READ | MtMemoryStream::MODE_WRITE | MtMemoryStream::MODE_EXPAND, MtMemory::getAllocator(18)), m_bIsReceived(false) {
    // unproven
}

inline nUserSession::CPacket_C2S_SEND_BINARY_MSG_NOTICE::CPacket_C2S_SEND_BINARY_MSG_NOTICE() : m_usError(0), m_Data(4096, MtMemoryStream::MODE_READ | MtMemoryStream::MODE_WRITE | MtMemoryStream::MODE_EXPAND, MtMemory::getAllocator(18)), m_bIsReceived(false) {
    // unproven
}

inline nUserSession::CPacket_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ::CPacket_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataOrderConditionInfo>& in_OrderConditionInfoList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(133)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_OrderConditionInfoList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ::CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_SEND_TELL_MSG_REQ::CPacket_C2S_SEND_TELL_MSG_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_SET_ABILITY_REQ::CPacket_C2S_SET_ABILITY_REQ() : m_usError(0), m_ucJob(0), m_ucSlotNo(0), m_unAbilityID(0), m_ucAbilityLv(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_SET_ARISEN_PROFILE_REQ::CPacket_C2S_SET_ARISEN_PROFILE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_SET_ARISEN_PROFILE_REQ::WritePacket(CPacket* pPacket, const CArisenProfile& in_ArisenProfile) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(263)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ArisenProfile) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ::WritePacket(CPacket* pPacket, const u8(&in_Bin)[1024]) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(75)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Bin) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ::CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_SET_CONTEXT_BASE_NOTICE::CPacket_C2S_SET_CONTEXT_BASE_NOTICE() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_SET_CONTEXT_BASE_NOTICE::WritePacket(CPacket* pPacket, const CContextSetBase& in_ContextBase) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(426)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ContextBase) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_CONTEXT_NOTICE::CPacket_C2S_SET_CONTEXT_NOTICE() : m_usError(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_SET_FAVORITE_PAWN_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(57)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_MATCHING_PROFILE_REQ::CPacket_C2S_SET_MATCHING_PROFILE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_SET_MATCHING_PROFILE_REQ::WritePacket(CPacket* pPacket, const CMatchingProfile& in_MatchingProfile) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(355)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_MatchingProfile) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_MESSAGE_SET_REQ::CPacket_C2S_SET_MESSAGE_SET_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_SET_OFF_ABILITY_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(207)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SET_OFF_PAWN_ABILITY_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_SlotNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(209)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SET_OFF_SKILL_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u8 in_SlotNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(206)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_OM_INSTANT_KEY_VALUE_REQ::CPacket_C2S_SET_OM_INSTANT_KEY_VALUE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_SET_OM_INSTANT_KEY_VALUE_REQ::WritePacket(CPacket* pPacket, const COmData& in_Data) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(155)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Data.m_ulKey) != 0) {
                    if (::nPacket::Write(*pPacket, in_Data.m_ulValue) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SET_ONLINE_STATUS_REQ::WritePacket(CPacket* pPacket, u8 in_StatusID, b8 in_IsSaveSetting) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(170)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_StatusID) != 0) {
                    if (::nPacket::Write(*pPacket, in_IsSaveSetting) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_PAWN_ABILITY_REQ::CPacket_C2S_SET_PAWN_ABILITY_REQ() : m_usError(0), m_unPawnID(0), m_ucJob(0), m_ucSlotNo(0), m_unAbilityID(0), m_ucAbilityLv(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_SET_PAWN_PROFILE_COMMENT_REQ::CPacket_C2S_SET_PAWN_PROFILE_COMMENT_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_SET_PAWN_PROFILE_COMMENT_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId, const char* in_strComment) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(266)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    if (::nPacket::Write(*pPacket, in_strComment) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_PAWN_PROFILE_REQ::CPacket_C2S_SET_PAWN_PROFILE_REQ() : m_usError(0), m_unPawnId(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_SET_PAWN_SKILL_REQ::CPacket_C2S_SET_PAWN_SKILL_REQ() {
    m_usError = 0;
    m_unPawnID = 0;
    m_ucJob = 0;
    m_ucSlotNo = 0;
    m_unSkillID = 0;
    m_ucSkillLv = 0;
    m_bIsReceived = false;
}

inline s32 nUserSession::CPacket_C2S_SET_PRESET_ABILITY_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_PresetNo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(223)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_PresetNo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_PRESET_ABILITY_NAME_REQ::CPacket_C2S_SET_PRESET_ABILITY_NAME_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_SET_PRESET_ABILITY_NAME_REQ::WritePacket(CPacket* pPacket, u8 in_PresetNo, const char* in_strPresetName) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(221)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PresetNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_strPresetName) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SET_PRIORITY_QUEST_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(106)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SET_SHORTCUT_LIST_REQ::CPacket_C2S_SET_SHORTCUT_LIST_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_SET_SKILL_REQ::CPacket_C2S_SET_SKILL_REQ() : m_usError(0), m_ucJob(0), m_ucSlotNo(0), m_unSkillID(0), m_ucSkillLv(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_SET_WORLD_INFO_REQ::CPacket_C2S_SET_WORLD_INFO_REQ() : m_usError(0), m_unWorldID(0u), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_SET_WORLD_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_WorldID, const CWorldInfo& in_WorldInfo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(10)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_WorldID) != 0) {
                    if (::nPacket::Write(*pPacket, in_WorldInfo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(489)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_STAMP_BONUS_CHECK_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(487)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_STAMP_BONUS_GET_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(486)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_STAMP_BONUS_RECIEVE_REQ::WritePacket(CPacket* pPacket, u8 in_BonusType) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(488)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BonusType) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_START_ATTACH_ELEMENT_REQ::CPacket_C2S_START_ATTACH_ELEMENT_REQ() : m_usError(0), m_unCraftMainPawnID(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_START_CRAFT_REQ::CPacket_C2S_START_CRAFT_REQ() : m_usError(0), m_unRecipeID(0), m_unCraftMainPawnID(0), m_unCreateCount(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_START_DETACH_ELEMENT_REQ::CPacket_C2S_START_DETACH_ELEMENT_REQ() : m_usError(0), m_unCraftMainPawnID(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ::CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ() : m_usError(0), m_ucColor(0), m_unCraftMainPawnID(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_START_EQUIP_GRADE_UP_REQ::CPacket_C2S_START_EQUIP_GRADE_UP_REQ() : m_usError(0), m_unCraftMainPawnID(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_STAY_INN_REQ::CPacket_C2S_STAY_INN_REQ() : m_usError(0), m_unInnID(0), m_unPrice(0), m_unHpMax(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ::CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ() : m_usError(0), m_unPrice(0), m_unHpMax(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_SUPPORT_POINT_GET_RATE_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(504)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_SUPPORT_POINT_USE_REQ::CPacket_C2S_SUPPORT_POINT_USE_REQ() : m_usError(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_DELETE_REQ::WritePacket(CPacket* pPacket, u64 in_Id) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(453)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ::WritePacket(CPacket* pPacket, u64 in_Id) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(452)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ::WritePacket(CPacket* pPacket, u32 in_Offset, u32 in_Num) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(448)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Offset) != 0) {
                    if (::nPacket::Write(*pPacket, in_Num) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(449)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(447)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_TEXT_REQ::WritePacket(CPacket* pPacket, u64 in_Id) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(450)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(152)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_TRANING_ROOM_SET_ENEMY_REQ::WritePacket(CPacket* pPacket, u32 in_ID, u32 in_LV) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(153)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LV) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ::WritePacket(CPacket* pPacket, u8 in_CharacterShareRange, u8 in_PawnShareRange) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(267)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterShareRange) != 0) {
                    if (::nPacket::Write(*pPacket, in_PawnShareRange) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ::CPacket_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ::WritePacket(CPacket* pPacket, u8 in_UpdateType, const CEditInfo& in_EditInfo) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(480)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_UpdateType) != 0) {
                    if (::nPacket::Write(*pPacket, in_EditInfo) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_NAME_REQ::CPacket_C2S_UPDATE_EQUIP_PRESET_NAME_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_NAME_REQ::WritePacket(CPacket* pPacket, u32 in_PresetNo, const char* in_strPresetName) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(321)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PresetNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_strPresetName) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_REQ::CPacket_C2S_UPDATE_EQUIP_PRESET_REQ() : m_usError(0), m_unPresetNo(0), m_unPawnID(0), m_unType(0), m_bIsReceived(false) {
}

inline nUserSession::CPacket_C2S_UPDATE_EXP_MODE_REQ::CPacket_C2S_UPDATE_EXP_MODE_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_UPDATE_EXP_MODE_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataJobExpMode>& in_UpdateExpModeList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(565)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_UpdateExpModeList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ::WritePacket(CPacket* pPacket, b8 in_Hide) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(315)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Hide) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ::WritePacket(CPacket* pPacket, b8 in_Hide) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(317)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Hide) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ::WritePacket(CPacket* pPacket, b8 in_Hide) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(316)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Hide) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ::WritePacket(CPacket* pPacket, b8 in_Hide) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(318)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Hide) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_UPDATE_LAST_BASE_NTC::WritePacket(CPacket* pPacket, u32 in_BaseID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(268)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BaseID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ::CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ() {
    m_usError = 0;
    m_ucSlotNo = 0;
    m_ucUpdateType = 0;
    m_bIsReceived = false;
}

inline nUserSession::CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ::CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ() : m_usError(0), m_unPawnID(0), m_bIsReceived(false) {
}

inline s32 nUserSession::CPacket_C2S_UPDATE_PAWN_SHARE_RANGE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_ShareRange) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(69)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_ShareRange) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_USE_BAG_ITEM_REQ::CPacket_C2S_USE_BAG_ITEM_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_USE_BAG_ITEM_REQ::WritePacket(CPacket* pPacket, const char* in_strUID, u32 in_Num) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(76)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_strUID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Num) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline nUserSession::CPacket_C2S_USE_JOB_ITEMS_REQ::CPacket_C2S_USE_JOB_ITEMS_REQ() {
    // unproven
}

inline s32 nUserSession::CPacket_C2S_USE_JOB_ITEMS_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataItemUIDList>& in_ItemUIDList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(77)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ItemUIDList) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_WARP_END_NTC::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(169)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nUserSession::CPacket_C2S_WEATHER_FORECAST_GET_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(463)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}
