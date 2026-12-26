// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cSetQuestManager.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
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
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cSetQuestManager::getDTI() const {
    return cSetQuestManager::DTI;
}

void* cSetQuestManager::operator new(size_t sz, u32 align) {
    return cSetQuestManager::getAllocator()->memAlloc(sz, align, cSetQuestManager::DTI.getID());
}

u32 cSetQuestManager::getQuestManagerType() const {
    return 1;
}

__attribute__((weak)) void cSetQuestManager::getQuestList(u32 setQstDistId) {
    DDON_STUB("cSetQuestManager::getQuestList")
    /* stub */
}

void cSetQuestManager::registQuestList() {
    callbackGetSetQuestList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSetQuestListPacket()->DistributeID());
    registTask(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSetQuestListPacket()->DistributeID(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSetQuestListRef());
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSetQuestListRef().deleteAll(true);
}

__attribute__((weak)) void cSetQuestManager::registTask(u32 distId, const SetQuestListVec& list) {
    DDON_STUB("cSetQuestManager::registTask")
    /* stub */
}

void cSetQuestManager::registTask(const SetQuestOrderListVec& list) {
    const u32 taskNum = list.length();
    for (u32 i = 0; i < taskNum; i++) {
        CDataSetQuestOrderList* pOrder = list[i];
        cQuestTask* pTask = nullptr;
        cQuestManagerBase::registTask(pOrder->m_Param, &pTask);
        if (pTask != nullptr) {
            pTask->setSetQuestDetail(pOrder->m_Detail, pOrder->m_unDistributeId);
        }
    }
}

void cSetQuestManager::callbackClear(nQuest::SCHEDULE_ID scheduleId, bool isParty) {
    this->cQuestManagerBase::callbackClear(scheduleId, isParty);
}

__attribute__((weak)) void cSetQuestManager::cancelWaitOrder(cQuestTask* pTask, bool& isReqCancel) {
    DDON_STUB("cSetQuestManager::cancelWaitOrder")
    /* stub */
}

__attribute__((weak)) void cSetQuestManager::callbackGetSetQuestList(u32 characterId, u32 setQuestDistId) {
    DDON_STUB("cSetQuestManager::callbackGetSetQuestList")
    /* stub */
}

void cSetQuestManager::resetPartyMemberInfo() {
    for (u32 i = 0; i < 8u; ++i) {
        if (mpMemberInfo[i].mCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId()) {
            mpMemberInfo[i].mCharacterId = 0;
            mpMemberInfo[i].mSetQuestDistributeId = 0;
        }
    }
}

void cSetQuestManager::resetPartyMemberInfo(u32 characterId) {
    // Approximate from the ELF
    callbackGetSetQuestList(characterId, 0u);
    cMemberInfo* v0_0 = mpMemberInfo;
    cMemberInfo* p0_1 = v0_0;
    for (unsigned int i0_3 = 0; i0_3 <= 7u; p0_1 += 1, i0_3 = i0_3 + 1u) {
        if (p0_1->mCharacterId == characterId) {
            p0_1->mCharacterId = 0;
            v0_0[i0_3].mSetQuestDistributeId = 0;
            return;
        }
    }
}

void cSetQuestManager::callbackGetAreaQuestInfoList(u32 errorCode) {
    const bool isError = errorCode != 0;
    if (isError) {
        return;
    }
    nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES* pPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaQuestInfoListPacket();
    if (pPacket == nullptr) {
        return;
    }
    const u32 hintNum = pPacket->m_AreaQuestHintList.length();
    for (u32 i = 0; i < hintNum; i++) {
        CDataAreaQuestHint* pHint = pPacket->m_AreaQuestHintList[i];
        if (pHint == nullptr) {
            continue;
        }
        if (!pHint->m_bIsSold) {
            continue;
        }
        cQuestTask* pTask = getQuestTask(nQuest::SCHEDULE_ID(pHint->m_unScheduleID));
        if (pTask == nullptr) {
            continue;
        }
        pTask->buyHint();
    }
}

void cSetQuestManager::getQuestList() {
    this->cQuestManagerBase::getQuestList();
    if (!sQuestManagerExt::getInstance()->isJoinLeader()) {
        return;
    }
    if (!sQuestManagerExt::getInstance()->isEnableSetQuest()) {
        return;
    }
    cQuestSvRequest* t0 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetSetQuestList::DTI);
    if (t0 != nullptr) {
        cQuestSvReqGetSetQuestList* pGetSetQuestList = static_cast<cQuestSvReqGetSetQuestList*>(t0);
        t0->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cSetQuestManager::callbackGetQuestList));
        pGetSetQuestList->mAreaNo = mSetQstDistId;
    }
    cQuestSvRequest* t1 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetAreaQuestInfoList::DTI);
    if (t1 == nullptr) {
        return;
    }
    t1->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cSetQuestManager::callbackGetAreaQuestInfoList));
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 40) = mSetQstDistId;
}

cSetQuestManager::cSetQuestManager() : cQuestManagerBase("World quest"), mpMemberInfo(new (16u) cSetQuestManager::cMemberInfo[8]), mSetQstDistId(1u) {
    const u32 MAX_WORLD_QUEST_NUM = 175;
    mQuestTask.reserve(MAX_WORLD_QUEST_NUM);
}

cSetQuestManager::~cSetQuestManager() {
    if (mpMemberInfo == nullptr) {
        return;
    }
    delete[] mpMemberInfo;
    mpMemberInfo = nullptr;
}

inline cSetQuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetQuestManager::MyDTI cSetQuestManager::DTI("cSetQuestManager", &::cQuestManagerBase::DTI, 64ul, 0u, 0u);

MtObject* cSetQuestManager::MyDTI::newInstance() const {
    return new (16u) cSetQuestManager;
}

const MtDTI& cSetQuestManager::cMemberInfo::getDTI() const {
    return cSetQuestManager::cMemberInfo::DTI;
}

cSetQuestManager::cMemberInfo::~cMemberInfo() {
}

inline cSetQuestManager::cMemberInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetQuestManager::cMemberInfo::MyDTI cSetQuestManager::cMemberInfo::DTI("cSetQuestManager::cMemberInfo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cSetQuestManager::cMemberInfo::MyDTI::newInstance() const {
    return new (16u) cSetQuestManager::cMemberInfo;
}

