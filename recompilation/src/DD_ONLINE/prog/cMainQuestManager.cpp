// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "nQuest.h"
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
    // Approximate from the ELF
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

__attribute__((weak)) void cMainQuestManager::getQuestList() {
    DDON_STUB("cMainQuestManager::getQuestList")
    /* stub */
}

__attribute__((weak)) void cMainQuestManager::registQuestList() {
    DDON_STUB("cMainQuestManager::registQuestList")
    /* stub */
}

__attribute__((weak)) void cMainQuestManager::callbackClear(nQuest::SCHEDULE_ID scheduleId, bool isParty) {
    DDON_STUB("cMainQuestManager::callbackClear")
    /* stub */
}

__attribute__((weak)) void cMainQuestManager::registTask(const MainQuestListVec& list) {
    DDON_STUB("cMainQuestManager::registTask")
    /* stub */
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

__attribute__((weak)) void cMainQuestManager::registHelperTask(const CMainQuestList& param, cQuestTask* * ppTask) {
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

