// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cCycleQuestManagerBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cQuestManagerBase.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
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
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIMissionResult.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
namespace nQuest { extern const f32 ContentStartWaitTime; }

MtObject* cCycleQuestManagerBase::cDieEmInfo::MyDTI::newInstance() const {
    return new (16u) cCycleQuestManagerBase::cDieEmInfo(0);
}

MtObject* cCycleQuestManagerBase::MyDTI::newInstance() const {
    return nullptr;
}

u8 cCycleQuestManagerBase::getRno0() const {
    return mR0;
}

bool cCycleQuestManagerBase::isDemoNow() const {
    return mR0 == 2;
}

bool cCycleQuestManagerBase::isPlayNow() const {
    return (mR0 | 2) != 2;
}

bool cCycleQuestManagerBase::isPlayNowAll() const {
    return mR0 != 0;
}

bool cCycleQuestManagerBase::isPlayEnd() const {
    return mR0 > 4;
}

cCycleQuestSubCategoryManager* cCycleQuestManagerBase::getSubCategoryMgr(nQuest::SCHEDULE_ID cycleContentsScheduleId) const {
    u32 num = this->mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pManager = this->mSubCategory[i];
        if (pManager != nullptr && !(pManager->getCycleContentsScheduleId() != cycleContentsScheduleId)) {
            return pManager;
        }
    }
    return nullptr;
}

nQuest::QUEST_ID cCycleQuestManagerBase::getMainTaskQuestId() const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr == nullptr) {
        return nQuest::INVALID_QUEST_ID;
    }
    cQuestTask* pMainTask = pMgr->getMainTask();
    if (pMainTask == nullptr) {
        return nQuest::INVALID_QUEST_ID;
    }
    return pMainTask->getQuestId();
}

bool cCycleQuestManagerBase::isAcceptReward() const {
    return mIsAcceptReward;
}

void cCycleQuestManagerBase::setAcceptReward(bool isAcceptReward) {
    mIsAcceptReward = isAcceptReward;
}

void cCycleQuestManagerBase::setRewardNothing(bool isRewardNothing) {
    mIsRewardNothing = isRewardNothing;
}

u32 cCycleQuestManagerBase::getCycleContentsPoint() const {
    return mNowResultPoint;
}

u32 cCycleQuestManagerBase::getCyclePurposeNum() const {
    return static_cast<u32>(((mCyclePurpose[0] != -1) + (mCyclePurpose[1] != -1)) + (mCyclePurpose[2] != -1));
}

s32 cCycleQuestManagerBase::getCyclePurposeNo(u32 idx) const {
    if (idx <= 2u) {
        u32 i = 0;
        unsigned int i0_2 = 0;
        unsigned int v1_1;
        for (;;) {
            if (mCyclePurpose[i] != -1) {
                if (idx == i0_2) {
                    return mCyclePurpose[i];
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

void cCycleQuestManagerBase::addCyclePurposeNo(u32 purposeNo) {
    u32 i = 0;
    int* p1 = &mCyclePurpose[0];
    do {
        if ((*p1) == -1) {
            *p1 = static_cast<int>(purposeNo);
            return;
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 2u);
}

void cCycleQuestManagerBase::removeCyclePurposeNo(u32 purposeNo) {
    u32 i = 0;
    int* p1 = &mCyclePurpose[0];
    do {
        if ((*p1) == static_cast<int>(purposeNo)) {
            *p1 = -1;
            return;
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 2u);
}

void cCycleQuestManagerBase::setFailedQuestAnnounce(u32 commonDialog) {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr == nullptr) {
        return;
    }
    cQuestTask* pMainTask = pMgr->getMainTask();
    if (pMainTask == nullptr) {
        return;
    }
    sQuestManagerExt::getInstance()->callFailedQuestAnnounce(pMainTask->getQuestType(), pMainTask->getQuestId(), pMainTask->getScheduleId(), commonDialog);
}

MT_CTSTR cCycleQuestManagerBase::getPlaySituationName() const {
    MT_CTSTR t0 = sQuestManagerExt::getInstance()->getQuestName(mPlaySituationQuestId);
    return t0;
}

void cCycleQuestManagerBase::reqPlayStartDemo() {
    mR0 = 1;
    mR1 = 0;
    mNextR0 = 2;
    mNextR1 = 0;
}

void cCycleQuestManagerBase::reqPlayStartDemoAfterJump() {
    mR0 = 1;
    mR1 = 0;
    mNextR0 = 2;
    mNextR1 = 2;
}

void cCycleQuestManagerBase::reqPlayStart() {
    mR0 = 1;
    mR1 = 0;
    mNextR0 = 3;
}

void cCycleQuestManagerBase::setRoutineEnd() {
    mR0 = 8;
    mR1 = 0;
}

void cCycleQuestManagerBase::routineInitialize() {
    mIsLeader = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader();
    resetFlag();
    mDieEmInfo.deleteAll(true);
    mExtraPointList.deleteAll(true);
    mNowResultPoint = 0;
    mNowResultPointEx = 0;
    for (u32 i = 0; i < 3; i++) {
        mCyclePurpose[i] = -1;
    }
    sQuestManagerExt::getInstance()->resetHasCycleContentsPlayEndNotice();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->setLeaveOnTheWayTimer(0.0f);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->setLeaveOnTheWayBusy(false);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->setLeaveOnTheWayAnswer(false);
    for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyMemberInfoListRef().length(); i++) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyMemberInfoListRef().at(i)->m_bIsPlayEntry = false;
    }
    mStartWaitTimer = 0.0f;
    setRno0(mNextR0, mNextR1);
}

void cCycleQuestManagerBase::routineDemo() {
    // Approximate from the ELF
    switch (mR1) {
        case 0:
        {
            sEventManager* t0 = sEventManager::getInstance();
            t0->mIsContinuation = true;
            s32 t1 = sGame::getInstance()->getStageNo();
            t0->requestEvent(t1, static_cast<s32>(getStartDemoNo()), -1, -1);
            mR1 = 1;
            break;
        }
        case 1:
        {
            if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
                sGame* t2 = sGame::getInstance();
                u32 t3 = getMainStageNo(mPlayCycleContentsScheduleId);
                u32 t4 = getJumpStartPos();
                t2->mGuardData.mReqStageNo = static_cast<s32>(t3);
                t2->mGuardData.mReqStartPosNo = static_cast<s32>(t4);
                sGame::getInstance()->mIsReqJumpStageFromLobby = true;
                sGame::getInstance()->mIsReqSyncAreaJump = true;
                mStartWaitTimer = 0.0f;
                mR1 = 5;
            }
            break;
        }
        case 2:
        {
            sGame* t5 = sGame::getInstance();
            u32 t6 = getMainStageNo(mPlayCycleContentsScheduleId);
            u32 t7 = getJumpStartPos();
            t5->mGuardData.mReqStageNo = static_cast<s32>(t6);
            t5->mGuardData.mReqStartPosNo = static_cast<s32>(t7);
            sGame::getInstance()->mIsReqJumpStageFromLobby = true;
            mStartWaitTimer = 0.0f;
            mR0 = 2;
            mR1 = 3;
            break;
        }
        case 3:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
                    if (sArea::getInstance()->mpArea[2]->cArea::isInit()) {
                        s32 t8 = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageNo();
                        if (t8 == static_cast<int>(getStartDemoStageNo())) {
                            sEventManager* t9 = sEventManager::getInstance();
                            u32 t10 = getStartDemoStageNo();
                            t9->requestEvent(static_cast<s32>(t10), static_cast<s32>(getStartDemoNo()), -1, -1);
                            mR1 = 4;
                        }
                    }
                }
            } else {
                mStartWaitTimer = sMain::getInstance()->mDeltaTime + mStartWaitTimer;
                if (mStartWaitTimer >= ((nQuest::ContentStartWaitTime) * sMain::getInstance()->mFps)) {
                    mR0 = 0;
                    mR1 = 0;
                    mIsClear = false;
                    mIsInterrupt = false;
                    mIsFailed = false;
                    mIsStart = false;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->finalGameSessionRequest(false);
                }
            }
            break;
        }
        case 4:
        {
            if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
                mR0 = 3;
                mR1 = 0;
            }
            break;
        }
        case 5:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                mStartWaitTimer = sMain::getInstance()->mDeltaTime + mStartWaitTimer;
                if (mStartWaitTimer >= ((nQuest::ContentStartWaitTime) * sMain::getInstance()->mFps)) {
                    mR0 = 0;
                    mR1 = 0;
                    mIsClear = false;
                    mIsInterrupt = false;
                    mIsFailed = false;
                    mIsStart = false;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->finalGameSessionRequest(false);
                }
            } else {
                mR0 = 3;
                mR1 = 0;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void cCycleQuestManagerBase::routineFailed() {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr != nullptr) {
        cQuestTask* pMainTask = pMgr->getMainTask();
        if (pMainTask != nullptr) {
            pMainTask->forceDelete();
        }
    }
    sQuestManagerExt::getInstance()->reqCycleContentsPlayEnd();
    setRno0(8);
}

void cCycleQuestManagerBase::routineInterrupt() {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr != nullptr) {
        cQuestTask* pMainTask = pMgr->getMainTask();
        if (pMainTask != nullptr) {
            pMainTask->forceDelete();
        }
    }
    sQuestManagerExt::getInstance()->reqCycleContentsPlayEnd();
    setRno0(R0_END);
}

void cCycleQuestManagerBase::routineResult() {
    static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
    switch (mR1) {
        case 0:
        {
            initResult();
            mR1 = 1;
            break;
        }
        case 1:
        {
            if (moveWaitResult()) {
                if (mpGUIResult != nullptr) {
                    mpGUIResult->kill();
                    mpGUIResult = nullptr;
                    uGUIMissionResult* t0 = new (16u) uGUIMissionResult;
                    if ((mpGUIResult = t0) != nullptr) {
                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                        mR1 = 2;
                    } else {
                        mR1 = 2;
                    }
                } else {
                    uGUIMissionResult* t0 = new (16u) uGUIMissionResult;
                    if ((mpGUIResult = t0) != nullptr) {
                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                        mR1 = 2;
                    } else {
                        mR1 = 2;
                    }
                }
            }
            break;
        }
        case 2:
        {
            if (drawResult()) {
                mR1 = 3;
            }
            break;
        }
        case 3:
        {
            mR1 = 4;
            break;
        }
        case 4:
        {
            mPlaySituationQuestId.mQuestId = nQuest::INVALID_QUEST_ID.mQuestId;
            mPlayCycleContentsScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
            cArea* t1 = sArea::getInstance()->mpArea[2];
            s32 t2 = getReturnStageNo();
            static_cast<aStage*>(t1)->requestStageJump(t2, getReturnStartPosNo(), 0u, false);
            sQuestManagerExt::getInstance()->requestRestoreBgm(false);
            sEventManager::getInstance()->mIsContinuation = false;
            mR0 = 10;
            mR1 = 0;
            break;
        }
        default:
        {
            break;
        }
    }
}

void cCycleQuestManagerBase::mainInit() {
    const bool isFadeEnd = sGame::getInstance()->isFadeEnd();
    const bool isFadeOut = sGame::getInstance()->isFadeOut();
    const bool isStage = static_cast<sAreaExt*>(sArea::getInstance())->isStage();
    const bool isMainStage = sArea::getInstance()->getArea(2) != nullptr && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() == getMainStageNo(mPlayCycleContentsScheduleId);
    const bool isInitial = sArea::getInstance()->getArea(2) != nullptr && sArea::getInstance()->getArea(2)->isInit();
    if (isFadeEnd && !isFadeOut && isStage && isMainStage && isInitial) {
        if (!mIsStart) {
            mHasPointList = false;
            cQuestSvReqGetCycleContentsPointList* pGetCycleContentsPointList = static_cast<cQuestSvReqGetCycleContentsPointList*>(cQuestSvRequestManager::pushRequest(cQuestSvReqGetCycleContentsPointList::DTI));
            if (pGetCycleContentsPointList != nullptr) {
                pGetCycleContentsPointList->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&cCycleQuestManagerBase::callbackGetCycleContentsPointList));
            }
            pGetCycleContentsPointList->setScheduleId(mPlayCycleContentsScheduleId);
        }
        mIsStart = true;
        setRno1(R1_MAIN_MOVE);
    }
}

void cCycleQuestManagerBase::callbackGetCycleContentsPointList(u32 errorCode) {
    if (errorCode != 0) {
        return;
    }
    mHasPointList = true;
}

void cCycleQuestManagerBase::mainMove() {
    calcResultPoint();
    if (mIsClear || mIsInterrupt || mIsFailed) {
        if (mIsClear) {
            mR0 = 5;
            mR1 = 0;
        } else if (mIsInterrupt) {
            mR0 = 7;
            mR1 = 0;
        } else if (mIsFailed) {
            mR0 = 6;
            mR1 = 0;
        }
    }
}

void cCycleQuestManagerBase::calcResultPoint() {
    u32 resultPoint = 0;
    const u32 infoNum = mDieEmInfo.length();
    for (u32 i = 0; i < infoNum; i++) {
        cDieEmInfo* pInfo = mDieEmInfo[i];
        resultPoint += getEnemyResultPoint(pInfo->getEmId()) * pInfo->getDieNum();
    }
    resultPoint += getExtraPoint();
    resultPoint += mNowResultPointEx;
    if (resultPoint != mNowResultPoint) {
        static_cast<sGUIExt*>(sGUI::getInstance())->addQuestActiveContentPoint(resultPoint - mNowResultPoint);
    }
    mNowResultPoint = resultPoint;
}

bool cCycleQuestManagerBase::isClear() const {
    return mIsClear;
}

bool cCycleQuestManagerBase::isInterrupt() const {
    return mIsInterrupt;
}

bool cCycleQuestManagerBase::isFailed() const {
    return mIsFailed;
}

void cCycleQuestManagerBase::initResult() {
    mWaitResult = sMain::getInstance()->getFps() * 10.0f;
}

bool cCycleQuestManagerBase::moveWaitResult() {
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
            mWaitResult = mWaitResult - sMain::getInstance()->mDeltaTime;
            if (mWaitResult > 0.0f) {
            } else {
                if (sQuestManagerExt::getInstance()->hasCycleContentsPlayEndNotice()) {
                    sChat* t0 = sChat::getInstance();
                    t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 162u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    return true;
                }
            }
        }
    } else {
        mWaitResult = mWaitResult - sMain::getInstance()->mDeltaTime;
        if (mWaitResult > 0.0f) {
        } else {
            if (sQuestManagerExt::getInstance()->hasCycleContentsPlayEndNotice()) {
                sChat* t0 = sChat::getInstance();
                t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 162u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                return true;
            }
        }
    }
    return false;
}

bool cCycleQuestManagerBase::drawResult() {
    if (mpGUIResult != nullptr) {
        if (mpGUIResult->mResult == uGUIBase::RESULT_EXIT) {
            mpGUIResult->kill();
            mpGUIResult = nullptr;
            return true;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

s32 cCycleQuestManagerBase::getReturnStageNo() const {
    return static_cast<s32>(sQuestManagerExt::getInstance()->getCycleContentEntryStage());
}

u32 cCycleQuestManagerBase::getReturnStartPosNo() const {
    return sQuestManagerExt::getInstance()->getCycleContentEntryStartPos();
}

bool cCycleQuestManagerBase::isStartDemo() const {
    return false;
}

u32 cCycleQuestManagerBase::getStartDemoStageNo() const {
    return 0;
}

u32 cCycleQuestManagerBase::getStartDemoNo() const {
    return 0;
}

void cCycleQuestManagerBase::interruptCycleQuest() {
    if (mR0 == R0_NONE) {
        return;
    }
    if (!isFinish()) {
        mIsInterrupt = true;
        sQuestManagerExt::getInstance()->finishCycleContentsTimer();
        cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
        if (pMgr != nullptr) {
            cQuestTask* pMainTask = pMgr->getMainTask();
            if (pMainTask != nullptr) {
                pMainTask->forceDelete();
            }
        }
    }
}

void cCycleQuestManagerBase::failedCycleQuest() {
    if (mIsClear) {
        return;
    }
    if (mIsInterrupt) {
        return;
    }
    if (mIsFailed) {
        return;
    }
    mIsFailed = true;
}

nQuest::CYCLE_CONTENTS_CATEGORY cCycleQuestManagerBase::getCycleContentsCategory() const {
    return nQuest::CYCLE_CONTENTS_CATEGORY_NONE;
}

nQuest::SCHEDULE_ID cCycleQuestManagerBase::getCycleContentsScheduleId(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(subCategory);
    if (pMgr == nullptr) {
        return nQuest::INVALID_SCHEDULE_ID;
    }
    return pMgr->getCycleContentsScheduleId();
}

cCycleQuestSubCategoryManager* cCycleQuestManagerBase::getSubCategoryMgr(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    const u32 num = mSubCategory.mLength;
    u32 i = 0;
    if (num != 0) {
        do {
            MtObject* * t0 = mSubCategory.mpArray;
            MtObject* t1 = t0[i];
            if (t1 != nullptr) {
                if (subCategory == static_cast<cCycleQuestSubCategoryManager*>(t1)->getSubCategoryType()) {
                    return static_cast<cCycleQuestSubCategoryManager*>(t1);
                }
            }
            i += 1u;
        } while (i < num);
    }
    return nullptr;
}

void cCycleQuestManagerBase::setCycleContentsScheduleId(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory, nQuest::SCHEDULE_ID scheduleId) {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(subCategory);
    if (pMgr == nullptr) {
        return;
    }
    pMgr->setCycleContentsScheduleId(scheduleId);
}

nQuest::CYCLE_CONTENTS_PERIOD cCycleQuestManagerBase::getCycleContentsPeriodFromSubCategory(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    u32 v0_8 = mSubCategory.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = mSubCategory.mpArray[i0_3];
            if (t0 != nullptr) {
                if (subCategory == static_cast<cCycleQuestSubCategoryManager*>(t0)->getSubCategoryType()) {
                    return static_cast<cCycleQuestSubCategoryManager*>(t0)->getCycleContentsPeriod();
                }
            }
            if ((i0_3 + 1u) < v0_8) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
    }
    return nQuest::CYCLE_CONTENTS_PERIOD_NONE;
}

nQuest::CYCLE_CONTENTS_PERIOD cCycleQuestManagerBase::getCycleContentsPeriodFromScheduleId(nQuest::SCHEDULE_ID scheduleId) const {
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pMgr = mSubCategory[i];
        if (pMgr != nullptr) {
            cQuestTask* pTask = pMgr->getQuestTask(scheduleId);
            if (pTask != nullptr) {
                return pMgr->getCycleContentsPeriod();
            }
        }
    }
    return nQuest::CYCLE_CONTENTS_PERIOD_NONE;
}

nQuest::CYCLE_CONTENTS_PERIOD cCycleQuestManagerBase::getCycleContentsPeriodFromQuestId(nQuest::QUEST_ID questId) const {
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pMgr = mSubCategory[i];
        if (pMgr == nullptr) {
            continue;
        }
        cQuestTask* pTask = pMgr->getQuestTask(questId);
        if (pTask != nullptr) {
            return pMgr->getCycleContentsPeriod();
        }
        const u32 situationNum = pMgr->getSituationInfoArray().length();
        for (u32 j = 0; j < situationNum; j++) {
            nQuest::cCycleContentsSituationInfo* pInfo = pMgr->getSituationInfoArray()[j];
            if (pInfo->getQuestId() != questId) {
                continue;
            }
            return nQuest::CYCLE_CONTENTS_PERIOD_HOLDING;
        }
    }
    return nQuest::CYCLE_CONTENTS_PERIOD_NONE;
}

void cCycleQuestManagerBase::setCycleContentsPeriod(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory, nQuest::CYCLE_CONTENTS_PERIOD period) {
    u32 v0_8 = mSubCategory.mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_9 = 0;;) {
            MtObject* t0 = mSubCategory.mpArray[i0_9];
            if (t0 != nullptr) {
                if (subCategory == static_cast<cCycleQuestSubCategoryManager*>(t0)->getSubCategoryType()) {
                    static_cast<cCycleQuestSubCategoryManager*>(t0)->setCycleContentsPeriod(period);
                    return;
                }
            }
            if ((i0_9 + 1u) < v0_8) {
                i0_9 = i0_9 + 1u;
            } else {
                break;
            }
        }
    }
}

void cCycleQuestManagerBase::setCycleContentsPeriod(nQuest::SCHEDULE_ID cycleContentsScheduleId, nQuest::CYCLE_CONTENTS_PERIOD period) {
    cCycleQuestSubCategoryManager* pManager = this->getSubCategoryMgr(cycleContentsScheduleId);
    if (pManager != nullptr) {
        pManager->setCycleContentsPeriod(period);
    }
}

bool cCycleQuestManagerBase::getCategoryInfo(nQuest::SCHEDULE_ID cycleContentsScheduleId, nQuest::CYCLE_CONTENTS_CATEGORY& category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY& subCategory) const {
    category = nQuest::CYCLE_CONTENTS_CATEGORY_NONE;
    subCategory = nQuest::CYCLE_CONTENTS_SUB_CATEGORY_NONE;
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(cycleContentsScheduleId);
    if (pMgr == nullptr) {
        return false;
    }
    category = getCycleContentsCategory();
    subCategory = pMgr->getSubCategoryType();
    return true;
}

nQuest::SCHEDULE_ID cCycleQuestManagerBase::getCycleContentsScheduleIdFromSituation(nQuest::SCHEDULE_ID situationScheduleId) {
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pMgr = mSubCategory[i];
        if (pMgr == nullptr) {
            continue;
        }
        const u32 situationNum = pMgr->getSituationInfoArray().length();
        for (u32 j = 0; j < situationNum; j++) {
            nQuest::cCycleContentsSituationInfo* pInfo = pMgr->getSituationInfoArray()[j];
            if (pInfo == nullptr) {
                continue;
            }
            if (pInfo->getScheduleId() != situationScheduleId) {
                continue;
            }
            return pMgr->getCycleContentsScheduleId();
        }
    }
    return nQuest::INVALID_SCHEDULE_ID;
}

u32 cCycleQuestManagerBase::getQuestNum() const {
    u32 num = mQuestTask.mLength;
    u32 v0_9 = mSubCategory.mLength;
    u32 v1_8;
    if (v0_9 == 0) {
        v1_8 = num;
    } else {
        u32 i = 0;
        for (u32 v0_8 = num;;) {
            MtObject* * t0 = mSubCategory.mpArray;
            MtObject* t1 = t0[i];
            cCycleQuestSubCategoryManager* pSubCategoryMgr = static_cast<cCycleQuestSubCategoryManager*>(t1);
            u32 t2 = static_cast<cCycleQuestSubCategoryManager*>(t1)->getQuestNum();
            if (v0_9 != (i + 1u)) {
                i = i + 1u;
                v0_8 = v0_8 + t2;
            } else {
                v1_8 = v0_8 + t2;
                break;
            }
        }
    }
    return v1_8;
}

cQuestTask* cCycleQuestManagerBase::getQuestTask(u32 index) const {
    u32 min = 0;
    u32 max = mQuestTask.length();
    if (index < max) {
        return mQuestTask[index];
    }
    const u32 subCategoryNum = mSubCategory.length();
    for (u32 i = 0; i < subCategoryNum; i++) {
        cCycleQuestSubCategoryManager* pSubCategoryMgr = mSubCategory[i];
        min = max;
        max += pSubCategoryMgr->getQuestNum();
        if (min <= index && index < max) {
            return pSubCategoryMgr->getQuestTask(index - min);
        }
    }
    return nullptr;
}

cQuestTask* cCycleQuestManagerBase::getQuestTask(nQuest::SCHEDULE_ID scheduleId) const {
    const u32 taskNum = mQuestTask.length();
    for (u32 i = 0; i < taskNum; i++) {
        cQuestTask* pTask = mQuestTask[i];
        if (pTask == nullptr || pTask->getScheduleId() != scheduleId) {
            continue;
        }
        return pTask;
    }
    const u32 subCategoryNum = mSubCategory.length();
    for (u32 i = 0; i < subCategoryNum; i++) {
        cCycleQuestSubCategoryManager* pSubCategoryMgr = mSubCategory[i];
        cQuestTask* pTask = pSubCategoryMgr->getQuestTask(scheduleId);
        if (pTask != nullptr) {
            return pTask;
        }
    }
    return nullptr;
}

cQuestTask* cCycleQuestManagerBase::getQuestTask(nQuest::QUEST_ID questId) const {
    const u32 taskNum = mQuestTask.length();
    for (u32 i = 0; i < taskNum; i++) {
        cQuestTask* pTask = mQuestTask[i];
        if (pTask == nullptr || pTask->getQuestId() != questId) {
            continue;
        }
        return pTask;
    }
    const u32 subCategoryNum = mSubCategory.length();
    for (u32 i = 0; i < subCategoryNum; i++) {
        cCycleQuestSubCategoryManager* pSubCategoryMgr = mSubCategory[i];
        cQuestTask* pTask = pSubCategoryMgr->getQuestTask(questId);
        if (pTask != nullptr) {
            return pTask;
        }
    }
    return nullptr;
}

void cCycleQuestManagerBase::release() {
    const u32 taskNum = mQuestTask.length();
    for (u32 i = 0; i < taskNum; i++) {
        cQuestTask* pTask = mQuestTask[i];
        pTask->forceDelete();
    }
    setRno0(10);
    for (u32 i = 0; i < 3; i++) {
        mCyclePurpose[i] = -1;
    }
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pSubCategory = mSubCategory[i];
        pSubCategory->release();
        pSubCategory->move();
    }
    mSubCategory.deleteAll(true);
}

void cCycleQuestManagerBase::move() {
    if (mpGUIResult != nullptr) {
        if (!mpGUIResult->isEnable()) {
            mpGUIResult = nullptr;
        }
    }
    const u32 num = mSubCategory.mLength;
    if (num != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mSubCategory.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cCycleQuestSubCategoryManager*>(mSubCategory.getBuffer()[static_cast<int>(i0_3)])->move();
            }
            if (num != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    this->cQuestManagerBase::move();
    switch (static_cast<unsigned int>(mR0 - 1)) {
        case 0:
        {
            routineInitialize();
            return;
        }
        case 1:
        {
            routineDemo();
            return;
        }
        case 2:
        {
            mR0 = 4;
            mR1 = 0;
            return;
        }
        case 3:
        {
            if (mR1 == 1) {
                mainMove();
                return;
            } else {
                if (mR1 == 0) {
                    mainInit();
                    return;
                } else {
                    return;
                }
            }
            break;
        }
        case 4:
        {
            mR0 = 8;
            mR1 = 0;
            return;
        }
        case 5:
        {
            routineFailed();
            return;
        }
        case 6:
        {
            routineInterrupt();
            return;
        }
        case 7:
        {
            (sQuestManagerExt::mpInstance)->sQuestManagerExt::finishCycleContentsTimer();
            sChat* t0 = sChat::getInstance();
            t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 161u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
            mR0 = 9;
            mR1 = 0;
            return;
        }
        case 8:
        {
            routineResult();
            return;
        }
        case 9:
        {
            (sFlag::mpInstance)->sFlag::setFlag(4u, 2u, false, true, false);
            sQuestManagerExt::getInstance()->finishCycleContentsTimer();
            sQuestManagerExt::getInstance()->resetHasCycleContentsPlayEndNotice();
            mR0 = 0;
            mR1 = 0;
            return;
        }
        default:
        {
            return;
        }
    }
}

bool cCycleQuestManagerBase::registMainTask(nQuest::SCHEDULE_ID cycleContentsScheduleId, nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, u32 baseLevel, const MtTypedArray<CDataQuestProcessState>& processList, const MtTypedArray<CDataQuestEnemyInfo>& enemyInfoList, const MtTypedArray<CDataQuestLayoutFlagSetInfo>& layoutFlagSetInfoList) {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(cycleContentsScheduleId);
    if (pMgr == nullptr) {
        return false;
    }
    bool result = pMgr->registMainTask(questId, scheduleId, baseLevel, processList, enemyInfoList, layoutFlagSetInfoList);
    if (!result) {
        return false;
    }
    mPlayCycleContentsScheduleId = cycleContentsScheduleId;
    mPlaySituationQuestId = questId;
    return true;
}

void cCycleQuestManagerBase::notifyLeaveParty() {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr == nullptr) {
        return;
    }
    cQuestTask* pMainTask = pMgr->getMainTask();
    if (pMainTask == nullptr) {
        return;
    }
    pMainTask->forceDelete();
    setRno0(R0_FINALIZE);
}

void cCycleQuestManagerBase::callbackCycleContentsEnable(nQuest::SCHEDULE_ID cycleContentsScheduleId, bool isEnable) {
    cCycleQuestSubCategoryManager* pMgr = this->getSubCategoryMgr(cycleContentsScheduleId);
    if (pMgr != nullptr) {
        if (!isEnable) {
            if (isPlayNow()) {
                interruptCycleQuest();
            }
        }
        pMgr->callbackCycleContentsEnable(isEnable);
    }
}

void cCycleQuestManagerBase::deleteTaskWithoutMainTaskAll() {
    const u32 taskNum = mQuestTask.mLength;
    if (taskNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mQuestTask.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                static_cast<cQuestTask*>(mQuestTask.getBuffer()[static_cast<int>(i0_3)])->forceDelete();
            }
            if (taskNum != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    const u32 num = mSubCategory.mLength;
    if (num != 0) {
        for (unsigned int i3_3 = 0;;) {
            if (mSubCategory.getBuffer()[static_cast<int>(i3_3)] != nullptr) {
                static_cast<cCycleQuestSubCategoryManager*>(mSubCategory.getBuffer()[static_cast<int>(i3_3)])->deleteTaskWithoutMainTask();
            }
            if (num != (i3_3 + 1u)) {
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cCycleQuestManagerBase::deleteTaskWithoutMainTask(nQuest::SCHEDULE_ID cycleContentsScheduleId) {
    const u32 taskNum = mQuestTask.length();
    for (u32 i = 0; i < taskNum; i++) {
        cQuestTask* pTask = mQuestTask[i];
        if (pTask == nullptr) {
            continue;
        }
        pTask->forceDelete();
    }
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(cycleContentsScheduleId);
    if (pMgr != nullptr) {
        pMgr->deleteTaskWithoutMainTask();
    }
}

void cCycleQuestManagerBase::deleteQuestTask(cQuestTask* pTask) {
    this->cQuestManagerBase::deleteQuestTask(pTask);
}

bool cCycleQuestManagerBase::isEndFlowNow() {
    return static_cast<unsigned int>(mR0 - 5) <= 5;
}

u32 cCycleQuestManagerBase::getEnemyResultPoint(u32 enemyId) {
    if (!mHasPointList) {
        return 0;
    }
    const u32 enemyNodeNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsPointListRef().m_QuestEnemyPointList.length();
    for (u32 i = 0; i < enemyNodeNum; i++) {
        CDataQuestPointDetailRecord* pNode = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsPointListRef().m_QuestEnemyPointList[i];
        if (pNode->m_unQuestPointRecordId == enemyId) {
            return pNode->m_unPoint;
        }
    }
    return 0;
}

void cCycleQuestManagerBase::addDieEmInfo(u32 emId) {
    if (isFinish() || sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
        return;
    }
    const u32 num = mDieEmInfo.length();
    for (u32 i = 0; i < num; i++) {
        if (mDieEmInfo[i]->mEmId == emId) {
            ++(*mDieEmInfo[i]);
            return;
        }
    }
    mDieEmInfo.add(new (16u) cDieEmInfo(emId));
}

void cCycleQuestManagerBase::addExtraPoint(u32 exPtNo) {
    if (hasExtraPoint(exPtNo)) {
        return;
    }
    cExtraPoint* pExPt = new cExtraPoint(exPtNo);
    mExtraPointList.add(pExPt);
}

const nQuest::cCycleContentsSituationInfo* cCycleQuestManagerBase::getSituationInfo(nQuest::SCHEDULE_ID scheduleId) const {
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pMgr = mSubCategory[i];
        if (pMgr == nullptr) {
            continue;
        }
        const u32 situationNum = pMgr->getSituationInfoArray().length();
        for (u32 j = 0; j < situationNum; j++) {
            nQuest::cCycleContentsSituationInfo* pInfo = pMgr->getSituationInfoArray()[j];
            if (pInfo == nullptr || pInfo->getScheduleId() != scheduleId) {
                continue;
            }
            return pInfo;
        }
    }
    return nullptr;
}

nQuest::SCHEDULE_ID cCycleQuestManagerBase::getScheduleIdFromNoticeType(nQuest::CYCLE_CONTENTS_NOTICE_TYPE noticeType, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(subCategory);
    if (pMgr == nullptr) {
        return nQuest::INVALID_SCHEDULE_ID;
    }
    return pMgr->getScheduleIdFromNoticeType(noticeType);
}

nQuest::CYCLE_CONTENTS_NOTICE_TYPE cCycleQuestManagerBase::getNoticeType(nQuest::SCHEDULE_ID scheduleId) const {
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pMgr = mSubCategory[i];
        if (pMgr != nullptr) {
            cQuestTask* pTask = pMgr->getQuestTask(scheduleId);
            if (pTask != nullptr) {
                return pMgr->getNoticeType(scheduleId);
            }
        }
    }
    return static_cast<nQuest::CYCLE_CONTENTS_NOTICE_TYPE>(0);
}

bool cCycleQuestManagerBase::isDistributeSubCategory(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    return getSubCategoryMgr(subCategory) != nullptr;
}

bool cCycleQuestManagerBase::isThereInPeriod(nQuest::CYCLE_CONTENTS_PERIOD period) const {
    const u32 num = mSubCategory.mLength;
    if (num != 0) {
        for (u32 i = 0;;) {
            if (mSubCategory.mpArray[i] != nullptr) {
                if (period == static_cast<cCycleQuestSubCategoryManager*>(mSubCategory.mpArray[i])->getCycleContentsPeriod()) {
                    return true;
                }
            }
            if ((i + 1u) < num) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

bool cCycleQuestManagerBase::isThereInPeriod(nQuest::CYCLE_CONTENTS_PERIOD period, nQuest::SCHEDULE_ID csid) const {
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pMgr = mSubCategory[i];
        if (pMgr == nullptr || pMgr->getCycleContentsScheduleId() != csid) {
            continue;
        }
        if (pMgr->getCycleContentsPeriod() == period) {
            return true;
        }
    }
    return false;
}

u32 cCycleQuestManagerBase::getCycleContentsScheduleIdFromQuestScheduleId(nQuest::SCHEDULE_ID ScheduleId) {
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pMgr = mSubCategory[i];
        if (pMgr == nullptr) {
            continue;
        }
        const u32 situationNum = pMgr->getSituationInfoArray().length();
        for (u32 j = 0; j < situationNum; j++) {
            nQuest::cCycleContentsSituationInfo* pInfo = pMgr->getSituationInfoArray()[j];
            if (pInfo == nullptr) {
                continue;
            }
            if (pInfo->getScheduleId() != ScheduleId) {
                continue;
            }
            return pMgr->getCycleContentsScheduleId();
        }
    }
    return 0;
}

void cCycleQuestManagerBase::setDistributSituation(void* pPacket) {
    nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE*>(pPacket);
    if (pNoticePacket == nullptr) {
        return;
    }
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(nQuest::SCHEDULE_ID(pNoticePacket->CycleContentsScheduleId()));
    if (pMgr != nullptr) {
        pMgr->setDistributeSituation(pNoticePacket->QuestContentsSituationInfoList());
    }
}

void cCycleQuestManagerBase::registSituationInfo(nQuest::SCHEDULE_ID cycleContentsScheduleId, const QuestContentsSituationInfoDetailVec& list) {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(cycleContentsScheduleId);
    if (pMgr != nullptr) {
        pMgr->registSituationInfo(list);
    }
}

nQuest::QUEST_ID cCycleQuestManagerBase::getQuestId(u32 period, u32 situationNo, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(subCategory);
    if (pMgr == nullptr) {
        return nQuest::INVALID_QUEST_ID;
    }
    return pMgr->getQuestId(period, situationNo);
}

cCycleQuestManagerBase::cCycleQuestManagerBase(MT_CTSTR managerName) : cQuestManagerBase(managerName), mpGUIResult(nullptr), mNowResultPoint(0), mNowResultPointEx(0), mWaitResult(0.0f), mR0(0), mR1(0), mNextR0(0), mNextR1(0), mIsLeader(false), mIsClear(false), mIsInterrupt(false), mIsFailed(false), mIsStart(false), mHasPointList(false), mIsAcceptReward(false), mIsRewardNothing(false), mIsDispRewardMessage(false), mStartWaitTimer(0.0f), mStartPos(0) {
    for (u32 i = 0; i < 3; i++) {
        mCyclePurpose[i] = -1;
    }
}

cCycleQuestManagerBase::~cCycleQuestManagerBase() {
    mDieEmInfo.deleteAll(true);
    mExtraPointList.deleteAll(true);
    const u32 num = mSubCategory.length();
    for (u32 i = 0; i < num; i++) {
        cCycleQuestSubCategoryManager* pSubCategory = mSubCategory[i];
        pSubCategory->release();
        pSubCategory->move();
    }
    mSubCategory.deleteAll(true);
    release();
}

const MtDTI& cCycleQuestManagerBase::getDTI() const {
    return cCycleQuestManagerBase::DTI;
}

cCycleQuestManagerBase::cExtraPoint::~cExtraPoint() {
}

const MtDTI& cCycleQuestManagerBase::cDieEmInfo::getDTI() const {
    return cCycleQuestManagerBase::cDieEmInfo::DTI;
}

inline cCycleQuestManagerBase::cDieEmInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycleQuestManagerBase::cDieEmInfo::MyDTI cCycleQuestManagerBase::cDieEmInfo::DTI("cCycleQuestManagerBase::cDieEmInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline cCycleQuestManagerBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycleQuestManagerBase::MyDTI cCycleQuestManagerBase::DTI("cCycleQuestManagerBase", &::cQuestManagerBase::DTI, 232ul, 0u, 1u);

inline u32 cCycleQuestManagerBase::cDieEmInfo::getDieNum() const {
    return mDieNum;
}

template MtTypedArray<cCycleQuestManagerBase::cExtraPoint>::~MtTypedArray();

template MtTypedArray<cCycleQuestManagerBase::cDieEmInfo>::~MtTypedArray();

template MtTypedArray<cCycleQuestSubCategoryManager>::~MtTypedArray();

