// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cMainQuestManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Quest.h"
#include "cNetGameServer.h"
#include "cQuestManagerBase.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestSyncDataManager.h"
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cMainQuestManager::getDTI() const {
    return cMainQuestManager::DTI;
}

void* cMainQuestManager::operator new(size_t sz, u32 align) {
    return cMainQuestManager::getAllocator()->memAlloc(sz, align, cMainQuestManager::DTI.getID());
}

u32 cMainQuestManager::getQuestManagerType() const {
    return 0;
}

void cMainQuestManager::move() {
    if (mQuestTask.mLength != 0) {
        unsigned int i0_8 = 0;
        u32 v0_10 = mQuestTask.mLength;
        u32 v1_8;
        for (;;) {
            v1_8 = v0_10;
            for (;;) {
                MtObject* t0 = mQuestTask.getBuffer()[static_cast<int>(i0_8)];
                if (static_cast<cQuestTask*>(t0)->isLeaderQuest()) {
                    updateQuestTask(static_cast<cQuestTask*>(t0));
                }
                if (!static_cast<cQuestTask*>(t0)->isDelete()) {
                    break;
                } else {
                    static_cast<cQuestTask*>(t0)->getQuestManager()->deleteQuestTask(static_cast<cQuestTask*>(t0));
                    if (i0_8 < (v1_8 - 1u)) {
                        v1_8 += 0xFFFFFFFFu;
                    } else {
                        return;
                    }
                }
            }
            if ((i0_8 + 1u) < v1_8) {
                i0_8 += 1u;
                v0_10 = v1_8;
            } else {
                break;
            }
        }
    }
}

void cMainQuestManager::getQuestList() {
    this->cQuestManagerBase::getQuestList();
    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetMainQuestList::DTI);
    if (pReq == nullptr) {
        return;
    }
    pReq->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cMainQuestManager::callbackGetQuestList));
}

void cMainQuestManager::registQuestList() {
    registTask(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMainQuestListRef());
    const u32 questNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMainQuestListRef().length();
    for (u32 i = 0; i < questNum; i++) {
        CMainQuestList* pMainQuest = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMainQuestListRef()[i];
        cQuestTask* pTask = getQuestTask(nQuest::QUEST_ID(pMainQuest->m_Param.m_unQuestId));
        if (pTask == nullptr) {
            continue;
        }
        if (!pTask->isMyMainQuest()) {
            pTask->myMainQuest();
        }
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMainQuestListRef().deleteAll(true);
}

void cMainQuestManager::callbackClear(nQuest::SCHEDULE_ID scheduleId, bool isParty) {
    if (getQuestTask(scheduleId) != nullptr && !isParty) {
        cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetMainQuestList::DTI);
        if (pReq != nullptr) {
            pReq->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&cMainQuestManager::callbackGetQuestList));
        }
        sQuestManagerExt::getInstance()->requestGetQuestCompleteList(nQuest::SV_QUEST_TYPE_MAIN);
    }
    cQuestManagerBase::callbackClear(scheduleId, isParty);
}

void cMainQuestManager::registTask(const MainQuestListVec& list) {
    const u32 taskNum = list.length();
    for (u32 i = 0; i < taskNum; i++) {
        CMainQuestList* pOrder = list[i];
        cQuestTask* pTask = nullptr;
        bool result = cQuestManagerBase::registTask(pOrder->m_Param, pOrder->m_Param.m_QuestProcessStateList, &pTask);
        if (!result) {
            pTask = getQuestTask(nQuest::QUEST_ID(pOrder->m_Param.m_unQuestId));
            if (pTask == nullptr || !pTask->isHelper()) {
                continue;
            }
            pTask->setTaskParam(pOrder->m_Param, pOrder->m_Param.m_QuestProcessStateList);
        }
        if (pTask == nullptr) {
            continue;
        }
        pTask->myMainQuest();
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
            pTask->setLeaderQuest(true);
        }
    }
    sQuestManagerExt::getInstance()->reqSendLeaderQuestOrderConditionInfo();
}

void cMainQuestManager::registTask(const MainQuestOrderListVec& list) {
    // Approximate from the ELF
    u32 v0_3 = list.mLength;
    if (v0_3 != 0) {
        for (u32 i = 0;;) {
            cQuestTask* pTask = nullptr;
            this->cQuestManagerBase::registTask(static_cast<CDataMainQuestOrderList*>(list.mpArray[i])->m_Param, &pTask);
            if (pTask != nullptr) {
                pTask->myMainQuest();
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
                    pTask->setLeaderQuest(true);
                }
            }
            if (v0_3 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

void cMainQuestManager::registHelperTask(const CMainQuestList& param, cQuestTask* * ppTask) {
    cQuestTask* pTask = getQuestTask(nQuest::SCHEDULE_ID(param.m_Param.m_unQuestScheduleId));
    if (pTask != nullptr && !pTask->isDelete() && !pTask->isReqCancel()) {
        return;
    }
    pTask = getQuestTask(nQuest::QUEST_ID(param.m_Param.m_unQuestId));
    if (pTask != nullptr && !pTask->isDelete() && !pTask->isReqCancel()) {
        return;
    }
    pTask = newInstanceTask(nQuest::QUEST_ID(param.m_Param.m_unQuestId), nQuest::SCHEDULE_ID(param.m_Param.m_unQuestScheduleId), 0);
    if (pTask != nullptr) {
        addTask(pTask);
        if (ppTask != nullptr) {
            *ppTask = pTask;
        }
        pTask->setHelper(true);
        pTask->setTaskParamForParty(param.m_Param, param.m_Param.m_QuestProcessStateList);
    }
}

void cMainQuestManager::callbackChangeLeader() {
    u32 taskNum = mQuestTask.mLength;
    if (taskNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = mQuestTask.getBuffer()[static_cast<int>(i0_3)];
            if (t0 != nullptr) {
                if (static_cast<cQuestTask*>(t0)->isLeaderQuest()) {
                    if (static_cast<cQuestTask*>(t0)->isMyMainQuest()) {
                        static_cast<cQuestTask*>(t0)->setLeaderQuest(false);
                        static_cast<cQuestTask*>(t0)->setHelper(false);
                        sSetManager* t1 = sSetManager::getInstance();
                        t1->delQuestList(static_cast<cQuestTask*>(t0)->getQuestIdU32());
                    } else {
                        static_cast<cQuestTask*>(t0)->forceDelete();
                    }
                }
            }
            if (taskNum != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cMainQuestManager::setLeaderQuest() {
    u32 taskNum = mQuestTask.mLength;
    if (taskNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = mQuestTask.getBuffer()[static_cast<int>(i0_3)];
            if (t0 != nullptr) {
                if (static_cast<cQuestTask*>(t0)->isMyMainQuest()) {
                    static_cast<cQuestTask*>(t0)->setLeaderQuest(true);
                }
            }
            if (taskNum != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

cMainQuestManager::cMainQuestManager() : cQuestManagerBase("Main quest") {
    mSyncDataMgr.clear(false);
}

inline cMainQuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMainQuestManager::MyDTI cMainQuestManager::DTI("cMainQuestManager", &::cQuestManagerBase::DTI, 112ul, 0u, 0u);

MtObject* cMainQuestManager::MyDTI::newInstance() const {
    return new (16u) cMainQuestManager;
}

