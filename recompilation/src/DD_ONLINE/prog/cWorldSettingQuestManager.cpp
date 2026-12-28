// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cWorldSettingQuestManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "cQuestManagerBase.h"
#include "cQuestSvNotice.h"
#include "cQuestSvNoticeManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nQuest.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cWorldSettingQuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWorldSettingQuestManager::MyDTI cWorldSettingQuestManager::DTI("cWorldSettingQuestManager", &::cQuestManagerBase::DTI, 48ul, 0u, 0u);

MtObject* cWorldSettingQuestManager::MyDTI::newInstance() const {
    return new (16u) cWorldSettingQuestManager;
}

void* cWorldSettingQuestManager::operator new(size_t sz, u32 align) {
    return cWorldSettingQuestManager::getAllocator()->memAlloc(sz, align, cWorldSettingQuestManager::DTI.getID());
}

void cWorldSettingQuestManager::onQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->onLayoutFlag(flagNo);
}

void cWorldSettingQuestManager::onMyQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->onMyLayoutFlag(flagNo);
}

void cWorldSettingQuestManager::offQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->offLayoutFlag(flagNo);
}

void cWorldSettingQuestManager::offMyQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->offMyLayoutFlag(flagNo);
}

void cWorldSettingQuestManager::onQuestFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->onFlag(flagNo);
}

void cWorldSettingQuestManager::onMyQuestFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->onMyFlag(flagNo);
}

void cWorldSettingQuestManager::offQuestFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->offFlag(flagNo);
}

void cWorldSettingQuestManager::offMyQuestFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->offMyFlag(flagNo);
}

void cWorldSettingQuestManager::registQuestList() {
    registTask(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getWorldManageQuestListRef());
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getWorldManageQuestListRef().deleteAll(true);
}

void cWorldSettingQuestManager::registTask(const WorldManageQuestOrderListVec& list) {
    const u32 taskNum = list.length();
    for (u32 i = 0; i < taskNum; i++) {
        CDataWorldManageQuestOrderList* pOrder = list[i];
        cQuestTask* pTask = nullptr;
        cQuestManagerBase::registTask(pOrder->m_Param, &pTask);
        if (pTask != nullptr) {
            pTask->setTutorialGuide(pOrder->m_ucIsTutorialGuide);
        }
    }
}

void cWorldSettingQuestManager::getQuestList() {
    this->cQuestManagerBase::getQuestList();
    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetWorldManageQuestList::DTI);
    if (pReq == nullptr) {
        return;
    }
    pReq->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cWorldSettingQuestManager::callbackGetQuestList));
}

void cWorldSettingQuestManager::callbackGetWorldManageQuestList(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE*>(pPacket);
    mQuestTask.deleteAll(true);
    registTask(pNoticePacket->WorldManageQuestList());
}

cWorldSettingQuestManager::cWorldSettingQuestManager() : cQuestManagerBase("World setting") {
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotGetWorldMangeQuestLit::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cWorldSettingQuestManager::callbackGetWorldManageQuestList));
}

cWorldSettingQuestManager::~cWorldSettingQuestManager() {
}

const MtDTI& cWorldSettingQuestManager::getDTI() const {
    return cWorldSettingQuestManager::DTI;
}

u32 cWorldSettingQuestManager::getQuestManagerType() const {
    return 5;
}

