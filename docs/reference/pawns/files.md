# Pawn files and packets

Every [pawn](../glossary.md#pawn) file of the [PC client](../glossary.md#pc-client)'s dump (build 02030004), with its path pattern and the archives that hold it, the measured contents of the pawn tables, and every pawn [packet](../glossary.md#packet) the exported headers name with its data members. The explanation is on [Pawns](../../explanation/features/pawns.md).

!!! note "What is measured and what is inferred"
    The counts are measured over every archive listing of the dump (16,923 archives, 319,556 entries), through [ddon-extractor](../glossary.md#ddon-extractor)'s JSON. The member and packet names are [DWARF](../glossary.md#dwarf)'s (the exported headers, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/)). The names of table values (`AIPAWN_AUTOWORD_SITUATION_*`, `PAWN_ORDER_TYPE_*`, `AIPAWN_ACT_GROUP_*`) are ddon-extractor's: DWARF has no enum for them, so they are *[inferred](../glossary.md#inferred)* names for the numbers the files hold.

Generated from the client's files; do not edit by hand.

## The files

One path pattern per row: every digit run is replaced by `N`, one `N` per digit. *Entries* counts archive entries, *Paths* the distinct paths (an enemy archive often carries another enemy's file).

| Class | Entries | Paths | Archives | Path pattern |
| --- | --- | --- | --- | --- |
| [rAIPawnEmParam](../resource-classes/ai-and-fsm/rAIPawnEmParam.md) | 356 | 212 | `EM/EMNNNNNN.arc` (356) | `obj/em/emNNNNNN/params/emNNNNNN.pep` (209), `obj/hmem/emNNNNNN/params/emNNNNNN.pep` (3) |
| | 1 | 1 | `game_common.arc` | `pw/pw_emprm_def.pep` |
| [rAIPawnActNoSwitch](../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md) | 11 | 11 | `pawn.arc` | `pw/pw_act_sw_NN.pas` (00 to 10) |
| [rPawnAIAction](../resource-classes/ai-and-fsm/rPawnAIAction.md) | 1 | 1 | `pawn.arc` | `pw/pwact_tbl.paa` |
| [rAIPawnOrder](../resource-classes/ai-and-fsm/rAIPawnOrder.md) | 1 | 1 | `game_common.arc` | `pw/pw_odr.pao` |
| [rAIPawnSkillParamTbl](../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md) | 1 | 1 | `game_common.arc` | `pw/pw_skl_prm.aps` |
| [rAIPawnAutoWordTbl](../resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md) | 1 | 1 | `game_common.arc` | `pw/talk_w.paw` |
| [rAIPawnAutoMotionTbl](../resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md) | 1 | 1 | `game_common.arc` | `pw/talk_m.pam` |
| [rDmJobPawnAdjParam](../resource-classes/game-data-tables/rDmJobPawnAdjParam.md) | 1 | 1 | `game_common.arc` | `obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn` |
| [rDmLvPawnAdjParam](../resource-classes/game-data-tables/rDmLvPawnAdjParam.md) | 1 | 1 | `game_common.arc` | `obj/pl/pl000000/param/etc/dmLvPawnAdj.cdl_pawn` |
| [rPartnerPawnTalk](../resource-classes/game-data-other/rPartnerPawnTalk.md) | 1 | 1 | `MyRoom.arc` | `etc/npc/PartnerPawnTalk.ppt` |
| [rPartnerReactParam](../resource-classes/game-data-tables/rPartnerReactParam.md) | 1 | 1 | `MyRoom.arc` | `etc/npc/partnerReact.ppr` |
| [rPawnQuestTalk](../resource-classes/game-data-other/rPawnQuestTalk.md) | 57 | 57 | `quest/qNNNNNNNN.arc` | `quest/NNNNNNNN/qNNNNNNNN.pqt`, the pawn [quests](../glossary.md#quest)' (see [Quests](../../explanation/features/quests.md)) |
| | 1 | 1 | `MyRoom.arc` | `etc/npc/PawnQuestTalk.pqt` |

### The pawns' conversations

The pawns speak through [rMsgSet](../resource-classes/gui-and-text/rMsgSet.md) conversations and their [rGUIMessage](../resource-classes/gui-and-text/rGUIMessage.md) message packages, one pair per path. Of rMsgSet's 15 path patterns, 9 are the pawns' (2,290 entries); the NPCs' are on [NPC numbers](../npcs/numbers.md).

| Archive pattern | Entries | Path pattern | Measured split | Who loads it |
| --- | --- | --- | --- | --- |
| `pw_talk/pawn_talk_stNNNN_NN.arc` | 1,617 | `ui/00_message/pawn/talk/stage/stNNNN/pawn_talk_stNNNN_NN.mss` | 203 [stages](../glossary.md#stage), suffixes `01` to `08` (202 or 203 each) | no format string in the PS4 [ELF](../glossary.md#elf) names it |
| `pw_talk/pt_featureNNNN_personaNN.arc` | 528 | `ui/00_message/pawn/talk/stage/featureNNNN/personaNN.mss` | 66 features (`0001`-`0017`, `0101`, `1001`-`1005`, `2001`-`2008`, `3001`-`3034`, `9001`) by 8 personas | `sTalkManager::createPawnTalkArcTag(type, personality)`: `pt_feature%04d_persona%02d` |
| `pw_talk/pawn_talk_area_NNN_NN.arc` | 97 | `ui/00_message/pawn/talk/area/areaNNN/pawn_talk_area_NNN_NN.mss` | areas `001` to `013`, 8 each but area 012 (1) | no format string in the PS4 ELF names it |
| `pw_talk/pawn_talk_cmn_NN.arc` | 8 | `ui/00_message/pawn/talk/cmn/pawn_talk_cmn_NN.mss` | `01` to `08` | no format string in the PS4 ELF names it |
| `pw_talk/pt_common_personaNN.arc` | 8 | `ui/00_message/pawn/talk/common/personaNN.mss` | personas `01` to `08` | `createPawnTalkArcTag`: `pt_common_persona%02d` |
| `game_common.arc` | 8 | `ui/00_message/pw/pwtlkNN.mss` | `01` to `08`, 103 groups each in `pwtlk01` | `cAIPawnTalkInfo::loadPawnTalkMsgData`: `RES_ID_TALK01_MSS` to `RES_ID_TALK08_MSS` in the tag `pawn_sys`, by `mPawnPersonality` 1 to 8 *(the tag-to-archive match is inferred)* |
| `npc/npc_common.arc` | 8 | `ui/00_message/pawn/pNNNN.mss` | `p0001` to `p0008` | `sNpcManager::initPawnTalkMsgDataCore(pTalkData, Personality)`: `RES_ID_NORA_PAWN_TALK_MSS_%02d` in `npc_common` |
| `clankyoten.arc` | 8 + 8 | `ui/00_message/pawn/clan/ppmNNN.mss`, `ppoNNN.mss` | `001` to `008` each | the [clan](../glossary.md#clan) base's pawns *(inferred from the archive)* |

Three of those sets also have an [rSituationMsgCtrl](../resource-classes/gui-and-text/rSituationMsgCtrl.md) beside each conversation: `npc_common`'s `pNNNN.smc` (8) and the clan base's `ppmNNN.smc` and `ppoNNN.smc` (8 each).

The eight personas match the eight personalities: `cAIPawnTalkInfo::mPawnPersonality` switches over 1 to 8 in `loadPawnTalkMsgData` (a [rendered body](../glossary.md#rendered-body)), and `rAIPawnAutoWordTbl` gives each row nine message numbers, the first (index 0) unused *(inferred: it is 0 in every row)*. The three `pawn_talk_*` sets (1,722 entries) have no loader the PS4 build names: the ELF holds no string `pawn_talk`, so they are likely the PC build's additions *(inferred; the dump is build 02030004, the ELF 02020005)*.

## Inside the tables

- **rAIPawnEmParam** (`.pep`): 357 files; 212 enemy archives carry their own number's file and 144 another's (`EM/EM010102.arc` carries `em010101.pep`). Nodes per file: 1 in 63 files, up to 59; 4,430 nodes in all, 4,292 with no special status and 138 `SP_STATE_YUSA_CHANGE_ALL`. The weak groups named most: slash 1,675, blow 1,649, fire 1,546, thunder 1,482, shot 1,442, ice 1,399, holy 1,375, dark 1,266. `pw_emprm_def.pep` in `game_common` is one node with no weakness, distance 300 and range 50: the default *(inferred from the name `def`)*.
- **rAIPawnAutoWordTbl** (`talk_w.paw`): 106 rows, one per word situation (`AutoWordSituationID` 1 to 106), each with a common situation, an automatic motion type and nine message and sound numbers, one per personality slot. 105 of the 106 rows give all eight personalities the same number: the personality chooses the file, not the number *(inferred from `loadPawnTalkMsgData`, which picks the personality's message set)*. The extractor names 43 situation families: greeting (6), quest success (3), level up (3), finding an enemy (3), battle end (3), attack (3), visiting the base (3), pinch, rescue, order consent and refusal, ...
- **rAIPawnAutoMotionTbl** (`talk_m.pam`): 46 rows.
- **rAIPawnOrder** (`pw_odr.pao`): 43 orders: 36 `PAWN_ORDER_TYPE_NORMAL`, 5 `TARGET`, 1 `RELEASE`, 1 `NONE`; in five categories (12, 17, 8, 4 and 2); enabled for 600 to 27,000 frames (27,000 for 18 of them). `sAIPawnSys::sendPawnOrder(order)` finds the order by its id in this table before it sends it (IDA's decompilation; the bundle's body is a [stub](../glossary.md#stub)).

## The packets

Every S2C packet class with `PAWN` or `PARTNER` in its name that the exported headers define (123), and 14 of the 85 C2S ones, grouped. The other 71 C2S classes, such as `C2S_GET_MYPAWN_LIST_REQ`, are defined in the export too ([`Protocol/UserSession/C2S.h`](/recompilation/src/DD_ONLINE/prog/Protocol/UserSession/C2S.h)) and are not listed; 12 more pawn requests, such as `cSeedGameSvConnection::Send_C2S_GET_NORA_PAWN_DATA_REQ()`, are only the game server's request functions, with no class in DWARF ([Network](../../explanation/architecture/network/index.md)).

The members are those the export defines, less the three every S2C packet carries first (`m_usError : u16` at 0x8, `m_nResult : s32` at 0xc and `m_bIsReceived : bool` at 0x10): *(none)* marks a packet that carries only those, such as `S2C_CREATE_MYPAWN_RES`, whose answer is its `m_nResult`.


### My pawns

| Packet | Data members |
| --- | --- |
| `C2S_GET_PARTY_PAWN_DATA_REQ` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_bIsPawnProfile : b8` |
| `S2C_CREATE_MYPAWN_RES` | *(none)* |
| `S2C_DELETE_MYPAWN_RES` | *(none)* |
| `S2C_EXTEND_MAIN_PAWN_SLOT_NTC` | `m_ucAddNum : u8`, `m_ucTotalNum : u8` |
| `S2C_GET_MYPAWN_DATA_RES` | `m_unPawnID : u32`, `m_PawnInfo : CPawnInfo` |
| `S2C_GET_MYPAWN_LIST_RES` | `m_PawnList : MtTypedArray<CDataPawnList>`, `m_PartnerInfo : CPartnerPawnData` |
| `S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE` | `m_unPawnID : u32`, `m_Context : CPartyContextPawn` |
| `S2C_GET_PARTY_MYPAWN_CONTEXT_RES` | `m_unPawnID : u32`, `m_Context : CPartyContextPawn` |
| `S2C_GET_PARTY_PAWN_DATA_RES` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_PawnInfo : CPawnInfo` |
| `S2C_JOIN_PARTY_MYPAWN_RES` | *(none)* |
| `S2C_JOIN_PARTY_PAWN_NOTICE` | `m_PartyMember : CPartyMember` |
| `S2C_JOIN_PARTY_RENTED_PAWN_RES` | *(none)* |

### Hiring: registered, official, stray, legend, free and rented pawns

| Packet | Data members |
| --- | --- |
| `C2S_RENT_REGISTERED_PAWN_REQ` | `m_ucSlotNo : u8`, `m_nRequestPawnId : s32`, `m_ullUpdated : u64`, `m_unRentalCost : u32` |
| `S2C_DELETE_FAVORITE_PAWN_RES` | *(none)* |
| `S2C_ENCOUNTER_PAWN_NOTICE` | `m_LayoutId : CStageLayoutID`, `m_info : CEncounterPawnInfo` |
| `S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC` | `m_ucAddNum : u8`, `m_ucTotalNum : u8` |
| `S2C_GET_FAVORITE_PAWN_LIST_RES` | `m_FavoritePawnList : MtTypedArray<CDataRegisterdPawnList>`, `m_FavoriteRentedPawnList : MtTypedArray<CDataRentedPawnList>` |
| `S2C_GET_FREE_RENTAL_PAWN_LIST_RES` | `m_FreeRentalPawnList : MtTypedArray<CDataFreeRentalPawnList>` |
| `S2C_GET_LEGEND_PAWN_LIST_RES` | `m_LegendPawnList : MtTypedArray<CDataRegisterdPawnList>` |
| `S2C_GET_NORA_PAWN_DATA_RES` | `m_unPawnID : u32`, `m_PawnInfo : CNoraPawnInfo` |
| `S2C_GET_NORA_PAWN_LIST_RES` | `m_NoraPawnList : MtTypedArray<CDataRegisterdPawnList>` |
| `S2C_GET_OFFICIAL_PAWN_LIST_RES` | `m_OfficialPawnList : MtTypedArray<CDataRegisterdPawnList>` |
| `S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE` | `m_unPawnID : u32`, `m_Context : CPartyContextPawn` |
| `S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES` | `m_unPawnID : u32`, `m_Context : CPartyContextPawn` |
| `S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES` | `m_unPawnID : u32`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES` | `m_unPawnID : u32`, `m_NormalSkillList : MtTypedArray<CDataNormalSkillParam>`, `m_SetCustomSkillList : MtTypedArray<CDataSetAcquirementParam>`, `m_SetAbilityList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_GET_REGISTERED_PAWN_DATA_RES` | `m_unPawnID : u32`, `m_PawnInfo : CPawnInfo` |
| `S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES` | `m_RegisterdPawnList : MtTypedArray<CDataRegisterdPawnList>` |
| `S2C_GET_REGISTERED_PAWN_LIST_RES` | `m_RegisterdPawnList : MtTypedArray<CDataRegisterdPawnList>` |
| `S2C_GET_RENTED_PAWN_DATA_RES` | `m_unPawnID : u32`, `m_PawnInfo : CPawnInfo` |
| `S2C_GET_RENTED_PAWN_LIST_RES` | `m_RentedPawnList : MtTypedArray<CDataRentedPawnList>` |
| `S2C_RENTAL_PAWN_LOST_NOTICE` | `m_unPawnID : u32`, `m_wstrPawnName : MtString`, `m_ucAdventureCount : u8` |
| `S2C_RENTAL_PAWN_LOST_RES` | `m_unPawnID : u32`, `m_wstrPawnName : MtString`, `m_ucAdventureCount : u8` |
| `S2C_RENT_REGISTERED_PAWN_RES` | `m_unTotalRim : u32` |
| `S2C_RETURN_RENTED_PAWN_RES` | *(none)* |
| `S2C_SET_FAVORITE_PAWN_RES` | *(none)* |
| `S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE` | `m_unPawnId : u32`, `m_wstrPawnName : MtString`, `m_ucAdventureCount : u8` |

### The partner pawn: likability and presents

| Packet | Data members |
| --- | --- |
| `S2C_CLAN_PARTNER_PAWN_DATA_GET_RES` | `m_unPawnID : u32`, `m_PawnInfo : CNoraPawnInfo` |
| `S2C_CLAN_PARTNER_PAWN_LIST_GET_RES` | `m_MyPartnerPawnList : MtTypedArray<CDataCommonU32>`, `m_MemberPartnerPawnList : MtTypedArray<CDataCommonU32>` |
| `S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES` | `m_unRemainSec : u32`, `m_bIsMax : b8` |
| `S2C_PARTNER_PAWN_SET_RES` | `m_PartnerInfo : CPartnerPawnData` |
| `S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES` | `m_ReleasedRewardList : MtTypedArray<CDataPartnerPawnReward>` |
| `S2C_PAWN_LIKABILITY_REWARD_GET_RES` | `m_RewardList : MtTypedArray<CDataPartnerPawnReward>` |
| `S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES` | `m_RewardList : MtTypedArray<CDataPartnerPawnReward>` |
| `S2C_PAWN_LIKABILITY_UP_NTC` | `m_unPawnId : u32` |
| `S2C_PRESENT_FOR_PARTNER_PAWN_RES` | `m_PartnerInfo : CPartnerPawnData` |

### Lost and revived

| Packet | Data members |
| --- | --- |
| `C2S_LOST_PAWN_WALLET_REVIVE_REQ` | `m_unPawnId : u32`, `m_ucType : u8`, `m_unReviveCost : u32` |
| `S2C_GET_LOST_PAWN_LIST_RES` | `m_PawnList : MtTypedArray<CDataLostPawnList>` |
| `S2C_LOST_PAWN_GOLDEN_REVIVE_RES` | `m_unPawnId : u32`, `m_ucGP : u8` |
| `S2C_LOST_PAWN_POINT_REVIVE_RES` | `m_unPawnId : u32`, `m_ucRevivePoint : u8` |
| `S2C_LOST_PAWN_REVIVE_RES` | `m_unPawnID : u32` |
| `S2C_LOST_PAWN_WALLET_REVIVE_RES` | `m_unPawnId : u32`, `m_ucType : u8`, `m_unValue : u32` |
| `S2C_PAWN_GOLDEN_REVIVE_RES` | `m_unPawnId : u32`, `m_unGP : u32` |
| `S2C_PAWN_LOST_NOTICE` | `m_unPawnID : u32`, `m_wstrPawnName : MtString`, `m_bIsLost : b8` |
| `S2C_PAWN_LOST_RES` | `m_unPawnID : u32`, `m_wstrPawnName : MtString`, `m_bIsLost : b8` |
| `S2C_PAWN_POINT_REVIVE_RES` | `m_unPawnId : u32`, `m_ucRevivePoint : u8` |
| `S2C_PAWN_REVIVE_NOTICE` | `m_unPawnId : u32` |

### Pawn expeditions

| Packet | Data members |
| --- | --- |
| `C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ` | `m_unPawnRewardBoxId : u32`, `m_GatheringItemGetRequestList : MtTypedArray<CDataGatheringItemGetRequest>` |
| `S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE` | `m_unGroupId : u32` |
| `S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE` | `m_unGroupId : u32`, `m_unPoint : u32` |
| `S2C_PAWN_DUNGEON_NOTICE` | `m_PawnDungeonNoticeDataList : MtTypedArray<CDataPawnDungeonNoticeData>`, `m_QuestContentsSituationInfoDetailList : MtTypedArray<CDataQuestContentsSituationInfoDetail>` |
| `S2C_PAWN_DUNGEON_PLAY_START_NOTICE` | `m_PawnDungeonPlayStartData : CPawnDungeonPlayStartData` |
| `S2C_PAWN_DUNGEON_REWARD_LIST_RES` | `m_PawnDungeonRewardList1 : CPawnDungeonReward`, `m_PawnDungeonRewardList2 : CPawnDungeonReward` |
| `S2C_PAWN_DUNGEON_REWARD_SELECT_RES` | *(none)* |
| `S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES` | *(none)* |
| `S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES` | *(none)* |
| `S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES` | *(none)* |
| `S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES` | `m_SallySpotInfo : CAreaSpotSet`, `m_bIsHotSpot : b8`, `m_ucSallyType : u8`, `m_ucSallyCount : u8` |
| `S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES` | `m_unPawnRewardBoxId : u32`, `m_GatheringItemList : MtTypedArray<CDataGatheringItemElement>` |
| `S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES` | `m_unPawnRewardBoxId : u32`, `m_GatheringItemListAfterRequest : MtTypedArray<CDataGatheringItemGetRequest>`, `m_ucPawnExpeditionStatus : u8` |
| `S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES` | `m_unRewardDropNum : u32`, `m_BoxIdVec : MtTypedArray<CDataCommonU32>`, `m_MdlTypeVec : MtTypedArray<CDataCommonU8>` |
| `S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES` | `m_ucSallyCount : u8`, `m_AreaIdList : MtTypedArray<CDataCommonU32>`, `m_HotSpotInfoList : MtTypedArray<CDataAreaSpotSet>`, `m_ActiveBuffLineupList : MtTypedArray<CDataCommonU32>`, `m_ClanSallySpotInfoList : MtTypedArray<CDataPawnExpeditionClanSallySpotInfo>` |
| `S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES` | `m_SallySpotInfo : CAreaSpotSet`, `m_ucSearchSpotType : u8`, `m_BattleResult : CBattleResultInfo`, `m_bIsGoldenSally : b8` |
| `S2C_PAWN_EXPEDITION_SALLY_RES` | *(none)* |

### Skills, abilities, orbs

| Packet | Data members |
| --- | --- |
| `C2S_LEARN_PAWN_ABILITY_REQ` | `m_unPawnID : u32`, `m_unAbilityID : u32`, `m_ucAbilityLv : u8` |
| `C2S_LEARN_PAWN_NORMAL_SKILL_REQ` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_unSkillNo : u32` |
| `C2S_LEARN_PAWN_SKILL_REQ` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_unSkillID : u32`, `m_ucSkillLv : u8` |
| `C2S_SET_OFF_PAWN_SKILL_REQ` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_ucSlotNo : u8` |
| `C2S_SET_PAWN_ABILITY_REQ` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_ucSlotNo : u8`, `m_unAbilityID : u32`, `m_ucAbilityLv : u8` |
| `C2S_SET_PAWN_SKILL_REQ` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_ucSlotNo : u8`, `m_unSkillID : u32`, `m_ucSkillLv : u8` |
| `S2C_GET_PAWN_ABILITY_COST_RES` | `m_unPawnID : u32`, `m_unCostMax : u32` |
| `S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES` | `m_unPawnID : u32`, `m_LearnedAcquirementParamList : MtTypedArray<CDataLearnedAcquirementParam>` |
| `S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES` | `m_unPawnID : u32`, `m_NormalSkillParamList : MtTypedArray<CDataNormalSkillParam>` |
| `S2C_GET_PAWN_LEARNED_SKILL_LIST_RES` | `m_unPawnID : u32`, `m_LearnedAcquirementParamList : MtTypedArray<CDataLearnedAcquirementParam>` |
| `S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_OrbStatusList : MtTypedArray<CDataOrbPageStatus>`, `m_JobOrbStatusList : MtTypedArray<CDataJobOrbTreeStatus>` |
| `S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES` | `m_unPawnID : u32`, `m_OrbElementList : MtTypedArray<CDataReleaseOrbElement>` |
| `S2C_GET_PAWN_SET_ABILITY_LIST_RES` | `m_unPawnID : u32`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_GET_PAWN_SET_SKILL_LIST_RES` | `m_unPawnID : u32`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_LEARN_PAWN_ABILITY_RES` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_unNewJobPoint : u32`, `m_unAbilityID : u32`, `m_ucAbilityLv : u8` |
| `S2C_LEARN_PAWN_NORMAL_SKILL_RES` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_unSkillID : u32`, `m_unNewJobPoint : u32` |
| `S2C_LEARN_PAWN_SKILL_RES` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_unNewJobPoint : u32`, `m_unSkillID : u32`, `m_ucSkillLv : u8` |
| `S2C_PAWN_ABILITY_SET_NTC` | `m_unPawnId : u32`, `m_AbilityData : CContextAcquirementData` |
| `S2C_PAWN_CUSTOM_SKILL_SET_NTC` | `m_unPawnId : u32`, `m_CustomSkillData : CContextAcquirementData` |
| `S2C_PAWN_NORMAL_SKILL_LEARN_NTC` | `m_unPawnId : u32`, `m_NormalSkillData : CContextNormalSkillData` |
| `S2C_RELEASE_PAWN_ORB_ELEMENT_RES` | `m_unPawnID : u32`, `m_unRestOrb : u32`, `m_ucGainParamType : u8`, `m_unGainParamValue : u32` |
| `S2C_SET_OFF_PAWN_ABILITY_RES` | `m_unPawnID : u32`, `m_ucSlotNo : u8` |
| `S2C_SET_OFF_PAWN_SKILL_RES` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_ucSlotNo : u8` |
| `S2C_SET_PAWN_ABILITY_RES` | `m_unPawnID : u32`, `m_ucSlotNo : u8`, `m_unAbilityID : u32`, `m_ucAbilityLv : u8` |
| `S2C_SET_PAWN_PRESET_ABILITY_LIST_RES` | `m_ucResult : u8`, `m_unPawnID : u32`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>` |
| `S2C_SET_PAWN_SKILL_RES` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_ucSlotNo : u8`, `m_unSkillID : u32`, `m_ucSkillLv : u8` |
| `S2C_SET_PRESET_PAWN_ABILITY_NTC` | `m_unPawnId : u32`, `m_AbilityDataList : MtTypedArray<CDataContextAcquirementData>` |

### Equipment, jobs, levels

| Packet | Data members |
| --- | --- |
| `C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ` | `m_unPawnID : u32`, `m_ChangeCharacterEquipJobItemList : MtTypedArray<CDataChangeEquipJobItem>` |
| `S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE` | `m_unCharacterID : u32`, `m_unPawnID : u32`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>` |
| `S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES` | `m_unResult : u32`, `m_unPawnID : u32`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>` |
| `S2C_CHANGE_PAWN_EQUIP_NOTICE` | `m_unCharacterID : u32`, `m_unPawnID : u32`, `m_EquipItemList : MtTypedArray<CDataEquipItemInfo>`, `m_VisualEquipItemList : MtTypedArray<CDataEquipItemInfo>` |
| `S2C_CHANGE_PAWN_EQUIP_RES` | `m_unResult : u32`, `m_unPawnID : u32`, `m_CharacterEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>` |
| `S2C_CHANGE_PAWN_JOB_NOTICE` | `m_unCharacterID : u32`, `m_unPawnID : u32`, `m_CharacterJobData : CCharacterJobData`, `m_EquipItemList : MtTypedArray<CDataEquipItemInfo>`, `m_VisualEquipItemList : MtTypedArray<CDataEquipItemInfo>`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>`, `m_SetAbilityParamList : MtTypedArray<CDataSetAcquirementParam>`, `m_LearnNormalSkillParamList : MtTypedArray<CDataLearnNormalSkillParam>`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>` |
| `S2C_CHANGE_PAWN_JOB_RES` | `m_unPawnID : u32`, `m_CharacterJobData : CCharacterJobData`, `m_CharacterEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>`, `m_AddItemList : MtTypedArray<CDataItemList>`, `m_BagItemList : MtTypedArray<CDataItemList>`, `m_StorageItemList : MtTypedArray<CDataItemList>`, `m_DifferentEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>`, `m_SetAcquirementParamList : MtTypedArray<CDataSetAcquirementParam>`, `m_SetAbilityParamList : MtTypedArray<CDataSetAcquirementParam>`, `m_LearnNormalSkillParamList : MtTypedArray<CDataLearnNormalSkillParam>`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>` |
| `S2C_CHANGE_PAWN_STORAGE_EQUIP_RES` | `m_unResult : u32`, `m_unPawnID : u32`, `m_CharacterEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>` |
| `S2C_GAIN_PAWN_PARAM_NTC` | `m_unPawnId : u32`, `m_unHpMaxGain : u32`, `m_unStaminaMaxGain : u32`, `m_unAttackGain : u32`, `m_unDefenseGain : u32`, `m_unMagicAttackGain : u32`, `m_unMagicDefenseGain : u32` |
| `S2C_GET_PAWN_EQUIP_LIST_RES` | `m_unResult : u32`, `m_unPawnID : u32`, `m_CharacterEquipList : MtTypedArray<CDataS2CCharacterEquipInfo>`, `m_EquipJobItemList : MtTypedArray<CDataEquipJobItem>` |
| `S2C_PAWN_JOB_EXP_UP_NOTICE` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_unAddExp : u32`, `m_unExtraBonusExp : u32`, `m_unTotalExp : u32`, `m_ucType : u8` |
| `S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE` | `m_unCharacterID : u32`, `m_unPawnID : u32`, `m_ucJob : u8`, `m_unLevel : u32`, `m_CharacterLevelParam : CCharacterLevelParam` |
| `S2C_PAWN_JOB_LEVEL_UP_NOTICE` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_unLevel : u32`, `m_unAddJobPoint : u32`, `m_unTotalJobPoint : u32`, `m_CharacterLevelParam : CCharacterLevelParam` |
| `S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES` | `m_unResult : u32`, `m_bHide : b8` |
| `S2C_UPDATE_HIDE_PAWN_LANTERN_RES` | `m_unResult : u32`, `m_bHide : b8` |
| `S2C_UPDATE_PAWN_JOB_POINT_NOTICE` | `m_unPawnID : u32`, `m_ucJob : u8`, `m_unAddJobPoint : u32`, `m_unExtraBonusPoint : u32`, `m_unTotalJobPoint : u32` |

### Profile, history, scores, reactions, talk

| Packet | Data members |
| --- | --- |
| `C2S_SET_PAWN_PROFILE_REQ` | `m_unPawnId : u32`, `m_ProfileInfo : CArisenProfile`, `m_wstrComment : MtString` |
| `C2S_UPDATE_PAWN_EDIT_PARAM_REQ` | `m_ucSlotNo : u8`, `m_ucUpdateType : u8`, `m_EditInfo : CEditInfo` |
| `C2S_UPDATE_PAWN_REACTION_LIST_REQ` | `m_unPawnID : u32`, `m_PawnReactionList : MtTypedArray<CDataPawnReaction>` |
| `S2C_GET_PAWN_HISTORY_INFO_NTC` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_PawnHistoryList : MtTypedArray<CDataPawnHistory>` |
| `S2C_GET_PAWN_HISTORY_LIST_RES` | `m_PawnHistoryList : MtTypedArray<CDataPawnHistory>` |
| `S2C_GET_PAWN_PROFILE_NOTICE` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_PawnProfile : CPawnProfile` |
| `S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC` | `m_unCharacterId : u32`, `m_unPawnId : u32`, `m_TotalScore : CPawnTotalScore` |
| `S2C_GET_PAWN_TOTAL_SCORE_RES` | `m_unPawnID : u32`, `m_PawnTotalScore : CPawnTotalScore` |
| `S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES` | `m_MalePartsList : MtTypedArray<CDataEditParts>`, `m_FemalePartsList : MtTypedArray<CDataEditParts>` |
| `S2C_RELEASED_PAWN_TALK_LIST_GET_RES` | `m_PawnTalkList : MtTypedArray<CDataUnlockPawnTalk>` |
| `S2C_SET_PAWN_PROFILE_COMMENT_RES` | *(none)* |
| `S2C_SET_PAWN_PROFILE_RES` | *(none)* |
| `S2C_UPDATE_PAWN_EDIT_PARAM_RES` | `m_unGP : u32` |
| `S2C_UPDATE_PAWN_REACTION_LIST_NOTICE` | `m_unPawnID : u32`, `m_PawnReactionList : MtTypedArray<CDataPawnReaction>` |
| `S2C_UPDATE_PAWN_REACTION_LIST_RES` | `m_unPawnID : u32`, `m_PawnReactionList : MtTypedArray<CDataPawnReaction>` |
| `S2C_UPDATE_PAWN_SHARE_RANGE_RES` | `m_unPawnID : u32`, `m_ucShareRange : u8` |

### Other

| Packet | Data members |
| --- | --- |
| `S2C_GP_SHOP_CAN_BUY_PAWN_RES` | `m_unResult : u32`, `m_bCanBuy : b8`, `m_unLineupId : u32` |
| `S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES` | `m_unResult : u32`, `m_bCanBuy : b8`, `m_unLineupId : u32` |
| `S2C_GP_SHOP_GET_PAWN_LINEUP_RES` | `m_unResult : u32`, `m_Items : MtTypedArray<CDataGPShopLineupElementPawn>` |
| `S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES` | `m_unResult : u32`, `m_Items : MtTypedArray<CDataGPShopLineupElementPawnVoice>` |
