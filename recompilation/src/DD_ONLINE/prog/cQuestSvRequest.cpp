// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cQuestSvRequest.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/PacketData/Quest.h"
#include "cActiveQuestManager.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cQuestResourceLoadManager.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cQuestSvReqCancelActiveQuest::getDTI() const {
    return cQuestSvReqCancelActiveQuest::DTI;
}

u32 cQuestSvReqCancelActiveQuest::getComId() const {
    return 141;
}

bool cQuestSvReqCancelActiveQuest::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->sendCancelActiveQuest(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqCancelActiveQuest::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

MtObject* cQuestSvReqCancelActiveQuest::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqCancelActiveQuest;
}

const MtDTI& cQuestSvReqCheckQuestDistribution::getDTI() const {
    return cQuestSvReqCheckQuestDistribution::DTI;
}

u32 cQuestSvReqCheckQuestDistribution::getComId() const {
    return 161;
}

bool cQuestSvReqCheckQuestDistribution::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->checkQuestDistribution(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqCheckQuestDistribution::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

__attribute__((weak)) MtObject* cQuestSvReqCheckQuestDistribution::MyDTI::newInstance() const {
    DDON_STUB("cQuestSvReqCheckQuestDistribution::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cQuestSvReqCycleContentsPlayEnd::getDTI() const {
    return cQuestSvReqCycleContentsPlayEnd::DTI;
}

u32 cQuestSvReqCycleContentsPlayEnd::getComId() const {
    return 199;
}

bool cQuestSvReqCycleContentsPlayEnd::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->cycleContentsPlayEnd();
}

MtObject* cQuestSvReqCycleContentsPlayEnd::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqCycleContentsPlayEnd;
}

const MtDTI& cQuestSvReqDebugMainQuestJump::getDTI() const {
    return cQuestSvReqDebugMainQuestJump::DTI;
}

u32 cQuestSvReqDebugMainQuestJump::getComId() const {
    return 146;
}

bool cQuestSvReqDebugMainQuestJump::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->debugMainQuestJump(mQuestId);
}

__attribute__((weak)) MtObject* cQuestSvReqDebugMainQuestJump::MyDTI::newInstance() const {
    DDON_STUB("cQuestSvReqDebugMainQuestJump::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cQuestSvReqDebugQuestForceProgress::getDTI() const {
    return cQuestSvReqDebugQuestForceProgress::DTI;
}

u32 cQuestSvReqDebugQuestForceProgress::getComId() const {
    return 145;
}

bool cQuestSvReqDebugQuestForceProgress::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->debugQuestForceProgress(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int(), *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 56));
}

bool cQuestSvReqDebugQuestForceProgress::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

__attribute__((weak)) MtObject* cQuestSvReqDebugQuestForceProgress::MyDTI::newInstance() const {
    DDON_STUB("cQuestSvReqDebugQuestForceProgress::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cQuestSvReqDebugQuestReset::getDTI() const {
    return cQuestSvReqDebugQuestReset::DTI;
}

u32 cQuestSvReqDebugQuestReset::getComId() const {
    return 147;
}

bool cQuestSvReqDebugQuestReset::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->debugQuestReset(mQuestId);
}

__attribute__((weak)) MtObject* cQuestSvReqDebugQuestReset::MyDTI::newInstance() const {
    DDON_STUB("cQuestSvReqDebugQuestReset::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cQuestSvReqDebugQuestResetAll::getDTI() const {
    return cQuestSvReqDebugQuestResetAll::DTI;
}

u32 cQuestSvReqDebugQuestResetAll::getComId() const {
    return 148;
}

bool cQuestSvReqDebugQuestResetAll::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->debugQuestResetAll(*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 40));
}

MtObject* cQuestSvReqDebugQuestResetAll::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqDebugQuestResetAll;
}

const MtDTI& cQuestSvReqDecideDeliveryItem::getDTI() const {
    return cQuestSvReqDecideDeliveryItem::DTI;
}

u32 cQuestSvReqDecideDeliveryItem::getComId() const {
    return 159;
}

bool cQuestSvReqDecideDeliveryItem::serverRequest() const {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
    if ((pTask != nullptr) && (pTask->getRequestDeliverProcessNo(sTalkManager::getInstance()->getNpcCtrl()) != 0)) {
        u32 processNo = pTask->getRequestDeliverProcessNo(sTalkManager::getInstance()->getNpcCtrl());
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        return t0->decideDeliveryItem(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int(), static_cast<unsigned short>(processNo));
    }
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->decideDeliveryItem(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int(), static_cast<u16>(0));
}

bool cQuestSvReqDecideDeliveryItem::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

MtObject* cQuestSvReqDecideDeliveryItem::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqDecideDeliveryItem;
}

const MtDTI& cQuestSvReqEndContentsPlayEnd::getDTI() const {
    return cQuestSvReqEndContentsPlayEnd::DTI;
}

u32 cQuestSvReqEndContentsPlayEnd::getComId() const {
    return 47;
}

bool cQuestSvReqEndContentsPlayEnd::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->endPlay();
}

MtObject* cQuestSvReqEndContentsPlayEnd::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqEndContentsPlayEnd;
}

const MtDTI& cQuestSvReqEndDistributionQuestCancel::getDTI() const {
    return cQuestSvReqEndDistributionQuestCancel::DTI;
}

u32 cQuestSvReqEndDistributionQuestCancel::getComId() const {
    return 142;
}

bool cQuestSvReqEndDistributionQuestCancel::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->endDistributionQuestCancel();
}

MtObject* cQuestSvReqEndDistributionQuestCancel::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqEndDistributionQuestCancel;
}

const MtDTI& cQuestSvReqGetActiveQuest::getDTI() const {
    return cQuestSvReqGetActiveQuest::DTI;
}

u32 cQuestSvReqGetActiveQuest::getComId() const {
    return 139;
}

bool cQuestSvReqGetActiveQuest::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendGetActiveQuest();
}

MtObject* cQuestSvReqGetActiveQuest::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetActiveQuest;
}

const MtDTI& cQuestSvReqGetAreaBonusList::getDTI() const {
    return cQuestSvReqGetAreaBonusList::DTI;
}

u32 cQuestSvReqGetAreaBonusList::getComId() const {
    return 51;
}

bool cQuestSvReqGetAreaBonusList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaBonusList();
}

MtObject* cQuestSvReqGetAreaBonusList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetAreaBonusList;
}

const MtDTI& cQuestSvReqGetAreaInfoList::getDTI() const {
    return cQuestSvReqGetAreaInfoList::DTI;
}

u32 cQuestSvReqGetAreaInfoList::getComId() const {
    return 50;
}

bool cQuestSvReqGetAreaInfoList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaInfoList();
}

MtObject* cQuestSvReqGetAreaInfoList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetAreaInfoList;
}

const MtDTI& cQuestSvReqGetAreaMasterInfo::getDTI() const {
    return cQuestSvReqGetAreaMasterInfo::DTI;
}

u32 cQuestSvReqGetAreaMasterInfo::getComId() const {
    return 364;
}

bool cQuestSvReqGetAreaMasterInfo::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfo(mAreaNo);
}

MtObject* cQuestSvReqGetAreaMasterInfo::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetAreaMasterInfo;
}

const MtDTI& cQuestSvReqGetAreaQuestInfoList::getDTI() const {
    return cQuestSvReqGetAreaQuestInfoList::DTI;
}

u32 cQuestSvReqGetAreaQuestInfoList::getComId() const {
    return 371;
}

bool cQuestSvReqGetAreaQuestInfoList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaQuestInfoList(mAreaNo);
}

MtObject* cQuestSvReqGetAreaQuestInfoList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetAreaQuestInfoList;
}

const MtDTI& cQuestSvReqGetClanQuestList::getDTI() const {
    return cQuestSvReqGetClanQuestList::DTI;
}

u32 cQuestSvReqGetClanQuestList::getComId() const {
    return 124;
}

bool cQuestSvReqGetClanQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanQuestList(mBoardId);
}

MtObject* cQuestSvReqGetClanQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetClanQuestList;
}

const MtDTI& cQuestSvReqGetCycleContentsBorderRewardList::getDTI() const {
    return cQuestSvReqGetCycleContentsBorderRewardList::DTI;
}

u32 cQuestSvReqGetCycleContentsBorderRewardList::getComId() const {
    return 166;
}

bool cQuestSvReqGetCycleContentsBorderRewardList::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->getCycleContentsBorderRewardList(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqGetCycleContentsBorderRewardList::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

void cQuestSvReqGetCycleContentsBorderRewardList::executeCallbackFunc(u32 errorCode) {
    sQuestManagerExt::getInstance()->callbackGetCycleContentsBorderRewardList();
    cQuestSvRequest::executeCallbackFunc(errorCode);
}

MtObject* cQuestSvReqGetCycleContentsBorderRewardList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetCycleContentsBorderRewardList;
}

const MtDTI& cQuestSvReqGetCycleContentsNewsList::getDTI() const {
    return cQuestSvReqGetCycleContentsNewsList::DTI;
}

u32 cQuestSvReqGetCycleContentsNewsList::getComId() const {
    return 128;
}

bool cQuestSvReqGetCycleContentsNewsList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsList();
}

__attribute__((weak)) void cQuestSvReqGetCycleContentsNewsList::executeCallbackFunc(u32 errorCode) {
    DDON_STUB("cQuestSvReqGetCycleContentsNewsList::executeCallbackFunc")
    /* stub */
}

MtObject* cQuestSvReqGetCycleContentsNewsList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetCycleContentsNewsList;
}

const MtDTI& cQuestSvReqGetCycleContentsNowPointList::getDTI() const {
    return cQuestSvReqGetCycleContentsNowPointList::DTI;
}

u32 cQuestSvReqGetCycleContentsNowPointList::getComId() const {
    return 201;
}

bool cQuestSvReqGetCycleContentsNowPointList::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->getCycleContentsNowPointList(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqGetCycleContentsNowPointList::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

__attribute__((weak)) MtObject* cQuestSvReqGetCycleContentsNowPointList::MyDTI::newInstance() const {
    DDON_STUB("cQuestSvReqGetCycleContentsNowPointList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cQuestSvReqGetCycleContentsPointList::getDTI() const {
    return cQuestSvReqGetCycleContentsPointList::DTI;
}

u32 cQuestSvReqGetCycleContentsPointList::getComId() const {
    return 200;
}

bool cQuestSvReqGetCycleContentsPointList::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->getCycleContentsPointList(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqGetCycleContentsPointList::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

MtObject* cQuestSvReqGetCycleContentsPointList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetCycleContentsPointList;
}

const MtDTI& cQuestSvReqGetCycleContentsRankingList::getDTI() const {
    return cQuestSvReqGetCycleContentsRankingList::DTI;
}

u32 cQuestSvReqGetCycleContentsRankingList::getComId() const {
    return 427;
}

bool cQuestSvReqGetCycleContentsRankingList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingDataRank(mId, mRank, *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 48));
}

__attribute__((weak)) void cQuestSvReqGetCycleContentsRankingList::executeCallbackFunc(u32 errorCode) {
    DDON_STUB("cQuestSvReqGetCycleContentsRankingList::executeCallbackFunc")
    /* stub */
}

MtObject* cQuestSvReqGetCycleContentsRankingList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetCycleContentsRankingList;
}

const MtDTI& cQuestSvReqGetCycleContentsRankingRewardList::getDTI() const {
    return cQuestSvReqGetCycleContentsRankingRewardList::DTI;
}

u32 cQuestSvReqGetCycleContentsRankingRewardList::getComId() const {
    return 167;
}

bool cQuestSvReqGetCycleContentsRankingRewardList::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->getCycleContentsRankingRewardList(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqGetCycleContentsRankingRewardList::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

void cQuestSvReqGetCycleContentsRankingRewardList::executeCallbackFunc(u32 errorCode) {
    sQuestManagerExt::getInstance()->callbackGetCycleContentsRankingRewardList();
    cQuestSvRequest::executeCallbackFunc(errorCode);
}

MtObject* cQuestSvReqGetCycleContentsRankingRewardList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetCycleContentsRankingRewardList;
}

const MtDTI& cQuestSvReqGetCycleContentsStateList::getDTI() const {
    return cQuestSvReqGetCycleContentsStateList::DTI;
}

u32 cQuestSvReqGetCycleContentsStateList::getComId() const {
    return 163;
}

bool cQuestSvReqGetCycleContentsStateList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsStateList();
}

MtObject* cQuestSvReqGetCycleContentsStateList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetCycleContentsStateList;
}

const MtDTI& cQuestSvReqGetEndContentsGroup::getDTI() const {
    return cQuestSvReqGetEndContentsGroup::DTI;
}

u32 cQuestSvReqGetEndContentsGroup::getComId() const {
    return 202;
}

bool cQuestSvReqGetEndContentsGroup::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroup(1u);
}

MtObject* cQuestSvReqGetEndContentsGroup::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetEndContentsGroup;
}

const MtDTI& cQuestSvReqGetLightQuestList::getDTI() const {
    return cQuestSvReqGetLightQuestList::DTI;
}

u32 cQuestSvReqGetLightQuestList::getComId() const {
    return 118;
}

bool cQuestSvReqGetLightQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestList(mBoardId);
}

MtObject* cQuestSvReqGetLightQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetLightQuestList;
}

const MtDTI& cQuestSvReqGetMainQuestCompleteInfo::getDTI() const {
    return cQuestSvReqGetMainQuestCompleteInfo::DTI;
}

u32 cQuestSvReqGetMainQuestCompleteInfo::getComId() const {
    return 126;
}

bool cQuestSvReqGetMainQuestCompleteInfo::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMainQuestCompleteInfo();
}

MtObject* cQuestSvReqGetMainQuestCompleteInfo::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetMainQuestCompleteInfo;
}

const MtDTI& cQuestSvReqGetMainQuestList::getDTI() const {
    return cQuestSvReqGetMainQuestList::DTI;
}

u32 cQuestSvReqGetMainQuestList::getComId() const {
    return 120;
}

bool cQuestSvReqGetMainQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMainQuestList();
}

MtObject* cQuestSvReqGetMainQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetMainQuestList;
}

const MtDTI& cQuestSvReqGetPartyQuestProgressInfo::getDTI() const {
    return cQuestSvReqGetPartyQuestProgressInfo::DTI;
}

u32 cQuestSvReqGetPartyQuestProgressInfo::getComId() const {
    return 160;
}

bool cQuestSvReqGetPartyQuestProgressInfo::serverRequest() const {
    if (sQuestManagerExt::getInstance()->isJoinLeader()) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyQuestProgressInfo();
    } else {
        return false;
    }
}

MtObject* cQuestSvReqGetPartyQuestProgressInfo::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetPartyQuestProgressInfo;
}

const MtDTI& cQuestSvReqGetPawnQuestList::getDTI() const {
    return cQuestSvReqGetPawnQuestList::DTI;
}

u32 cQuestSvReqGetPawnQuestList::getComId() const {
    return 125;
}

bool cQuestSvReqGetPawnQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLotQuestList(static_cast<u8>(1));
}

MtObject* cQuestSvReqGetPawnQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetPawnQuestList;
}

const MtDTI& cQuestSvReqGetQuestCompleteList::getDTI() const {
    return cQuestSvReqGetQuestCompleteList::DTI;
}

u32 cQuestSvReqGetQuestCompleteList::getComId() const {
    return 135;
}

bool cQuestSvReqGetQuestCompleteList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestCompleteList(static_cast<u32>(mQuestType));
}

MtObject* cQuestSvReqGetQuestCompleteList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetQuestCompleteList;
}

const MtDTI& cQuestSvReqGetQuestDetailList::getDTI() const {
    return cQuestSvReqGetQuestDetailList::DTI;
}

u32 cQuestSvReqGetQuestDetailList::getComId() const {
    return 133;
}

bool cQuestSvReqGetQuestDetailList::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->getQuestDetailList(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqGetQuestDetailList::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

__attribute__((weak)) MtObject* cQuestSvReqGetQuestDetailList::MyDTI::newInstance() const {
    DDON_STUB("cQuestSvReqGetQuestDetailList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cQuestSvReqGetQuestLayoutFlag::getDTI() const {
    return cQuestSvReqGetQuestLayoutFlag::DTI;
}

u32 cQuestSvReqGetQuestLayoutFlag::getComId() const {
    return 137;
}

bool cQuestSvReqGetQuestLayoutFlag::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestLayoutFlag(mQuestLayoutFlagNo);
}

MtObject* cQuestSvReqGetQuestLayoutFlag::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetQuestLayoutFlag;
}

const MtDTI& cQuestSvReqGetQuestListInfo::getDTI() const {
    return cQuestSvReqGetQuestListInfo::DTI;
}

u32 cQuestSvReqGetQuestListInfo::getComId() const {
    return 562;
}

bool cQuestSvReqGetQuestListInfo::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestLogInfo();
}

MtObject* cQuestSvReqGetQuestListInfo::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetQuestListInfo;
}

const MtDTI& cQuestSvReqGetQuestPartyBonusList::getDTI() const {
    return cQuestSvReqGetQuestPartyBonusList::DTI;
}

u32 cQuestSvReqGetQuestPartyBonusList::getComId() const {
    return 52;
}

bool cQuestSvReqGetQuestPartyBonusList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestPartyBonusList();
}

__attribute__((weak)) void cQuestSvReqGetQuestPartyBonusList::executeCallbackFunc(u32 errorCode) {
    DDON_STUB("cQuestSvReqGetQuestPartyBonusList::executeCallbackFunc")
    /* stub */
}

MtObject* cQuestSvReqGetQuestPartyBonusList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetQuestPartyBonusList;
}

const MtDTI& cQuestSvReqGetRankingDataRankByQuestScheduleId::getDTI() const {
    return cQuestSvReqGetRankingDataRankByQuestScheduleId::DTI;
}

u32 cQuestSvReqGetRankingDataRankByQuestScheduleId::getComId() const {
    return 428;
}

bool cQuestSvReqGetRankingDataRankByQuestScheduleId::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->getRankingDataRankByQuestScheduleId(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int(), mRank, *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 60));
}

bool cQuestSvReqGetRankingDataRankByQuestScheduleId::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

void cQuestSvReqGetRankingDataRankByQuestScheduleId::executeCallbackFunc(u32 errorCode) {
    sQuestManagerExt::getInstance()->callbackGetRankingBoardListByScheduleId();
    cQuestSvRequest::executeCallbackFunc(errorCode);
}

MtObject* cQuestSvReqGetRankingDataRankByQuestScheduleId::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetRankingDataRankByQuestScheduleId;
}

const MtDTI& cQuestSvReqGetRecommendedQuestInfoList::getDTI() const {
    return cQuestSvReqGetRecommendedQuestInfoList::DTI;
}

u32 cQuestSvReqGetRecommendedQuestInfoList::getComId() const {
    return 129;
}

bool cQuestSvReqGetRecommendedQuestInfoList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecommendedQuestInfoList();
}

void cQuestSvReqGetRecommendedQuestInfoList::executeCallbackFunc(u32 errorCode) {
    sQuestManagerExt::getInstance()->callbackGetRecommendedQuestInfoList();
    if (!hasFromClass() || !hasCallbackFunc()) {
        return;
    }
    if (errorCode != 0) {
        (mpFromClass->*mpCallbackFunc)(errorCode);
        return;
    }
    const nQuest::GUINewspaperRecommededQuestInfoArray& infoArray = sQuestManagerExt::getInstance()->getRecommededQuestInfoListRef();
    cQuestResourceLoadManager::cLoadTask* pTask = sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->createNewTask();
    sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->setClass(pTask, mpFromClass);
    sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->setCallbackFunc(pTask, mpCallbackFunc);
    const u32 questNum = infoArray.length();
    for (u32 i = 0; i < questNum; i++) {
        nQuest::cGUINewspaperSetQuestInfo* pInfo = infoArray[i];
        sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->addQuestId(pTask, pInfo->getQuestId());
    }
    sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->startLoading(pTask);
}

MtObject* cQuestSvReqGetRecommendedQuestInfoList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetRecommendedQuestInfoList;
}

const MtDTI& cQuestSvReqGetSetQuestInfoList::getDTI() const {
    return cQuestSvReqGetSetQuestInfoList::DTI;
}

u32 cQuestSvReqGetSetQuestInfoList::getComId() const {
    return 127;
}

bool cQuestSvReqGetSetQuestInfoList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSetQuestInfoList(mAreaNo);
}

void cQuestSvReqGetSetQuestInfoList::executeCallbackFunc(u32 errorCode) {
    sQuestManagerExt::getInstance()->callbackGetSetQuestInfoList();
    if (!hasFromClass() || !hasCallbackFunc()) {
        return;
    }
    if (errorCode != 0) {
        (mpFromClass->*mpCallbackFunc)(errorCode);
        return;
    }
    const nQuest::cGUINewspaperSetQuestInfoList& infoArray = sQuestManagerExt::getInstance()->getSetQuestInfoListRef();
    cQuestResourceLoadManager::cLoadTask* pTask = sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->createNewTask();
    sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->setClass(pTask, mpFromClass);
    sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->setCallbackFunc(pTask, mpCallbackFunc);
    const u32 questNum = infoArray.length();
    for (u32 i = 0; i < questNum; i++) {
        nQuest::cGUINewspaperSetQuestInfo* pInfo = infoArray[i];
        sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->addQuestId(pTask, pInfo->getQuestId());
    }
    sQuestManagerExt::getInstance()->getQuestResourceLoadMgr()->startLoading(pTask);
}

MtObject* cQuestSvReqGetSetQuestInfoList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetSetQuestInfoList;
}

const MtDTI& cQuestSvReqGetSetQuestList::getDTI() const {
    return cQuestSvReqGetSetQuestList::DTI;
}

u32 cQuestSvReqGetSetQuestList::getComId() const {
    return 119;
}

bool cQuestSvReqGetSetQuestList::serverRequest() const {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        return false;
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSetQuestList(mAreaNo);
    }
}

MtObject* cQuestSvReqGetSetQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetSetQuestList;
}

const MtDTI& cQuestSvReqGetSetQuestOpenDateList::getDTI() const {
    return cQuestSvReqGetSetQuestOpenDateList::DTI;
}

u32 cQuestSvReqGetSetQuestOpenDateList::getComId() const {
    return 136;
}

bool cQuestSvReqGetSetQuestOpenDateList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSetQuestOpenDateList();
}

__attribute__((weak)) void cQuestSvReqGetSetQuestOpenDateList::executeCallbackFunc(u32 errorCode) {
    DDON_STUB("cQuestSvReqGetSetQuestOpenDateList::executeCallbackFunc")
    /* stub */
}

MtObject* cQuestSvReqGetSetQuestOpenDateList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetSetQuestOpenDateList;
}

const MtDTI& cQuestSvReqGetTimeLimitedQuestList::getDTI() const {
    return cQuestSvReqGetTimeLimitedQuestList::DTI;
}

u32 cQuestSvReqGetTimeLimitedQuestList::getComId() const {
    return 122;
}

bool cQuestSvReqGetTimeLimitedQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getTimeLimitedQuestList();
}

MtObject* cQuestSvReqGetTimeLimitedQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetTimeLimitedQuestList;
}

const MtDTI& cQuestSvReqGetTutorialQuestList::getDTI() const {
    return cQuestSvReqGetTutorialQuestList::DTI;
}

u32 cQuestSvReqGetTutorialQuestList::getComId() const {
    return 121;
}

bool cQuestSvReqGetTutorialQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getTutorialQuestList(mStageNo);
}

MtObject* cQuestSvReqGetTutorialQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetTutorialQuestList;
}

const MtDTI& cQuestSvReqGetWorldManageQuestList::getDTI() const {
    return cQuestSvReqGetWorldManageQuestList::DTI;
}

u32 cQuestSvReqGetWorldManageQuestList::getComId() const {
    return 123;
}

bool cQuestSvReqGetWorldManageQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getWorldManageQuestList();
}

MtObject* cQuestSvReqGetWorldManageQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGetWorldManageQuestList;
}

const MtDTI& cQuestSvReqGpCompleteLightQuestList::getDTI() const {
    return cQuestSvReqGpCompleteLightQuestList::DTI;
}

u32 cQuestSvReqGpCompleteLightQuestList::getComId() const {
    return 144;
}

bool cQuestSvReqGpCompleteLightQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqBoardQuestAllComplete(mBoardId);
}

MtObject* cQuestSvReqGpCompleteLightQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqGpCompleteLightQuestList;
}

const MtDTI& cQuestSvReqLeaderQuestProgress::getDTI() const {
    return cQuestSvReqLeaderQuestProgress::DTI;
}

u32 cQuestSvReqLeaderQuestProgress::getComId() const {
    return 143;
}

bool cQuestSvReqLeaderQuestProgress::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->leaderQuestProgressRequest(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int(), mProcessNo, mBlockNo);
}

bool cQuestSvReqLeaderQuestProgress::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

MtObject* cQuestSvReqLeaderQuestProgress::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqLeaderQuestProgress;
}

const MtDTI& cQuestSvReqQuestCancel::getDTI() const {
    return cQuestSvReqQuestCancel::DTI;
}

u32 cQuestSvReqQuestCancel::getComId() const {
    return 132;
}

bool cQuestSvReqQuestCancel::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->questCancel(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqQuestCancel::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

void cQuestSvReqQuestCancel::resetParam() {
    MtObject* v0_3 = mpFromClass;
    if (v0_3 != nullptr) {
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = cQuestTask::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                static_cast<cQuestTask*>(v0_3)->resetQuestCancelParam();
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

MtObject* cQuestSvReqQuestCancel::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqQuestCancel;
}

const MtDTI& cQuestSvReqQuestCompleteFlagClear::getDTI() const {
    return cQuestSvReqQuestCompleteFlagClear::DTI;
}

u32 cQuestSvReqQuestCompleteFlagClear::getComId() const {
    return 134;
}

bool cQuestSvReqQuestCompleteFlagClear::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->questCompleteFlagClear(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqQuestCompleteFlagClear::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

MtObject* cQuestSvReqQuestCompleteFlagClear::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqQuestCompleteFlagClear;
}

const MtDTI& cQuestSvReqQuestOrder::getDTI() const {
    return cQuestSvReqQuestOrder::DTI;
}

u32 cQuestSvReqQuestOrder::getComId() const {
    return 130;
}

bool cQuestSvReqQuestOrder::serverRequest() const {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->questOrder(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqQuestOrder::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

MtObject* cQuestSvReqQuestOrder::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqQuestOrder;
}

const MtDTI& cQuestSvReqQuestProgress::getDTI() const {
    return cQuestSvReqQuestProgress::DTI;
}

u32 cQuestSvReqQuestProgress::getComId() const {
    return 131;
}

bool cQuestSvReqQuestProgress::serverRequest() const {
    if (sQuestManagerExt::getInstance()->isJoinLeader()) {
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
        if (pTask != nullptr) {
            u32 t0 = pTask->getKeyId();
            cNetGameServer* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            const u32 t2 = mCharacterId;
            return t1->questProgress(t2, mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int(), *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 56), t0);
        } else {
            cNetGameServer* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            const u32 t2 = mCharacterId;
            return t1->questProgress(t2, mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int(), *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 56), 0u);
        }
    } else {
        return false;
    }
}

bool cQuestSvReqQuestProgress::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

void cQuestSvReqQuestProgress::resetParam() {
    MtObject* v0_3 = mpFromClass;
    if (v0_3 != nullptr) {
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = cQuestTask::cQuestProcess::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                static_cast<cQuestTask::cQuestProcess*>(v0_3)->resetProgressParam();
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

MtObject* cQuestSvReqQuestProgress::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqQuestProgress;
}

const MtDTI& cQuestSvReqSendLeaderQuestOrderConditionInfo::getDTI() const {
    return cQuestSvReqSendLeaderQuestOrderConditionInfo::DTI;
}

u32 cQuestSvReqSendLeaderQuestOrderConditionInfo::getComId() const {
    return 53;
}

bool cQuestSvReqSendLeaderQuestOrderConditionInfo::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendLeaderQuestOrderConditionInfo(mOrderConditionInfoList);
}

cQuestSvReqSendLeaderQuestOrderConditionInfo::~cQuestSvReqSendLeaderQuestOrderConditionInfo() {
    if (mOrderConditionInfoList.mLength != 0) {
        u32 v0_0 = mOrderConditionInfoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mOrderConditionInfoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mOrderConditionInfoList.mpArray[i0_3];
                v1_0 = mOrderConditionInfoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mOrderConditionInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mOrderConditionInfoList.mpArray));
    }
    mOrderConditionInfoList.mpArray = nullptr;
    mOrderConditionInfoList.mBufsiz = 0;
    mOrderConditionInfoList.mLength = 0;
}

MtObject* cQuestSvReqSendLeaderQuestOrderConditionInfo::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqSendLeaderQuestOrderConditionInfo;
}

const MtDTI& cQuestSvReqSendLeaderWaitOrderQuestList::getDTI() const {
    return cQuestSvReqSendLeaderWaitOrderQuestList::DTI;
}

u32 cQuestSvReqSendLeaderWaitOrderQuestList::getComId() const {
    return 54;
}

bool cQuestSvReqSendLeaderWaitOrderQuestList::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendLeaderWaitOrderQuestList(mScheduleIdList);
}

cQuestSvReqSendLeaderWaitOrderQuestList::~cQuestSvReqSendLeaderWaitOrderQuestList() {
    if (mScheduleIdList.mLength != 0) {
        u32 v0_0 = mScheduleIdList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mScheduleIdList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mScheduleIdList.mpArray[i0_3];
                v1_0 = mScheduleIdList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mScheduleIdList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mScheduleIdList.mpArray));
    }
    mScheduleIdList.mpArray = nullptr;
    mScheduleIdList.mBufsiz = 0;
    mScheduleIdList.mLength = 0;
}

MtObject* cQuestSvReqSendLeaderWaitOrderQuestList::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqSendLeaderWaitOrderQuestList;
}

const MtDTI& cQuestSvReqSetActiveQuest::getDTI() const {
    return cQuestSvReqSetActiveQuest::DTI;
}

u32 cQuestSvReqSetActiveQuest::getComId() const {
    return 140;
}

bool cQuestSvReqSetActiveQuest::serverRequest() const {
    sQuestManagerExt::getInstance()->getActiveQuestMgr()->callbackRequestSetActiveQuest();
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    return t0->sendSetActiveQuest(mScheduleId.nQuest::SCHEDULE_ID::operator unsigned int());
}

bool cQuestSvReqSetActiveQuest::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mScheduleId);
    return t0;
}

MtObject* cQuestSvReqSetActiveQuest::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqSetActiveQuest;
}

const MtDTI& cQuestSvReqStartQuestTime::getDTI() const {
    return cQuestSvReqStartQuestTime::DTI;
}

u32 cQuestSvReqStartQuestTime::getComId() const {
    return 196;
}

bool cQuestSvReqStartQuestTime::serverRequest() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startQuestTime();
}

MtObject* cQuestSvReqStartQuestTime::MyDTI::newInstance() const {
    return new (16u) cQuestSvReqStartQuestTime;
}

cQuestSvRequest& cQuestSvRequest::setFromClass(MtObject* pFrom) {
    mpFromClass = pFrom;
    return *this;
}

const MtObject* cQuestSvRequest::getFromClass() const {
    return mpFromClass;
}

cQuestSvRequest& cQuestSvRequest::setCallbackFunc(cQuestSvRequest::PCallbackFunc pCallbackFunc) {
    mpCallbackFunc = pCallbackFunc;
    return *this;
}

bool cQuestSvRequest::isDelete() const {
    return mRno0 == 3;
}

bool cQuestSvRequest::isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const {
    return false;
}

bool cQuestSvRequest::waitsResult() const {
    return mRno0 == 2;
}

void cQuestSvRequest::resetParam() {
}

void cQuestSvRequest::executeCallbackFunc(u32 errorCode) {
    if (hasFromClass() && hasCallbackFunc()) {
        (mpFromClass->*mpCallbackFunc)(errorCode);
    }
}

void cQuestSvRequest::createProperty(MtPropertyList& s) {
}

MtUI* cQuestSvRequest::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cQuestSvRequest::move() {
    u8 t0 = mRno0;
    if (t0 != 2) {
        if (t0 == 1) {
            bool t1 = cQuestSvRequestManager::canRequest(false);
            if (t1) {
                bool t3 = serverRequest();
                if (t3) {
                    mRno0 = 2;
                } else {
                    unsigned long t16 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                    unsigned long t19 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 80);
                    executeCallbackFunc(12000u);
                    mpFromClass = nullptr;
                    mRno0 = 3;
                }
            }
        } else {
            if (t0 == 0) {
                mRno0 = 1;
            }
        }
    } else {
        sNetwork* t5 = sNetwork::mpInstance;
        cNetGameServer* t6 = static_cast<sNetworkExt*>(t5)->getGameServer();
        u32 t7 = getComId();
        sNetworkExt::NET_STAT t9 = t6->mStatus[t7];
        if (t9 != sNetworkExt::NET_STAT_REQ) {
            if (t9 == sNetworkExt::NET_STAT_ERROR) {
                sNetwork* t10 = sNetwork::getInstance();
                cNetGameServer* t11 = static_cast<sNetworkExt*>(t10)->getGameServer();
                u32 t12 = getComId();
                nError::ERROR_CODE t14 = t11->mErrorCode[t12];
                unsigned long t15 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                unsigned long t19 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 80);
                executeCallbackFunc(static_cast<u32>(t14));
            } else {
                unsigned long t15 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                unsigned long t19 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 80);
                executeCallbackFunc(0u);
            }
            mpFromClass = nullptr;
            mRno0 = 3;
        }
    }
}

MtObject* cQuestSvRequest::MyDTI::newInstance() const {
    return nullptr;
}

inline cQuestSvRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvRequest::MyDTI cQuestSvRequest::DTI("cQuestSvRequest", &::MtObject::DTI, 40ul, 0u, 1u);

inline cQuestSvReqGetMainQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetMainQuestList::MyDTI cQuestSvReqGetMainQuestList::DTI("cQuestSvReqGetMainQuestList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetSetQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetSetQuestList::MyDTI cQuestSvReqGetSetQuestList::DTI("cQuestSvReqGetSetQuestList", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetLightQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetLightQuestList::MyDTI cQuestSvReqGetLightQuestList::DTI("cQuestSvReqGetLightQuestList", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetClanQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetClanQuestList::MyDTI cQuestSvReqGetClanQuestList::DTI("cQuestSvReqGetClanQuestList", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGpCompleteLightQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGpCompleteLightQuestList::MyDTI cQuestSvReqGpCompleteLightQuestList::DTI("cQuestSvReqGpCompleteLightQuestList", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetTutorialQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetTutorialQuestList::MyDTI cQuestSvReqGetTutorialQuestList::DTI("cQuestSvReqGetTutorialQuestList", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetWorldManageQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetWorldManageQuestList::MyDTI cQuestSvReqGetWorldManageQuestList::DTI("cQuestSvReqGetWorldManageQuestList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetTimeLimitedQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetTimeLimitedQuestList::MyDTI cQuestSvReqGetTimeLimitedQuestList::DTI("cQuestSvReqGetTimeLimitedQuestList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqQuestOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqQuestOrder::MyDTI cQuestSvReqQuestOrder::DTI("cQuestSvReqQuestOrder", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqQuestProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqQuestProgress::MyDTI cQuestSvReqQuestProgress::DTI("cQuestSvReqQuestProgress", &::cQuestSvRequest::DTI, 64ul, 0u, 0u);

inline cQuestSvReqQuestCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqQuestCancel::MyDTI cQuestSvReqQuestCancel::DTI("cQuestSvReqQuestCancel", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetQuestLayoutFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetQuestLayoutFlag::MyDTI cQuestSvReqGetQuestLayoutFlag::DTI("cQuestSvReqGetQuestLayoutFlag", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetPartyQuestProgressInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetPartyQuestProgressInfo::MyDTI cQuestSvReqGetPartyQuestProgressInfo::DTI("cQuestSvReqGetPartyQuestProgressInfo", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetCycleContentsStateList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetCycleContentsStateList::MyDTI cQuestSvReqGetCycleContentsStateList::DTI("cQuestSvReqGetCycleContentsStateList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqDecideDeliveryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqDecideDeliveryItem::MyDTI cQuestSvReqDecideDeliveryItem::DTI("cQuestSvReqDecideDeliveryItem", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetQuestDetailList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetQuestDetailList::MyDTI cQuestSvReqGetQuestDetailList::DTI("cQuestSvReqGetQuestDetailList", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetQuestCompleteList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetQuestCompleteList::MyDTI cQuestSvReqGetQuestCompleteList::DTI("cQuestSvReqGetQuestCompleteList", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqDebugMainQuestJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqDebugMainQuestJump::MyDTI cQuestSvReqDebugMainQuestJump::DTI("cQuestSvReqDebugMainQuestJump", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqDebugQuestForceProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqDebugQuestForceProgress::MyDTI cQuestSvReqDebugQuestForceProgress::DTI("cQuestSvReqDebugQuestForceProgress", &::cQuestSvRequest::DTI, 64ul, 0u, 0u);

inline cQuestSvReqDebugQuestReset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqDebugQuestReset::MyDTI cQuestSvReqDebugQuestReset::DTI("cQuestSvReqDebugQuestReset", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqDebugQuestResetAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqDebugQuestResetAll::MyDTI cQuestSvReqDebugQuestResetAll::DTI("cQuestSvReqDebugQuestResetAll", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetCycleContentsPointList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetCycleContentsPointList::MyDTI cQuestSvReqGetCycleContentsPointList::DTI("cQuestSvReqGetCycleContentsPointList", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetCycleContentsNowPointList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetCycleContentsNowPointList::MyDTI cQuestSvReqGetCycleContentsNowPointList::DTI("cQuestSvReqGetCycleContentsNowPointList", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqCheckQuestDistribution::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqCheckQuestDistribution::MyDTI cQuestSvReqCheckQuestDistribution::DTI("cQuestSvReqCheckQuestDistribution", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetSetQuestInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetSetQuestInfoList::MyDTI cQuestSvReqGetSetQuestInfoList::DTI("cQuestSvReqGetSetQuestInfoList", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetAreaInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetAreaInfoList::MyDTI cQuestSvReqGetAreaInfoList::DTI("cQuestSvReqGetAreaInfoList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetMainQuestCompleteInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetMainQuestCompleteInfo::MyDTI cQuestSvReqGetMainQuestCompleteInfo::DTI("cQuestSvReqGetMainQuestCompleteInfo", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetSetQuestOpenDateList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetSetQuestOpenDateList::MyDTI cQuestSvReqGetSetQuestOpenDateList::DTI("cQuestSvReqGetSetQuestOpenDateList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetActiveQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetActiveQuest::MyDTI cQuestSvReqGetActiveQuest::DTI("cQuestSvReqGetActiveQuest", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqSetActiveQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqSetActiveQuest::MyDTI cQuestSvReqSetActiveQuest::DTI("cQuestSvReqSetActiveQuest", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqCancelActiveQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqCancelActiveQuest::MyDTI cQuestSvReqCancelActiveQuest::DTI("cQuestSvReqCancelActiveQuest", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetCycleContentsRankingList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetCycleContentsRankingList::MyDTI cQuestSvReqGetCycleContentsRankingList::DTI("cQuestSvReqGetCycleContentsRankingList", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetCycleContentsRankingRewardList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetCycleContentsRankingRewardList::MyDTI cQuestSvReqGetCycleContentsRankingRewardList::DTI("cQuestSvReqGetCycleContentsRankingRewardList", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetCycleContentsBorderRewardList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetCycleContentsBorderRewardList::MyDTI cQuestSvReqGetCycleContentsBorderRewardList::DTI("cQuestSvReqGetCycleContentsBorderRewardList", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqGetCycleContentsNewsList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetCycleContentsNewsList::MyDTI cQuestSvReqGetCycleContentsNewsList::DTI("cQuestSvReqGetCycleContentsNewsList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqCycleContentsPlayEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqCycleContentsPlayEnd::MyDTI cQuestSvReqCycleContentsPlayEnd::DTI("cQuestSvReqCycleContentsPlayEnd", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqEndContentsPlayEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqEndContentsPlayEnd::MyDTI cQuestSvReqEndContentsPlayEnd::DTI("cQuestSvReqEndContentsPlayEnd", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqStartQuestTime::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqStartQuestTime::MyDTI cQuestSvReqStartQuestTime::DTI("cQuestSvReqStartQuestTime", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqEndDistributionQuestCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqEndDistributionQuestCancel::MyDTI cQuestSvReqEndDistributionQuestCancel::DTI("cQuestSvReqEndDistributionQuestCancel", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqLeaderQuestProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqLeaderQuestProgress::MyDTI cQuestSvReqLeaderQuestProgress::DTI("cQuestSvReqLeaderQuestProgress", &::cQuestSvRequest::DTI, 64ul, 0u, 0u);

inline cQuestSvReqGetAreaQuestInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetAreaQuestInfoList::MyDTI cQuestSvReqGetAreaQuestInfoList::DTI("cQuestSvReqGetAreaQuestInfoList", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetAreaMasterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetAreaMasterInfo::MyDTI cQuestSvReqGetAreaMasterInfo::DTI("cQuestSvReqGetAreaMasterInfo", &::cQuestSvRequest::DTI, 48ul, 0u, 0u);

inline cQuestSvReqGetEndContentsGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetEndContentsGroup::MyDTI cQuestSvReqGetEndContentsGroup::DTI("cQuestSvReqGetEndContentsGroup", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetRecommendedQuestInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetRecommendedQuestInfoList::MyDTI cQuestSvReqGetRecommendedQuestInfoList::DTI("cQuestSvReqGetRecommendedQuestInfoList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetQuestPartyBonusList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetQuestPartyBonusList::MyDTI cQuestSvReqGetQuestPartyBonusList::DTI("cQuestSvReqGetQuestPartyBonusList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetRankingDataRankByQuestScheduleId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetRankingDataRankByQuestScheduleId::MyDTI cQuestSvReqGetRankingDataRankByQuestScheduleId::DTI("cQuestSvReqGetRankingDataRankByQuestScheduleId", &::cQuestSvRequest::DTI, 64ul, 0u, 0u);

inline cQuestSvReqSendLeaderQuestOrderConditionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqSendLeaderQuestOrderConditionInfo::MyDTI cQuestSvReqSendLeaderQuestOrderConditionInfo::DTI("cQuestSvReqSendLeaderQuestOrderConditionInfo", &::cQuestSvRequest::DTI, 72ul, 0u, 0u);

inline cQuestSvReqQuestCompleteFlagClear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqQuestCompleteFlagClear::MyDTI cQuestSvReqQuestCompleteFlagClear::DTI("cQuestSvReqQuestCompleteFlagClear", &::cQuestSvRequest::DTI, 56ul, 0u, 0u);

inline cQuestSvReqSendLeaderWaitOrderQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqSendLeaderWaitOrderQuestList::MyDTI cQuestSvReqSendLeaderWaitOrderQuestList::DTI("cQuestSvReqSendLeaderWaitOrderQuestList", &::cQuestSvRequest::DTI, 72ul, 0u, 0u);

inline cQuestSvReqGetAreaBonusList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetAreaBonusList::MyDTI cQuestSvReqGetAreaBonusList::DTI("cQuestSvReqGetAreaBonusList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetPawnQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetPawnQuestList::MyDTI cQuestSvReqGetPawnQuestList::DTI("cQuestSvReqGetPawnQuestList", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

inline cQuestSvReqGetQuestListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvReqGetQuestListInfo::MyDTI cQuestSvReqGetQuestListInfo::DTI("cQuestSvReqGetQuestListInfo", &::cQuestSvRequest::DTI, 40ul, 0u, 0u);

template MtTypedArray<CDataOrderConditionInfo>::~MtTypedArray();

