// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cLightQuestManager.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "cQuestManagerBase.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cLightQuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightQuestManager::MyDTI cLightQuestManager::DTI("cLightQuestManager", &::cQuestManagerBase::DTI, 104ul, 0u, 0u);

inline cLightQuestManager::cLightQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightQuestManager::cLightQuestInfo::MyDTI cLightQuestManager::cLightQuestInfo::DTI("cLightQuestManager::cLightQuestInfo", &::MtObject::DTI, 72ul, 0u, 0u);

MtObject* cLightQuestManager::MyDTI::newInstance() const {
    return new (16u) cLightQuestManager;
}

void* cLightQuestManager::operator new(size_t sz, u32 align) {
    return cLightQuestManager::getAllocator()->memAlloc(sz, align, cLightQuestManager::DTI.getID());
}

cLightQuestManager::cLightQuestInfo* cLightQuestManager::getLightQuestInfo(nQuest::SCHEDULE_ID scheduleId) const {
    const u32 infoNum = mLightQuestInfo.length();
    for (u32 i = 0; i < infoNum; i++) {
        cLightQuestInfo* pInfo = mLightQuestInfo[i];
        if (pInfo->mScheduleId != scheduleId) {
            continue;
        }
        return pInfo;
    }
    return nullptr;
}

cLightQuestManager::cLightQuestInfo* cLightQuestManager::getLightQuestInfo(nQuest::QUEST_ID questId) const {
    const u32 infoNum = mLightQuestInfo.length();
    for (u32 i = 0; i < infoNum; i++) {
        cLightQuestInfo* pInfo = mLightQuestInfo[i];
        if (pInfo->mQuestId != questId) {
            continue;
        }
        return pInfo;
    }
    return nullptr;
}

u32 cLightQuestManager::getLightQuestTargetNumNow(nQuest::SCHEDULE_ID scheduleId) const {
    cLightQuestInfo* pInfo = getLightQuestInfo(scheduleId);
    if (pInfo == nullptr) {
        return 0;
    }
    
    if (pInfo->mEnemyGroupId != 0) {
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(scheduleId);
        if (pTask != nullptr) {
            return pTask->getEnemyDieNumForLight();
        }
        return 0;
    }
    
    u32 destNum = 0;
    CommonU32Vec storageList;
    storageList.setAutoDelete(true);
    sItemManager::getInstance()->getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE_DELIVER, storageList);
    for (u32 i = 0; i < storageList.length(); i++) {
        nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(storageList.at(i)->m_unvalue);
        if (sItemManager::getInstance()->isInGameLimitBagType(storageType, sItemManager::LIMIT_TYPE_OUT)) {
            sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(storageType);
            if (pBag != nullptr) {
                destNum += pBag->getItemTotalNum(pInfo->mItemId);
            }
        }
    }
    if (destNum > pInfo->mNum) {
        destNum = pInfo->mNum;
    }
    return destNum;
}

bool cLightQuestManager::isFinishedQuesetOrder() const {
    return !mIsReqOrderQuest;
}

void cLightQuestManager::move() {
    this->cQuestManagerBase::move();
}

void cLightQuestManager::getQuestList() {
    const u32 questNum = getQuestNum();
    if (questNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            cQuestTask* t0 = getQuestTask(i0_3);
            if (!t0->isOrder()) {
                t0->forceDelete();
            }
            if (questNum != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (sQuestManagerExt::getInstance()->isEnableLightQuest()) {
        this->cQuestManagerBase::getQuestList();
        cQuestSvRequest* t1 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetLightQuestList::DTI);
        if (t1 != nullptr) {
            cQuestSvReqGetLightQuestList* pGetLightQuestList = static_cast<cQuestSvReqGetLightQuestList*>(t1);
            t1->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cLightQuestManager::callbackGetLightQuestList));
            pGetLightQuestList->mBoardId = mQuestBoardBaseId;
            return;
        }
        cQuestSvReqGetLightQuestList* pGetLightQuestList = static_cast<cQuestSvReqGetLightQuestList*>(t1);
        pGetLightQuestList->mBoardId = mQuestBoardBaseId;
    }
}

void cLightQuestManager::callbackGetLightQuestList(u32 errorCode) {
    const bool isSucceeded = (errorCode == nError::ERROR_CODE_SUCCESS);
    mIsReqGetQuestList = false;
    if (!isSucceeded) {
        return;
    }
    nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES* packet = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestListPacket();
    if (packet != nullptr) {
        mIsGpComplete = packet->GpCompleteEnable();
        mCompleteGp = packet->m_ucGpCompletePriceGp;
        mNotCompleteQuestNum = packet->m_ucNotCompleteQuestNum;
    }
    const u32 questNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestListRef().length();
    for (u32 i = 0; i < questNum; i++) {
        CLightQuestList* pNode = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestListRef().at(i);
        nQuest::QUEST_ID questId(pNode->m_Param.m_unQuestId);
        sQuestManagerExt::getInstance()->loadQuestResource(questId);
        addLightQuestInfo(nQuest::SCHEDULE_ID(pNode->m_Param.m_unQuestScheduleId), questId, pNode);
        cQuestTask* pTask = nullptr;
        cQuestManagerBase::registTask(pNode->m_Param, MtTypedArray<CDataQuestProcessState>(), &pTask);
        if (pTask != nullptr) {
            pTask->setLightQuestDetail(pNode->m_Detail);
        }
    }
}

void cLightQuestManager::registTask(const LightQuestOrderListVec& list) {
    const u32 taskNum = list.length();
    for (u32 i = 0; i < taskNum; i++) {
        CLightQuestOrderList* pOrder = list[i];
        nQuest::QUEST_ID questId(pOrder->m_Param.m_unQuestId);
        addLightQuestInfo(nQuest::SCHEDULE_ID(pOrder->m_Param.m_unQuestScheduleId), questId, pOrder);
        cQuestTask* pTask = nullptr;
        cQuestManagerBase::registTask(pOrder->m_Param, &pTask);
        if (pTask != nullptr) {
            pTask->setLightQuestDetail(pOrder->m_Detail);
        }
    }
}

void cLightQuestManager::addLightQuestInfo(nQuest::SCHEDULE_ID scheduleId, nQuest::QUEST_ID questId, CLightQuestOrderList* pNode) {
    if (hasLightQuestInfo(scheduleId)) {
        return;
    }
    cLightQuestInfo* pInfo = new (16) cLightQuestInfo(nQuest::SCHEDULE_ID(pNode->m_Param.m_unQuestScheduleId), questId);
    if (pInfo == nullptr) {
        return;
    }
    mLightQuestInfo.add(pInfo);
    pInfo->mOrderMsg = "";
}

void cLightQuestManager::requestOrderQuest(nQuest::SCHEDULE_ID scheduleId) {
    cQuestSvReqQuestOrder* pQuestOrder = static_cast<cQuestSvReqQuestOrder*>(cQuestSvRequestManager::pushRequest(cQuestSvReqQuestOrder::DTI));
    if (pQuestOrder != nullptr) {
        pQuestOrder->setFromClass(this);
        pQuestOrder->setFromClass(this);
        pQuestOrder->setCallbackFunc(static_cast<void (MtObject::*)(u32)>(&cLightQuestManager::callbackOrder));
        pQuestOrder->setScheduleId(scheduleId);
    }
    mIsReqOrderQuest = true;
}

void cLightQuestManager::callbackOrder(u32 errorCode) {
    const bool isSucceeded = errorCode == nError::ERROR_CODE_SUCCESS;
    mIsReqOrderQuest = false;
    if (isSucceeded) {
        QuestProcessStateVec* pProcessList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestProcessStateList();
        if (pProcessList != nullptr) {
            const u32 listNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestListRef().length();
            for (u32 i = 0; i < listNum; i++) {
                CLightQuestList* pNode = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestListRef()[i];
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRequestQuestScheduleId() == pNode->m_Param.m_unQuestScheduleId) {
                    cQuestTask* pTask = getQuestTask(nQuest::SCHEDULE_ID(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRequestQuestScheduleId()));
                    if (pTask != nullptr) {
                        const u32 processNum = pProcessList->length();
                        for (u32 j = 0; j < processNum; j++) {
                            CQuestProcessState* pProcess = pProcessList->at(j);
                            pTask->addProcessState(pProcess);
                        }
                    }
                }
            }
        }
    }
}

void cLightQuestManager::requestGpComplete() {
    cQuestSvRequest* t0 = cQuestSvRequestManager::pushRequest(cQuestSvReqGpCompleteLightQuestList::DTI);
    if (t0 != nullptr) {
        cQuestSvReqGpCompleteLightQuestList* pGpComplete = static_cast<cQuestSvReqGpCompleteLightQuestList*>(t0);
        t0->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cLightQuestManager::callbackGpComplete));
        pGpComplete->mBoardId = mQuestBoardBaseId;
        mIsReqGpComplete = true;
        return;
    } else {
        cQuestSvReqGpCompleteLightQuestList* pGpComplete = static_cast<cQuestSvReqGpCompleteLightQuestList*>(t0);
        pGpComplete->mBoardId = mQuestBoardBaseId;
        mIsReqGpComplete = true;
        return;
    }
}

void cLightQuestManager::callbackGpComplete(u32 errorCode) {
    mGpCompleteErrorCode = errorCode;
    mIsReqGpComplete = false;
    
    const bool isSucceeded = (errorCode == 0);
    if (!isSucceeded) {
        return;
    }
    
    nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES* packet = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestGpCompletePacket();
    if (packet == nullptr) {
        return;
    }
    
    MtTypedArray<CDataQuestIdScheduleId>& list = packet->m_CompleteQuestList;
    for (u32 i = 0; i < list.length(); i++) {
        MT_CTSTR questName = sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(list[i]->m_unQuestId));
    
        sGUIExt::stQueueAnnounce announce;
        announce.mName = questName;
        announce.mScheduleId = list[i]->m_unQuestScheduleId;
        announce.mType = 2;
        announce.mState = 7;
        static_cast<sGUIExt*>(sGUI::getInstance())->addQueueAnnounceMulti(&announce);
    
        cQuestTask* pTask = getQuestTask(nQuest::SCHEDULE_ID(list[i]->m_unQuestScheduleId));
        if (pTask != nullptr) {
            pTask->forceDelete();
        }
    }
    
    sQuestManagerExt::getInstance()->notifyClearLightQuest();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->requestAward(sNetworkExt::AWARD_CLEAR_BOARD_QUEST);
    mNotCompleteQuestNum = 0;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clerLightQuestGpComplete();
}

void cLightQuestManager::addLightQuestInfo(nQuest::SCHEDULE_ID scheduleId, nQuest::QUEST_ID questId, CLightQuestList* pNode) {
    if (hasLightQuestInfo(scheduleId)) {
        return;
    }
    cLightQuestInfo* pInfo = new (16) cLightQuestInfo(nQuest::SCHEDULE_ID(pNode->m_Param.m_unQuestScheduleId), questId);
    if (pInfo == nullptr) {
        return;
    }
    mLightQuestInfo.add(pInfo);
    pInfo->mOrderMsg = "";
    if (pNode->m_Contents.m_ucType == 1) {
        pInfo->mEnemyGroupId = pNode->m_Contents.m_nParam01;
        pInfo->mNum = pNode->m_Contents.m_nParam03;
        pInfo->mEnemyLevel = pNode->m_Contents.m_nParam02;
        s32 msgId = sSetManager::getInstance()->getEmNameMsgId(pNode->m_Contents.m_nParam01);
        if (msgId == -1) {
            return;
        }
        const rGUIMessage* pMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEnemyName();
        if (pMsg == nullptr) {
            return;
        }
        MT_CHAR buff[256];
        memset(buff, 0, sizeof(buff));
        MtCharset::convertUTF8toSJIS(pMsg->getMessage(msgId), strlen(pMsg->getMessage(msgId)), buff, sizeof(buff));
        pInfo->mOrderMsg.format("%sを%d体討伐する。", buff, pNode->m_Contents.m_nParam03);
    } else {
        pInfo->mItemId = pNode->m_Contents.m_nParam01;
        pInfo->mNum = pNode->m_Contents.m_nParam02;
        rItemList::rItemParam* pItem = sItemManager::getInstance()->getItemParam(pNode->m_Contents.m_nParam01);
        if (pItem == nullptr) {
            return;
        }
        MT_CHAR buff[256];
        MT_CTSTR itemName = pItem->getItemName();
        MtCharset::convertUTF8toSJIS(itemName, strlen(itemName), buff, sizeof(buff));
        pInfo->mOrderMsg.format("%sを%d個集める。", buff, pNode->m_Contents.m_nParam02);
    }
}

void cLightQuestManager::forceDeleteNotOrder() {
    const u32 questNum = getQuestNum();
    for (u32 i = 0; i < questNum; i++) {
        cQuestTask* pTask = getQuestTask(i);
        if (pTask->isOrder()) {
            continue;
        }
        cLightQuestInfo* pInfo = getLightQuestInfo(pTask->getQuestId());
        if (pInfo) {
            mLightQuestInfo.erase(pInfo);
            delete pInfo;
        }
        pTask->forceDelete();
    }
}

cLightQuestManager::cLightQuestManager() : cQuestManagerBase("Board quest") {
    mQuestBoardBaseId = 1;
    mIsReqOrderQuest = false;
    mCompleteGp = 0;
    mIsGpComplete = false;
    mIsReqGpComplete = false;
    mNotCompleteQuestNum = 0;
    mGpCompleteErrorCode = 0;
}

cLightQuestManager::~cLightQuestManager() {
    if (mLightQuestInfo.mLength != 0) {
        u32 v0_0 = mLightQuestInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mLightQuestInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mLightQuestInfo.mpArray[i0_3];
                v1_0 = mLightQuestInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mLightQuestInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLightQuestInfo.mpArray));
    }
    mLightQuestInfo.mpArray = nullptr;
    mLightQuestInfo.mBufsiz = 0;
    mLightQuestInfo.mLength = 0;
}

MtObject* cLightQuestManager::cLightQuestInfo::MyDTI::newInstance() const {
    return new (16u) cLightQuestManager::cLightQuestInfo;
}

cLightQuestManager::cLightQuestInfo::~cLightQuestInfo() {
}

const MtDTI& cLightQuestManager::getDTI() const {
    return cLightQuestManager::DTI;
}

u32 cLightQuestManager::getQuestManagerType() const {
    return 2;
}

const MtDTI& cLightQuestManager::cLightQuestInfo::getDTI() const {
    return cLightQuestManager::cLightQuestInfo::DTI;
}

template MtTypedArray<CDataQuestProcessState>::~MtTypedArray();

template MtTypedArray<cLightQuestManager::cLightQuestInfo>::~MtTypedArray();

