// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEndContentsManager::getDTI() const {
    return cEndContentsManager::DTI;
}

void* cEndContentsManager::operator new(size_t sz, u32 align) {
    return cEndContentsManager::getAllocator()->memAlloc(sz, align, cEndContentsManager::DTI.getID());
}

bool cEndContentsManager::isPlayNow() const {
    return mRno0 != 0;
}

bool cEndContentsManager::isPlayEnd() const {
    return mRno0 > 4;
}

bool cEndContentsManager::isDispPurpose() const {
    // Approximate from the ELF
    if (mRno0 <= 8) {
        return static_cast<bool>((248ul >> static_cast<unsigned long>(mRno0 & 31)) & 1ul);
    } else {
        return true;
    }
}

bool cEndContentsManager::isDispTimer() const {
    // Approximate from the ELF
    if (mRno0 <= 8) {
        return static_cast<bool>((248ul >> static_cast<unsigned long>(mRno0 & 31)) & 1ul);
    } else {
        return true;
    }
}

__attribute__((weak)) nQuest::QUEST_ID cEndContentsManager::getMainTaskQuestId() const {
    DDON_STUB("cEndContentsManager::getMainTaskQuestId")
    __builtin_unreachable();
}

u32 cEndContentsManager::getEndContentsGroupNo(u32 NpcId) {
    // Approximate from the ELF
    for (unsigned int i0_1 = 0; i0_1 <= 3u; i0_1 = i0_1 + 1u) {
        if (mEndContentsGroupInfo[i0_1].mEntryNpcId == NpcId) {
            return mEndContentsGroupInfo[i0_1].getGroupNo();
        }
    }
    return 0;
}

u32 cEndContentsManager::getEndContentsEntryNpcId(u32 GroupNo) {
    // Approximate from the ELF
    for (unsigned int i0_1 = 0; i0_1 <= 3u; i0_1 = i0_1 + 1u) {
        if (mEndContentsGroupInfo[i0_1].mEndContentsGroupNo == GroupNo) {
            return mEndContentsGroupInfo[i0_1].getEntryNpcId();
        }
    }
    return 0;
}

u32 cEndContentsManager::getEndContentsPurposeNum() const {
    return static_cast<u32>(((mEndContentsPurpose[0] != -1) + (mEndContentsPurpose[1] != -1)) + (mEndContentsPurpose[2] != -1));
}

s32 cEndContentsManager::getEndContentsPurposeNo(u32 idx) const {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void cEndContentsManager::clearEndContents() {
    DDON_STUB("cEndContentsManager::clearEndContents")
    /* stub */
}

__attribute__((weak)) void cEndContentsManager::interruptEndContents() {
    DDON_STUB("cEndContentsManager::interruptEndContents")
    /* stub */
}

__attribute__((weak)) void cEndContentsManager::failedEndContents() {
    DDON_STUB("cEndContentsManager::failedEndContents")
    /* stub */
}

__attribute__((weak)) void cEndContentsManager::exitEndContents() {
    DDON_STUB("cEndContentsManager::exitEndContents")
    /* stub */
}

void cEndContentsManager::reqPlayStartDemoAfterJump() {
    mRno0 = 1;
    mRno1 = 0;
    mNextR0 = 2;
    mNextR1 = 2;
}

void cEndContentsManager::reset() {
    // Approximate from the ELF
    mEndContentsPurpose[2] = -1;
    mEndContentsPurpose[0] = -1;
    mEndContentsPurpose[1] = -1;
    mRno0 = 0;
    mRno1 = 0;
    mStartWaitTimer = 0.0f;
}

__attribute__((weak)) void cEndContentsManager::move() {
    DDON_STUB("cEndContentsManager::move")
    /* stub */
}

__attribute__((weak)) bool cEndContentsManager::registMainTask(nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, u32 baseLevel, const MtTypedArray<CDataQuestProcessState>& processList, const MtTypedArray<CDataQuestEnemyInfo>& enemyInfoList, const MtTypedArray<CDataQuestLayoutFlagSetInfo>& layoutFlagSetInfoList) {
    DDON_STUB("cEndContentsManager::registMainTask")
    return {};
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

__attribute__((weak)) void cEndContentsManager::moveEndContentsDemo() {
    DDON_STUB("cEndContentsManager::moveEndContentsDemo")
    /* stub */
}

__attribute__((weak)) void cEndContentsManager::moveEndContentsFailed() {
    DDON_STUB("cEndContentsManager::moveEndContentsFailed")
    /* stub */
}

__attribute__((weak)) void cEndContentsManager::moveEndContentsEnd() {
    DDON_STUB("cEndContentsManager::moveEndContentsEnd")
    /* stub */
}

void cEndContentsManager::deleteQuestTask(cQuestTask* pTask) {
    if (pTask == mpMainTask) {
        mpMainTask = nullptr;
    }
    this->cQuestManagerBase::deleteQuestTask(pTask);
}

__attribute__((weak)) void cEndContentsManager::callbackClear(nQuest::SCHEDULE_ID scheduleId, bool isParty) {
    DDON_STUB("cEndContentsManager::callbackClear")
    /* stub */
}

u32 cEndContentsManager::getQuestManagerType() const {
    return 8;
}

void cEndContentsManager::setPlayStartQuestId(nQuest::QUEST_ID questId) {
    mPlayStartQuestId.mQuestId = questId.mQuestId;
}

s32 cEndContentsManager::getEndContentsListIndex() const {
    // Approximate from the ELF
    if (mContentsListIndex >= static_cast<int>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket()->m_EndContentsGroup.m_TimeGainQuestList.mLength)) {
        return -1;
    } else {
        return mContentsListIndex;
    }
}

__attribute__((weak)) void cEndContentsManager::addDistEndContents(const CTimeGainQuestList* pQuestList) {
    DDON_STUB("cEndContentsManager::addDistEndContents")
    /* stub */
}

void cEndContentsManager::resetDistEndContentsList() {
    // Approximate from the ELF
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

__attribute__((weak)) nQuest::QUEST_ID cEndContentsManager::getDistEndContentsQuestId(nQuest::SCHEDULE_ID scheduleId) const {
    DDON_STUB("cEndContentsManager::getDistEndContentsQuestId")
    __builtin_unreachable();
}

__attribute__((weak)) nQuest::cEndContentsGroupQuestInfo* cEndContentsManager::getEndContentsGroupQuestInfo() const {
    DDON_STUB("cEndContentsManager::getEndContentsGroupQuestInfo")
    return nullptr;
}

__attribute__((weak)) nQuest::cEndContentsGroupQuestInfo* cEndContentsManager::getEndContentsGroupQuestInfo(nQuest::SCHEDULE_ID scheduleId) const {
    DDON_STUB("cEndContentsManager::getEndContentsGroupQuestInfo")
    return nullptr;
}

bool cEndContentsManager::isEndFlowNow() {
    // Approximate from the ELF
    return static_cast<unsigned int>(mRno0 - 5) <= 4;
}

void cEndContentsManager::getQuestList() {
    this->cQuestManagerBase::getQuestList();
}

__attribute__((noinline)) cEndContentsManager::~cEndContentsManager() {
    DDON_STUB("cEndContentsManager::~cEndContentsManager")
    /* stub */
}

inline cEndContentsManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEndContentsManager::MyDTI cEndContentsManager::DTI("cEndContentsManager", &::cQuestManagerBase::DTI, 216ul, 0u, 0u);

__attribute__((weak)) MtObject* cEndContentsManager::MyDTI::newInstance() const {
    DDON_STUB("cEndContentsManager::MyDTI::newInstance")
    return nullptr;
}

cEndContentsManager::cEndContentsGroupInfo::~cEndContentsGroupInfo() {
}

template MtTypedArray<nQuest::cEndContentsGroupQuestInfo>::~MtTypedArray();

