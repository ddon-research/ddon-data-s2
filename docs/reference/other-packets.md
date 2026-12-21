# Other packets

<!-- feature:other-packets begin -->
The [S2C](glossary.md#packet-direction) [packets](glossary.md#packet) of the export's `Protocol/UserSession/S2C.h` that no feature's packets or files page lists: 354 of its 781 classes, among them the quest, item, job and world packets, whose features have no packets page, and the packets other pages drop as another feature's. The members are those the export defines, less `m_usError` and `m_bIsReceived`, which every S2C packet carries; `m_nResult`, the answer of a reply, is kept.

Generated from the export's headers; do not edit by hand.

| Packet | Members |
| --- | --- |
| `S2C_ABILITY_SET_NTC` | `m_unCharacterId : u32`, `m_AbilityData : CContextAcquirementData` |
| `S2C_ACQUIREMENT_LEARN_NTC` | `m_SkillParamList : MtTypedArray<CDataSkillLevelBaseParam>`, `m_AbilityParamList : MtTypedArray<CDataAbilityLevelBaseParam>` |
| `S2C_ACTIVATE_JOB_ORDER_RES` | `m_nResult : s32`, `m_ucJobID : u8`, `m_ucRewardType : u8`, `m_unRewardNo : u32`, `m_ucRewardLv : u8` |
| `S2C_AREA_CHANGE_RES` | `m_nResult : s32`, `m_unStageNo : u32`, `m_bIsBase : b8`, `m_StageFeatureList : MtTypedArray<CDataCommonU32>` |
| `S2C_AREA_POINT_UP_NTC` | `m_unAreaID : u32`, `m_unAddPoint : u32`, `m_unAddPointByCharge : u32`, `m_unTotalPoint : u32`, `m_unWeekPoint : u32`, `m_bCanRankUp : b8` |
| `S2C_AREA_RANK_UP_READY_NTC` | `m_AreaRankList : MtTypedArray<CDataAreaRank>` |
| `S2C_AREA_RANK_UP_RES` | `m_nResult : s32`, `m_unAreaId : u32`, `m_unAreaRank : u32`, `m_unAreaPoint : u32`, `m_unNextAreaPoint : u32`, `m_ReleaseList : MtTypedArray<CDataCommonU32>`, `m_ReleaseWarpList : MtTypedArray<CDataCommonU32>` |
| `S2C_AREA_WARP_RES` | `m_nResult : s32`, `m_unWarpPointID : u32`, `m_unRim : u32` |
| `S2C_BAZAAR_GET_TAX_PRICE_RES` | `m_nResult : s32`, `m_unTax : u32`, `m_unPrice : u32` |
| `S2C_BUY_AREA_QUEST_HINT_RES` | `m_nResult : s32`, `m_unUpdateGold : u32` |
| `S2C_CANCEL_CRAFT_RES` | `m_nResult : s32` |
| `S2C_CANCEL_FRIEND_APPLICATION_NTC` | `m_unCharacterId : u32` |
| `S2C_CANCEL_PRIORITY_QUEST_RES` | `m_nResult : s32`, `m_unQuestScheduleId : u32` |
| `S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE` | `m_unCharacterID : u32`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>` |
| `S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES` | `m_unResult : u32`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>` |
| `S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE` | `m_unCharacterID : u32`, `m_ucJob : u8`, `m_EquipItemList : MtTypedArray<CDataEquipItemInfo>`, `m_VisualEquipItemList : MtTypedArray<CDataEquipItemInfo>` |
| `S2C_CHANGE_CHARACTER_EQUIP_NOTICE` | `m_unCharacterID : u32`, `m_EquipItemList : MtTypedArray<CDataEquipItemInfo>`, `m_VisualEquipItemList : MtTypedArray<CDataEquipItemInfo>` |
| `S2C_CHANGE_CHARACTER_EQUIP_RES` | `m_unResult : u32`, `m_CharacterEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>` |
| `S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES` | `m_unResult : u32`, `m_CharacterEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>` |
| `S2C_CHANGE_JOB_NOTICE` | `m_unCharacterID : u32`, `m_CharacterJobData : CCharacterJobData`, `m_EquipItemList : MtTypedArray<CDataEquipItemInfo>`, `m_VisualEquipItemList : MtTypedArray<CDataEquipItemInfo>`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>`, `m_SetAbilityParamList : MtTypedArray<CDataSetAcquirementParam>`, `m_LearnNormalSkillParamList : MtTypedArray<CDataLearnNormalSkillParam>`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>` |
| `S2C_CHANGE_JOB_RES` | `m_nResult : s32`, `m_CharacterJobData : CCharacterJobData`, `m_CharacterEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>`, `m_AddItemList : MtTypedArray<CDataItemList>`, `m_BagItemList : MtTypedArray<CDataItemList>`, `m_StorageItemList : MtTypedArray<CDataItemList>`, `m_DifferentEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>`, `m_SetAbilityParamList : MtTypedArray<CDataSetAcquirementParam>`, `m_LearnNormalSkillParamList : MtTypedArray<CDataLearnNormalSkillParam>`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>`, `m_PlayPointData : CPlayPointData` |
| `S2C_CHARACTER_ADD_WALLET_POINT_NOTICE` | `m_UpdateWallet : CUpdateWalletPoint` |
| `S2C_CHARACTER_JOB_EXP_UP_NOTICE` | `m_ucJob : u8`, `m_unAddExp : u32`, `m_unExtraBonusExp : u32`, `m_unTotalExp : u32`, `m_ucType : u8` |
| `S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE` | `m_unCharacterID : u32`, `m_ucJob : u8`, `m_unLevel : u32`, `m_CharacterLevelParam : CCharacterLevelParam` |
| `S2C_CHARACTER_JOB_LEVEL_UP_NOTICE` | `m_ucJob : u8`, `m_unLevel : u32`, `m_unAddJobPoint : u32`, `m_unTotalJobPoint : u32`, `m_CharacterLevelParam : CCharacterLevelParam` |
| `S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE` | `m_unCharacterID : u32`, `m_ucJob : u8`, `m_unLevel : u32` |
| `S2C_CHARACTER_SUB_WALLET_POINT_NOTICE` | `m_UpdateWallet : CUpdateWalletPoint` |
| `S2C_CHECK_QUEST_DISTRIBUTION_RES` | `m_unQuestScheduleId : u32`, `m_bIsDistribution : b8` |
| `S2C_CLAN_CAN_CREATE_RES` | `m_nResult : s32` |
| `S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES` | `m_nResult : s32`, `m_JoinReqList : MtTypedArray<CDataClanJoinRequest>` |
| `S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES` | `m_nResult : s32`, `m_JoinReqList : MtTypedArray<CDataClanJoinRequest>` |
| `S2C_CLAN_QUEST_CLEAR_NTC` | `m_unQuestId : u32` |
| `S2C_CLAN_UPDATE_COMMON_NTC` | `m_Notice : CClanNoticePackage` |
| `S2C_COG_GET_ID_RES` | `m_unResult : u32`, `m_wstrCogId : MtString` |
| `S2C_COG_GET_SESSION_KEY_RES` | `m_nResult : s32`, `m_wstrSessionKey : MtString` |
| `S2C_COG_LOGIN_SKIP_DISABLE_RES` | `m_nResult : s32`, `m_ucFlag : u8` |
| `S2C_COG_LOGIN_SKIP_FLAG_RES` | `m_nResult : s32`, `m_ucFlag : u8` |
| `S2C_CONSUME_STORAGE_ITEM_RES` | `m_nResult : s32` |
| `S2C_CRAFT_EXP_UP_NOTICE` | `m_unPawnID : u32`, `m_unAddExp : u32`, `m_unExtraBonusExp : u32`, `m_unTotalExp : u32`, `m_unCraftRankLimit : u32` |
| `S2C_CRAFT_RANK_UP_NOTICE` | `m_unPawnID : u32`, `m_unCraftRank : u32`, `m_unAddCraftPoint : u32`, `m_unTotalCraftPoint : u32` |
| `S2C_CRAFT_SKILL_ANALYZE_RES` | `m_nResult : s32`, `m_AnalyzeResultList : MtTypedArray<CDataCraftSkillAnalyzeResult>` |
| `S2C_CRAFT_SKILL_UP_RES` | `m_nResult : s32`, `m_unPawnID : u32`, `m_unSkillType : u32`, `m_unSkillLevel : u32`, `m_unUseCraftPoint : u32`, `m_unRemainCraftPoint : u32` |
| `S2C_CRAFT_TIME_SAVE_RES` | `m_nResult : s32`, `m_unPawnID : u32`, `m_unRemainTime : u32` |
| `S2C_CRITICAL_ERROR_NOTICE` | `m_nErrorNo : s32` |
| `S2C_CUSTOM_SKILL_SET_NTC` | `m_unCharacterId : u32`, `m_CustomSkillData : CContextAcquirementData` |
| `S2C_CYCLE_CONTENTS_ENABLE_NOTICE` | `m_unCycleContentsScheduleId : u32`, `m_bIsEnable : b8` |
| `S2C_CYCLE_CONTENTS_END_NOTICE` | `m_unCycleContentsScheduleId : u32`, `m_ucCategory : u8` |
| `S2C_CYCLE_CONTENTS_PLAY_END_NOTICE` | `m_CycleContentsPlayEnd : CCycleContentsPlayEnd` |
| `S2C_CYCLE_CONTENTS_PLAY_END_RES` | `m_unResult : u32` |
| `S2C_CYCLE_CONTENTS_PLAY_START_RES` | `m_nResult : s32` |
| `S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES` | `m_nResult : s32` |
| `S2C_DEBUG_COMMAND_RES` | `m_nResult : s32`, `m_wstrCommand : MtString` |
| `S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES` | `m_nResult : s32` |
| `S2C_DEBUG_GET_QUEST_FLAG_RES` | `m_nResult : s32`, `m_QuestFlagList : MtTypedArray<CDataQuestFlag>` |
| `S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES` | `m_QuestLayoutFlagList : MtTypedArray<CDataQuestLayoutFlag>` |
| `S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE` | `m_MainQuestList : MtTypedArray<CDataMainQuestList>`, `m_WorldManageQuestList : MtTypedArray<CDataWorldManageQuestList>` |
| `S2C_DEBUG_MAIN_QUEST_JUMP_RES` | `m_nResult : s32` |
| `S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE` | `m_unQuestScheduleId : u32`, `m_unNum : u32` |
| `S2C_DEBUG_QUEST_RESET_ALL_RES` | `m_nResult : s32`, `m_ucQuestType : u8` |
| `S2C_DEBUG_QUEST_RESET_RES` | `m_nResult : s32` |
| `S2C_DEBUG_SET_QUEST_FLAG_RES` | `m_nResult : s32` |
| `S2C_DECIDE_CHARACTER_ID_RES` | `m_nResult : s32`, `m_unCharacterID : u32`, `m_CharacterInfo : CCharacterInfo`, `m_bIsReturnPrepare : b8`, `m_ucBin[1024] : u8` |
| `S2C_DECIDE_DELIVERY_ITEM_NOTICE` | `m_unQuestScheduleId : u32`, `m_unProcessNo : u32` |
| `S2C_DECIDE_DELIVERY_ITEM_RES` | `m_nResult : s32`, `m_unQuestScheduleId : u32`, `m_usProcessNo : u16` |
| `S2C_DELIVER_ITEM_NOTICE` | `m_DeliveredItemRecord : CDeliveredItemRecord` |
| `S2C_DELIVER_ITEM_RES` | `m_nResult : s32`, `m_unQuestScheduleId : u32`, `m_usProcessNo : u16` |
| `S2C_END_DISTRIBUTION_QUEST_CANCEL_RES` | `m_nResult : s32`, `m_ExpiredQuestList : MtTypedArray<CDataExpiredQuestList>` |
| `S2C_EQUIP_BIND_NOTICE` | `m_ucType : u8`, `m_EquipBindList : MtTypedArray<CDataEquipBindNotice>` |
| `S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES` | `m_nResult : s32`, `m_List : MtTypedArray<CDataAchievementCategory>` |
| `S2C_EVENT_ACHIEVEMENT_LIST_RES` | `m_nResult : s32`, `m_ucCategoryId : u8`, `m_List : MtTypedArray<CDataEventAchievementData>` |
| `S2C_EVENT_CODE_INPUT_RES` | `m_nResult : s32`, `m_wstrName : MtString` |
| `S2C_EXCHANGE_DISPEL_ITEM_RES` | `m_nResult : s32`, `m_DispelItemResultList : MtTypedArray<CDataDispelResultInfo>` |
| `S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES` | `m_nResult : s32`, `m_unStageId : u32`, `m_Value : COmData`, `m_ulValueOld : u32` |
| `S2C_EXTEND_EQUIP_SLOT_NTC` | `m_ucSlot : u8`, `m_ucAddNum : u8`, `m_ucTotalNum : u8` |
| `S2C_EXTEND_ITEM_SLOT_NTC` | `m_ucCategory : u8`, `m_usAddNum : u16`, `m_usTotalNum : u16` |
| `S2C_FAVORITE_WARP_RES` | `m_nResult : s32`, `m_unWarpPointID : u32`, `m_unrim : u32` |
| `S2C_FINISH_CRAFT_NOTICE` | `m_unPawnID : u32` |
| `S2C_FORT_DEFENSE_NOTICE` | `m_FortDefenseNoticeDataList : MtTypedArray<CDataFortDefenseNoticeData>`, `m_QuestContentsSituationInfoDetailList : MtTypedArray<CDataQuestContentsSituationInfoDetail>` |
| `S2C_FORT_DEFENSE_PLAY_START_NOTICE` | `m_FortDefensePlayStartData : CFortDefensePlayStartData` |
| `S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE` | `m_unCycleContentsScheduleId : u32`, `m_QuestContentsSituationInfoList : MtTypedArray<CDataQuestContentsSituationInfo>` |
| `S2C_FURNITURE_LAYOUT_RES` | `m_nResult : s32` |
| `S2C_FURNITURE_LIST_GET_RES` | `m_nResult : s32`, `m_FurnitureList : MtTypedArray<CDataFurnitureLayout>`, `m_MyRoomOption : CMyRoomOption` |
| `S2C_GAIN_CHARACTER_PARAM_NTC` | `m_unCharacterId : u32`, `m_unHpMaxGain : u32`, `m_unStaminaMaxGain : u32`, `m_unAttackGain : u32`, `m_unDefenseGain : u32`, `m_unMagicAttackGain : u32`, `m_unMagicDefenseGain : u32` |
| `S2C_GAME_SERVER_CERT_NOTICE` | `m_ucOpenModulo[256] : u8`, `m_ucOpenExpo[16] : u8`, `m_unOpenHash[5] : u32` |
| `S2C_GAME_TIME_BASEINFO_NTC` | `m_GameTimeBaseInfo : CGameTimeBaseInfo` |
| `S2C_GAME_TIME_GET_BASEINFO_RES` | `m_nResult : s32`, `m_GameTimeBaseInfo : CGameTimeBaseInfo`, `m_WeatherLoop : MtTypedArray<CDataWeatherLoop>`, `m_WeatherSchedule : MtTypedArray<CDataWeatherSchedule>`, `m_unMoonAgeLoopSec : u32`, `m_MoonSchedule : MtTypedArray<CDataMoonSchedule>` |
| `S2C_GET_ABILITY_COST_RES` | `m_nResult : s32`, `m_unCostMax : u32` |
| `S2C_GET_ACQUIRABLE_ABILITY_LIST_RES` | `m_nResult : s32`, `m_AbilityParamList : MtTypedArray<CDataAbilityParam>` |
| `S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES` | `m_nResult : s32`, `m_NormalSkillParamList : MtTypedArray<CDataNormalSkillParam>` |
| `S2C_GET_ACQUIRABLE_SKILL_LIST_RES` | `m_nResult : s32`, `m_SkillParamList : MtTypedArray<CDataSkillParam>` |
| `S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES` | `m_nResult : s32`, `m_ElementList : MtTypedArray<CDataJobOrbDevoteElement>` |
| `S2C_GET_ALL_ORB_ELEMENT_LIST_RES` | `m_nResult : s32`, `m_LastElement : CDataOrbElement`, `m_TrunkElementList : OrbElementVec`, `m_ElementGroupList : OrbElementGroupVec` |
| `S2C_GET_ALL_PLAYER_CONTEXT_NOTICE` | `m_unCharacterID : u32`, `m_Context : CAllContextPlayer` |
| `S2C_GET_ALL_PLAYER_CONTEXT_RES` | `m_nResult : s32`, `m_unCharacterID : u32`, `m_Context : CAllContextPlayer` |
| `S2C_GET_AREA_BASE_INFO_LIST_RES` | `m_nResult : s32`, `m_AreaBaseInfoList : MtTypedArray<CDataAreaBaseInfo>` |
| `S2C_GET_AREA_BONUS_LIST_RES` | `m_nResult : s32`, `m_AreaBonusList : MtTypedArray<CDataAreaBonus>` |
| `S2C_GET_AREA_INFO_LIST_RES` | `m_nResult : s32`, `m_AreaInfoList : MtTypedArray<CDataAreaInfoList>` |
| `S2C_GET_AREA_MASTER_INFO_RES` | `m_nResult : s32`, `m_unAreaId : u32`, `m_unRank : u32`, `m_unPoint : u32`, `m_unWeekPoint : u32`, `m_unLastWeekPoint : u32`, `m_unToNextPoint : u32`, `m_ReleaseList : MtTypedArray<CDataCommonU32>`, `m_bCanReciveSupply : b8`, `m_bCanRankUp : b8`, `m_SupplyItemInfoList : MtTypedArray<CDataBorderSupplyItem>`, `m_AreaRankUpQuestInfoList : MtTypedArray<CDataAreaRankUpQuestInfo>` |
| `S2C_GET_AREA_POINT_DEBUG_RES` | `m_nResult : s32` |
| `S2C_GET_AREA_QUEST_HINT_LIST_RES` | `m_nResult : s32`, `m_AreaQuestHintList : MtTypedArray<CDataAreaQuestHint>` |
| `S2C_GET_AREA_RELEASE_LIST_RES` | `m_nResult : s32`, `m_ReleaseAreaInfoSetList : MtTypedArray<CDataReleaseAreaInfoSet>` |
| `S2C_GET_AREA_REWARD_INFO_RES` | `m_nResult : s32`, `m_RewardItemInfoListList : MtTypedArray<CDataRewardItemInfo>` |
| `S2C_GET_AREA_SUPPLY_INFO_RES` | `m_nResult : s32`, `m_ucSupplyGrade : u8`, `m_RewardItemInfoList : MtTypedArray<CDataRewardItemInfo>` |
| `S2C_GET_AREA_SUPPLY_RES` | `m_nResult : s32` |
| `S2C_GET_AREA_WARP_POINT_LIST_RES` | `m_nResult : s32`, `m_AreaWarpPointList : MtTypedArray<CDataAreaWarpPoint>` |
| `S2C_GET_ARISEN_PROFILE_RES` | `m_nResult : s32`, `m_ArisenProfile : CArisenProfile` |
| `S2C_GET_AVAILABLE_BACKGROUND_LIST_RES` | `m_nResult : s32`, `m_BackgroundIdList : MtTypedArray<CDataCommonU32>` |
| `S2C_GET_CAP_RES` | `m_unResult : u32`, `m_unCAP : u32` |
| `S2C_GET_CHARACTER_EQUIP_LIST_RES` | `m_unResult : u32`, `m_CharacterEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>`, `m_PawnEquipItemList : MtTypedArray<CDataS2CPawnEquipInfo>` |
| `S2C_GET_CHARACTER_SKILL_INFO_NTC` | `m_unCharacterID : u32`, `m_ucJobID : u8`, `m_NormalSkillList : MtTypedArray<CDataNormalSkillParam>`, `m_SetCustomSkillList : MtTypedArray<CDataSetAcquirementParam>`, `m_SetAbilityList : MtTypedArray<CDataSetAcquirementParam>`, `m_unAbilityCostMax : u32` |
| `S2C_GET_CHEAT_INFO_REQ` | *(none)* |
| `S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES` | `m_nResult : s32`, `m_ShortcutList : MtTypedArray<CDataCommunicationShortCut>` |
| `S2C_GET_CRAFT_GRADEUP_RECIPE_RES` | `m_nResult : s32`, `m_ucCategory : u8`, `m_RecipeList : MtTypedArray<CDataMDataCraftGradeupRecipe>`, `m_UnknownItemList : MtTypedArray<CDataCommonU32>`, `m_bIsEnd : b8` |
| `S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES` | `m_nResult : s32`, `m_SkillRateList : MtTypedArray<CDataCraftSkillRate>` |
| `S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES` | `m_nResult : s32`, `m_LockedElementList : MtTypedArray<CDataItemEquipElement>` |
| `S2C_GET_CRAFT_PRODUCT_INFO_RES` | `m_nResult : s32`, `m_CraftProductInfo : CCraftProductInfo` |
| `S2C_GET_CRAFT_PRODUCT_RES` | `m_nResult : s32`, `m_CraftProduct : CCraftProduct`, `m_UpdateItemList : MtTypedArray<CDataItemUpdateResult>` |
| `S2C_GET_CRAFT_PROGRESS_LIST_RES` | `m_nResult : s32`, `m_CraftProgressList : MtTypedArray<CDataCraftProgress>`, `m_CraftMyPawnList : MtTypedArray<CDataCraftPawnList>`, `m_CreatedReicpeList : MtTypedArray<CDataCommonU32>` |
| `S2C_GET_CRAFT_RECIPE_DESIGNATE_RES` | `m_nResult : s32`, `m_ucCategory : u8`, `m_RecipeList : MtTypedArray<CDataMDataCraftRecipe>`, `m_ItemList : MtTypedArray<CDataCommonU32>` |
| `S2C_GET_CRAFT_SETTING_RES` | `m_nResult : s32`, `m_ColorRegulateItemList : MtTypedArray<CDataCommonU32>`, `m_TimeSaveCostList : MtTypedArray<CDataCraftTimeSaveCost>`, `m_unReasonableCraftLv : u32`, `m_unCraftItemLv : u32`, `m_ucCreateCountMax : u8` |
| `S2C_GET_CURRENT_SET_ABILITY_LIST_RES` | `m_nResult : s32`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_GET_CURRENT_SET_SKILL_LIST_RES` | `m_nResult : s32`, `m_NormalSkillList : MtTypedArray<CDataNormalSkillParam>`, `m_SetCustomSkillList : MtTypedArray<CDataSetAcquirementParam>`, `m_SetAbilityList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES` | `m_nResult : s32`, `m_unCycleContentsScheduleId : u32`, `m_BorderRewardRecordList : MtTypedArray<CDataBorderRewardRecord>` |
| `S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES` | `m_nResult : s32`, `m_CycleContentsNewsList : MtTypedArray<CDataCycleContentsNews>` |
| `S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES` | `m_unResult : u32`, `m_unCycleContentsScheduleId : u32`, `m_QuestPointDetail : CQuestPointDetail` |
| `S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES` | `m_unResult : u32`, `m_unCycleContentsScheduleId : u32`, `m_QuestPointDetail : CQuestPointDetail` |
| `S2C_GET_CYCLE_CONTENTS_REWARD_RES` | `m_nResult : s32`, `m_unCycleContentsScheduleId : u32`, `m_CycleContentsRewardList : MtTypedArray<CDataCycleContentsReward>`, `m_bIsAddRewardBox : b8` |
| `S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES` | `m_nResult : s32`, `m_unCycleContentsScheduleId : u32`, `m_QuestContentsSituationInfoList : MtTypedArray<CDataQuestContentsSituationInfo>` |
| `S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES` | `m_nResult : s32`, `m_CycleContentsStateList : MtTypedArray<CDataCycleContentsStateList>` |
| `S2C_GET_DISPEL_ITEM_LIST_RES` | `m_nResult : s32`, `m_DispelBaseItemList : MtTypedArray<CDataDispelBaseItem>` |
| `S2C_GET_DISPEL_ITEM_SETTING_RES` | `m_nResult : s32`, `m_DispelCategoryInfo : MtTypedArray<CDataDispelCategoryInfo>` |
| `S2C_GET_DROP_ITEM_LIST_RES` | `m_nResult : s32`, `m_LayoutId : CStageLayoutID`, `m_unId : u32`, `m_ItemList : MtTypedArray<CDataGatheringItemElement>` |
| `S2C_GET_DROP_ITEM_RES` | `m_nResult : s32`, `m_LayoutId : CStageLayoutID`, `m_unId : u32`, `m_GatheringItemGetRequestList : MtTypedArray<CDataGatheringItemGetRequest>` |
| `S2C_GET_DROP_ITEM_SET_LIST_RES` | `m_nResult : s32`, `m_LayoutId : CStageLayoutID`, `m_SetList : MtTypedArray<CDataLayoutItemData>` |
| `S2C_GET_END_CONTENTS_GROUP_RES` | `m_nResult : s32`, `m_unGroupID : u32`, `m_unEndContentsType : u32`, `m_EndContentsGroup : CEndContentsGroup` |
| `S2C_GET_EQUIP_PRESET_LIST_RES` | `m_unResult : u32`, `m_EquipPresetList : MtTypedArray<CDataEquipPreset>` |
| `S2C_GET_EXP_MODE_RES` | `m_nResult : s32`, `m_ucMode : u8` |
| `S2C_GET_FAVORITE_WARP_POINT_LIST_RES` | `m_nResult : s32`, `m_FavoriteWarpPointList : MtTypedArray<CDataFavoriteWarpPoint>`, `m_unSlotIDMax : u32` |
| `S2C_GET_GAME_SETTING_RES` | `m_nResult : s32`, `m_GameSetting : CGameSetting` |
| `S2C_GET_GATHERING_ITEM_LIST_RES` | `m_nResult : s32`, `m_LayoutId : CStageLayoutID`, `m_unPosId : u32`, `m_wstrGatheringItemUID : MtString`, `m_bIsGatheringItemBreak : b8`, `m_ItemList : MtTypedArray<CDataGatheringItemElement>` |
| `S2C_GET_GATHERING_ITEM_RES` | `m_nResult : s32`, `m_LayoutId : CStageLayoutID`, `m_unPosId : u32`, `m_GatheringItemGetRequestList : MtTypedArray<CDataGatheringItemGetRequest>` |
| `S2C_GET_INSTANT_KEY_VALUE_STR_RES` | `m_ucResult : u8`, `m_wstrValue : MtString` |
| `S2C_GET_INSTANT_KEY_VALUE_UL_RES` | `m_ucResult : u8`, `m_unValue : u32` |
| `S2C_GET_ITEM_SET_LIST_RES` | `m_nResult : s32`, `m_LayoutId : CStageLayoutID`, `m_SetList : MtTypedArray<CDataLayoutItemData>` |
| `S2C_GET_ITEM_SORTDATA_BIN_RES` | `m_nResult : s32`, `m_SortData : MtTypedArray<CDataItemSort>` |
| `S2C_GET_ITEM_STORAGE_INFO_RES` | `m_nResult : s32`, `m_GameItemStorageInfoList : MtTypedArray<CDataGameItemStorageInfo>` |
| `S2C_GET_JOB_CHANGE_LIST_RES` | `m_nResult : s32`, `m_JobChangeInfo : MtTypedArray<CDataJobChangeInfo>`, `m_JobReleaseInfo : MtTypedArray<CDataJobChangeInfo>`, `m_PawnJobChangeInfoList : MtTypedArray<CDataPawnJobChangeInfo>`, `m_PlayPointList : MtTypedArray<CDataJobPlayPoint>` |
| `S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES` | `m_nResult : s32`, `m_ucJobID : u8`, `m_ActiveJobOrderList : ActiveJobOrderVec` |
| `S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES` | `m_nResult : s32`, `m_TreeStatusList : MtTypedArray<CDataJobOrbTreeStatus>` |
| `S2C_GET_LEADER_AREA_RELEASE_LIST_RES` | `m_nResult : s32`, `m_ReleaseAreaInfoSetList : MtTypedArray<CDataReleaseAreaInfoSet>` |
| `S2C_GET_LEARNED_ABILITY_LIST_RES` | `m_nResult : s32`, `m_LearnedAcquirementParamList : MtTypedArray<CDataLearnedAcquirementParam>` |
| `S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES` | `m_nResult : s32`, `m_NormalSkillParamList : MtTypedArray<CDataNormalSkillParam>` |
| `S2C_GET_LEARNED_SKILL_LIST_RES` | `m_nResult : s32`, `m_LearnedAcquirementParamList : MtTypedArray<CDataLearnedAcquirementParam>` |
| `S2C_GET_LIGHT_QUEST_LIST_RES` | `m_nResult : s32`, `m_unBaseID : u32`, `m_LightQuestList : MtTypedArray<CDataLightQuestList>`, `m_ucNotCompleteQuestNum : u8`, `m_ucGpCompletePriceGp : u8`, `m_bGpCompleteEnable : b8` |
| `S2C_GET_LIMIT_BREAK_RECIPE_RES` | `m_nResult : s32`, `m_LimitBreakRecipeList : MtTypedArray<CDataCraftRankLimitBreakRecipe>` |
| `S2C_GET_LOT_QUEST_LIST_RES` | `m_nResult : s32`, `m_unLotQuestType : u32`, `m_LotQuestList : MtTypedArray<CDataLotQuestList>` |
| `S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES` | `m_nResult : s32`, `m_MainQuestCompleteInfo : CMainQuestCompleteInfo` |
| `S2C_GET_MAIN_QUEST_LIST_END_NOTICE` | *(none)* |
| `S2C_GET_MAIN_QUEST_LIST_NOTICE` | `m_MainQuestList : MtTypedArray<CDataMainQuestList>` |
| `S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES` | `m_nResult : s32`, `m_CycleContentsExtraRewardList : MtTypedArray<CDataCycleContentsExtraReward>` |
| `S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES` | `m_nResult : s32`, `m_ucListNum : u8` |
| `S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES` | `m_nResult : s32`, `m_RewardBoxRecordList : MtTypedArray<CDataRewardBoxRecord>`, `m_CycleContentsRewardRecordList : MtTypedArray<CDataCycleContentsRewardRecord>` |
| `S2C_GET_OM_INSTANT_KEY_VALUE_RES` | `m_nResult : s32`, `m_unStageId : u32`, `m_Value : COmData` |
| `S2C_GET_ORB_GAIN_EXTEND_PARAM_RES` | `m_nResult : s32`, `m_ExtendParam : COrbGainExtendParam` |
| `S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE` | `m_unCharacterID : u32`, `m_Context : CPartyContextPlayer` |
| `S2C_GET_PARTY_PLAYER_CONTEXT_RES` | `m_nResult : s32`, `m_unCharacterID : u32`, `m_Context : CPartyContextPlayer` |
| `S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES` | `m_nResult : s32`, `m_PartyQuestProgressInfo : CPartyQuestProgressInfo` |
| `S2C_GET_PLAY_POINT_LIST_RES` | `m_nResult : s32`, `m_PlayPointList : MtTypedArray<CDataJobPlayPoint>` |
| `S2C_GET_POST_ITEM_LIST_RES` | `m_nResult : s32`, `m_ItemList : MtTypedArray<CDataItemList>` |
| `S2C_GET_PRESET_ABILITY_LIST_RES` | `m_nResult : s32`, `m_PresetAbilityParamList : MtTypedArray<CDataPresetAbilityParam>` |
| `S2C_GET_PRIORITY_QUEST_RES` | `m_nResult : s32`, `m_PriorityQuestSettingList : MtTypedArray<CDataPriorityQuestSetting>` |
| `S2C_GET_QUEST_DETAIL_LIST_RES` | `m_nResult : s32`, `m_QuestListDetail : CQuestListDetail` |
| `S2C_GET_QUEST_LAYOUT_FLAG_RES` | `m_bValue : b8` |
| `S2C_GET_QUEST_PARTY_BONUS_LIST_RES` | `m_nResult : s32`, `m_QuestPartyBonusInfoList : MtTypedArray<CDataQuestPartyBonusInfo>`, `m_ullNextReloadTime : u64` |
| `S2C_GET_QUEST_SCHEDULE_INFO_RES` | `m_nResult : s32`, `m_unQuestId : u32` |
| `S2C_GET_REAL_TIME_RES` | `m_ullRealTime : u64`, `m_usMilliseconds : u16` |
| `S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES` | `m_nResult : s32`, `m_RecommendedQuestInfoList : MtTypedArray<CDataRecommendedQuestInfoList>` |
| `S2C_GET_RELEASE_ABILITY_LIST_RES` | `m_nResult : s32`, `m_ReleaseAcquirementParamList : MtTypedArray<CDataReleaseAcquirementParam>` |
| `S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES` | `m_nResult : s32`, `m_OrbElementList : MtTypedArray<CDataReleaseOrbElement>` |
| `S2C_GET_RELEASE_SKILL_LIST_RES` | `m_nResult : s32`, `m_ReleaseAcquirementParamList : MtTypedArray<CDataReleaseAcquirementParam>` |
| `S2C_GET_RELEASE_WARP_POINT_LIST_RES` | `m_nResult : s32`, `m_WarpPointReleaseList : MtTypedArray<CDataCommonU32>` |
| `S2C_GET_RETURN_LOCATION_RES` | `m_nResult : s32`, `m_jumpLocation : CJumpLocation` |
| `S2C_GET_REWARD_BOX_ITEM_RES` | `m_nResult : s32` |
| `S2C_GET_REWARD_BOX_LIST_NUM_RES` | `m_nResult : s32`, `m_ucListNum : u8` |
| `S2C_GET_REWARD_BOX_LIST_RES` | `m_nResult : s32`, `m_RewardBoxRecordList : MtTypedArray<CDataRewardBoxRecord>` |
| `S2C_GET_SCREEN_SHOT_CATEGORY_RES` | `m_nResult : s32`, `m_CategoryList : MtTypedArray<CDataScreenShotCategory>` |
| `S2C_GET_SET_ABILITY_LIST_RES` | `m_nResult : s32`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_GET_SET_CONTEXT_RES` | `m_nResult : s32` |
| `S2C_GET_SET_QUEST_INFO_LIST_RES` | `m_nResult : s32`, `m_unDistributeID : u32`, `m_SetQuestInfoList : MtTypedArray<CDataSetQuestInfoList>`, `m_usAreaBaseMinLevel : u16`, `m_usAreaBaseMaxLevel : u16` |
| `S2C_GET_SET_QUEST_LIST_NOTICE` | `m_unSelectCharacterId : u32`, `m_unDistributeId : u32`, `m_SetQuestList : MtTypedArray<CDataSetQuestList>` |
| `S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES` | `m_nResult : s32`, `m_SetQuestOpenDateList : MtTypedArray<CDataSetQuestOpenDate>` |
| `S2C_GET_SET_SKILL_LIST_RES` | `m_nResult : s32`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_GET_SHORTCUT_LIST_RES` | `m_nResult : s32`, `m_ShortcutList : MtTypedArray<CDataShortCut>` |
| `S2C_GET_SPOT_INFO_LIST_RES` | `m_nResult : s32`, `m_SpotInfoList : MtTypedArray<CDataSpotInfo>` |
| `S2C_GET_STAGE_LIST_RES` | `m_ucResult : u8`, `m_StageInfoList : StageInfoVec` |
| `S2C_GET_STORAGE_ITEM_LIST_RES` | `m_nResult : s32`, `m_ItemList : MtTypedArray<CDataItemList>` |
| `S2C_GET_TIME_LIMITED_QUEST_LIST_RES` | `m_nResult : s32`, `m_TimeLimitedQuestList : MtTypedArray<CDataTimeLimitedQuestList>` |
| `S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES` | `m_nResult : s32`, `m_MalePartsList : MtTypedArray<CDataEditParts>`, `m_FemalePartsList : MtTypedArray<CDataEditParts>` |
| `S2C_GET_USER_LIST_RES` | `m_nResult : s32`, `m_LobbyMemberInfoList : MtTypedArray<CDataLobbyMemberInfo>` |
| `S2C_GET_WARP_POINT_LIST_RES` | `m_nResult : s32`, `m_WarpPointList : MtTypedArray<CDataWarpPoint>` |
| `S2C_GET_WORLD_INFO_RES` | `m_nResult : s32`, `m_unWorldID : u32`, `m_WorldInfo : CWorldInfo` |
| `S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE` | `m_WorldManageQuestList : MtTypedArray<CDataWorldManageQuestList>` |
| `S2C_GP_SHOP_GET_PICKUP_RES` | `m_unResult : u32`, `m_Items : MtTypedArray<CDataGPShopPickupElement>` |
| `S2C_GROUP_CHAT_SEND_MSG_NTC` | `m_ullGroupID : u64`, `m_unSpeakerCharacterID : u32`, `m_SpeakerName : CCharacterName`, `m_wstrMessage : MtString` |
| `S2C_GROUP_CHAT_SEND_MSG_RES` | `m_nResult : s32` |
| `S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES` | `m_nResult : s32`, `m_unStageId : u32`, `m_Values : MtTypedArray<CDataOmData>` |
| `S2C_INSTANCE_AREA_RESET_NTC` | *(none)* |
| `S2C_JOB_ORDER_COMPLETE_NTC` | `m_ucJobID : u8`, `m_ucRewardType : u8`, `m_unRewardNo : u32`, `m_ucRewardLv : u8` |
| `S2C_JOB_VALUE_SHOP_BUY_ITEM_RES` | `m_nResult : s32`, `m_unJobId : u32`, `m_ucJobValueType : u8`, `m_unValue : u32` |
| `S2C_JOB_VALUE_SHOP_GET_LINEUP_RES` | `m_nResult : s32`, `m_ucJobId : u8`, `m_ucJobValueType : u8`, `m_JobValueShopItemList : MtTypedArray<CDataJobValueShopItem>` |
| `S2C_JOIN_LOBBY_QUEST_INFO_NOTICE` | `m_LightQuestOrderList : MtTypedArray<CDataLightQuestOrderList>`, `m_SetQuestOrderList : MtTypedArray<CDataSetQuestOrderList>`, `m_MainQuestOrderList : MtTypedArray<CDataMainQuestOrderList>`, `m_TutorialQuestOrderList : MtTypedArray<CDataTutorialQuestOrderList>`, `m_LotQuestOrderList : MtTypedArray<CDataLotQuestOrderList>`, `m_TimeLimitedQuestOrderList : MtTypedArray<CDataTimeLimitedQuestOrderList>`, `m_WorldManageQuestOrderList : MtTypedArray<CDataWorldManageQuestOrderList>`, `m_ExpiredQuestList : MtTypedArray<CDataExpiredQuestList>`, `m_MainQuestIdList : MtTypedArray<CDataQuestId>`, `m_TutorialQuestIdList : MtTypedArray<CDataQuestId>`, `m_PriorityQuestList : MtTypedArray<CDataPriorityQuest>`, `m_AreaRankList : MtTypedArray<CDataAreaRank>`, `m_QuestDefine : CQuestDefine` |
| `S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE` | `m_unRequestCharacterId : u32`, `m_unQuestScheduleId : u32`, `m_usProcessNo : u16`, `m_usSequenceNo : u16`, `m_usBlockNo : u16` |
| `S2C_LEADER_QUEST_PROGRESS_REQUEST_RES` | `m_nResult : s32`, `m_ucQuestProgressResult : u8`, `m_unQuestScheduleId : u32`, `m_usProcessNo : u16` |
| `S2C_LEADER_WARP_NTC` | `m_unCharacterID : u32`, `m_unDestPointID : u32`, `m_unRestSecond : u32` |
| `S2C_LEARN_ABILITY_RES` | `m_nResult : s32`, `m_ucJob : u8`, `m_unNewJobPoint : u32`, `m_unAbilityID : u32`, `m_ucAbilityLv : u8` |
| `S2C_LEARN_NORMAL_SKILL_RES` | `m_nResult : s32`, `m_ucJob : u8`, `m_unSkillID : u32`, `m_unNewJobPoint : u32` |
| `S2C_LEARN_SKILL_RES` | `m_nResult : s32`, `m_ucJob : u8`, `m_unNewJobPoint : u32`, `m_unSkillID : u32`, `m_ucSkillLv : u8` |
| `S2C_LIGHT_QUEST_GP_COMPLETE_RES` | `m_nResult : s32`, `m_unBaseID : u32`, `m_CompleteQuestList : MtTypedArray<CDataQuestIdScheduleId>` |
| `S2C_LOBBY_DATA_MSG_NOTICE` | `m_ucType : u8`, `m_unCharacterID : u32`, `m_Data : MtMemoryStream`, `m_ucOnlineStatus : u8` |
| `S2C_MASTER_CHANGE_NOTICE` | `m_Info : MtTypedArray<CDataMasterInfo>` |
| `S2C_MASTER_INFO_NOTICE` | `m_Info : MtTypedArray<CDataMasterInfo>` |
| `S2C_MASTER_THROW_NOTICE` | `m_Info : MtTypedArray<CDataMasterInfo>` |
| `S2C_MASTER_THROW_RES` | `m_nResult : s32` |
| `S2C_MOON_LOOP_SCHEDULE_NTC` | `m_unMoonAgeLoopSec : u32`, `m_MoonSchedule : MtTypedArray<CDataMoonSchedule>` |
| `S2C_MOVE_ITEM_RES` | `m_nResult : s32` |
| `S2C_MY_ROOM_BGM_UPDATE_RES` | `m_nResult : s32` |
| `S2C_MY_ROOM_RELEASE_RES` | `m_nResult : s32` |
| `S2C_NETCAFE_ERROR_NTC` | `m_nErrorNo : s32` |
| `S2C_NG_WORD_GET_LIST_RES` | `m_nResult : s32`, `m_ullVersionNo : u64`, `m_NGWordInfoList : MtTypedArray<CDataNGWordInfo>`, `m_SameLetterInfoList : MtTypedArray<CDataSameLetterInfo>` |
| `S2C_NONE` | *(none)* |
| `S2C_NORMAL_SKILL_LEARN_NTC` | `m_unCharacterId : u32`, `m_NormalSkillData : CContextNormalSkillData` |
| `S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE` | `m_ucListNum : u8` |
| `S2C_OPEN_UI_NTC` | `m_unId : u32`, `m_usType : u16`, `m_wstrTitleJP : MtString`, `m_wstrTitleEN : MtString`, `m_unArgNum1 : u32`, `m_Commands : MtTypedArray<CDataUIListCommand>`, `m_Elements : MtTypedArray<CDataUIListElement>` |
| `S2C_OTHER_ROOM_LAYOUT_GET_RES` | `m_nResult : s32`, `m_unCharacterId : u32`, `m_LayoutList : MtTypedArray<CDataFurnitureLayoutData>`, `m_unBgmAcquirementNo : u32`, `m_PawnInfo : CNoraPawnInfo` |
| `S2C_PARTY_INVITE_SUCCESS_NTC` | `m_usServerId : u16`, `m_unPartyId : u32` |
| `S2C_PARTY_QUEST_COMPLETE_NOTICE` | `m_unQuestScheduleId : u32`, `m_ucRandomRewardNum : u8`, `m_ucChargeRewardNum : u8`, `m_ucProgressBonusNum : u8`, `m_ucIsRepeatReward : u8`, `m_ucIsUndiscoverReward : u8`, `m_ucIsHelpReward : u8`, `m_ucIsPartyBonus : u8` |
| `S2C_PARTY_QUEST_PROGRESS_NOTICE` | `m_unProgressCharacterId : u32`, `m_PartyQuestProgressInfo : CPartyQuestProgressInfo` |
| `S2C_PHOTO_GET_AUTH_ADDRESS_RES` | `m_nResult : s32`, `m_wstrAddress : MtString`, `m_wstrToken : MtString` |
| `S2C_PLAY_ADD_TIMER_NOTICE` | `m_ullPlayEndDateTime : u64` |
| `S2C_PLAY_END_NOTICE` | `m_ContentsPlayEnd : CContentsPlayEnd` |
| `S2C_PLAY_END_RES` | `m_unResult : u32` |
| `S2C_PLAY_ENTRY_CANCEL_NOTICE` | `m_unCharacterID : u32` |
| `S2C_PLAY_ENTRY_CANCEL_RES` | `m_nResult : s32` |
| `S2C_PLAY_ENTRY_NOTICE` | `m_unCharacterID : u32` |
| `S2C_PLAY_ENTRY_RES` | `m_nResult : s32` |
| `S2C_PLAY_FORCE_INTERRUPT_NOTICE` | *(none)* |
| `S2C_PLAY_INTERRUPT_ANSWER_RES` | `m_unResult : u32` |
| `S2C_PLAY_INTERRUPT_NOTICE` | `m_unCharacterId : u32`, `m_ucDeadlineSec : u8` |
| `S2C_PLAY_INTERRUPT_RES` | `m_unResult : u32`, `m_ucDeadlineSec : u8` |
| `S2C_PLAY_INTERRUPT_RESULT_NOTICE` | `m_bIsInterrupt : b8` |
| `S2C_PLAY_RESTART_TIMER_NOTICE` | `m_ullPlayEndDateTime : u64` |
| `S2C_PLAY_START_RES` | `m_nResult : s32` |
| `S2C_PLAY_START_TIMER_NOTICE` | `m_ullPlayEndDateTime : u64` |
| `S2C_PLAY_START_TIMER_RES` | `m_unResult : u32` |
| `S2C_PLAY_STOP_TIMER_NOTICE` | *(none)* |
| `S2C_PLAY_TIMEUP_NOTICE` | *(none)* |
| `S2C_POP_DROP_ITEM_NOTICE` | `m_LayoutId : CStageLayoutID`, `m_unId : u32`, `m_ucMdlType : u8`, `m_dPosX : f64`, `m_fPosY : f32`, `m_dPosZ : f64` |
| `S2C_QUEST_CANCEL_NOTICE` | `m_unQuestScheduleId : u32`, `m_unQuestId : u32` |
| `S2C_QUEST_CANCEL_RES` | `m_nResult : s32`, `m_unQuestScheduleId : u32` |
| `S2C_QUEST_COMPLETE_FLAG_CLEAR_RES` | `m_nResult : s32`, `m_unQuestScheduleId : u32` |
| `S2C_QUEST_ENABLE_NOTICE` | `m_unQuestScheduleId : u32`, `m_bIsEnable : b8` |
| `S2C_QUEST_LOG_INFO_RES` | `m_nResult : s32`, `m_ClanQuestClearNumList : LightQuestClearListVec` |
| `S2C_QUEST_MASTER_DATA_RELOAD_NOTICE` | *(none)* |
| `S2C_QUEST_ORDER_NOTICE` | `m_unQuestScheduleId : u32`, `m_unQuestId : u32` |
| `S2C_QUEST_ORDER_RES` | `m_nResult : s32`, `m_QuestProcessStateList : MtTypedArray<CDataQuestProcessState>` |
| `S2C_QUEST_PHASE_NOTICE` | `m_unGroupId : u32`, `m_unPhaseId : u32`, `m_EventList : MtTypedArray<CDataQuestPhaseEvent>` |
| `S2C_QUEST_PROGRESS_NOTICE` | `m_unProgressCharacterId : u32`, `m_unQuestScheduleId : u32`, `m_QuestProcessStateList : MtTypedArray<CDataQuestProcessState>` |
| `S2C_QUEST_PROGRESS_RES` | `m_nResult : s32`, `m_ucQuestProgressResult : u8`, `m_unQuestScheduleId : u32`, `m_QuestProcessStateList : MtTypedArray<CDataQuestProcessState>` |
| `S2C_QUEST_TIMER_NOTICE` | `m_unQuestScheduleId : u32`, `m_ucTimerNo : u8` |
| `S2C_QUICK_PARTY_REGISTER_QUEST_NTC` | `m_unQuestScheduleId : u32` |
| `S2C_QUICK_PARTY_REGISTER_QUEST_RES` | `m_nResult : s32`, `m_unQuestScheduleId : u32` |
| `S2C_RAID_BOSS_DAMAGE_NOTICE` | `m_unRaidBossID : u32`, `m_unRegionNo : u32`, `m_unHP : u32`, `m_unDamage : u32` |
| `S2C_RAID_BOSS_DEAD_NOTICE` | `m_unRaidBossID : u32` |
| `S2C_RANDOM_STAGE_CLEAR_INFO_RES` | `m_nResult : s32`, `m_unStageID : u32` |
| `S2C_RANDOM_STAGE_GET_INFO_RES` | `m_nResult : s32`, `m_unStageID : u32`, `m_Infos : MtTypedArray<CDataRandomStageInfo>` |
| `S2C_RECV_BINARY_MSG_ALL_NOTICE` | `m_unCharacterID : u32`, `m_Data : MtMemoryStream`, `m_ucOnlineStatus : u8` |
| `S2C_RECV_BINARY_MSG_NOTICE` | `m_unCharacterID : u32`, `m_Data : MtMemoryStream`, `m_ucOnlineStatus : u8` |
| `S2C_REGISTER_FAVORITE_WARP_RES` | `m_nResult : s32`, `m_unSlotNo : u32`, `m_unWarpPointID : u32` |
| `S2C_REGISTER_PRESET_ABILITY_RES` | `m_nResult : s32` |
| `S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES` | `m_nResult : s32`, `m_RecipeIdList : MtTypedArray<CDataCommonU32>` |
| `S2C_RELEASED_EDIT_PARTS_LIST_GET_RES` | `m_nResult : s32`, `m_EditPartsList : MtTypedArray<CDataUnlockEditParam>` |
| `S2C_RELEASED_EMOTION_LIST_GET_RES` | `m_nResult : s32`, `m_EmotionList : MtTypedArray<CDataUnlockEmotion>` |
| `S2C_RELEASE_JOB_ORB_ELEMENT_RES` | `m_nResult : s32`, `m_ucJobID : u8`, `m_unRestOrb : u32`, `m_TreeStatus : CJobOrbTreeStatus` |
| `S2C_RELEASE_ORB_ELEMENT_RES` | `m_nResult : s32`, `m_unRestOrb : u32`, `m_ucGainParamType : u8`, `m_unGainParamValue : u32` |
| `S2C_RELEASE_SET_QUEST_AREA_NOTICE` | `m_AreaIdList : MtTypedArray<CDataCommonU32>` |
| `S2C_RELEASE_WARP_POINT_RES` | `m_nResult : s32`, `m_unWarpPointID : u32` |
| `S2C_REPORT_JOB_ORDER_PROGRESS_RES` | `m_nResult : s32`, `m_ucJobID : u8`, `m_ReleaseElementList : MtTypedArray<CDataReleaseElement>`, `m_NewOrderIdList : MtTypedArray<CDataCommonU32>` |
| `S2C_REPORT_SITE_GET_ADDRESS_RES` | `m_nResult : s32`, `m_wstrAddress : MtString` |
| `S2C_RESET_CRAFTPOINT_RES` | `m_nResult : s32`, `m_unPawnID : u32`, `m_CraftSkillList : MtTypedArray<CDataPawnCraftSkill>`, `m_unCraftPoint : u32` |
| `S2C_RESET_JOBPOINT_RES` | `m_nResult : s32` |
| `S2C_REWARD_BOX_LIST_NUM_NOTICE` | `m_ucListNum : u8` |
| `S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE` | `m_OrderConditionInfoList : MtTypedArray<CDataOrderConditionInfo>` |
| `S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES` | `m_nResult : s32` |
| `S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE` | `m_QuestScheduleIdList : MtTypedArray<CDataCommonU32>` |
| `S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES` | `m_nResult : s32` |
| `S2C_SEND_TELL_MSG_NOTICE` | `m_CharacterBaseInfo : CCommunityCharacterBaseInfo`, `m_wstrMessage : MtString` |
| `S2C_SEND_TELL_MSG_RES` | `m_nResult : s32`, `m_CharacterBaseInfo : CCommunityCharacterBaseInfo` |
| `S2C_SET_ABILITY_RES` | `m_nResult : s32`, `m_ucSlotNo : u8`, `m_unAbilityID : u32`, `m_ucAbilityLv : u8` |
| `S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES` | `m_nResult : s32` |
| `S2C_SET_CONTEXT_BASE_NOTICE` | `m_ContextBase : CContextSetBase` |
| `S2C_SET_CONTEXT_NOTICE` | `m_Context : CContextSetInfo` |
| `S2C_SET_INSTANT_KEY_VALUE_STR_RES` | `m_ucResult : u8` |
| `S2C_SET_INSTANT_KEY_VALUE_UL_RES` | `m_ucResult : u8` |
| `S2C_SET_ITEM_SORTDATA_BIN_RES` | `m_nResult : s32` |
| `S2C_SET_OBJECTIVE_RES` | `m_nResult : s32` |
| `S2C_SET_OFF_ABILITY_RES` | `m_nResult : s32`, `m_ucSlotNo : u8` |
| `S2C_SET_OFF_SKILL_RES` | `m_nResult : s32`, `m_ucJob : u8`, `m_ucSlotNo : u8` |
| `S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE` | `m_unStageId : u32`, `m_Value : COmData` |
| `S2C_SET_OM_INSTANT_KEY_VALUE_RES` | `m_nResult : s32`, `m_unStageId : u32`, `m_Value : COmData` |
| `S2C_SET_ONLINE_STATUS_RES` | `m_nResult : s32`, `m_ucStatusID : u8` |
| `S2C_SET_PRESET_ABILITY_LIST_RES` | `m_nResult : s32`, `m_unPawnID : u32`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_SET_PRESET_ABILITY_NAME_RES` | `m_nResult : s32` |
| `S2C_SET_PRESET_ABILITY_NTC` | `m_unCharacterId : u32`, `m_AbilityDataList : MtTypedArray<CDataContextAcquirementData>` |
| `S2C_SET_PRIORITY_QUEST_NOTICE` | `m_PriorityQuestSetting : CPriorityQuestSetting` |
| `S2C_SET_PRIORITY_QUEST_RES` | `m_nResult : s32`, `m_unQuestScheduleId : u32` |
| `S2C_SET_QUEST_UNRELEASED_AREA_NOTICE` | `m_AreaIdList : MtTypedArray<CDataCommonU32>` |
| `S2C_SET_SHORTCUT_LIST_RES` | `m_nResult : s32` |
| `S2C_SET_SKILL_RES` | `m_nResult : s32`, `m_ucJob : u8`, `m_ucSlotNo : u8`, `m_unSkillID : u32`, `m_ucSkillLv : u8` |
| `S2C_START_ATTACH_ELEMENT_RES` | `m_nResult : s32`, `m_unGold : u32`, `m_EquipElementParamList : MtTypedArray<CDataEquipElementParam>`, `m_CurrentEquip : CCurrentEquipInfo` |
| `S2C_START_CRAFT_RES` | `m_nResult : s32` |
| `S2C_START_DETACH_ELEMENT_RES` | `m_nResult : s32`, `m_unGold : u32`, `m_EquipElementParamList : MtTypedArray<CDataEquipElementParam>`, `m_CurrentEquip : CCurrentEquipInfo` |
| `S2C_START_EQUIP_COLOR_CHANGE_RES` | `m_nResult : s32`, `m_ucColorNo : u8`, `m_CurrentEquip : CCurrentEquipInfo` |
| `S2C_START_EQUIP_GRADE_UP_RES` | `m_nResult : s32`, `m_wstrGradeUpItemUID : MtString`, `m_unGradeUpItemID : u32`, `m_GradeUpItemIDList : MtTypedArray<CDataCommonU32>`, `m_unAddEquipPoint : u32`, `m_unTotalEquipPoint : u32`, `m_unEquipGrade : u32`, `m_unGold : u32`, `m_bIsGreatSuccess : b8`, `m_CurrentEquip : CCurrentEquipInfo`, `m_unBeforeItemID : u32` |
| `S2C_STAY_INN_RES` | `m_nResult : s32`, `m_ucPointType : u8`, `m_unPoint : u32` |
| `S2C_SUPPORT_POINT_GET_RATE_RES` | `m_nResult : s32`, `m_SupportRate : MtTypedArray<CDataSupportRate>` |
| `S2C_SUPPORT_POINT_USE_RES` | `m_nResult : s32`, `m_UsePoint : MtTypedArray<CDataUseSupportPointRes>` |
| `S2C_SWITCH_STORAGE_NTC` | `m_nResult : s32`, `m_bIsStart : b8`, `m_ChangeList : MtTypedArray<CDataSwitchStorage>` |
| `S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE` | `m_TimeGainQuestPlayStartData : CTimeGainQuestPlayStartData` |
| `S2C_TIME_UPDATE_NOTICE` | `m_GameTime : CGameTime` |
| `S2C_UPDATE_CHARACTER_EDIT_PARAM_RES` | `m_nResult : s32`, `m_unGP : u32` |
| `S2C_UPDATE_CHARACTER_ITEM_NOTICE` | `m_usUpdateType : u16`, `m_UpdateItemList : MtTypedArray<CDataItemUpdateResult>`, `m_UpdateWallet : CWallet` |
| `S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE` | `m_ucJob : u8`, `m_unAddJobPoint : u32`, `m_unExtraBonusPoint : u32`, `m_unTotalJobPoint : u32` |
| `S2C_UPDATE_EDIT_PARAM_NOTICE` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_EditInfo : CEditInfo` |
| `S2C_UPDATE_EQUIP_COLOR_NOTICE` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_ucEquipType : u8`, `m_ucEquipSlot : u8`, `m_ucColor : u8` |
| `S2C_UPDATE_EQUIP_ELEMENT_NOTICE` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_ucEquipType : u8`, `m_ucEquipSlot : u8`, `m_EquipElementParamList : MtTypedArray<CDataEquipElementParam>` |
| `S2C_UPDATE_EQUIP_GRADE_NOTICE` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_ucEquipType : u8`, `m_ucEquipSlot : u8`, `m_unItemID : u32` |
| `S2C_UPDATE_EQUIP_HIDE_NOTICE` | `m_unCharacterID : u32`, `m_bHideHead : b8`, `m_bHideLantern : b8`, `m_bHidePawnHead : b8`, `m_bHidePawnLantern : b8` |
| `S2C_UPDATE_EQUIP_PRESET_NAME_RES` | `m_unResult : u32` |
| `S2C_UPDATE_EQUIP_PRESET_RES` | `m_unResult : u32`, `m_EquipPreset : CEquipPreset` |
| `S2C_UPDATE_EXP_MODE_RES` | `m_nResult : s32`, `m_PlayPointList : MtTypedArray<CDataJobPlayPoint>` |
| `S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES` | `m_unResult : u32`, `m_bHide : b8` |
| `S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES` | `m_unResult : u32`, `m_bHide : b8` |
| `S2C_UPDATE_PLAY_POINT_NOTICE` | `m_ucJob : u8`, `m_unUpdatePoint : u32`, `m_unExtraBonusPoint : u32`, `m_unTotalPoint : u32`, `m_ucType : u8` |
| `S2C_URL_GET_LIST_RES` | `m_nResult : s32`, `m_URLInfoList : MtTypedArray<CDataURLInfo>` |
| `S2C_USER_LIST_JOIN_NTC` | `m_LobbyMemberInfoList : MtTypedArray<CDataLobbyMemberInfo>` |
| `S2C_USER_LIST_LEAVE_NTC` | `m_CharacterList : MtTypedArray<CDataCommonU32>` |
| `S2C_USER_LIST_MAX_NUM_RES` | `m_nResult : s32`, `m_unMaxNum : u32` |
| `S2C_USE_BAG_ITEM_NOTICE` | `m_unCharacterID : u32`, `m_unItemID : u32`, `m_unItemNum : u32` |
| `S2C_USE_BAG_ITEM_RES` | `m_nResult : s32` |
| `S2C_USE_JOB_ITEMS_RES` | `m_nResult : s32` |
| `S2C_WARP_RES` | `m_nResult : s32`, `m_unWarpPointID : u32`, `m_unrim : u32` |
| `S2C_WEATHER_FORECAST_GET_RES` | `m_nResult : s32`, `m_unIntervalGameHour : u32`, `m_unGameDayToEarthMin : u32`, `m_ForecastList : MtTypedArray<CDataWeatherForecast>` |
| `S2C_WEATHER_LOOP_SCHEDULE_NTC` | `m_WeatherLoop : MtTypedArray<CDataWeatherLoop>`, `m_WeatherSchedule : MtTypedArray<CDataWeatherSchedule>` |
| `S2C_WEATHER_UPDATE_NOTICE` | `m_unWeatherID : u32` |
<!-- feature:other-packets end -->
