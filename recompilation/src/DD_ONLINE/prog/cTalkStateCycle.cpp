// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateCycle.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cQuestTask.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateCycle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateCycle::MyDTI cTalkStateCycle::DTI("cTalkStateCycle", &::cTalkState::DTI, 32ul, 0u, 0u);

MtObject* cTalkStateCycle::MyDTI::newInstance() const {
    return new (16u) cTalkStateCycle;
}

void* cTalkStateCycle::operator new(size_t sz, u32 align) {
    return cTalkStateCycle::getAllocator()->memAlloc(sz, align, cTalkStateCycle::DTI.getID());
}

nTalk::TALK_STATE cTalkStateCycle::getState() const {
    return nTalk::TALK_STATE_CYCLE;
}

void cTalkStateCycle::initialize() {
    this->cTalkState::initialize();
    sTalkManager::getInstance()->setScheduleId(mScheduleId);
}

void cTalkStateCycle::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateCycle::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                routineCreate();
            }
        }
    } else {
        routineEnd();
    }
}

void cTalkStateCycle::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
    if (pTask == nullptr) {
        talkEnd();
        return;
    }
    u32 dispGrpNo = 0;
    cTalkMsgData* pMsgData = nullptr;
    nQuest::cTalkData* pTalkData = pTask->getTalkData(pTalkCp->getNpcId());
    if (pTalkData != nullptr) {
        dispGrpNo = pTalkData->mGroupSerial;
    }
    pMsgData = sQuestManagerExt::getInstance()->getQuestMessageData(pTask->getQuestId());
    if (pMsgData == nullptr) {
        talkEnd();
        return;
    }
    pMsgData->setDispGrpSerialNo(dispGrpNo);
    sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
    setRno0(R0_DISP, 0);
}

void cTalkStateCycle::routineEnd() {
    talkEnd();
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
    if (pTask == nullptr) {
        return;
    }
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        return;
    }
    nQuest::cTalkData* pData = pTask->getTalkData(static_cast<u32>(pTalkCp->getNpcId()));
    if (pData == nullptr) {
        return;
    }
    if (!pData->mIsOneOnly) {
        return;
    }
    pTask->removeTalkData(static_cast<u32>(pTalkCp->getNpcId()));
}

cTalkStateCycle::cTalkStateCycle(nQuest::SCHEDULE_ID scheduleId) : mScheduleId(scheduleId) {
}

cTalkStateCycle::~cTalkStateCycle() {
}

void cTalkStateCycle::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateCycle::getDTI() const {
    return cTalkStateCycle::DTI;
}

