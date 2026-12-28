// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cEndContentsManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cQuestManagerBase.h"
#include "cQuestPhaseManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEndContentsManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEndContentsManager::MyDTI cEndContentsManager::DTI("cEndContentsManager", &::cQuestManagerBase::DTI, 216ul, 0u, 0u);

MtObject* cEndContentsManager::MyDTI::newInstance() const {
    return new (16u) cEndContentsManager;
}

void* cEndContentsManager::operator new(size_t sz, u32 align) {
    return cEndContentsManager::getAllocator()->memAlloc(sz, align, cEndContentsManager::DTI.getID());
}

void cEndContentsManager::addDistEndContents(const CTimeGainQuestList* pQuestList) {
    if (getDistEndContentsQuestId(nQuest::SCHEDULE_ID(pQuestList->m_Param.m_unQuestScheduleId)) != nQuest::INVALID_QUEST_ID) {
        return;
    }
    nQuest::cEndContentsGroupQuestInfo* pInfo = new (16u) nQuest::cEndContentsGroupQuestInfo(nQuest::QUEST_ID(pQuestList->m_Param.m_unQuestId), nQuest::SCHEDULE_ID(pQuestList->m_Param.m_unQuestScheduleId));
    if (pInfo == nullptr) {
        return;
    }
    const u32 conditionNum = pQuestList->m_Param.m_QuestOrderConditionParamList.length();
    for (u32 j = 0; j < conditionNum; j++) {
        CDataQuestOrderConditionParam* pConditionParam = pQuestList->m_Param.m_QuestOrderConditionParamList[j];
        pInfo->addOrderCondition(pConditionParam->m_unType, pConditionParam->m_nParam01, pConditionParam->m_nParam02);
        pInfo->loadOrderConditionInfo();
    }
    mDistEndContentsList.add(pInfo);
}

nQuest::QUEST_ID cEndContentsManager::getDistEndContentsQuestId(nQuest::SCHEDULE_ID scheduleId) const {
    const u32 nodeNum = mDistEndContentsList.length();
    for (u32 i = 0; i < nodeNum; i++) {
        nQuest::cEndContentsGroupQuestInfo* pInfo = mDistEndContentsList[i];
        if (pInfo == nullptr) {
            continue;
        }
        if (pInfo->getScheduleId() != scheduleId) {
            continue;
        }
        return pInfo->getQuestId();
    }
    return nQuest::INVALID_QUEST_ID;
}

void cEndContentsManager::resetDistEndContentsList() {
    if (mDistEndContentsList.mLength != 0) {
        u32 v0_0 = mDistEndContentsList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDistEndContentsList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDistEndContentsList.mpArray[i0_3];
                v1_0 = mDistEndContentsList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDistEndContentsList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDistEndContentsList.mpArray));
    }
    mDistEndContentsList.mpArray = nullptr;
    mDistEndContentsList.mBufsiz = 0;
    mDistEndContentsList.mLength = 0;
}

nQuest::cEndContentsGroupQuestInfo* cEndContentsManager::getEndContentsGroupQuestInfo() const {
    s32 idx;
    auto* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket();
    if (mContentsListIndex >= reinterpret_cast<const s32*>(t0)[10]) {
        idx = -1;
    } else {
        idx = mContentsListIndex;
    }
    if (idx >= 0) {
        return mDistEndContentsList[idx];
    }
    return nullptr;
}

s32 cEndContentsManager::getEndContentsListIndex() const {
    nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket();
    if (mContentsListIndex >= static_cast<int>(t0->m_EndContentsGroup.m_TimeGainQuestList.mLength)) {
        return -1;
    } else {
        return mContentsListIndex;
    }
}

nQuest::cEndContentsGroupQuestInfo* cEndContentsManager::getEndContentsGroupQuestInfo(nQuest::SCHEDULE_ID scheduleId) const {
    const u32 nodeNum = mDistEndContentsList.length();
    for (u32 i = 0; i < nodeNum; i++) {
        nQuest::cEndContentsGroupQuestInfo* pInfo = mDistEndContentsList[i];
        if (pInfo == nullptr) {
            continue;
        }
        if (pInfo->getScheduleId() != scheduleId) {
            continue;
        }
        return pInfo;
    }
    return nullptr;
}

bool cEndContentsManager::isEndFlowNow() {
    return static_cast<unsigned int>(mRno0 - 5) <= 4;
}

void cEndContentsManager::getQuestList() {
    this->cQuestManagerBase::getQuestList();
}

cEndContentsManager::cEndContentsManager() : cQuestManagerBase("Extream Mission"), mpMainTask(nullptr), mQuestId(0u), mScheduleId(0u), mContentsListIndex(-1), mWaitTimer(0.0f), mRno0(0u), mRno1(0u), mNextR0(0u), mNextR1(0u), mIsLeader(false), mIsClear(false), mIsInterrupt(false), mIsFailed(false), mIsExit(false), mIsStart(false), mStartPos(0u) {
    reset();
    resetFlag();
    mEndContentsGroupInfo[0] = cEndContentsGroupInfo(1, 1013);
    mEndContentsGroupInfo[1] = cEndContentsGroupInfo(2, 550);
    mEndContentsGroupInfo[2] = cEndContentsGroupInfo(3, 1042);
    mEndContentsGroupInfo[3] = cEndContentsGroupInfo(4, 1045);
}

void cEndContentsManager::reset() {
    mEndContentsPurpose[2] = -1;
    mEndContentsPurpose[0] = -1;
    mEndContentsPurpose[1] = -1;
    mRno0 = 0;
    mRno1 = 0;
    mStartWaitTimer = 0.0f;
}

cEndContentsManager::cEndContentsGroupInfo::~cEndContentsGroupInfo() {
}

cEndContentsManager::~cEndContentsManager() {
    mDistEndContentsList.deleteAll(true);
}

u32 cEndContentsManager::getEndContentsPurposeNum() const {
    return static_cast<u32>(((mEndContentsPurpose[0] != -1) + (mEndContentsPurpose[1] != -1)) + (mEndContentsPurpose[2] != -1));
}

s32 cEndContentsManager::getEndContentsPurposeNo(u32 idx) const {
    if (idx <= 2u) {
        u32 i = 0;
        unsigned int i0_2 = 0;
        unsigned int v1_1;
        for (;;) {
            if (mEndContentsPurpose[i] != -1) {
                if (idx == i0_2) {
                    return mEndContentsPurpose[i];
                } else {
                    v1_1 = i0_2 + 1u;
                }
            } else {
                v1_1 = i0_2;
            }
            if ((i + 1u) <= 2u) {
                i = i + 1u;
                i0_2 = v1_1;
            } else {
                break;
            }
        }
    }
    return -1;
}

void cEndContentsManager::addEndContentsPurposeNo(u32 purposeNo) {
    u32 i = 0;
    int* p1 = &mEndContentsPurpose[0];
    do {
        if ((*p1) == -1) {
            *p1 = static_cast<int>(purposeNo);
            return;
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 2u);
}

void cEndContentsManager::removeEndContentsPurposeNo(u32 purposeNo) {
    u32 i = 0;
    int* p1 = &mEndContentsPurpose[0];
    do {
        if ((*p1) == static_cast<int>(purposeNo)) {
            *p1 = -1;
            return;
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 2u);
}

bool cEndContentsManager::isPlayNow() const {
    return mRno0 != 0;
}

bool cEndContentsManager::isPlayEnd() const {
    return mRno0 > 4;
}

bool cEndContentsManager::isDispPurpose() const {
    if (mRno0 <= 8) {
        return static_cast<bool>((248u >> (mRno0 & 31)) & 1u);
    } else {
        return true;
    }
}

bool cEndContentsManager::isDispTimer() const {
    if (mRno0 <= 8) {
        return static_cast<bool>((248u >> (mRno0 & 31)) & 1u);
    } else {
        return true;
    }
}

nQuest::QUEST_ID cEndContentsManager::getMainTaskQuestId() const {
    if (mpMainTask != nullptr) {
        return mpMainTask->getQuestId();
    } else {
        return nQuest::INVALID_QUEST_ID;
    }
}

u32 cEndContentsManager::getEndContentsGroupNo(u32 NpcId) {
    for (unsigned int i0_1 = 0; i0_1 <= 3u; i0_1 = i0_1 + 1u) {
        if (mEndContentsGroupInfo[i0_1].mEntryNpcId == NpcId) {
            return mEndContentsGroupInfo[i0_1].getGroupNo();
        }
    }
    return 0;
}

u32 cEndContentsManager::getEndContentsEntryNpcId(u32 GroupNo) {
    for (unsigned int i0_1 = 0; i0_1 <= 3u; i0_1 = i0_1 + 1u) {
        if (mEndContentsGroupInfo[i0_1].mEndContentsGroupNo == GroupNo) {
            return mEndContentsGroupInfo[i0_1].getEntryNpcId();
        }
    }
    return 0;
}

void cEndContentsManager::setPlayStartQuestId(nQuest::QUEST_ID questId) {
    mPlayStartQuestId.mQuestId = questId.mQuestId;
}

void cEndContentsManager::clearEndContents() {
    if (this->isFinish()) {
        return;
    }
    this->mIsClear = true;
}

void cEndContentsManager::interruptEndContents() {
    if (this->isFinish()) {
        return;
    }
    this->mIsInterrupt = true;
    if (this->mpMainTask != nullptr) {
        this->mpMainTask->forceDelete();
    }
}

void cEndContentsManager::failedEndContents() {
    if (this->isFinish()) {
        return;
    }
    this->mIsFailed = true;
}

void cEndContentsManager::exitEndContents() {
    if (this->isFinish()) {
        return;
    }
    this->mIsExit = true;
}

void cEndContentsManager::reqPlayStartDemoAfterJump() {
    mRno0 = 1;
    mRno1 = 0;
    mNextR0 = 2;
    mNextR1 = 2;
}

void cEndContentsManager::move() {
    if (mpMainTask != nullptr && mpMainTask->isDelete()) {
        mpMainTask = nullptr;
    }
    cQuestManagerBase::move();
    const u32 num = mDistEndContentsList.length();
    for (u32 i = 0; i < num; i++) {
        nQuest::cEndContentsGroupQuestInfo* pInfo = mDistEndContentsList[i];
        if (pInfo == nullptr) {
            continue;
        }
        pInfo->updateOrderConditionInfo();
    }
    switch (mRno0) {
    case R0_INITIALIZE:
        moveEndContentsInitialize();
        break;
    case R0_DEMO:
        moveEndContentsDemo();
        break;
    case R0_START:
        moveEndContentsStart();
        break;
    case R0_MAIN:
        moveEndContentsMain();
        break;
    case R0_CLEAR:
        moveEndContentsClear();
        break;
    case R0_INTERRUPT:
        moveEndContentsInterrupt();
        break;
    case R0_FAILED:
        moveEndContentsFailed();
        break;
    case R0_END:
        moveEndContentsEnd();
        break;
    case R0_EXIT:
        moveEndContentsExit();
        break;
    default:
        break;
    }
}

__attribute__((weak)) void cEndContentsManager::moveEndContentsDemo() {
    DDON_STUB("cEndContentsManager::moveEndContentsDemo")
    /* stub */
}

void cEndContentsManager::moveEndContentsFailed() {
    if (mpMainTask != nullptr) {
        ::sQuestManagerExt::getInstance()->callFailedQuestAnnounce(mpMainTask->getQuestType(), mpMainTask->getQuestId(), mpMainTask->getScheduleId(), 246);
        mpMainTask->forceDelete();
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqEndContentsPlayEnd::DTI);
        if (pReq != nullptr) {
            pReq->setFromClass(this);
        }
    }
    setRno0(R0_END);
}

void cEndContentsManager::moveEndContentsEnd() {
    static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
    switch (getRno1()) {
    case R1_END_START:
        sQuestManagerExt::getInstance()->stopCycleContentsTimer();
        sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 161), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        mWaitTimer = sMain::getInstance()->getFps() * 10.0f;
        setRno1(R1_END_WAIT);
        break;
    case R1_END_WAIT:
        mWaitTimer -= sMain::getInstance()->getDeltaTime();
        if (mWaitTimer <= 0.0f) {
            MtString tmpStrTime;
            getClearTimeStr(tmpStrTime);
            if (tmpStrTime.length() != 0) {
                MtStringEx<64> tmpStrClearTime;
                tmpStrClearTime.format("%s %s", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 469), tmpStrTime.ptr());
                sChat::getInstance()->addMessage(tmpStrClearTime.ptr(), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
                mWaitTimer = sMain::getInstance()->getFps() * 10.0f;
                setRno1(R1_END_WAIT_TIME);
            } else {
                setRno1(R1_END_END);
            }
        }
        break;
    case R1_END_WAIT_TIME:
        mWaitTimer -= sMain::getInstance()->getDeltaTime();
        if (mWaitTimer <= 0.0f) {
            setRno1(R1_END_END);
        }
        break;
    case R1_END_END:
        resetFlag();
        sQuestManagerExt::getInstance()->resetEndContentsInfo();
        sFlag::getInstance()->setFlagOff_SystemFix(2);
        static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->requestStageJump(200, 0, 0, false);
        sQuestManagerExt::getInstance()->requestRestoreBgm(false);
        sQuestManagerExt::getInstance()->getQuestPhaseMgr()->release();
        setRno1(R1_END_FADE_START_WAIT);
        break;
    case R1_END_FADE_START_WAIT:
        if (sGame::getInstance()->isFadeIn()) {
            setRno0(R0_NONE);
            sQuestManagerExt::getInstance()->finishCycleContentsTimer();
        }
        break;
    }
}

bool cEndContentsManager::registMainTask(nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, u32 baseLevel, const MtTypedArray<CDataQuestProcessState>& processList, const MtTypedArray<CDataQuestEnemyInfo>& enemyInfoList, const MtTypedArray<CDataQuestLayoutFlagSetInfo>& layoutFlagSetInfoList) {
    bool result = registTask(questId, scheduleId, baseLevel, processList, enemyInfoList, layoutFlagSetInfoList, &mpMainTask);
    if (mpMainTask != nullptr) {
        mpMainTask->orderQuest();
    }
    return result;
}

void cEndContentsManager::notifyLeaveParty() {
    if (mpMainTask == nullptr) {
        return;
    }
    mpMainTask->forceDelete();
    mpMainTask = nullptr;
    mRno0 = 0;
    mRno1 = 0;
}

void cEndContentsManager::deleteQuestTask(cQuestTask* pTask) {
    if (pTask == mpMainTask) {
        mpMainTask = nullptr;
    }
    this->cQuestManagerBase::deleteQuestTask(pTask);
}

void cEndContentsManager::callbackClear(nQuest::SCHEDULE_ID scheduleId, bool isParty) {
    if (getEndContentsGroupQuestInfo(scheduleId) != nullptr) {
        sQuestManagerExt::getInstance()->requestGetQuestCompleteList(nQuest::SV_QUEST_TYPE_TIME_GAIN);
    }
    cQuestManagerBase::callbackClear(scheduleId, isParty);
}

const MtDTI& cEndContentsManager::getDTI() const {
    return cEndContentsManager::DTI;
}

u32 cEndContentsManager::getQuestManagerType() const {
    return 8;
}

template MtTypedArray<nQuest::cEndContentsGroupQuestInfo>::~MtTypedArray();

