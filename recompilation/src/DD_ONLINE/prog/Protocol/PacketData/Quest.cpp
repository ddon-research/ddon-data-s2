// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Quest.h"
#include "Common.h"
#include "Community.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemoryAllocator.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataAreaBonus::getDTI() const {
    return CDataAreaBonus::DTI;
}

void* CDataAreaBonus::operator new(size_t sz, u32 align) {
    return CDataAreaBonus::getAllocator()->memAlloc(sz, align, CDataAreaBonus::DTI.getID());
}

void CDataAreaBonus::operator delete(void* p_addr) {
    CDataAreaBonus::getAllocator()->memFree(p_addr);
}

MtObject* CDataAreaBonus::MyDTI::newInstance() const {
    return new (16u) CDataAreaBonus;
}

const MtDTI& CDataAreaInfoList::getDTI() const {
    return CDataAreaInfoList::DTI;
}

void* CDataAreaInfoList::operator new(size_t sz, u32 align) {
    return CDataAreaInfoList::getAllocator()->memAlloc(sz, align, CDataAreaInfoList::DTI.getID());
}

void CDataAreaInfoList::operator delete(void* p_addr) {
    CDataAreaInfoList::getAllocator()->memFree(p_addr);
}

MtObject* CDataAreaInfoList::MyDTI::newInstance() const {
    return new (16u) CDataAreaInfoList;
}

const MtDTI& CDataBorderReward::getDTI() const {
    return CDataBorderReward::DTI;
}

MtObject* CDataBorderReward::MyDTI::newInstance() const {
    return new (16u) CDataBorderReward;
}

const MtDTI& CDataBorderRewardRecord::getDTI() const {
    return CDataBorderRewardRecord::DTI;
}

void* CDataBorderRewardRecord::operator new(size_t sz, u32 align) {
    return CDataBorderRewardRecord::getAllocator()->memAlloc(sz, align, CDataBorderRewardRecord::DTI.getID());
}

void CDataBorderRewardRecord::operator delete(void* p_addr) {
    CDataBorderRewardRecord::getAllocator()->memFree(p_addr);
}

MtObject* CDataBorderRewardRecord::MyDTI::newInstance() const {
    return new (16u) CDataBorderRewardRecord;
}

const MtDTI& CDataClanQuestParamList::getDTI() const {
    return CDataClanQuestParamList::DTI;
}

MtObject* CDataClanQuestParamList::MyDTI::newInstance() const {
    return new (16u) CDataClanQuestParamList;
}

const MtDTI& CDataClearTimePointBonus::getDTI() const {
    return CDataClearTimePointBonus::DTI;
}

void* CDataClearTimePointBonus::operator new(size_t sz, u32 align) {
    return CDataClearTimePointBonus::getAllocator()->memAlloc(sz, align, CDataClearTimePointBonus::DTI.getID());
}

void CDataClearTimePointBonus::operator delete(void* p_addr) {
    CDataClearTimePointBonus::getAllocator()->memFree(p_addr);
}

MtObject* CDataClearTimePointBonus::MyDTI::newInstance() const {
    return new (16u) CDataClearTimePointBonus;
}

const MtDTI& CDataContentsPlayEnd::getDTI() const {
    return CDataContentsPlayEnd::DTI;
}

void CDataContentsPlayEnd::operator delete(void* p_addr) {
    CDataContentsPlayEnd::getAllocator()->memFree(p_addr);
}

MtObject* CDataContentsPlayEnd::MyDTI::newInstance() const {
    return new (16u) CDataContentsPlayEnd;
}

const MtDTI& CDataContentsPlayStartData::getDTI() const {
    return CDataContentsPlayStartData::DTI;
}

void CDataContentsPlayStartData::operator delete(void* p_addr) {
    CDataContentsPlayStartData::getAllocator()->memFree(p_addr);
}

MtObject* CDataContentsPlayStartData::MyDTI::newInstance() const {
    return new (16u) CDataContentsPlayStartData;
}

const MtDTI& CDataContentsPointBonus::getDTI() const {
    return CDataContentsPointBonus::DTI;
}

MtObject* CDataContentsPointBonus::MyDTI::newInstance() const {
    return new (16u) CDataContentsPointBonus;
}

const MtDTI& CDataCycleContentsExtraReward::getDTI() const {
    return CDataCycleContentsExtraReward::DTI;
}

void* CDataCycleContentsExtraReward::operator new(size_t sz, u32 align) {
    return CDataCycleContentsExtraReward::getAllocator()->memAlloc(sz, align, CDataCycleContentsExtraReward::DTI.getID());
}

void CDataCycleContentsExtraReward::operator delete(void* p_addr) {
    CDataCycleContentsExtraReward::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsExtraReward::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsExtraReward;
}

const MtDTI& CDataCycleContentsNews::getDTI() const {
    return CDataCycleContentsNews::DTI;
}

void* CDataCycleContentsNews::operator new(size_t sz, u32 align) {
    return CDataCycleContentsNews::getAllocator()->memAlloc(sz, align, CDataCycleContentsNews::DTI.getID());
}

void CDataCycleContentsNews::operator delete(void* p_addr) {
    CDataCycleContentsNews::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsNews::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsNews;
}

const MtDTI& CDataCycleContentsNewsDetail::getDTI() const {
    return CDataCycleContentsNewsDetail::DTI;
}

void* CDataCycleContentsNewsDetail::operator new(size_t sz, u32 align) {
    return CDataCycleContentsNewsDetail::getAllocator()->memAlloc(sz, align, CDataCycleContentsNewsDetail::DTI.getID());
}

void CDataCycleContentsNewsDetail::operator delete(void* p_addr) {
    CDataCycleContentsNewsDetail::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsNewsDetail::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsNewsDetail;
}

const MtDTI& CDataCycleContentsNoticeData::getDTI() const {
    return CDataCycleContentsNoticeData::DTI;
}

void CDataCycleContentsNoticeData::operator delete(void* p_addr) {
    CDataCycleContentsNoticeData::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsNoticeData::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsNoticeData;
}

const MtDTI& CDataCycleContentsPenalty::getDTI() const {
    return CDataCycleContentsPenalty::DTI;
}

MtObject* CDataCycleContentsPenalty::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsPenalty;
}

const MtDTI& CDataCycleContentsPlayEnd::getDTI() const {
    return CDataCycleContentsPlayEnd::DTI;
}

void CDataCycleContentsPlayEnd::operator delete(void* p_addr) {
    CDataCycleContentsPlayEnd::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsPlayEnd::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsPlayEnd;
}

const MtDTI& CDataCycleContentsPlayStartData::getDTI() const {
    return CDataCycleContentsPlayStartData::DTI;
}

void CDataCycleContentsPlayStartData::operator delete(void* p_addr) {
    CDataCycleContentsPlayStartData::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsPlayStartData::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsPlayStartData;
}

const MtDTI& CDataCycleContentsRank::getDTI() const {
    return CDataCycleContentsRank::DTI;
}

void* CDataCycleContentsRank::operator new(size_t sz, u32 align) {
    return CDataCycleContentsRank::getAllocator()->memAlloc(sz, align, CDataCycleContentsRank::DTI.getID());
}

void CDataCycleContentsRank::operator delete(void* p_addr) {
    CDataCycleContentsRank::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsRank::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsRank;
}

const MtDTI& CDataCycleContentsRankingRecord::getDTI() const {
    return CDataCycleContentsRankingRecord::DTI;
}

__attribute__((weak)) MtObject* CDataCycleContentsRankingRecord::MyDTI::newInstance() const {
    DDON_STUB("CDataCycleContentsRankingRecord::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& CDataCycleContentsReward::getDTI() const {
    return CDataCycleContentsReward::DTI;
}

void* CDataCycleContentsReward::operator new(size_t sz, u32 align) {
    return CDataCycleContentsReward::getAllocator()->memAlloc(sz, align, CDataCycleContentsReward::DTI.getID());
}

void CDataCycleContentsReward::operator delete(void* p_addr) {
    CDataCycleContentsReward::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsReward::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsReward;
}

const MtDTI& CDataCycleContentsRewardRecord::getDTI() const {
    return CDataCycleContentsRewardRecord::DTI;
}

void* CDataCycleContentsRewardRecord::operator new(size_t sz, u32 align) {
    return CDataCycleContentsRewardRecord::getAllocator()->memAlloc(sz, align, CDataCycleContentsRewardRecord::DTI.getID());
}

void CDataCycleContentsRewardRecord::operator delete(void* p_addr) {
    CDataCycleContentsRewardRecord::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsRewardRecord::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsRewardRecord;
}

const MtDTI& CDataCycleContentsStateList::getDTI() const {
    return CDataCycleContentsStateList::DTI;
}

void* CDataCycleContentsStateList::operator new(size_t sz, u32 align) {
    return CDataCycleContentsStateList::getAllocator()->memAlloc(sz, align, CDataCycleContentsStateList::DTI.getID());
}

void CDataCycleContentsStateList::operator delete(void* p_addr) {
    CDataCycleContentsStateList::getAllocator()->memFree(p_addr);
}

MtObject* CDataCycleContentsStateList::MyDTI::newInstance() const {
    return new (16u) CDataCycleContentsStateList;
}

const MtDTI& CDataDeliveredItem::getDTI() const {
    return CDataDeliveredItem::DTI;
}

void* CDataDeliveredItem::operator new(size_t sz, u32 align) {
    return CDataDeliveredItem::getAllocator()->memAlloc(sz, align, CDataDeliveredItem::DTI.getID());
}

void CDataDeliveredItem::operator delete(void* p_addr) {
    CDataDeliveredItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataDeliveredItem::MyDTI::newInstance() const {
    return new (16u) CDataDeliveredItem;
}

const MtDTI& CDataDeliveredItemRecord::getDTI() const {
    return CDataDeliveredItemRecord::DTI;
}

void* CDataDeliveredItemRecord::operator new(size_t sz, u32 align) {
    return CDataDeliveredItemRecord::getAllocator()->memAlloc(sz, align, CDataDeliveredItemRecord::DTI.getID());
}

void CDataDeliveredItemRecord::operator delete(void* p_addr) {
    CDataDeliveredItemRecord::getAllocator()->memFree(p_addr);
}

MtObject* CDataDeliveredItemRecord::MyDTI::newInstance() const {
    return new (16u) CDataDeliveredItemRecord;
}

const MtDTI& CDataDeliveryItem::getDTI() const {
    return CDataDeliveryItem::DTI;
}

void* CDataDeliveryItem::operator new(size_t sz, u32 align) {
    return CDataDeliveryItem::getAllocator()->memAlloc(sz, align, CDataDeliveryItem::DTI.getID());
}

void CDataDeliveryItem::operator delete(void* p_addr) {
    CDataDeliveryItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataDeliveryItem::MyDTI::newInstance() const {
    return new (16u) CDataDeliveryItem;
}

const MtDTI& CDataEndContentsGroup::getDTI() const {
    return CDataEndContentsGroup::DTI;
}

void CDataEndContentsGroup::operator delete(void* p_addr) {
    CDataEndContentsGroup::getAllocator()->memFree(p_addr);
}

MtObject* CDataEndContentsGroup::MyDTI::newInstance() const {
    return new (16u) CDataEndContentsGroup;
}

const MtDTI& CDataExpiredQuestList::getDTI() const {
    return CDataExpiredQuestList::DTI;
}

void* CDataExpiredQuestList::operator new(size_t sz, u32 align) {
    return CDataExpiredQuestList::getAllocator()->memAlloc(sz, align, CDataExpiredQuestList::DTI.getID());
}

void CDataExpiredQuestList::operator delete(void* p_addr) {
    CDataExpiredQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataExpiredQuestList::MyDTI::newInstance() const {
    return new (16u) CDataExpiredQuestList;
}

const MtDTI& CDataFortDefenseNoticeData::getDTI() const {
    return CDataFortDefenseNoticeData::DTI;
}

void* CDataFortDefenseNoticeData::operator new(size_t sz, u32 align) {
    return CDataFortDefenseNoticeData::getAllocator()->memAlloc(sz, align, CDataFortDefenseNoticeData::DTI.getID());
}

void CDataFortDefenseNoticeData::operator delete(void* p_addr) {
    CDataFortDefenseNoticeData::getAllocator()->memFree(p_addr);
}

MtObject* CDataFortDefenseNoticeData::MyDTI::newInstance() const {
    return new (16u) CDataFortDefenseNoticeData;
}

const MtDTI& CDataFortDefensePlayStartData::getDTI() const {
    return CDataFortDefensePlayStartData::DTI;
}

void CDataFortDefensePlayStartData::operator delete(void* p_addr) {
    CDataFortDefensePlayStartData::getAllocator()->memFree(p_addr);
}

MtObject* CDataFortDefensePlayStartData::MyDTI::newInstance() const {
    return new (16u) CDataFortDefensePlayStartData;
}

const MtDTI& CDataGetRewardBoxItem::getDTI() const {
    return CDataGetRewardBoxItem::DTI;
}

void* CDataGetRewardBoxItem::operator new(size_t sz, u32 align) {
    return CDataGetRewardBoxItem::getAllocator()->memAlloc(sz, align, CDataGetRewardBoxItem::DTI.getID());
}

MtObject* CDataGetRewardBoxItem::MyDTI::newInstance() const {
    return new (16u) CDataGetRewardBoxItem;
}

const MtDTI& CDataHasRegionBreakReward::getDTI() const {
    return CDataHasRegionBreakReward::DTI;
}

void* CDataHasRegionBreakReward::operator new(size_t sz, u32 align) {
    return CDataHasRegionBreakReward::getAllocator()->memAlloc(sz, align, CDataHasRegionBreakReward::DTI.getID());
}

void CDataHasRegionBreakReward::operator delete(void* p_addr) {
    CDataHasRegionBreakReward::getAllocator()->memFree(p_addr);
}

MtObject* CDataHasRegionBreakReward::MyDTI::newInstance() const {
    return new (16u) CDataHasRegionBreakReward;
}

const MtDTI& CDataKeyValue::getDTI() const {
    return CDataKeyValue::DTI;
}

MtObject* CDataKeyValue::MyDTI::newInstance() const {
    return new (16u) CDataKeyValue;
}

const MtDTI& CDataLightQuestClearList::getDTI() const {
    return CDataLightQuestClearList::DTI;
}

void* CDataLightQuestClearList::operator new(size_t sz, u32 align) {
    return CDataLightQuestClearList::getAllocator()->memAlloc(sz, align, CDataLightQuestClearList::DTI.getID());
}

void CDataLightQuestClearList::operator delete(void* p_addr) {
    CDataLightQuestClearList::getAllocator()->memFree(p_addr);
}

MtObject* CDataLightQuestClearList::MyDTI::newInstance() const {
    return new (16u) CDataLightQuestClearList;
}

const MtDTI& CDataLightQuestDetail::getDTI() const {
    return CDataLightQuestDetail::DTI;
}

void CDataLightQuestDetail::operator delete(void* p_addr) {
    CDataLightQuestDetail::getAllocator()->memFree(p_addr);
}

MtObject* CDataLightQuestDetail::MyDTI::newInstance() const {
    return new (16u) CDataLightQuestDetail;
}

const MtDTI& CDataLightQuestList::getDTI() const {
    return CDataLightQuestList::DTI;
}

void* CDataLightQuestList::operator new(size_t sz, u32 align) {
    return CDataLightQuestList::getAllocator()->memAlloc(sz, align, CDataLightQuestList::DTI.getID());
}

void CDataLightQuestList::operator delete(void* p_addr) {
    CDataLightQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataLightQuestList::MyDTI::newInstance() const {
    return new (16u) CDataLightQuestList;
}

const MtDTI& CDataLightQuestOrderList::getDTI() const {
    return CDataLightQuestOrderList::DTI;
}

void* CDataLightQuestOrderList::operator new(size_t sz, u32 align) {
    return CDataLightQuestOrderList::getAllocator()->memAlloc(sz, align, CDataLightQuestOrderList::DTI.getID());
}

void CDataLightQuestOrderList::operator delete(void* p_addr) {
    CDataLightQuestOrderList::getAllocator()->memFree(p_addr);
}

MtObject* CDataLightQuestOrderList::MyDTI::newInstance() const {
    return new (16u) CDataLightQuestOrderList;
}

const MtDTI& CDataLotQuestList::getDTI() const {
    return CDataLotQuestList::DTI;
}

void* CDataLotQuestList::operator new(size_t sz, u32 align) {
    return CDataLotQuestList::getAllocator()->memAlloc(sz, align, CDataLotQuestList::DTI.getID());
}

void CDataLotQuestList::operator delete(void* p_addr) {
    CDataLotQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataLotQuestList::MyDTI::newInstance() const {
    return new (16u) CDataLotQuestList;
}

const MtDTI& CDataLotQuestOrderList::getDTI() const {
    return CDataLotQuestOrderList::DTI;
}

void* CDataLotQuestOrderList::operator new(size_t sz, u32 align) {
    return CDataLotQuestOrderList::getAllocator()->memAlloc(sz, align, CDataLotQuestOrderList::DTI.getID());
}

void CDataLotQuestOrderList::operator delete(void* p_addr) {
    CDataLotQuestOrderList::getAllocator()->memFree(p_addr);
}

MtObject* CDataLotQuestOrderList::MyDTI::newInstance() const {
    return new (16u) CDataLotQuestOrderList;
}

const MtDTI& CDataMainQuestCompleteInfo::getDTI() const {
    return CDataMainQuestCompleteInfo::DTI;
}

void CDataMainQuestCompleteInfo::operator delete(void* p_addr) {
    CDataMainQuestCompleteInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataMainQuestCompleteInfo::MyDTI::newInstance() const {
    return new (16u) CDataMainQuestCompleteInfo;
}

const MtDTI& CDataMainQuestList::getDTI() const {
    return CDataMainQuestList::DTI;
}

void* CDataMainQuestList::operator new(size_t sz, u32 align) {
    return CDataMainQuestList::getAllocator()->memAlloc(sz, align, CDataMainQuestList::DTI.getID());
}

void CDataMainQuestList::operator delete(void* p_addr) {
    CDataMainQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataMainQuestList::MyDTI::newInstance() const {
    return new (16u) CDataMainQuestList;
}

const MtDTI& CDataMainQuestOrderList::getDTI() const {
    return CDataMainQuestOrderList::DTI;
}

void* CDataMainQuestOrderList::operator new(size_t sz, u32 align) {
    return CDataMainQuestOrderList::getAllocator()->memAlloc(sz, align, CDataMainQuestOrderList::DTI.getID());
}

void CDataMainQuestOrderList::operator delete(void* p_addr) {
    CDataMainQuestOrderList::getAllocator()->memFree(p_addr);
}

MtObject* CDataMainQuestOrderList::MyDTI::newInstance() const {
    return new (16u) CDataMainQuestOrderList;
}

const MtDTI& CDataOrderConditionInfo::getDTI() const {
    return CDataOrderConditionInfo::DTI;
}

void* CDataOrderConditionInfo::operator new(size_t sz, u32 align) {
    return CDataOrderConditionInfo::getAllocator()->memAlloc(sz, align, CDataOrderConditionInfo::DTI.getID());
}

void CDataOrderConditionInfo::operator delete(void* p_addr) {
    CDataOrderConditionInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataOrderConditionInfo::MyDTI::newInstance() const {
    return new (16u) CDataOrderConditionInfo;
}

const MtDTI& CDataPartyQuestProgressInfo::getDTI() const {
    return CDataPartyQuestProgressInfo::DTI;
}

void CDataPartyQuestProgressInfo::operator delete(void* p_addr) {
    CDataPartyQuestProgressInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataPartyQuestProgressInfo::MyDTI::newInstance() const {
    return new (16u) CDataPartyQuestProgressInfo;
}

const MtDTI& CDataPawnDungeonNoticeData::getDTI() const {
    return CDataPawnDungeonNoticeData::DTI;
}

MtObject* CDataPawnDungeonNoticeData::MyDTI::newInstance() const {
    return new (16u) CDataPawnDungeonNoticeData;
}

const MtDTI& CDataPawnDungeonPlayStartData::getDTI() const {
    return CDataPawnDungeonPlayStartData::DTI;
}

MtObject* CDataPawnDungeonPlayStartData::MyDTI::newInstance() const {
    return new (16u) CDataPawnDungeonPlayStartData;
}

const MtDTI& CDataPawnDungeonReward::getDTI() const {
    return CDataPawnDungeonReward::DTI;
}

void CDataPawnDungeonReward::operator delete(void* p_addr) {
    CDataPawnDungeonReward::getAllocator()->memFree(p_addr);
}

MtObject* CDataPawnDungeonReward::MyDTI::newInstance() const {
    return new (16u) CDataPawnDungeonReward;
}

const MtDTI& CDataPenaltyRatio::getDTI() const {
    return CDataPenaltyRatio::DTI;
}

MtObject* CDataPenaltyRatio::MyDTI::newInstance() const {
    return new (16u) CDataPenaltyRatio;
}

const MtDTI& CDataPointRewardItem::getDTI() const {
    return CDataPointRewardItem::DTI;
}

MtObject* CDataPointRewardItem::MyDTI::newInstance() const {
    return new (16u) CDataPointRewardItem;
}

const MtDTI& CDataPriorityQuest::getDTI() const {
    return CDataPriorityQuest::DTI;
}

void* CDataPriorityQuest::operator new(size_t sz, u32 align) {
    return CDataPriorityQuest::getAllocator()->memAlloc(sz, align, CDataPriorityQuest::DTI.getID());
}

void CDataPriorityQuest::operator delete(void* p_addr) {
    CDataPriorityQuest::getAllocator()->memFree(p_addr);
}

MtObject* CDataPriorityQuest::MyDTI::newInstance() const {
    return new (16u) CDataPriorityQuest;
}

const MtDTI& CDataPriorityQuestSetting::getDTI() const {
    return CDataPriorityQuestSetting::DTI;
}

void* CDataPriorityQuestSetting::operator new(size_t sz, u32 align) {
    return CDataPriorityQuestSetting::getAllocator()->memAlloc(sz, align, CDataPriorityQuestSetting::DTI.getID());
}

void CDataPriorityQuestSetting::operator delete(void* p_addr) {
    CDataPriorityQuestSetting::getAllocator()->memFree(p_addr);
}

MtObject* CDataPriorityQuestSetting::MyDTI::newInstance() const {
    return new (16u) CDataPriorityQuestSetting;
}

const MtDTI& CDataQuestAnnounce::getDTI() const {
    return CDataQuestAnnounce::DTI;
}

void* CDataQuestAnnounce::operator new(size_t sz, u32 align) {
    return CDataQuestAnnounce::getAllocator()->memAlloc(sz, align, CDataQuestAnnounce::DTI.getID());
}

void CDataQuestAnnounce::operator delete(void* p_addr) {
    CDataQuestAnnounce::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestAnnounce::MyDTI::newInstance() const {
    return new (16u) CDataQuestAnnounce;
}

const MtDTI& CDataQuestCommand::getDTI() const {
    return CDataQuestCommand::DTI;
}

void* CDataQuestCommand::operator new(size_t sz, u32 align) {
    return CDataQuestCommand::getAllocator()->memAlloc(sz, align, CDataQuestCommand::DTI.getID());
}

void CDataQuestCommand::operator delete(void* p_addr) {
    CDataQuestCommand::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestCommand::MyDTI::newInstance() const {
    return new (16u) CDataQuestCommand;
}

const MtDTI& CDataQuestContents::getDTI() const {
    return CDataQuestContents::DTI;
}

void CDataQuestContents::operator delete(void* p_addr) {
    CDataQuestContents::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestContents::MyDTI::newInstance() const {
    return new (16u) CDataQuestContents;
}

const MtDTI& CDataQuestContentsSituationInfo::getDTI() const {
    return CDataQuestContentsSituationInfo::DTI;
}

void* CDataQuestContentsSituationInfo::operator new(size_t sz, u32 align) {
    return CDataQuestContentsSituationInfo::getAllocator()->memAlloc(sz, align, CDataQuestContentsSituationInfo::DTI.getID());
}

void CDataQuestContentsSituationInfo::operator delete(void* p_addr) {
    CDataQuestContentsSituationInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestContentsSituationInfo::MyDTI::newInstance() const {
    return new (16u) CDataQuestContentsSituationInfo;
}

const MtDTI& CDataQuestContentsSituationInfoDetail::getDTI() const {
    return CDataQuestContentsSituationInfoDetail::DTI;
}

void* CDataQuestContentsSituationInfoDetail::operator new(size_t sz, u32 align) {
    return CDataQuestContentsSituationInfoDetail::getAllocator()->memAlloc(sz, align, CDataQuestContentsSituationInfoDetail::DTI.getID());
}

void CDataQuestContentsSituationInfoDetail::operator delete(void* p_addr) {
    CDataQuestContentsSituationInfoDetail::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestContentsSituationInfoDetail::MyDTI::newInstance() const {
    return new (16u) CDataQuestContentsSituationInfoDetail;
}

const MtDTI& CDataQuestDefine::getDTI() const {
    return CDataQuestDefine::DTI;
}

void CDataQuestDefine::operator delete(void* p_addr) {
    CDataQuestDefine::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestDefine::MyDTI::newInstance() const {
    return new (16u) CDataQuestDefine;
}

const MtDTI& CDataQuestEnemyInfo::getDTI() const {
    return CDataQuestEnemyInfo::DTI;
}

void* CDataQuestEnemyInfo::operator new(size_t sz, u32 align) {
    return CDataQuestEnemyInfo::getAllocator()->memAlloc(sz, align, CDataQuestEnemyInfo::DTI.getID());
}

void CDataQuestEnemyInfo::operator delete(void* p_addr) {
    CDataQuestEnemyInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestEnemyInfo::MyDTI::newInstance() const {
    return new (16u) CDataQuestEnemyInfo;
}

const MtDTI& CDataQuestFlag::getDTI() const {
    return CDataQuestFlag::DTI;
}

void* CDataQuestFlag::operator new(size_t sz, u32 align) {
    return CDataQuestFlag::getAllocator()->memAlloc(sz, align, CDataQuestFlag::DTI.getID());
}

void CDataQuestFlag::operator delete(void* p_addr) {
    CDataQuestFlag::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestFlag::MyDTI::newInstance() const {
    return new (16u) CDataQuestFlag;
}

const MtDTI& CDataQuestIdScheduleId::getDTI() const {
    return CDataQuestIdScheduleId::DTI;
}

void* CDataQuestIdScheduleId::operator new(size_t sz, u32 align) {
    return CDataQuestIdScheduleId::getAllocator()->memAlloc(sz, align, CDataQuestIdScheduleId::DTI.getID());
}

void CDataQuestIdScheduleId::operator delete(void* p_addr) {
    CDataQuestIdScheduleId::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestIdScheduleId::MyDTI::newInstance() const {
    return new (16u) CDataQuestIdScheduleId;
}

const MtDTI& CDataQuestKeyItemPoint::getDTI() const {
    return CDataQuestKeyItemPoint::DTI;
}

void* CDataQuestKeyItemPoint::operator new(size_t sz, u32 align) {
    return CDataQuestKeyItemPoint::getAllocator()->memAlloc(sz, align, CDataQuestKeyItemPoint::DTI.getID());
}

void CDataQuestKeyItemPoint::operator delete(void* p_addr) {
    CDataQuestKeyItemPoint::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestKeyItemPoint::MyDTI::newInstance() const {
    return new (16u) CDataQuestKeyItemPoint;
}

const MtDTI& CDataQuestKeyItemPointRecord::getDTI() const {
    return CDataQuestKeyItemPointRecord::DTI;
}

void* CDataQuestKeyItemPointRecord::operator new(size_t sz, u32 align) {
    return CDataQuestKeyItemPointRecord::getAllocator()->memAlloc(sz, align, CDataQuestKeyItemPointRecord::DTI.getID());
}

void CDataQuestKeyItemPointRecord::operator delete(void* p_addr) {
    CDataQuestKeyItemPointRecord::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestKeyItemPointRecord::MyDTI::newInstance() const {
    return new (16u) CDataQuestKeyItemPointRecord;
}

const MtDTI& CDataQuestLayoutFlag::getDTI() const {
    return CDataQuestLayoutFlag::DTI;
}

void* CDataQuestLayoutFlag::operator new(size_t sz, u32 align) {
    return CDataQuestLayoutFlag::getAllocator()->memAlloc(sz, align, CDataQuestLayoutFlag::DTI.getID());
}

void CDataQuestLayoutFlag::operator delete(void* p_addr) {
    CDataQuestLayoutFlag::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestLayoutFlag::MyDTI::newInstance() const {
    return new (16u) CDataQuestLayoutFlag;
}

const MtDTI& CDataQuestLayoutFlagSetInfo::getDTI() const {
    return CDataQuestLayoutFlagSetInfo::DTI;
}

void* CDataQuestLayoutFlagSetInfo::operator new(size_t sz, u32 align) {
    return CDataQuestLayoutFlagSetInfo::getAllocator()->memAlloc(sz, align, CDataQuestLayoutFlagSetInfo::DTI.getID());
}

void CDataQuestLayoutFlagSetInfo::operator delete(void* p_addr) {
    CDataQuestLayoutFlagSetInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestLayoutFlagSetInfo::MyDTI::newInstance() const {
    return new (16u) CDataQuestLayoutFlagSetInfo;
}

const MtDTI& CDataQuestList::getDTI() const {
    return CDataQuestList::DTI;
}

void CDataQuestList::operator delete(void* p_addr) {
    CDataQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestList::MyDTI::newInstance() const {
    return new (16u) CDataQuestList;
}

const MtDTI& CDataQuestListDetail::getDTI() const {
    return CDataQuestListDetail::DTI;
}

void CDataQuestListDetail::operator delete(void* p_addr) {
    CDataQuestListDetail::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestListDetail::MyDTI::newInstance() const {
    return new (16u) CDataQuestListDetail;
}

const MtDTI& CDataQuestLog::getDTI() const {
    return CDataQuestLog::DTI;
}

void CDataQuestLog::operator delete(void* p_addr) {
    CDataQuestLog::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestLog::MyDTI::newInstance() const {
    return new (16u) CDataQuestLog;
}

const MtDTI& CDataQuestOrderCondition::getDTI() const {
    return CDataQuestOrderCondition::DTI;
}

MtObject* CDataQuestOrderCondition::MyDTI::newInstance() const {
    return new (16u) CDataQuestOrderCondition;
}

const MtDTI& CDataQuestOrderConditionParam::getDTI() const {
    return CDataQuestOrderConditionParam::DTI;
}

void* CDataQuestOrderConditionParam::operator new(size_t sz, u32 align) {
    return CDataQuestOrderConditionParam::getAllocator()->memAlloc(sz, align, CDataQuestOrderConditionParam::DTI.getID());
}

void CDataQuestOrderConditionParam::operator delete(void* p_addr) {
    CDataQuestOrderConditionParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestOrderConditionParam::MyDTI::newInstance() const {
    return new (16u) CDataQuestOrderConditionParam;
}

const MtDTI& CDataQuestOrderList::getDTI() const {
    return CDataQuestOrderList::DTI;
}

void* CDataQuestOrderList::operator new(size_t sz, u32 align) {
    return CDataQuestOrderList::getAllocator()->memAlloc(sz, align, CDataQuestOrderList::DTI.getID());
}

void CDataQuestOrderList::operator delete(void* p_addr) {
    CDataQuestOrderList::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestOrderList::MyDTI::newInstance() const {
    return new (16u) CDataQuestOrderList;
}

const MtDTI& CDataQuestPartyBonusInfo::getDTI() const {
    return CDataQuestPartyBonusInfo::DTI;
}

void* CDataQuestPartyBonusInfo::operator new(size_t sz, u32 align) {
    return CDataQuestPartyBonusInfo::getAllocator()->memAlloc(sz, align, CDataQuestPartyBonusInfo::DTI.getID());
}

void CDataQuestPartyBonusInfo::operator delete(void* p_addr) {
    CDataQuestPartyBonusInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestPartyBonusInfo::MyDTI::newInstance() const {
    return new (16u) CDataQuestPartyBonusInfo;
}

const MtDTI& CDataQuestPhaseEvent::getDTI() const {
    return CDataQuestPhaseEvent::DTI;
}

void* CDataQuestPhaseEvent::operator new(size_t sz, u32 align) {
    return CDataQuestPhaseEvent::getAllocator()->memAlloc(sz, align, CDataQuestPhaseEvent::DTI.getID());
}

void CDataQuestPhaseEvent::operator delete(void* p_addr) {
    CDataQuestPhaseEvent::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestPhaseEvent::MyDTI::newInstance() const {
    return new (16u) CDataQuestPhaseEvent;
}

const MtDTI& CDataQuestPhaseEventParam::getDTI() const {
    return CDataQuestPhaseEventParam::DTI;
}

void* CDataQuestPhaseEventParam::operator new(size_t sz, u32 align) {
    return CDataQuestPhaseEventParam::getAllocator()->memAlloc(sz, align, CDataQuestPhaseEventParam::DTI.getID());
}

void CDataQuestPhaseEventParam::operator delete(void* p_addr) {
    CDataQuestPhaseEventParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestPhaseEventParam::MyDTI::newInstance() const {
    return new (16u) CDataQuestPhaseEventParam;
}

const MtDTI& CDataQuestPointDetail::getDTI() const {
    return CDataQuestPointDetail::DTI;
}

void CDataQuestPointDetail::operator delete(void* p_addr) {
    CDataQuestPointDetail::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestPointDetail::MyDTI::newInstance() const {
    return new (16u) CDataQuestPointDetail;
}

const MtDTI& CDataQuestPointDetailRecord::getDTI() const {
    return CDataQuestPointDetailRecord::DTI;
}

void* CDataQuestPointDetailRecord::operator new(size_t sz, u32 align) {
    return CDataQuestPointDetailRecord::getAllocator()->memAlloc(sz, align, CDataQuestPointDetailRecord::DTI.getID());
}

void CDataQuestPointDetailRecord::operator delete(void* p_addr) {
    CDataQuestPointDetailRecord::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestPointDetailRecord::MyDTI::newInstance() const {
    return new (16u) CDataQuestPointDetailRecord;
}

const MtDTI& CDataQuestPointReward::getDTI() const {
    return CDataQuestPointReward::DTI;
}

MtObject* CDataQuestPointReward::MyDTI::newInstance() const {
    return new (16u) CDataQuestPointReward;
}

const MtDTI& CDataQuestPointRewardBorder::getDTI() const {
    return CDataQuestPointRewardBorder::DTI;
}

MtObject* CDataQuestPointRewardBorder::MyDTI::newInstance() const {
    return new (16u) CDataQuestPointRewardBorder;
}

const MtDTI& CDataQuestPointRewardRecord::getDTI() const {
    return CDataQuestPointRewardRecord::DTI;
}

MtObject* CDataQuestPointRewardRecord::MyDTI::newInstance() const {
    return new (16u) CDataQuestPointRewardRecord;
}

const MtDTI& CDataQuestProcessNo::getDTI() const {
    return CDataQuestProcessNo::DTI;
}

MtObject* CDataQuestProcessNo::MyDTI::newInstance() const {
    return new (16u) CDataQuestProcessNo;
}

const MtDTI& CDataQuestProcessState::getDTI() const {
    return CDataQuestProcessState::DTI;
}

void* CDataQuestProcessState::operator new(size_t sz, u32 align) {
    return CDataQuestProcessState::getAllocator()->memAlloc(sz, align, CDataQuestProcessState::DTI.getID());
}

void CDataQuestProcessState::operator delete(void* p_addr) {
    CDataQuestProcessState::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestProcessState::MyDTI::newInstance() const {
    return new (16u) CDataQuestProcessState;
}

const MtDTI& CDataQuestProgressInfo::getDTI() const {
    return CDataQuestProgressInfo::DTI;
}

MtObject* CDataQuestProgressInfo::MyDTI::newInstance() const {
    return new (16u) CDataQuestProgressInfo;
}

const MtDTI& CDataQuestProgressWork::getDTI() const {
    return CDataQuestProgressWork::DTI;
}

void* CDataQuestProgressWork::operator new(size_t sz, u32 align) {
    return CDataQuestProgressWork::getAllocator()->memAlloc(sz, align, CDataQuestProgressWork::DTI.getID());
}

void CDataQuestProgressWork::operator delete(void* p_addr) {
    CDataQuestProgressWork::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestProgressWork::MyDTI::newInstance() const {
    return new (16u) CDataQuestProgressWork;
}

const MtDTI& CDataQuestRandomRewardItem::getDTI() const {
    return CDataQuestRandomRewardItem::DTI;
}

MtObject* CDataQuestRandomRewardItem::MyDTI::newInstance() const {
    return new (16u) CDataQuestRandomRewardItem;
}

const MtDTI& CDataQuestRandomRewardRank::getDTI() const {
    return CDataQuestRandomRewardRank::DTI;
}

MtObject* CDataQuestRandomRewardRank::MyDTI::newInstance() const {
    return new (16u) CDataQuestRandomRewardRank;
}

const MtDTI& CDataQuestScheduleId::getDTI() const {
    return CDataQuestScheduleId::DTI;
}

MtObject* CDataQuestScheduleId::MyDTI::newInstance() const {
    return new (16u) CDataQuestScheduleId;
}

const MtDTI& CDataQuestSetInfo::getDTI() const {
    return CDataQuestSetInfo::DTI;
}

void* CDataQuestSetInfo::operator new(size_t sz, u32 align) {
    return CDataQuestSetInfo::getAllocator()->memAlloc(sz, align, CDataQuestSetInfo::DTI.getID());
}

void CDataQuestSetInfo::operator delete(void* p_addr) {
    CDataQuestSetInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestSetInfo::MyDTI::newInstance() const {
    return new (16u) CDataQuestSetInfo;
}

const MtDTI& CDataQuestSwitchReward::getDTI() const {
    return CDataQuestSwitchReward::DTI;
}

MtObject* CDataQuestSwitchReward::MyDTI::newInstance() const {
    return new (16u) CDataQuestSwitchReward;
}

const MtDTI& CDataQuestSwitchRewardBase::getDTI() const {
    return CDataQuestSwitchRewardBase::DTI;
}

MtObject* CDataQuestSwitchRewardBase::MyDTI::newInstance() const {
    return new (16u) CDataQuestSwitchRewardBase;
}

const MtDTI& CDataQuestTalkInfo::getDTI() const {
    return CDataQuestTalkInfo::DTI;
}

void* CDataQuestTalkInfo::operator new(size_t sz, u32 align) {
    return CDataQuestTalkInfo::getAllocator()->memAlloc(sz, align, CDataQuestTalkInfo::DTI.getID());
}

void CDataQuestTalkInfo::operator delete(void* p_addr) {
    CDataQuestTalkInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuestTalkInfo::MyDTI::newInstance() const {
    return new (16u) CDataQuestTalkInfo;
}

const MtDTI& CDataRaidBossEnemyParam::getDTI() const {
    return CDataRaidBossEnemyParam::DTI;
}

void CDataRaidBossEnemyParam::operator delete(void* p_addr) {
    CDataRaidBossEnemyParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataRaidBossEnemyParam::MyDTI::newInstance() const {
    return new (16u) CDataRaidBossEnemyParam;
}

const MtDTI& CDataRaidBossNoticeData::getDTI() const {
    return CDataRaidBossNoticeData::DTI;
}

void* CDataRaidBossNoticeData::operator new(size_t sz, u32 align) {
    return CDataRaidBossNoticeData::getAllocator()->memAlloc(sz, align, CDataRaidBossNoticeData::DTI.getID());
}

void CDataRaidBossNoticeData::operator delete(void* p_addr) {
    CDataRaidBossNoticeData::getAllocator()->memFree(p_addr);
}

MtObject* CDataRaidBossNoticeData::MyDTI::newInstance() const {
    return new (16u) CDataRaidBossNoticeData;
}

const MtDTI& CDataRaidBossPlayStartData::getDTI() const {
    return CDataRaidBossPlayStartData::DTI;
}

void CDataRaidBossPlayStartData::operator delete(void* p_addr) {
    CDataRaidBossPlayStartData::getAllocator()->memFree(p_addr);
}

MtObject* CDataRaidBossPlayStartData::MyDTI::newInstance() const {
    return new (16u) CDataRaidBossPlayStartData;
}

const MtDTI& CDataRankingReward::getDTI() const {
    return CDataRankingReward::DTI;
}

MtObject* CDataRankingReward::MyDTI::newInstance() const {
    return new (16u) CDataRankingReward;
}

const MtDTI& CDataRankingRewardRecord::getDTI() const {
    return CDataRankingRewardRecord::DTI;
}

void* CDataRankingRewardRecord::operator new(size_t sz, u32 align) {
    return CDataRankingRewardRecord::getAllocator()->memAlloc(sz, align, CDataRankingRewardRecord::DTI.getID());
}

void CDataRankingRewardRecord::operator delete(void* p_addr) {
    CDataRankingRewardRecord::getAllocator()->memFree(p_addr);
}

MtObject* CDataRankingRewardRecord::MyDTI::newInstance() const {
    return new (16u) CDataRankingRewardRecord;
}

const MtDTI& CDataRecommendedQuestInfoList::getDTI() const {
    return CDataRecommendedQuestInfoList::DTI;
}

void* CDataRecommendedQuestInfoList::operator new(size_t sz, u32 align) {
    return CDataRecommendedQuestInfoList::getAllocator()->memAlloc(sz, align, CDataRecommendedQuestInfoList::DTI.getID());
}

void CDataRecommendedQuestInfoList::operator delete(void* p_addr) {
    CDataRecommendedQuestInfoList::getAllocator()->memFree(p_addr);
}

MtObject* CDataRecommendedQuestInfoList::MyDTI::newInstance() const {
    return new (16u) CDataRecommendedQuestInfoList;
}

const MtDTI& CDataRewardAbility::getDTI() const {
    return CDataRewardAbility::DTI;
}

void* CDataRewardAbility::operator new(size_t sz, u32 align) {
    return CDataRewardAbility::getAllocator()->memAlloc(sz, align, CDataRewardAbility::DTI.getID());
}

void CDataRewardAbility::operator delete(void* p_addr) {
    CDataRewardAbility::getAllocator()->memFree(p_addr);
}

MtObject* CDataRewardAbility::MyDTI::newInstance() const {
    return new (16u) CDataRewardAbility;
}

const MtDTI& CDataRewardBoxItem::getDTI() const {
    return CDataRewardBoxItem::DTI;
}

void* CDataRewardBoxItem::operator new(size_t sz, u32 align) {
    return CDataRewardBoxItem::getAllocator()->memAlloc(sz, align, CDataRewardBoxItem::DTI.getID());
}

void CDataRewardBoxItem::operator delete(void* p_addr) {
    CDataRewardBoxItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataRewardBoxItem::MyDTI::newInstance() const {
    return new (16u) CDataRewardBoxItem;
}

const MtDTI& CDataRewardBoxRecord::getDTI() const {
    return CDataRewardBoxRecord::DTI;
}

void* CDataRewardBoxRecord::operator new(size_t sz, u32 align) {
    return CDataRewardBoxRecord::getAllocator()->memAlloc(sz, align, CDataRewardBoxRecord::DTI.getID());
}

void CDataRewardBoxRecord::operator delete(void* p_addr) {
    CDataRewardBoxRecord::getAllocator()->memFree(p_addr);
}

MtObject* CDataRewardBoxRecord::MyDTI::newInstance() const {
    return new (16u) CDataRewardBoxRecord;
}

const MtDTI& CDataRewardItem::getDTI() const {
    return CDataRewardItem::DTI;
}

void* CDataRewardItem::operator new(size_t sz, u32 align) {
    return CDataRewardItem::getAllocator()->memAlloc(sz, align, CDataRewardItem::DTI.getID());
}

void CDataRewardItem::operator delete(void* p_addr) {
    CDataRewardItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataRewardItem::MyDTI::newInstance() const {
    return new (16u) CDataRewardItem;
}

const MtDTI& CDataRewardItemDetail::getDTI() const {
    return CDataRewardItemDetail::DTI;
}

void* CDataRewardItemDetail::operator new(size_t sz, u32 align) {
    return CDataRewardItemDetail::getAllocator()->memAlloc(sz, align, CDataRewardItemDetail::DTI.getID());
}

void CDataRewardItemDetail::operator delete(void* p_addr) {
    CDataRewardItemDetail::getAllocator()->memFree(p_addr);
}

MtObject* CDataRewardItemDetail::MyDTI::newInstance() const {
    return new (16u) CDataRewardItemDetail;
}

const MtDTI& CDataRewardJobValue::getDTI() const {
    return CDataRewardJobValue::DTI;
}

void* CDataRewardJobValue::operator new(size_t sz, u32 align) {
    return CDataRewardJobValue::getAllocator()->memAlloc(sz, align, CDataRewardJobValue::DTI.getID());
}

void CDataRewardJobValue::operator delete(void* p_addr) {
    CDataRewardJobValue::getAllocator()->memFree(p_addr);
}

MtObject* CDataRewardJobValue::MyDTI::newInstance() const {
    return new (16u) CDataRewardJobValue;
}

const MtDTI& CDataRewardWalletPoint::getDTI() const {
    return CDataRewardWalletPoint::DTI;
}

void* CDataRewardWalletPoint::operator new(size_t sz, u32 align) {
    return CDataRewardWalletPoint::getAllocator()->memAlloc(sz, align, CDataRewardWalletPoint::DTI.getID());
}

void CDataRewardWalletPoint::operator delete(void* p_addr) {
    CDataRewardWalletPoint::getAllocator()->memFree(p_addr);
}

MtObject* CDataRewardWalletPoint::MyDTI::newInstance() const {
    return new (16u) CDataRewardWalletPoint;
}

const MtDTI& CDataSetQuestDetail::getDTI() const {
    return CDataSetQuestDetail::DTI;
}

void CDataSetQuestDetail::operator delete(void* p_addr) {
    CDataSetQuestDetail::getAllocator()->memFree(p_addr);
}

MtObject* CDataSetQuestDetail::MyDTI::newInstance() const {
    return new (16u) CDataSetQuestDetail;
}

const MtDTI& CDataSetQuestHintPrice::getDTI() const {
    return CDataSetQuestHintPrice::DTI;
}

MtObject* CDataSetQuestHintPrice::MyDTI::newInstance() const {
    return new (16u) CDataSetQuestHintPrice;
}

const MtDTI& CDataSetQuestInfoList::getDTI() const {
    return CDataSetQuestInfoList::DTI;
}

void* CDataSetQuestInfoList::operator new(size_t sz, u32 align) {
    return CDataSetQuestInfoList::getAllocator()->memAlloc(sz, align, CDataSetQuestInfoList::DTI.getID());
}

void CDataSetQuestInfoList::operator delete(void* p_addr) {
    CDataSetQuestInfoList::getAllocator()->memFree(p_addr);
}

MtObject* CDataSetQuestInfoList::MyDTI::newInstance() const {
    return new (16u) CDataSetQuestInfoList;
}

const MtDTI& CDataSetQuestList::getDTI() const {
    return CDataSetQuestList::DTI;
}

void* CDataSetQuestList::operator new(size_t sz, u32 align) {
    return CDataSetQuestList::getAllocator()->memAlloc(sz, align, CDataSetQuestList::DTI.getID());
}

void CDataSetQuestList::operator delete(void* p_addr) {
    CDataSetQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataSetQuestList::MyDTI::newInstance() const {
    return new (16u) CDataSetQuestList;
}

const MtDTI& CDataSetQuestOpenDate::getDTI() const {
    return CDataSetQuestOpenDate::DTI;
}

void* CDataSetQuestOpenDate::operator new(size_t sz, u32 align) {
    return CDataSetQuestOpenDate::getAllocator()->memAlloc(sz, align, CDataSetQuestOpenDate::DTI.getID());
}

void CDataSetQuestOpenDate::operator delete(void* p_addr) {
    CDataSetQuestOpenDate::getAllocator()->memFree(p_addr);
}

MtObject* CDataSetQuestOpenDate::MyDTI::newInstance() const {
    return new (16u) CDataSetQuestOpenDate;
}

const MtDTI& CDataSetQuestOrderList::getDTI() const {
    return CDataSetQuestOrderList::DTI;
}

void* CDataSetQuestOrderList::operator new(size_t sz, u32 align) {
    return CDataSetQuestOrderList::getAllocator()->memAlloc(sz, align, CDataSetQuestOrderList::DTI.getID());
}

void CDataSetQuestOrderList::operator delete(void* p_addr) {
    CDataSetQuestOrderList::getAllocator()->memFree(p_addr);
}

MtObject* CDataSetQuestOrderList::MyDTI::newInstance() const {
    return new (16u) CDataSetQuestOrderList;
}

const MtDTI& CDataTimeGainQuestList::getDTI() const {
    return CDataTimeGainQuestList::DTI;
}

void* CDataTimeGainQuestList::operator new(size_t sz, u32 align) {
    return CDataTimeGainQuestList::getAllocator()->memAlloc(sz, align, CDataTimeGainQuestList::DTI.getID());
}

void CDataTimeGainQuestList::operator delete(void* p_addr) {
    CDataTimeGainQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataTimeGainQuestList::MyDTI::newInstance() const {
    return new (16u) CDataTimeGainQuestList;
}

const MtDTI& CDataTimeGainQuestPlayStartData::getDTI() const {
    return CDataTimeGainQuestPlayStartData::DTI;
}

void CDataTimeGainQuestPlayStartData::operator delete(void* p_addr) {
    CDataTimeGainQuestPlayStartData::getAllocator()->memFree(p_addr);
}

MtObject* CDataTimeGainQuestPlayStartData::MyDTI::newInstance() const {
    return new (16u) CDataTimeGainQuestPlayStartData;
}

const MtDTI& CDataTimeLimitedQuestList::getDTI() const {
    return CDataTimeLimitedQuestList::DTI;
}

void* CDataTimeLimitedQuestList::operator new(size_t sz, u32 align) {
    return CDataTimeLimitedQuestList::getAllocator()->memAlloc(sz, align, CDataTimeLimitedQuestList::DTI.getID());
}

void CDataTimeLimitedQuestList::operator delete(void* p_addr) {
    CDataTimeLimitedQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataTimeLimitedQuestList::MyDTI::newInstance() const {
    return new (16u) CDataTimeLimitedQuestList;
}

const MtDTI& CDataTimeLimitedQuestOrderList::getDTI() const {
    return CDataTimeLimitedQuestOrderList::DTI;
}

void* CDataTimeLimitedQuestOrderList::operator new(size_t sz, u32 align) {
    return CDataTimeLimitedQuestOrderList::getAllocator()->memAlloc(sz, align, CDataTimeLimitedQuestOrderList::DTI.getID());
}

void CDataTimeLimitedQuestOrderList::operator delete(void* p_addr) {
    CDataTimeLimitedQuestOrderList::getAllocator()->memFree(p_addr);
}

MtObject* CDataTimeLimitedQuestOrderList::MyDTI::newInstance() const {
    return new (16u) CDataTimeLimitedQuestOrderList;
}

const MtDTI& CDataTutorialQuestList::getDTI() const {
    return CDataTutorialQuestList::DTI;
}

void* CDataTutorialQuestList::operator new(size_t sz, u32 align) {
    return CDataTutorialQuestList::getAllocator()->memAlloc(sz, align, CDataTutorialQuestList::DTI.getID());
}

void CDataTutorialQuestList::operator delete(void* p_addr) {
    CDataTutorialQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataTutorialQuestList::MyDTI::newInstance() const {
    return new (16u) CDataTutorialQuestList;
}

const MtDTI& CDataTutorialQuestOrderList::getDTI() const {
    return CDataTutorialQuestOrderList::DTI;
}

void* CDataTutorialQuestOrderList::operator new(size_t sz, u32 align) {
    return CDataTutorialQuestOrderList::getAllocator()->memAlloc(sz, align, CDataTutorialQuestOrderList::DTI.getID());
}

void CDataTutorialQuestOrderList::operator delete(void* p_addr) {
    CDataTutorialQuestOrderList::getAllocator()->memFree(p_addr);
}

MtObject* CDataTutorialQuestOrderList::MyDTI::newInstance() const {
    return new (16u) CDataTutorialQuestOrderList;
}

const MtDTI& CDataWorldManageQuestList::getDTI() const {
    return CDataWorldManageQuestList::DTI;
}

void* CDataWorldManageQuestList::operator new(size_t sz, u32 align) {
    return CDataWorldManageQuestList::getAllocator()->memAlloc(sz, align, CDataWorldManageQuestList::DTI.getID());
}

void CDataWorldManageQuestList::operator delete(void* p_addr) {
    CDataWorldManageQuestList::getAllocator()->memFree(p_addr);
}

MtObject* CDataWorldManageQuestList::MyDTI::newInstance() const {
    return new (16u) CDataWorldManageQuestList;
}

const MtDTI& CDataWorldManageQuestOrderList::getDTI() const {
    return CDataWorldManageQuestOrderList::DTI;
}

void* CDataWorldManageQuestOrderList::operator new(size_t sz, u32 align) {
    return CDataWorldManageQuestOrderList::getAllocator()->memAlloc(sz, align, CDataWorldManageQuestOrderList::DTI.getID());
}

void CDataWorldManageQuestOrderList::operator delete(void* p_addr) {
    CDataWorldManageQuestOrderList::getAllocator()->memFree(p_addr);
}

MtObject* CDataWorldManageQuestOrderList::MyDTI::newInstance() const {
    return new (16u) CDataWorldManageQuestOrderList;
}

inline CDataGetRewardBoxItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGetRewardBoxItem::MyDTI CDataGetRewardBoxItem::DTI("CDataGetRewardBoxItem", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestDefine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestDefine::MyDTI CDataQuestDefine::DTI("CDataQuestDefine", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestCommand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestCommand::MyDTI CDataQuestCommand::DTI("CDataQuestCommand", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataQuestScheduleId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestScheduleId::MyDTI CDataQuestScheduleId::DTI("CDataQuestScheduleId", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestIdScheduleId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestIdScheduleId::MyDTI CDataQuestIdScheduleId::DTI("CDataQuestIdScheduleId", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestProcessNo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestProcessNo::MyDTI CDataQuestProcessNo::DTI("CDataQuestProcessNo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestProgressWork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestProgressWork::MyDTI CDataQuestProgressWork::DTI("CDataQuestProgressWork", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataQuestProgressInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestProgressInfo::MyDTI CDataQuestProgressInfo::DTI("CDataQuestProgressInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataQuestProcessState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestProcessState::MyDTI CDataQuestProcessState::DTI("CDataQuestProcessState", &::CPacketDataBase::DTI, 112ul, 0u, 0u);

inline CDataQuestTalkInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestTalkInfo::MyDTI CDataQuestTalkInfo::DTI("CDataQuestTalkInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestAnnounce::MyDTI CDataQuestAnnounce::DTI("CDataQuestAnnounce", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestLog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestLog::MyDTI CDataQuestLog::DTI("CDataQuestLog", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

inline CDataQuestFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestFlag::MyDTI CDataQuestFlag::DTI("CDataQuestFlag", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestLayoutFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestLayoutFlag::MyDTI CDataQuestLayoutFlag::DTI("CDataQuestLayoutFlag", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataExpiredQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataExpiredQuestList::MyDTI CDataExpiredQuestList::DTI("CDataExpiredQuestList", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestOrderConditionParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestOrderConditionParam::MyDTI CDataQuestOrderConditionParam::DTI("CDataQuestOrderConditionParam", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataQuestOrderCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestOrderCondition::MyDTI CDataQuestOrderCondition::DTI("CDataQuestOrderCondition", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataRewardBoxItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRewardBoxItem::MyDTI CDataRewardBoxItem::DTI("CDataRewardBoxItem", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataRewardBoxRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRewardBoxRecord::MyDTI CDataRewardBoxRecord::DTI("CDataRewardBoxRecord", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataCycleContentsRewardRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsRewardRecord::MyDTI CDataCycleContentsRewardRecord::DTI("CDataCycleContentsRewardRecord", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataRewardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRewardItem::MyDTI CDataRewardItem::DTI("CDataRewardItem", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataRewardItemDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRewardItemDetail::MyDTI CDataRewardItemDetail::DTI("CDataRewardItemDetail", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataRewardWalletPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRewardWalletPoint::MyDTI CDataRewardWalletPoint::DTI("CDataRewardWalletPoint", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataRewardJobValue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRewardJobValue::MyDTI CDataRewardJobValue::DTI("CDataRewardJobValue", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataDeliveryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDeliveryItem::MyDTI CDataDeliveryItem::DTI("CDataDeliveryItem", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataDeliveredItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDeliveredItem::MyDTI CDataDeliveredItem::DTI("CDataDeliveredItem", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataDeliveredItemRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDeliveredItemRecord::MyDTI CDataDeliveredItemRecord::DTI("CDataDeliveredItemRecord", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataQuestEnemyInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestEnemyInfo::MyDTI CDataQuestEnemyInfo::DTI("CDataQuestEnemyInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestSetInfo::MyDTI CDataQuestSetInfo::DTI("CDataQuestSetInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestLayoutFlagSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestLayoutFlagSetInfo::MyDTI CDataQuestLayoutFlagSetInfo::DTI("CDataQuestLayoutFlagSetInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestList::MyDTI CDataQuestList::DTI("CDataQuestList", &::CPacketDataBase::DTI, 432ul, 0u, 0u);

inline CDataLightQuestDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLightQuestDetail::MyDTI CDataLightQuestDetail::DTI("CDataLightQuestDetail", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataQuestContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestContents::MyDTI CDataQuestContents::DTI("CDataQuestContents", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataSetQuestDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetQuestDetail::MyDTI CDataSetQuestDetail::DTI("CDataSetQuestDetail", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataLightQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLightQuestList::MyDTI CDataLightQuestList::DTI("CDataLightQuestList", &::CPacketDataBase::DTI, 504ul, 0u, 0u);

inline CDataLightQuestClearList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLightQuestClearList::MyDTI CDataLightQuestClearList::DTI("CDataLightQuestClearList", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataSetQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetQuestList::MyDTI CDataSetQuestList::DTI("CDataSetQuestList", &::CPacketDataBase::DTI, 480ul, 0u, 0u);

inline CDataMainQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMainQuestList::MyDTI CDataMainQuestList::DTI("CDataMainQuestList", &::CPacketDataBase::DTI, 440ul, 0u, 0u);

inline CDataTutorialQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataTutorialQuestList::MyDTI CDataTutorialQuestList::DTI("CDataTutorialQuestList", &::CPacketDataBase::DTI, 448ul, 0u, 0u);

inline CDataLotQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLotQuestList::MyDTI CDataLotQuestList::DTI("CDataLotQuestList", &::CPacketDataBase::DTI, 472ul, 0u, 0u);

inline CDataTimeLimitedQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataTimeLimitedQuestList::MyDTI CDataTimeLimitedQuestList::DTI("CDataTimeLimitedQuestList", &::CPacketDataBase::DTI, 448ul, 0u, 0u);

inline CDataWorldManageQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataWorldManageQuestList::MyDTI CDataWorldManageQuestList::DTI("CDataWorldManageQuestList", &::CPacketDataBase::DTI, 448ul, 0u, 0u);

inline CDataTimeGainQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataTimeGainQuestList::MyDTI CDataTimeGainQuestList::DTI("CDataTimeGainQuestList", &::CPacketDataBase::DTI, 488ul, 0u, 0u);

inline CDataQuestListDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestListDetail::MyDTI CDataQuestListDetail::DTI("CDataQuestListDetail", &::CPacketDataBase::DTI, 112ul, 0u, 0u);

inline CDataPriorityQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPriorityQuest::MyDTI CDataPriorityQuest::DTI("CDataPriorityQuest", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataPriorityQuestSetting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPriorityQuestSetting::MyDTI CDataPriorityQuestSetting::DTI("CDataPriorityQuestSetting", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataSetQuestHintPrice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetQuestHintPrice::MyDTI CDataSetQuestHintPrice::DTI("CDataSetQuestHintPrice", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestOrderList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestOrderList::MyDTI CDataQuestOrderList::DTI("CDataQuestOrderList", &::CPacketDataBase::DTI, 408ul, 0u, 0u);

inline CDataLightQuestOrderList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLightQuestOrderList::MyDTI CDataLightQuestOrderList::DTI("CDataLightQuestOrderList", &::CPacketDataBase::DTI, 448ul, 0u, 0u);

inline CDataSetQuestOrderList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetQuestOrderList::MyDTI CDataSetQuestOrderList::DTI("CDataSetQuestOrderList", &::CPacketDataBase::DTI, 464ul, 0u, 0u);

inline CDataMainQuestOrderList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMainQuestOrderList::MyDTI CDataMainQuestOrderList::DTI("CDataMainQuestOrderList", &::CPacketDataBase::DTI, 416ul, 0u, 0u);

inline CDataTutorialQuestOrderList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataTutorialQuestOrderList::MyDTI CDataTutorialQuestOrderList::DTI("CDataTutorialQuestOrderList", &::CPacketDataBase::DTI, 424ul, 0u, 0u);

inline CDataLotQuestOrderList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLotQuestOrderList::MyDTI CDataLotQuestOrderList::DTI("CDataLotQuestOrderList", &::CPacketDataBase::DTI, 424ul, 0u, 0u);

inline CDataTimeLimitedQuestOrderList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataTimeLimitedQuestOrderList::MyDTI CDataTimeLimitedQuestOrderList::DTI("CDataTimeLimitedQuestOrderList", &::CPacketDataBase::DTI, 416ul, 0u, 0u);

inline CDataWorldManageQuestOrderList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataWorldManageQuestOrderList::MyDTI CDataWorldManageQuestOrderList::DTI("CDataWorldManageQuestOrderList", &::CPacketDataBase::DTI, 424ul, 0u, 0u);

inline CDataQuestRandomRewardRank::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestRandomRewardRank::MyDTI CDataQuestRandomRewardRank::DTI("CDataQuestRandomRewardRank", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestRandomRewardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestRandomRewardItem::MyDTI CDataQuestRandomRewardItem::DTI("CDataQuestRandomRewardItem", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataQuestSwitchReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestSwitchReward::MyDTI CDataQuestSwitchReward::DTI("CDataQuestSwitchReward", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataQuestSwitchRewardBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestSwitchRewardBase::MyDTI CDataQuestSwitchRewardBase::DTI("CDataQuestSwitchRewardBase", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataQuestPointDetailRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestPointDetailRecord::MyDTI CDataQuestPointDetailRecord::DTI("CDataQuestPointDetailRecord", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestPointDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestPointDetail::MyDTI CDataQuestPointDetail::DTI("CDataQuestPointDetail", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

inline CDataQuestContentsSituationInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestContentsSituationInfo::MyDTI CDataQuestContentsSituationInfo::DTI("CDataQuestContentsSituationInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestContentsSituationInfoDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestContentsSituationInfoDetail::MyDTI CDataQuestContentsSituationInfoDetail::DTI("CDataQuestContentsSituationInfoDetail", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

inline CDataAreaBonus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAreaBonus::MyDTI CDataAreaBonus::DTI("CDataAreaBonus", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataContentsPlayStartData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContentsPlayStartData::MyDTI CDataContentsPlayStartData::DTI("CDataContentsPlayStartData", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

inline CDataTimeGainQuestPlayStartData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataTimeGainQuestPlayStartData::MyDTI CDataTimeGainQuestPlayStartData::DTI("CDataTimeGainQuestPlayStartData", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

inline CDataPointRewardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPointRewardItem::MyDTI CDataPointRewardItem::DTI("CDataPointRewardItem", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataQuestPointRewardRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestPointRewardRecord::MyDTI CDataQuestPointRewardRecord::DTI("CDataQuestPointRewardRecord", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataQuestPointRewardBorder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestPointRewardBorder::MyDTI CDataQuestPointRewardBorder::DTI("CDataQuestPointRewardBorder", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataQuestPointReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestPointReward::MyDTI CDataQuestPointReward::DTI("CDataQuestPointReward", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataKeyValue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataKeyValue::MyDTI CDataKeyValue::DTI("CDataKeyValue", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataContentsPointBonus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContentsPointBonus::MyDTI CDataContentsPointBonus::DTI("CDataContentsPointBonus", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataRewardAbility::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRewardAbility::MyDTI CDataRewardAbility::DTI("CDataRewardAbility", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataBorderRewardRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataBorderRewardRecord::MyDTI CDataBorderRewardRecord::DTI("CDataBorderRewardRecord", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

inline CDataBorderReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataBorderReward::MyDTI CDataBorderReward::DTI("CDataBorderReward", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataRankingRewardRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRankingRewardRecord::MyDTI CDataRankingRewardRecord::DTI("CDataRankingRewardRecord", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

inline CDataRankingReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRankingReward::MyDTI CDataRankingReward::DTI("CDataRankingReward", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataQuestKeyItemPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestKeyItemPoint::MyDTI CDataQuestKeyItemPoint::DTI("CDataQuestKeyItemPoint", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataQuestKeyItemPointRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestKeyItemPointRecord::MyDTI CDataQuestKeyItemPointRecord::DTI("CDataQuestKeyItemPointRecord", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataPartyQuestProgressInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartyQuestProgressInfo::MyDTI CDataPartyQuestProgressInfo::DTI("CDataPartyQuestProgressInfo", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

inline CDataMainQuestCompleteInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMainQuestCompleteInfo::MyDTI CDataMainQuestCompleteInfo::DTI("CDataMainQuestCompleteInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataAreaInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAreaInfoList::MyDTI CDataAreaInfoList::DTI("CDataAreaInfoList", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataSetQuestInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetQuestInfoList::MyDTI CDataSetQuestInfoList::DTI("CDataSetQuestInfoList", &::CPacketDataBase::DTI, 192ul, 0u, 0u);

inline CDataRecommendedQuestInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRecommendedQuestInfoList::MyDTI CDataRecommendedQuestInfoList::DTI("CDataRecommendedQuestInfoList", &::CPacketDataBase::DTI, 208ul, 0u, 0u);

inline CDataSetQuestOpenDate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetQuestOpenDate::MyDTI CDataSetQuestOpenDate::DTI("CDataSetQuestOpenDate", &::CPacketDataBase::DTI, 216ul, 0u, 0u);

inline CDataCycleContentsReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsReward::MyDTI CDataCycleContentsReward::DTI("CDataCycleContentsReward", &::CPacketDataBase::DTI, 112ul, 0u, 0u);

inline CDataCycleContentsExtraReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsExtraReward::MyDTI CDataCycleContentsExtraReward::DTI("CDataCycleContentsExtraReward", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataCycleContentsRank::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsRank::MyDTI CDataCycleContentsRank::DTI("CDataCycleContentsRank", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataCycleContentsNewsDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsNewsDetail::MyDTI CDataCycleContentsNewsDetail::DTI("CDataCycleContentsNewsDetail", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCycleContentsNews::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsNews::MyDTI CDataCycleContentsNews::DTI("CDataCycleContentsNews", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

inline CDataPenaltyRatio::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPenaltyRatio::MyDTI CDataPenaltyRatio::DTI("CDataPenaltyRatio", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataCycleContentsPenalty::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsPenalty::MyDTI CDataCycleContentsPenalty::DTI("CDataCycleContentsPenalty", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataCycleContentsStateList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsStateList::MyDTI CDataCycleContentsStateList::DTI("CDataCycleContentsStateList", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCycleContentsNoticeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsNoticeData::MyDTI CDataCycleContentsNoticeData::DTI("CDataCycleContentsNoticeData", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

inline CDataFortDefenseNoticeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataFortDefenseNoticeData::MyDTI CDataFortDefenseNoticeData::DTI("CDataFortDefenseNoticeData", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataCycleContentsPlayStartData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsPlayStartData::MyDTI CDataCycleContentsPlayStartData::DTI("CDataCycleContentsPlayStartData", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

inline CDataFortDefensePlayStartData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataFortDefensePlayStartData::MyDTI CDataFortDefensePlayStartData::DTI("CDataFortDefensePlayStartData", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

inline CDataPawnDungeonNoticeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnDungeonNoticeData::MyDTI CDataPawnDungeonNoticeData::DTI("CDataPawnDungeonNoticeData", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataPawnDungeonPlayStartData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnDungeonPlayStartData::MyDTI CDataPawnDungeonPlayStartData::DTI("CDataPawnDungeonPlayStartData", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

inline CDataRaidBossNoticeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRaidBossNoticeData::MyDTI CDataRaidBossNoticeData::DTI("CDataRaidBossNoticeData", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

inline CDataClearTimePointBonus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClearTimePointBonus::MyDTI CDataClearTimePointBonus::DTI("CDataClearTimePointBonus", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataRaidBossEnemyParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRaidBossEnemyParam::MyDTI CDataRaidBossEnemyParam::DTI("CDataRaidBossEnemyParam", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataHasRegionBreakReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataHasRegionBreakReward::MyDTI CDataHasRegionBreakReward::DTI("CDataHasRegionBreakReward", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataRaidBossPlayStartData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRaidBossPlayStartData::MyDTI CDataRaidBossPlayStartData::DTI("CDataRaidBossPlayStartData", &::CPacketDataBase::DTI, 248ul, 0u, 0u);

inline CDataCycleContentsPlayEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsPlayEnd::MyDTI CDataCycleContentsPlayEnd::DTI("CDataCycleContentsPlayEnd", &::CPacketDataBase::DTI, 280ul, 0u, 0u);

inline CDataCycleContentsRankingRecord::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCycleContentsRankingRecord::MyDTI CDataCycleContentsRankingRecord::DTI("CDataCycleContentsRankingRecord", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataPawnDungeonReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnDungeonReward::MyDTI CDataPawnDungeonReward::DTI("CDataPawnDungeonReward", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataOrderConditionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOrderConditionInfo::MyDTI CDataOrderConditionInfo::DTI("CDataOrderConditionInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataContentsPlayEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContentsPlayEnd::MyDTI CDataContentsPlayEnd::DTI("CDataContentsPlayEnd", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataEndContentsGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEndContentsGroup::MyDTI CDataEndContentsGroup::DTI("CDataEndContentsGroup", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataQuestPhaseEventParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestPhaseEventParam::MyDTI CDataQuestPhaseEventParam::DTI("CDataQuestPhaseEventParam", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataQuestPhaseEvent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestPhaseEvent::MyDTI CDataQuestPhaseEvent::DTI("CDataQuestPhaseEvent", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataQuestPartyBonusInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestPartyBonusInfo::MyDTI CDataQuestPartyBonusInfo::DTI("CDataQuestPartyBonusInfo", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataClanQuestParamList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanQuestParamList::MyDTI CDataClanQuestParamList::DTI("CDataClanQuestParamList", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

