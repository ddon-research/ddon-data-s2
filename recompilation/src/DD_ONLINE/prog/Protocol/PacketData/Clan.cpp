// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Clan.h"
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

const MtDTI& CDataAreaClanParam::getDTI() const {
    return CDataAreaClanParam::DTI;
}

MtObject* CDataAreaClanParam::MyDTI::newInstance() const {
    return new (16u) CDataAreaClanParam;
}

const MtDTI& CDataBattleResultInfo::getDTI() const {
    return CDataBattleResultInfo::DTI;
}

void CDataBattleResultInfo::operator delete(void* p_addr) {
    CDataBattleResultInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataBattleResultInfo::MyDTI::newInstance() const {
    return new (16u) CDataBattleResultInfo;
}

const MtDTI& CDataClanConciergeInfo::getDTI() const {
    return CDataClanConciergeInfo::DTI;
}

void CDataClanConciergeInfo::operator delete(void* p_addr) {
    CDataClanConciergeInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanConciergeInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanConciergeInfo;
}

const MtDTI& CDataClanConciergeNpc::getDTI() const {
    return CDataClanConciergeNpc::DTI;
}

void* CDataClanConciergeNpc::operator new(size_t sz, u32 align) {
    return CDataClanConciergeNpc::getAllocator()->memAlloc(sz, align, CDataClanConciergeNpc::DTI.getID());
}

void CDataClanConciergeNpc::operator delete(void* p_addr) {
    CDataClanConciergeNpc::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanConciergeNpc::MyDTI::newInstance() const {
    return new (16u) CDataClanConciergeNpc;
}

const MtDTI& CDataClanCreateCondition::getDTI() const {
    return CDataClanCreateCondition::DTI;
}

MtObject* CDataClanCreateCondition::MyDTI::newInstance() const {
    return new (16u) CDataClanCreateCondition;
}

const MtDTI& CDataClanDungeonInfo::getDTI() const {
    return CDataClanDungeonInfo::DTI;
}

void CDataClanDungeonInfo::operator delete(void* p_addr) {
    CDataClanDungeonInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanDungeonInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanDungeonInfo;
}

const MtDTI& CDataClanEmblemInfo::getDTI() const {
    return CDataClanEmblemInfo::DTI;
}

MtObject* CDataClanEmblemInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanEmblemInfo;
}

const MtDTI& CDataClanFunctionInfo::getDTI() const {
    return CDataClanFunctionInfo::DTI;
}

void CDataClanFunctionInfo::operator delete(void* p_addr) {
    CDataClanFunctionInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanFunctionInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanFunctionInfo;
}

const MtDTI& CDataClanHistoryElement::getDTI() const {
    return CDataClanHistoryElement::DTI;
}

void* CDataClanHistoryElement::operator new(size_t sz, u32 align) {
    return CDataClanHistoryElement::getAllocator()->memAlloc(sz, align, CDataClanHistoryElement::DTI.getID());
}

void CDataClanHistoryElement::operator delete(void* p_addr) {
    CDataClanHistoryElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanHistoryElement::MyDTI::newInstance() const {
    return new (16u) CDataClanHistoryElement;
}

const MtDTI& CDataClanJoinRequest::getDTI() const {
    return CDataClanJoinRequest::DTI;
}

void* CDataClanJoinRequest::operator new(size_t sz, u32 align) {
    return CDataClanJoinRequest::getAllocator()->memAlloc(sz, align, CDataClanJoinRequest::DTI.getID());
}

void CDataClanJoinRequest::operator delete(void* p_addr) {
    CDataClanJoinRequest::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanJoinRequest::MyDTI::newInstance() const {
    return new (16u) CDataClanJoinRequest;
}

void* CDataClanMemberInfo::operator new(size_t sz, u32 align) {
    return CDataClanMemberInfo::getAllocator()->memAlloc(sz, align, CDataClanMemberInfo::DTI.getID());
}

void CDataClanMemberInfo::operator delete(void* p_addr) {
    CDataClanMemberInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanMemberInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanMemberInfo;
}

const MtDTI& CDataClanMissionTask::getDTI() const {
    return CDataClanMissionTask::DTI;
}

MtObject* CDataClanMissionTask::MyDTI::newInstance() const {
    return new (16u) CDataClanMissionTask;
}

const MtDTI& CDataClanNoticePackage::getDTI() const {
    return CDataClanNoticePackage::DTI;
}

MtObject* CDataClanNoticePackage::MyDTI::newInstance() const {
    return new (16u) CDataClanNoticePackage;
}

void CDataClanParam::operator delete(void* p_addr) {
    CDataClanParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanParam::MyDTI::newInstance() const {
    return new (16u) CDataClanParam;
}

const MtDTI& CDataClanPartnerPawnInfo::getDTI() const {
    return CDataClanPartnerPawnInfo::DTI;
}

void CDataClanPartnerPawnInfo::operator delete(void* p_addr) {
    CDataClanPartnerPawnInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanPartnerPawnInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanPartnerPawnInfo;
}

const MtDTI& CDataClanPersonalReward::getDTI() const {
    return CDataClanPersonalReward::DTI;
}

__attribute__((weak)) MtObject* CDataClanPersonalReward::MyDTI::newInstance() const {
    DDON_STUB("CDataClanPersonalReward::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& CDataClanPoint::getDTI() const {
    return CDataClanPoint::DTI;
}

MtObject* CDataClanPoint::MyDTI::newInstance() const {
    return new (16u) CDataClanPoint;
}

const MtDTI& CDataClanRewardItem::getDTI() const {
    return CDataClanRewardItem::DTI;
}

MtObject* CDataClanRewardItem::MyDTI::newInstance() const {
    return new (16u) CDataClanRewardItem;
}

const MtDTI& CDataClanScoutEntryInviteInfo::getDTI() const {
    return CDataClanScoutEntryInviteInfo::DTI;
}

void* CDataClanScoutEntryInviteInfo::operator new(size_t sz, u32 align) {
    return CDataClanScoutEntryInviteInfo::getAllocator()->memAlloc(sz, align, CDataClanScoutEntryInviteInfo::DTI.getID());
}

void CDataClanScoutEntryInviteInfo::operator delete(void* p_addr) {
    CDataClanScoutEntryInviteInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanScoutEntryInviteInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanScoutEntryInviteInfo;
}

const MtDTI& CDataClanScoutEntryParam::getDTI() const {
    return CDataClanScoutEntryParam::DTI;
}

void CDataClanScoutEntryParam::operator delete(void* p_addr) {
    CDataClanScoutEntryParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanScoutEntryParam::MyDTI::newInstance() const {
    return new (16u) CDataClanScoutEntryParam;
}

const MtDTI& CDataClanScoutEntrySearchResult::getDTI() const {
    return CDataClanScoutEntrySearchResult::DTI;
}

void* CDataClanScoutEntrySearchResult::operator new(size_t sz, u32 align) {
    return CDataClanScoutEntrySearchResult::getAllocator()->memAlloc(sz, align, CDataClanScoutEntrySearchResult::DTI.getID());
}

void CDataClanScoutEntrySearchResult::operator delete(void* p_addr) {
    CDataClanScoutEntrySearchResult::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanScoutEntrySearchResult::MyDTI::newInstance() const {
    return new (16u) CDataClanScoutEntrySearchResult;
}

const MtDTI& CDataClanSearchParam::getDTI() const {
    return CDataClanSearchParam::DTI;
}

void CDataClanSearchParam::operator delete(void* p_addr) {
    CDataClanSearchParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanSearchParam::MyDTI::newInstance() const {
    return new (16u) CDataClanSearchParam;
}

const MtDTI& CDataClanSearchResult::getDTI() const {
    return CDataClanSearchResult::DTI;
}

void* CDataClanSearchResult::operator new(size_t sz, u32 align) {
    return CDataClanSearchResult::getAllocator()->memAlloc(sz, align, CDataClanSearchResult::DTI.getID());
}

void CDataClanSearchResult::operator delete(void* p_addr) {
    CDataClanSearchResult::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanSearchResult::MyDTI::newInstance() const {
    return new (16u) CDataClanSearchResult;
}

void CDataClanServerParam::operator delete(void* p_addr) {
    CDataClanServerParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanServerParam::MyDTI::newInstance() const {
    return new (16u) CDataClanServerParam;
}

const MtDTI& CDataClanShopBuffInfo::getDTI() const {
    return CDataClanShopBuffInfo::DTI;
}

void* CDataClanShopBuffInfo::operator new(size_t sz, u32 align) {
    return CDataClanShopBuffInfo::getAllocator()->memAlloc(sz, align, CDataClanShopBuffInfo::DTI.getID());
}

void CDataClanShopBuffInfo::operator delete(void* p_addr) {
    CDataClanShopBuffInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanShopBuffInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanShopBuffInfo;
}

const MtDTI& CDataClanShopBuffItem::getDTI() const {
    return CDataClanShopBuffItem::DTI;
}

void* CDataClanShopBuffItem::operator new(size_t sz, u32 align) {
    return CDataClanShopBuffItem::getAllocator()->memAlloc(sz, align, CDataClanShopBuffItem::DTI.getID());
}

void CDataClanShopBuffItem::operator delete(void* p_addr) {
    CDataClanShopBuffItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanShopBuffItem::MyDTI::newInstance() const {
    return new (16u) CDataClanShopBuffItem;
}

const MtDTI& CDataClanShopConciergeItem::getDTI() const {
    return CDataClanShopConciergeItem::DTI;
}

void* CDataClanShopConciergeItem::operator new(size_t sz, u32 align) {
    return CDataClanShopConciergeItem::getAllocator()->memAlloc(sz, align, CDataClanShopConciergeItem::DTI.getID());
}

void CDataClanShopConciergeItem::operator delete(void* p_addr) {
    CDataClanShopConciergeItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanShopConciergeItem::MyDTI::newInstance() const {
    return new (16u) CDataClanShopConciergeItem;
}

const MtDTI& CDataClanShopFunctionInfo::getDTI() const {
    return CDataClanShopFunctionInfo::DTI;
}

void* CDataClanShopFunctionInfo::operator new(size_t sz, u32 align) {
    return CDataClanShopFunctionInfo::getAllocator()->memAlloc(sz, align, CDataClanShopFunctionInfo::DTI.getID());
}

void CDataClanShopFunctionInfo::operator delete(void* p_addr) {
    CDataClanShopFunctionInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanShopFunctionInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanShopFunctionInfo;
}

const MtDTI& CDataClanShopFunctionItem::getDTI() const {
    return CDataClanShopFunctionItem::DTI;
}

void* CDataClanShopFunctionItem::operator new(size_t sz, u32 align) {
    return CDataClanShopFunctionItem::getAllocator()->memAlloc(sz, align, CDataClanShopFunctionItem::DTI.getID());
}

void CDataClanShopFunctionItem::operator delete(void* p_addr) {
    CDataClanShopFunctionItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanShopFunctionItem::MyDTI::newInstance() const {
    return new (16u) CDataClanShopFunctionItem;
}

const MtDTI& CDataClanShopInfo::getDTI() const {
    return CDataClanShopInfo::DTI;
}

void CDataClanShopInfo::operator delete(void* p_addr) {
    CDataClanShopInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanShopInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanShopInfo;
}

const MtDTI& CDataClanShopLineupName::getDTI() const {
    return CDataClanShopLineupName::DTI;
}

void* CDataClanShopLineupName::operator new(size_t sz, u32 align) {
    return CDataClanShopLineupName::getAllocator()->memAlloc(sz, align, CDataClanShopLineupName::DTI.getID());
}

void CDataClanShopLineupName::operator delete(void* p_addr) {
    CDataClanShopLineupName::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanShopLineupName::MyDTI::newInstance() const {
    return new (16u) CDataClanShopLineupName;
}

void CDataClanUserParam::operator delete(void* p_addr) {
    CDataClanUserParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanUserParam::MyDTI::newInstance() const {
    return new (16u) CDataClanUserParam;
}

const MtDTI& CDataClanValueInfo::getDTI() const {
    return CDataClanValueInfo::DTI;
}

void* CDataClanValueInfo::operator new(size_t sz, u32 align) {
    return CDataClanValueInfo::getAllocator()->memAlloc(sz, align, CDataClanValueInfo::DTI.getID());
}

void CDataClanValueInfo::operator delete(void* p_addr) {
    CDataClanValueInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataClanValueInfo::MyDTI::newInstance() const {
    return new (16u) CDataClanValueInfo;
}

const MtDTI& CDataDBClanPoint::getDTI() const {
    return CDataDBClanPoint::DTI;
}

MtObject* CDataDBClanPoint::MyDTI::newInstance() const {
    return new (16u) CDataDBClanPoint;
}

const MtDTI& CDataPawnExpeditionClanSallySpotInfo::getDTI() const {
    return CDataPawnExpeditionClanSallySpotInfo::DTI;
}

void* CDataPawnExpeditionClanSallySpotInfo::operator new(size_t sz, u32 align) {
    return CDataPawnExpeditionClanSallySpotInfo::getAllocator()->memAlloc(sz, align, CDataPawnExpeditionClanSallySpotInfo::DTI.getID());
}

void CDataPawnExpeditionClanSallySpotInfo::operator delete(void* p_addr) {
    CDataPawnExpeditionClanSallySpotInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataPawnExpeditionClanSallySpotInfo::MyDTI::newInstance() const {
    return new (16u) CDataPawnExpeditionClanSallySpotInfo;
}

const MtDTI& CDataPawnExpeditionInformation::getDTI() const {
    return CDataPawnExpeditionInformation::DTI;
}

void CDataPawnExpeditionInformation::operator delete(void* p_addr) {
    CDataPawnExpeditionInformation::getAllocator()->memFree(p_addr);
}

MtObject* CDataPawnExpeditionInformation::MyDTI::newInstance() const {
    return new (16u) CDataPawnExpeditionInformation;
}

inline CDataClanRewardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanRewardItem::MyDTI CDataClanRewardItem::DTI("CDataClanRewardItem", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataClanPersonalReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanPersonalReward::MyDTI CDataClanPersonalReward::DTI("CDataClanPersonalReward", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataClanCreateCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanCreateCondition::MyDTI CDataClanCreateCondition::DTI("CDataClanCreateCondition", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataClanMemberInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanMemberInfo::MyDTI CDataClanMemberInfo::DTI("CDataClanMemberInfo", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

inline CDataClanUserParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanUserParam::MyDTI CDataClanUserParam::DTI("CDataClanUserParam", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

inline CDataClanServerParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanServerParam::MyDTI CDataClanServerParam::DTI("CDataClanServerParam", &::CPacketDataBase::DTI, 184ul, 0u, 0u);

inline CDataClanParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanParam::MyDTI CDataClanParam::DTI("CDataClanParam", &::CPacketDataBase::DTI, 264ul, 0u, 0u);

inline CDataClanSearchParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanSearchParam::MyDTI CDataClanSearchParam::DTI("CDataClanSearchParam", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataClanSearchResult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanSearchResult::MyDTI CDataClanSearchResult::DTI("CDataClanSearchResult", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

inline CDataClanJoinRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanJoinRequest::MyDTI CDataClanJoinRequest::DTI("CDataClanJoinRequest", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataClanScoutEntryParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanScoutEntryParam::MyDTI CDataClanScoutEntryParam::DTI("CDataClanScoutEntryParam", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataClanScoutEntrySearchResult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanScoutEntrySearchResult::MyDTI CDataClanScoutEntrySearchResult::DTI("CDataClanScoutEntrySearchResult", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataClanScoutEntryInviteInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanScoutEntryInviteInfo::MyDTI CDataClanScoutEntryInviteInfo::DTI("CDataClanScoutEntryInviteInfo", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataClanMissionTask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanMissionTask::MyDTI CDataClanMissionTask::DTI("CDataClanMissionTask", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataClanPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanPoint::MyDTI CDataClanPoint::DTI("CDataClanPoint", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataDBClanPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDBClanPoint::MyDTI CDataDBClanPoint::DTI("CDataDBClanPoint", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataAreaClanParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAreaClanParam::MyDTI CDataAreaClanParam::DTI("CDataAreaClanParam", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataClanFunctionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanFunctionInfo::MyDTI CDataClanFunctionInfo::DTI("CDataClanFunctionInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataClanDungeonInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanDungeonInfo::MyDTI CDataClanDungeonInfo::DTI("CDataClanDungeonInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataClanEmblemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanEmblemInfo::MyDTI CDataClanEmblemInfo::DTI("CDataClanEmblemInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataClanConciergeNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanConciergeNpc::MyDTI CDataClanConciergeNpc::DTI("CDataClanConciergeNpc", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataClanConciergeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanConciergeInfo::MyDTI CDataClanConciergeInfo::DTI("CDataClanConciergeInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataClanPartnerPawnInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanPartnerPawnInfo::MyDTI CDataClanPartnerPawnInfo::DTI("CDataClanPartnerPawnInfo", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

inline CDataClanHistoryElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanHistoryElement::MyDTI CDataClanHistoryElement::DTI("CDataClanHistoryElement", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

inline CDataBattleResultInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataBattleResultInfo::MyDTI CDataBattleResultInfo::DTI("CDataBattleResultInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataClanShopInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanShopInfo::MyDTI CDataClanShopInfo::DTI("CDataClanShopInfo", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataClanShopFunctionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanShopFunctionInfo::MyDTI CDataClanShopFunctionInfo::DTI("CDataClanShopFunctionInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataClanShopFunctionItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanShopFunctionItem::MyDTI CDataClanShopFunctionItem::DTI("CDataClanShopFunctionItem", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

inline CDataClanShopBuffInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanShopBuffInfo::MyDTI CDataClanShopBuffInfo::DTI("CDataClanShopBuffInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataClanShopBuffItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanShopBuffItem::MyDTI CDataClanShopBuffItem::DTI("CDataClanShopBuffItem", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

inline CDataClanShopConciergeItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanShopConciergeItem::MyDTI CDataClanShopConciergeItem::DTI("CDataClanShopConciergeItem", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataPawnExpeditionInformation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnExpeditionInformation::MyDTI CDataPawnExpeditionInformation::DTI("CDataPawnExpeditionInformation", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataClanValueInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanValueInfo::MyDTI CDataClanValueInfo::DTI("CDataClanValueInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataPawnExpeditionClanSallySpotInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnExpeditionClanSallySpotInfo::MyDTI CDataPawnExpeditionClanSallySpotInfo::DTI("CDataPawnExpeditionClanSallySpotInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataClanShopLineupName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanShopLineupName::MyDTI CDataClanShopLineupName::DTI("CDataClanShopLineupName", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataClanNoticePackage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClanNoticePackage::MyDTI CDataClanNoticePackage::DTI("CDataClanNoticePackage", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

