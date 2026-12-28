// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStatePawnQuest.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cPawnQuestManager.h"
#include "cQuestManagerBase.h"
#include "cQuestResourceManager.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "cpTalkPartnerPawn.h"
#include "cpTalkPawn.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "rPawnQuestTalk.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStatePawnQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePawnQuest::MyDTI cTalkStatePawnQuest::DTI("cTalkStatePawnQuest", &::cTalkState::DTI, 40ul, 0u, 0u);

MtObject* cTalkStatePawnQuest::MyDTI::newInstance() const {
    return new (16u) cTalkStatePawnQuest;
}

void* cTalkStatePawnQuest::operator new(size_t sz, u32 align) {
    return cTalkStatePawnQuest::getAllocator()->memAlloc(sz, align, cTalkStatePawnQuest::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePawnQuest::getState() const {
    return nTalk::TALK_STATE_PAWN_QUEST;
}

void cTalkStatePawnQuest::initialize() {
    cTalkState::initialize();
    mpMessage = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("MyRoom"), rArchiveListArray::convSearchId("RES_ID_MYROOM_GMD"), 0x81, false));
    mpPawnQuestTalk = static_cast<rPawnQuestTalk*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("MyRoom"), rArchiveListArray::convSearchId("RES_ID_PAWNQUESTTALK_PQT"), 0x81, false));
    if (!mpPawnQuestTalk) {
        talkEnd();
        return;
    }
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0);
    if (!pTask) {
        talkEnd();
        return;
    }
    if (sQuestManagerExt::getInstance()->canProgress(pTask->getScheduleId())) {
        sTalkManager::getInstance()->setScheduleId(pTask->getScheduleId());
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowAutoClear(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowAutoColor(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowScheduleId(pTask->getScheduleId());
    if (!pTask->isMyOrder()) {
        setRno0(R0_SELECT_INIT, 0);
    } else if (pTask->isWaitDeliver()) {
        if (sQuestManagerExt::getInstance()->setDeliverUI(pTask->getScheduleId(), sTalkManager::getInstance()->getNpcCtrl())) {
            setRno0(R0_DELIVER_UI, 0);
        }
    } else {
        const bool canProgress = sQuestManagerExt::getInstance()->canProgress(pTask->getScheduleId());
        if (!canProgress) {
            const nQuest::QUEST_ID questId = pTask->getQuestId();
            if (questId != nQuest::INVALID_QUEST_ID) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x170), 1, sQuestManagerExt::getInstance()->getQuestName(questId), nullptr, 0, 0, true);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1bb), 1, nullptr, nullptr, 0, 0, true);
            }
        }
        setRno0(R0_TALK_INIT, 0);
    }
}

void cTalkStatePawnQuest::finalize() {
    this->cTalkState::finalize();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowAutoClear(true);
    if (mpMessage != nullptr) {
        mpMessage->release();
        mpMessage = nullptr;
    }
    if (mpPawnQuestTalk == nullptr) {
        return;
    }
    mpPawnQuestTalk->release();
    mpPawnQuestTalk = nullptr;
}

void cTalkStatePawnQuest::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            routineSelectInit();
            break;
        }
        case 1:
        {
            routineSelect();
            break;
        }
        case 2:
        {
            sQuestManagerExt::QUEST_UI_RESULT t1 = (sQuestManagerExt::mpInstance)->sQuestManagerExt::moveOrderUI();
            if (t1 == sQuestManagerExt::RESULT_NO) {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            } else {
                if (t1 == sQuestManagerExt::RESULT_YES) {
                    requestOrderQuest();
                }
            }
            break;
        }
        case 3:
        {
            routineOrder();
            break;
        }
        case 4:
        {
            routineNoOrder();
            break;
        }
        case 5:
        {
            routineTalkInit();
            break;
        }
        case 6:
        {
            routineTalk();
            break;
        }
        case 7:
        {
            routineDeliverUI();
            break;
        }
        case 8:
        {
            routineDeliver();
            break;
        }
        case 9:
        {
            setTalkMsg(8u);
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStatePawnQuest::routineSelectInit() {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (pTask == nullptr) {
        talkEnd();
        return;
    }
    cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(pTask->getScheduleId());
    if (pInfo == nullptr) {
        talkEnd();
        return;
    }
    switch (pInfo->getType()) {
    case 1:
        setTalkMsg(0u);
        break;
    case 2:
        setTalkMsg(4u);
        break;
    case 3:
        setTalkMsg(9u);
        break;
    }
    MT_CTSTR msg;
    sTalkManager::getInstance()->clearSelectData();
    u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
    if (sQuestManagerExt::getInstance()->isEnableOrder(pTask->getScheduleId())) {
        msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 11u);
        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(msg, 0u, nHuman::JOB_ID_NONE, uFinalPageIdx, true);
        sTalkManager::getInstance()->addSelectData(3u, SELECT_GO, 0u);
    }
    msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
    static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(msg, 0u, nHuman::JOB_ID_NONE, uFinalPageIdx, true);
    sTalkManager::getInstance()->addSelectData(3u, SELECT_ORDER, 0u);
    msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
    static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(msg, 0u, nHuman::JOB_ID_NONE, uFinalPageIdx, true);
    sTalkManager::getInstance()->addSelectData(3u, SELECT_NO, 0u);
    setRno0(R0_SELECT, 0);
}

void cTalkStatePawnQuest::routineSelect() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    u32 selectPos = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
    const nTalk::cSelectData* pData = sTalkManager::getInstance()->getSelectData(static_cast<s32>(selectPos));
    if (pData != nullptr) {
        u32 t0 = pData->getParam0();
        if (t0 != 2) {
            if (t0 == 1) {
                dispOrderUI();
            } else {
                if (t0 == 0) {
                    requestOrderQuest();
                }
            }
        } else {
            setRno0(static_cast<u8>(4), static_cast<u8>(0));
        }
    } else {
        talkEnd();
    }
}

void cTalkStatePawnQuest::routineOrder() {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (pTask != nullptr) {
        cQuestManagerBase* t0 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN);
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(t0)->getPawnQuestInfo(pTask->getScheduleId());
        if (pInfo != nullptr) {
            u8 t1 = pInfo->getType();
            if (t1 != 3) {
                if (t1 == 2) {
                    setTalkMsg(5u);
                } else {
                    if (t1 == 1) {
                        setTalkMsg(1u);
                    }
                }
            } else {
                setTalkMsg(10u);
            }
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
        } else {
            talkEnd();
        }
    } else {
        talkEnd();
    }
}

void cTalkStatePawnQuest::routineNoOrder() {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (pTask != nullptr) {
        cQuestManagerBase* t0 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN);
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(t0)->getPawnQuestInfo(pTask->getScheduleId());
        if (pInfo != nullptr) {
            u8 t1 = pInfo->getType();
            if (t1 != 3) {
                if (t1 == 2) {
                    setTalkMsg(6u);
                } else {
                    if (t1 == 1) {
                        setTalkMsg(2u);
                    }
                }
            } else {
                setTalkMsg(11u);
            }
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
        } else {
            talkEnd();
        }
    } else {
        talkEnd();
    }
}

void cTalkStatePawnQuest::routineTalkInit() {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (pTask == nullptr) {
        talkEnd();
        return;
    }
    cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(pTask->getScheduleId());
    if (pInfo == nullptr) {
        talkEnd();
        return;
    }
    switch (pInfo->getType()) {
    case cPawnQuestManager::TYPE_BATTLE:
        setTalkMsg(rPawnQuestTalk::MSGTYPE_BATTLE_TALK);
        break;
    case cPawnQuestManager::TYPE_PHOTO:
        switch (static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getSwitchTalkType()) {
        case -1:
            setTalkMsg(rPawnQuestTalk::MSGTYPE_PHOTO_TALK);
            break;
        case 0:
            setTalkMsg(rPawnQuestTalk::MSGTYPE_PHOTO_CLEAR);
            break;
        }
        break;
    }
    setRno0(R0_TALK, 0);
}

void cTalkStatePawnQuest::routineTalk() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    if (mHasDeliver) {
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
        if (sQuestManagerExt::getInstance()->fulfillDeliver(pTask->getScheduleId())) {
            sQuestManagerExt::getInstance()->decideDeliverItem(pTask->getScheduleId());
        }
    }
    talkEnd();
}

void cTalkStatePawnQuest::routineDeliverUI() {
    bool isExecute = static_cast<sGUIExt*>(sGUI::getInstance())->isExecuteDeliveryItem();
    if (isExecute) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDeliveryItem();
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (sQuestManagerExt::getInstance()->fulfillDeliver(pTask->getScheduleId())) {
        setRno0(R0_DELIVER, 0);
    } else {
        setRno0(R0_NO_DELIVER, 0);
    }
    mHasDeliver = true;
}

void cTalkStatePawnQuest::routineDeliver() {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (mHasDeliver && pTask != nullptr) {
        if (sQuestManagerExt::getInstance()->fulfillDeliver(pTask->getScheduleId())) {
            pTask->notifyFulfillDeliverItem(sTalkManager::getInstance()->getNpcId());
        }
    }
    setTalkMsg(rPawnQuestTalk::MSGTYPE_DELIVER_DELIVER);
    setRno0(R0_TALK, 0);
}

void cTalkStatePawnQuest::setTalkMsg(u32 msgType) {
    u32 groupSerial = 0;
    u32 resType = 0;
    if (getTalkData(msgType, groupSerial, resType)) {
        if (resType == 1) {
            cQuestTask* t0 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
            if (t0 != nullptr) {
                sQuestManagerExt* t2 = sQuestManagerExt::getInstance();
                cTalkMsgData* t3 = t2->getQuestMessageData(t0->getQuestId());
                if (t3 != nullptr) {
                    t3->setDispGrpSerialNo(groupSerial);
                    setNpcWindow(t3);
                    return;
                }
            }
        } else {
            if (resType != 0) {
                return;
            } else {
                cpTalk* v0_10 = sTalkManager::getInstance()->getTalkComponent();
                if (v0_10 != nullptr) {
                    const MtDTI& t4 = v0_10->getDTI();
                    MT_CTSTR v0_1 = cpTalkPartnerPawn::DTI.mName;
                    for (const MtDTI* v0_0 = &t4;;) {
                        if (v0_1 == v0_0->mName) {
                            cTalkMsgData& t5 = static_cast<cpTalkPawn*>(v0_10)->cpTalkPawn::getTalkMsgData(1u);
                            t5.setDispGrpSerialNo(groupSerial);
                            setNpcWindow(&t5);
                            return;
                        } else {
                            if (v0_0->mpParent != nullptr) {
                                v0_0 = v0_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    talkEnd();
}

void cTalkStatePawnQuest::requestOrderQuest() {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (pTask != nullptr) {
        cQuestManagerBase* t0 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN);
        static_cast<cPawnQuestManager*>(t0)->requestOrderQuest(pTask->getScheduleId());
        setRno0(static_cast<u8>(3), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

void cTalkStatePawnQuest::dispOrderUI() {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (pTask == nullptr) {
        talkEnd();
        return;
    }
    if (sQuestManagerExt::getInstance()->setOrderUI(pTask->getScheduleId(), sTalkManager::getInstance()->getNpcId())) {
        setRno0(R0_ORDER_UI, 0);
    } else {
        talkEnd();
    }
}

bool cTalkStatePawnQuest::getTalkData(u32 msgType, u32& groupSerial, u32& resType) const {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        return false;
    }
    cpTalkPartnerPawn* pTalkPartnerPawnCp = static_cast<cpTalkPartnerPawn*>(pTalkCp->cast(cpTalkPartnerPawn::DTI));
    if (pTalkPartnerPawnCp == nullptr) {
        return false;
    }
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (pTask == nullptr) {
        return false;
    }
    rPawnQuestTalk* pPawnQuestTalk = sQuestManagerExt::getInstance()->getQuestResourceMgr()->getPawnQuestTalk(pTask->getQuestId());
    if (pPawnQuestTalk != nullptr) {
        if (pPawnQuestTalk->getTalkData(static_cast<rPawnQuestTalk::MSGTYPE>(msgType), pTalkPartnerPawnCp->getPersonality(), groupSerial, reinterpret_cast<rPawnQuestTalk::RESTYPE&>(resType))) {
            return true;
        }
    }
    return mpPawnQuestTalk->getTalkData(static_cast<rPawnQuestTalk::MSGTYPE>(msgType), pTalkPartnerPawnCp->getPersonality(), groupSerial, reinterpret_cast<rPawnQuestTalk::RESTYPE&>(resType));
}

void cTalkStatePawnQuest::setNpcWindow(cTalkMsgData* pMsgData) {
    if (pMsgData != nullptr) {
        cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
        if (pTalkCp != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
            bool t0 = pMsgData->isDispNpcName();
            sGUI* t1 = sGUI::getInstance();
            if (t0) {
                MtString::STRING* t2 = pTalkCp->mName.value;
                static_cast<sGUIExt*>(t1)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
                sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
            } else {
                static_cast<sGUIExt*>(t1)->setNpcWindowInfo("", sTalkManager::getInstance()->getNpcSex(), 0u, false);
                sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
            }
        } else {
            talkEnd();
        }
    } else {
        talkEnd();
    }
}

cTalkStatePawnQuest::cTalkStatePawnQuest() {
    mHasDeliver = false;
    mpPawnQuestTalk = nullptr;
    mpMessage = nullptr;
}

cTalkStatePawnQuest::~cTalkStatePawnQuest() {
}

void cTalkStatePawnQuest::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStatePawnQuest::getDTI() const {
    return cTalkStatePawnQuest::DTI;
}

