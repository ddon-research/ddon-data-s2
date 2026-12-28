// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateQuest.h"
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
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateQuest::MyDTI cTalkStateQuest::DTI("cTalkStateQuest", &::cTalkState::DTI, 40ul, 0u, 0u);

MtObject* cTalkStateQuest::MyDTI::newInstance() const {
    return new (16u) cTalkStateQuest;
}

void* cTalkStateQuest::operator new(size_t sz, u32 align) {
    return cTalkStateQuest::getAllocator()->memAlloc(sz, align, cTalkStateQuest::DTI.getID());
}

nTalk::TALK_STATE cTalkStateQuest::getState() const {
    return nTalk::TALK_STATE_QUEST;
}

void cTalkStateQuest::initialize() {
    this->cTalkState::initialize();
    bool t0 = sQuestManagerExt::getInstance()->canProgress(mScheduleId);
    if (!t0) {
        return;
    }
    sTalkManager::getInstance()->setScheduleId(mScheduleId);
}

void cTalkStateQuest::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateQuest::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            routineTalkCreate();
            break;
        }
        case 1:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            }
            break;
        }
        case 2:
        {
            routineOrderUI();
            break;
        }
        case 3:
        {
            routineNoOrderTalk();
            break;
        }
        case 4:
        {
            if (!static_cast<sGUIExt*>(sGUI::mpInstance)->isExecuteDeliveryItem()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->deleteDeliveryItem();
                setRno0(static_cast<u8>(0), static_cast<u8>(0));
                mHasDeliver = true;
            }
            break;
        }
        case 5:
        {
            routineEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateQuest::routineTalkCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
    if (mHasDeliver && pTask != nullptr) {
        if (sQuestManagerExt::getInstance()->fulfillDeliver(mScheduleId)) {
            pTask->notifyFulfillDeliverItem(sTalkManager::getInstance()->getNpcId());
        }
    }
    u32 dispGrpNo = 0;
    cTalkMsgData* pMsgData = nullptr;
    if (pTask != nullptr) {
        nQuest::cTalkData* pTalkData = pTask->getTalkData(pTalkCp->getNpcId());
        if (pTalkData != nullptr) {
            dispGrpNo = pTalkData->mGroupSerial;
        }
        pMsgData = sQuestManagerExt::getInstance()->getQuestMessageData(pTask->getQuestId());
    }
    if (pMsgData == nullptr || dispGrpNo == 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 443), 1, nullptr, nullptr, 0, 0, true);
        talkEnd();
        return;
    }
    pMsgData->setDispGrpSerialNo(dispGrpNo);
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    if (pMsgData->isDispNpcName()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo("", sTalkManager::getInstance()->getNpcSex(), 0, false);
    }
    sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
    setRno0(R0_DISP, 0);
}

void cTalkStateQuest::routineOrderUI() {
    sQuestManagerExt::QUEST_UI_RESULT result = sQuestManagerExt::getInstance()->moveOrderUI();
    if (result == sQuestManagerExt::RESULT_YES) {
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
        if (pTask != nullptr) {
            nQuest::cTalkData* pTalkData = pTask->getTalkData(static_cast<u32>(sTalkManager::getInstance()->getNpcId()));
            if (pTalkData != nullptr) {
                if (pTalkData->mGroupSerial != 0) {
                    setRno0(static_cast<u8>(0), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(5), static_cast<u8>(0));
                }
            } else {
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(5), static_cast<u8>(0));
        }
    } else {
        if (result == sQuestManagerExt::RESULT_NO) {
            setRno0(static_cast<u8>(3), static_cast<u8>(0));
        }
    }
}

void cTalkStateQuest::routineNoOrderTalk() {
    switch (getRno1()) {
    case R1_NO_ORDER_TALK_CREATE: {
        cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
        if (pTalkCp == nullptr) {
            setRno1(R1_NO_ORDER_TALK_END);
            return;
        }
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
        if (pTask == nullptr) {
            talkEnd();
            return;
        }
        u32 dispGrpSerial = 0;
        nQuest::cTalkData* pTalkData = pTask->getTalkData(pTalkCp->getNpcId());
        if (pTalkData != nullptr) {
            dispGrpSerial = pTalkData->mNoOrderGroupSerial;
        }
        if (dispGrpSerial == 0) {
            setRno1(R1_NO_ORDER_TALK_END);
            return;
        }
        cTalkMsgData* pMsgData = sQuestManagerExt::getInstance()->getQuestMessageData(pTask->getQuestId());
        if (pMsgData != nullptr) {
            pMsgData->setDispGrpSerialNo(dispGrpSerial);
            static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
            static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
            sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
            setRno1(R1_NO_ORDER_TALK_DISP);
        } else {
            setRno1(R1_NO_ORDER_TALK_END);
        }
        break;
    }
    case R1_NO_ORDER_TALK_DISP:
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
            setRno1(R1_NO_ORDER_TALK_END);
        }
        break;
    case R1_NO_ORDER_TALK_END:
        setRno0(R0_END, 0);
        break;
    }
}

void cTalkStateQuest::routineEnd() {
    talkEnd();
    if (mHasDeliver) {
        if (sQuestManagerExt::getInstance()->fulfillDeliver(mScheduleId)) {
            sQuestManagerExt::getInstance()->decideDeliverItem(mScheduleId);
        }
    }
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        return;
    }
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
    if (pTask == nullptr) {
        return;
    }
    nQuest::cTalkData* pTalkData = pTask->getTalkData(pTalkCp->getNpcId());
    if (pTalkData == nullptr) {
        return;
    }
    if (pTalkData->mIsOneOnly) {
        pTask->removeTalkData(pTalkCp->getNpcId());
    }
}

cTalkStateQuest::cTalkStateQuest(u8 r0, nQuest::SCHEDULE_ID scheduleId) : cTalkState(r0), mScheduleId(scheduleId) {
    mHasDeliver = false;
}

cTalkStateQuest::~cTalkStateQuest() {
}

void cTalkStateQuest::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateQuest::getDTI() const {
    return cTalkStateQuest::DTI;
}

