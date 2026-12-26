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

const MtDTI& cTalkStateQuest::getDTI() const {
    return cTalkStateQuest::DTI;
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

__attribute__((weak)) void cTalkStateQuest::routineTalkCreate() {
    DDON_STUB("cTalkStateQuest::routineTalkCreate")
    /* stub */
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

__attribute__((weak)) void cTalkStateQuest::routineNoOrderTalk() {
    DDON_STUB("cTalkStateQuest::routineNoOrderTalk")
    /* stub */
}

void cTalkStateQuest::routineEnd() {
    // Approximate from the ELF
    talkEnd();
    if (mHasDeliver) {
        if (sQuestManagerExt::getInstance()->fulfillDeliver(mScheduleId)) {
            sQuestManagerExt::getInstance()->decideDeliverItem(mScheduleId);
            cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
            if (pTalkCp != nullptr) {
                cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
                if (pTask != nullptr) {
                    nQuest::cTalkData* pTalkData = pTask->getTalkData(static_cast<u32>(pTalkCp->getNpcId()));
                    if (pTalkData != nullptr) {
                        if (pTalkData->mIsOneOnly) {
                            pTask->removeTalkData(static_cast<u32>(pTalkCp->getNpcId()));
                        }
                    }
                }
            }
        } else {
            cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
            if (pTalkCp != nullptr) {
                cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
                if (pTask != nullptr) {
                    nQuest::cTalkData* pTalkData = pTask->getTalkData(static_cast<u32>(pTalkCp->getNpcId()));
                    if (pTalkData != nullptr) {
                        if (pTalkData->mIsOneOnly) {
                            pTask->removeTalkData(static_cast<u32>(pTalkCp->getNpcId()));
                        }
                    }
                }
            }
        }
    } else {
        cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
        if (pTalkCp != nullptr) {
            cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mScheduleId);
            if (pTask != nullptr) {
                nQuest::cTalkData* pTalkData = pTask->getTalkData(static_cast<u32>(pTalkCp->getNpcId()));
                if (pTalkData != nullptr) {
                    if (pTalkData->mIsOneOnly) {
                        pTask->removeTalkData(static_cast<u32>(pTalkCp->getNpcId()));
                    }
                }
            }
        }
    }
}

cTalkStateQuest::cTalkStateQuest(u8 r0, nQuest::SCHEDULE_ID scheduleId) : cTalkState(r0), mScheduleId(scheduleId) {
    mHasDeliver = false;
}

cTalkStateQuest::~cTalkStateQuest() {
}

void cTalkStateQuest::createProperty(MtPropertyList& s) {
}

inline cTalkStateQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateQuest::MyDTI cTalkStateQuest::DTI("cTalkStateQuest", &::cTalkState::DTI, 40ul, 0u, 0u);

MtObject* cTalkStateQuest::MyDTI::newInstance() const {
    return new (16u) cTalkStateQuest;
}

