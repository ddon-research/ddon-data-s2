// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cPacket.h"
#include "Protocol/PacketData/Achievement.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "Protocol/PacketData/Bazaar.h"
#include "Protocol/PacketData/BoxGacha.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/CharacterCommon.h"
#include "Protocol/PacketData/CharacterEdit.h"
#include "Protocol/PacketData/CharacterItem.h"
#include "Protocol/PacketData/CharacterParam.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Community.h"
#include "Protocol/PacketData/Context.h"
#include "Protocol/PacketData/Craft.h"
#include "Protocol/PacketData/DLCLineup.h"
#include "Protocol/PacketData/DispelItem.h"
#include "Protocol/PacketData/Enemy.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "Protocol/PacketData/GP.h"
#include "Protocol/PacketData/Gacha.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/PacketData/ItemSort.h"
#include "Protocol/PacketData/JobMaster.h"
#include "Protocol/PacketData/JobOrbTree.h"
#include "Protocol/PacketData/Loading.h"
#include "Protocol/PacketData/Lobby.h"
#include "Protocol/PacketData/Mail.h"
#include "Protocol/PacketData/Message.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Party.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/PacketData/RaidBoss.h"
#include "Protocol/PacketData/Ranking.h"
#include "Protocol/PacketData/ScreenShot.h"
#include "Protocol/PacketData/Server.h"
#include "Protocol/PacketData/ServerUI.h"
#include "Protocol/PacketData/Shop.h"
#include "Protocol/PacketData/Skill.h"
#include "Protocol/PacketData/Stage.h"
#include "Protocol/PacketData/StampBonus.h"
#include "Protocol/PacketData/SupportPoint.h"
#include "Protocol/PacketData/Warp.h"
#include "Protocol/PacketData/Weather.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static auto ddon_emit_0x019e4dd0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataBoxGachaItemInfo&) -> int>(&nPacket::Read<CDataBoxGachaItemInfo>);

static auto ddon_emit_0x019e5270 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataBoxGachaInfo&) -> int>(&nPacket::Read<CDataBoxGachaInfo>);

static auto ddon_emit_0x019e5580 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataBoxGachaSettlementInfo&) -> int>(&nPacket::Read<CDataBoxGachaSettlementInfo>);

static auto ddon_emit_0x019e5ec0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataUIListElement&) -> int>(&nPacket::Read<CDataUIListElement>);

static auto ddon_emit_0x019e7880 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataMDataCraftRecipe&) -> int>(&nPacket::Read<CDataMDataCraftRecipe>);

static auto ddon_emit_0x019e9b40 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataDispelBaseItem&) -> int>(&nPacket::Read<CDataDispelBaseItem>);

static auto ddon_emit_0x019ea340 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataDispelLotData&) -> int>(&nPacket::Read<CDataDispelLotData>);

static auto ddon_emit_0x019ef760 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGachaInfo&) -> int>(&nPacket::Read<CDataGachaInfo>);

static auto ddon_emit_0x019effe0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGachaSettlementInfo&) -> int>(&nPacket::Read<CDataGachaSettlementInfo>);

static auto ddon_emit_0x019f22b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataStatusInfo&) -> int>(&nPacket::Read<CDataStatusInfo>);

static auto ddon_emit_0x019f2730 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCharacterLevelParam&) -> int>(&nPacket::Read<CDataCharacterLevelParam>);

static auto ddon_emit_0x019f2ff0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataMatchingProfile&) -> int>(&nPacket::Read<CDataMatchingProfile>);

static auto ddon_emit_0x019f30b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanUserParam&) -> int>(&nPacket::Read<CDataClanUserParam>);

static auto ddon_emit_0x019f3320 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCharacterListElement&) -> int>(&nPacket::Read<CDataCharacterListElement>);

static auto ddon_emit_0x019f3bd0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGameTimeBaseInfo&) -> int>(&nPacket::Read<CDataGameTimeBaseInfo>);

static auto ddon_emit_0x019f3d50 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGameTime&) -> int>(&nPacket::Read<CDataGameTime>);

static auto ddon_emit_0x019f49f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRankingData&) -> int>(&nPacket::Read<CDataRankingData>);

static auto ddon_emit_0x019f5050 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRankingBoard&) -> int>(&nPacket::Read<CDataRankingBoard>);

static auto ddon_emit_0x019f53b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataMailInfo&) -> int>(&nPacket::Read<CDataMailInfo>);

static auto ddon_emit_0x019fc370 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataEntryItemParam&) -> int>(&nPacket::Read<CDataEntryItemParam>);

static auto ddon_emit_0x019fe070 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataItemList&) -> int>(&nPacket::Read<CDataItemList>);

static auto ddon_emit_0x019ff1f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanHistoryElement&) -> int>(&nPacket::Read<CDataClanHistoryElement>);

static auto ddon_emit_0x019ff950 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanShopBuffItem&) -> int>(&nPacket::Read<CDataClanShopBuffItem>);

static auto ddon_emit_0x019ffdc0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanShopFunctionItem&) -> int>(&nPacket::Read<CDataClanShopFunctionItem>);

static auto ddon_emit_0x01a013b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanScoutEntryInviteInfo&) -> int>(&nPacket::Read<CDataClanScoutEntryInviteInfo>);

static auto ddon_emit_0x01a024a0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanJoinRequest&) -> int>(&nPacket::Read<CDataClanJoinRequest>);

static auto ddon_emit_0x01a031b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanSearchResult&) -> int>(&nPacket::Read<CDataClanSearchResult>);

static auto ddon_emit_0x01a04950 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataJobOrbDevoteElement&) -> int>(&nPacket::Read<CDataJobOrbDevoteElement>);

static auto ddon_emit_0x01a04c60 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataOrbGainExtendParam&) -> int>(&nPacket::Read<CDataOrbGainExtendParam>);

static auto ddon_emit_0x01a06750 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataAreaBaseInfo&) -> int>(&nPacket::Read<CDataAreaBaseInfo>);

static auto ddon_emit_0x01a06aa0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataSpotInfo&) -> int>(&nPacket::Read<CDataSpotInfo>);

static auto ddon_emit_0x01a0a420 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataAbilityParam&) -> int>(&nPacket::Read<CDataAbilityParam>);

static auto ddon_emit_0x01a0d500 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCraftProgress&) -> int>(&nPacket::Read<CDataCraftProgress>);

static auto ddon_emit_0x01a0f8e0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGPShopDisplayLineup&) -> int>(&nPacket::Read<CDataGPShopDisplayLineup>);

static auto ddon_emit_0x01a113c0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGPCourseAvailable&) -> int>(&nPacket::Read<CDataGPCourseAvailable>);

static auto ddon_emit_0x01a118b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGPShopLineupElementBase&) -> int>(&nPacket::Read<CDataGPShopLineupElementBase>);

static auto ddon_emit_0x01a15000 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataStageAttribute&) -> int>(&nPacket::Read<CDataStageAttribute>);

static auto ddon_emit_0x01a17470 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRankingRewardRecord&) -> int>(&nPacket::Read<CDataRankingRewardRecord>);

static auto ddon_emit_0x01a178a0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataBorderRewardRecord&) -> int>(&nPacket::Read<CDataBorderRewardRecord>);

static auto ddon_emit_0x01a17ce0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCycleContentsPlayStartData&) -> int>(&nPacket::Read<CDataCycleContentsPlayStartData>);

static auto ddon_emit_0x01a17fc0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRaidBossEnemyParam&) -> int>(&nPacket::Read<CDataRaidBossEnemyParam>);

static auto ddon_emit_0x01a1a460 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataQuestContentsSituationInfoDetail&) -> int>(&nPacket::Read<CDataQuestContentsSituationInfoDetail>);

static auto ddon_emit_0x01a1a870 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCycleContentsNoticeData&) -> int>(&nPacket::Read<CDataCycleContentsNoticeData>);

static auto ddon_emit_0x01a1f2f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataQuestListDetail&) -> int>(&nPacket::Read<CDataQuestListDetail>);

static auto ddon_emit_0x01a1fcf0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCycleContentsNews&) -> int>(&nPacket::Read<CDataCycleContentsNews>);

static auto ddon_emit_0x01a23b80 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataSetQuestDetail&) -> int>(&nPacket::Read<CDataSetQuestDetail>);

static auto ddon_emit_0x01a248e0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataTimeGainQuestList&) -> int>(&nPacket::Read<CDataTimeGainQuestList>);

static auto ddon_emit_0x01a29c70 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRegisterdPawnList&) -> int>(&nPacket::Read<CDataRegisterdPawnList>);

static auto ddon_emit_0x01a2a530 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPawnHistory&) -> int>(&nPacket::Read<CDataPawnHistory>);

static auto ddon_emit_0x01a2ae70 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataLostPawnList&) -> int>(&nPacket::Read<CDataLostPawnList>);

static auto ddon_emit_0x01a2b780 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRentedPawnList&) -> int>(&nPacket::Read<CDataRentedPawnList>);

static auto ddon_emit_0x01a2be90 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPawnProfile&) -> int>(&nPacket::Read<CDataPawnProfile>);

static auto ddon_emit_0x01a2ca80 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPawnList&) -> int>(&nPacket::Read<CDataPawnList>);

static auto ddon_emit_0x01a2d3e0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataQuestPartyBonusInfo&) -> int>(&nPacket::Read<CDataQuestPartyBonusInfo>);

static auto ddon_emit_0x01a2df70 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataContentsPlayStartData&) -> int>(&nPacket::Read<CDataContentsPlayStartData>);

static auto ddon_emit_0x01a2e800 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPartyMemberMinimum&) -> int>(&nPacket::Read<CDataPartyMemberMinimum>);

static auto ddon_emit_0x01a2f460 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataLobbyMemberInfo&) -> int>(&nPacket::Read<CDataLobbyMemberInfo>);

static auto ddon_emit_0x01a2ff20 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataWorldInfo&) -> int>(&nPacket::Read<CDataWorldInfo>);

static auto ddon_emit_0x01a30ca0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGameServerListInfo&) -> int>(&nPacket::Read<CDataGameServerListInfo>);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEquipBindNotice>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataWeatherForecast>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGatheringItemGetRequest>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGatheringItemElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCommonU32>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCommonU8>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAreaSpotSet>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPawnExpeditionClanSallySpotInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCraftSkillAnalyzeResult>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCharacterEquipData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEquipItemInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEquipElementParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanShopConciergeItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataItemEquipElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataJobValueShopItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataJobPlayPoint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBoxGachaItemInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBoxGachaInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBoxGachaSettlementInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUIListCommand>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUIListElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUIListElementChild>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSwitchStorage>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAchieveRewardCommon>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAchievementFurnitureReward>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMDataCraftGradeupRecipe>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMDataCraftMaterial>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMDataCraftRecipe>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPartnerPawnReward>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUnlockPawnTalk>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUnlockEmotion>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUnlockEditParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataFurnitureLayout>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCraftSkillRate>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCraftTimeSaveCost>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPawnCraftSkill>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDispelResultInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDispelBaseItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDispelBaseItemData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataWalletPoint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDispelLotData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDispelLotCrest>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDispelLotColor>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDispelLotPlus>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDispelCategoryInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGameItemStorageInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataScreenShotCategory>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataItemSort>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUseSupportPointRes>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSupportRate>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDLCLineupHistory>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDLCLineupBought>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataURLInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataNGWordInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSameLetterInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCommonString>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataStampBonusDaily>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataStampBonusTotal>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataStampBonus>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLoadingInfoSchedule>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEditParts>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGachaItemInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGachaInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGachaDrawGroupInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGachaSettlementInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGachaDrawInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAchievementRewardProgress>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAchievementProgress>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataOrbPageStatus>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataJobOrbTreeStatus>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataOrbCategoryStatus>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAchieveCategoryStatus>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataHistoryElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataNormalSkillParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSetAcquirementParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEquipJobItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataJobBaseInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMoonSchedule>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataWeatherLoop>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataWeatherSchedule>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCharacterListElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUpdateMatchingProfileInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRankingData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRankingBoard>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMailItemInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMailGPInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMailOptionCourseInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMailLegendPawnInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMailAttachmentInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMailInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBazaarCharacterInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBazaarItemNumOfExhibitionInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBazaarItemInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBazaarItemHistoryInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMasterInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataOcdActive>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataOcdImmuneLv>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPawnReaction>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataContextJobData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataContextEquipData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataContextEquipJobItemData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataContextNormalSkillData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataContextAcquirementData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataContextCrestData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEntryMemberData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEntryRecruitData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEntryRecruitJob>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEntryItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLearnNormalSkillParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataS2CCharacterEquipInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataItemList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataJobChangeInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPawnJobChangeInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRandomStageInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanHistoryElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanShopFunctionItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanShopBuffItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanShopBuffInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanShopFunctionInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanShopLineupName>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanValueInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanConciergeNpc>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanScoutEntryInviteInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanScoutEntrySearchResult>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLightQuestClearList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanMemberInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanJoinRequest>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClanSearchResult>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCharacterMsgSet>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCharacterMessage>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCommunicationShortCut>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataShortCut>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataJobOrbDevoteElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataReleaseOrbElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataOrbElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataOrbElementGroup>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataReleaseElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataActiveJobOrder>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataJobOrderProgress>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAreaRank>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAreaBaseInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSpotInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSpotEnemyInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSpotItemInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAreaQuestHint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataReleaseAreaInfoSet>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRewardItemInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBorderSupplyItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAreaRankUpQuestInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSupplyItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGoodsParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSkillLevelBaseParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAbilityLevelBaseParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPresetAbilityParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataReleaseAcquirementParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLearnedAcquirementParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAbilityParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAbilityLevelParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSkillParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSkillLevelParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCommunityCharacterBaseInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataFriendInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAreaWarpPoint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataFavoriteWarpPoint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataWarpPoint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataOmData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataItemUpdateResult>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCraftProgress>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCraftPawnList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCraftPawnInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPresetEquipInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEquipPreset>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataS2CPawnEquipInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestLayoutFlag>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestFlag>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPShopDisplayLineup>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPShopDisplayType>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataEditParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPEditVoiceBuyHistory>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPShopBuyHistoryElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPCourseValid>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPCourseAvailable>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPShopLineupElementPawn>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPShopLineupElementItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPShopLineupElementCourse>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCAPtoGPChangeElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPPeriod>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPDetail>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataTraningRoomEnemyHeader>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLayoutItemData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLayoutEnemyData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDropItemSetInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataNamedEnemyParamClient>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRaidBossRegionInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataStageInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestPointDetailRecord>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRewardItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestPhaseEvent>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestPhaseEventParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCycleContentsReward>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRewardWalletPoint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRewardJobValue>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRewardAbility>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRankingRewardRecord>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataBorderRewardRecord>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataClearTimePointBonus>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataHasRegionBreakReward>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestProcessState>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestEnemyInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestLayoutFlagSetInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestSetInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestProgressWork>&);

template int nPacket::Read(CPacket&, MtTypedArray<MtTypedArray<CDataQuestCommand> >&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestCommand>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestContentsSituationInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCycleContentsStateList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRaidBossNoticeData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestContentsSituationInfoDetail>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestOrderConditionParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataFortDefenseNoticeData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestOrderList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestIdScheduleId>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDeliveredItemRecord>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestKeyItemPointRecord>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestKeyItemPoint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDeliveredItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestAnnounce>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestTalkInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCycleContentsExtraReward>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRewardBoxRecord>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCycleContentsRewardRecord>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRewardBoxItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSetQuestOpenDate>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataDeliveryItem>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPriorityQuestSetting>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPriorityQuest>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestId>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataExpiredQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCycleContentsNews>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCycleContentsNewsDetail>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCycleContentsRank>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSetQuestInfoList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRecommendedQuestInfoList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLightQuestOrderList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSetQuestOrderList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMainQuestOrderList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataTutorialQuestOrderList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLotQuestOrderList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataTimeLimitedQuestOrderList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataWorldManageQuestOrderList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataTimeGainQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRewardItemDetail>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataWorldManageQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataTimeLimitedQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLotQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataTutorialQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataMainQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataSetQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLightQuestList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCharacterReleaseElement>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataUpdateWalletPoint>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataFreeRentalPawnList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRegisterdPawnList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPawnFeedback>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPawnHistory>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLostPawnList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataRentedPawnList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCharacterJobData>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPawnList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataOrderConditionInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataQuestPartyBonusInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAreaBonus>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataAreaInfoList>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPartyMember>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPartyMemberMinimum>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPartyListInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataLobbyMemberInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCharacterItemSlotInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataPartyMemberMaxNum>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataJewelryEquipLimit>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGameServerListInfo>&);

static auto ddon_emit_0x01a322d0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const MtTypedArray<CDataGetDispelItem>&) -> int>(&nPacket::Write<CDataGetDispelItem>);

