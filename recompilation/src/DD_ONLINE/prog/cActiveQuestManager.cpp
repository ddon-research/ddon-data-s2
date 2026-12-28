// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cActiveQuestManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nQuest.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cActiveQuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cActiveQuestManager::MyDTI cActiveQuestManager::DTI("cActiveQuestManager", &::cQuestFunctionManagerBase::DTI, 24ul, 0u, 0u);

inline cActiveQuestManager::cActiveQuestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cActiveQuestManager::cActiveQuestData::MyDTI cActiveQuestManager::cActiveQuestData::DTI("cActiveQuestManager::cActiveQuestData", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cActiveQuestManager::MyDTI::newInstance() const {
    return new (16u) cActiveQuestManager;
}

void* cActiveQuestManager::operator new(size_t sz, u32 align) {
    return cActiveQuestManager::getAllocator()->memAlloc(sz, align, cActiveQuestManager::DTI.getID());
}

nQuest::ACTIVE_QUEST_TYPE cActiveQuestManager::getActiveQuestDispType() const {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        return static_cast<nQuest::ACTIVE_QUEST_TYPE>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(true) > 1);
    } else {
        return nQuest::ACTIVE_QUEST_TYPE_PARTY;
    }
}

bool cActiveQuestManager::isActiveQuest(nQuest::SCHEDULE_ID scheduleId, u32* pIdx, s32 dispType) const {
    if (scheduleId == nQuest::INVALID_SCHEDULE_ID) {
        return false;
    }
    const nQuest::ACTIVE_QUEST_TYPE targetDispType = static_cast<u32>(dispType) > nQuest::ACTIVE_QUEST_TYPE_NUM ? getActiveQuestDispType() : static_cast<nQuest::ACTIVE_QUEST_TYPE>(dispType);
    cActiveQuestData* pData = getActiveQuestDataFromType(targetDispType);
    if (pData == nullptr) {
        return false;
    }
    for (u32 i = 0; i < nQuest::ACTIVE_QUEST_SAVE_NUM; i++) {
        if (scheduleId != pData->getScheduleId(i)) {
            continue;
        }
        if (pIdx != nullptr) {
            *pIdx = i;
        }
        return true;
    }
    return false;
}

nQuest::SCHEDULE_ID cActiveQuestManager::getActiveQuest(u32 idx) const {
    return getActiveQuest(getActiveQuestDispType(), idx);
}

nQuest::SCHEDULE_ID cActiveQuestManager::getActiveQuest(nQuest::ACTIVE_QUEST_TYPE dispType, u32 idx) const {
    if (idx >= nQuest::ACTIVE_QUEST_SAVE_NUM) {
        return nQuest::INVALID_SCHEDULE_ID;
    }
    cActiveQuestData* pData = getActiveQuestDataFromType(dispType);
    if (pData == nullptr) {
        return nQuest::INVALID_SCHEDULE_ID;
    }
    return pData->getScheduleId(idx);
}

bool cActiveQuestManager::setActiveQuest(nQuest::SCHEDULE_ID scheduleId) {
    if (scheduleId == nQuest::INVALID_SCHEDULE_ID) {
        return false;
    }
    if (nQuest::getQuestLogDispType(sQuestManagerExt::getInstance()->getQuestType(scheduleId)) == nQuest::QUEST_UI_DISP_TYPE_INVALID) {
        return false;
    }
    u32 idx = 0;
    if (isActiveQuest(scheduleId, &idx, nQuest::ACTIVE_QUEST_TYPE_MYSELF)) {
        return false;
    }
    cQuestSvReqSetActiveQuest* pSetActiveQuest = static_cast<cQuestSvReqSetActiveQuest*>(cQuestSvRequestManager::pushRequest(cQuestSvReqSetActiveQuest::DTI));
    if (pSetActiveQuest != nullptr) {
        pSetActiveQuest->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&cActiveQuestManager::callbackSetActiveQuest));
        pSetActiveQuest->setScheduleId(scheduleId);
    }
    return true;
}

void cActiveQuestManager::callbackSetActiveQuest(u32 errorCode) {
    mIsRequestEnable = true;
    mRequestNum = mRequestNum - 1u;
}

void cActiveQuestManager::callbackRequestSetActiveQuest() {
    mIsRequestEnable = false;
    mRequestNum = mRequestNum + 1u;
}

u32 cActiveQuestManager::getActiveQuestNum(nQuest::ACTIVE_QUEST_TYPE dispType) const {
    cActiveQuestData* pData = getActiveQuestDataFromType(dispType);
    if (pData == nullptr) {
        return nQuest::INVALID_SCHEDULE_ID;
    }
    u32 num = 0;
    for (u32 i = 0; i < nQuest::ACTIVE_QUEST_SAVE_NUM; i++) {
        if (pData->getScheduleId(i) == nQuest::INVALID_SCHEDULE_ID) {
            continue;
        }
        num++;
    }
    return num;
}

void cActiveQuestManager::cancelActiveQuest(nQuest::SCHEDULE_ID scheduleId) {
    if (scheduleId == nQuest::INVALID_SCHEDULE_ID) {
        return;
    }
    cQuestSvReqCancelActiveQuest* pCancelActiveQuest = static_cast<cQuestSvReqCancelActiveQuest*>(cQuestSvRequestManager::pushRequest(cQuestSvReqCancelActiveQuest::DTI));
    if (pCancelActiveQuest != nullptr) {
        pCancelActiveQuest->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&cActiveQuestManager::callbackCancelActiveQuest));
        pCancelActiveQuest->setScheduleId(scheduleId);
        mIsRequestEnable = false;
    }
}

void cActiveQuestManager::callbackCancelActiveQuest(u32 errorCode) {
    mIsRequestEnable = true;
    if (errorCode == 0) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCancelPriorityQuestPacket();
    }
}

void cActiveQuestManager::deleteActiveQuest(u32 characterId) {
    cActiveQuestData* p0_0 = mpActiveQuestList;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; p0_0 += 1, i0_1 += 1u) {
        if (p0_0->mCharacterId == characterId) {
            p0_0->mScheduleId[1] = 0;
            p0_0->mScheduleId[2] = 0;
            p0_0->mCharacterId = 0;
            p0_0->mScheduleId[0] = 0;
            return;
        }
    }
}

void cActiveQuestManager::deleteActiveQuestAll() {
    for (u32 i = 0; i < 8; i++) {
        mpActiveQuestList[i].reset();
    }
}

bool cActiveQuestManager::isEnableRequest() const {
    return mIsRequestEnable;
}

bool cActiveQuestManager::isEnableRequestNum() const {
    const u32 t0 = mRequestNum;
    u32 t1 = getActiveQuestNum(nQuest::ACTIVE_QUEST_TYPE_MYSELF);
    return (t0 + t1) <= 2u;
}

void cActiveQuestManager::registActiveQuestList(const PriorityQuestVec& priorityQuestList) {
    callbackNoticeSetActiveQuest(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), priorityQuestList);
}

void cActiveQuestManager::callbackNoticeSetActiveQuest(u32 characterId, const PriorityQuestVec& priorityQuestList) {
    cActiveQuestData* pData = getActiveQuestData(characterId);
    if (pData == nullptr) {
        pData = getBlankActiveQuestData();
        if (pData == nullptr) {
            return;
        }
        pData->init(characterId);
    }
    const u32 prioNum = priorityQuestList.length();
    for (u32 i = 0; i != 3; i++) {
        nQuest::SCHEDULE_ID scheduleId = pData->getScheduleId(i);
        if (scheduleId == nQuest::INVALID_SCHEDULE_ID) {
            for (u32 j = 0; j < prioNum; j++) {
                CDataPriorityQuest* pPrioQuest = priorityQuestList[j];
                if (pPrioQuest != nullptr) {
                    bool isFind = false;
                    for (u32 k = 0; k < 3; k++) {
                        if (i == k) {
                            continue;
                        }
                        nQuest::SCHEDULE_ID checkScheduleId = pData->getScheduleId(k);
                        if (checkScheduleId != nQuest::SCHEDULE_ID(pPrioQuest->m_unQuestScheduleId)) {
                            continue;
                        }
                        isFind = true;
                        break;
                    }
                    if (!isFind) {
                        pData->setScheduleId(i, nQuest::SCHEDULE_ID(pPrioQuest->m_unQuestScheduleId));
                        break;
                    }
                }
            }
        } else {
            bool isFind = false;
            for (u32 j = 0; j < prioNum; j++) {
                CDataPriorityQuest* pPrioQuest = priorityQuestList[j];
                if (pPrioQuest != nullptr) {
                    if (scheduleId != nQuest::SCHEDULE_ID(pPrioQuest->m_unQuestScheduleId)) {
                        continue;
                    }
                    isFind = true;
                    break;
                }
            }
            if (!isFind) {
                pData->setScheduleId(i, nQuest::INVALID_SCHEDULE_ID);
            }
        }
    }
}

void cActiveQuestManager::release() {
    deleteActiveQuestAll();
    mRequestNum = 0;
}

void cActiveQuestManager::callbackGetActiveQuest(u32 errorCode) {
    mIsRequestEnable = true;
    const u32 isError = errorCode;
    if (isError) {
        return;
    }
    nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES* pActiveQuestPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetPriorityQuestPacket();
    if (pActiveQuestPacket == nullptr) {
        return;
    }
    deleteActiveQuestAll();
    const u32 nodeNum = pActiveQuestPacket->m_PriorityQuestSettingList.length();
    for (u32 i = 0; i < nodeNum; i++) {
        CPriorityQuestSetting* pSetting = pActiveQuestPacket->m_PriorityQuestSettingList[i];
        cActiveQuestData* pData = getBlankActiveQuestData();
        if (pData == nullptr) {
            continue;
        }
        pData->init(pSetting->m_unCharacterId);
        const u32 settingNodeNum = pSetting->m_PriorityQuestList.length();
        const u32 prioNum = (settingNodeNum < 3) ? settingNodeNum : 3;
        for (u32 j = 0; j < prioNum; j++) {
            CDataPriorityQuest* pPrioQuest = pSetting->m_PriorityQuestList[j];
            mpActiveQuestList[i].setScheduleId(j, nQuest::SCHEDULE_ID(pPrioQuest->m_unQuestScheduleId));
        }
    }
}

void cActiveQuestManager::requestGetActiveQuest() {
    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetActiveQuest::DTI);
    if (pReq != nullptr) {
        pReq->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cActiveQuestManager::callbackGetActiveQuest));
    }
    mIsRequestEnable = false;
}

cActiveQuestManager::cActiveQuestManager() {
    mpActiveQuestList = new (16u) cActiveQuestData[8];
    mIsRequestEnable = true;
    mRequestNum = 0;
}

cActiveQuestManager::~cActiveQuestManager() {
    if (mpActiveQuestList == nullptr) {
        return;
    }
    delete[] mpActiveQuestList;
    mpActiveQuestList = nullptr;
}

void cActiveQuestManager::createProperty(MtPropertyList& s) {
}

MtObject* cActiveQuestManager::cActiveQuestData::MyDTI::newInstance() const {
    return new (16u) cActiveQuestManager::cActiveQuestData;
}

cActiveQuestManager::cActiveQuestData::~cActiveQuestData() {
}

void cActiveQuestManager::cActiveQuestData::createProperty(MtPropertyList& s) {
}

const MtDTI& cActiveQuestManager::cActiveQuestData::getDTI() const {
    return cActiveQuestManager::cActiveQuestData::DTI;
}

const MtDTI& cActiveQuestManager::getDTI() const {
    return cActiveQuestManager::DTI;
}

