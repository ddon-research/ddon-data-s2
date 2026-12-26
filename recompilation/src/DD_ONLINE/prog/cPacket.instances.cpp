// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cPacket.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "Protocol/PacketData/BoxGacha.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/CharacterCommon.h"
#include "Protocol/PacketData/CharacterEdit.h"
#include "Protocol/PacketData/CharacterParam.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "Protocol/PacketData/Context.h"
#include "Protocol/PacketData/Craft.h"
#include "Protocol/PacketData/DispelItem.h"
#include "Protocol/PacketData/Enemy.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "Protocol/PacketData/GP.h"
#include "Protocol/PacketData/Gacha.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/PacketData/JobOrbTree.h"
#include "Protocol/PacketData/Lobby.h"
#include "Protocol/PacketData/Mail.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Party.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/PacketData/Ranking.h"
#include "Protocol/PacketData/Search.h"
#include "Protocol/PacketData/Server.h"
#include "Protocol/PacketData/ServerSetting.h"
#include "Protocol/PacketData/ServerUI.h"
#include "Protocol/PacketData/Skill.h"
#include "Protocol/PacketData/Stage.h"
#include "Protocol/PacketData/Weather.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static auto ddon_emit_0x019e2ec0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataEditInfo&) -> int>(&nPacket::Read<CDataEditInfo>);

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

static auto ddon_emit_0x019f23b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCharacterJobData&) -> int>(&nPacket::Read<CDataCharacterJobData>);

static auto ddon_emit_0x019f2730 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCharacterLevelParam&) -> int>(&nPacket::Read<CDataCharacterLevelParam>);

static auto ddon_emit_0x019f2ff0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataMatchingProfile&) -> int>(&nPacket::Read<CDataMatchingProfile>);

static auto ddon_emit_0x019f30b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanUserParam&) -> int>(&nPacket::Read<CDataClanUserParam>);

static auto ddon_emit_0x019f31d0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataClanServerParam&) -> int>(&nPacket::Read<CDataClanServerParam>);

static auto ddon_emit_0x019f3320 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCharacterListElement&) -> int>(&nPacket::Read<CDataCharacterListElement>);

static auto ddon_emit_0x019f3bd0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGameTimeBaseInfo&) -> int>(&nPacket::Read<CDataGameTimeBaseInfo>);

static auto ddon_emit_0x019f3d50 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGameTime&) -> int>(&nPacket::Read<CDataGameTime>);

static auto ddon_emit_0x019f49f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRankingData&) -> int>(&nPacket::Read<CDataRankingData>);

static auto ddon_emit_0x019f5050 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRankingBoard&) -> int>(&nPacket::Read<CDataRankingBoard>);

static auto ddon_emit_0x019f53b0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataMailInfo&) -> int>(&nPacket::Read<CDataMailInfo>);

static auto ddon_emit_0x019f7dd0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataContextSetAdditional&) -> int>(&nPacket::Read<CDataContextSetAdditional>);

static auto ddon_emit_0x019f8de0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataContextBase&) -> int>(&nPacket::Read<CDataContextBase>);

static auto ddon_emit_0x019f9020 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataContextPlayerInfo&) -> int>(&nPacket::Read<CDataContextPlayerInfo>);

static auto ddon_emit_0x019f9430 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataContextResist&) -> int>(&nPacket::Read<CDataContextResist>);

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

static auto ddon_emit_0x01a13680 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataStageLayoutEnemyPresetEnemyInfoClient&) -> int>(&nPacket::Read<CDataStageLayoutEnemyPresetEnemyInfoClient>);

static auto ddon_emit_0x01a146c0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataNamedEnemyParamClient&) -> int>(&nPacket::Read<CDataNamedEnemyParamClient>);

static auto ddon_emit_0x01a15000 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataStageAttribute&) -> int>(&nPacket::Read<CDataStageAttribute>);

static auto ddon_emit_0x01a156e0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCycleContentsPlayEnd&) -> int>(&nPacket::Read<CDataCycleContentsPlayEnd>);

static auto ddon_emit_0x01a17470 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRankingRewardRecord&) -> int>(&nPacket::Read<CDataRankingRewardRecord>);

static auto ddon_emit_0x01a178a0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataBorderRewardRecord&) -> int>(&nPacket::Read<CDataBorderRewardRecord>);

static auto ddon_emit_0x01a17ce0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCycleContentsPlayStartData&) -> int>(&nPacket::Read<CDataCycleContentsPlayStartData>);

static auto ddon_emit_0x01a17fc0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRaidBossEnemyParam&) -> int>(&nPacket::Read<CDataRaidBossEnemyParam>);

static auto ddon_emit_0x01a1a460 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataQuestContentsSituationInfoDetail&) -> int>(&nPacket::Read<CDataQuestContentsSituationInfoDetail>);

static auto ddon_emit_0x01a1a870 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCycleContentsNoticeData&) -> int>(&nPacket::Read<CDataCycleContentsNoticeData>);

static auto ddon_emit_0x01a1c180 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataQuestOrderList&) -> int>(&nPacket::Read<CDataQuestOrderList>);

static auto ddon_emit_0x01a1e150 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataSetQuestInfoList&) -> int>(&nPacket::Read<CDataSetQuestInfoList>);

static auto ddon_emit_0x01a1f2f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataQuestListDetail&) -> int>(&nPacket::Read<CDataQuestListDetail>);

static auto ddon_emit_0x01a1fcf0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCycleContentsNews&) -> int>(&nPacket::Read<CDataCycleContentsNews>);

static auto ddon_emit_0x01a23b80 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataSetQuestDetail&) -> int>(&nPacket::Read<CDataSetQuestDetail>);

static auto ddon_emit_0x01a248e0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataTimeGainQuestList&) -> int>(&nPacket::Read<CDataTimeGainQuestList>);

static auto ddon_emit_0x01a249a0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataQuestList&) -> int>(&nPacket::Read<CDataQuestList>);

static auto ddon_emit_0x01a29c70 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRegisterdPawnList&) -> int>(&nPacket::Read<CDataRegisterdPawnList>);

static auto ddon_emit_0x01a2a530 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPawnHistory&) -> int>(&nPacket::Read<CDataPawnHistory>);

static auto ddon_emit_0x01a2ae70 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataLostPawnList&) -> int>(&nPacket::Read<CDataLostPawnList>);

static auto ddon_emit_0x01a2b2f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPartyMember&) -> int>(&nPacket::Read<CDataPartyMember>);

static auto ddon_emit_0x01a2b780 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataRentedPawnList&) -> int>(&nPacket::Read<CDataRentedPawnList>);

static auto ddon_emit_0x01a2be90 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPawnProfile&) -> int>(&nPacket::Read<CDataPawnProfile>);

static auto ddon_emit_0x01a2bfc0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPawnInfo&) -> int>(&nPacket::Read<CDataPawnInfo>);

static auto ddon_emit_0x01a2ca80 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPawnList&) -> int>(&nPacket::Read<CDataPawnList>);

static auto ddon_emit_0x01a2d3e0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataQuestPartyBonusInfo&) -> int>(&nPacket::Read<CDataQuestPartyBonusInfo>);

static auto ddon_emit_0x01a2df70 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataContentsPlayStartData&) -> int>(&nPacket::Read<CDataContentsPlayStartData>);

static auto ddon_emit_0x01a2e800 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataPartyMemberMinimum&) -> int>(&nPacket::Read<CDataPartyMemberMinimum>);

static auto ddon_emit_0x01a2f460 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataLobbyMemberInfo&) -> int>(&nPacket::Read<CDataLobbyMemberInfo>);

static auto ddon_emit_0x01a2f950 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCharacterInfo&) -> int>(&nPacket::Read<CDataCharacterInfo>);

static auto ddon_emit_0x01a2ff20 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataWorldInfo&) -> int>(&nPacket::Read<CDataWorldInfo>);

static auto ddon_emit_0x01a30040 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGameSetting&) -> int>(&nPacket::Read<CDataGameSetting>);

static auto ddon_emit_0x01a30ca0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGameServerListInfo&) -> int>(&nPacket::Read<CDataGameServerListInfo>);

static auto ddon_emit_0x01a333c0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataContextSetAdditional&) -> int>(&nPacket::Write<CDataContextSetAdditional>);

static auto ddon_emit_0x01a33da0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataEntryItemParam&) -> int>(&nPacket::Write<CDataEntryItemParam>);

static auto ddon_emit_0x01a34100 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataEntryBoardItemSearchParameter&) -> int>(&nPacket::Write<CDataEntryBoardItemSearchParameter>);

static auto ddon_emit_0x01a34590 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataClanScoutEntryParam&) -> int>(&nPacket::Write<CDataClanScoutEntryParam>);

static auto ddon_emit_0x01a346e0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataClanSearchParam&) -> int>(&nPacket::Write<CDataClanSearchParam>);

static auto ddon_emit_0x01a347a0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataClanUserParam&) -> int>(&nPacket::Write<CDataClanUserParam>);

static auto ddon_emit_0x01a38360 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataPawnSearchParameter&) -> int>(&nPacket::Write<CDataPawnSearchParameter>);

static auto ddon_emit_0x01a384f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataCharacterSearchParameter&) -> int>(&nPacket::Write<CDataCharacterSearchParameter>);

static auto ddon_emit_0x01a38730 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataPawnInfo&) -> int>(&nPacket::Write<CDataPawnInfo>);

static auto ddon_emit_0x01a38b40 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataEditInfo&) -> int>(&nPacket::Write<CDataEditInfo>);

static auto ddon_emit_0x01a391c0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataPawnCraftData&) -> int>(&nPacket::Write<CDataPawnCraftData>);

static auto ddon_emit_0x01a39380 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataOrbGainExtendParam&) -> int>(&nPacket::Write<CDataOrbGainExtendParam>);

static auto ddon_emit_0x01a394a0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataEquipItemInfo&) -> int>(&nPacket::Write<CDataEquipItemInfo>);

static auto ddon_emit_0x01a395d0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataCharacterJobData&) -> int>(&nPacket::Write<CDataCharacterJobData>);

static auto ddon_emit_0x01a39e60 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataCharacterMsgSet&) -> int>(&nPacket::Write<CDataCharacterMsgSet>);

static auto ddon_emit_0x01a3a170 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataShortCut&) -> int>(&nPacket::Write<CDataShortCut>);

static auto ddon_emit_0x01a3a3f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataMatchingProfile&) -> int>(&nPacket::Write<CDataMatchingProfile>);

static auto ddon_emit_0x01a3a860 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataWorldInfo&) -> int>(&nPacket::Write<CDataWorldInfo>);

