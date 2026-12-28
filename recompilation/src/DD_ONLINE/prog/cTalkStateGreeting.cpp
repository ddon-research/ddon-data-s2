// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateGreeting.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cCycleQuestSubCategoryManager.h"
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
#include "sNpcManager.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNpc {
extern const u32 FuncSearchTbl[61] = {
    39,
    17,
    15,
    13,
    3,
    4,
    5,
    6,
    8,
    9,
    7,
    14,
    18,
    19,
    20,
    21,
    10,
    11,
    22,
    12,
    16,
    36,
    24,
    40,
    37,
    43,
    44,
    45,
    42,
    46,
    50,
    47,
    48,
    51,
    53,
    54,
    55,
    56,
    57,
    58,
    59,
    60,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};
}

inline cTalkStateGreeting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateGreeting::MyDTI cTalkStateGreeting::DTI("cTalkStateGreeting", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateGreeting::MyDTI::newInstance() const {
    return new (16u) cTalkStateGreeting;
}

void* cTalkStateGreeting::operator new(size_t sz, u32 align) {
    return cTalkStateGreeting::getAllocator()->memAlloc(sz, align, cTalkStateGreeting::DTI.getID());
}

nTalk::TALK_STATE cTalkStateGreeting::getState() const {
    return nTalk::TALK_STATE_GREETING;
}

void cTalkStateGreeting::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateGreeting::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateGreeting::update() {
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
        sTalkManager* t1 = sTalkManager::mpInstance;
        const nTalk::cSelectData* t2 = t1->getSelectData(static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1));
        if (t2 != nullptr) {
            setNextState(static_cast<nTalk::TALK_STATE>(t2->getParam0()));
        } else {
            talkEnd();
        }
    }
}

__attribute__((weak)) void cTalkStateGreeting::routineCreate() {
    DDON_STUB("cTalkStateGreeting::routineCreate")
    /* stub */
}

void cTalkStateGreeting::createTalkSelect_PrioNormal() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        return;
    }
    u32 questId = sTalkManager::getInstance()->getTargetQuestId();
    u32 npcId = pTalkCp->getNpcId();
    u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
    if (pTalkCp->isForceListTalk()) {
        questId = 0;
    }
    if (sQuestManagerExt::getInstance()->isHaveEnableQuestTalk(nQuest::QUEST_TYPE_CYCLE_01, npcId, questId, false) ||
        sQuestManagerExt::getInstance()->isHaveEnableQuestTalk(nQuest::QUEST_TYPE_CYCLE_04, npcId, questId, false)) {
        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(sTalkManager::getInstance()->getTalkItemName(3), 0, nHuman::JOB_ID_NONE, uFinalPageIdx, true);
        sTalkManager::getInstance()->addSelectData(nTalk::cSelectData::SELECT_TYPE_TALK, nTalk::TALK_STATE_CYCLE_SELECT, 0);
    }
    bool chkQuestId = false;
    if (sTalkManager::getInstance()->getNpcCtrl() != nullptr) {
        uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(sTalkManager::getInstance()->getNpcCtrl());
        chkQuestId = !pCtrlNpc->isDispElseQuestTalk();
    }
    if (sQuestManagerExt::getInstance()->isHaveEnableQuestTalk(nQuest::QUEST_TYPE_MAIN, npcId, questId, chkQuestId) ||
        sQuestManagerExt::getInstance()->isHaveEnableQuestTalk(nQuest::QUEST_TYPE_SET, npcId, questId, chkQuestId) ||
        sQuestManagerExt::getInstance()->isHaveEnableQuestTalk(nQuest::QUEST_TYPE_TIME_LIMITED, npcId, questId, chkQuestId) ||
        sQuestManagerExt::getInstance()->isHaveEnableQuestTalk(nQuest::QUEST_TYPE_TUTORIAL, npcId, questId, chkQuestId)) {
        nQuest::SCHEDULE_ID scheduleId = nQuest::INVALID_SCHEDULE_ID;
        bool isChkFunc = false;
        for (u32 i = 0; i < 61; i++) {
            if (sQuestManagerExt::getInstance()->getFuncChkScheduleId(::nNpc::FuncSearchTbl[i]) != nQuest::INVALID_SCHEDULE_ID) {
                isChkFunc = true;
                break;
            }
        }
        if (!isChkFunc) {
            scheduleId = sQuestManagerExt::getInstance()->getHaveQuestTalkConnectMarkerScheduleId(npcId, nQuest::INVALID_QUEST_ID, true);
            switch (sQuestManagerExt::getInstance()->getQuestType(scheduleId)) {
            case nQuest::QUEST_TYPE_CYCLE_01:
            case nQuest::QUEST_TYPE_CYCLE_04:
                scheduleId = nQuest::INVALID_SCHEDULE_ID;
                break;
            default:
                break;
            }
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(sTalkManager::getInstance()->getTalkItemName(1), scheduleId.toU32(), nHuman::JOB_ID_NONE, uFinalPageIdx, false);
        sTalkManager::getInstance()->addSelectData(nTalk::cSelectData::SELECT_TYPE_TALK, nTalk::TALK_STATE_QUEST_SELECT, 0);
    }
}

void cTalkStateGreeting::createTalkSelect_PrioLow() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        return;
    }
    u32 npcId = pTalkCp->getNpcId();
    u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
    for (u32 i = 0; i < 61; i++) {
        u32 funcId = static_cast<const volatile u32*>(::nNpc::FuncSearchTbl)[i];
        if (funcId == 0) {
            break;
        }
        if (!sNpcManager::getInstance()->isHaveEnableFunction(npcId, funcId)) {
            continue;
        }
        if (funcId == 43) {
            cCycleQuestSubCategoryManager* pMgr = sQuestManagerExt::getInstance()->getCycleContentsSubCategoryMgr(npcId);
            if (pMgr == nullptr || !pMgr->isDistEnable() || pMgr->getCycleContentsPeriod() != nQuest::CYCLE_CONTENTS_PERIOD_RECEIVING) {
                continue;
            }
        }
        if (funcId == 12) {
            cCycleQuestSubCategoryManager* pMgr = sQuestManagerExt::getInstance()->getCycleContentsSubCategoryMgr(npcId);
            if (pMgr == nullptr || !pMgr->isDistEnable() || pMgr->getCycleContentsPeriod() != nQuest::CYCLE_CONTENTS_PERIOD_HOLDING) {
                continue;
            }
        }
        u32 ScheduleId = sQuestManagerExt::getInstance()->getFuncChkScheduleId(funcId);
        MtString check;
        check.format("FUNC_SELECT_NAME_%d", funcId);
        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(sTalkManager::getInstance()->getFuncName(check.ptr()), ScheduleId, nHuman::JOB_ID_NONE, uFinalPageIdx, false);
        sTalkManager::getInstance()->addSelectData(nTalk::cSelectData::SELECT_TYPE_TALK, nTalk::funcId2TalkState(funcId), 0);
    }
}

cTalkStateGreeting::cTalkStateGreeting() {
}

cTalkStateGreeting::~cTalkStateGreeting() {
}

void cTalkStateGreeting::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateGreeting::getDTI() const {
    return cTalkStateGreeting::DTI;
}

