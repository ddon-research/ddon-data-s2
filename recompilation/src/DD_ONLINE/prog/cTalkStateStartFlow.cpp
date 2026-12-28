// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateStartFlow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cQuestTask.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/rGUIMessage.h"
#include "sClanKyoten.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sNpcManager.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateStartFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateStartFlow::MyDTI cTalkStateStartFlow::DTI("cTalkStateStartFlow", &::cTalkState::DTI, 32ul, 0u, 0u);

MtObject* cTalkStateStartFlow::MyDTI::newInstance() const {
    return new (16u) cTalkStateStartFlow;
}

void* cTalkStateStartFlow::operator new(size_t sz, u32 align) {
    return cTalkStateStartFlow::getAllocator()->memAlloc(sz, align, cTalkStateStartFlow::DTI.getID());
}

nTalk::TALK_STATE cTalkStateStartFlow::getState() const {
    return nTalk::TALK_STATE_START_FLOW;
}

nQuest::SCHEDULE_ID cTalkStateStartFlow::getScheduleId() const {
    return mScheduleId;
}

void cTalkStateStartFlow::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateStartFlow::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateStartFlow::update() {
    cTalkState::update();
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (!pTalkCp) {
        talkEnd();
        return;
    }
    pTalkCp->callGreetingVoice();
    u32 npcId = pTalkCp->getNpcId();
    if (npcId >= 9000 && npcId <= 9009) {
        setNextState(nTalk::TALK_STATE_PAWN_REVIVE);
        return;
    }
    if (sNpcManager::getInstance()->isHaveEnableFunction(npcId, 14)) {
        if (sClanKyoten::getInstance()->isEnableReleaseTalk()) {
            setNextState(nTalk::TALK_STATE_CLAN_BASE_RELEASE);
            return;
        }
    }
    if (npcId == 7100) {
        setNextState(nTalk::TALK_STATE_PARTNER_PAWN);
        return;
    }
    if (sTalkManager::getInstance()->getTalkTarget() && sTalkManager::getInstance()->getTalkTarget()->isPawn()) {
        setNextState(nTalk::TALK_STATE_PAWN);
        return;
    }
    nQuest::QUEST_ID questId(pTalkCp->getOwnerUnitQuestId());
    bool isHaveFunction = sNpcManager::getInstance()->isHaveEnableFunction(pTalkCp->getNpcId());
    if (questId != nQuest::INVALID_QUEST_ID && !pTalkCp->isForceListTalk()) {
        isHaveFunction = false;
    }
    bool isHaveExTalk = pTalkCp->getTalkMsgData().isExistGrpType(3, false);
    questId = sTalkManager::getInstance()->getTargetQuestId();
    if (pTalkCp->isForceListTalk()) {
        questId = nQuest::INVALID_QUEST_ID;
    }
    bool chkQuestId = false;
    if (sTalkManager::getInstance()->getNpcCtrl()) {
        uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(sTalkManager::getInstance()->getNpcCtrl());
        chkQuestId = !pCtrlNpc->isDispElseQuestTalk();
    }
    u32 scheduleId = sQuestManagerExt::getInstance()->getOnlyOneQuestTalkScheduleId(pTalkCp->getNpcId(), questId, chkQuestId);
    bool hasQuestTalk = scheduleId != 0;
    if (scheduleId && !isHaveFunction) {
        mScheduleId = nQuest::SCHEDULE_ID(scheduleId);
        const bool canProgress = sQuestManagerExt::getInstance()->canProgress(mScheduleId);
        if (!canProgress) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 368), 1, sQuestManagerExt::getInstance()->getQuestName(sQuestManagerExt::getInstance()->getQuestId(mScheduleId)), nullptr, 0, 0, true);
        }
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
        if (pTask) {
            setNextState(nTalk::TALK_STATE_QUEST);
            nQuest::cTalkData* pTalkData = pTask->getTalkData(sTalkManager::getInstance()->getNpcId());
            if (pTalkData && pTalkData->mIsDispOrderUI) {
                if (sQuestManagerExt::getInstance()->setOrderUI(mScheduleId, sTalkManager::getInstance()->getNpcId())) {
                    if (pTask->getQuestType() == nQuest::QUEST_TYPE_MAIN && !sQuestManagerExt::getInstance()->isEnableOrderMainQuest()) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 421), 1, sQuestManagerExt::getInstance()->getQuestName(sQuestManagerExt::getInstance()->getQuestId(mScheduleId)), nullptr, 0, 0, true);
                        talkEnd();
                        return;
                    }
                    setNextRno0(2);
                    return;
                }
            } else if (pTask->isWaitDeliver()) {
                if (!canProgress) {
                    talkEnd();
                    return;
                }
                if (sQuestManagerExt::getInstance()->setDeliverUI(mScheduleId, sTalkManager::getInstance()->getNpcCtrl())) {
                    setNextRno0(4);
                    return;
                }
            }
            if (pTask->mustCheckTouchNpc() && pTalkData && pTalkData->mGroupSerial == 0) {
                setNextRno0(5);
            }
            return;
        }
    }
    bool chkQuestId2 = false;
    if (sTalkManager::getInstance()->getNpcCtrl()) {
        uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(sTalkManager::getInstance()->getNpcCtrl());
        chkQuestId2 = !pCtrlNpc->isDispElseQuestTalk();
    }
    if (!chkQuestId2) {
        hasQuestTalk = sQuestManagerExt::getInstance()->hasQuestTalk(pTalkCp->getNpcId());
    }
    if (questId != nQuest::INVALID_QUEST_ID && !pTalkCp->isForceListTalk()) {
        hasQuestTalk = false;
        isHaveExTalk = false;
    }
    if (isHaveFunction || hasQuestTalk || isHaveExTalk) {
        setNextState(nTalk::TALK_STATE_GREETING);
    } else {
        setNextState(nTalk::TALK_STATE_BASE);
    }
}

cTalkStateStartFlow::cTalkStateStartFlow() : mScheduleId(::nQuest::INVALID_SCHEDULE_ID) {
}

cTalkStateStartFlow::~cTalkStateStartFlow() {
}

void cTalkStateStartFlow::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateStartFlow::getDTI() const {
    return cTalkStateStartFlow::DTI;
}

