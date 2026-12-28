// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateCycleSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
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

inline cTalkStateCycleSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateCycleSelect::MyDTI cTalkStateCycleSelect::DTI("cTalkStateCycleSelect", &::cTalkState::DTI, 32ul, 0u, 0u);

MtObject* cTalkStateCycleSelect::MyDTI::newInstance() const {
    return new (16u) cTalkStateCycleSelect;
}

void* cTalkStateCycleSelect::operator new(size_t sz, u32 align) {
    return cTalkStateCycleSelect::getAllocator()->memAlloc(sz, align, cTalkStateCycleSelect::DTI.getID());
}

nTalk::TALK_STATE cTalkStateCycleSelect::getState() const {
    return nTalk::TALK_STATE_CYCLE_SELECT;
}

nQuest::SCHEDULE_ID cTalkStateCycleSelect::getSelectScheduleId() const {
    return mSelectScheduleId;
}

void cTalkStateCycleSelect::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateCycleSelect::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateCycleSelect::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            routineDisp();
        } else {
            if (t0 == 0) {
                routineCreate();
            }
        }
    } else {
        bool t1 = mSelectScheduleId.nQuest::SCHEDULE_ID::operator==(nQuest::INVALID_SCHEDULE_ID);
        if (t1) {
            talkEnd();
        } else {
            setNextState(nTalk::TALK_STATE_CYCLE);
        }
    }
}

void cTalkStateCycleSelect::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    
    u32 cycle01TalkNum = sQuestManagerExt::getInstance()->getHaveQuestTalkNum(nQuest::QUEST_TYPE_CYCLE_01, pTalkCp->getNpcId());
    u32 cycle04TalkNum = sQuestManagerExt::getInstance()->getHaveQuestTalkNum(nQuest::QUEST_TYPE_CYCLE_04, pTalkCp->getNpcId());
    u32 totalTalkNum = cycle01TalkNum + cycle04TalkNum;
    
    if (totalTalkNum == 0) {
        talkEnd();
        return;
    } else if (totalTalkNum == 1) {
        if (cycle01TalkNum > 0) {
            mSelectScheduleId = sQuestManagerExt::getInstance()->getHaveQuestTalkScheduleId(nQuest::QUEST_TYPE_CYCLE_01, pTalkCp->getNpcId());
        } else if (cycle04TalkNum > 0) {
            mSelectScheduleId = sQuestManagerExt::getInstance()->getHaveQuestTalkScheduleId(nQuest::QUEST_TYPE_CYCLE_04, pTalkCp->getNpcId());
        }
        setRno0(R0_END, 0);
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
    
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(1, false, true);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
    
        u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
        static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowChoiceTitle(sTalkManager::getInstance()->getTalkItemName(3), uFinalPageIdx);
    
        addQuestTalk(nQuest::QUEST_TYPE_CYCLE_01, pTalkCp->getNpcId(), nQuest::QUEST_ID(pTalkCp->getOwnerUnitQuestId()));
        addQuestTalk(nQuest::QUEST_TYPE_CYCLE_04, pTalkCp->getNpcId(), nQuest::QUEST_ID(pTalkCp->getOwnerUnitQuestId()));
    
        setRno0(R0_DISP, 0);
    }
}

void cTalkStateCycleSelect::routineDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        u32 selectPos = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
        const nTalk::cSelectData* pData = sTalkManager::getInstance()->getSelectData(selectPos);
        if (pData != nullptr) {
            mSelectScheduleId = nQuest::SCHEDULE_ID(pData->getParam0());
        }
        setRno0(R0_DISP, 0);
    }
}

void cTalkStateCycleSelect::callbackAddQuestTalk(const cQuestTask* pTask, const nQuest::cTalkData* pTalkData) {
    if (pTask == nullptr || pTalkData == nullptr) {
        return;
    }
    MtString questName;
    questName.format("%s", sQuestManagerExt::getInstance()->getQuestName(pTask->getQuestId()));
    static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(questName, pTask->getScheduleId(), nHuman::JOB_ID_NONE, 0, true);
    sTalkManager::getInstance()->addSelectData(nTalk::cSelectData::SELECT_TYPE_QUEST, pTask->getScheduleId(), 0);
}

cTalkStateCycleSelect::cTalkStateCycleSelect() : mSelectScheduleId(::nQuest::INVALID_SCHEDULE_ID) {
}

cTalkStateCycleSelect::~cTalkStateCycleSelect() {
}

void cTalkStateCycleSelect::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateCycleSelect::getDTI() const {
    return cTalkStateCycleSelect::DTI;
}

