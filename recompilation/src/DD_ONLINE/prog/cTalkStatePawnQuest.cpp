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

const MtDTI& cTalkStatePawnQuest::getDTI() const {
    return cTalkStatePawnQuest::DTI;
}

void* cTalkStatePawnQuest::operator new(size_t sz, u32 align) {
    return cTalkStatePawnQuest::getAllocator()->memAlloc(sz, align, cTalkStatePawnQuest::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePawnQuest::getState() const {
    return nTalk::TALK_STATE_PAWN_QUEST;
}

__attribute__((weak)) void cTalkStatePawnQuest::initialize() {
    DDON_STUB("cTalkStatePawnQuest::initialize")
    /* stub */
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
    // Approximate from the ELF
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN)->getQuestTask(0u);
    if (pTask != nullptr) {
        cQuestManagerBase* t0 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN);
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(t0)->getPawnQuestInfo(pTask->getScheduleId());
        if (pInfo != nullptr) {
            u8 t1 = pInfo->getType();
            if (t1 != 3) {
                if (t1 == 2) {
                    setTalkMsg(4u);
                    sTalkManager::getInstance()->clearSelectData();
                    u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
                    sQuestManagerExt* t3 = sQuestManagerExt::getInstance();
                    bool t4 = t3->isEnableOrder(pTask->getScheduleId());
                    if (t4) {
                        MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 11u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t5, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                        sTalkManager::getInstance()->addSelectData(3u, 0u, 0u);
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t6, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                        sTalkManager::getInstance()->addSelectData(3u, 1u, 0u);
                        MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t7, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                        sTalkManager::getInstance()->addSelectData(3u, 2u, 0u);
                        setRno0(static_cast<u8>(1), static_cast<u8>(0));
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t6, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                        sTalkManager::getInstance()->addSelectData(3u, 1u, 0u);
                        MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t7, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                        sTalkManager::getInstance()->addSelectData(3u, 2u, 0u);
                        setRno0(static_cast<u8>(1), static_cast<u8>(0));
                    }
                } else {
                    if (t1 == 1) {
                        setTalkMsg(0u);
                        sTalkManager::getInstance()->clearSelectData();
                        u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
                        sQuestManagerExt* t3 = sQuestManagerExt::getInstance();
                        bool t4 = t3->isEnableOrder(pTask->getScheduleId());
                        if (t4) {
                            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 11u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t5, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 0u, 0u);
                            MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t6, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 1u, 0u);
                            MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t7, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 2u, 0u);
                            setRno0(static_cast<u8>(1), static_cast<u8>(0));
                        } else {
                            MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t6, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 1u, 0u);
                            MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t7, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 2u, 0u);
                            setRno0(static_cast<u8>(1), static_cast<u8>(0));
                        }
                    } else {
                        sTalkManager::getInstance()->clearSelectData();
                        u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
                        sQuestManagerExt* t3 = sQuestManagerExt::getInstance();
                        bool t4 = t3->isEnableOrder(pTask->getScheduleId());
                        if (t4) {
                            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 11u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t5, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 0u, 0u);
                            MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t6, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 1u, 0u);
                            MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t7, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 2u, 0u);
                            setRno0(static_cast<u8>(1), static_cast<u8>(0));
                        } else {
                            MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t6, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 1u, 0u);
                            MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t7, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                            sTalkManager::getInstance()->addSelectData(3u, 2u, 0u);
                            setRno0(static_cast<u8>(1), static_cast<u8>(0));
                        }
                    }
                }
            } else {
                setTalkMsg(9u);
                sTalkManager::getInstance()->clearSelectData();
                u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
                sQuestManagerExt* t3 = sQuestManagerExt::getInstance();
                bool t4 = t3->isEnableOrder(pTask->getScheduleId());
                if (t4) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 11u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t5, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                    sTalkManager::getInstance()->addSelectData(3u, 0u, 0u);
                    MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t6, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                    sTalkManager::getInstance()->addSelectData(3u, 1u, 0u);
                    MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t7, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                    sTalkManager::getInstance()->addSelectData(3u, 2u, 0u);
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                } else {
                    MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 12u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t6, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                    sTalkManager::getInstance()->addSelectData(3u, 1u, 0u);
                    MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 13u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t7, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                    sTalkManager::getInstance()->addSelectData(3u, 2u, 0u);
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                }
            }
        } else {
            talkEnd();
        }
    } else {
        talkEnd();
    }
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

__attribute__((weak)) void cTalkStatePawnQuest::routineTalkInit() {
    DDON_STUB("cTalkStatePawnQuest::routineTalkInit")
    /* stub */
}

__attribute__((weak)) void cTalkStatePawnQuest::routineTalk() {
    DDON_STUB("cTalkStatePawnQuest::routineTalk")
    /* stub */
}

__attribute__((weak)) void cTalkStatePawnQuest::routineDeliverUI() {
    DDON_STUB("cTalkStatePawnQuest::routineDeliverUI")
    /* stub */
}

__attribute__((weak)) void cTalkStatePawnQuest::routineDeliver() {
    DDON_STUB("cTalkStatePawnQuest::routineDeliver")
    /* stub */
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

__attribute__((weak)) void cTalkStatePawnQuest::dispOrderUI() {
    DDON_STUB("cTalkStatePawnQuest::dispOrderUI")
    /* stub */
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

__attribute__((weak)) bool cTalkStatePawnQuest::getTalkData(u32 msgType, u32& groupSerial, u32& resType) const {
    DDON_STUB("cTalkStatePawnQuest::getTalkData")
    return {};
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

inline cTalkStatePawnQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePawnQuest::MyDTI cTalkStatePawnQuest::DTI("cTalkStatePawnQuest", &::cTalkState::DTI, 40ul, 0u, 0u);

MtObject* cTalkStatePawnQuest::MyDTI::newInstance() const {
    return new (16u) cTalkStatePawnQuest;
}

