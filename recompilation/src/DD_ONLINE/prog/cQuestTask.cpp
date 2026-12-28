// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestTask.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Quest.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cQuestDeliverManager.h"
#include "cQuestEventArg.h"
#include "cQuestEventManager.h"
#include "cQuestManagerBase.h"
#include "cQuestMarkerManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTaskParam.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "sWeatherManager.h"
#include "uControl.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uPlayer* getMyPlayerInit();

uPlayer* getMyPlayerInit() {
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer == nullptr) {
        return nullptr;
    }
    if ((pPlayer->getBeFlag() & cUnit::BEFLAG_MOVE) == 0) {
        return nullptr;
    }
    return pPlayer;
}

MtObject* cQuestTask::MyDTI::newInstance() const {
    return new (16u) cQuestTask;
}

void* cQuestTask::operator new(size_t sz, u32 align) {
    return cQuestTask::getAllocator()->memAlloc(sz, align, cQuestTask::DTI.getID());
}

MtObject* cQuestTask::cQuestOmTargetData::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cQuestOmTargetData::DTI)->memAlloc(sizeof(cQuestOmTargetData), 16u, cQuestOmTargetData::DTI.getID())) cQuestOmTargetData;
}

void cQuestTask::setTaskParam(u32 baseLevel, const MtTypedArray<CDataQuestProcessState>& processList) {
    if (mpLeaderData) {
        mpLeaderData->deleteFlags();
    }
    mTaskParam.resetParam();
    mTaskParam.setDistributionParams(baseLevel, 0, 0, 0, MtTime(0), QuestOrderConditionParamVec(), 0, 0, 0, RewardItemVec(), RewardItemVec());
    const u32 processNum = processList.length();
    for (u32 j = 0; j < processNum; j++) {
        addProcessState(processList[j]);
    }
}

void cQuestPersonalData::deleteFlags() {
    if (mQuestFlag.mLength != 0) {
        u32 v0_0 = mQuestFlag.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mQuestFlag.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mQuestFlag.mpArray[i0_3];
                v1_0 = mQuestFlag.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestFlag.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestFlag.mpArray));
    }
    mQuestFlag.mpArray = nullptr;
    mQuestFlag.mBufsiz = 0;
    mQuestFlag.mLength = 0;
    if (mQuestFlagFsm.mLength != 0) {
        u32 v3_0 = mQuestFlagFsm.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mQuestFlagFsm.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mQuestFlagFsm.mpArray[i3_3];
                v4_0 = mQuestFlagFsm.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestFlagFsm.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestFlagFsm.mpArray));
    }
    mQuestFlagFsm.mpArray = nullptr;
    mQuestFlagFsm.mBufsiz = 0;
    mQuestFlagFsm.mLength = 0;
    if (mQuestLayoutFlag.mLength != 0) {
        u32 v6_0 = mQuestLayoutFlag.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mQuestLayoutFlag.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mQuestLayoutFlag.mpArray[i6_3];
                v7_0 = mQuestLayoutFlag.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestLayoutFlag.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestLayoutFlag.mpArray));
    }
    mQuestLayoutFlag.mpArray = nullptr;
    mQuestLayoutFlag.mBufsiz = 0;
    mQuestLayoutFlag.mLength = 0;
}

void cQuestTask::addProcessState(const CQuestProcessState* pProcess) {
    addProcessState(pProcess, true);
}

void cQuestTask::setTaskParam(const CQuestList& param, const MtTypedArray<CDataQuestProcessState>& processList) {
    if (mpLeaderData != nullptr) {
        mpLeaderData->deleteFlags();
    }
    setEnemyInfoParam(param.m_QuestEnemyInfoList);
    setLayoutFlagSetInfoList(param.m_QuestLayoutFlagSetInfoList);
    mTaskParam.resetParam();
    mTaskParam.setDistributionParams(param);
    const u32 processNum = processList.length();
    for (u32 j = 0; j < processNum; j++) {
        addProcessState(processList[j], true);
    }
    const u32 talkNum = param.m_QuestLog.m_QuestTalkInfoList.length();
    for (u32 i = 0; i < talkNum; i++) {
        CDataQuestTalkInfo* pTalkInfo = param.m_QuestLog.m_QuestTalkInfoList[i];
        addTalkData(pTalkInfo->m_usNpcId, pTalkInfo->m_unTalkNo);
    }
    const u32 flagNum = param.m_QuestFlagList.length();
    for (u32 i = 0; i < flagNum; i++) {
        CDataQuestFlag* pFlag = param.m_QuestFlagList[i];
        if (pFlag != nullptr) {
            onFlag(pFlag->m_unFlagId);
        }
    }
    const u32 layoutFlagNum = param.m_QuestLayoutFlagList.length();
    for (u32 i = 0; i < layoutFlagNum; i++) {
        CDataQuestLayoutFlag* pFlag = param.m_QuestLayoutFlagList[i];
        if (pFlag != nullptr) {
            onLayoutFlag(pFlag->m_unFlagId);
        }
    }
    resetOrderCondition();
    const u32 orderConditionNum = param.m_QuestOrderConditionParamList.length();
    for (u32 i = 0; i < orderConditionNum; i++) {
        CDataQuestOrderConditionParam* pConditionParam = param.m_QuestOrderConditionParamList[i];
        if (pConditionParam != nullptr) {
            addOrderCondition(pConditionParam->m_unType, pConditionParam->m_nParam01, pConditionParam->m_nParam02);
        }
    }
    mDeliveryItemArray.deleteAll(true);
    const u32 deliveryItemNum = param.m_DeliveryItemList.length();
    for (u32 i = 0; i < deliveryItemNum; i++) {
        CDataDeliveryItem* pDeliveryItem = param.m_DeliveryItemList[i];
        if (pDeliveryItem != nullptr) {
            mDeliveryItemArray.add(new (16u) cDeliveryItemInfo(pDeliveryItem->m_unItemId, pDeliveryItem->m_usNum));
        }
    }
}

void cQuestTask::setEnemyInfoParam(const MtTypedArray<CDataQuestEnemyInfo>& enemyInfoList) {
    mEnemyGroupIdArray.deleteAll(true);
    const u32 enemyInfoNum = enemyInfoList.length();
    for (u32 i = 0; i < enemyInfoNum; i++) {
        CDataQuestEnemyInfo* pInfo = enemyInfoList[i];
        if (!hasEnemyInfo(pInfo->m_unGroupId, pInfo->m_usLv)) {
            mEnemyGroupIdArray.add(new (16u) cEnemyGroupInfo(pInfo->m_unGroupId, pInfo->m_usLv, pInfo->m_bIsPartyRecommend));
        }
    }
}

void cQuestTask::setLayoutFlagSetInfoList(const MtTypedArray<CDataQuestLayoutFlagSetInfo>& layoutFlagSetInfoList) {
    mLayoutFlagArray.deleteAll(true);
    const u32 flagInfoNum = layoutFlagSetInfoList.length();
    for (u32 i = 0; i < flagInfoNum; i++) {
        CDataQuestLayoutFlagSetInfo* pInfo = layoutFlagSetInfoList[i];
        const u32 setInfoNum = pInfo->m_SetInfoList.length();
        if (setInfoNum == 0) {
            continue;
        }
        bool hasFlagInfo = false;
        const u32 flagNum = mLayoutFlagArray.length();
        for (u32 j = 0; j < flagNum; j++) {
            cLayoutFlagInfo* pFlagInfo = mLayoutFlagArray[j];
            if (pFlagInfo->mFlagNo == pInfo->m_unLayoutFlagNo) {
                hasFlagInfo = true;
                break;
            }
        }
        if (!hasFlagInfo) {
            mLayoutFlagArray.add(new (16) cLayoutFlagInfo(pInfo->m_unLayoutFlagNo, pInfo->m_SetInfoList));
        }
    }
}

void cQuestTask::addTalkData(u32 npcId, u32 groupSerial) {
    if (npcId == 0) {
        return;
    }
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->addTalkData(npcId, groupSerial);
        }
    } else {
        mpLeaderData->addTalkData(npcId, groupSerial);
    }
}

void cQuestTask::onFlag(u32 flagNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->onFlag(flagNo, mpMyData->mQuestFlag);
        }
    } else {
        mpLeaderData->onFlag(flagNo, mpLeaderData->mQuestFlag);
    }
}

void cQuestTask::onLayoutFlag(u32 flagNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->onFlag(flagNo, mpMyData->mQuestLayoutFlag);
        }
    } else {
        mpLeaderData->onFlag(flagNo, mpLeaderData->mQuestLayoutFlag);
    }
}

void cQuestTask::setTaskParam(const CQuestOrderList& param) {
    if (mpLeaderData != nullptr) {
        mpLeaderData->deleteFlags();
    }
    setIsDistEnable(param.m_bIsEnable);
    mTaskParam.resetParam();
    mTaskParam.setDistributionParams(param);
    if (param.m_bIsClientOrder) {
        orderQuest();
    }
    const u32 talkNum = param.m_QuestLog.m_QuestTalkInfoList.length();
    for (u32 i = 0; i < talkNum; i++) {
        CDataQuestTalkInfo* pTalkInfo = param.m_QuestLog.m_QuestTalkInfoList[i];
        addTalkData(pTalkInfo->m_usNpcId, pTalkInfo->m_unTalkNo);
    }
    const u32 flagNum = param.m_QuestFlagList.length();
    for (u32 i = 0; i < flagNum; i++) {
        CDataQuestFlag* pFlag = param.m_QuestFlagList[i];
        if (pFlag != nullptr) {
            onFlag(pFlag->m_unFlagId);
        }
    }
    const u32 layoutFlagNum = param.m_QuestLayoutFlagList.length();
    for (u32 i = 0; i < layoutFlagNum; i++) {
        CDataQuestLayoutFlag* pFlag = param.m_QuestLayoutFlagList[i];
        if (pFlag != nullptr) {
            onLayoutFlag(pFlag->m_unFlagId);
        }
    }
    setEnemyInfoParam(param.m_QuestEnemyInfoList);
    setLayoutFlagSetInfoList(param.m_QuestLayoutFlagSetInfoList);
    const u32 processNum = param.m_QuestProcessStateList.length();
    for (u32 j = 0; j < processNum; j++) {
        addProcessState(param.m_QuestProcessStateList[j]);
    }
    mpMyData->deletePurpose();
    const u32 announceNum = param.m_QuestLog.m_QuestAnnounceList.length();
    for (u32 i = 0; i < announceNum; i++) {
        CDataQuestAnnounce* pAnnounce = param.m_QuestLog.m_QuestAnnounceList[i];
        pushPurpose(pAnnounce->m_unAnnounceNo);
    }
    resetOrderCondition();
    const u32 orderConditionNum = param.m_QuestOrderConditionParamList.length();
    for (u32 i = 0; i < orderConditionNum; i++) {
        CDataQuestOrderConditionParam* pConditionParam = param.m_QuestOrderConditionParamList[i];
        if (pConditionParam != nullptr) {
            addOrderCondition(pConditionParam->m_unType, pConditionParam->m_nParam01, pConditionParam->m_nParam02);
        }
    }
}

void cQuestTask::setIsDistEnable(bool isEnable) {
    if (((mBoolMember.toArrayPtr()[0] >> BOOL_IS_DIST_ENABLE) & 1u) != static_cast<u32>(isEnable)) {
        if (isEnable) {
            mBoolMember.toArrayPtr()[0] |= 1u << BOOL_IS_DIST_ENABLE;
        } else {
            mBoolMember.toArrayPtr()[0] &= ~(1u << BOOL_IS_DIST_ENABLE);
        }
    }
}

void cQuestTask::orderQuest() {
    cQuestPersonalData* pPersonalData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pPersonalData != nullptr) {
        pPersonalData->setIsOrder(true);
    }
    switch (getQuestType()) {
    case nQuest::QUEST_TYPE_LIGHT:
        sQuestManagerExt::getInstance()->notifyOrderLightQuest();
        break;
    case nQuest::QUEST_TYPE_SET:
        sQuestManagerExt::getInstance()->notifyOrderWorldQuest();
        break;
    }
}

void cQuestTask::setHasDiscovered(bool isDiscovery) {
    mTaskParam.setDiscovery(isDiscovery);
}

void cQuestTask::setTaskParamForParty(const CQuestOrderList& param) {
    if (mpLeaderData != nullptr) {
        mpLeaderData->deleteFlags();
    }
    mTaskParam.resetParam();
    mTaskParam.setDistributionParams(param);
    if (param.m_bIsClientOrder) {
        setLeaderOrder(true);
    }
    const u32 talkNum = param.m_QuestLog.m_QuestTalkInfoList.length();
    for (u32 i = 0; i < talkNum; i++) {
        CDataQuestTalkInfo* pTalkInfo = param.m_QuestLog.m_QuestTalkInfoList[i];
        addTalkData(pTalkInfo->m_usNpcId, pTalkInfo->m_unTalkNo);
    }
    const u32 flagNum = param.m_QuestFlagList.length();
    for (u32 i = 0; i < flagNum; i++) {
        CDataQuestFlag* pFlag = param.m_QuestFlagList[i];
        if (pFlag != nullptr) {
            onFlag(pFlag->m_unFlagId);
        }
    }
    const u32 layoutFlagNum = param.m_QuestLayoutFlagList.length();
    for (u32 i = 0; i < layoutFlagNum; i++) {
        CDataQuestLayoutFlag* pFlag = param.m_QuestLayoutFlagList[i];
        if (pFlag != nullptr) {
            onLayoutFlag(pFlag->m_unFlagId);
        }
    }
    setEnemyInfoParam(param.m_QuestEnemyInfoList);
    setLayoutFlagSetInfoList(param.m_QuestLayoutFlagSetInfoList);
    const u32 processNum = param.m_QuestProcessStateList.length();
    for (u32 i = 0; i < processNum; i++) {
        addProcessStateForParty(param.m_QuestProcessStateList[i]);
    }
    if (mpLeaderData != nullptr) {
        mpLeaderData->deletePurpose();
    }
    const u32 announceNum = param.m_QuestLog.m_QuestAnnounceList.length();
    for (u32 i = 0; i < announceNum; i++) {
        CDataQuestAnnounce* pAnnounce = param.m_QuestLog.m_QuestAnnounceList[i];
        pushPurposeForParty(pAnnounce->m_unAnnounceNo);
    }
    resetOrderCondition();
    const u32 orderConditionNum = param.m_QuestOrderConditionParamList.length();
    for (u32 i = 0; i < orderConditionNum; i++) {
        CDataQuestOrderConditionParam* pConditionParam = param.m_QuestOrderConditionParamList[i];
        if (pConditionParam != nullptr) {
            addOrderCondition(pConditionParam->m_unType, pConditionParam->m_nParam01, pConditionParam->m_nParam02);
        }
    }
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData != nullptr) {
        if (sQuestManagerExt::getInstance()->getQuestMarkerMgr() != nullptr) {
            sQuestManagerExt::getInstance()->getQuestMarkerMgr()->removeMarker(getScheduleId());
        }
        pData->addMarker();
    }
}

void cQuestTask::setLeaderOrder(bool isOrder) {
    if (mpLeaderData == nullptr) {
        return;
    }
    if (!isOrder) {
        return;
    }
    mpLeaderData->mIsOrder = isOrder;
}

void cQuestTask::addProcessStateForParty(const CQuestProcessState* pProcess) {
    if (mpLeaderData == nullptr) {
        return;
    }
    mpLeaderData->addProcessForHelper(pProcess);
}

cQuestPersonalData* cQuestTask::getPersonalData(cQuestTask::PERSONAL_DATA_TYPE personalData) {
    if (personalData != PERSONAL_DATA_TYPE_LEADER) {
        if ((personalData == PERSONAL_DATA_TYPE_PARTY) && (mpLeaderData != nullptr)) {
            return mpLeaderData;
        }
        return mpMyData;
    } else {
        return mpLeaderData;
    }
}

nQuest::SCHEDULE_ID cQuestTask::getScheduleId() const {
    return mScheduleId;
}

void cQuestTask::setTaskParamForParty(const CQuestList& param, const MtTypedArray<CDataQuestProcessState>& processList) {
    if (mpLeaderData != nullptr) {
        mpLeaderData->deleteFlags();
    }
    mTaskParam.resetParam();
    mTaskParam.setDistributionParams(param);
    setEnemyInfoParam(param.m_QuestEnemyInfoList);
    setLayoutFlagSetInfoList(param.m_QuestLayoutFlagSetInfoList);
    const u32 processNum = processList.length();
    for (u32 j = 0; j < processNum; j++) {
        addProcessStateForParty(processList[j]);
    }
    resetOrderCondition();
    const u32 orderConditionNum = param.m_QuestOrderConditionParamList.length();
    for (u32 i = 0; i < orderConditionNum; i++) {
        CDataQuestOrderConditionParam* pConditionParam = param.m_QuestOrderConditionParamList[i];
        if (pConditionParam != nullptr) {
            addOrderCondition(pConditionParam->m_unType, pConditionParam->m_nParam01, pConditionParam->m_nParam02);
        }
    }
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData != nullptr) {
        if (sQuestManagerExt::getInstance()->getQuestMarkerMgr() != nullptr) {
            sQuestManagerExt::getInstance()->getQuestMarkerMgr()->removeMarker(getScheduleId());
        }
        pData->addMarker();
    }
    mDeliveryItemArray.deleteAll(-1);
    const u32 deliveryItemNum = param.m_DeliveryItemList.length();
    for (u32 i = 0; i < deliveryItemNum; i++) {
        CDataDeliveryItem* pDeliveryItem = param.m_DeliveryItemList[i];
        if (pDeliveryItem != nullptr) {
            mDeliveryItemArray.add(new (16u) cDeliveryItemInfo(pDeliveryItem->m_unItemId, pDeliveryItem->m_usNum));
        }
    }
}

void cQuestTask::setSetQuestDetail(const CSetQuestDetail& detail, u32 areaId) {
    mTaskParam.setSetQuestDetail(detail);
    mTaskParam.setAreaId(areaId);
}

void cQuestTask::setLightQuestDetail(const CLightQuestDetail& detail) {
    mTaskParam.setLightQuestDetail(detail);
}

void cQuestTask::setQuestLogDetail(const u32& clearNum) {
    mTaskParam.setQuestLogDetail(clearNum);
}

u32 cQuestTask::getClearNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getClearNum();
}

u32 cQuestTask::getOrderNpcId() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getNpcId();
}

const MtTime& cQuestTask::getEndDistributionData() {
    return mTaskParam.getEndDistributionData();
}

u32 cQuestTask::getOrderConditionNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getOrderConditionNum();
}

u32 cQuestTask::getOrderConditionType(u32 Idx) const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getOrderConditionType(Idx);
}

MT_CTSTR cQuestTask::getOrderConditionMessage(u32 idx) const {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    return t0->getOrderConditionText(mTaskParam.getOrderConditionType(idx));
}

MT_CTSTR cQuestTask::getOrderConditionParamMessage(u32 idx, u32 paramIdx) const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getOrderConditionParamMessage(idx, paramIdx);
}

u32 cQuestTask::getBaseLevel() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getBaseLevel();
}

bool cQuestTask::isDiscovery() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).isDiscovery();
}

bool cQuestTask::isEndDistribution() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).isEndDistribution();
}

bool cQuestTask::isEnableCancel() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).isEnableCancel();
}

void cQuestTask::setEnableCancel(bool isEnableCancel) {
    mTaskParam.setEnableCancel(isEnableCancel);
}

void cQuestTask::setTutorialGuide(bool isTutorialGuide) {
    mTaskParam.setTutorialGuide(isTutorialGuide);
}

nQuest::REPEAT_BONUS_TYPE cQuestTask::getRepeatBonusType() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getRepeatBonusType();
}

u32 cQuestTask::getRepeatBonusParam() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getRepeatBonusParam();
}

u32 cQuestTask::getNextRepeatBonusNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getNextRepeatBonusNum();
}

u32 cQuestTask::getAreaId() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getAreaId();
}

u32 cQuestTask::getRewardAreaPoint() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getAreaPoint();
}

u32 cQuestTask::getRewardExp() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getExp();
}

u32 cQuestTask::getRewardGold() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getGold();
}

u32 cQuestTask::getRewardRim() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getRim();
}

u32 cQuestTask::getUndiscoverItemId() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getUndiscoverItemId();
}

u32 cQuestTask::getUndiscoverRewardExp() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getUndiscoverExp();
}

u32 cQuestTask::getUndiscoverRewardGold() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getUndiscoverGold();
}

u32 cQuestTask::getUndiscoverRewardRim() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getUndiscoverRim();
}

const nQuest::cFixRewardData* cQuestTask::getSelectReward(u32 idx) const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getSelectReward(idx);
}

const nQuest::cRewardData* cQuestTask::getFixReward(u32 idx) const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getFixReward(idx);
}

u32 cQuestTask::getRandomRewardNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getRandomRewardNum();
}

void cQuestTask::setRandomRewardNum(u32 Num) {
    mTaskParam.setRandomRewardNum(Num);
}

void cQuestTask::setChargeRewardNum(u32 Num) {
    mTaskParam.setChargeRewardNum(Num);
}

u32 cQuestTask::getChargeRewardNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getChargeRewardNum();
}

void cQuestTask::setProgressBonusNum(u32 Num) {
    mTaskParam.setProgressBonusNum(Num);
}

u32 cQuestTask::getProgressBonusNum() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getProgressBonusNum();
}

u16 cQuestTask::getOrderLimit() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getOrderLimit();
}

u32 cQuestTask::getCP() const {
    const u32 clearNum = mTaskParam.getClearNum();
    const u32 limitNum = mTaskParam.getOrderLimit();
    if (clearNum < static_cast<unsigned short>(limitNum)) {
        return mTaskParam.getCP();
    } else {
        return 0;
    }
}

u32 cQuestTask::getOriginalCP() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getCP();
}

bool cQuestTask::isClanQuest() const {
    return mTaskParam.getBoardType() == 2;
}

bool cQuestTask::isClanClear() {
    if (mTaskParam.getBoardType() == 2) {
        const u16 orderLimit = mTaskParam.getOrderLimit();
        const u32 clearNum = mTaskParam.getClearNum();
        if (orderLimit != 0) {
            return clearNum >= orderLimit;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

cQuestTaskParam& cQuestTask::getTaskParam() {
    return mTaskParam;
}

nQuest::cTalkData* cQuestTask::getTalkData(u32 npcId) const {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return nullptr;
    }
    return pData->getTalkData(npcId);
}

void cQuestPersonalData::addTalkData(u32 npcId, u32 groupSerial) {
    u32 v0_0 = mTalkData.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mTalkData.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            nQuest::cTalkData* pTalkData = static_cast<nQuest::cTalkData*>(v0_1[static_cast<int>(i0_2)]);
            if (pTalkData->mNpcId == npcId) {
                if (pTalkData != nullptr) {
                    pTalkData->mGroupSerial = groupSerial;
                    return;
                } else {
                    break;
                }
            } else {
                if ((i0_2 + 1u) < v0_0) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    nQuest::cTalkData* t0 = new (16u) nQuest::cTalkData;
    if (t0 != nullptr) {
        t0->mNpcId = npcId;
        t0->mGroupSerial = groupSerial;
        u32 t1 = mTalkData.mLength;
        u32 t2 = mTalkData.mBufsiz;
        if (t1 < t2) {
            mTalkData.mLength = t1 + 1u;
            mTalkData.mpArray[t1] = static_cast<MtObject*>(t0);
        } else {
            void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
            memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
            memcpy(t3, static_cast<const void*>(mTalkData.mpArray), static_cast<size_t>(mTalkData.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTalkData.mpArray));
            mTalkData.mpArray = static_cast<MtObject* *>(t3);
            mTalkData.mBufsiz = t2 + 32u;
            u32 t4 = mTalkData.mLength;
            mTalkData.mLength = t4 + 1u;
            mTalkData.mpArray[t4] = static_cast<MtObject*>(t0);
        }
    }
}

void cQuestTask::removeTalkData(u32 npcId) {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return;
    }
    pData->removeTalkData(npcId);
}

void cQuestTask::resetDispOrderUI() {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return;
    }
    pData->resetDispOrderUI();
}

void cQuestTask::setKeyItemPoint(u32 idx, u32 pt) {
    mTaskParam.setKeyItemPoint(idx, pt);
}

nQuest::RET_DISABLE_ORDER_CONDITION_TYPE cQuestTask::getEnableOrderList() const {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader() && !nQuest::isSoloQuest(mTaskParam.getQuestType()) && !nQuest::isCycleContents(mTaskParam.getQuestType())) {
        if (mBoolMember.check(BOOL_CAN_PROGRESS_LEADER)) {
            return nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
        }
        if (mBoolMember.check(BOOL_HAS_RECIEVED_CAN_PROGRESS_LEADER)) {
            return nQuest::RET_DIS_ORDER_CONDITION_TYPE_CANNOT_PROGRESS_LEADER;
        }
        return nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
    }
    const bool isMain = mTaskParam.getQuestType() == nQuest::QUEST_TYPE_MAIN;
    const bool isSet = mTaskParam.getQuestType() == nQuest::QUEST_TYPE_SET;
    const bool isLight = mTaskParam.getQuestType() == nQuest::QUEST_TYPE_LIGHT;
    const bool isTutorial = mTaskParam.getQuestType() == nQuest::QUEST_TYPE_TUTORIAL;
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        if (isMain || isSet || isLight || isTutorial) {
            return nQuest::RET_DIS_ORDER_CONDITION_TYPE_PARTY_LARGE;
        }
    }
    return mTaskParam.getEnableOrderList();
}

nQuest::QUEST_TYPE cQuestTask::getQuestType() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getQuestType();
}

nQuest::RET_DISABLE_ORDER_CONDITION_TYPE cQuestTask::getEnableOrderListMySelf() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).getEnableOrderList();
}

bool cQuestTask::loadOrderConditionQuest() {
    return mTaskParam.loadOrderConditionQuest();
}

void cQuestTask::updateOrderConditionMsg() {
    mTaskParam.updateOrderConditionMsg();
}

bool cQuestTask::isOrder() const {
    cQuestPersonalData* pData = *(!mTaskParam.checkTaskState(0u) ? (&mpMyData) : (&mpLeaderData));
    if (pData != nullptr) {
        return pData->hasOrdered();
    } else {
        return false;
    }
}

bool cQuestTask::isHelper() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(0u);
}

bool cQuestTask::isMyOrder() const {
    if (mpMyData != nullptr) {
        return mpMyData->hasOrdered();
    } else {
        return false;
    }
}

bool cQuestTask::isWaitDeliver() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(6u);
}

bool cQuestTask::isPreWaitDeliver() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(5u);
}

bool cQuestTask::isDelete() const {
    const bool isErase = mTaskParam.checkTaskState(cQuestTaskParam::TASK_STATE_ERASE);
    return mTaskParam.checkTaskState(cQuestTaskParam::TASK_STATE_FORCE_DELETE) || isErase;
}

bool cQuestTask::isClear() const {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            return mpMyData->isClear();
        } else {
            return false;
        }
    } else {
        return mpLeaderData->isClear();
    }
}

bool cQuestTask::isClearMySelf() const {
    if (mpMyData != nullptr) {
        return mpMyData->isClear();
    } else {
        return false;
    }
}

bool cQuestTask::isCancelMySelf() const {
    if (mpMyData != nullptr) {
        return mpMyData->isCancel();
    } else {
        return false;
    }
}

bool cQuestTask::isReqCancel() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(2u);
}

bool cQuestTask::isWaitOrder() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(8u);
}

void cQuestTask::setHelperCopyMyData(bool isHelp) {
    if (isHelp && mpLeaderData == nullptr && mpMyData != nullptr) {
        mpLeaderData = new (16u) cQuestPersonalData(*mpMyData);
        if (mpLeaderData == nullptr) {
            return;
        }
        mpLeaderData->setParent(this);
        mpLeaderData->setPersonalDataType(PERSONAL_DATA_TYPE_PARTY);
    }
    setHelper(isHelp, true);
}

void cQuestTask::setHelper(bool isHelp, bool isDeletePersonalData) {
    if (isHelper() || !isHelp) {
        isHelper();
    }
    if (isHelp) {
        mTaskParam.resetParam();
        mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_HELPER);
        if (mpLeaderData == nullptr) {
            mpLeaderData = new (16u) cQuestPersonalData();
            if (mpLeaderData != nullptr) {
                mpLeaderData->setParent(this);
                mpLeaderData->setPersonalDataType(PERSONAL_DATA_TYPE_PARTY);
            }
        }
    } else {
        mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_HELPER);
        if (isDeletePersonalData && mpLeaderData != nullptr) {
            delete mpLeaderData;
            mpLeaderData = nullptr;
        }
        cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            if (sQuestManagerExt::getInstance()->getQuestMarkerMgr() != nullptr) {
                sQuestManagerExt::getInstance()->getQuestMarkerMgr()->removeMarker(getScheduleId());
            }
            pData->addMarker();
        }
    }
}

void cQuestTask::setHelper(bool isHelp) {
    setHelper(isHelp, true);
}

void cQuestTask::pushHelper() {
    if (mTaskParam.checkTaskState(0u)) {
        mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_HELPER_OLD);
    } else {
        mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_HELPER_OLD);
    }
}

bool cQuestTask::isHelperOld() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(11u);
}

bool cQuestTask::mustCheckTouchNpc() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(7u);
}

void cQuestTask::setLeaderQuest(bool isLeaderQuest) {
    if (mTaskParam.checkTaskState(cQuestTaskParam::TASK_STATE_LEADER_QUEST) != isLeaderQuest) {
        if (isLeaderQuest) {
            mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_LEADER_QUEST);
        } else {
            mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_LEADER_QUEST);
        }
    }
}

bool cQuestTask::isLeaderQuest() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(10u);
}

bool cQuestTask::isMyMainQuest() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).checkTaskState(9u);
}

bool cQuestTask::isValid() const {
    const bool isMainQuest = getQuestType() == nQuest::QUEST_TYPE_MAIN;
    if (isMainQuest && !isLeaderQuest()) {
        return false;
    }
    if (!mBoolMember.check(BOOL_HAS_RECIEVED_CAN_PROGRESS_LEADER) && !static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader() && !nQuest::isSoloQuest(getQuestType())) {
        return false;
    }
    if (nQuest::isCycleContents(getQuestType())) {
        cCycleQuestSubCategoryManager* pMgr = static_cast<cCycleQuestSubCategoryManager*>(getQuestManager());
        if (pMgr == nullptr) {
            return false;
        }
        return pMgr->isDistEnable();
    }
    return isOrder() || mBoolMember.check(BOOL_IS_DIST_ENABLE);
}

cQuestManagerBase* cQuestTask::getQuestManager() const {
    return mpParent;
}

void cQuestTask::forceDelete() {
    mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_FORCE_DELETE);
}

void cQuestTask::updateState() {
    updateState(false);
}

void cQuestTask::updateState(bool isDeletePersonalData) {
    bool isHelp = false;
    if (mpMyData != nullptr && mpLeaderData != nullptr) {
        isHelp = mpMyData->getProcess(0) == nullptr;
        const bool isSamePurpose = mpMyData->getPurpose() == mpLeaderData->getPurpose();
        if (!isSamePurpose) {
            isHelp = true;
        }
        const bool isWorldSetting = static_cast<const cQuestTaskParam&>(mTaskParam).getQuestType() == nQuest::QUEST_TYPE_WORLD_SETTING;
        if (isWorldSetting) {
            isHelp = !mTaskParam.isTutorialGuide();
        }
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader() && !isMyOrder() && getEnableOrderListMySelf() != nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE) {
            isHelp = true;
        }
        if (static_cast<const cQuestTaskParam&>(mTaskParam).getQuestType() == nQuest::QUEST_TYPE_SET && sQuestManagerExt::getInstance()->isWQUnreleasedArea(getAreaId())) {
            isHelp = true;
        }
    }
    setHelper(isHelp, isDeletePersonalData);
}

void cQuestTask::myMainQuest() {
    mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_MY_MAIN_QUEST);
}

nQuest::QUEST_ID cQuestTask::getQuestId() const {
    return mQuestId;
}

u32 cQuestTask::getQuestIdU32() const {
    nQuest::QUEST_ID frame56(mQuestId);
    return frame56.toU32();
}

u32 cQuestTask::getScheduleIdU32() const {
    nQuest::SCHEDULE_ID frame56(mScheduleId);
    return frame56.toU32();
}

void cQuestTask::overwriteEnemyDieNumForLight(u32 emDieNum) {
    if (mpMyData != nullptr) {
        u32 v0_0 = mpMyData->mProcessList.mLength;
        if (v0_0 != 0) {
            MtObject* * v0_1 = mpMyData->mProcessList.mpArray;
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_1[i0_2]) + 182)) != 0) {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                } else {
                    if (v0_1[i0_2] != nullptr) {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 172) = emDieNum;
                    }
                    return;
                }
            }
        }
    }
}

u32 cQuestTask::getEnemyDieNumForLight() const {
    u32 v2_0;
    if (mpMyData == nullptr) {
        v2_0 = 0;
    } else {
        u32 v0_0 = mpMyData->mProcessList.mLength;
        if (v0_0 == 0) {
            v2_0 = 0;
        } else {
            MtObject* * v0_1 = mpMyData->mProcessList.mpArray;
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_1[i0_2]) + 182)) != 0) {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                } else {
                    if (v0_1[i0_2] == nullptr) {
                        v2_0 = 0;
                    } else {
                        v2_0 = static_cast<cQuestTask::cQuestProcess*>(v0_1[i0_2])->getDieEmNum();
                    }
                    return v2_0;
                }
            }
            v2_0 = 0;
        }
    }
    return v2_0;
}

bool cQuestTask::isSoloQuest() const {
    if (!nQuest::isSoloQuest(mTaskParam.getQuestType())) {
        if (!mTaskParam.isTutorialGuide()) {
            return mBoolMember.check(11u);
        }
    }
    return true;
}

void cQuestTask::setCyclePhaseQuest(bool isCyclePhaseQuest) {
    this->mBoolMember.onoff(cQuestTask::BOOL_IS_CYCLE_PHASE_QUEST, isCyclePhaseQuest);
}

bool cQuestTask::isProgressBonus() const {
    return mTaskParam.getProgressBonusNum() != 0;
}

void cQuestTask::addProcessState(const CQuestProcessState* pProcess, bool isOverWrite) {
    if (!isHelper() && mpLeaderData != nullptr && isOverWrite) {
        if (mpMyData != nullptr) {
            delete mpMyData;
            mpMyData = nullptr;
        }
        mpMyData = mpLeaderData;
        mpLeaderData = nullptr;
        mpMyData->setPersonalDataType(PERSONAL_DATA_TYPE_MYSELF);
    }
    cQuestPersonalData* pPersonalData = getPersonalData(PERSONAL_DATA_TYPE_MYSELF);
    if (pPersonalData != nullptr && pProcess != nullptr) {
        pPersonalData->addProcess(pProcess);
    }
}

void cQuestPersonalData::addProcessForHelper(const CQuestProcessState* pProcessState) {
    if (pProcessState != nullptr) {
        u32 v0_0 = mProcessList.mLength;
        if (v0_0 != 0) {
            u16 v0_4 = pProcessState->m_usProcessNo;
            MtObject* * v0_1 = mProcessList.mpArray;
            for (unsigned int i0_2 = 0;;) {
                MtObject* t0 = v0_1[i0_2];
                if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(t0) + 182)) == v0_4) {
                    if (t0 != nullptr) {
                        static_cast<cQuestTask::cQuestProcess*>(t0)->executeResultCommand();
                        static_cast<cQuestTask::cQuestProcess*>(t0)->updateProcessState(pProcessState);
                        return;
                    } else {
                        break;
                    }
                } else {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        cQuestTask::cQuestProcess* t1 = new (16u) cQuestTask::cQuestProcess(getQuestTask());
        if (t1 != nullptr) {
            t1->mProcessNo = pProcessState->m_usProcessNo;
            u32 t2 = mProcessList.mLength;
            u32 t3 = mProcessList.mBufsiz;
            if (t2 < t3) {
                mProcessList.mLength = t2 + 1u;
                mProcessList.mpArray[t2] = static_cast<MtObject*>(t1);
            } else {
                void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
                memcpy(t4, static_cast<const void*>(mProcessList.mpArray), static_cast<size_t>(mProcessList.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mProcessList.mpArray));
                mProcessList.mpArray = static_cast<MtObject* *>(t4);
                mProcessList.mBufsiz = t3 + 32u;
                u32 t5 = mProcessList.mLength;
                mProcessList.mLength = t5 + 1u;
                mProcessList.mpArray[t5] = static_cast<MtObject*>(t1);
            }
            t1->setupProcessState(pProcessState);
            return;
        }
    }
}

u32 cQuestTask::getBlockNo(u32 processNo) const {
    unsigned int v2_0;
    if (mpMyData == nullptr) {
        v2_0 = 0;
    } else {
        u32 v0_3 = mpMyData->mProcessList.mLength;
        if (v0_3 == 0) {
            v2_0 = 0xFFFFFFFF;
        } else {
            MtObject* * v0_4 = mpMyData->mProcessList.mpArray;
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_4[i0_2]) + 182)) != processNo) {
                    if ((i0_2 + 1u) < v0_3) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                } else {
                    if (v0_4[i0_2] == nullptr) {
                        v2_0 = 0xFFFFFFFF;
                    } else {
                        v2_0 = static_cast<short>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_4[i0_2]) + 180));
                    }
                    return v2_0;
                }
            }
            v2_0 = 0xFFFFFFFF;
        }
    }
    return v2_0;
}

s32 cQuestTask::getPurpose() const {
    if (mpMyData != nullptr) {
        if (mpMyData->mAnnounceLog.mLength != 0) {
            return static_cast<s32>(static_cast<cQuestPersonalData::cQuestPurpose*>(mpMyData->mAnnounceLog.mpArray[mpMyData->mAnnounceLog.mLength - 1u])->getPurposeNo());
        }
    }
    return -1;
}

s32 cQuestTask::getPurposeForParty() const {
    cQuestPersonalData* pPersonalData;
    u32 v1_0;
    if (mpLeaderData != nullptr) {
        pPersonalData = mpLeaderData;
    } else {
        if (mpMyData == nullptr) {
            v1_0 = 0xFFFFFFFF;
            return static_cast<s32>(v1_0);
        } else {
            pPersonalData = mpMyData;
        }
    }
    if (pPersonalData->mAnnounceLog.mLength == 0) {
        v1_0 = 0xFFFFFFFF;
    } else {
        v1_0 = static_cast<cQuestPersonalData::cQuestPurpose*>(pPersonalData->mAnnounceLog.mpArray[pPersonalData->mAnnounceLog.mLength - 1u])->getPurposeNo();
    }
    return static_cast<s32>(v1_0);
}

void cQuestTask::pushPurposeAuto(u32 purposeNo) {
    if (mTaskParam.checkTaskState(0u)) {
        if (mpLeaderData != nullptr) {
            mpLeaderData->pushPurpose(purposeNo);
        }
    } else {
        mpMyData->pushPurpose(purposeNo);
    }
}

void cQuestPersonalData::pushPurpose(u32 purposeNo) {
    cQuestPurpose* pPurpose = new (16) cQuestPurpose(purposeNo);
    if (pPurpose != nullptr) {
        mAnnounceLog.add(pPurpose);
    }
}

void cQuestTask::popPurposeForParty() {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return;
    }
    pData->popPurpose();
}

void cQuestTask::resetPurposeForParty() {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->pushPurpose(0u);
        }
    } else {
        mpLeaderData->pushPurpose(0u);
    }
}

void cQuestTask::incrPurposeForParty() {
    cQuestPersonalData* pData;
    if (mpLeaderData == nullptr) {
        if (mpMyData == nullptr) {
            return;
        } else {
            pData = mpMyData;
        }
    } else {
        pData = mpLeaderData;
    }
    u32 v1_2;
    if (pData->mAnnounceLog.mLength == 0) {
        v1_2 = 0;
    } else {
        v1_2 = static_cast<cQuestPersonalData::cQuestPurpose*>(pData->mAnnounceLog.mpArray[pData->mAnnounceLog.mLength - 1u])->getPurposeNo() + 1u;
    }
    pData->pushPurpose(v1_2);
}

nQuest::cQuestDeliverRequestInfo* cQuestTask::getDeliverRequestInfo() const {
    cQuestPersonalData* t0 = mpLeaderData;
    cQuestPersonalData* v0_1;
    nQuest::cQuestDeliverRequestInfo* v3_0;
    if (t0 != nullptr) {
        v0_1 = t0;
    } else {
        cQuestPersonalData* t1 = mpMyData;
        if (t1 == nullptr) {
            v3_0 = nullptr;
            return v3_0;
        } else {
            v0_1 = t1;
        }
    }
    sTalkManager* t2 = sTalkManager::mpInstance;
    uControl* t3 = t2->getNpcCtrl();
    cQuestProcess* t5 = v0_1->getDeliverProcess(t3);
    if (t5 != nullptr) {
        v3_0 = t5->getDeliverRequestInfo();
    } else {
        u32 v1_0 = v0_1->mProcessList.mLength;
        if (v1_0 == 0) {
            v3_0 = nullptr;
        } else {
            MtObject* * v1_1 = v0_1->mProcessList.mpArray;
            for (unsigned int i1_3 = 0;;) {
                if (static_cast<cQuestTask::cQuestProcess*>(v1_1[i1_3])->getDeliverRequestInfo() != nullptr) {
                    v3_0 = static_cast<cQuestTask::cQuestProcess*>(v1_1[i1_3])->getDeliverRequestInfo();
                    break;
                }
                if ((i1_3 + 1u) < v1_0) {
                    i1_3 = i1_3 + 1u;
                } else {
                    v3_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v3_0;
}

nQuest::cQuestDeliverRequestInfo* cQuestTask::getDeliverRequestInfoMySelf() const {
    cQuestPersonalData* pPersonalData = mpMyData;
    nQuest::cQuestDeliverRequestInfo* b1_0;
    if (pPersonalData == nullptr) {
        b1_0 = nullptr;
    } else {
        sTalkManager* t0 = sTalkManager::mpInstance;
        uControl* t1 = t0->getNpcCtrl();
        cQuestProcess* t3 = pPersonalData->getDeliverProcess(t1);
        if (t3 != nullptr) {
            b1_0 = t3->getDeliverRequestInfo();
        } else {
            u32 v0_0 = pPersonalData->mProcessList.mLength;
            if (v0_0 == 0) {
                b1_0 = nullptr;
            } else {
                MtObject* * v0_1 = pPersonalData->mProcessList.mpArray;
                for (unsigned int i0_3 = 0;;) {
                    if (static_cast<cQuestTask::cQuestProcess*>(v0_1[i0_3])->getDeliverRequestInfo() != nullptr) {
                        b1_0 = static_cast<cQuestTask::cQuestProcess*>(v0_1[i0_3])->getDeliverRequestInfo();
                        break;
                    } else {
                        if ((i0_3 + 1u) < v0_0) {
                            i0_3 = i0_3 + 1u;
                        } else {
                            b1_0 = nullptr;
                            break;
                        }
                    }
                }
            }
        }
    }
    return b1_0;
}

bool cQuestTask::isDeliverNpc(uControl* pCtrl) const {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            return mpMyData->getDeliverProcess(pCtrl) != nullptr;
        } else {
            return false;
        }
    } else {
        return mpLeaderData->getDeliverProcess(pCtrl) != nullptr;
    }
}

s32 cQuestTask::getRequestDeliverProcessNo(uControl* pCtrl) const {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            return static_cast<unsigned short>(mpMyData->getRequestDeliverProcessNo(pCtrl));
        } else {
            return -1;
        }
    } else {
        return static_cast<unsigned short>(mpLeaderData->getRequestDeliverProcessNo(pCtrl));
    }
}

s32 cQuestTask::getLastDecideDeliverBlockNo() const {
    cQuestPersonalData* j0;
    if (mpLeaderData == nullptr) {
        if (mpMyData == nullptr) {
            return -1;
        }
        j0 = mpMyData;
    } else {
        j0 = mpLeaderData;
    }
    return j0->getLastDecideDeliverBlockNo();
}

void cQuestTask::setLastDecideDeliverBlockNo(s32 blockNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->mLastDecideDeliverBlockNo = blockNo;
        }
    } else {
        mpLeaderData->mLastDecideDeliverBlockNo = blockNo;
    }
}

s32 cQuestTask::getCurrentDeliverBlockNo() const {
    cQuestPersonalData* j0;
    if (mpLeaderData == nullptr) {
        if (mpMyData == nullptr) {
            return -1;
        }
        j0 = mpMyData;
    } else {
        j0 = mpLeaderData;
    }
    return j0->getCurrentDeliverBlockNo();
}

void cQuestTask::setCurrentDeliverBlockNo(s32 blockNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->mCurrentDeliverBlockNo = blockNo;
        }
    } else {
        mpLeaderData->mCurrentDeliverBlockNo = blockNo;
    }
}

u32 cQuestTask::getDeliveryItemInfoNum() const {
    return mDeliveryItemArray.mLength;
}

u32 cQuestTask::getDeliveryItemId(u32 idx) const {
    return static_cast<cQuestTask::cDeliveryItemInfo*>(mDeliveryItemArray.mpArray[idx])->getItemId();
}

u32 cQuestTask::getDeliveryItemNum(u32 idx) const {
    return static_cast<cQuestTask::cDeliveryItemInfo*>(mDeliveryItemArray.mpArray[idx])->getItemNum();
}

void cQuestTask::notifyDecideDeliverItem(u32 npcId) {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704)) | 2;
    mDeliverDecideNpcId = npcId;
}

bool cQuestTask::isDecideDeliverItem() const {
    return mBoolMember.check(1u);
}

void cQuestTask::notifyFulfillDeliverItem(u32 npcId) {
    cQuestPersonalData* v0_1;
    if (mpLeaderData != nullptr) {
        v0_1 = mpLeaderData;
    } else {
        if (mpMyData != nullptr) {
            v0_1 = mpMyData;
        } else {
            return;
        }
    }
    u32 v1_8 = v0_1->mProcessList.mLength;
    if (v1_8 != 0) {
        for (unsigned int i1_3 = 0;;) {
            if (v0_1->mProcessList.mpArray[static_cast<int>(i1_3)] != nullptr) {
                static_cast<cQuestTask::cQuestProcess*>(v0_1->mProcessList.mpArray[static_cast<int>(i1_3)])->notifyFulfillDeliverItem(npcId);
            }
            if (v1_8 != (i1_3 + 1u)) {
                i1_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cQuestTask::notifyQuestTimer(u32 timerNo) {
    mTaskParam.endTimer(timerNo);
}

bool cQuestTask::isProgressWaitOrder() const {
    return this->mBoolMember.check(cQuestTask::BOOL_IS_PROGRESS_WAIT_ORDER);
}

void cQuestTask::orderWaitOrder() {
    this->mBoolMember.onoff(cQuestTask::BOOL_IS_PROGRESS_WAIT_ORDER, true);
    this->mBoolMember.onoff(cQuestTask::BOOL_IS_REQ_ORDER_WAIT_ORDER, true);
}

void cQuestTask::offProgressWaitOrder() {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704)) & 254;
}

bool cQuestTask::isFinishedOrderWaitOrder() const {
    return !mBoolMember.check(14);
}

void cQuestTask::callbackStartWaitOrder(u32 processNo) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        mBoolMember.onoff(BOOL_IS_PROGRESS_WAIT_ORDER, false);
        return;
    }
    bool isEnableOrder = getEnableOrderList() == nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
    if (!isEnableOrder) {
        return;
    }
    mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
    mWaitOrderProcessNo = processNo;
    mBoolMember.onoff(BOOL_IS_PROGRESS_WAIT_ORDER, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader() && sQuestManagerExt::getInstance()->isBlankMyOrder());
    if (mBoolMember.check(BOOL_IS_PROGRESS_WAIT_ORDER)) {
        return;
    }
    if (sQuestManagerExt::getInstance()->isBlankLeaderOrder()) {
        return;
    }
    sQuestManagerExt::getInstance()->addWaitOrder(getScheduleId());
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(true) >= 2) {
        sQuestManagerExt::getInstance()->addSystemLog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 209), getQuestId(), nullptr, nullptr, false, 20, false);
    } else {
        sQuestManagerExt::getInstance()->addSystemLog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 50), getQuestId(), nullptr, nullptr, false, 20, false);
    }
}

void cQuestTask::offWaitOrder() {
    mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
    mWaitOrderProcessNo = 0;
    sQuestManagerExt::getInstance()->removeWaitOrder(mScheduleId);
}

void cQuestTask::onWaitOrder() {
    mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_WAIT_ORDER);
}

bool cQuestTask::isFlag(u32 flagNo) const {
    cQuestPersonalData* pData = getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return false;
    }
    // workaround
    return pData->isFlag(flagNo, pData->mQuestFlag);
}

bool cQuestPersonalData::isFlag(u32 flagNo) const {
    if (mQuestFlag.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mQuestFlag.mpArray[i2]) + 8)) == flagNo) {
                return mQuestFlag.mpArray[i2] != nullptr;
            }
            i2 += 1u;
        } while (i2 < mQuestFlag.mLength);
    }
    return false;
}

bool cQuestTask::isMyFlag(u32 flagNo) const {
    u32 v0_0;
    MtObject* * v0_1;
    unsigned int i0_2;
    if (mpMyData != nullptr) {
        v0_0 = mpMyData->mQuestFlag.mLength;
        if (v0_0 == 0) {
            return false;
        } else {
            v0_1 = mpMyData->mQuestFlag.mpArray;
            i0_2 = 0;
        }
    } else {
        return false;
    }
    for (;;) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == flagNo) {
            return v0_1[i0_2] != nullptr;
        } else {
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

bool cQuestTask::isFlagFsm(u32 flagNo) const {
    cQuestPersonalData* pData = getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return false;
    }
    // workaround
    return pData->isFlag(flagNo, pData->mQuestFlagFsm);
}

bool cQuestPersonalData::isFlagFsm(u32 flagNo) const {
    if (mQuestFlagFsm.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mQuestFlagFsm.mpArray[i2]) + 8)) == flagNo) {
                return mQuestFlagFsm.mpArray[i2] != nullptr;
            }
            i2 += 1u;
        } while (i2 < mQuestFlagFsm.mLength);
    }
    return false;
}

bool cQuestTask::isLayoutFlag(u32 flagNo) const {
    cQuestPersonalData* pData = getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return false;
    }
    // workaround
    return pData->isFlag(flagNo, pData->mQuestLayoutFlag);
}

bool cQuestPersonalData::isLayoutFlag(u32 flagNo) const {
    if (mQuestLayoutFlag.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mQuestLayoutFlag.mpArray[i2]) + 8)) == flagNo) {
                return mQuestLayoutFlag.mpArray[i2] != nullptr;
            }
            i2 += 1u;
        } while (i2 < mQuestLayoutFlag.mLength);
    }
    return false;
}

void cQuestTask::onFlagFsm(u32 flagNo) {
    if (mpLeaderData == nullptr) {
        if (mpMyData != nullptr) {
            mpMyData->onFlag(flagNo, mpMyData->mQuestFlagFsm);
        }
    } else {
        mpLeaderData->onFlag(flagNo, mpLeaderData->mQuestFlagFsm);
    }
}

void cQuestTask::onMyFlag(u32 flagNo) {
    if (mpMyData == nullptr) {
        return;
    }
    mpMyData->onFlag(flagNo, mpMyData->mQuestFlag);
}

void cQuestTask::onMyLayoutFlag(u32 flagNo) {
    if (mpMyData == nullptr) {
        return;
    }
    mpMyData->onFlag(flagNo, mpMyData->mQuestLayoutFlag);
}

void cQuestTask::offFlag(u32 flagNo) {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return;
    }
    pData->offFlag(flagNo);
}

void cQuestTask::offLayoutFlag(u32 flagNo) {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData == nullptr) {
        return;
    }
    pData->offLayoutFlag(flagNo);
}

void cQuestTask::offMyFlag(u32 flagNo) {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_MYSELF);
    if (pData == nullptr) {
        return;
    }
    pData->offFlag(flagNo);
}

void cQuestTask::offMyLayoutFlag(u32 flagNo) {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_MYSELF);
    if (pData == nullptr) {
        return;
    }
    pData->offLayoutFlag(flagNo);
}

void cQuestTask::deleteMyFlags() {
    if (mpMyData == nullptr) {
        return;
    }
    mpMyData->deleteFlags();
}

void cQuestTask::deleteFlagFsm() {
    cQuestPersonalData* v0_8 = mpMyData;
    if (v0_8 != nullptr) {
        if (v0_8->mQuestFlagFsm.mLength != 0) {
            u32 v0_0 = v0_8->mQuestFlagFsm.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (v0_8->mQuestFlagFsm.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete v0_8->mQuestFlagFsm.mpArray[i0_3];
                    v1_0 = v0_8->mQuestFlagFsm.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (v0_8->mQuestFlagFsm.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mQuestFlagFsm.mpArray));
        }
        v0_8->mQuestFlagFsm.mpArray = nullptr;
        v0_8->mQuestFlagFsm.mBufsiz = 0;
        v0_8->mQuestFlagFsm.mLength = 0;
    }
    cQuestPersonalData* v4_8 = mpLeaderData;
    if (v4_8 != nullptr) {
        if (v4_8->mQuestFlagFsm.mLength != 0) {
            u32 v4_0 = v4_8->mQuestFlagFsm.mLength;
            unsigned int i4_3 = 0;
            u32 v5_0;
            for (;;) {
                if (v4_8->mQuestFlagFsm.mpArray[i4_3] == nullptr) {
                    v5_0 = v4_0;
                } else {
                    delete v4_8->mQuestFlagFsm.mpArray[i4_3];
                    v5_0 = v4_8->mQuestFlagFsm.mLength;
                }
                if ((i4_3 + 1u) < v5_0) {
                    v4_0 = v5_0;
                    i4_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (v4_8->mQuestFlagFsm.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v4_8->mQuestFlagFsm.mpArray));
        }
        v4_8->mQuestFlagFsm.mpArray = nullptr;
        v4_8->mQuestFlagFsm.mBufsiz = 0;
        v4_8->mQuestFlagFsm.mLength = 0;
    }
}

__attribute__((weak)) void cQuestTask::move() {
    DDON_STUB("cQuestTask::move")
    /* stub */
}

void cQuestTask::loadResource() {
    bool isFinishedLoading = sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(mQuestId);
    if (isFinishedLoading) {
        if (nQuest::isQuestListSet(static_cast<const cQuestTaskParam&>(mTaskParam).getQuestType())) {
            sSetManager::getInstance()->addQuestList(nQuest::QUEST_ID(mQuestId));
        }
        mBoolMember.onoff(BOOL_IS_LOAD_RESOURCE, true);
    }
}

bool cQuestTask::canProgress() const {
    bool t0 = mTaskParam.checkTaskState(0u);
    if ((*(!t0 ? (&mpMyData) : (&mpLeaderData))) != nullptr) {
        if ((*(!t0 ? (&mpMyData) : (&mpLeaderData)))->cQuestPersonalData::hasOrdered()) {
            nQuest::RET_DISABLE_ORDER_CONDITION_TYPE t1 = getEnableOrderList();
            return t1 == nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
        }
    }
    return true;
}

bool cQuestTask::canMove() const {
    if (mTaskParam.checkTaskState(cQuestTaskParam::TASK_STATE_REQUEST_CANCEL)) {
        return false;
    }
    if (isDelete()) {
        return false;
    }
    const bool isStageInit = static_cast<sAreaExt*>(sArea::getInstance())->isStage() && sArea::getInstance()->getArea(2)->isInit();
    if (!isStageInit) {
        return false;
    }
    if (!mBoolMember.check(BOOL_HAS_RECIEVED_CAN_PROGRESS_LEADER) && !static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader() && !nQuest::isSoloQuest(getQuestType())) {
        return false;
    }
    const bool isLightQuest = getQuestType() == nQuest::QUEST_TYPE_LIGHT;
    if (sQuestManagerExt::getInstance()->isJoinLeader() || isLightQuest) {
        return true;
    }
    return false;
}

void cQuestTask::moveProcess() {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    const bool canMove = (!isHelper() || (isHelper() && pData->getPersonalDataType() != PERSONAL_DATA_TYPE_MYSELF)) && pData->hasProcessInitialized();
    if (canMove) {
        pData->move();
    }
    if (pData->isDelete() && pData->getPersonalDataType() != PERSONAL_DATA_TYPE_MYSELF) {
        if (mpLeaderData != nullptr) {
            delete mpLeaderData;
            mpLeaderData = nullptr;
        }
        mpLeaderData = new (16u) cQuestPersonalData();
        if (mpLeaderData != nullptr) {
            mpLeaderData->setParent(this);
            mpLeaderData->setPersonalDataType(PERSONAL_DATA_TYPE_PARTY);
            setHelper(true);
        }
    }
}

void cQuestTask::leaderQuestProgress(u16 processNo, u16 blockNo, u32 characterId) {
    if (mProgressProcessNo != -1) {
        pushLeaderQuestProgress(characterId, processNo, blockNo);
        return;
    }
    cQuestPersonalData* pPersonalData;
    if (mpLeaderData != nullptr) {
        pPersonalData = mpLeaderData;
    } else {
        if (mpMyData == nullptr) {
            return;
        }
        pPersonalData = mpMyData;
    }
    u32 v2_3 = pPersonalData->mProcessList.mLength;
    if (v2_3 == 0) {
        return;
    } else {
        MtObject* * v2_4 = pPersonalData->mProcessList.mpArray;
        for (unsigned int i2_0 = 0;;) {
            MtObject* v5_2 = v2_4[i2_0];
            cQuestProcess* pProcess = static_cast<cQuestProcess*>(v5_2);
            if (pProcess->mProcessNo == processNo) {
                if (v5_2 == nullptr) {
                    return;
                } else {
                    if (static_cast<unsigned int>(blockNo) == static_cast<unsigned int>(static_cast<short>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v5_2) + 180)))) {
                        if (!pProcess->isWaitProgress()) {
                            pProcess->leaderQuestProgress(characterId);
                        }
                    }
                    return;
                    break;
                }
            }
            if ((i2_0 + 1u) < v2_3) {
                i2_0 = i2_0 + 1u;
            } else {
                return;
            }
        }
    }
}

void cQuestPersonalData::move() {
    u32 processNum = mProcessList.length();
    for (u32 i = 0; i < processNum; i++) {
        cQuestTask::cQuestProcess* pProcess = mProcessList[i];
        pProcess->move();
        if (pProcess->mStatus != cQuestTask::cQuestProcess::STATUS_PROCESS_END) {
            continue;
        }
        if (pProcess->mProcessNo == 0) {
            mIsEndProcess0 = true;
        }
        mProcessList.erase(pProcess);
        delete pProcess;
        processNum--;
        i--;
    }
    if (mIsEndProcess0 && mIsClear) {
        if (getQuestTask()->isCallClearAnnounce()) {
            if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_END_CONTENTS) {
                sQuestManagerExt::getInstance()->setEndContentsInfo(getQuestTask()->getQuestId(), mIsClear);
            } else {
                sQuestManagerExt::getInstance()->callQuestAnnounce(getQuestTask(), 1, getQuestTask()->getPurposeForParty(), false, 1);
            }
        }
        if (getQuestTask()->isHelper()) {
            if (getQuestTask()->isMyMainQuest()) {
                getQuestTask()->setLeaderQuest(false);
            } else if (!getQuestTask()->isMyOrder()) {
                getQuestTask()->setErase(true);
            }
        } else {
            getQuestTask()->setErase(true);
        }
        getQuestTask()->mOmTarget.deleteAll(true);
    }
}

bool cQuestTask::hasHint() const {
    return static_cast<const cQuestTaskParam&>(mTaskParam).hasHint();
}

void cQuestTask::buyHint() {
    mTaskParam.buyHint();
    sQuestManagerExt::getInstance()->csLock();
    cQuestEventManager* t1 = sQuestManagerExt::getInstance()->getQuestEventMgr();
    {
        // workaround
        cQuestEventArg t2;
        cQuestEventArg* t3 = static_cast<cQuestEventArg*>(cQuestEventArg::DTI.newInstance());
        if (t3 != nullptr) {
            cQuestEventManager::cEvent* t4 = t1->newInstanceEvent(4, t3);
            if (t4 != nullptr) {
                t1->pushQueue(t4);
            } else {
                delete t3;
            }
        }
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

bool cQuestTask::playsEvent() const {
    return mBoolMember.check(5u);
}

void cQuestTask::setPlaysEvent(bool plays) {
    mBoolMember.onoff(cQuestTask::BOOL_PLAYS_EVENT, plays);
}

u32 cQuestTask::getPrtUniqueId() const {
    cQuestPersonalData* pData;
    u32 v3_0;
    if (mpLeaderData != nullptr) {
        pData = mpLeaderData;
    } else {
        if (mpMyData == nullptr) {
            v3_0 = 0;
            return v3_0;
        } else {
            pData = mpMyData;
        }
    }
    u32 v1_8 = pData->mProcessList.mLength;
    if (v1_8 == 0) {
        v3_0 = 0;
    } else {
        for (unsigned int i1_2 = 0;;) {
            MtObject* * t0 = pData->mProcessList.mpArray;
            MtObject* t1 = t0[i1_2];
            if (t1 != nullptr) {
                u32 t2 = static_cast<cQuestTask::cQuestProcess*>(t1)->getPrtUniqueId();
                if (t2 != 0) {
                    v3_0 = t2;
                    break;
                }
            }
            if ((i1_2 + 1u) < v1_8) {
                i1_2 = i1_2 + 1u;
            } else {
                v3_0 = 0;
                break;
            }
        }
    }
    return v3_0;
}

bool cQuestTask::createTargetEnemyInfo() {
    cQuestPersonalData* v0_8 = mpMyData;
    if (v0_8 != nullptr) {
        u32 v0_9 = v0_8->mProcessList.mLength;
        if (v0_9 != 0) {
            for (unsigned int i0_3 = 0;;) {
                if (v0_8->mProcessList.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                    static_cast<cQuestTask::cQuestProcess*>(v0_8->mProcessList.getBuffer()[static_cast<int>(i0_3)])->createTargetEnemyInfo();
                }
                if (v0_9 != (i0_3 + 1u)) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    cQuestPersonalData* v3_10 = mpLeaderData;
    if (v3_10 != nullptr) {
        u32 v3_9 = v3_10->mProcessList.mLength;
        if (v3_9 != 0) {
            for (unsigned int i3_3 = 0;;) {
                if (v3_10->mProcessList.getBuffer()[static_cast<int>(i3_3)] != nullptr) {
                    static_cast<cQuestTask::cQuestProcess*>(v3_10->mProcessList.getBuffer()[static_cast<int>(i3_3)])->createTargetEnemyInfo();
                }
                if (v3_9 != (i3_3 + 1u)) {
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return true;
}

bool cQuestTask::progresses() const {
    return mProgressProcessNo != -1;
}

void cQuestTask::setCanProgressLeader(bool canProgress) {
    this->mBoolMember.onoff(cQuestTask::BOOL_CAN_PROGRESS_LEADER, canProgress);
    this->mBoolMember.onoff(cQuestTask::BOOL_HAS_RECIEVED_CAN_PROGRESS_LEADER, true);
}

void cQuestTask::resetCanProgressLeader() {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 705) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 705)) & 252;
}

u32 cQuestTask::getKeyId() const {
    return mKeyId;
}

void cQuestTask::requestCancel() {
    cQuestSvReqQuestCancel* pQuestCancel = static_cast<cQuestSvReqQuestCancel*>(cQuestSvRequestManager::pushRequest(cQuestSvReqQuestCancel::DTI));
    if (pQuestCancel != nullptr) {
        pQuestCancel->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&cQuestTask::callbackCancel));
    }
    pQuestCancel->setScheduleId(mScheduleId);
    mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_REQUEST_CANCEL);
}

void cQuestTask::callbackCancel(u32 errorCode) {
    const bool isSucceeded = errorCode == 0;
    mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_REQUEST_CANCEL);
    if (isSucceeded) {
        sQuestManagerExt::getInstance()->getQuestDeliverMgr()->deleteDeliveredInfo(getScheduleId(), 0);
        bool hasOrdered = isMyOrder();
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader() || static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderMemberIndex() < 0 || isSoloQuest()) {
            setErase(true);
        } else {
            cQuestPersonalData* pData = mpMyData;
            if (pData != nullptr) {
                if (!isHelper()) {
                    if (mpLeaderData == nullptr) {
                        mpLeaderData = mpMyData;
                        mpMyData = nullptr;
                        mpLeaderData->setPersonalDataType(PERSONAL_DATA_TYPE_PARTY);
                    }
                    setHelper(true, true);
                } else if (!isOrder() && !isWaitOrder()) {
                    setHelper(false, false);
                    if (mpLeaderData != nullptr && mpLeaderData->mProcessList.size() == 0) {
                        setErase(true);
                    }
                }
                if (mpMyData != nullptr) {
                    delete mpMyData;
                    mpMyData = nullptr;
                }
                mpMyData = new (16u) cQuestPersonalData;
                if (mpMyData != nullptr) {
                    mpMyData->setParent(this);
                    mpMyData->setPersonalDataType(PERSONAL_DATA_TYPE_MYSELF);
                    mpMyData->cancel();
                }
            }
        }
        if (!hasOrdered) {
            if (isWaitOrder()) {
                sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 195), 20, nullptr, true, sQuestManagerExt::getInstance()->getQuestName(getQuestId()), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            }
        } else {
            cContextInstHm* pCtxt = sContextManager::getInstance()->getContextPartyPlayer(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), 0);
            rGUIMessage* pGMD = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog();
            if (pCtxt != nullptr && pGMD != nullptr) {
                MtString charName;
                cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, cContextInterface::getFirstName(pCtxt), cContextInterface::getLastName(pCtxt), nullptr);
                MT_CTSTR message = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMD, 341);
                sChat::getInstance()->addMessage(message, 20, nullptr, true, charName.ptr(), sQuestManagerExt::getInstance()->getQuestName(getQuestId()), 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            }
        }
    } else {
        mErrorCode = errorCode;
        mTaskParam.onTaskState(cQuestTaskParam::TASK_STATE_ERROR);
    }
}

void cQuestTask::resetQuestCancelParam() {
    mTaskParam.offTaskState(cQuestTaskParam::TASK_STATE_REQUEST_CANCEL);
}

void cQuestTask::callbackOrder() {
    if (!isHelper()) {
        if (sGame::getInstance()->mCharData.mCharData.mOption.mIsQuestActiveAuto) {
            if (sQuestManagerExt::getInstance()->isEnableRequestAutoActiveQuest()) {
                sQuestManagerExt::getInstance()->setActiveQuest(getScheduleId());
            }
        }
    }
    orderQuest();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->pushEvent(3, cQuestEventArg());
    sQuestManagerExt::getInstance()->csUnlock();
    // workaround
    if (getQuestType() == nQuest::QUEST_TYPE_MAIN && getQuestId() == nQuest::QUEST_ID(1)) {
    }
}

void cQuestTask::callbackClear() {
    cQuestPersonalData* pData = getPersonalData(PERSONAL_DATA_TYPE_PARTY);
    if (pData != nullptr) {
        pData->clear();
    }
    switch (getQuestType()) {
    case nQuest::QUEST_TYPE_SET:
        sQuestManagerExt::getInstance()->notifyClearSetQuest(getAreaId());
        break;
    case nQuest::QUEST_TYPE_LIGHT:
        sQuestManagerExt::getInstance()->notifyClearLightQuest();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->requestAward(1);
        break;
    case nQuest::QUEST_TYPE_MAIN:
        if (getQuestId() == nQuest::QUEST_ID(1)) {
            sWeatherManager::getInstance()->setPause(false);
            sWeatherManager::getInstance()->setSyncGame(true);
        }
        break;
    default:
        break;
    }
}

void cQuestTask::callbackLeaderCancel() {
    if (mpLeaderData != nullptr) {
        delete mpLeaderData;
        mpLeaderData = nullptr;
    }
    if (isWaitOrder()) {
        sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 195), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, sQuestManagerExt::getInstance()->getQuestName(getQuestId()), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        offWaitOrder();
    }
    if (isMyOrder()) {
        setHelper(true);
    } else {
        setErase(true);
    }
}

void cQuestTask::resetLoginInfo() {
    this->mBoolMember.onoff(cQuestTask::BOOL_IS_LOGIN, true);
    // workaround
    this->mBoolMember.onoff(cQuestTask::BOOL_PLAYS_EVENT, false);
}

void cQuestTask::notifyKilledTargetEnemySetGroup(u32 processNo, u32 flagNo, u32 stageNo, u32 groupNo) {
    cQuestPersonalData* pPersonalData;
    if (mpLeaderData != nullptr) {
        pPersonalData = mpLeaderData;
    } else {
        if (mpMyData != nullptr) {
            pPersonalData = mpMyData;
        } else {
            return;
        }
    }
    u32 v1_2 = pPersonalData->mProcessList.mLength;
    if (v1_2 != 0) {
        MtObject* * v1_3 = pPersonalData->mProcessList.mpArray;
        for (unsigned int i1_4 = 0;;) {
            cQuestProcess* pProcess = static_cast<cQuestProcess*>(v1_3[i1_4]);
            if (pProcess->mProcessNo == processNo) {
                if (pProcess != nullptr) {
                    pProcess->notifyKilledTargetEnemySetGroup(flagNo, stageNo, groupNo);
                }
                return;
            }
            if ((i1_4 + 1u) < v1_2) {
                i1_4 = i1_4 + 1u;
            } else {
                break;
            }
        }
    }
}

void cQuestTask::pushLeaderQuestProgress(u32 characterId, u32 processNo, u32 blockNo) {
    const u32 num = mLeaderQuestProgressQueue.length();
    for (u32 i = 0; i < num; i++) {
        cLeaderQuestProgress* pData = mLeaderQuestProgressQueue[i];
        if (pData != nullptr && pData->mProcessNo == processNo && pData->mBlockNo == blockNo) {
            return;
        }
    }
    cLeaderQuestProgress* pData = new (16) cLeaderQuestProgress(characterId, processNo, blockNo);
    if (pData != nullptr) {
        mLeaderQuestProgressQueue.add(pData);
    }
}

void cQuestTask::onCallClearAnnounce() {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 704)) | 16;
}

void cQuestTask::matchSayMessage() {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 706) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 706)) | 1;
}

void cQuestTask::addOmTargetData(s32 stageNo, s32 groupNo, s32 setNo, u32 questId) {
    cQuestOmTargetData* pOmTarget = new (MtMemoryAllocator::getAllocator(cQuestOmTargetData::DTI)->memAlloc(sizeof(cQuestOmTargetData), 16u, cQuestOmTargetData::DTI.getID())) cQuestOmTargetData();
    if (pOmTarget != nullptr) {
        pOmTarget->mStageNo = stageNo;
        pOmTarget->mGrpNo = groupNo;
        pOmTarget->mSetNo = setNo;
        pOmTarget->mQuestId = questId;
        mOmTarget.add(pOmTarget);
    }
}

void cQuestTask::eraseOmTargetData(s32 stageNo, s32 groupNo, s32 setNo, u32 questId) {
    const u32 targetNum = mOmTarget.length();
    for (u32 i = 0; i < targetNum; i++) {
        cQuestOmTargetData* pOmTarget = mOmTarget[i];
        if (pOmTarget->mStageNo != stageNo) {
            continue;
        }
        if (pOmTarget->mGrpNo != groupNo) {
            continue;
        }
        if (pOmTarget->mSetNo != setNo) {
            continue;
        }
        if (pOmTarget->mQuestId != questId) {
            continue;
        }
        mOmTarget.erase(pOmTarget);
        delete pOmTarget;
        break;
    }
}

bool cQuestTask::isTargetOm(s32 stageNo, s32 groupNo, s32 setNo) const {
    const u32 targetNum = mOmTarget.mLength;
    if (targetNum != 0) {
        s32 v0_1 = setNo;
        s32 v0_2 = groupNo;
        u32 i = 0;
        unsigned int v1_1;
        unsigned int v1_2;
        for (;;) {
            if (static_cast<cQuestOmTargetData*>(mOmTarget.mpArray[i])->mStageNo == stageNo) {
                if (static_cast<cQuestOmTargetData*>(mOmTarget.mpArray[i])->mGrpNo == v0_2) {
                    if (static_cast<cQuestOmTargetData*>(mOmTarget.mpArray[i])->mSetNo == v0_1) {
                        u32 t0 = static_cast<cQuestOmTargetData*>(mOmTarget.mpArray[i])->mQuestId;
                        if (t0 == nQuest::INVALID_QUEST_ID.nQuest::QUEST_ID::operator unsigned int()) {
                            return true;
                        }
                        v1_1 = setNo;
                    } else {
                        v1_1 = v0_1;
                    }
                } else {
                    v1_1 = v0_1;
                }
            } else {
                v1_1 = v0_1;
            }
            v1_2 = v0_2;
            if ((i + 1u) < targetNum) {
                v0_1 = v1_1;
                v0_2 = v1_2;
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

bool cQuestTask::isTargetOm(s32 stageNo, s32 groupNo, s32 setNo, u32 questSeq) const {
    const u32 targetNum = mOmTarget.length();
    for (u32 i = 0; i < targetNum; i++) {
        cQuestOmTargetData* pOmTarget = mOmTarget[i];
        if (pOmTarget->mStageNo != stageNo) {
            continue;
        }
        if (pOmTarget->mGrpNo != groupNo) {
            continue;
        }
        if (pOmTarget->mSetNo != setNo) {
            continue;
        }
        if (sQuestManagerExt::getInstance()->getQuestSeq(nQuest::QUEST_ID(pOmTarget->mQuestId)) == questSeq) {
            return true;
        }
    }
    return false;
}

void cQuestTask::notifyNoticeInfo(nDDOUtility::cBitSet<64> noticeInfo, sQuestManagerExt::cTouchOmInfo* touchOmInfo, u32* pClearSetQuestAreaId) {
    for (u32 i = 0; i < QuestNoticeInfo::AR_NUM; i++) {
        mNoticeInfo.toArrayPtr()[i] |= noticeInfo.getArrayData(i);
    }
    if (touchOmInfo != nullptr) {
        bool sameOm = mpTouchOmInfo != nullptr && touchOmInfo->getUniqueId() == mpTouchOmInfo->getUniqueId();
        if (!sameOm) {
            if (mpTouchOmInfo != nullptr) {
                delete mpTouchOmInfo;
                mpTouchOmInfo = nullptr;
            }
            mpTouchOmInfo = new (16u) sQuestManagerExt::cTouchOmInfo(*touchOmInfo);
        }
    } else if (mpTouchOmInfo != nullptr) {
        delete mpTouchOmInfo;
        mpTouchOmInfo = nullptr;
    }
    if (pClearSetQuestAreaId != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            if (pClearSetQuestAreaId[i] != 0) {
                mClearSetQuestAreaId[mClearSetQuestAreaIdRefIdx] = pClearSetQuestAreaId[i];
                mClearSetQuestAreaIdRefIdx++;
                if (mClearSetQuestAreaIdRefIdx >= 4) {
                    mClearSetQuestAreaIdRefIdx = 0;
                }
            }
        }
    }
}

u32 cQuestTask::getTargetEnemyGroupNum() const {
    return mEnemyGroupIdArray.mLength;
}

u32 cQuestTask::getTargetEnemyGroupId(u32 idx) const {
    if (idx < mEnemyGroupIdArray.mLength) {
        return static_cast<cQuestTask::cEnemyGroupInfo*>(mEnemyGroupIdArray.mpArray[idx])->getEnemyGroupId();
    } else {
        return 0;
    }
}

u32 cQuestTask::getTargetEnemyLevel(u32 idx) const {
    if (idx < mEnemyGroupIdArray.mLength) {
        if (mEnemyGroupIdArray.mpArray[idx] != nullptr) {
            return static_cast<cQuestTask::cEnemyGroupInfo*>(mEnemyGroupIdArray.mpArray[idx])->getEnemyLevel();
        }
    }
    return 0;
}

bool cQuestTask::createTargetEnemyInfo(u32 flagNo, nQuest::TargetEnemyInfoArray& targetEnemyInfo) {
    if (mEnemyGroupIdArray.length() == 0 || mLayoutFlagArray.length() == 0) {
        return false;
    }
    if (targetEnemyInfo.length() == 0) {
        targetEnemyInfo.setIsValid(false);
    }
    const u32 flagNum = mLayoutFlagArray.length();
    for (u32 i = 0; i < flagNum; i++) {
        cQuestTask::cLayoutFlagInfo* pFlagInfo = mLayoutFlagArray[i];
        if (pFlagInfo != nullptr) {
            if (pFlagInfo->mFlagNo == flagNo) {
                const u32 setNum = pFlagInfo->mSetInfoList.length();
                for (u32 j = 0; j < setNum; j++) {
                    cQuestTask::cLayoutFlagInfo::cSetInfo* pSetInfo = pFlagInfo->mSetInfoList[j];
                    if (pSetInfo != nullptr) {
                        targetEnemyInfo.add(new (16) nQuest::cTargetEnemyInfo(pSetInfo->mStageNo, pSetInfo->mGroupId));
                        targetEnemyInfo.setIsValid(true);
                    }
                }
                break;
            }
        }
    }
    return true;
}

void cQuestTask::removeLeaderQuestProgress(u32 processNo, u32 blockNo) {
    u32 i = 0;
    u32 num = mLeaderQuestProgressQueue.length();
    while (i < num) {
        cLeaderQuestProgress* pData = mLeaderQuestProgressQueue[i];
        if (pData == nullptr) {
            i++;
            continue;
        }
        if (pData->getProcessNo() != processNo) {
            i++;
            continue;
        }
        if (pData->getBlockNo() > blockNo) {
            i++;
            continue;
        }
        mLeaderQuestProgressQueue.erase(pData);
        delete pData;
        num--;
    }
    if (num == 0) {
        mLeaderQuestProgressQueue.clear(true);
    }
}

cQuestTask::cQuestTask() : mpTouchOmInfo(nullptr), mpMyData(new (16u) cQuestPersonalData()), mpLeaderData(nullptr), mpParent(nullptr), mQuestId(nQuest::INVALID_QUEST_ID), mScheduleId(nQuest::INVALID_SCHEDULE_ID), mDeliverDecideNpcId(0u), mKeyId(0u), mErrorCode(0u), mNextProgressTime(0.0f), mErrorNum(0u), mProgressProcessNo(-1), mClearSetQuestAreaIdRefIdx(0u), mWaitOrderProcessNo(0u) {
    for (u32 i = 0; i < 4; i++) {
        mClearSetQuestAreaId[i] = 0u;
    }
    mpMyData->setPersonalDataType(PERSONAL_DATA_TYPE_MYSELF);
    mTaskParam.setQuestType(nQuest::QUEST_TYPE_MANAGER_NUM);
    mpMyData->setParent(this);
    mBoolMember.onoff(BOOL_IS_LOGIN, true);
    mBoolMember.onoff(BOOL_CAN_PROGRESS_OLD, true);
    mBoolMember.onoff(BOOL_IS_DIST_ENABLE, true);
    mBoolMember.onoff(BOOL_IS_LOGIN_FIRST, true);
}

cQuestTask::cQuestTask(cQuestManagerBase* pParent, u32 questType, nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, u32 keyId) : mpTouchOmInfo(nullptr), mpMyData(new (16u) cQuestPersonalData()), mpLeaderData(nullptr), mpParent(pParent), mQuestId(questId), mScheduleId(scheduleId), mDeliverDecideNpcId(0u), mKeyId(keyId), mErrorCode(0u), mNextProgressTime(0.0f), mErrorNum(0u), mProgressProcessNo(-1), mClearSetQuestAreaIdRefIdx(0u), mWaitOrderProcessNo(0u) {
    for (u32 i = 0; i < 4; i++) {
        mClearSetQuestAreaId[i] = 0u;
    }
    mpMyData->setPersonalDataType(PERSONAL_DATA_TYPE_MYSELF);
    mTaskParam.setQuestType(static_cast<nQuest::QUEST_TYPE>(questType));
    mpMyData->setParent(this);
    mBoolMember.onoff(BOOL_IS_LOGIN, true);
    mBoolMember.onoff(BOOL_CAN_PROGRESS_OLD, true);
    mBoolMember.onoff(BOOL_IS_DIST_ENABLE, true);
    mBoolMember.onoff(BOOL_IS_LOGIN_FIRST, true);
}

cQuestTask::~cQuestTask() {
    offWaitOrder();
    mOmTarget.deleteAll(true);
    mLeaderQuestProgressQueue.deleteAll(true);
    if (!mBoolMember.check(BOOL_IS_PROGRESS_WAIT_ORDER)) {
        sQuestManagerExt::getInstance()->removeWaitOrder(getScheduleId());
    }
    if (sQuestManagerExt::getInstance()->getQuestMarkerMgr() != nullptr) {
        sQuestManagerExt::getInstance()->getQuestMarkerMgr()->releaseQuestSetMarker(getQuestId());
        sQuestManagerExt::getInstance()->getQuestMarkerMgr()->removeMarker(getScheduleId());
    }
    mEnemyGroupIdArray.deleteAll(true);
    mLayoutFlagArray.deleteAll(true);
    mDeliveryItemArray.deleteAll(true);
    if (mpMyData != nullptr) {
        delete mpMyData;
        mpMyData = nullptr;
    }
    if (mpLeaderData != nullptr) {
        delete mpLeaderData;
        mpLeaderData = nullptr;
    }
    if (mpTouchOmInfo != nullptr) {
        delete mpTouchOmInfo;
        mpTouchOmInfo = nullptr;
    }
    sQuestManagerExt::getInstance()->deleteFuncChkData(getScheduleId());
    sQuestManagerExt::getInstance()->removeCheckSayMessage(getQuestId());
}

void cQuestTask::createProperty(MtPropertyList& s) {
}

MtObject* cQuestTask::cEnemyGroupInfo::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cEnemyGroupInfo;
}

cQuestTask::cEnemyGroupInfo::~cEnemyGroupInfo() {
}

void cQuestTask::cEnemyGroupInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnemyGroupId", &mEnemyGroupId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnemyLevel", &mEnemyLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsPartyRecommanded", &mIsPartyRecommanded, 0u, 0u);
}

MtObject* cQuestTask::cLayoutFlagInfo::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cLayoutFlagInfo;
}

cQuestTask::cLayoutFlagInfo::cLayoutFlagInfo(u32 flagNo, MtTypedArray<CDataQuestSetInfo>& setInfoList) : mFlagNo(flagNo) {
    u32 len = setInfoList.length();
    for (u32 i = 0; i < len; i++) {
        mSetInfoList.add(new (16u) cSetInfo(setInfoList[i]->m_unGroupId, setInfoList[i]->m_unStageNo));
    }
}

cQuestTask::cLayoutFlagInfo::~cLayoutFlagInfo() {
    if (mSetInfoList.mLength != 0) {
        u32 v0_0 = mSetInfoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSetInfoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSetInfoList.mpArray[i0_3];
                v1_0 = mSetInfoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSetInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetInfoList.mpArray));
    }
    mSetInfoList.mpArray = nullptr;
    mSetInfoList.mBufsiz = 0;
    mSetInfoList.mLength = 0;
}

void cQuestTask::cLayoutFlagInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mFlagNo", &mFlagNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetInfoList", static_cast<MtObject*>(&mSetInfoList), 0u, 0u);
}

MtObject* cQuestTask::cLayoutFlagInfo::cSetInfo::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cLayoutFlagInfo::cSetInfo;
}

cQuestTask::cLayoutFlagInfo::cSetInfo::~cSetInfo() {
}

void cQuestTask::cLayoutFlagInfo::cSetInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mGroupId", &mGroupId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
}

MtObject* cQuestPersonalData::MyDTI::newInstance() const {
    return new (16u) cQuestPersonalData;
}

cQuestTask::cQuestProcess* cQuestPersonalData::getDeliverProcess(uControl* pCtrl) const {
    MtObject* v5_0;
    if (pCtrl == nullptr) {
        v5_0 = nullptr;
    } else {
        const u32 processNum = mProcessList.mLength;
        if (processNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                const nQuest::cDeliverTargetInfo* t0 = static_cast<cQuestTask::cQuestProcess*>(mProcessList.mpArray[i0_3])->getDeliverTargetInfo();
                if (t0 != nullptr) {
                    u32 t1 = t0->getStageNo();
                    if ((pCtrl->mLayout.mLayoutId.mLayoutID & 1023u) == t1) {
                        if (t0->isQuestSet()) {
                            if ((pCtrl->mUnitParam & 7u) == 7) {
                                u32 t2 = t0->getGroupNo();
                                if ((pCtrl->mLayout.mLayoutId.mLayoutID >> 10) == t2) {
                                    u32 t3 = t0->getSetNo();
                                    if (pCtrl->mLayout.mSetNo == static_cast<int>(t3)) {
                                        v5_0 = mProcessList.mpArray[i0_3];
                                        return static_cast<cQuestTask::cQuestProcess*>(v5_0);
                                    }
                                }
                            }
                        } else {
                            u32 t4 = t0->getNpcId();
                            if (t4 == static_cast<unsigned int>(pCtrl->getNpcId())) {
                                v5_0 = mProcessList.mpArray[i0_3];
                                return static_cast<cQuestTask::cQuestProcess*>(v5_0);
                            }
                        }
                    }
                }
                if ((i0_3 + 1u) < processNum) {
                    i0_3 = i0_3 + 1u;
                } else {
                    break;
                }
            }
        }
        const u32 npcId = pCtrl->getNpcId();
        if (processNum == 0) {
            v5_0 = nullptr;
        } else {
            MtObject* * v3_1 = mProcessList.mpArray;
            for (unsigned int i3_3 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_3]) + 176)) != npcId) {
                    if ((i3_3 + 1u) < processNum) {
                        i3_3 = i3_3 + 1u;
                    } else {
                        break;
                    }
                } else {
                    v5_0 = v3_1[i3_3];
                    return static_cast<cQuestTask::cQuestProcess*>(v5_0);
                }
            }
            v5_0 = nullptr;
        }
    }
    return static_cast<cQuestTask::cQuestProcess*>(v5_0);
}

void cQuestPersonalData::onFlag(u32 flagNo, cQuestPersonalData::QuestFlagArray& flags) {
    if (isFlag(flagNo, flags)) {
        return;
    }
    cQuestFlag* pFlag = new (16) cQuestFlag(flagNo);
    if (pFlag != nullptr) {
        flags.add(pFlag);
    }
}

cQuestPersonalData::cQuestPersonalData(const cQuestPersonalData& obj) : mpParent(obj.mpParent), mPersonalDataType(obj.mPersonalDataType), mLastDecideDeliverBlockNo(obj.mLastDecideDeliverBlockNo), mCurrentDeliverBlockNo(obj.mCurrentDeliverBlockNo), mIsEndProcess0(obj.mIsEndProcess0), mIsClear(obj.mIsClear), mIsCancel(obj.mIsCancel), mIsOrder(obj.mIsOrder) {
    {
        const u32 num = obj.mProcessList.length();
        for (u32 i = 0; i < num; i++) {
            cQuestTask::cQuestProcess* pSrc = obj.mProcessList[i];
            if (pSrc == nullptr) {
                continue;
            }
            cQuestTask::cQuestProcess* pDest = new (16u) cQuestTask::cQuestProcess(*pSrc);
            mProcessList.add(pDest);
        }
        mProcessList.setAutoDelete(obj.mProcessList.isAutoDelete());
    }
    {
        const u32 num = obj.mAnnounceLog.length();
        for (u32 i = 0; i < num; i++) {
            cQuestPersonalData::cQuestPurpose* pSrc = obj.mAnnounceLog[i];
            if (pSrc == nullptr) {
                continue;
            }
            cQuestPersonalData::cQuestPurpose* pDest = new (16u) cQuestPersonalData::cQuestPurpose(*pSrc);
            mAnnounceLog.add(pDest);
        }
        mAnnounceLog.setAutoDelete(obj.mAnnounceLog.isAutoDelete());
    }
    {
        const u32 num = obj.mTalkData.length();
        for (u32 i = 0; i < num; i++) {
            nQuest::cTalkData* pSrc = obj.mTalkData[i];
            if (pSrc == nullptr) {
                continue;
            }
            nQuest::cTalkData* pDest = new (16u) nQuest::cTalkData(*pSrc);
            mTalkData.add(pDest);
        }
        mTalkData.setAutoDelete(obj.mTalkData.isAutoDelete());
    }
    {
        const u32 num = obj.mQuestFlag.length();
        for (u32 i = 0; i < num; i++) {
            cQuestPersonalData::cQuestFlag* pSrc = obj.mQuestFlag[i];
            if (pSrc == nullptr) {
                continue;
            }
            cQuestPersonalData::cQuestFlag* pDest = new (16u) cQuestPersonalData::cQuestFlag(*pSrc);
            mQuestFlag.add(pDest);
        }
        mQuestFlag.setAutoDelete(obj.mQuestFlag.isAutoDelete());
    }
    {
        const u32 num = obj.mQuestFlagFsm.length();
        for (u32 i = 0; i < num; i++) {
            cQuestPersonalData::cQuestFlag* pSrc = obj.mQuestFlagFsm[i];
            if (pSrc == nullptr) {
                continue;
            }
            cQuestPersonalData::cQuestFlag* pDest = new (16u) cQuestPersonalData::cQuestFlag(*pSrc);
            mQuestFlagFsm.add(pDest);
        }
        mQuestFlagFsm.setAutoDelete(obj.mQuestFlagFsm.isAutoDelete());
    }
    {
        const u32 num = obj.mQuestLayoutFlag.length();
        for (u32 i = 0; i < num; i++) {
            cQuestPersonalData::cQuestFlag* pSrc = obj.mQuestLayoutFlag[i];
            if (pSrc == nullptr) {
                continue;
            }
            cQuestPersonalData::cQuestFlag* pDest = new (16u) cQuestPersonalData::cQuestFlag(*pSrc);
            mQuestLayoutFlag.add(pDest);
        }
        mQuestLayoutFlag.setAutoDelete(obj.mQuestLayoutFlag.isAutoDelete());
    }
}

cQuestPersonalData::~cQuestPersonalData() {
    if (mTalkData.mLength != 0) {
        u32 v0_0 = mTalkData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTalkData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTalkData.mpArray[i0_3];
                v1_0 = mTalkData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTalkData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTalkData.mpArray));
    }
    mTalkData.mpArray = nullptr;
    mTalkData.mBufsiz = 0;
    mTalkData.mLength = 0;
    if (mProcessList.mLength != 0) {
        u32 v3_0 = mProcessList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mProcessList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mProcessList.mpArray[i3_3];
                v4_0 = mProcessList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mProcessList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mProcessList.mpArray));
    }
    mProcessList.mpArray = nullptr;
    mProcessList.mBufsiz = 0;
    mProcessList.mLength = 0;
    if (mAnnounceLog.mLength != 0) {
        u32 v6_0 = mAnnounceLog.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mAnnounceLog.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mAnnounceLog.mpArray[i6_3];
                v7_0 = mAnnounceLog.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAnnounceLog.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAnnounceLog.mpArray));
    }
    mAnnounceLog.mpArray = nullptr;
    mAnnounceLog.mBufsiz = 0;
    mAnnounceLog.mLength = 0;
    if (mQuestFlag.mLength != 0) {
        u32 v9_0 = mQuestFlag.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mQuestFlag.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mQuestFlag.mpArray[i9_3];
                v10_0 = mQuestFlag.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestFlag.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestFlag.mpArray));
    }
    mQuestFlag.mpArray = nullptr;
    mQuestFlag.mBufsiz = 0;
    mQuestFlag.mLength = 0;
    if (mQuestFlagFsm.mLength != 0) {
        u32 v12_0 = mQuestFlagFsm.mLength;
        unsigned int i12_3 = 0;
        u32 v13_0;
        for (;;) {
            if (mQuestFlagFsm.mpArray[i12_3] == nullptr) {
                v13_0 = v12_0;
            } else {
                delete mQuestFlagFsm.mpArray[i12_3];
                v13_0 = mQuestFlagFsm.mLength;
            }
            if ((i12_3 + 1u) < v13_0) {
                v12_0 = v13_0;
                i12_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestFlagFsm.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestFlagFsm.mpArray));
    }
    mQuestFlagFsm.mpArray = nullptr;
    mQuestFlagFsm.mBufsiz = 0;
    mQuestFlagFsm.mLength = 0;
    if (mQuestLayoutFlag.mLength != 0) {
        u32 v15_0 = mQuestLayoutFlag.mLength;
        unsigned int i15_3 = 0;
        u32 v16_0;
        for (;;) {
            if (mQuestLayoutFlag.mpArray[i15_3] == nullptr) {
                v16_0 = v15_0;
            } else {
                delete mQuestLayoutFlag.mpArray[i15_3];
                v16_0 = mQuestLayoutFlag.mLength;
            }
            if ((i15_3 + 1u) < v16_0) {
                v15_0 = v16_0;
                i15_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestLayoutFlag.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestLayoutFlag.mpArray));
    }
    mQuestLayoutFlag.mpArray = nullptr;
    mQuestLayoutFlag.mBufsiz = 0;
    mQuestLayoutFlag.mLength = 0;
}

void cQuestPersonalData::createProperty(MtPropertyList& s) {
}

MtObject* cQuestTask::cDeliveryItemInfo::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cDeliveryItemInfo;
}

cQuestTask::cDeliveryItemInfo::~cDeliveryItemInfo() {
}

MtObject* cQuestPersonalData::cQuestPurpose::MyDTI::newInstance() const {
    return new (16u) cQuestPersonalData::cQuestPurpose;
}

cQuestPersonalData::cQuestPurpose::~cQuestPurpose() {
}

void cQuestPersonalData::cQuestPurpose::createProperty(MtPropertyList& s) {
}

MtObject* cQuestPersonalData::cQuestFlag::MyDTI::newInstance() const {
    return new (16u) cQuestPersonalData::cQuestFlag;
}

cQuestPersonalData::cQuestFlag::~cQuestFlag() {
}

void cQuestPersonalData::cQuestFlag::createProperty(MtPropertyList& s) {
}

MtObject* cQuestTask::cLeaderQuestProgress::MyDTI::newInstance() const {
    return new (16u) cQuestTask::cLeaderQuestProgress;
}

cQuestTask::cLeaderQuestProgress::~cLeaderQuestProgress() {
}

const MtDTI& cQuestPersonalData::getDTI() const {
    return cQuestPersonalData::DTI;
}

const MtDTI& cQuestTask::cLeaderQuestProgress::getDTI() const {
    return cQuestTask::cLeaderQuestProgress::DTI;
}

const MtDTI& cQuestTask::getDTI() const {
    return cQuestTask::DTI;
}

const MtDTI& cQuestTask::cEnemyGroupInfo::getDTI() const {
    return cQuestTask::cEnemyGroupInfo::DTI;
}

const MtDTI& cQuestTask::cLayoutFlagInfo::getDTI() const {
    return cQuestTask::cLayoutFlagInfo::DTI;
}

const MtDTI& cQuestTask::cLayoutFlagInfo::cSetInfo::getDTI() const {
    return cQuestTask::cLayoutFlagInfo::cSetInfo::DTI;
}

const MtDTI& cQuestPersonalData::cQuestPurpose::getDTI() const {
    return cQuestPersonalData::cQuestPurpose::DTI;
}

const MtDTI& cQuestPersonalData::cQuestFlag::getDTI() const {
    return cQuestPersonalData::cQuestFlag::DTI;
}

const MtDTI& cQuestTask::cDeliveryItemInfo::getDTI() const {
    return cQuestTask::cDeliveryItemInfo::DTI;
}

const MtDTI& cQuestTask::cQuestOmTargetData::getDTI() const {
    return cQuestTask::cQuestOmTargetData::DTI;
}

inline cQuestTask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::MyDTI cQuestTask::DTI("cQuestTask", &::MtObject::DTI, 776ul, 0u, 0u);

inline cQuestTask::cQuestOmTargetData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cQuestOmTargetData::MyDTI cQuestTask::cQuestOmTargetData::DTI("cQuestTask::cQuestOmTargetData", &::MtObject::DTI, 24ul, 0u, 0u);

inline cQuestTask::cEnemyGroupInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cEnemyGroupInfo::MyDTI cQuestTask::cEnemyGroupInfo::DTI("cQuestTask::cEnemyGroupInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline cQuestTask::cLayoutFlagInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cLayoutFlagInfo::MyDTI cQuestTask::cLayoutFlagInfo::DTI("cQuestTask::cLayoutFlagInfo", &::MtObject::DTI, 48ul, 0u, 0u);

inline cQuestTask::cLayoutFlagInfo::cSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cLayoutFlagInfo::cSetInfo::MyDTI cQuestTask::cLayoutFlagInfo::cSetInfo::DTI("cQuestTask::cLayoutFlagInfo::cSetInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline cQuestPersonalData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPersonalData::MyDTI cQuestPersonalData::DTI("cQuestPersonalData", &::MtObject::DTI, 224ul, 0u, 0u);

inline cQuestTask::cDeliveryItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cDeliveryItemInfo::MyDTI cQuestTask::cDeliveryItemInfo::DTI("cQuestTask::cDeliveryItemInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline cQuestPersonalData::cQuestPurpose::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPersonalData::cQuestPurpose::MyDTI cQuestPersonalData::cQuestPurpose::DTI("cQuestPersonalData::cQuestPurpose", &::MtObject::DTI, 16ul, 0u, 0u);

inline cQuestPersonalData::cQuestFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPersonalData::cQuestFlag::MyDTI cQuestPersonalData::cQuestFlag::DTI("cQuestPersonalData::cQuestFlag", &::MtObject::DTI, 16ul, 0u, 0u);

inline cQuestTask::cLeaderQuestProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cLeaderQuestProgress::MyDTI cQuestTask::cLeaderQuestProgress::DTI("cQuestTask::cLeaderQuestProgress", &::MtObject::DTI, 24ul, 0u, 0u);

inline cQuestTask::PERSONAL_DATA_TYPE cQuestPersonalData::getPersonalDataType() const {
    return mPersonalDataType;
}

template MtTypedArray<cQuestTask::cDeliveryItemInfo>::~MtTypedArray();

template MtTypedArray<cQuestTask::cLeaderQuestProgress>::~MtTypedArray();

template MtTypedArray<cQuestTask::cEnemyGroupInfo>::~MtTypedArray();

template MtTypedArray<cQuestTask::cLayoutFlagInfo>::~MtTypedArray();

template MtTypedArray<cQuestTask::cQuestOmTargetData>::~MtTypedArray();

template MtTypedArray<cQuestTask::cLayoutFlagInfo::cSetInfo>::~MtTypedArray();

template MtTypedArray<cQuestPersonalData::cQuestFlag>::~MtTypedArray();

template MtTypedArray<nQuest::cTalkData>::~MtTypedArray();

template MtTypedArray<cQuestPersonalData::cQuestPurpose>::~MtTypedArray();

template MtTypedArray<cQuestTask::cQuestProcess>::~MtTypedArray();

