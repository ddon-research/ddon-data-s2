// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cTalkStateQuestSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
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
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
bool sortTalkData(const nQuest::SCHEDULE_ID* pDataA, const nQuest::SCHEDULE_ID* pDataB, u32 param);

inline cTalkStateQuestSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateQuestSelect::MyDTI cTalkStateQuestSelect::DTI("cTalkStateQuestSelect", &::cTalkState::DTI, 64ul, 0u, 0u);

bool sortTalkData(const nQuest::SCHEDULE_ID* pDataA, const nQuest::SCHEDULE_ID* pDataB, u32 param) {
    return nQuest::getQuestDispPriority(*pDataA) < nQuest::getQuestDispPriority(*pDataB);
}

MtObject* cTalkStateQuestSelect::MyDTI::newInstance() const {
    return new (16u) cTalkStateQuestSelect;
}

void* cTalkStateQuestSelect::operator new(size_t sz, u32 align) {
    return cTalkStateQuestSelect::getAllocator()->memAlloc(sz, align, cTalkStateQuestSelect::DTI.getID());
}

nTalk::TALK_STATE cTalkStateQuestSelect::getState() const {
    return nTalk::TALK_STATE_QUEST_SELECT;
}

nQuest::SCHEDULE_ID cTalkStateQuestSelect::getSelectScheduleId() const {
    return mSelectScheduleId;
}

void cTalkStateQuestSelect::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateQuestSelect::finalize() {
    this->cTalkState::finalize();
    if (mTalkScheduleIdList.mLength != 0) {
        u32 v0_0 = mTalkScheduleIdList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTalkScheduleIdList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTalkScheduleIdList.mpArray[i0_3];
                v1_0 = mTalkScheduleIdList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTalkScheduleIdList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTalkScheduleIdList.mpArray));
    }
    mTalkScheduleIdList.mpArray = nullptr;
    mTalkScheduleIdList.mBufsiz = 0;
    mTalkScheduleIdList.mLength = 0;
}

void cTalkStateQuestSelect::update() {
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
        routineEnd();
    }
}

void cTalkStateQuestSelect::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    sTalkManager::getInstance()->clearSelectData();
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
    cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
    MsgData.setDispGrpNoFromGrpType(1, false, true);
    sTalkManager::getInstance()->setNpcWindowText(MsgData);
    u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowChoiceTitle(sTalkManager::getInstance()->getTalkItemName(1), uFinalPageIdx);
    nQuest::QUEST_ID questId = sTalkManager::getInstance()->getTargetQuestId();
    if (pTalkCp->isForceListTalk()) {
        questId = nQuest::INVALID_QUEST_ID;
    }
    mTalkScheduleIdList.deleteAll(true);
    addQuestTalk(nQuest::QUEST_TYPE_MAIN, pTalkCp->getNpcId(), questId);
    addQuestTalk(nQuest::QUEST_TYPE_SET, pTalkCp->getNpcId(), questId);
    addQuestTalk(nQuest::QUEST_TYPE_TUTORIAL, pTalkCp->getNpcId(), questId);
    addQuestTalk(nQuest::QUEST_TYPE_TIME_LIMITED, pTalkCp->getNpcId(), questId);
    mTalkScheduleIdList.sort(sortTalkData, 0);
    const u32 talkQuestNum = mTalkScheduleIdList.length();
    for (u32 i = 0; i < talkQuestNum; i++) {
        nQuest::SCHEDULE_ID* pScheduleId = mTalkScheduleIdList[i];
        if (pScheduleId == nullptr) {
            continue;
        }
        MtString questName;
        questName.format("%s", sQuestManagerExt::getInstance()->getQuestName(sQuestManagerExt::getInstance()->getQuestId(*pScheduleId)));
        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(questName, *pScheduleId, nHuman::JOB_ID_NONE, 0, true);
        sTalkManager::getInstance()->addSelectData(nTalk::cSelectData::SELECT_TYPE_QUEST, *pScheduleId, 0);
    }
    setRno0(R0_DISP, 0);
}

void cTalkStateQuestSelect::routineDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        u32 selectPos = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
        const nTalk::cSelectData* pData = sTalkManager::getInstance()->getSelectData(selectPos);
        if (pData == nullptr) {
            mSelectScheduleId = nQuest::INVALID_SCHEDULE_ID;
        } else {
            mSelectScheduleId = nQuest::SCHEDULE_ID(pData->getParam0());
        }
        setRno0(R0_END, 0);
    }
}

void cTalkStateQuestSelect::routineEnd() {
    if (mSelectScheduleId == nQuest::INVALID_SCHEDULE_ID) {
        talkEnd();
        return;
    }
    const bool canProgress = sQuestManagerExt::getInstance()->canProgress(mSelectScheduleId);
    if (!canProgress) {
        const nQuest::QUEST_ID questId = sQuestManagerExt::getInstance()->getQuestId(mSelectScheduleId);
        if (questId != nQuest::INVALID_QUEST_ID) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x170),
                1,
                sQuestManagerExt::getInstance()->getQuestName(questId),
                nullptr,
                0,
                0,
                true);
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1bb),
                1,
                nullptr,
                nullptr,
                0,
                0,
                true);
        }
    }
    if (sQuestManagerExt::getInstance()->getQuestType(mSelectScheduleId) == nQuest::QUEST_TYPE_MAIN) {
        if (!sQuestManagerExt::getInstance()->isEnableOrderMainQuest()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1a5),
                1,
                sQuestManagerExt::getInstance()->getQuestName(
                    sQuestManagerExt::getInstance()->getQuestId(mSelectScheduleId)),
                nullptr,
                0,
                0,
                true);
            talkEnd();
            return;
        }
    }
    setNextState(nTalk::TALK_STATE_QUEST);
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mSelectScheduleId);
    if (pTask == nullptr) {
        talkEnd();
        return;
    }
    nQuest::cTalkData* pTalkData = pTask->getTalkData(sTalkManager::getInstance()->getNpcId());
    if (pTalkData != nullptr && pTalkData->mIsDispOrderUI) {
        if (sQuestManagerExt::getInstance()->setOrderUI(
                mSelectScheduleId, sTalkManager::getInstance()->getNpcId())) {
            setNextRno0(2);
        }
    } else if (pTask->isWaitDeliver()) {
        if (!canProgress) {
            talkEnd();
        } else if (sQuestManagerExt::getInstance()->setDeliverUI(
                       mSelectScheduleId, sTalkManager::getInstance()->getNpcCtrl())) {
            setNextRno0(4);
        }
    }
    if (pTask->mustCheckTouchNpc() && pTalkData != nullptr && pTalkData->mGroupSerial == 0) {
        setNextRno0(5);
    }
}

void cTalkStateQuestSelect::callbackAddQuestTalk(const cQuestTask* pTask, const nQuest::cTalkData* pTalkData) {
    if (pTask == nullptr || pTalkData == nullptr) {
        return;
    }
    
    nQuest::SCHEDULE_ID* pScheduleId = new nQuest::SCHEDULE_ID(pTask->getScheduleId());
    if (pScheduleId == nullptr) {
        return;
    }
    
    mTalkScheduleIdList.add(pScheduleId);
}

cTalkStateQuestSelect::cTalkStateQuestSelect() {
}

cTalkStateQuestSelect::~cTalkStateQuestSelect() {
    if (mTalkScheduleIdList.mLength != 0) {
        u32 v0_0 = mTalkScheduleIdList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTalkScheduleIdList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTalkScheduleIdList.mpArray[i0_3];
                v1_0 = mTalkScheduleIdList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTalkScheduleIdList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTalkScheduleIdList.mpArray));
    }
    mTalkScheduleIdList.mpArray = nullptr;
    mTalkScheduleIdList.mBufsiz = 0;
    mTalkScheduleIdList.mLength = 0;
}

void cTalkStateQuestSelect::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateQuestSelect::getDTI() const {
    return cTalkStateQuestSelect::DTI;
}

template MtTypedArray<nQuest::SCHEDULE_ID>::~MtTypedArray();

