// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nQuest.h"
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
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIMissionResult.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCycleQuestManagerBase::getDTI() const {
    return cCycleQuestManagerBase::DTI;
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

__attribute__((weak)) nQuest::QUEST_ID cCycleQuestManagerBase::getMainTaskQuestId() const {
    DDON_STUB("cCycleQuestManagerBase::getMainTaskQuestId")
    __builtin_unreachable();
}

u32 cCycleQuestManagerBase::getCyclePurposeNum() const {
    return static_cast<u32>(((mCyclePurpose[0] != -1) + (mCyclePurpose[1] != -1)) + (mCyclePurpose[2] != -1));
}

s32 cCycleQuestManagerBase::getCyclePurposeNo(u32 idx) const {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void cCycleQuestManagerBase::routineInitialize() {
    DDON_STUB("cCycleQuestManagerBase::routineInitialize")
    /* stub */
}

__attribute__((weak)) void cCycleQuestManagerBase::routineDemo() {
    DDON_STUB("cCycleQuestManagerBase::routineDemo")
    /* stub */
}

__attribute__((weak)) void cCycleQuestManagerBase::routineFailed() {
    DDON_STUB("cCycleQuestManagerBase::routineFailed")
    /* stub */
}

__attribute__((weak)) void cCycleQuestManagerBase::routineInterrupt() {
    DDON_STUB("cCycleQuestManagerBase::routineInterrupt")
    /* stub */
}

void cCycleQuestManagerBase::routineResult() {
    // Approximate from the ELF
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

__attribute__((weak)) void cCycleQuestManagerBase::mainInit() {
    DDON_STUB("cCycleQuestManagerBase::mainInit")
    /* stub */
}

__attribute__((weak)) void cCycleQuestManagerBase::mainMove() {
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

void cCycleQuestManagerBase::initResult() {
    mWaitResult = sMain::getInstance()->getFps() * 10.0f;
}

__attribute__((weak)) bool cCycleQuestManagerBase::moveWaitResult() {
    DDON_STUB("cCycleQuestManagerBase::moveWaitResult")
    return {};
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

bool cCycleQuestManagerBase::isClear() const {
    return mIsClear;
}

bool cCycleQuestManagerBase::isInterrupt() const {
    return mIsInterrupt;
}

bool cCycleQuestManagerBase::isFailed() const {
    return mIsFailed;
}

__attribute__((weak)) void cCycleQuestManagerBase::interruptCycleQuest() {
    DDON_STUB("cCycleQuestManagerBase::interruptCycleQuest")
    /* stub */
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

__attribute__((weak)) nQuest::SCHEDULE_ID cCycleQuestManagerBase::getCycleContentsScheduleId(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    DDON_STUB("cCycleQuestManagerBase::getCycleContentsScheduleId")
    __builtin_unreachable();
}

__attribute__((weak)) void cCycleQuestManagerBase::setCycleContentsScheduleId(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory, nQuest::SCHEDULE_ID scheduleId) {
    DDON_STUB("cCycleQuestManagerBase::setCycleContentsScheduleId")
    /* stub */
}

nQuest::CYCLE_CONTENTS_PERIOD cCycleQuestManagerBase::getCycleContentsPeriodFromSubCategory(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    // Approximate from the ELF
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

__attribute__((weak)) nQuest::CYCLE_CONTENTS_PERIOD cCycleQuestManagerBase::getCycleContentsPeriodFromScheduleId(nQuest::SCHEDULE_ID scheduleId) const {
    DDON_STUB("cCycleQuestManagerBase::getCycleContentsPeriodFromScheduleId")
    return {};
}

__attribute__((weak)) nQuest::CYCLE_CONTENTS_PERIOD cCycleQuestManagerBase::getCycleContentsPeriodFromQuestId(nQuest::QUEST_ID questId) const {
    DDON_STUB("cCycleQuestManagerBase::getCycleContentsPeriodFromQuestId")
    return {};
}

void cCycleQuestManagerBase::setCycleContentsPeriod(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory, nQuest::CYCLE_CONTENTS_PERIOD period) {
    // Approximate from the ELF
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

__attribute__((weak)) void cCycleQuestManagerBase::setCycleContentsPeriod(nQuest::SCHEDULE_ID cycleContentsScheduleId, nQuest::CYCLE_CONTENTS_PERIOD period) {
    DDON_STUB("cCycleQuestManagerBase::setCycleContentsPeriod")
    /* stub */
}

__attribute__((weak)) bool cCycleQuestManagerBase::getCategoryInfo(nQuest::SCHEDULE_ID cycleContentsScheduleId, nQuest::CYCLE_CONTENTS_CATEGORY& category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY& subCategory) const {
    DDON_STUB("cCycleQuestManagerBase::getCategoryInfo")
    return {};
}

__attribute__((weak)) nQuest::SCHEDULE_ID cCycleQuestManagerBase::getCycleContentsScheduleIdFromSituation(nQuest::SCHEDULE_ID situationScheduleId) {
    DDON_STUB("cCycleQuestManagerBase::getCycleContentsScheduleIdFromSituation")
    __builtin_unreachable();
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

__attribute__((weak)) void cCycleQuestManagerBase::setFailedQuestAnnounce(u32 commonDialog) {
    DDON_STUB("cCycleQuestManagerBase::setFailedQuestAnnounce")
    /* stub */
}

MT_CTSTR cCycleQuestManagerBase::getPlaySituationName() const {
    MT_CTSTR t0 = sQuestManagerExt::getInstance()->getQuestName(mPlaySituationQuestId);
    return t0;
}

cCycleQuestSubCategoryManager* cCycleQuestManagerBase::getSubCategoryMgr(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    // Approximate from the ELF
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

__attribute__((weak)) cCycleQuestSubCategoryManager* cCycleQuestManagerBase::getSubCategoryMgr(nQuest::SCHEDULE_ID cycleContentsScheduleId) const {
    DDON_STUB("cCycleQuestManagerBase::getSubCategoryMgr")
    return nullptr;
}

u32 cCycleQuestManagerBase::getQuestNum() const {
    // Approximate from the ELF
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

__attribute__((weak)) cQuestTask* cCycleQuestManagerBase::getQuestTask(u32 index) const {
    DDON_STUB("cCycleQuestManagerBase::getQuestTask")
    return nullptr;
}

__attribute__((weak)) cQuestTask* cCycleQuestManagerBase::getQuestTask(nQuest::SCHEDULE_ID scheduleId) const {
    DDON_STUB("cCycleQuestManagerBase::getQuestTask")
    return nullptr;
}

__attribute__((weak)) cQuestTask* cCycleQuestManagerBase::getQuestTask(nQuest::QUEST_ID questId) const {
    DDON_STUB("cCycleQuestManagerBase::getQuestTask")
    return nullptr;
}

__attribute__((weak)) void cCycleQuestManagerBase::release() {
    DDON_STUB("cCycleQuestManagerBase::release")
    /* stub */
}

__attribute__((weak)) void cCycleQuestManagerBase::move() {
    DDON_STUB("cCycleQuestManagerBase::move")
    /* stub */
}

__attribute__((weak)) bool cCycleQuestManagerBase::registMainTask(nQuest::SCHEDULE_ID cycleContentsScheduleId, nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, u32 baseLevel, const MtTypedArray<CDataQuestProcessState>& processList, const MtTypedArray<CDataQuestEnemyInfo>& enemyInfoList, const MtTypedArray<CDataQuestLayoutFlagSetInfo>& layoutFlagSetInfoList) {
    DDON_STUB("cCycleQuestManagerBase::registMainTask")
    return {};
}

__attribute__((weak)) void cCycleQuestManagerBase::notifyLeaveParty() {
    DDON_STUB("cCycleQuestManagerBase::notifyLeaveParty")
    /* stub */
}

__attribute__((weak)) void cCycleQuestManagerBase::callbackCycleContentsEnable(nQuest::SCHEDULE_ID cycleContentsScheduleId, bool isEnable) {
    DDON_STUB("cCycleQuestManagerBase::callbackCycleContentsEnable")
    /* stub */
}

void cCycleQuestManagerBase::deleteTaskWithoutMainTaskAll() {
    // Approximate from the ELF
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

__attribute__((weak)) void cCycleQuestManagerBase::deleteTaskWithoutMainTask(nQuest::SCHEDULE_ID cycleContentsScheduleId) {
    DDON_STUB("cCycleQuestManagerBase::deleteTaskWithoutMainTask")
    /* stub */
}

void cCycleQuestManagerBase::deleteQuestTask(cQuestTask* pTask) {
    this->cQuestManagerBase::deleteQuestTask(pTask);
}

bool cCycleQuestManagerBase::isEndFlowNow() {
    // Approximate from the ELF
    return static_cast<unsigned int>(mR0 - 5) <= 5;
}

__attribute__((weak)) void cCycleQuestManagerBase::calcResultPoint() {
    DDON_STUB("cCycleQuestManagerBase::calcResultPoint")
    /* stub */
}

void cCycleQuestManagerBase::callbackGetCycleContentsPointList(u32 errorCode) {
    if (errorCode != 0) {
        return;
    }
    mHasPointList = true;
}

__attribute__((weak)) u32 cCycleQuestManagerBase::getEnemyResultPoint(u32 enemyId) {
    DDON_STUB("cCycleQuestManagerBase::getEnemyResultPoint")
    return {};
}

__attribute__((weak)) void cCycleQuestManagerBase::addDieEmInfo(u32 emId) {
    DDON_STUB("cCycleQuestManagerBase::addDieEmInfo")
    /* stub */
}

__attribute__((weak)) void cCycleQuestManagerBase::addExtraPoint(u32 exPtNo) {
    DDON_STUB("cCycleQuestManagerBase::addExtraPoint")
    /* stub */
}

__attribute__((weak)) const nQuest::cCycleContentsSituationInfo* cCycleQuestManagerBase::getSituationInfo(nQuest::SCHEDULE_ID scheduleId) const {
    DDON_STUB("cCycleQuestManagerBase::getSituationInfo")
    return nullptr;
}

__attribute__((weak)) nQuest::SCHEDULE_ID cCycleQuestManagerBase::getScheduleIdFromNoticeType(nQuest::CYCLE_CONTENTS_NOTICE_TYPE noticeType, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    DDON_STUB("cCycleQuestManagerBase::getScheduleIdFromNoticeType")
    __builtin_unreachable();
}

__attribute__((weak)) nQuest::CYCLE_CONTENTS_NOTICE_TYPE cCycleQuestManagerBase::getNoticeType(nQuest::SCHEDULE_ID scheduleId) const {
    DDON_STUB("cCycleQuestManagerBase::getNoticeType")
    return {};
}

__attribute__((weak)) bool cCycleQuestManagerBase::isDistributeSubCategory(nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    DDON_STUB("cCycleQuestManagerBase::isDistributeSubCategory")
    return {};
}

bool cCycleQuestManagerBase::isThereInPeriod(nQuest::CYCLE_CONTENTS_PERIOD period) const {
    // Approximate from the ELF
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

__attribute__((weak)) bool cCycleQuestManagerBase::isThereInPeriod(nQuest::CYCLE_CONTENTS_PERIOD period, nQuest::SCHEDULE_ID csid) const {
    DDON_STUB("cCycleQuestManagerBase::isThereInPeriod")
    return {};
}

__attribute__((weak)) u32 cCycleQuestManagerBase::getCycleContentsScheduleIdFromQuestScheduleId(nQuest::SCHEDULE_ID ScheduleId) {
    DDON_STUB("cCycleQuestManagerBase::getCycleContentsScheduleIdFromQuestScheduleId")
    return {};
}

__attribute__((weak)) void cCycleQuestManagerBase::registSituationInfo(nQuest::SCHEDULE_ID cycleContentsScheduleId, const QuestContentsSituationInfoDetailVec& list) {
    DDON_STUB("cCycleQuestManagerBase::registSituationInfo")
    /* stub */
}

__attribute__((weak)) void cCycleQuestManagerBase::setDistributSituation(void* pPacket) {
    DDON_STUB("cCycleQuestManagerBase::setDistributSituation")
    /* stub */
}

__attribute__((weak)) nQuest::QUEST_ID cCycleQuestManagerBase::getQuestId(u32 period, u32 situationNo, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    DDON_STUB("cCycleQuestManagerBase::getQuestId")
    __builtin_unreachable();
}

__attribute__((noinline)) cCycleQuestManagerBase::~cCycleQuestManagerBase() {
    DDON_STUB("cCycleQuestManagerBase::~cCycleQuestManagerBase")
    /* stub */
}

inline cCycleQuestManagerBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycleQuestManagerBase::MyDTI cCycleQuestManagerBase::DTI("cCycleQuestManagerBase", &::cQuestManagerBase::DTI, 232ul, 0u, 1u);

MtObject* cCycleQuestManagerBase::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cCycleQuestManagerBase::cDieEmInfo::getDTI() const {
    return cCycleQuestManagerBase::cDieEmInfo::DTI;
}

inline cCycleQuestManagerBase::cDieEmInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycleQuestManagerBase::cDieEmInfo::MyDTI cCycleQuestManagerBase::cDieEmInfo::DTI("cCycleQuestManagerBase::cDieEmInfo", &::MtObject::DTI, 16ul, 0u, 0u);

__attribute__((weak)) MtObject* cCycleQuestManagerBase::cDieEmInfo::MyDTI::newInstance() const {
    DDON_STUB("cCycleQuestManagerBase::cDieEmInfo::MyDTI::newInstance")
    return nullptr;
}

cCycleQuestManagerBase::cExtraPoint::~cExtraPoint() {
}

template MtTypedArray<cCycleQuestManagerBase::cDieEmInfo>::~MtTypedArray();

template MtTypedArray<cCycleQuestManagerBase::cExtraPoint>::~MtTypedArray();

template MtTypedArray<cCycleQuestSubCategoryManager>::~MtTypedArray();

