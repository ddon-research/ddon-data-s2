// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTutorialQuestManager.h"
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
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nQuest.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTutorialQuestManager::getDTI() const {
    return cTutorialQuestManager::DTI;
}

void* cTutorialQuestManager::operator new(size_t sz, u32 align) {
    return cTutorialQuestManager::getAllocator()->memAlloc(sz, align, cTutorialQuestManager::DTI.getID());
}

u32 cTutorialQuestManager::getQuestManagerType() const {
    return 3;
}

void cTutorialQuestManager::getQuestList(u32 stageNo) {
    if (mStageNo == stageNo) {
        return;
    }
    mStageNo = stageNo;
    if (stageNo == 0) {
        return;
    }
    this->cQuestManagerBase::getQuestList();
    cQuestSvRequest* t0 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetTutorialQuestList::DTI);
    if (t0 == nullptr) {
        return;
    }
    cQuestSvReqGetTutorialQuestList* pGetTutorialQuestList = static_cast<cQuestSvReqGetTutorialQuestList*>(t0);
    t0->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cTutorialQuestManager::callbackGetQuestList));
    pGetTutorialQuestList->mStageNo = mStageNo;
}

__attribute__((weak)) void cTutorialQuestManager::registQuestList() {
    DDON_STUB("cTutorialQuestManager::registQuestList")
    /* stub */
}

void cTutorialQuestManager::callbackClear(nQuest::SCHEDULE_ID scheduleId, bool isParty) {
    if (getQuestTask(scheduleId) != nullptr) {
        sQuestManagerExt::getInstance()->requestGetQuestCompleteList(static_cast<nQuest::SV_QUEST_TYPE>(4));
    }
    cQuestManagerBase::callbackClear(scheduleId, isParty);
}

void cTutorialQuestManager::registTask(const TutorialQuestOrderListVec& list) {
    const u32 taskNum = list.length();
    for (u32 i = 0; i < taskNum; i++) {
        CDataTutorialQuestOrderList* pOrder = list[i];
        cQuestTask* pTask = nullptr;
        cQuestManagerBase::registTask(pOrder->m_Param, &pTask);
        if (pTask != nullptr) {
            pTask->setEnableCancel(pOrder->m_ucEnableCancel);
        }
    }
}

void cTutorialQuestManager::release() {
    this->cQuestManagerBase::release();
    mStageNo = 0;
}

cTutorialQuestManager::cTutorialQuestManager() : cQuestManagerBase("Tutorual quest") {
    mStageNo = 0;
}

inline cTutorialQuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTutorialQuestManager::MyDTI cTutorialQuestManager::DTI("cTutorialQuestManager", &::cQuestManagerBase::DTI, 48ul, 0u, 0u);

MtObject* cTutorialQuestManager::MyDTI::newInstance() const {
    return new (16u) cTutorialQuestManager;
}

