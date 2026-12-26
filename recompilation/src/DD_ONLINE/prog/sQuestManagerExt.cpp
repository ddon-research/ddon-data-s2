// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sQuestManagerExt.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/PacketData/Ranking.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Warp.h"
#include "aMenu.h"
#include "aStage.h"
#include "cActiveQuestManager.h"
#include "../../XFramework/cArea.h"
#include "cAreaHit.h"
#include "cAreaReleaseManager.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCycle04QuestManager.h"
#include "cCycleQuestManagerBase.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cEndContentsManager.h"
#include "cGUIUtility.h"
#include "cLightQuestManager.h"
#include "cMainQuestManager.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "cPRTManager.h"
#include "cPawnQuestManager.h"
#include "cQuestDeliverManager.h"
#include "cQuestEventArg.h"
#include "cQuestEventManager.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestManagerBase.h"
#include "cQuestMarkerManager.h"
#include "cQuestMemoryPool.h"
#include "cQuestPartyManager.h"
#include "cQuestPhaseManager.h"
#include "cQuestPhaseState.h"
#include "cQuestResourceLoadManager.h"
#include "cQuestResourceManager.h"
#include "cQuestSvNoticeManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestSyncDataManager.h"
#include "cQuestTask.h"
#include "cScenario.h"
#include "cSetQuestManager.h"
#include "../../XFramework/cSystem.h"
#include "cTutorialQuestManager.h"
#include "../../XFramework/cUnit.h"
#include "cWorldSettingQuestManager.h"
#include "cpLayout.h"
#include "cpNpc.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rJobMasterCtrl.h"
#include "rNamedParam.h"
#include "rNpcMeetingPlace.h"
#include "rOmParam.h"
#include "rTutorialQuestGroup.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sScenario.h"
#include "sSetManager.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uOmModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sQuestManagerExt::getDTI() const {
    return sQuestManagerExt::DTI;
}

void* sQuestManagerExt::operator new(size_t sz, u32 align) {
    return sQuestManagerExt::getAllocator()->memAlloc(sz, align, sQuestManagerExt::DTI.getID());
}

bool sQuestManagerExt::isReqDeliverItem() const {
    return this->getQuestDeliverMgr()->isReqDeliverItem();
}

const nQuest::cQuestDeliverRequestInfo* sQuestManagerExt::getQuestDeliverRequestInfo(const nQuest::SCHEDULE_ID& scheduleId) const {
    return this->getQuestDeliverMgr()->getQuestDeliverRequestInfo(scheduleId);
}

const nQuest::cQuestDeliveredInfo* sQuestManagerExt::getQuestDeliveredInfo(const nQuest::SCHEDULE_ID& scheduleId) const {
    return this->getQuestDeliverMgr()->getQuestDeliveredInfo(scheduleId);
}

__attribute__((weak)) bool sQuestManagerExt::fulfillDeliver(const nQuest::SCHEDULE_ID& scheduleId) const {
    DDON_STUB("sQuestManagerExt::fulfillDeliver")
    return {};
}

void sQuestManagerExt::decideDeliverItem(const nQuest::SCHEDULE_ID& scheduleId) {
    cQuestTask* pTask = getQuestTask(scheduleId);
    if (pTask != nullptr) {
        nQuest::cQuestDeliverRequestInfo* pReqInfo = pTask->getDeliverRequestInfo();
        if (pReqInfo != nullptr && pReqInfo->mItemList.length() != 0) {
            getQuestDeliverMgr()->decideDeliverItem(scheduleId, pReqInfo->mItemList[0]->mItemId);
        }
    }
}

void sQuestManagerExt::deliverItem(const nQuest::SCHEDULE_ID& scheduleId, ItemUIDListVec& itemUIDList) {
    this->getQuestDeliverMgr()->deliverItem(scheduleId, itemUIDList);
}

void sQuestManagerExt::updateDeliveredInfo(nQuest::SCHEDULE_ID scheduleId, u32 charcterId, const MtTypedArray<CDataDeliveredItem>& deliveredList) {
    u32 v0_2 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_2;
    if (v0_2 == 0) {
        v2_2 = nullptr;
    } else {
        MtObject* * v0_3 = mFunctionInfo.mpArray;
        for (unsigned int i0_1 = 0;;) {
            if (v0_3[i0_1] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[i0_1]) + 8)) == 8) {
                    v2_2 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_3[i0_1])->getFunctionManager();
                    break;
                }
            }
            if ((i0_1 + 1u) < v0_2) {
                i0_1 = i0_1 + 1u;
            } else {
                v2_2 = nullptr;
                break;
            }
        }
    }
    static_cast<cQuestDeliverManager*>(v2_2)->updateDeliveredInfo(scheduleId, charcterId, deliveredList);
}

nQuest::SCHEDULE_ID sQuestManagerExt::getEventBoardQuestAcceptedScheduleId() const {
    return mEventBoardAcceptedScheduleId;
}

bool sQuestManagerExt::isDogmaOrb() const {
    return mNoticeInfo.check(8u);
}

bool sQuestManagerExt::isEndTextOm(u32 stageNo, u32 groupNo, s32 setNo) const {
    if (mpTouchOmInfo != nullptr) {
        if (mpTouchOmInfo->mLayoutId.mLayoutID == ((groupNo * 1024u) | (stageNo & 1023u))) {
            if (mpTouchOmInfo->mSetNo == static_cast<unsigned int>(setNo)) {
                return mNoticeInfo.check(18u);
            }
        }
    }
    return false;
}

bool sQuestManagerExt::isEndTextOm(u32 stageNo, u32 groupNo, s32 setNo, u32 questSeq) const {
    // Approximate from the ELF
    if (mpTouchOmInfo != nullptr) {
        if (mpTouchOmInfo->isQuestSet()) {
            if (mpTouchOmInfo->mLayoutId.mLayoutID == ((groupNo * 1024u) | (stageNo & 1023u))) {
                if (mpTouchOmInfo->mSetNo == static_cast<unsigned int>(setNo)) {
                    return static_cast<bool>((static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 1866)) & 4) >> 2) & static_cast<unsigned long>(mpTouchOmInfo->mQuestSeq == questSeq));
                }
            }
        }
    }
    return false;
}

u32 sQuestManagerExt::getTalkEndNpcId() const {
    return mTalkEndNpcId;
}

void sQuestManagerExt::notifyTalkEnd(u32 npcId) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864)) | 1;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mTalkEndNpcId = npcId;
    mIsOrderUIDecide = false;
    mOrderUIScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteQuestInfo();
}

void sQuestManagerExt::notifyReloadMasterData() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864)) | 2;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    v2_4->callbackReloadMasterData();
    u32 v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v5_4;
    if (v3_0 == 0) {
        v5_4 = nullptr;
    } else {
        MtObject* * v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i3_2 = 0;;) {
            if (v3_1[i3_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 1) {
                    v5_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_1[i3_2])->getQuestManager();
                    break;
                }
            }
            if ((i3_2 + 1u) < v3_0) {
                i3_2 = i3_2 + 1u;
            } else {
                v5_4 = nullptr;
                break;
            }
        }
    }
    v5_4->callbackReloadMasterData();
    u32 v6_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v8_4;
    if (v6_0 == 0) {
        v8_4 = nullptr;
    } else {
        MtObject* * v6_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i6_2 = 0;;) {
            if (v6_1[i6_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_1[i6_2]) + 8)) == 2) {
                    v8_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v6_1[i6_2])->getQuestManager();
                    break;
                }
            }
            if ((i6_2 + 1u) < v6_0) {
                i6_2 = i6_2 + 1u;
            } else {
                v8_4 = nullptr;
                break;
            }
        }
    }
    v8_4->callbackReloadMasterData();
    u32 v9_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v11_4;
    if (v9_0 == 0) {
        v11_4 = nullptr;
    } else {
        MtObject* * v9_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i9_2 = 0;;) {
            if (v9_1[i9_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v9_1[i9_2]) + 8)) == 3) {
                    v11_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v9_1[i9_2])->getQuestManager();
                    break;
                }
            }
            if ((i9_2 + 1u) < v9_0) {
                i9_2 = i9_2 + 1u;
            } else {
                v11_4 = nullptr;
                break;
            }
        }
    }
    v11_4->callbackReloadMasterData();
    u32 v12_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v14_4;
    if (v12_0 == 0) {
        v14_4 = nullptr;
    } else {
        MtObject* * v12_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i12_2 = 0;;) {
            if (v12_1[i12_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v12_1[i12_2]) + 8)) == 5) {
                    v14_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v12_1[i12_2])->getQuestManager();
                    break;
                }
            }
            if ((i12_2 + 1u) < v12_0) {
                i12_2 = i12_2 + 1u;
            } else {
                v14_4 = nullptr;
                break;
            }
        }
    }
    v14_4->callbackReloadMasterData();
    u32 v15_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v17_4;
    if (v15_0 == 0) {
        v17_4 = nullptr;
    } else {
        MtObject* * v15_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i15_2 = 0;;) {
            if (v15_1[i15_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v15_1[i15_2]) + 8)) == 6) {
                    v17_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v15_1[i15_2])->getQuestManager();
                    break;
                }
            }
            if ((i15_2 + 1u) < v15_0) {
                i15_2 = i15_2 + 1u;
            } else {
                v17_4 = nullptr;
                break;
            }
        }
    }
    v17_4->callbackReloadMasterData();
    u32 v18_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v21_4;
    if (v18_0 == 0) {
        v21_4 = nullptr;
    } else {
        MtObject* * v18_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i18_2 = 0;;) {
            if (v18_1[i18_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v18_1[i18_2]) + 8)) == 7) {
                    v21_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v18_1[i18_2])->getQuestManager();
                    v21_4->callbackReloadMasterData();
                    return;
                }
            }
            if ((i18_2 + 1u) < v18_0) {
                i18_2 = i18_2 + 1u;
            } else {
                break;
            }
        }
        v21_4 = nullptr;
    }
    v21_4->callbackReloadMasterData();
}

void sQuestManagerExt::notifyAddItem(u8 itemType) {
    if (itemType == 29) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869)) | 16;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864)) | 4;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

__attribute__((weak)) void sQuestManagerExt::notifySetTouchOm(u32 stageNo, u32 groupNo, s32 setNo, u32 questSeq) {
    DDON_STUB("sQuestManagerExt::notifySetTouchOm")
    /* stub */
}

void sQuestManagerExt::notifyReleaseTouchOm(u32 stageNo, u32 groupNo, s32 setNo, u32 questSeq) {
    if (mpTouchOmInfo == nullptr) {
        return;
    }
    if (mpTouchOmInfo->mLayoutId.mLayoutID != ((groupNo * 1024u) | (stageNo & 1023u))) {
        return;
    }
    if (mpTouchOmInfo->mSetNo != static_cast<unsigned int>(setNo)) {
        return;
    }
    if (mpTouchOmInfo->mQuestSeq != questSeq) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864)) | 16;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyClearSetQuest(u32 areaId) {
    unsigned int* p0_0 = &mClearSetQuestAreaId[0];
    for (unsigned int i0_1 = 0; i0_1 <= 3u; p0_0 += 1, i0_1 += 1u) {
        if ((*p0_0) == 0) {
            *p0_0 = areaId;
            break;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1864)) | 32;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

__attribute__((weak)) void sQuestManagerExt::notifyEntryParty() {
    DDON_STUB("sQuestManagerExt::notifyEntryParty")
    /* stub */
}

void sQuestManagerExt::notifyLeaveParty() {
    onNoticeType(nQuest::NOTICE_TYPE_LEAVE_PARTY);
    resetLeaderQuestOrderConditionInfo();
    getQuestDeliverMgr()->callbackLeaveParty();
    resetLoginInfo();
    static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->callbackChangeLeader();
    getQuestPartyMgr()->callbackLeaveParty();
    for (u32 i = 0; i < 5; ++i) {
        mWaitOrderScheduleId[i] = nQuest::INVALID_SCHEDULE_ID;
    }
    mClearedQuestInfo.deleteAll(true);
    static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->notifyLeaveParty();
    static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->notifyLeaveParty();
    static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->notifyLeaveParty();
}

void sQuestManagerExt::notifyDogmaOrb() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865)) | 1;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyTouchEventBoard() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865)) | 4;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenJobMaster() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865)) | 32;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyTouchRimStone() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865)) | 64;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyGetAchievement() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1865)) | 128;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyEndTalkSpecial() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866)) | 1;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyClearPartyQuest(const nQuest::SCHEDULE_ID& scheduleId) {
    unsigned int i0_3 = 0;
    unsigned int i1_2;
    for (;;) {
        if (!nQuest::isSoloQuest(static_cast<nQuest::QUEST_TYPE>(i0_3))) {
            u32 v1_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
            if (v1_0 != 0) {
                MtObject* * v1_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
                i1_2 = 0;
                for (;;) {
                    if (v1_1[i1_2] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1[i1_2]) + 8)) == i0_3) {
                            if (static_cast<sQuestManagerExt::cManagerInfo*>(v1_1[i1_2])->getQuestManager() != nullptr) {
                                static_cast<sQuestManagerExt::cManagerInfo*>(v1_1[i1_2])->getQuestManager()->callbackClear(scheduleId, true);
                            }
                            break;
                        }
                    }
                    if ((i1_2 + 1u) < v1_0) {
                        i1_2 = i1_2 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if ((i0_3 + 1u) != 12) {
            i0_3 += 1u;
        } else {
            break;
        }
    }
}

void sQuestManagerExt::notifyEndTextOm(u32 stageNo, u32 groupNo, s32 setNo, u32 questSeq) {
    if (mpTouchOmInfo == nullptr) {
        return;
    }
    if (mpTouchOmInfo->mLayoutId.mLayoutID != ((groupNo * 1024u) | (stageNo & 1023u))) {
        return;
    }
    if (mpTouchOmInfo->mSetNo != static_cast<unsigned int>(setNo)) {
        return;
    }
    if (mpTouchOmInfo->mQuestSeq != questSeq) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866)) | 4;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifySetSkill() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866)) | 8;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenAreaMaster() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866)) | 16;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenNewspaper() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866)) | 32;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenQuestBoard() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866)) | 64;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOrderLightQuest() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1866)) | 128;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOrderWorldQuest() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867)) | 1;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyLostMainPawn() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867)) | 2;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyHugeble() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867)) | 4;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenAreaMasterSupplies() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867)) | 8;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenEntryBoard() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867)) | 16;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyNoticeInterruptContents() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867)) | 32;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenRetrySelect() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867)) | 64;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyNoticePartyInvite() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1867)) | 128;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyPartyReward() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868)) | 2;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenCraftExam() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868)) | 4;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyLevelUpCraft() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868)) | 8;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyClearLightQuest() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868)) | 16;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenJobMasterReward() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868)) | 32;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyKilledAreaBoss() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868)) | 1;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenWarehouse() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868)) | 64;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpneRewardBox() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1868)) | 128;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifySearchClan() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869)) | 1;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenAreaList() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869)) | 2;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyPresentPartnerPawn() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869)) | 4;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyReleasePortal() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869)) | 8;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sQuestManagerExt::notifyDivideWarpPlayer(bool isSuccess, u32 characterId) {
    DDON_STUB("sQuestManagerExt::notifyDivideWarpPlayer")
    /* stub */
}

void sQuestManagerExt::notifyOrderPawnQuest() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869)) | 32;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOpenPPShop() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869)) | 64;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyTouchClanBoard() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1869)) | 128;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::notifyOneOffGather() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1870) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 1870)) | 1;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sQuestManagerExt::addCheckSayMessage(nQuest::QUEST_ID questId, u32 msgIdx) {
    DDON_STUB("sQuestManagerExt::addCheckSayMessage")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::removeCheckSayMessage(nQuest::QUEST_ID questId) {
    DDON_STUB("sQuestManagerExt::removeCheckSayMessage")
    /* stub */
}

void sQuestManagerExt::checkSayMessage(MT_CTSTR message) {
    u32 v0_8 = mSayInfoList.mLength;
    if (v0_8 != 0) {
        if ((*message) != 0) {
            for (unsigned int i0_3 = 0;;) {
                matchMessage(message, static_cast<cSayInfo*>(mSayInfoList.getBuffer()[static_cast<int>(i0_3)]));
                if (v0_8 != (i0_3 + 1u)) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

bool sQuestManagerExt::matchMessage(MT_CTSTR message, sQuestManagerExt::cSayInfo* pInfo) {
    MT_CTSTR pattern = getQuestResourceMgr()->getSayPatternMsg(pInfo->getQuestId(), pInfo->getMsgIdx());
    if (*pattern == '\0') {
        return false;
    }
    MT_CHAR patternSub[4][512] = {};
    u32 idx = 0;
    u32 s = 0;
    u32 e = 0;
    const MT_CHAR* p = pattern;
    while (*p != '\0') {
        if (*p == '.') {
            if (*++p == '*') {
                memcpy(patternSub[idx++], pattern + s, e - s);
                e += 2;
                s = e;
                continue;
            }
        }
        ++e;
        ++p;
    }
    memcpy(patternSub[idx], pattern + s, e - s);
    MT_CTSTR _message = message;
    idx = 0;
    do {
        _message = matchPattern(_message, patternSub[idx]);
        ++idx;
    } while (idx != 4 && patternSub[idx][0] != '\0' && _message != nullptr);
    bool isMatch = _message != nullptr;
    if (isMatch) {
        cQuestTask* pTask = getQuestTask(pInfo->getQuestId());
        if (pTask != nullptr) {
            pTask->matchSayMessage();
        }
    }
    return isMatch;
}

MT_CTSTR sQuestManagerExt::matchPattern(MT_CTSTR message, MT_CTSTR pattern) {
    if (message == nullptr) {
        return nullptr;
    }
    if (*message == '\0') {
        return nullptr;
    }
    const MT_CHAR* p1 = message;
    const MT_CHAR* p2 = pattern;
    bool isMatch = false;
    u16 group = 1;
    while (*p1 != '\0') {
        p2 = pattern;
        const MT_CHAR* pC = p1;
        const MT_CHAR* pGS = nullptr;
        isMatch = true;
        while (*p2 != '\0') {
            switch (*p2) {
            case '(':
                group <<= 1;
                pGS = pC;
                ++p2;
                continue;
            case ')':
                group >>= 1;
                pGS = nullptr;
                ++p2;
                continue;
            case '#':
            case '|':
                ++p2;
                continue;
            }
            if (*pC != *p2) {
                if (group < 2) {
                    isMatch = false;
                    break;
                }
                if (pGS == nullptr) {
                    return nullptr;
                }
                bool isFinish = false;
                while (*p2 != ')') {
                    if (*p2 == '|') {
                        pC = pGS;
                        isFinish = true;
                        break;
                    }
                    ++p2;
                }
                if (isFinish) {
                    continue;
                }
                isMatch = false;
                break;
            }
            ++pC;
            ++p2;
            if (*p2 == '|') {
                if (group >= 2) {
                    while (*p2 != ')') {
                        ++p2;
                    }
                } else {
                    break;
                }
            }
        }
        if (isMatch) {
            return pC;
        }
        ++p1;
    }
    return nullptr;
}

__attribute__((weak)) void sQuestManagerExt::killedEnemy(u32 stageNo, u32 enemyId) {
    DDON_STUB("sQuestManagerExt::killedEnemy")
    /* stub */
}

u32 sQuestManagerExt::getKilledEnemyNum(u32 stageNo, u32 enemyId) {
    if (mKilledEnemy.mLength != 0) {
        unsigned int i0 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mKilledEnemy.getBuffer()[static_cast<int>(i0)]) + 8)) == stageNo) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mKilledEnemy.getBuffer()[static_cast<int>(i0)]) + 12)) == enemyId) {
                    if (mKilledEnemy.getBuffer()[static_cast<int>(i0)] != nullptr) {
                        return static_cast<sQuestManagerExt::cKilledEnemy*>(mKilledEnemy.getBuffer()[static_cast<int>(i0)])->getKilledNum();
                    } else {
                        return 0;
                    }
                }
            }
            i0 += 1u;
        } while (i0 < mKilledEnemy.mLength);
    }
    return 0;
}

__attribute__((weak)) void sQuestManagerExt::callQuestAnnounce(const cQuestTask* pTask, s32 announceType, s32 purposeNo, bool isDiscovered, s32 num) {
    DDON_STUB("sQuestManagerExt::callQuestAnnounce")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callFailedQuestAnnounce(nQuest::QUEST_TYPE questType, nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, u32 commonDialog) {
    DDON_STUB("sQuestManagerExt::callFailedQuestAnnounce")
    /* stub */
}

void sQuestManagerExt::requestOverWriteBgm(s32 bgmType, s32 bgmId, s32 callType) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (bgmType == 1) {
        sSoundManager::getInstance()->startQuestReq(bgmId, 2u, static_cast<u32>(callType));
    } else {
        if (bgmType == 0) {
            sSoundManager::getInstance()->startQuestReq(bgmId, 0u, 0u);
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::requestOverWriteBgmFix(s32 bgmType, s32 bgmId) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (bgmType == 1) {
        sSoundManager::getInstance()->startQuestReq(bgmId, 2u, 0u);
    } else {
        if (bgmType == 0) {
            sSoundManager::getInstance()->startQuestReq(bgmId, 0u, 0u);
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::requestRestoreBgm(bool IsRequestEvent) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    sSoundManager::getInstance()->endQuestReq(IsRequestEvent);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::updateQuestAnnounce() {
    // Approximate from the ELF
    u32 v0_10 = mCallQuestAnnounce.mLength;
    cCallQuestAnnounce* pLog;
    unsigned int i3_10;
    u32 v6_0;
    unsigned int v6_11;
    unsigned int v7_1;
    u32 v7_6;
    unsigned int v7_10;
    for (;;) {
        if (v0_10 == 0) {
            break;
        } else {
            pLog = static_cast<cCallQuestAnnounce*>(*mCallQuestAnnounce.getBuffer());
            if (pLog == nullptr) {
                continue;
            }
        }
        pLog->update();
        if (!pLog->isDelete()) {
            break;
        }
        u32 v3_0 = mCallQuestAnnounce.mLength;
        if (v3_0 != 0) {
            MtObject* * v3_1 = mCallQuestAnnounce.mpArray;
            i3_10 = 0;
            for (;;) {
                if (pLog == v3_1[i3_10]) {
                    if (!mCallQuestAnnounce.mAutoDelete) {
                        v6_0 = v3_0;
                    } else {
                        delete pLog;
                        v6_0 = mCallQuestAnnounce.mLength;
                    }
                    v6_11 = i3_10 + 1u;
                    if (v6_11 < v6_0) {
                        v7_1 = v6_11;
                        v7_6 = v6_0;
                        v7_10 = i3_10;
                        for (;;) {
                            mCallQuestAnnounce.mpArray[v7_10] = mCallQuestAnnounce.mpArray[v7_1];
                            if (v7_6 != (v7_1 + 1u)) {
                                v7_10 = v7_1;
                                v7_1 = v7_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mCallQuestAnnounce.mLength = v6_0 - 1u;
                    break;
                } else {
                    if ((i3_10 + 1u) < v3_0) {
                        i3_10 = i3_10 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        delete pLog;
        v0_10 += 0xFFFFFFFFu;
    }
}

__attribute__((weak)) void sQuestManagerExt::loadStage() {
    DDON_STUB("sQuestManagerExt::loadStage")
    /* stub */
}

void sQuestManagerExt::initStage() {
    // Approximate from the ELF
    cArea* v0_0 = sArea::getInstance()->mpArea[2];
    mIsEnteredLobby = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0) + 48)) == 1) && (mIsLobbyOld != ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0) + 48)) == 1));
    mIsLobbyOld = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0) + 48)) == 1;
    u32 v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_5;
    if (v0_1 == 0) {
        v2_5 = nullptr;
    } else {
        MtObject* * v0_2 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_4 = 0;;) {
            if (v0_2[i0_4] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[i0_4]) + 8)) == 3) {
                    v2_5 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_2[i0_4])->getQuestManager();
                    break;
                }
            }
            if ((i0_4 + 1u) < v0_1) {
                i0_4 = i0_4 + 1u;
            } else {
                v2_5 = nullptr;
                break;
            }
        }
    }
    static_cast<cTutorialQuestManager*>(v2_5)->cTutorialQuestManager::getQuestList(static_cast<u32>(static_cast<aStage*>(v0_0)->getStageNo()));
    u32 v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v5_5;
    if (v3_0 == 0) {
        v5_5 = nullptr;
    } else {
        MtObject* * v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i3_2 = 0;;) {
            if (v3_1[i3_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 10) {
                    v5_5 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_1[i3_2])->getQuestManager();
                    break;
                }
            }
            if ((i3_2 + 1u) < v3_0) {
                i3_2 = i3_2 + 1u;
            } else {
                v5_5 = nullptr;
                break;
            }
        }
    }
    v5_5->getQuestList();
    if (static_cast<long>(mPartyBonusNextReloadTime.getTime()) < static_cast<long>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sNetwork::getInstance()) + 4384))) {
        cQuestSvRequest* t1 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetQuestPartyBonusList::DTI);
        if (t1 != nullptr) {
            t1->setFromClass(static_cast<MtObject*>(this));
            t1->setFromClass(static_cast<MtObject*>(nullptr)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(0));
        }
        mHasUpdatedPartyBonus = false;
    }
    if (mpTouchOmInfo != nullptr) {
        delete mpTouchOmInfo;
        mpTouchOmInfo = nullptr;
    }
    unsigned int i6_3 = 0;
    unsigned int i7_2;
    for (;;) {
        u32 v7_0 = mManagerInfo.mLength;
        if (v7_0 != 0) {
            MtObject* * v7_1 = mManagerInfo.mpArray;
            i7_2 = 0;
            for (;;) {
                if (v7_1[i7_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v7_1[i7_2]) + 8)) == i6_3) {
                        if (static_cast<sQuestManagerExt::cManagerInfo*>(v7_1[i7_2])->getQuestManager() != nullptr) {
                            static_cast<sQuestManagerExt::cManagerInfo*>(v7_1[i7_2])->getQuestManager()->initStage();
                        }
                        break;
                    }
                }
                if ((i7_2 + 1u) < v7_0) {
                    i7_2 = i7_2 + 1u;
                } else {
                    break;
                }
            }
        }
        if ((i6_3 + 1u) != 12) {
            i6_3 += 1u;
        } else {
            break;
        }
    }
}

void sQuestManagerExt::initLobby() {
}

void sQuestManagerExt::initGame() {
    mNowSetQuestDistId = 0;
    u32 v0_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_1[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    static_cast<cQuestResourceManager*>(v2_4)->initGame();
    if (mSystemLogQueue.mLength != 0) {
        u32 v3_0 = mSystemLogQueue.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mSystemLogQueue.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mSystemLogQueue.mpArray[i3_3];
                v4_0 = mSystemLogQueue.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSystemLogQueue.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSystemLogQueue.mpArray));
    }
    mSystemLogQueue.mpArray = nullptr;
    mSystemLogQueue.mBufsiz = 0;
    mSystemLogQueue.mLength = 0;
}

__attribute__((weak)) void sQuestManagerExt::finalGame() {
    DDON_STUB("sQuestManagerExt::finalGame")
    /* stub */
}

bool sQuestManagerExt::isResetInstanceArea() const {
    return mIsResetInstanceArea;
}

void sQuestManagerExt::setResetInstanceArea() {
    mResetStageNoPt[0] = -1;
    cContextInstance* pInst = sContextManager::getInstance()->getContextPartyPlayerIndex(0u, true);
    if (pInst == nullptr) {
        mResetStageNoPt[1] = -1;
        cContextInstHm* t0 = sContextManager::getInstance()->getContextPartyPlayerIndex(1u, true);
        if (t0 == nullptr) {
            mResetStageNoPt[2] = -1;
            cContextInstHm* t1 = sContextManager::getInstance()->getContextPartyPlayerIndex(2u, true);
            if (t1 == nullptr) {
                mResetStageNoPt[3] = -1;
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(3u, true);
                if (t2 == nullptr) {
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                } else {
                    mResetStageNoPt[3] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t2), static_cast<const cContextCharacter*>(nullptr));
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                }
            } else {
                mResetStageNoPt[2] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t1), static_cast<const cContextCharacter*>(nullptr));
                mResetStageNoPt[3] = -1;
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(3u, true);
                if (t2 == nullptr) {
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                } else {
                    mResetStageNoPt[3] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t2), static_cast<const cContextCharacter*>(nullptr));
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                }
            }
        } else {
            mResetStageNoPt[1] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t0), static_cast<const cContextCharacter*>(nullptr));
            mResetStageNoPt[2] = -1;
            cContextInstHm* t1 = sContextManager::getInstance()->getContextPartyPlayerIndex(2u, true);
            if (t1 == nullptr) {
                mResetStageNoPt[3] = -1;
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(3u, true);
                if (t2 == nullptr) {
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                } else {
                    mResetStageNoPt[3] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t2), static_cast<const cContextCharacter*>(nullptr));
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                }
            } else {
                mResetStageNoPt[2] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t1), static_cast<const cContextCharacter*>(nullptr));
                mResetStageNoPt[3] = -1;
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(3u, true);
                if (t2 == nullptr) {
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                } else {
                    mResetStageNoPt[3] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t2), static_cast<const cContextCharacter*>(nullptr));
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                }
            }
        }
    } else {
        mResetStageNoPt[0] = cContextInterface::getStageNo(pInst, static_cast<const cContextCharacter*>(nullptr));
        mResetStageNoPt[1] = -1;
        cContextInstHm* t0 = sContextManager::getInstance()->getContextPartyPlayerIndex(1u, true);
        if (t0 == nullptr) {
            mResetStageNoPt[2] = -1;
            cContextInstHm* t1 = sContextManager::getInstance()->getContextPartyPlayerIndex(2u, true);
            if (t1 == nullptr) {
                mResetStageNoPt[3] = -1;
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(3u, true);
                if (t2 == nullptr) {
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                } else {
                    mResetStageNoPt[3] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t2), static_cast<const cContextCharacter*>(nullptr));
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                }
            } else {
                mResetStageNoPt[2] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t1), static_cast<const cContextCharacter*>(nullptr));
                mResetStageNoPt[3] = -1;
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(3u, true);
                if (t2 == nullptr) {
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                } else {
                    mResetStageNoPt[3] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t2), static_cast<const cContextCharacter*>(nullptr));
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                }
            }
        } else {
            mResetStageNoPt[1] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t0), static_cast<const cContextCharacter*>(nullptr));
            mResetStageNoPt[2] = -1;
            cContextInstHm* t1 = sContextManager::getInstance()->getContextPartyPlayerIndex(2u, true);
            if (t1 == nullptr) {
                mResetStageNoPt[3] = -1;
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(3u, true);
                if (t2 == nullptr) {
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                } else {
                    mResetStageNoPt[3] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t2), static_cast<const cContextCharacter*>(nullptr));
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                }
            } else {
                mResetStageNoPt[2] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t1), static_cast<const cContextCharacter*>(nullptr));
                mResetStageNoPt[3] = -1;
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(3u, true);
                if (t2 == nullptr) {
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                } else {
                    mResetStageNoPt[3] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t2), static_cast<const cContextCharacter*>(nullptr));
                    mResetStageNoPt[4] = -1;
                    cContextInstHm* t3 = sContextManager::getInstance()->getContextPartyPlayerIndex(4u, true);
                    if (t3 == nullptr) {
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    } else {
                        mResetStageNoPt[4] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t3), static_cast<const cContextCharacter*>(nullptr));
                        mResetStageNoPt[5] = -1;
                        cContextInstHm* t4 = sContextManager::getInstance()->getContextPartyPlayerIndex(5u, true);
                        if (t4 == nullptr) {
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        } else {
                            mResetStageNoPt[5] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t4), static_cast<const cContextCharacter*>(nullptr));
                            mResetStageNoPt[6] = -1;
                            cContextInstHm* t5 = sContextManager::getInstance()->getContextPartyPlayerIndex(6u, true);
                            if (t5 == nullptr) {
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            } else {
                                mResetStageNoPt[6] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t5), static_cast<const cContextCharacter*>(nullptr));
                                mResetStageNoPt[7] = -1;
                                cContextInstHm* t6 = sContextManager::getInstance()->getContextPartyPlayerIndex(7u, true);
                                if (t6 != nullptr) {
                                    mResetStageNoPt[7] = cContextInterface::getStageNo(static_cast<const cContextInstance*>(t6), static_cast<const cContextCharacter*>(nullptr));
                                }
                                mIsResetInstanceArea = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

u32 sQuestManagerExt::getQuestListSetNum() const {
    u32 questNum = 0;
    for (u32 i = 0; i < nQuest::QUEST_TYPE_MANAGER_NUM; i++) {
        nQuest::QUEST_TYPE type = static_cast<nQuest::QUEST_TYPE>(i);
        if (nQuest::isQuestListSet(type)) {
            cQuestManagerBase* pMgr = getQuestManager(type);
            if (pMgr != nullptr) {
                questNum += pMgr->getQuestNum();
            }
        }
    }
    return questNum;
}

u32 sQuestManagerExt::getQuestListSetQuestId(u32 idx) const {
    u32 questNum = 0;
    for (u32 i = 0; i < nQuest::QUEST_TYPE_MANAGER_NUM; i++) {
        if (!nQuest::isQuestListSet(static_cast<nQuest::QUEST_TYPE>(i))) {
            continue;
        }
        cQuestManagerBase* pMgr = getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pMgr == nullptr) {
            continue;
        }
        const u32 overQuestNum = questNum + pMgr->getQuestNum();
        if (overQuestNum <= idx) {
            questNum = overQuestNum;
            continue;
        }
        cQuestTask* pTask = pMgr->getQuestTask(idx - questNum);
        if (pTask == nullptr) {
            break;
        }
        if (!pTask->isValid()) {
            return nQuest::INVALID_QUEST_ID;
        }
        return pTask->getQuestId();
    }
    return nQuest::INVALID_QUEST_ID;
}

cNamedParam* sQuestManagerExt::getRaidBossEnemyParam(u32 raidBossId) const {
    return static_cast<cCycle04QuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->getRaidBossEnemyParam(raidBossId);
}

bool sQuestManagerExt::isCycleContentsHolding() const {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 6) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    bool b6_0;
    if (static_cast<cCycleQuestManagerBase*>(v2_4)->isThereInPeriod(nQuest::CYCLE_CONTENTS_PERIOD_HOLDING)) {
        b6_0 = true;
    } else {
        u32 v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
        cQuestManagerBase* v5_4;
        if (v3_0 == 0) {
            v5_4 = nullptr;
        } else {
            MtObject* * v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 7) {
                        v5_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_1[i3_2])->getQuestManager();
                        break;
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    v5_4 = nullptr;
                    break;
                }
            }
        }
        b6_0 = static_cast<cCycleQuestManagerBase*>(v5_4)->isThereInPeriod(nQuest::CYCLE_CONTENTS_PERIOD_HOLDING);
    }
    return b6_0;
}

u32 sQuestManagerExt::getHoldingCycleContentsNum() const {
    return mCycleContentsInfoList.mLength;
}

nQuest::CYCLE_CONTENTS_PERIOD sQuestManagerExt::getHoldingContentsPeriod(nQuest::QUEST_ID questId) const {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return nQuest::CYCLE_CONTENTS_PERIOD_NONE;
    }
    nQuest::CYCLE_CONTENTS_PERIOD period = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->getCycleContentsPeriodFromScheduleId(pTask->getScheduleId());
    if (period != nQuest::CYCLE_CONTENTS_PERIOD_NONE) {
        return period;
    }
    period = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->getCycleContentsPeriodFromScheduleId(pTask->getScheduleId());
    return period;
}

const nQuest::cCycleContentsInfo* sQuestManagerExt::getHoldingCycleContentsInfo(u32 idx) const {
    if (idx < mCycleContentsInfoList.mLength) {
        return static_cast<const nQuest::cCycleContentsInfo*>(mCycleContentsInfoList.mpArray[idx]);
    } else {
        return nullptr;
    }
}

u32 sQuestManagerExt::getHoldingCycleContentsListIndex(nQuest::SCHEDULE_ID scheduleId) const {
    u32 retIdx = 0;
    const u32 listLength = mCycleContentsInfoList.length();
    for (u32 idx = 0; idx < listLength; idx++) {
        if (mCycleContentsInfoList[idx]->getCycleContentsScheduleId() == scheduleId) {
            retIdx = idx;
        }
    }
    return retIdx;
}

nQuest::QUEST_ID sQuestManagerExt::getCycleContentsPlayNowQuestId() const {
    cCycleQuestManagerBase* pMgr = getCycleContentsMgrPlayNow();
    if (pMgr != nullptr) {
        return pMgr->getMainTaskQuestId();
    }
    return nQuest::INVALID_QUEST_ID;
}

bool sQuestManagerExt::isCycleContentsDemoNow() const {
    return getCycleContentsMgrDemoNow() != nullptr;
}

bool sQuestManagerExt::isCycleContentsPlayNow() const {
    return getCycleContentsMgrPlayNow() != nullptr;
}

bool sQuestManagerExt::isCycleContentsPlayNowAll() const {
    return getCycleContentsMgrPlayNowAll() != nullptr;
}

bool sQuestManagerExt::isCycleContentsPlayNowResult() const {
    if (getCycleContentsMgrPlayNow() != nullptr) {
        return getCycleContentsMgrPlayNow()->getRno0() == 9;
    } else {
        return false;
    }
}

bool sQuestManagerExt::isCycleContentsEndFlowNow() {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 6) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    bool t0 = static_cast<cCycleQuestManagerBase*>(v2_4)->isPlayNow();
    u32 v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v10_4;
    if (t0) {
        if (v3_1 == 0) {
            v10_4 = nullptr;
        } else {
            MtObject* * v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_0[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_0[i3_2]) + 8)) == 6) {
                        v10_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_0[i3_2])->getQuestManager();
                        break;
                    }
                }
                if ((i3_2 + 1u) < v3_1) {
                    i3_2 = i3_2 + 1u;
                } else {
                    v10_4 = nullptr;
                    break;
                }
            }
        }
    } else {
        cQuestManagerBase* v7_4;
        if (v3_1 == 0) {
            v7_4 = nullptr;
        } else {
            MtObject* * v5_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i5_2 = 0;;) {
                if (v5_0[i5_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v5_0[i5_2]) + 8)) == 7) {
                        v7_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v5_0[i5_2])->getQuestManager();
                        break;
                    }
                }
                if ((i5_2 + 1u) < v3_1) {
                    i5_2 = i5_2 + 1u;
                } else {
                    v7_4 = nullptr;
                    break;
                }
            }
        }
        if (!static_cast<cCycleQuestManagerBase*>(v7_4)->isPlayNow()) {
            return false;
        } else {
            u32 v8_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
            if (v8_0 == 0) {
                v10_4 = nullptr;
            } else {
                MtObject* * v8_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
                for (unsigned int i8_2 = 0;;) {
                    if (v8_1[i8_2] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v8_1[i8_2]) + 8)) == 7) {
                            v10_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v8_1[i8_2])->getQuestManager();
                            break;
                        }
                    }
                    if ((i8_2 + 1u) < v8_0) {
                        i8_2 = i8_2 + 1u;
                    } else {
                        v10_4 = nullptr;
                        break;
                    }
                }
            }
        }
    }
    return static_cast<cCycleQuestManagerBase*>(v10_4)->isEndFlowNow();
}

u32 sQuestManagerExt::getCycleContentsPoint() const {
    cCycleQuestManagerBase* pMgr = getCycleContentsMgrPlayNow();
    if (pMgr != nullptr) {
        return pMgr->getCycleContentsPoint();
    } else {
        return 0;
    }
}

bool sQuestManagerExt::isDispCycleContentsTimer() const {
    if (!hasStartedCycleContentsTimer()) {
        return false;
    }
    const bool isPlayNow = static_cast<cCycleQuestManagerBase*>(getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->isPlayNow()
        || static_cast<cCycleQuestManagerBase*>(getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->isPlayNow();
    if (isPlayNow) {
        return true;
    }
    return static_cast<cEndContentsManager*>(getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isDispTimer();
}

f32 sQuestManagerExt::getCycleContentsTimer() const {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 7) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    if (!static_cast<cCycleQuestManagerBase*>(v2_4)->isPlayNow()) {
        u32 v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
        cQuestManagerBase* v5_4;
        if (v3_0 == 0) {
            v5_4 = nullptr;
        } else {
            MtObject* * v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 6) {
                        v5_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_1[i3_2])->getQuestManager();
                        break;
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    v5_4 = nullptr;
                    break;
                }
            }
        }
        if (!static_cast<cCycleQuestManagerBase*>(v5_4)->isPlayNow()) {
            u32 v6_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
            cQuestManagerBase* v8_4;
            if (v6_0 == 0) {
                v8_4 = nullptr;
            } else {
                MtObject* * v6_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
                for (unsigned int i6_2 = 0;;) {
                    if (v6_1[i6_2] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_1[i6_2]) + 8)) == 8) {
                            v8_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v6_1[i6_2])->getQuestManager();
                            break;
                        }
                    }
                    if ((i6_2 + 1u) < v6_0) {
                        i6_2 = i6_2 + 1u;
                    } else {
                        v8_4 = nullptr;
                        break;
                    }
                }
            }
            if (!static_cast<cEndContentsManager*>(v8_4)->isPlayNow()) {
                return 0.0f;
            }
        }
    }
    return mpCycleContentsTimer->getRemainingTime();
}

void sQuestManagerExt::finishCycleContentsTimer() {
    mpCycleContentsTimer->finish();
    mIsDispContentsTimer = false;
}

void sQuestManagerExt::stopCycleContentsTimer() {
    mpCycleContentsTimer->stopTimer();
}

bool sQuestManagerExt::hasStartedCycleContentsTimer() const {
    if (static_cast<cEndContentsManager*>(getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow()) {
        return mIsDispContentsTimer;
    }
    return mpCycleContentsTimer->hasStarted();
}

u32 sQuestManagerExt::getCycleContentsPurposeNum() const {
    cCycleQuestManagerBase* pMgr = getCycleContentsMgrPlayNow();
    if (pMgr != nullptr) {
        return pMgr->getCyclePurposeNum();
    } else {
        return 0;
    }
}

MT_CTSTR sQuestManagerExt::getCycleContentsPurpose(u32 idx) const {
    cCycleQuestManagerBase* pMgr = getCycleContentsMgrPlayNow();
    if (pMgr != nullptr) {
        const s32 purposeNo = pMgr->getCyclePurposeNo(idx);
        if (purposeNo != -1) {
            MT_CTSTR t1 = getQuestPurposeMsg(pMgr->getMainTaskQuestId(), purposeNo);
            return t1;
        } else {
            return "";
        }
    } else {
        return "";
    }
}

MT_CTSTR sQuestManagerExt::getCycleContentsNamePlayNow() const {
    cCycleQuestManagerBase* pMgr = getCycleContentsMgrPlayNow();
    if (pMgr != nullptr) {
        return getQuestName(pMgr->getMainTaskQuestId());
    }
    return "";
}

const nQuest::cCycleContentsResultInfo& sQuestManagerExt::getCycleContentsResultInfo() const {
    return mCycleContentsResultInfo;
}

MT_CTSTR sQuestManagerExt::getCycleContentsExtraBonusMsg(u32 extraBonusNo) const {
    return "";
}

const nQuest::CycleContentsRankingList& sQuestManagerExt::getCycleContentsRankingList() const {
    return mCycleContentsRankingList;
}

const nQuest::CycleContentsRankingRewardList& sQuestManagerExt::getCycleContentsRankingRewardList() const {
    return mCycleContentsRankingRewardList;
}

const nQuest::CycleContentsBorderRewardList& sQuestManagerExt::getCycleContentsBorderRewardList() const {
    return mCycleContentsBorderRewardList;
}

bool sQuestManagerExt::isCycleContentsTimerZero() const {
    return mIsContentsTimerTimeup;
}

f32 sQuestManagerExt::getCycleContentsPlayTime() const {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v3_4;
    if (v0_0 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 8) {
                    v3_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v3_4 = nullptr;
                break;
            }
        }
    }
    const bool* v4_0;
    if (static_cast<cEndContentsManager*>(v3_4)->isPlayNow()) {
        v4_0 = &mIsDispContentsTimer;
    } else {
        v4_0 = &mpCycleContentsTimer->mHasStarted;
    }
    f32 v5_9;
    if (!(*v4_0)) {
        v5_9 = 0.0f;
    } else {
        v5_9 = mpCycleContentsTimer->getMeasuringTime() - mpCycleContentsTimer->mRemainingTime;
    }
    return v5_9;
}

void sQuestManagerExt::clearRequestEntryInfoSave() {
    nNet::resetEntryBoardInfo(mRequestEntryInfoSave);
    mIsSaveRequestEntryInfoSave = false;
}

void sQuestManagerExt::saveRequestEntryInfo(const nNet::stEntryBoardItemInfo& info) {
    mIsSaveRequestEntryInfoSave = true;
    nNet::copyEntryBoardItemInfo(mRequestEntryInfoSave, info);
}

void sQuestManagerExt::loadRequestEntryInfo(nNet::stEntryBoardItemInfo& info) {
    nNet::copyEntryBoardItemInfo(info, mRequestEntryInfoSave);
}

void sQuestManagerExt::clearEntrySearchFilterSave() {
    mIsSaveEntrySearchFilterSave = false;
    mEntrySearchFilterSave.setDefaultData();
    mEntrySearchFilterSave.initSearchFilter(5);
}

void sQuestManagerExt::saveEntrySearchFilter(const cCharacterData::stSearchFilterSetting& info) {
    mIsSaveEntrySearchFilterSave = true;
    // workaround
    memcpy(&mEntrySearchFilterSave, &info, (const char*)&info.mCharacterName - (const char*)&info);
    mEntrySearchFilterSave.mCharacterName.clearName();
    snprintf(mEntrySearchFilterSave.mCharacterName.mFirstName, sizeof(mEntrySearchFilterSave.mCharacterName.mFirstName), "%s", info.mCharacterName.mFirstName);
    const char* t1 = info.mCharacterName.mLastName;
    snprintf(mEntrySearchFilterSave.mCharacterName.mLastName, sizeof(mEntrySearchFilterSave.mCharacterName.mLastName), "%s", t1);
    memcpy(mEntrySearchFilterSave.mPawnName, info.mPawnName, (const char*)(&info.mIgnoreName + 1) - info.mPawnName);
}

void sQuestManagerExt::loadEntrySearchFilter(cCharacterData::stSearchFilterSetting& info) {
    // workaround
        memcpy(&info, &mEntrySearchFilterSave, (char*)&info.mCharacterName - (char*)&info);
        info.mCharacterName.clearName();
        snprintf(info.mCharacterName.mFirstName, sizeof(info.mCharacterName.mFirstName), "%s", mEntrySearchFilterSave.mCharacterName.mFirstName);
        snprintf(info.mCharacterName.mLastName, sizeof(info.mCharacterName.mLastName), "%s", mEntrySearchFilterSave.mCharacterName.mLastName);
        memcpy(info.mPawnName, mEntrySearchFilterSave.mPawnName, (char*)(&info.mIgnoreName + 1) - info.mPawnName);
}

MT_CTSTR sQuestManagerExt::getCycleContentsName(nQuest::CYCLE_CONTENTS_CATEGORY category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    if (getQuestResourceMgr() != nullptr) {
        return getQuestResourceMgr()->getCycleContentsName(category, subCategory);
    }
    return "";
}

MT_CTSTR sQuestManagerExt::getCycleContentsInfo(nQuest::CYCLE_CONTENTS_CATEGORY category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    if (getQuestResourceMgr() != nullptr) {
        return getQuestResourceMgr()->getCycleContentsInfo(category, subCategory);
    }
    return "";
}

MT_CTSTR sQuestManagerExt::getCycleContentsSituationName(nQuest::CYCLE_CONTENTS_CATEGORY category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory, u32 period, u32 situation) const {
    cCycleQuestManagerBase* pMgr = getCycleContentsMgr(category, subCategory);
    if (pMgr == nullptr) {
        return "";
    }
    const nQuest::QUEST_ID questId = pMgr->getQuestId(period, situation, subCategory);
    return getQuestResourceMgr()->getQuestName(questId);
}

MT_CTSTR sQuestManagerExt::getCycleContentsSituationNamePlayNow() const {
    const cCycleQuestManagerBase* pMgr = getCycleContentsMgrPlayNow();
    if (pMgr != nullptr) {
        return pMgr->getPlaySituationName();
    } else {
        return "";
    }
}

MT_CTSTR sQuestManagerExt::getCycleContentsSituationInfo(nQuest::CYCLE_CONTENTS_CATEGORY category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory, u32 period, u32 situation) const {
    cCycleQuestManagerBase* pMgr = getCycleContentsMgr(category, subCategory);
    if (pMgr == nullptr) {
        return "";
    }
    const nQuest::QUEST_ID questId = pMgr->getQuestId(period, situation, subCategory);
    return getQuestResourceMgr()->getCycleContentsDetailMsg(questId);
}

MT_CTSTR sQuestManagerExt::getCycleContentsSituationDetailedInfo(nQuest::CYCLE_CONTENTS_CATEGORY category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory, u32 period, u32 situation) const {
    cCycleQuestManagerBase* pMgr = getCycleContentsMgr(category, subCategory);
    if (pMgr == nullptr) {
        return "";
    }
    const nQuest::QUEST_ID questId = pMgr->getQuestId(period, situation, subCategory);
    return getQuestResourceMgr()->getOrderMsg(questId);
}

MT_CTSTR sQuestManagerExt::getCycleContentsOrderPlace(nQuest::CYCLE_CONTENTS_CATEGORY category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    return this->getQuestResourceMgr()->getCycleContentsOrderPlace(category, subCategory);
}

const nQuest::cCycleContentsSituationInfo* sQuestManagerExt::getCycleContentsSituationData(nQuest::SCHEDULE_ID scheduleId) const {
    const cCycleQuestManagerBase* pMgrs[] = {
        static_cast<const cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01)),
        static_cast<const cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04)),
    };
    const u32 mgrNum = sizeof(pMgrs) / sizeof(pMgrs[0]);
    for (u32 i = 0; i < mgrNum; ++i) {
        const cCycleQuestManagerBase* pMgr = pMgrs[i];
        if (pMgr == nullptr) {
            continue;
        }
        const nQuest::cCycleContentsSituationInfo* pInfo = pMgr->getSituationInfo(scheduleId);
        if (pInfo != nullptr) {
            return pInfo;
        }
    }
    return nullptr;
}

nQuest::QUEST_TYPE sQuestManagerExt::getCycleContentsQuestType(nQuest::SCHEDULE_ID scheduleId) const {
    const cCycleQuestManagerBase* pMgrs[] = {
        static_cast<const cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01)),
        static_cast<const cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04)),
    };
    static const nQuest::QUEST_TYPE type[] = {
        nQuest::QUEST_TYPE_CYCLE_01,
        nQuest::QUEST_TYPE_CYCLE_04,
    };
    const u32 mgrNum = sizeof(pMgrs) / sizeof(pMgrs[0]);
    for (u32 i = 0; i < mgrNum; ++i) {
        const cCycleQuestManagerBase* pMgr = pMgrs[i];
        if (pMgr == nullptr) {
            continue;
        }
        const nQuest::cCycleContentsSituationInfo* pInfo = pMgr->getSituationInfo(scheduleId);
        if (pInfo != nullptr) {
            return type[i];
        }
    }
    return nQuest::QUEST_TYPE_MANAGER_NUM;
}

void sQuestManagerExt::setEntryCycleContentCategory(u32 NpcId) {
    // Approximate from the ELF
    mEntryNpcId = NpcId;
    u32 v0_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_1[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    mEntryContentCategory = static_cast<cQuestResourceManager*>(v2_4)->getCycleContentsCategory(NpcId);
    u32 v3_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v6_4;
    if (v3_0 == 0) {
        v6_4 = nullptr;
    } else {
        MtObject* * v3_1 = mFunctionInfo.mpArray;
        for (unsigned int i3_2 = 0;;) {
            if (v3_1[i3_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 4) {
                    v6_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v3_1[i3_2])->getFunctionManager();
                    mEntryContentSubCategory = static_cast<cQuestResourceManager*>(v6_4)->getCycleContentsSubCategory(NpcId);
                    return;
                }
            }
            if ((i3_2 + 1u) < v3_0) {
                i3_2 = i3_2 + 1u;
            } else {
                break;
            }
        }
        v6_4 = nullptr;
    }
    mEntryContentSubCategory = static_cast<cQuestResourceManager*>(v6_4)->getCycleContentsSubCategory(NpcId);
}

void sQuestManagerExt::clearEntryCycleContentCategory() {
    mEntryContentCategory = 0;
    mEntryContentSubCategory = 0;
}

u32 sQuestManagerExt::getCycleContentEntryStage() {
    cNpcMeetingPlace* pPlace = static_cast<sNpcManager*>(sNpcManager::getInstance())->getMeetingPlace(mEntryNpcId);
    if (pPlace != nullptr) {
        return pPlace->mStageNo;
    }
    if (getQuestResourceMgr() != nullptr) {
        return getQuestResourceMgr()->getCycleContentsGatherStageNo(mEntryContentCategory, mEntryContentSubCategory);
    }
    return 0;
}

u32 sQuestManagerExt::getCycleContentEntryStartPos() {
    cNpcMeetingPlace* pPlace = static_cast<sNpcManager*>(sNpcManager::getInstance())->getMeetingPlace(mEntryNpcId);
    if (pPlace != nullptr) {
        return pPlace->mStartPosNo;
    }
    if (getQuestResourceMgr() != nullptr) {
        return getQuestResourceMgr()->getCycleContentsGatherStartPos(mEntryContentCategory, mEntryContentSubCategory);
    }
    return 0;
}

__attribute__((weak)) void sQuestManagerExt::setCycleContentEntryNpcId(nQuest::SCHEDULE_ID ScheduleId) {
    DDON_STUB("sQuestManagerExt::setCycleContentEntryNpcId")
    /* stub */
}

void sQuestManagerExt::setCycleContentEntryNpcId(nQuest::CYCLE_CONTENTS_CATEGORY category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) {
    // Approximate from the ELF
    u32 v0_3 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_3;
    if (v0_3 == 0) {
        v2_3 = nullptr;
    } else {
        MtObject* * v0_1 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 4) {
                    v2_3 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_1[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_3) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_3 = nullptr;
                break;
            }
        }
    }
    u32 npcId = static_cast<cQuestResourceManager*>(v2_3)->getCycleContentsGatherNpcId(static_cast<u32>(category), static_cast<u32>(subCategory));
    mEntryNpcId = npcId;
    u32 v3_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v5_5;
    if (v3_0 == 0) {
        v5_5 = nullptr;
    } else {
        MtObject* * v3_1 = mFunctionInfo.mpArray;
        for (unsigned int i3_2 = 0;;) {
            if (v3_1[i3_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 4) {
                    v5_5 = static_cast<sQuestManagerExt::cFunctionInfo*>(v3_1[i3_2])->getFunctionManager();
                    break;
                }
            }
            if ((i3_2 + 1u) < v3_0) {
                i3_2 = i3_2 + 1u;
            } else {
                v5_5 = nullptr;
                break;
            }
        }
    }
    mEntryContentCategory = static_cast<cQuestResourceManager*>(v5_5)->getCycleContentsCategory(npcId);
    u32 v6_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v9_5;
    if (v6_0 == 0) {
        v9_5 = nullptr;
    } else {
        MtObject* * v6_1 = mFunctionInfo.mpArray;
        for (unsigned int i6_2 = 0;;) {
            if (v6_1[i6_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_1[i6_2]) + 8)) == 4) {
                    v9_5 = static_cast<sQuestManagerExt::cFunctionInfo*>(v6_1[i6_2])->getFunctionManager();
                    mEntryContentSubCategory = static_cast<cQuestResourceManager*>(v9_5)->getCycleContentsSubCategory(npcId);
                    return;
                }
            }
            if ((i6_2 + 1u) < v6_0) {
                i6_2 = i6_2 + 1u;
            } else {
                break;
            }
        }
        v9_5 = nullptr;
    }
    mEntryContentSubCategory = static_cast<cQuestResourceManager*>(v9_5)->getCycleContentsSubCategory(npcId);
}

cCycleQuestManagerBase* sQuestManagerExt::getCycleContentsMgr(nQuest::CYCLE_CONTENTS_CATEGORY category, nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory) const {
    switch (category) {
    case nQuest::CYCLE_CONTENTS_CATEGORY_FORT_DEFENSE:
        return static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01));
    case nQuest::CYCLE_CONTENTS_CATEGORY_RAID_BOSS:
        return static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04));
    }
    return nullptr;
}

__attribute__((weak)) cCycleQuestManagerBase* sQuestManagerExt::getCycleContentsMgr(u32 npcId) const {
    DDON_STUB("sQuestManagerExt::getCycleContentsMgr")
    return nullptr;
}

__attribute__((weak)) cCycleQuestSubCategoryManager* sQuestManagerExt::getCycleContentsSubCategoryMgr(u32 npcId) const {
    DDON_STUB("sQuestManagerExt::getCycleContentsSubCategoryMgr")
    return nullptr;
}

u32 sQuestManagerExt::getCycleContentsScheduleIdFromQuestScheduleId(nQuest::SCHEDULE_ID ScheduleId) {
    u32 csid = 0;
    cCycleQuestManagerBase* pMgr = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01));
    if (pMgr != nullptr) {
        csid = pMgr->getCycleContentsScheduleIdFromQuestScheduleId(ScheduleId);
        if (csid != 0) {
            return csid;
        }
    }
    pMgr = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04));
    if (pMgr != nullptr) {
        csid = pMgr->getCycleContentsScheduleIdFromQuestScheduleId(ScheduleId);
    }
    return csid;
}

bool sQuestManagerExt::isEnableEntryBoard() {
    switch (mNowCallEntryBoardContentsType) {
    case nNetSv::CONTENT_TYPE_END:
        return true;
    case nNetSv::CONTENT_TYPE_CYCLE: {
        u32 id = sQuestManagerExt::getInstance()->getNowCallCycleContentsScheduleId();
        if (id == 0) {
            return true;
        }
        cCycleQuestManagerBase* pMgr = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01));
        if (pMgr != nullptr && pMgr->isThereInPeriod(nQuest::CYCLE_CONTENTS_PERIOD_HOLDING, nQuest::SCHEDULE_ID(id))) {
            return true;
        }
        pMgr = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04));
        if (pMgr != nullptr && pMgr->isThereInPeriod(nQuest::CYCLE_CONTENTS_PERIOD_HOLDING, nQuest::SCHEDULE_ID(id))) {
            return true;
        }
        break;
    }
    }
    return false;
}

void sQuestManagerExt::releaseEntryBoardChangePhase(nQuest::SCHEDULE_ID ScheduleId) {
    if (mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_CYCLE) {
        if (ScheduleId == nQuest::INVALID_SCHEDULE_ID || ScheduleId == nQuest::SCHEDULE_ID(mNowCallCycleContentsScheduleId)) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->setEntryBoardReadyWait(false);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardReady = false;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardPartyReserve = false;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsEntryBoardItem = false;
        }
    }
}

bool sQuestManagerExt::isDistEnableEntryBoard(u32 npcId) {
    cCycleQuestSubCategoryManager* pMgr = getCycleContentsSubCategoryMgr(npcId);
    if (pMgr != nullptr) {
        return pMgr->isDistEnable();
    } else {
        return true;
    }
}

__attribute__((weak)) nQuest::SCHEDULE_ID sQuestManagerExt::getCycleContentsScheduleIdFromSituation(nQuest::SCHEDULE_ID SituationScheduleId) {
    DDON_STUB("sQuestManagerExt::getCycleContentsScheduleIdFromSituation")
    __builtin_unreachable();
}

__attribute__((weak)) bool sQuestManagerExt::isDistributionSituation(nQuest::SCHEDULE_ID SituationScheduleId) {
    DDON_STUB("sQuestManagerExt::isDistributionSituation")
    return {};
}

__attribute__((weak)) bool sQuestManagerExt::isHoldingAnyCycleContents() const {
    DDON_STUB("sQuestManagerExt::isHoldingAnyCycleContents")
    return {};
}

cCycleQuestManagerBase* sQuestManagerExt::getCycleContentsMgrDemoNow() const {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 6) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    bool t0 = static_cast<cCycleQuestManagerBase*>(v2_4)->isDemoNow();
    u32 v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v12_0;
    if (t0) {
        if (v3_0 == 0) {
            v12_0 = nullptr;
        } else {
            MtObject* * v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 6) {
                        v12_0 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_1[i3_2])->getQuestManager();
                        return static_cast<cCycleQuestManagerBase*>(v12_0);
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    break;
                }
            }
            v12_0 = nullptr;
        }
    } else {
        cQuestManagerBase* v8_4;
        if (v3_0 == 0) {
            v8_4 = nullptr;
        } else {
            MtObject* * v6_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i6_2 = 0;;) {
                if (v6_0[i6_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_0[i6_2]) + 8)) == 7) {
                        v8_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v6_0[i6_2])->getQuestManager();
                        break;
                    }
                }
                if ((i6_2 + 1u) < v3_0) {
                    i6_2 = i6_2 + 1u;
                } else {
                    v8_4 = nullptr;
                    break;
                }
            }
        }
        if (!static_cast<cCycleQuestManagerBase*>(v8_4)->isDemoNow()) {
            v12_0 = nullptr;
        } else {
            u32 v9_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
            if (v9_0 == 0) {
                v12_0 = nullptr;
            } else {
                MtObject* * v9_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
                for (unsigned int i9_2 = 0;;) {
                    if (v9_1[i9_2] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v9_1[i9_2]) + 8)) == 7) {
                            v12_0 = static_cast<sQuestManagerExt::cManagerInfo*>(v9_1[i9_2])->getQuestManager();
                            return static_cast<cCycleQuestManagerBase*>(v12_0);
                        }
                    }
                    if ((i9_2 + 1u) < v9_0) {
                        i9_2 = i9_2 + 1u;
                    } else {
                        break;
                    }
                }
                v12_0 = nullptr;
            }
        }
    }
    return static_cast<cCycleQuestManagerBase*>(v12_0);
}

cCycleQuestManagerBase* sQuestManagerExt::getCycleContentsMgrPlayNow() const {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 6) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    bool t0 = static_cast<cCycleQuestManagerBase*>(v2_4)->isPlayNow();
    u32 v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v12_0;
    if (t0) {
        if (v3_0 == 0) {
            v12_0 = nullptr;
        } else {
            MtObject* * v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 6) {
                        v12_0 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_1[i3_2])->getQuestManager();
                        return static_cast<cCycleQuestManagerBase*>(v12_0);
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    break;
                }
            }
            v12_0 = nullptr;
        }
    } else {
        cQuestManagerBase* v8_4;
        if (v3_0 == 0) {
            v8_4 = nullptr;
        } else {
            MtObject* * v6_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i6_2 = 0;;) {
                if (v6_0[i6_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_0[i6_2]) + 8)) == 7) {
                        v8_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v6_0[i6_2])->getQuestManager();
                        break;
                    }
                }
                if ((i6_2 + 1u) < v3_0) {
                    i6_2 = i6_2 + 1u;
                } else {
                    v8_4 = nullptr;
                    break;
                }
            }
        }
        if (!static_cast<cCycleQuestManagerBase*>(v8_4)->isPlayNow()) {
            v12_0 = nullptr;
        } else {
            u32 v9_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
            if (v9_0 == 0) {
                v12_0 = nullptr;
            } else {
                MtObject* * v9_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
                for (unsigned int i9_2 = 0;;) {
                    if (v9_1[i9_2] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v9_1[i9_2]) + 8)) == 7) {
                            v12_0 = static_cast<sQuestManagerExt::cManagerInfo*>(v9_1[i9_2])->getQuestManager();
                            return static_cast<cCycleQuestManagerBase*>(v12_0);
                        }
                    }
                    if ((i9_2 + 1u) < v9_0) {
                        i9_2 = i9_2 + 1u;
                    } else {
                        break;
                    }
                }
                v12_0 = nullptr;
            }
        }
    }
    return static_cast<cCycleQuestManagerBase*>(v12_0);
}

cCycleQuestManagerBase* sQuestManagerExt::getCycleContentsMgrPlayNowAll() const {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 6) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    bool t0 = static_cast<cCycleQuestManagerBase*>(v2_4)->isPlayNowAll();
    u32 v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v12_0;
    if (t0) {
        if (v3_0 == 0) {
            v12_0 = nullptr;
        } else {
            MtObject* * v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 6) {
                        v12_0 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_1[i3_2])->getQuestManager();
                        return static_cast<cCycleQuestManagerBase*>(v12_0);
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    break;
                }
            }
            v12_0 = nullptr;
        }
    } else {
        cQuestManagerBase* v8_4;
        if (v3_0 == 0) {
            v8_4 = nullptr;
        } else {
            MtObject* * v6_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i6_2 = 0;;) {
                if (v6_0[i6_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_0[i6_2]) + 8)) == 7) {
                        v8_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v6_0[i6_2])->getQuestManager();
                        break;
                    }
                }
                if ((i6_2 + 1u) < v3_0) {
                    i6_2 = i6_2 + 1u;
                } else {
                    v8_4 = nullptr;
                    break;
                }
            }
        }
        if (!static_cast<cCycleQuestManagerBase*>(v8_4)->isPlayNowAll()) {
            v12_0 = nullptr;
        } else {
            u32 v9_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
            if (v9_0 == 0) {
                v12_0 = nullptr;
            } else {
                MtObject* * v9_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
                for (unsigned int i9_2 = 0;;) {
                    if (v9_1[i9_2] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v9_1[i9_2]) + 8)) == 7) {
                            v12_0 = static_cast<sQuestManagerExt::cManagerInfo*>(v9_1[i9_2])->getQuestManager();
                            return static_cast<cCycleQuestManagerBase*>(v12_0);
                        }
                    }
                    if ((i9_2 + 1u) < v9_0) {
                        i9_2 = i9_2 + 1u;
                    } else {
                        break;
                    }
                }
                v12_0 = nullptr;
            }
        }
    }
    return static_cast<cCycleQuestManagerBase*>(v12_0);
}

bool sQuestManagerExt::isActiveQuest(nQuest::SCHEDULE_ID scheduleId, u32* pIdx, s32 dispType) const {
    u32 v0_2 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_2;
    if (v0_2 == 0) {
        v2_2 = nullptr;
    } else {
        MtObject* * v0_3 = mFunctionInfo.mpArray;
        for (unsigned int i0_1 = 0;;) {
            if (v0_3[i0_1] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[i0_1]) + 8)) == 3) {
                    v2_2 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_3[i0_1])->getFunctionManager();
                    break;
                }
            }
            if ((i0_1 + 1u) < v0_2) {
                i0_1 = i0_1 + 1u;
            } else {
                v2_2 = nullptr;
                break;
            }
        }
    }
    bool t0 = static_cast<cActiveQuestManager*>(v2_2)->isActiveQuest(scheduleId, pIdx, dispType);
    return t0;
}

u32 sQuestManagerExt::getActiveQuestDispType() const {
    return this->getActiveQuestMgr()->getActiveQuestDispType();
}

nQuest::SCHEDULE_ID sQuestManagerExt::getActiveQuest(u32 idx) const {
    return this->getActiveQuestMgr()->getActiveQuest(idx);
}

nQuest::SCHEDULE_ID sQuestManagerExt::getActiveQuest(u32 dispType, u32 idx) const {
    return this->getActiveQuestMgr()->getActiveQuest(static_cast<nQuest::ACTIVE_QUEST_TYPE>(dispType), idx);
}

void sQuestManagerExt::setActiveQuest(nQuest::SCHEDULE_ID scheduleId) {
    getActiveQuestMgr()->setActiveQuest(scheduleId);
}

bool sQuestManagerExt::isEnableRequestActiveQuest() {
    // Approximate from the ELF
    u32 v0_1 = mFunctionInfo.mLength;
    bool v8_0;
    if (v0_1 != 0) {
        MtObject* * v0_2 = mFunctionInfo.mpArray;
        unsigned int i0_0 = 0;
        unsigned int i2_0;
        cQuestFunctionManagerBase* v5_4;
        for (;;) {
            if (v0_2[i0_0] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[i0_0]) + 8)) == 3) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2[i0_0]) + 16)) == 0) {
                        v8_0 = false;
                    } else {
                        i2_0 = 0;
                        for (;;) {
                            if (v0_2[i2_0] != nullptr) {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[i2_0]) + 8)) == 3) {
                                    v5_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_2[i2_0])->getFunctionManager();
                                    break;
                                }
                            }
                            if ((i2_0 + 1u) < v0_1) {
                                i2_0 = i2_0 + 1u;
                            } else {
                                v5_4 = nullptr;
                                break;
                            }
                        }
                        v8_0 = static_cast<cActiveQuestManager*>(v5_4)->isEnableRequest();
                    }
                    break;
                }
            }
            if ((i0_0 + 1u) < v0_1) {
                i0_0 = i0_0 + 1u;
            } else {
                v8_0 = false;
                break;
            }
        }
    } else {
        v8_0 = false;
    }
    return v8_0;
}

bool sQuestManagerExt::isEnableRequestAutoActiveQuest() {
    // Approximate from the ELF
    u32 v0_1 = mFunctionInfo.mLength;
    bool v8_0;
    if (v0_1 != 0) {
        MtObject* * v0_2 = mFunctionInfo.mpArray;
        unsigned int i0_0 = 0;
        unsigned int i2_0;
        cQuestFunctionManagerBase* v5_4;
        for (;;) {
            if (v0_2[i0_0] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[i0_0]) + 8)) == 3) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2[i0_0]) + 16)) == 0) {
                        v8_0 = false;
                    } else {
                        i2_0 = 0;
                        for (;;) {
                            if (v0_2[i2_0] != nullptr) {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[i2_0]) + 8)) == 3) {
                                    v5_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_2[i2_0])->getFunctionManager();
                                    break;
                                }
                            }
                            if ((i2_0 + 1u) < v0_1) {
                                i2_0 = i2_0 + 1u;
                            } else {
                                v5_4 = nullptr;
                                break;
                            }
                        }
                        v8_0 = static_cast<cActiveQuestManager*>(v5_4)->isEnableRequestNum();
                    }
                    break;
                }
            }
            if ((i0_0 + 1u) < v0_1) {
                i0_0 = i0_0 + 1u;
            } else {
                v8_0 = false;
                break;
            }
        }
    } else {
        v8_0 = false;
    }
    return v8_0;
}

void sQuestManagerExt::recvNoticeActiveQuest(u32 characterId, const PriorityQuestVec& priorityQuestList) {
    getActiveQuestMgr()->callbackNoticeSetActiveQuest(characterId, priorityQuestList);
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->pushEvent(1, cQuestEventArg());
    sQuestManagerExt::getInstance()->csUnlock();
}

void sQuestManagerExt::deleteActiveQuestList(u32 characterId) {
    this->getActiveQuestMgr()->deleteActiveQuest(characterId);
}

void sQuestManagerExt::reqGetActiveQuest() {
    this->getActiveQuestMgr()->requestGetActiveQuest();
}

void sQuestManagerExt::cancelActiveQuest(nQuest::SCHEDULE_ID scheduleId) {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 3) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    static_cast<cActiveQuestManager*>(v2_4)->cancelActiveQuest(scheduleId);
}

u32 sQuestManagerExt::getEndContentsPurposeNum() const {
    // Approximate from the ELF
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 8) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    cQuestManagerBase* v6_4;
    if (!static_cast<cEndContentsManager*>(v2_4)->isPlayNow()) {
        return 0;
    } else {
        u32 v3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
        if (v3_0 == 0) {
            v6_4 = nullptr;
        } else {
            MtObject* * v3_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 8) {
                        v6_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v3_1[i3_2])->getQuestManager();
                        return static_cast<cEndContentsManager*>(v6_4)->getEndContentsPurposeNum();
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    break;
                }
            }
            v6_4 = nullptr;
        }
    }
    return static_cast<cEndContentsManager*>(v6_4)->getEndContentsPurposeNum();
}

MT_CTSTR sQuestManagerExt::getEndContentsPurpose(u32 idx) const {
    if (static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow()) {
        const s32 purposeNo = static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->getEndContentsPurposeNo(idx);
        if (purposeNo != -1) {
            return getQuestPurposeMsg(static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->getMainTaskQuestId(), purposeNo);
        }
    }
    return "";
}

MT_CTSTR sQuestManagerExt::getEndContentsName() const {
    if (static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow()) {
        return getQuestName(static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->getMainTaskQuestId());
    }
    return "";
}

MT_CTSTR sQuestManagerExt::getEndContentsName(nQuest::SCHEDULE_ID scheduleId) const {
    return getQuestName(static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->getDistEndContentsQuestId(scheduleId));
}

bool sQuestManagerExt::isLeftCycleTimer(f32 sec) const {
    f32 t0 = sQuestManagerExt::getInstance()->getCycleContentsTimer();
    return (sec >= t0) && (t0 > 0.0f);
}

void sQuestManagerExt::setEndContentsEntry(u32 npcId, bool solo) {
    mEntryNpcId = npcId;
    mEntrySolo = solo;
    mEntryContentCategory = 0;
    mEntryContentSubCategory = 0;
}

u32 sQuestManagerExt::getEndContentEntryStage() {
    cNpcMeetingPlace* pPlace = sNpcManager::getInstance()->getMeetingPlace(mEntryNpcId);
    if (pPlace != nullptr) {
        return static_cast<u32>(pPlace->mStageNo);
    } else {
        return 0;
    }
}

u32 sQuestManagerExt::getEndContentEntryStartPos() {
    cNpcMeetingPlace* pPlace = sNpcManager::getInstance()->getMeetingPlace(mEntryNpcId);
    if (pPlace != nullptr) {
        return pPlace->mStartPosNo;
    } else {
        return 0;
    }
}

u32 sQuestManagerExt::getEndContentsGroupNo(u32 NpcId) const {
    u32 v0_0 = mManagerInfo.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 8) {
                    if (static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager() != nullptr) {
                        return static_cast<cEndContentsManager*>(static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager())->getEndContentsGroupNo(NpcId);
                    } else {
                        return 0;
                    }
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

u32 sQuestManagerExt::getEndContentsGroupNo(nQuest::QUEST_ID QuestId) const {
    // Approximate from the ELF
    u32 t0 = QuestId.toU32();
    if (static_cast<int>(t0) <= 50208999) {
        if (static_cast<int>(t0) <= 50204999) {
            if ((t0 - 0x2FE01A8u) > 1u) {
                if ((t0 - 0x2FE0590u) > 1u) {
                    if ((t0 - 0x2FE0978u) <= 1u) {
                        return 2;
                    } else {
                        return 1;
                    }
                } else {
                    return 2;
                }
            } else {
                return 2;
            }
        } else {
            if ((t0 - 0x2FE1148u) <= 3u) {
                return 4;
            } else {
                return 1;
            }
        }
    } else {
        if (t0 == 0x2FE20E8) {
            return 3;
        } else {
            return 1;
        }
    }
}

u32 sQuestManagerExt::getEndContentsEntryNpcId(u32 GroupNo) const {
    u32 v0_0 = mManagerInfo.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 8) {
                    if (static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager() != nullptr) {
                        return static_cast<cEndContentsManager*>(static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager())->getEndContentsEntryNpcId(GroupNo);
                    } else {
                        return 0;
                    }
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

bool sQuestManagerExt::isEndContentsPlayNow() const {
    return static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow();
}

bool sQuestManagerExt::isContentsPlayNowEndFlow() {
    if (static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow()) {
        return static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isEndFlowNow();
    }
    if (isCycleContentsPlayNow()) {
        return isCycleContentsEndFlowNow();
    }
    return false;
}

__attribute__((weak)) void sQuestManagerExt::registEndContents(const CEndContentsGroup& group) {
    DDON_STUB("sQuestManagerExt::registEndContents")
    /* stub */
}

cQuestManagerBase* sQuestManagerExt::getQuestManager(nQuest::QUEST_TYPE type) const {
    if (mManagerInfo.mLength != 0) {
        u32 i = 0;
        do {
            cManagerInfo* pInfo = static_cast<cManagerInfo*>(mManagerInfo.mpArray[i]);
            if (pInfo != nullptr) {
                if (pInfo->mType == type) {
                    return pInfo->getQuestManager();
                }
            }
            i += 1u;
        } while (i < mManagerInfo.mLength);
    }
    return nullptr;
}

bool sQuestManagerExt::registQuestManager(nQuest::QUEST_TYPE type, cQuestManagerBase* pMgr) {
    const u32 managerNum = mManagerInfo.length();
    for (u32 i = 0; i < managerNum; i++) {
        cManagerInfo* pInfo = mManagerInfo[i];
        if (pInfo != nullptr && pInfo->isSameType(type)) {
            return false;
        }
    }
    cManagerInfo* pInfo = new (16) cManagerInfo(type, pMgr);
    if (pInfo == nullptr) {
        return false;
    }
    mManagerInfo.add(pInfo);
    return true;
}

bool sQuestManagerExt::registFunctionManager(nQuest::FUNCTION_TYPE type, cQuestFunctionManagerBase* pMgr) {
    const u32 funcNum = mFunctionInfo.length();
    for (u32 i = 0; i < funcNum; i++) {
        cFunctionInfo* pInfo = mFunctionInfo[i];
        if (pInfo != nullptr && pInfo->isSameType(type)) {
            return false;
        }
    }
    cFunctionInfo* pInfo = new (16u) cFunctionInfo(type, pMgr);
    if (pInfo == nullptr) {
        return false;
    }
    mFunctionInfo.add(pInfo);
    return true;
}

cPRTManager* sQuestManagerExt::getPRTMgr() const {
    if (mFunctionInfo.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mFunctionInfo.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mFunctionInfo.mpArray[i2]) + 8)) == 0) {
                    return static_cast<cPRTManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(mFunctionInfo.mpArray[i2])->getFunctionManager());
                }
            }
            i2 += 1u;
        } while (i2 < mFunctionInfo.mLength);
    }
    return nullptr;
}

cQuestMemoryPool* sQuestManagerExt::getQuestMemoryPool() const {
    if (mFunctionInfo.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mFunctionInfo.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mFunctionInfo.mpArray[i2]) + 8)) == 1) {
                    return static_cast<cQuestMemoryPool*>(static_cast<sQuestManagerExt::cFunctionInfo*>(mFunctionInfo.mpArray[i2])->getFunctionManager());
                }
            }
            i2 += 1u;
        } while (i2 < mFunctionInfo.mLength);
    }
    return nullptr;
}

cQuestMarkerManager* sQuestManagerExt::getQuestMarkerMgr() const {
    if (mFunctionInfo.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mFunctionInfo.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mFunctionInfo.mpArray[i2]) + 8)) == 2) {
                    return static_cast<cQuestMarkerManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(mFunctionInfo.mpArray[i2])->getFunctionManager());
                }
            }
            i2 += 1u;
        } while (i2 < mFunctionInfo.mLength);
    }
    return nullptr;
}

cActiveQuestManager* sQuestManagerExt::getActiveQuestMgr() const {
    if (mFunctionInfo.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mFunctionInfo.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mFunctionInfo.mpArray[i2]) + 8)) == 3) {
                    return static_cast<cActiveQuestManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(mFunctionInfo.mpArray[i2])->getFunctionManager());
                }
            }
            i2 += 1u;
        } while (i2 < mFunctionInfo.mLength);
    }
    return nullptr;
}

cQuestResourceManager* sQuestManagerExt::getQuestResourceMgr() const {
    return static_cast<cQuestResourceManager*>(getFunctionManager(nQuest::FUNCTION_TYPE_RESOURCE));
}

cQuestResourceLoadManager* sQuestManagerExt::getQuestResourceLoadMgr() const {
    return static_cast<cQuestResourceLoadManager*>(getFunctionManager(nQuest::FUNCTION_TYPE_RESOURCE_LOAD));
}

cQuestSvRequestManager* sQuestManagerExt::getQuestSvRequestMgr() const {
    if (mFunctionInfo.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mFunctionInfo.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mFunctionInfo.mpArray[i2]) + 8)) == 6) {
                    return static_cast<cQuestSvRequestManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(mFunctionInfo.mpArray[i2])->getFunctionManager());
                }
            }
            i2 += 1u;
        } while (i2 < mFunctionInfo.mLength);
    }
    return nullptr;
}

cQuestSvNoticeManager* sQuestManagerExt::getQuestSvNoticeMgr() const {
    if (mFunctionInfo.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mFunctionInfo.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mFunctionInfo.mpArray[i2]) + 8)) == 7) {
                    return static_cast<cQuestSvNoticeManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(mFunctionInfo.mpArray[i2])->getFunctionManager());
                }
            }
            i2 += 1u;
        } while (i2 < mFunctionInfo.mLength);
    }
    return nullptr;
}

cQuestDeliverManager* sQuestManagerExt::getQuestDeliverMgr() const {
    if (mFunctionInfo.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mFunctionInfo.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mFunctionInfo.mpArray[i2]) + 8)) == 8) {
                    return static_cast<cQuestDeliverManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(mFunctionInfo.mpArray[i2])->getFunctionManager());
                }
            }
            i2 += 1u;
        } while (i2 < mFunctionInfo.mLength);
    }
    return nullptr;
}

cQuestEventManager* sQuestManagerExt::getQuestEventMgr() const {
    if (mFunctionInfo.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mFunctionInfo.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mFunctionInfo.mpArray[i2]) + 8)) == 11) {
                    return static_cast<cQuestEventManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(mFunctionInfo.mpArray[i2])->getFunctionManager());
                }
            }
            i2 += 1u;
        } while (i2 < mFunctionInfo.mLength);
    }
    return nullptr;
}

cQuestPhaseManager* sQuestManagerExt::getQuestPhaseMgr() const {
    return static_cast<cQuestPhaseManager*>(getFunctionManager(nQuest::FUNCTION_TYPE_PHASE));
}

bool sQuestManagerExt::isEmptyRequestQueue() const {
    return this->getQuestSvRequestMgr()->isEmpty();
}

void sQuestManagerExt::moveManager() {
    getPRTMgr()->move();
    getQuestPartyMgr()->move();
    const u32 managerNum = mManagerInfo.length();
    for (u32 i = 0; i < managerNum; ++i) {
        cManagerInfo* pInfo = mManagerInfo[i];
        if (pInfo != nullptr) {
            cQuestManagerBase* pMgr = pInfo->getQuestManager();
            if (pMgr != nullptr) {
                pMgr->move();
            }
        }
    }
    getQuestEventMgr()->dispatch();
    getQuestMarkerMgr()->move();
    getQuestPhaseMgr()->move();
}

void sQuestManagerExt::moveManagerBefore() {
    const u32 managerNum = mManagerInfo.length();
    for (u32 i = 0; i < managerNum; i++) {
        cManagerInfo* pInfo = mManagerInfo[i];
        if (pInfo == nullptr) {
            continue;
        }
        cQuestManagerBase* pMgr = pInfo->getQuestManager();
        if (pMgr == nullptr) {
            continue;
        }
        for (u32 j = 0; j < pMgr->getQuestNum(); j++) {
            cQuestTask* pTask = pMgr->getQuestTask(j);
            if (pTask == nullptr) {
                continue;
            }
            pTask->notifyNoticeInfo(mNoticeInfo, mpTouchOmInfo, mClearSetQuestAreaId);
        }
    }
    for (u32 i = 0; i < 4; i++) {
        mClearSetQuestAreaId[i] = 0;
    }
    mNoticeInfo.clear();
    getQuestResourceMgr()->move();
    getQuestResourceLoadMgr()->move();
    mIsUpdateWaypoint = false;
    const bool isTimerOk = mGetSetQuestTimer < 0.0f;
    mGetSetQuestTimer -= sMain::getInstance()->mDeltaTime;
    if (isTimerOk) {
        if (getSetQuestList()) {
            mGetSetQuestTimer = sMain::getInstance()->getFps() * 30.0f;
        }
    }
    if (mpCycleContentsTimer->mStopTime == 0 && isDispCycleContentsTimer()) {
        mpCycleContentsTimer->update();
    }
}

__attribute__((weak)) void sQuestManagerExt::moveManagerAfter() {
    DDON_STUB("sQuestManagerExt::moveManagerAfter")
    /* stub */
}

bool sQuestManagerExt::isClearedMainQuest(nQuest::QUEST_ID questId) const {
    return isClearedQuest(nQuest::SV_QUEST_TYPE_MAIN, questId);
}

bool sQuestManagerExt::isClearedTutorialQuest(nQuest::QUEST_ID questId) const {
    return isClearedQuest(nQuest::SV_QUEST_TYPE_TUTORIAL, questId);
}

bool sQuestManagerExt::isClearedEndContents(nQuest::QUEST_ID questId) const {
    return isClearedQuest(nQuest::SV_QUEST_TYPE_TIME_GAIN, questId);
}

__attribute__((weak)) bool sQuestManagerExt::isClearedQuest(nQuest::QUEST_ID questId) const {
    DDON_STUB("sQuestManagerExt::isClearedQuest")
    return {};
}

bool sQuestManagerExt::isClearedQuest(nQuest::SCHEDULE_ID ScheduleId) const {
    cQuestTask* pTask = getQuestTask(ScheduleId);
    if (pTask == nullptr) {
        return false;
    }
    return pTask->getClearNum() != 0;
}

const nQuest::QuestIdArray& sQuestManagerExt::getClearedMainQuesetList() const {
    return mClearedMainQuestList;
}

bool sQuestManagerExt::isMainQuestHelper() {
    bool b5_0;
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        b5_0 = false;
    } else {
        unsigned int i0_8 = 0;
        MtObject* * p1_0;
        MtObject* v2_1;
        MtObject* * p3_0;
        MtObject* v4_1;
        for (;;) {
            p1_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (;;) {
                v2_1 = *p1_0;
                if (v2_1 != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1) + 8)) == 0) {
                        break;
                    }
                }
                p1_0 += 1;
            }
            if (i0_8 < static_cast<sQuestManagerExt::cManagerInfo*>(v2_1)->getQuestManager()->getQuestNum()) {
                p3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            } else {
                b5_0 = false;
                return b5_0;
            }
            for (;;) {
                v4_1 = *p3_0;
                if (v4_1 != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v4_1) + 8)) == 0) {
                        break;
                    }
                }
                p3_0 += 1;
            }
            cQuestTask* t0 = static_cast<sQuestManagerExt::cManagerInfo*>(v4_1)->getQuestManager()->getQuestTask(i0_8);
            if (t0 != nullptr) {
                if (t0->isLeaderQuest()) {
                    if (t0->isHelper()) {
                        b5_0 = true;
                        break;
                    }
                }
            }
            i0_8 += 1u;
        }
    }
    return b5_0;
}

bool sQuestManagerExt::isOrderedSoloMainQuest() {
    unsigned int i0_8 = 0;
    MtObject* * p1_0;
    MtObject* v2_1;
    MtObject* * p3_0;
    MtObject* v4_1;
    unsigned int i5_10;
    for (;;) {
        p1_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (;;) {
            v2_1 = *p1_0;
            if (v2_1 != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1) + 8)) == 0) {
                    break;
                }
            }
            p1_0 += 1;
        }
        if (i0_8 >= static_cast<sQuestManagerExt::cManagerInfo*>(v2_1)->getQuestManager()->getQuestNum()) {
            break;
        } else {
            p3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        }
        for (;;) {
            v4_1 = *p3_0;
            if (v4_1 != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v4_1) + 8)) == 0) {
                    break;
                }
            }
            p3_0 += 1;
        }
        cQuestTask* pTask = static_cast<sQuestManagerExt::cManagerInfo*>(v4_1)->getQuestManager()->getQuestTask(i0_8);
        if (pTask != nullptr) {
            if (pTask->isMyMainQuest()) {
                if (pTask->isOrder()) {
                    if (pTask->getOrderConditionNum() != 0) {
                        i5_10 = 0;
                        for (;;) {
                            u32 t0 = pTask->getOrderConditionType(i5_10);
                            if (t0 != 3) {
                                if (t0 == 10) {
                                    return true;
                                } else {
                                    if ((i5_10 + 1u) < pTask->getOrderConditionNum()) {
                                        i5_10 += 1u;
                                    } else {
                                        break;
                                    }
                                }
                            } else {
                                return true;
                            }
                        }
                    }
                }
            }
        }
        i0_8 += 1u;
    }
    return false;
}

void sQuestManagerExt::requestGetQuestCompleteList(nQuest::SV_QUEST_TYPE questType) {
    if (questType == nQuest::SV_QUEST_TYPE_MAIN) {
        mIsGetQuestClearList = false;
    }
    cArea* pArea = sArea::getInstance()->mpArea[1];
    const MtDTI& t0 = pArea->getDTI();
    MT_CTSTR v0_1 = aMenu::DTI.mName;
    const MtDTI* v0_0 = &t0;
    const MtDTI* v1_0;
    MT_CTSTR v1_1;
    for (;;) {
        if (v0_1 != v0_0->mName) {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                cQuestSvRequest* t3 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetQuestCompleteList::DTI);
                if (t3 != nullptr) {
                    cQuestSvReqGetQuestCompleteList* pGetQuestCompleteList = static_cast<cQuestSvReqGetQuestCompleteList*>(t3);
                    t3->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::sQuestManagerExt::callbackGetQuestCompleteList));
                    pGetQuestCompleteList->mQuestType = questType;
                    return;
                } else {
                    cQuestSvReqGetQuestCompleteList* pGetQuestCompleteList = static_cast<cQuestSvReqGetQuestCompleteList*>(t3);
                    pGetQuestCompleteList->mQuestType = questType;
                    return;
                }
            }
        } else {
            if (pArea == nullptr) {
                cQuestSvRequest* t3 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetQuestCompleteList::DTI);
                if (t3 != nullptr) {
                    cQuestSvReqGetQuestCompleteList* pGetQuestCompleteList = static_cast<cQuestSvReqGetQuestCompleteList*>(t3);
                    t3->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::sQuestManagerExt::callbackGetQuestCompleteList));
                    pGetQuestCompleteList->mQuestType = questType;
                    return;
                } else {
                    cQuestSvReqGetQuestCompleteList* pGetQuestCompleteList = static_cast<cQuestSvReqGetQuestCompleteList*>(t3);
                    pGetQuestCompleteList->mQuestType = questType;
                    return;
                }
            } else {
                const MtDTI& t2 = pArea->getDTI();
                v1_1 = aMenu::DTI.mName;
                v1_0 = &t2;
                break;
            }
        }
    }
    for (;;) {
        if (v1_1 == v1_0->mName) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestCompleteList(static_cast<u32>(questType));
            mHasRequestedGetCompleteListFromaMenu = true;
            return;
        } else {
            if (v1_0->mpParent != nullptr) {
                v1_0 = v1_0->mpParent;
            } else {
                break;
            }
        }
    }
    cQuestSvRequest* t3 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetQuestCompleteList::DTI);
    if (t3 != nullptr) {
        cQuestSvReqGetQuestCompleteList* pGetQuestCompleteList = static_cast<cQuestSvReqGetQuestCompleteList*>(t3);
        t3->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::sQuestManagerExt::callbackGetQuestCompleteList));
        pGetQuestCompleteList->mQuestType = questType;
        return;
    } else {
        cQuestSvReqGetQuestCompleteList* pGetQuestCompleteList = static_cast<cQuestSvReqGetQuestCompleteList*>(t3);
        pGetQuestCompleteList->mQuestType = questType;
        return;
    }
}

void sQuestManagerExt::callbackGetQuestCompleteList(u32 errorCode) {
    // Approximate from the ELF
    nQuest::QuestIdArray* v1_9;
    if (errorCode == 0) {
        nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetQuestCompleteListPacket();
        if (t0->m_ucQuestType != 9) {
            if (t0->m_ucQuestType == 4) {
                v1_9 = &mClearedTutorialQuestList;
            } else {
                if (t0->m_ucQuestType == 3) {
                    mIsGetQuestClearList = true;
                    v1_9 = &mClearedMainQuestList;
                } else {
                    return;
                }
            }
        } else {
            v1_9 = &mClearedEndContentsQuestList;
        }
    } else {
        return;
    }
    nQuest::QuestIdArray* f0;
    if (v1_9->mLength == 0) {
        f0 = v1_9;
    } else {
        f0 = v1_9;
        u32 v2_0 = v1_9->mLength;
        unsigned int i2_3 = 0;
        u32 v3_0;
        for (;;) {
            if (v1_9->mpArray[i2_3] == nullptr) {
                v3_0 = v2_0;
            } else {
                delete v1_9->mpArray[i2_3];
                v3_0 = v1_9->mLength;
            }
            if ((i2_3 + 1u) < v3_0) {
                v2_0 = v3_0;
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v1_9->mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v1_9->mpArray));
    }
    v1_9->mpArray = nullptr;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_9) + 8) = 0;
    const u32 questNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetQuestCompleteListPacket()->m_QuestIdList.mLength;
    if (questNum != 0) {
        nQuest::QuestIdArray* v6_11 = v1_9;
        unsigned int i6_12 = 0;
        nQuest::QuestIdArray* v7_11;
        for (;;) {
            MtObject* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetQuestCompleteListPacket()->m_QuestIdList.getBuffer()[static_cast<int>(i6_12)];
            CDataQuestId* pId = static_cast<CDataQuestId*>(t1);
            nQuest::QUEST_ID* t2 = new nQuest::QUEST_ID(pId->m_unQuestId);
            if (t2 == nullptr) {
                v7_11 = v6_11;
            } else {
                u32 t3 = v6_11->mLength;
                u32 t4 = v6_11->mBufsiz;
                if (t3 < t4) {
                    v6_11->mLength = t3 + 1u;
                    v6_11->mpArray[t3] = static_cast<MtObject*>(t2);
                    v7_11 = v6_11;
                } else {
                    void* t5 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t4 + 32u) * 8, 16u);
                    memset(t5, 0, static_cast<size_t>(t4 + 32u) * 8);
                    memcpy(t5, static_cast<const void*>(f0->mpArray), static_cast<size_t>(f0->mLength) * 8);
                    MtAllocator* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI);
                    t6->memFree(static_cast<void*>(f0->mpArray));
                    f0->mpArray = static_cast<MtObject* *>(t5);
                    f0->mBufsiz = t4 + 32u;
                    u32 t7 = f0->mLength;
                    f0->mLength = t7 + 1u;
                    f0->mpArray[t7] = static_cast<MtObject*>(t2);
                    v7_11 = f0;
                }
            }
            if (questNum != (i6_12 + 1u)) {
                v6_11 = v7_11;
                i6_12 += 1u;
            } else {
                break;
            }
        }
    }
}

const nQuest::QuestMarkerArray& sQuestManagerExt::getQuestMarkerCurrentStage() const {
    return this->getQuestMarkerMgr()->getQuestMarker();
}

const nQuest::QuestMarkerArray& sQuestManagerExt::getQuestMarkerForMap() const {
    return this->getQuestMarkerMgr()->getQuestMarkerForMap();
}

void sQuestManagerExt::requestGetRewardBoxList() {
    mIsCompleteGetRewardList = false;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRewardBoxList();
}

const RewardBoxRecordVec& sQuestManagerExt::getRewardBoxData() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRewardBoxRecordListRef();
}

void sQuestManagerExt::completeRewardBoxList() {
    mIsCompleteGetRewardList = true;
    if (!sGame::getInstance()->mCharData.mCharData.mOption.mIsRewardBoxDispWarning) {
        return;
    }
    RewardBoxRecordVec& Data = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRewardBoxRecordListRef();
    if (Data.mLength > 99u) {
        sChat* t0 = sChat::getInstance();
        t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 218u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
    } else {
        if (Data.mLength > 79u) {
            sChat* t1 = sChat::getInstance();
            t1->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 52u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
    }
}

void sQuestManagerExt::requestGetCycleContentsRewardList() {
    mIsCompleteGetCycleContentsRewardList = false;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsRewardList();
}

const RewardBoxRecordVec& sQuestManagerExt::getCycleContentsRewardData() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsRewardListPacket()->m_RewardBoxRecordList;
}

const CycleContentsRewardRecordVec& sQuestManagerExt::getCycleContentsRewardExData() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsRewardListPacket()->m_CycleContentsRewardRecordList;
}

void sQuestManagerExt::completeCycleContentsRewardList() {
    mIsCompleteGetCycleContentsRewardList = true;
    if (!sGame::getInstance()->mCharData.mCharData.mOption.mIsRewardBoxDispWarning) {
        return;
    }
    RewardBoxRecordVec& Data = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRewardBoxRecordListRef();
    if (Data.mLength > 99u) {
        sChat* t0 = sChat::getInstance();
        t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 218u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
    } else {
        if (Data.mLength > 79u) {
            sChat* t1 = sChat::getInstance();
            t1->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 52u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
    }
}

MT_CTSTR sQuestManagerExt::getQuestName(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    MT_CTSTR t0 = static_cast<cQuestResourceManager*>(v2_4)->getQuestName(questId);
    return t0;
}

MT_CTSTR sQuestManagerExt::getRewardBoxQuestName(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    MT_CTSTR t0 = static_cast<cQuestResourceManager*>(v2_4)->getRewardBoxQuestName(questId);
    return t0;
}

__attribute__((weak)) MT_CTSTR sQuestManagerExt::getQuestNameMyMainQuest() const {
    DDON_STUB("sQuestManagerExt::getQuestNameMyMainQuest")
    return {};
}

MT_CTSTR sQuestManagerExt::getQuestDetail(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    MT_CTSTR t0 = static_cast<cQuestResourceManager*>(v2_4)->getOrderMsg(questId);
    return t0;
}

MT_CTSTR sQuestManagerExt::getQuestPartyPurposeMsg(nQuest::QUEST_ID questId) const {
    cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(questId);
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return "";
    }
    if (pInfo != nullptr) {
        u32 lightQuestType = 0;
        if (pInfo->mEnemyGroupId == 0) {
            lightQuestType = pTask->getPurposeForParty() + 1;
        }
        return getLightQuestPurpose(lightQuestType);
    }
    return getQuestResourceMgr()->getPurposeMsg(questId, pTask->getPurposeForParty());
}

MT_CTSTR sQuestManagerExt::getQuestPurposeMsg(nQuest::QUEST_ID questId, s32 idx) const {
    cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(questId);
    if (pInfo != nullptr) {
        u32 lightQuestType = 0;
        if (pInfo->mEnemyGroupId == 0) {
            lightQuestType = idx + 1;
        }
        return getLightQuestPurpose(lightQuestType);
    }
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return "";
    }
    return getQuestResourceMgr()->getPurposeMsg(questId, idx);
}

MT_CTSTR sQuestManagerExt::getQuestFindInfo(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    MT_CTSTR t0 = static_cast<cQuestResourceManager*>(v2_4)->getFindInfoMsg(questId);
    return t0;
}

MT_CTSTR sQuestManagerExt::getQuestFindInfoDetail(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    MT_CTSTR t0 = static_cast<cQuestResourceManager*>(v2_4)->getFindInfoDetailMsg(questId);
    return t0;
}

MT_CTSTR sQuestManagerExt::getQuestContentsDetail(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    MT_CTSTR t0 = static_cast<cQuestResourceManager*>(v2_4)->getContentsDetailMsg(questId);
    return t0;
}

u32 sQuestManagerExt::getQuestBaseLevel(nQuest::SCHEDULE_ID scheduleId) const {
    cQuestTask* pTask = this->getQuestTask(scheduleId);
    return pTask != nullptr ? pTask->getBaseLevel() : 0;
}

bool sQuestManagerExt::isFinishedLoadingQuestResource(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    bool t0 = static_cast<cQuestResourceManager*>(v2_4)->isFinishedLoading(questId);
    return t0;
}

bool sQuestManagerExt::isFinishedLoadingQuestResourceRewardBox(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    bool t0 = static_cast<cQuestResourceManager*>(v2_4)->isFinishedLoadingRewardBox(questId);
    return t0;
}

cTalkMsgData* sQuestManagerExt::getQuestMessageData(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    cTalkMsgData* t0 = static_cast<cQuestResourceManager*>(v2_4)->getMessageData(questId);
    return t0;
}

cTalkMsgData* sQuestManagerExt::getQuestExmineData(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    cTalkMsgData* t0 = static_cast<cQuestResourceManager*>(v2_4)->getExmineData(questId);
    return t0;
}

u32 sQuestManagerExt::getQuestArea(nQuest::SCHEDULE_ID scheduleId) const {
    cQuestTask* pTask = this->getQuestTask(scheduleId);
    return pTask != nullptr ? pTask->getAreaId() : 0;
}

u32 sQuestManagerExt::getJobTutorialQuestOrderNum() const {
    u32 orderNum = 0;
    const u32 questNum = getQuestResourceMgr()->getJobTutorialQuestNum();
    for (u32 i = 0; i < questNum; i++) {
        nQuest::QUEST_ID jobTutoQuestId = getQuestResourceMgr()->getJobTutorialQuestId(i);
        cQuestTask* pTask = getQuestTask(jobTutoQuestId);
        if (pTask == nullptr) {
            continue;
        }
        if (pTask->isMyOrder()) {
            orderNum++;
        }
    }
    return orderNum;
}

bool sQuestManagerExt::isOrderJobTutorialQuest(nQuest::QUEST_ID jobTutoQuestId) const {
    const u32 questNum = getQuestResourceMgr()->getJobTutorialQuestNum();
    for (u32 i = 0; i < questNum; i++) {
        nQuest::QUEST_ID questId = getQuestResourceMgr()->getJobTutorialQuestId(i);
        if (questId != jobTutoQuestId) {
            continue;
        }
        cQuestTask* pTask = getQuestTask(jobTutoQuestId);
        if (pTask == nullptr) {
            continue;
        }
        return pTask->isMyOrder();
    }
    return false;
}

void sQuestManagerExt::setIsOpenNewspaper(bool isOpen) {
    this->getQuestResourceMgr()->setFlagOpenNewspaper(isOpen);
}

void sQuestManagerExt::setReleaseContentResouce(u32 category, nQuest::SCHEDULE_ID shceduleId) {
    nQuest::CYCLE_CONTENTS_CATEGORY ContentCategory = nQuest::CYCLE_CONTENTS_CATEGORY_NONE;
    nQuest::CYCLE_CONTENTS_SUB_CATEGORY ContentSubCategory = nQuest::CYCLE_CONTENTS_SUB_CATEGORY_NONE;
    switch (category) {
    case nQuest::CYCLE_CONTENTS_CATEGORY_FORT_DEFENSE:
        static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->getCategoryInfo(shceduleId, ContentCategory, ContentSubCategory);
        break;
    case nQuest::CYCLE_CONTENTS_CATEGORY_RAID_BOSS:
        static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->getCategoryInfo(shceduleId, ContentCategory, ContentSubCategory);
        break;
    }
    getQuestResourceMgr()->setFlagContentRelease(ContentCategory, ContentSubCategory, true);
}

void sQuestManagerExt::loadQuestResource(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    static_cast<cQuestResourceManager*>(v2_4)->requestLoadResource(questId);
}

void sQuestManagerExt::loadQuestResourceRewardBox(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    static_cast<cQuestResourceManager*>(v2_4)->requestLoadResourceRewardBox(questId);
}

void sQuestManagerExt::releaseRewardBox() {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    static_cast<cQuestResourceManager*>(v3_4)->releaseRewardBox();
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRewardBoxListPacket();
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCycleContentsRewardListPacket();
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCycleContentsRewardItemPacket();
                    return;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    static_cast<cQuestResourceManager*>(v3_4)->releaseRewardBox();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRewardBoxListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCycleContentsRewardListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCycleContentsRewardItemPacket();
}

bool sQuestManagerExt::isQuestFlag(u32 flagNo) const {
    bool t0 = isQuestFlag(flagNo, nQuest::INVALID_QUEST_ID);
    return t0;
}

bool sQuestManagerExt::isQuestFlag(u32 flagNo, nQuest::QUEST_ID questId) const {
    if (!getQuestPartyMgr()->hasLeaderQuestInfo()) {
        return false;
    }
    if (questId != nQuest::INVALID_QUEST_ID) {
        cQuestTask* pTask = getQuestTask(questId);
        if (pTask == nullptr) {
            return false;
        }
        return pTask->isFlag(flagNo) || pTask->isFlagFsm(flagNo);
    }
    for (u32 i = 0; i < nQuest::QUEST_TYPE_MANAGER_NUM; i++) {
        cQuestManagerBase* pMgr = getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pMgr == nullptr) {
            continue;
        }
        const u32 questNum = pMgr->getQuestNum();
        for (u32 j = 0; j < questNum; j++) {
            cQuestTask* pTask = pMgr->getQuestTask(j);
            if (pTask == nullptr) {
                continue;
            }
            if (pTask->isFlag(flagNo) || pTask->isFlagFsm(flagNo)) {
                return true;
            }
        }
    }
    return false;
}

bool sQuestManagerExt::isMyQuestFlag(u32 flagNo) const {
    bool t0 = isMyQuestFlag(flagNo, nQuest::INVALID_QUEST_ID);
    return t0;
}

bool sQuestManagerExt::isMyQuestFlag(u32 flagNo, nQuest::QUEST_ID questId) const {
    if (questId != nQuest::INVALID_QUEST_ID) {
        cQuestTask* pTask = getQuestTask(questId);
        if (pTask == nullptr) {
            return false;
        }
        return pTask->isMyFlag(flagNo);
    }
    for (u32 i = 0; i < nQuest::QUEST_TYPE_MANAGER_NUM; i++) {
        cQuestManagerBase* pMgr = getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pMgr == nullptr) {
            continue;
        }
        const u32 questNum = pMgr->getQuestNum();
        for (u32 j = 0; j < questNum; j++) {
            cQuestTask* pTask = pMgr->getQuestTask(j);
            if (pTask == nullptr) {
                continue;
            }
            if (pTask->isMyFlag(flagNo)) {
                return true;
            }
        }
    }
    return false;
}

bool sQuestManagerExt::isQuestLayoutFlag(u32 flagNo, nQuest::QUEST_ID questId) const {
    if (!getQuestPartyMgr()->hasLeaderQuestInfo()) {
        return false;
    }
    if (questId != nQuest::INVALID_QUEST_ID) {
        cQuestTask* pTask = getQuestTask(questId);
        if (pTask == nullptr) {
            return false;
        }
        return pTask->isLayoutFlag(flagNo);
    }
    for (u32 i = 0; i < 12; i++) {
        cQuestManagerBase* pMgr = getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pMgr == nullptr) {
            continue;
        }
        u32 num = pMgr->getQuestNum();
        for (u32 j = 0; j < num; j++) {
            cQuestTask* pTask = pMgr->getQuestTask(j);
            if (pTask != nullptr && pTask->isLayoutFlag(flagNo)) {
                return true;
            }
        }
    }
    return false;
}

bool sQuestManagerExt::isEnableParty_Invite() {
    return mReleaseContents.check(1u);
}

bool sQuestManagerExt::isEnableSetQuest() const {
    return mReleaseContents.check(3u);
}

bool sQuestManagerExt::isEnableCycleQuest() {
    return mReleaseContents.check(4u);
}

bool sQuestManagerExt::isEnableClan() {
    return mReleaseContents.check(27u);
}

bool sQuestManagerExt::isEnableRimStone() {
    return mReleaseContents.check(12u);
}

bool sQuestManagerExt::isEnableLightQuest() {
    return mReleaseContents.check(13u);
}

bool sQuestManagerExt::isEnableQuickParty() {
    return mReleaseContents.check(34u);
}

bool sQuestManagerExt::isEnableAreaMaster() {
    return mReleaseContents.check(15u);
}

bool sQuestManagerExt::isEnableMenu_Option() {
    return mReleaseContents.check(28u);
}

bool sQuestManagerExt::isEnableMenu_VisualEquip() {
    return mReleaseContents.check(6u);
}

bool sQuestManagerExt::isEnableMenu_Pawn() {
    return mReleaseContents.check(2u);
}

bool sQuestManagerExt::isEnableMenu_Newspaper() {
    return isEnableNewspaper();
}

bool sQuestManagerExt::isEnableMenu_Master() {
    if (mReleaseContents.check(8)) {
        return true;
    }
    for (u32 i = 1; i < 10; i++) {
        u32 jobMasterState = sNpcManager::getInstance()->getJobMasterState(i);
        if (jobMasterState == 1 || jobMasterState == 5) {
            if (sGame::getInstance()->getJobMasterInfo()->isJobMasterTalked(i) || sGame::getInstance()->getJobMasterInfo()->isJobMasterSkillTalked(i)) {
                return true;
            }
        }
    }
    return false;
}

bool sQuestManagerExt::isEnableMenu_RimWarp() {
    return mReleaseContents.check(9u);
}

bool sQuestManagerExt::isEnableMenu_Party() {
    if (!mReleaseContents.check(1u)) {
        return mReleaseContents.check(2u);
    } else {
        return true;
    }
}

bool sQuestManagerExt::isEnableMenu_Clan() {
    return mReleaseContents.check(27u);
}

bool sQuestManagerExt::isEnableMenu_MatchingProf() {
    return mReleaseContents.check(1u);
}

bool sQuestManagerExt::isEnableMyRoom() {
    return mReleaseContents.check(49u);
}

bool sQuestManagerExt::isChangeBgmIsland() {
    return mReleaseContents.check(48u);
}

bool sQuestManagerExt::isEnablePlayPoint() {
    return mReleaseContents.check(57u);
}

cQuestTask* sQuestManagerExt::getQuestTask(nQuest::SCHEDULE_ID scheduleId) const {
    for (u32 i = 0; i < nQuest::QUEST_TYPE_MANAGER_NUM; i++) {
        cQuestManagerBase* pManager = this->getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pManager != nullptr) {
            cQuestTask* pTask = pManager->getQuestTask(scheduleId);
            if (pTask != nullptr) {
                return pTask;
            }
        }
    }
    return nullptr;
}

cQuestTask* sQuestManagerExt::getQuestTask(nQuest::QUEST_ID questId) const {
    cQuestManagerBase* pMgr = getQuestManager(getQuestType(questId));
    if (pMgr == nullptr) {
        return nullptr;
    }
    cQuestTask* pTask = pMgr->getQuestTask(questId);
    return pTask;
}

bool sQuestManagerExt::isPlayMainQuest(nQuest::QUEST_ID questId) const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 0) {
                break;
            }
        }
        p0_0 += 1;
    }
    cQuestTask* t0 = static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager()->getQuestTask(questId);
    return t0 != nullptr;
}

bool sQuestManagerExt::isEnableOrder(nQuest::SCHEDULE_ID scheduleId) const {
    nQuest::RET_DISABLE_ORDER_CONDITION_TYPE t0 = getEnableOrder(scheduleId, true);
    return t0 == nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
}

bool sQuestManagerExt::isEnableOrderMySelf(nQuest::SCHEDULE_ID scheduleId) const {
    return getEnableOrderMySelf(scheduleId) == nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
}

__attribute__((weak)) nQuest::RET_DISABLE_ORDER_CONDITION_TYPE sQuestManagerExt::getEnableOrder(nQuest::SCHEDULE_ID scheduleId, bool IsLeader) const {
    DDON_STUB("sQuestManagerExt::getEnableOrder")
    return {};
}

nQuest::RET_DISABLE_ORDER_CONDITION_TYPE sQuestManagerExt::getEnableOrderMySelf(nQuest::SCHEDULE_ID scheduleId) const {
    nQuest::RET_DISABLE_ORDER_CONDITION_TYPE t0 = getEnableOrder(scheduleId, false);
    return t0;
}

bool sQuestManagerExt::canProgress(nQuest::QUEST_ID questId) const {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return false;
    }
    const bool isTaskCanProgress = pTask->canProgress();
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    cPartyMemberInfo* pInfo = t0->getPartyMemberInfo(t0->getLeaderMemberIndex());
    const bool isSessionLost = cContextInterface::isSessionLost(sContextManager::getInstance()->getContextPartyLeader());
    return pInfo != nullptr && isTaskCanProgress && pInfo->isConnect() && !isSessionLost;
}

bool sQuestManagerExt::canProgress(nQuest::SCHEDULE_ID scheduleId) const {
    cQuestTask* pTask = getQuestTask(scheduleId);
    if (pTask == nullptr) {
        return false;
    }
    const bool isTaskCanProgress = pTask->canProgress();
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    cPartyMemberInfo* pInfo = t0->getPartyMemberInfo(t0->getLeaderMemberIndex());
    const bool isSessionLost = cContextInterface::isSessionLost(sContextManager::getInstance()->getContextPartyLeader());
    return pInfo != nullptr && isTaskCanProgress && pInfo->isConnect() && !isSessionLost;
}

__attribute__((weak)) u32 sQuestManagerExt::getOfferedChaliceNum() const {
    DDON_STUB("sQuestManagerExt::getOfferedChaliceNum")
    return {};
}

__attribute__((weak)) nQuest::QUEST_ID sQuestManagerExt::getQuestId(nQuest::SCHEDULE_ID scheduleId) const {
    DDON_STUB("sQuestManagerExt::getQuestId")
    __builtin_unreachable();
}

__attribute__((weak)) nQuest::SCHEDULE_ID sQuestManagerExt::getScheduleIdMyMainQuest() const {
    DDON_STUB("sQuestManagerExt::getScheduleIdMyMainQuest")
    __builtin_unreachable();
}

u32 sQuestManagerExt::getProgressMyMainQuest() const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 0) {
                break;
            }
        }
        p0_0 += 1;
    }
    const u32 questNum = static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager()->getQuestNum();
    unsigned int v7_11;
    if (questNum == 0) {
        v7_11 = 0;
    } else {
        unsigned int i2_3 = 0;
        MtObject* * p3_0;
        MtObject* v4_1;
        for (;;) {
            p3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (;;) {
                v4_1 = *p3_0;
                if (v4_1 != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v4_1) + 8)) == 0) {
                        break;
                    }
                }
                p3_0 += 1;
            }
            cQuestTask* t0 = static_cast<sQuestManagerExt::cManagerInfo*>(v4_1)->getQuestManager()->getQuestTask(i2_3);
            if (t0 != nullptr) {
                if (!t0->isOrder()) {
                    return t0->getBlockNo(0u);
                } else {
                    v7_11 = t0->getPurpose() | 65536;
                    return v7_11;
                }
            } else {
                if ((i2_3 + 1u) < questNum) {
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
        }
        v7_11 = 0;
    }
    return v7_11;
}

bool sQuestManagerExt::isHelper(nQuest::SCHEDULE_ID scheduleId) const {
    cQuestTask* pTask = this->getQuestTask(scheduleId);
    return pTask != nullptr ? pTask->isHelper() : false;
}

void sQuestManagerExt::cancelQuest(const nQuest::cGUIListData* pIndex) {
    if (pIndex == nullptr) {
        return;
    }
    cQuestTask* pTask = getQuestTask(pIndex->getScheduleId());
    if (pTask == nullptr) {
        return;
    }
    pTask->requestCancel();
    mReqCancelScheduleId = pTask->getScheduleId();
}

bool sQuestManagerExt::isFinishedCancelQuest() const {
    if (mReqCancelScheduleId == nQuest::INVALID_SCHEDULE_ID) {
        return false;
    }
    cQuestTask* pTask = getQuestTask(mReqCancelScheduleId);
    if (pTask == nullptr) {
        return true;
    }
    return !pTask->isReqCancel();
}

__attribute__((weak)) u32 sQuestManagerExt::getBoardDataList(nQuest::GUIBoardDataArray& list) const {
    DDON_STUB("sQuestManagerExt::getBoardDataList")
    return {};
}

u32 sQuestManagerExt::getOrderQuestListDataList(nQuest::QUEST_TYPE type, nQuest::GUIListDataArray& list) const {
    cQuestManagerBase* pMgr = getQuestManager(type);
    if (pMgr == nullptr || pMgr->mIsReqGetQuestList) {
        return 0;
    }
    u32 indexNum = 0;
    const u32 taskNum = pMgr->getQuestNum();
    for (u32 i = 0; i < taskNum; ++i) {
        const cQuestTask* pTask = pMgr->getQuestTask(i);
        if (pTask->getQuestType() == nQuest::QUEST_TYPE_MAIN && !pTask->isMyMainQuest()) {
            continue;
        }
        if (!pTask->isMyOrder()) {
            continue;
        }
        if (pTask->isReqCancel()) {
            continue;
        }
        if (pTask->isClearMySelf()) {
            continue;
        }
        nQuest::cGUIListData* pListData = new (16u) nQuest::cGUIListData(pTask->getScheduleId());
        if (pListData == nullptr) {
            continue;
        }
        list.add(pListData);
        ++indexNum;
    }
    return indexNum;
}

__attribute__((weak)) u32 sQuestManagerExt::getWaitOrderQuestListDataList(nQuest::GUIListDataArray& list) const {
    DDON_STUB("sQuestManagerExt::getWaitOrderQuestListDataList")
    return {};
}

u32 sQuestManagerExt::getWaitDeliverQuestDeliveryDataList(nQuest::QUEST_TYPE type, nQuest::GUIDeliveryDataArraay& list) const {
    cQuestManagerBase* pMgr = getQuestManager(type);
    if (pMgr == nullptr || pMgr->mIsReqGetQuestList) {
        return 0;
    }
    u32 indexNum = 0;
    const u32 taskNum = pMgr->getQuestNum();
    for (u32 i = 0; i < taskNum; ++i) {
        const cQuestTask* pTask = pMgr->getQuestTask(i);
        if (!pTask->isWaitDeliver() && !pTask->isPreWaitDeliver()) {
            continue;
        }
        nQuest::cGUIDeliveryData* pDeloveryData = new (16u) nQuest::cGUIDeliveryData(pTask->getScheduleId(), pTask->getCurrentDeliverBlockNo());
        if (pDeloveryData == nullptr) {
            continue;
        }
        list.add(pDeloveryData);
        ++indexNum;
    }
    return indexNum;
}

u32 sQuestManagerExt::getMoveQuestAreaMasterDataListNum(u32 areaId) const {
    u32 indexNum = 0;
    cQuestManagerBase* pMgr = getQuestManager(nQuest::QUEST_TYPE_SET);
    if (pMgr != nullptr && !pMgr->mIsReqGetQuestList) {
        const u32 taskNum = pMgr->getQuestNum();
        for (u32 i = 0; i < taskNum; i++) {
            const cQuestTask* pTask = pMgr->getQuestTask(i);
            if (pTask->getAreaId() != 0 && pTask->getAreaId() == areaId) {
                indexNum++;
            }
        }
    }
    return indexNum;
}

u32 sQuestManagerExt::getMoveQuestAreaMasterDataList(u32 areaId, nQuest::GUIAreaMasterDataArray& list) const {
    cQuestManagerBase* pMgr = getQuestManager(nQuest::QUEST_TYPE_SET);
    if (pMgr == nullptr || pMgr->mIsReqGetQuestList) {
        return 0;
    }
    u32 indexNum = 0;
    const u32 taskNum = pMgr->getQuestNum();
    for (u32 i = 0; i < taskNum; ++i) {
        const cQuestTask* pTask = pMgr->getQuestTask(i);
        if (pTask->getAreaId() == 0 || pTask->getAreaId() != areaId) {
            continue;
        }
        nQuest::cGUIAreaMasterData* pAreaMasterData = new (16u) nQuest::cGUIAreaMasterData(pTask->getScheduleId());
        if (pAreaMasterData == nullptr) {
            continue;
        }
        list.add(pAreaMasterData);
        ++indexNum;
    }
    return indexNum;
}

u32 sQuestManagerExt::getOrderQuestActiveDataList(nQuest::QUEST_TYPE type, nQuest::GUIActiveDataArray& list) const {
    cQuestManagerBase* pMgr = getQuestManager(type);
    if (pMgr == nullptr || pMgr->mIsReqGetQuestList) {
        return 0;
    }
    u32 indexNum = 0;
    const u32 taskNum = pMgr->getQuestNum();
    for (u32 i = 0; i < taskNum; ++i) {
        const cQuestTask* pTask = pMgr->getQuestTask(i);
        if (!pTask->isOrder()) {
            continue;
        }
        if (pTask->isReqCancel()) {
            continue;
        }
        if (pTask->isClear()) {
            continue;
        }
        nQuest::cGUIActiveData* pActiveData = new (16u) nQuest::cGUIActiveData(pTask->getScheduleId());
        if (pActiveData == nullptr) {
            continue;
        }
        list.add(pActiveData);
        ++indexNum;
    }
    return indexNum;
}

__attribute__((weak)) u32 sQuestManagerExt::getLeaderOrderQuestListDataList(nQuest::QUEST_TYPE type, nQuest::GUIListDataArray& list) const {
    DDON_STUB("sQuestManagerExt::getLeaderOrderQuestListDataList")
    return {};
}

__attribute__((weak)) nQuest::SCHEDULE_ID sQuestManagerExt::getQuestTargetEmScheduleId(uCharacter* pEm, nQuest::cQuestMarker* * ppMarker) const {
    DDON_STUB("sQuestManagerExt::getQuestTargetEmScheduleId")
    __builtin_unreachable();
}

nQuest::SCHEDULE_ID sQuestManagerExt::getQuestTargetEmScheduleId(uCharacter* pEm) const {
    return getQuestTargetEmScheduleId(pEm, static_cast<nQuest::cQuestMarker* *>(nullptr));
}

__attribute__((weak)) u32 sQuestManagerExt::getQuestTargetOmScheduleId(uOmModel* pOm) const {
    DDON_STUB("sQuestManagerExt::getQuestTargetOmScheduleId")
    return {};
}

__attribute__((weak)) bool sQuestManagerExt::isUpdateIndexList(nQuest::QUEST_TYPE type) const {
    DDON_STUB("sQuestManagerExt::isUpdateIndexList")
    return {};
}

__attribute__((weak)) bool sQuestManagerExt::isUpdateIndexListForSetQuest(u32 areaId) const {
    DDON_STUB("sQuestManagerExt::isUpdateIndexListForSetQuest")
    return {};
}

__attribute__((weak)) bool sQuestManagerExt::isUpdateIndexListForOrder() const {
    DDON_STUB("sQuestManagerExt::isUpdateIndexListForOrder")
    return {};
}

void sQuestManagerExt::requestOrderLightQuest(const nQuest::SCHEDULE_ID& scheduleId) {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 2) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    static_cast<cLightQuestManager*>(v2_4)->requestOrderQuest(scheduleId);
}

bool sQuestManagerExt::isFinishedOrderLightQuest() const {
    return static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->isFinishedQuesetOrder();
}

void sQuestManagerExt::requestGpCompleteLightQuest() {
    return static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->requestGpComplete();
}

bool sQuestManagerExt::isFinishedGpCompleteLightQuest() const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 2) {
                break;
            }
        }
        p0_0 += 1;
    }
    return !static_cast<cLightQuestManager*>(static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager())->isFinishedGpComplete();
}

u32 sQuestManagerExt::getGpCompleteLightQuestErrorCode() const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 2) {
                break;
            }
        }
        p0_0 += 1;
    }
    return static_cast<cLightQuestManager*>(static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager())->getGpCompleteErrorCode();
}

bool sQuestManagerExt::isGpCompleteLightQuest() const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 2) {
                break;
            }
        }
        p0_0 += 1;
    }
    return static_cast<cLightQuestManager*>(static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager())->isGpComplete();
}

u32 sQuestManagerExt::getNotCompleteLightQuestNum() const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 2) {
                break;
            }
        }
        p0_0 += 1;
    }
    return static_cast<cLightQuestManager*>(static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager())->getNotCompleteQuestNum();
}

u32 sQuestManagerExt::getGpCompleteLightQuestGp() const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 2) {
                break;
            }
        }
        p0_0 += 1;
    }
    return static_cast<cLightQuestManager*>(static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager())->getCompleteGp();
}

sQuestManagerExt::QUEST_RET sQuestManagerExt::getQuestServerParam(const nQuest::SCHEDULE_ID& scheduleId) {
    cQuestTask* pTask = getQuestTask(scheduleId);
    if (pTask == nullptr) {
        return sQuestManagerExt::RET_FAILED;
    }
    if (!pTask->loadOrderConditionQuest()) {
        return sQuestManagerExt::RET_REQUEST;
    }
    pTask->updateOrderConditionMsg();
    return sQuestManagerExt::RET_SUCCEEDED;
}

bool sQuestManagerExt::isBlankMyOrder() const {
    return getQuestOrderNowNum() < getQuestOrderMaxNum();
}

__attribute__((weak)) bool sQuestManagerExt::isBlankLeaderOrder() const {
    DDON_STUB("sQuestManagerExt::isBlankLeaderOrder")
    return {};
}

u32 sQuestManagerExt::getQuestOrderNowNum() const {
    static const nQuest::QUEST_TYPE checkType[] = {nQuest::QUEST_TYPE_MAIN, nQuest::QUEST_TYPE_SET, nQuest::QUEST_TYPE_LIGHT, nQuest::QUEST_TYPE_TUTORIAL, nQuest::QUEST_TYPE_TIME_LIMITED, nQuest::QUEST_TYPE_PAWN};
    u32 questOrderNum = 0;
    const u32 checkTypeNum = sizeof(checkType) / sizeof(checkType[0]);
    for (u32 i = 0; i < checkTypeNum; i++) {
        cQuestManagerBase* t0 = getQuestManager(checkType[i]);
        questOrderNum += t0 != nullptr ? t0->getQuestOrderNum() : 0;
    }
    return questOrderNum;
}

u32 sQuestManagerExt::getQuestOrderMaxNum() const {
    return *(!sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_QUEST_ORDER_LIST_EXTEND) ? (&mOrderMaxNum) : (&mGPOrderMaxNum));
}

u32 sQuestManagerExt::getQuestRewardBoxMaxNum() const {
    return mRewardBoxMaxNum;
}

bool sQuestManagerExt::isEndDistributionQuestCancel() const {
    return mIsEndDistQuestCancel;
}

void sQuestManagerExt::offEndDistributionQuestCnacel() {
    mIsEndDistQuestCancel = false;
}

__attribute__((weak)) bool sQuestManagerExt::isClearedTutorialQuestGroup(u32 groupId) const {
    DDON_STUB("sQuestManagerExt::isClearedTutorialQuestGroup")
    return {};
}

void sQuestManagerExt::interruptBarricade() {
    mIsInterruptBarricade = true;
    mInterruptBarricadeTimer = sMain::getInstance()->getFps() * 5.0f;
}

bool sQuestManagerExt::isEnableInterruptBarricade() {
    if (sFlag::getInstance()->chkFlag_SystemFix(2)) {
        return true;
    }
    if (isCycleContentsPlayNow() || static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow()) {
        return true;
    }
    return false;
}

__attribute__((weak)) bool sQuestManagerExt::isEnableOrderButton(nQuest::SCHEDULE_ID ScheduleId) {
    DDON_STUB("sQuestManagerExt::isEnableOrderButton")
    return {};
}

void sQuestManagerExt::setEndContentsInfo(nQuest::QUEST_ID QuestId, bool isClear) {
    mEndContentsInfo.mQuestId.mQuestId = QuestId.mQuestId;
    mEndContentsInfo.mIsClear = isClear;
}

bool sQuestManagerExt::getTargetEnemyGroupId(nQuest::SCHEDULE_ID scheduleId, u32& val) const {
    switch (getQuestType(scheduleId)) {
    case nQuest::QUEST_TYPE_LIGHT: {
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(scheduleId);
        if (pInfo == nullptr) {
            return false;
        }
        val = pInfo->mEnemyGroupId;
        break;
    }
    case nQuest::QUEST_TYPE_PAWN: {
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(scheduleId);
        if (pInfo == nullptr) {
            return false;
        }
        val = pInfo->getEnemyGroupId();
        break;
    }
    }
    return true;
}

bool sQuestManagerExt::getTargetEnemyLevel(nQuest::SCHEDULE_ID scheduleId, u32& val) const {
    switch (getQuestType(scheduleId)) {
    case nQuest::QUEST_TYPE_LIGHT: {
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(scheduleId);
        if (pInfo == nullptr) {
            return false;
        }
        val = pInfo->mEnemyLevel;
        break;
    }
    case nQuest::QUEST_TYPE_PAWN: {
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(scheduleId);
        if (pInfo == nullptr) {
            return false;
        }
        val = pInfo->getEnemyLv();
        break;
    }
    }
    return true;
}

bool sQuestManagerExt::getTargetItemId(nQuest::SCHEDULE_ID scheduleId, u32& val) const {
    switch (getQuestType(scheduleId)) {
    case nQuest::QUEST_TYPE_LIGHT: {
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(scheduleId);
        if (pInfo == nullptr) {
            return false;
        }
        val = pInfo->mItemId;
        break;
    }
    case nQuest::QUEST_TYPE_PAWN: {
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(scheduleId);
        if (pInfo == nullptr) {
            return false;
        }
        val = pInfo->getItemId();
        break;
    }
    }
    return true;
}

bool sQuestManagerExt::getTargetNum(nQuest::SCHEDULE_ID scheduleId, u32& val) const {
    switch (getQuestType(scheduleId)) {
    case nQuest::QUEST_TYPE_LIGHT: {
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(scheduleId);
        if (pInfo == nullptr) {
            return false;
        }
        val = pInfo->mNum;
        break;
    }
    case nQuest::QUEST_TYPE_PAWN: {
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(scheduleId);
        if (pInfo == nullptr) {
            return false;
        }
        switch (pInfo->getType()) {
        case cPawnQuestManager::TYPE_BATTLE:
            val = pInfo->getEnemyNum();
            break;
        case cPawnQuestManager::TYPE_DELIVER:
            val = pInfo->getItemNum();
            break;
        }
        break;
    }
    }
    return true;
}

__attribute__((weak)) void sQuestManagerExt::move() {
    DDON_STUB("sQuestManagerExt::move")
    /* stub */
}

bool sQuestManagerExt::isOrderQuest(nQuest::SCHEDULE_ID ScheduleId) const {
    cQuestTask* pTask = this->getQuestTask(ScheduleId);
    return pTask != nullptr ? pTask->isOrder() : false;
}

bool sQuestManagerExt::isOrderQuest(nQuest::QUEST_ID QuestId) const {
    cQuestTask* pTask = getQuestTask(QuestId);
    if (pTask != nullptr) {
        return pTask->isOrder();
    } else {
        return false;
    }
}

bool sQuestManagerExt::isOrderMyMainQuest() const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 0) {
                break;
            }
        }
        p0_0 += 1;
    }
    const u32 questNum = static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager()->getQuestNum();
    bool b8_0;
    if (questNum == 0) {
        b8_0 = false;
    } else {
        unsigned int i2_3 = 0;
        MtObject* * p3_0;
        MtObject* v4_1;
        for (;;) {
            p3_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            for (;;) {
                v4_1 = *p3_0;
                if (v4_1 != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v4_1) + 8)) == 0) {
                        break;
                    }
                }
                p3_0 += 1;
            }
            cQuestTask* t0 = static_cast<sQuestManagerExt::cManagerInfo*>(v4_1)->getQuestManager()->getQuestTask(i2_3);
            if (t0 != nullptr) {
                if (t0->isMyOrder()) {
                    b8_0 = true;
                    return b8_0;
                }
            }
            if ((i2_3 + 1u) < questNum) {
                i2_3 += 1u;
            } else {
                break;
            }
        }
        b8_0 = false;
    }
    return b8_0;
}

bool sQuestManagerExt::isMyOrderQuest(nQuest::SCHEDULE_ID ScheduleId) const {
    cQuestTask* pTask = this->getQuestTask(ScheduleId);
    return pTask != nullptr ? pTask->isMyOrder() : false;
}

bool sQuestManagerExt::isOrderPawnQuest() const {
    MtObject* * p0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 10) {
                break;
            }
        }
        p0_0 += 1;
    }
    cQuestTask* t0 = static_cast<sQuestManagerExt::cManagerInfo*>(v1_1)->getQuestManager()->getQuestTask(0u);
    if (t0 != nullptr) {
        bool t1 = t0->isOrder();
        return t1;
    } else {
        return false;
    }
}

bool sQuestManagerExt::isDiscoverdQuest(nQuest::SCHEDULE_ID ScheduleId) const {
    cQuestTask* pTask = this->getQuestTask(ScheduleId);
    return pTask != nullptr ? pTask->isDiscovery() : false;
}

bool sQuestManagerExt::isDiscoverdQuest(nQuest::QUEST_ID questId) const {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask != nullptr) {
        return pTask->isDiscovery();
    } else {
        return false;
    }
}

bool sQuestManagerExt::isEnableDeliveryLightQuest() const {
    cNetGameServer* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    u32 leaderMemIdx = t1->getLeaderMemberIndex();
    cPartyMemberInfo* pInfo = t1->getPartyMemberInfo(leaderMemIdx);
    if (pInfo == nullptr) {
        return false;
    }
    if (t1->isPartyMemberSessionLost(leaderMemIdx)) {
        return false;
    }
    return true;
}

u32 sQuestManagerExt::getOnlyOneQuestTalkScheduleId(u32 NpcId) const {
    u32 talkQuestScheduleId = 0;
    for (u32 i = 0; i < nQuest::QUEST_TYPE_MANAGER_NUM; ++i) {
        cQuestManagerBase* pMgr = getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pMgr == nullptr) {
            continue;
        }
        const u32 questNum = pMgr->getQuestNum();
        for (u32 j = 0; j < questNum; ++j) {
            cQuestTask* pTask = pMgr->getQuestTask(j);
            if (pTask == nullptr || pTask->isDelete()) {
                continue;
            }
            if (!pTask->isValid()) {
                continue;
            }
            if (pTask->progresses()) {
                continue;
            }
            nQuest::cTalkData* pTalkData = pTask->getTalkData(NpcId);
            if (pTalkData == nullptr) {
                continue;
            }
            if (pTask->getQuestType() == nQuest::QUEST_TYPE_SET) {
                if (!sQuestManagerExt::getInstance()->isEnableSetQuest()) {
                    continue;
                }
            }
            if (talkQuestScheduleId != 0) {
                return 0;
            }
            talkQuestScheduleId = pTask->getScheduleId();
        }
    }
    return talkQuestScheduleId;
}

u32 sQuestManagerExt::getOnlyOneQuestTalkScheduleId(u32 NpcId, nQuest::QUEST_ID QuestId, bool IsChkQuestId) const {
    if (IsChkQuestId) {
        cQuestTask* pTask = getQuestTask(QuestId);
        if (pTask != nullptr) {
            if (!pTask->isDelete()) {
                if (!pTask->progresses()) {
                    nQuest::cTalkData* pTalkData = pTask->getTalkData(NpcId);
                    if (pTalkData != nullptr) {
                        return pTask->getScheduleIdU32();
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return getOnlyOneQuestTalkScheduleId(NpcId);
    }
}

__attribute__((weak)) bool sQuestManagerExt::isHaveEnableQuestTalk(nQuest::QUEST_TYPE questType, u32 npcId, u32 questId, bool IsChkQuestId) const {
    DDON_STUB("sQuestManagerExt::isHaveEnableQuestTalk")
    return {};
}

bool sQuestManagerExt::hasQuestTalk(u32 npcId) const {
    return getHaveQuestTalkScheduleId(npcId) != nQuest::INVALID_SCHEDULE_ID;
}

u32 sQuestManagerExt::getHaveQuestTalkNum(nQuest::QUEST_TYPE questType, u32 npcId) const {
    cQuestManagerBase* pMgr = getQuestManager(questType);
    if (pMgr == nullptr) {
        return 0;
    }
    u32 talkNum = 0;
    const u32 questNum = pMgr->getQuestNum();
    for (u32 i = 0; i < questNum; ++i) {
        cQuestTask* pTask = pMgr->getQuestTask(i);
        if (pTask == nullptr || pTask->isDelete()) {
            continue;
        }
        if (!pTask->isValid()) {
            continue;
        }
        if (pTask->progresses()) {
            continue;
        }
        nQuest::cTalkData* pTalkData = pTask->getTalkData(npcId);
        if (pTalkData != nullptr) {
            ++talkNum;
        }
    }
    return talkNum;
}

nQuest::SCHEDULE_ID sQuestManagerExt::getHaveQuestTalkScheduleId(u32 npcId) const {
    for (u32 i = 0; i < 12; i++) {
        nQuest::SCHEDULE_ID scheduleId = getHaveQuestTalkScheduleId(static_cast<nQuest::QUEST_TYPE>(i), npcId);
        if (!(scheduleId == nQuest::INVALID_SCHEDULE_ID)) {
            return scheduleId;
        }
    }
    return nQuest::INVALID_SCHEDULE_ID;
}

nQuest::SCHEDULE_ID sQuestManagerExt::getHaveQuestTalkScheduleId(nQuest::QUEST_TYPE questType, u32 npcId) const {
    cQuestManagerBase* pMgr = getQuestManager(questType);
    if (pMgr == nullptr) {
        return nQuest::INVALID_SCHEDULE_ID;
    }
    const u32 questNum = pMgr->getQuestNum();
    for (u32 i = 0; i < questNum; i++) {
        cQuestTask* pTask = pMgr->getQuestTask(i);
        if (pTask == nullptr || pTask->isDelete()) {
            continue;
        }
        if (!pTask->isValid()) {
            continue;
        }
        if (pTask->progresses()) {
            continue;
        }
        nQuest::cTalkData* pTalkData = pTask->getTalkData(npcId);
        if (pTalkData != nullptr) {
            return pTask->getScheduleId();
        }
    }
    return nQuest::INVALID_SCHEDULE_ID;
}

__attribute__((weak)) nQuest::SCHEDULE_ID sQuestManagerExt::getHaveQuestTalkConnectMarkerScheduleId(u32 npcId, nQuest::QUEST_ID npcQuestId, bool isDispElseQuestTalk) const {
    DDON_STUB("sQuestManagerExt::getHaveQuestTalkConnectMarkerScheduleId")
    __builtin_unreachable();
}

__attribute__((weak)) void sQuestManagerExt::addQuestTalk(nQuest::QUEST_TYPE questType, u32 npcId, nQuest::QUEST_ID questId, MtObject* pClass, void(MtObject::*pCallback)(const cQuestTask*, const nQuest::cTalkData*)) {
    DDON_STUB("sQuestManagerExt::addQuestTalk")
    /* stub */
}

bool sQuestManagerExt::buysHint(nQuest::SCHEDULE_ID scheduleId) {
    cQuestTask* pTask = getQuestTask(scheduleId);
    if (pTask == nullptr) {
        return false;
    }
    return pTask->hasHint();
}

nQuest::QUEST_TYPE sQuestManagerExt::getQuestType(nQuest::QUEST_ID questId) const {
    if (questId == nQuest::INVALID_QUEST_ID) {
        return nQuest::QUEST_TYPE_MANAGER_NUM;
    }
    switch (questId.toU32() / 10000000) {
    case 0:
        return nQuest::QUEST_TYPE_MAIN;
    case 2:
        return nQuest::QUEST_TYPE_SET;
    case 3:
    case 4:
        return nQuest::QUEST_TYPE_LIGHT;
    case 5:
        return nQuest::QUEST_TYPE_END_CONTENTS;
    case 6:
        return nQuest::QUEST_TYPE_TUTORIAL;
    case 7:
        return nQuest::QUEST_TYPE_WORLD_SETTING;
    case 8:
        return nQuest::QUEST_TYPE_PAWN;
    case 9:
        switch ((questId.toU32() - 90000000) / 100) {
        case 1:
            return nQuest::QUEST_TYPE_CYCLE_01;
        case 2:
            return nQuest::QUEST_TYPE_CYCLE_01;
        case 4:
            return nQuest::QUEST_TYPE_CYCLE_04;
        case 201:
            return nQuest::QUEST_TYPE_CYCLE_01;
        case 202:
            return nQuest::QUEST_TYPE_CYCLE_04;
        case 203:
            return nQuest::QUEST_TYPE_CYCLE_01;
        case 204:
            return nQuest::QUEST_TYPE_CYCLE_04;
        }
        break;
    }
    return nQuest::QUEST_TYPE_MANAGER_NUM;
}

nQuest::QUEST_TYPE sQuestManagerExt::getQuestType(nQuest::SCHEDULE_ID ScheduleId) const {
    cQuestTask* pTask = getQuestTask(ScheduleId);
    if (pTask != nullptr) {
        return pTask->getQuestType();
    }
    return getQuestType(getQuestId(ScheduleId));
}

void sQuestManagerExt::getWaypointGoto(u32 npcId, s32& waypoint0, s32& waypoint1, s32& waypoint2) const {
    if (mWaypointNpc != npcId) {
        waypoint0 = -1;
        waypoint1 = -1;
        waypoint2 = -1;
    }
    waypoint0 = mWaypointGotoPointNo0;
    waypoint1 = mWaypointGotoPointNo1;
    waypoint2 = mWaypointGotoPointNo2;
}

void sQuestManagerExt::setWaypointGoto(u32 npcId, s32 gotoPointNo0, s32 gotoPointNo1, s32 gotoPointNo2) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mWaypointNpc = npcId;
    mWaypointGotoPointNo0 = gotoPointNo0 | ((static_cast<unsigned int>(gotoPointNo0) <= 0) ? (-1) : 0);
    mWaypointGotoPointNo1 = gotoPointNo1 | ((static_cast<unsigned int>(gotoPointNo1) <= 0) ? (-1) : 0);
    mWaypointGotoPointNo2 = gotoPointNo2 | ((static_cast<unsigned int>(gotoPointNo2) <= 0) ? (-1) : 0);
    mIsUpdateWaypoint = true;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sQuestManagerExt::isUpdateWaypoint() const {
    return mIsUpdateWaypoint;
}

bool sQuestManagerExt::getSetQuestList() {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    bool b3_3;
    if (pPl != nullptr) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            MtVector3 pos;
            pos.x = pPl->mPos.x;
            pos.y = pPl->mPos.y;
            pos.z = pPl->mPos.z;
            const u32 newAreaId = sGame::getInstance()->getArea(&pos);
            if (newAreaId != 0) {
                if (mNowSetQuestDistId == newAreaId) {
                    b3_3 = false;
                } else {
                    mNowSetQuestDistId = newAreaId;
                    u32 v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
                    uPlayer* v2_3;
                    cQuestManagerBase* v2_5;
                    if (v0_1 == 0) {
                        v2_3 = pPl;
                        v2_5 = nullptr;
                    } else {
                        MtObject* * v0_2 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
                        for (unsigned int i0_4 = 0;;) {
                            MtObject* v1_0 = v0_2[i0_4];
                            if (v1_0 != nullptr) {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_0) + 8)) == 1) {
                                    v2_3 = static_cast<uPlayer*>(v1_0);
                                    v2_5 = static_cast<sQuestManagerExt::cManagerInfo*>(v1_0)->getQuestManager();
                                    break;
                                }
                            }
                            if ((i0_4 + 1u) < v0_1) {
                                i0_4 = i0_4 + 1u;
                            } else {
                                v2_3 = static_cast<uPlayer*>(v1_0);
                                v2_5 = nullptr;
                                break;
                            }
                        }
                    }
                    static_cast<cSetQuestManager*>(v2_5)->cSetQuestManager::getQuestList(newAreaId);
                    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetAreaBonusList::DTI);
                    if (pReq != nullptr) {
                        pReq->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::sQuestManagerExt::callbackGetAreaBonusList));
                    }
                    b3_3 = true;
                }
            } else {
                b3_3 = false;
            }
        } else {
            b3_3 = false;
        }
    } else {
        b3_3 = false;
    }
    return b3_3;
}

void sQuestManagerExt::forceGetSetQuestList() {
    u32 v0_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
    cQuestManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 1) {
                    v2_4 = static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    static_cast<cSetQuestManager*>(v2_4)->cSetQuestManager::getQuestList(mNowSetQuestDistId);
    cQuestSvRequest* t0 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetAreaBonusList::DTI);
    if (t0 != nullptr) {
        t0->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::sQuestManagerExt::callbackGetAreaBonusList));
    }
}

const nQuest::cGUINewspaperSetQuestInfoList& sQuestManagerExt::getSetQuestInfoListRef() const {
    return mSetQuestInfoList;
}

const nQuest::GUINewspaperRecommededQuestInfoArray& sQuestManagerExt::getRecommededQuestInfoListRef() const {
    return mRecommendedQuestInfoList;
}

u32 sQuestManagerExt::getQuestSeq(nQuest::QUEST_ID questId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_1 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 4) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    u32 t0 = static_cast<cQuestResourceManager*>(v2_4)->getQuestSequence(questId);
    return t0;
}

cQuestTask* sQuestManagerExt::addHelperTask(const CQuestOrderList* pOrder) {
    if (pOrder == nullptr) {
        return nullptr;
    }
    nQuest::QUEST_TYPE questType = getQuestType(nQuest::QUEST_ID(pOrder->m_unQuestId));
    cQuestManagerBase* pMgr = getQuestManager(questType);
    if (pMgr == nullptr) {
        return nullptr;
    }
    cQuestTask* pTask = nullptr;
    pMgr->registHelperTask(*pOrder, &pTask);
    return pTask;
}

cQuestTask* sQuestManagerExt::addHelperTask(const CMainQuestList* pOrder) {
    if (pOrder == nullptr) {
        return nullptr;
    }
    nQuest::QUEST_TYPE questType = getQuestType(nQuest::QUEST_ID(pOrder->m_Param.m_unQuestId));
    if (questType != nQuest::QUEST_TYPE_MAIN) {
        return nullptr;
    }
    cQuestTask* pTask = nullptr;
    static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->registHelperTask(*pOrder, &pTask);
    return pTask;
}

MT_CTSTR sQuestManagerExt::getOrderConditionText(u32 ConditionType) {
    return this->getQuestResourceMgr()->getOrderCondition(ConditionType);
}

void sQuestManagerExt::requestRepairMyQuestInfo() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        return;
    }
    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetPartyQuestProgressInfo::DTI);
    if (pReq == nullptr) {
        return;
    }
    pReq->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::sQuestManagerExt::callbackRepairMyQuestInfo));
}

void sQuestManagerExt::setTutorialInvincible(uCharacter* pCharacter) {
    if (pCharacter == nullptr || sGame::getInstance()->getStageNo() != 0x226) {
        return;
    }
    
    auto* t1 = static_cast<uDDOModel*>(pCharacter);
    if (t1->getLayoutId().mGroup == 0 || t1->getLayoutId().mGroup == 1) {
        // workaround
        if ((reinterpret_cast<const u8*>(sFlag::getInstance())[0x14] & 0x8) != 0) {
            t1->addInvType(static_cast<nObjCollision::UNIT_INV_TYPE>(0xb));
        } else {
            t1->removeInvType(static_cast<nObjCollision::UNIT_INV_TYPE>(0xb));
        }
    }
}

void sQuestManagerExt::endDistributionQuestCancel() {
    if (mIsReqEndDistQuestCancel) {
        return;
    }
    bool hasEndDistributionQuest = false;
    for (u32 i = 0; i < 12; i++) {
        cQuestManagerBase* pMgr = getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pMgr == nullptr) {
            continue;
        }
        if (!pMgr->hasEndDistributionQuest()) {
            continue;
        }
        pMgr->cancelQuestNotOrderEndDistribution();
        hasEndDistributionQuest = true;
    }
    if (!hasEndDistributionQuest) {
        return;
    }
    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqEndDistributionQuestCancel::DTI);
    if (pReq != nullptr) {
        pReq->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&sQuestManagerExt::callbackEndDistributionQuestCancel));
    }
    mIsReqEndDistQuestCancel = true;
}

void sQuestManagerExt::resetMainQstSyncInfo() {
    u32 v0_0 = mManagerInfo.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mManagerInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                    cMainQuestManager* pMgr = static_cast<cMainQuestManager*>(static_cast<sQuestManagerExt::cManagerInfo*>(v0_1[i0_2])->getQuestManager());
                    if (pMgr != nullptr) {
                        pMgr->mSyncDataMgr.reset();
                        pMgr->mSyncDataMgr.clear(false);
                    }
                    return;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
}

bool sQuestManagerExt::isMainQstSyncFlag(nQuest::SCHEDULE_ID ScheduleId) {
    cMainQuestManager* pMgr = static_cast<cMainQuestManager*>(getQuestManager(nQuest::QUEST_TYPE_MAIN));
    if (pMgr == nullptr) {
        return false;
    }
    if (!pMgr->checkSyncData(ScheduleId.toU32(), 0, 0)) {
        return false;
    }
    return pMgr->isSyncFlag();
}

__attribute__((weak)) void sQuestManagerExt::reqQuestOrder(nQuest::SCHEDULE_ID ScheduleId) {
    DDON_STUB("sQuestManagerExt::reqQuestOrder")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::cancelReqQuestOrder(nQuest::SCHEDULE_ID ScheduleId) {
    DDON_STUB("sQuestManagerExt::cancelReqQuestOrder")
    /* stub */
}

bool sQuestManagerExt::isQuestOrderProgress(nQuest::SCHEDULE_ID ScheduleId) {
    if (getQuestType(ScheduleId) != nQuest::QUEST_TYPE_MAIN) {
        return true;
    }
    if (getEnableOrder(ScheduleId, true) != nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE) {
        return false;
    }
    return isMainQstSyncFlag(ScheduleId);
}

__attribute__((weak)) bool sQuestManagerExt::isAutoPartyProgress(nQuest::SCHEDULE_ID ScheduleId) {
    DDON_STUB("sQuestManagerExt::isAutoPartyProgress")
    return {};
}

void sQuestManagerExt::callbackInstanceAreaReset() {
    mClearedQuestInfo.deleteAll(true);
    endDistributionQuestCancel();
    static_cast<cSetQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_SET))->getQuestList(mNowSetQuestDistId);
    cQuestSvRequest* t0 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetAreaBonusList::DTI);
    if (t0 != nullptr) {
        t0->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&sQuestManagerExt::callbackGetAreaBonusList));
    }
    getAreaReleaseMgr()->callbackInstanceAreaReset();
    setResetInstanceArea();
    const u32 managerNum = mManagerInfo.length();
    for (u32 i = 0; i < managerNum; ++i) {
        cManagerInfo* pInfo = mManagerInfo[i];
        if (pInfo != nullptr) {
            cQuestManagerBase* pMgr = pInfo->getQuestManager();
            if (pMgr != nullptr) {
                const u32 questNum = pMgr->getQuestNum();
                for (u32 j = 0; j < questNum; ++j) {
                    cQuestTask* pTask = pMgr->getQuestTask(j);
                    if (pTask != nullptr) {
                        pTask->createTargetEnemyInfo();
                    }
                }
            }
        }
    }
}

void sQuestManagerExt::reqSendLeaderQuestOrderConditionInfo() {
    mReqSendLeaderQuestOrderConditionInfo = true;
}

void sQuestManagerExt::sendLeaderQuestOrderConditionInfo() {
    mReqSendLeaderQuestOrderConditionInfo = false;
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        return;
    }
    const bool isMultiPlay = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(true) > 1;
    if (!isMultiPlay) {
        return;
    }
    cQuestSvReqSendLeaderQuestOrderConditionInfo* pOrderConditionInfo =
        static_cast<cQuestSvReqSendLeaderQuestOrderConditionInfo*>(cQuestSvRequestManager::pushRequest(cQuestSvReqSendLeaderQuestOrderConditionInfo::DTI));
    if (pOrderConditionInfo == nullptr) {
        return;
    }
    pOrderConditionInfo->setFromClass(this);
    nQuest::QUEST_TYPE notifyList[] = {
        nQuest::QUEST_TYPE_MAIN,
        nQuest::QUEST_TYPE_SET,
        nQuest::QUEST_TYPE_CYCLE_01,
        nQuest::QUEST_TYPE_CYCLE_04,
        nQuest::QUEST_TYPE_END_CONTENTS,
        nQuest::QUEST_TYPE_WORLD_SETTING,
    };
    const u32 notifyListNum = sizeof(notifyList) / sizeof(notifyList[0]);
    for (u32 i = 0; i < notifyListNum; ++i) {
        cQuestManagerBase* pMgr = getQuestManager(notifyList[i]);
        if (pMgr == nullptr) {
            continue;
        }
        const u32 questNum = pMgr->getQuestNum();
        for (u32 j = 0; j < questNum; ++j) {
            cQuestTask* pTask = pMgr->getQuestTask(j);
            if (pTask == nullptr) {
                continue;
            }
            CDataOrderConditionInfo* pInfo = new (16u) CDataOrderConditionInfo(pTask->getScheduleIdU32(), pTask->getEnableOrderList() == nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE);
            if (pInfo == nullptr) {
                continue;
            }
            pOrderConditionInfo->getOrderConditionInfoList().add(pInfo);
        }
    }
}

void sQuestManagerExt::resetLeaderQuestOrderConditionInfo() {
    nQuest::QUEST_TYPE notifyList[] = {
        nQuest::QUEST_TYPE_MAIN,
        nQuest::QUEST_TYPE_SET,
        nQuest::QUEST_TYPE_CYCLE_01,
        nQuest::QUEST_TYPE_CYCLE_04,
        nQuest::QUEST_TYPE_END_CONTENTS,
        nQuest::QUEST_TYPE_WORLD_SETTING,
    };
    const u32 notifyListNum = sizeof(notifyList) / sizeof(notifyList[0]);
    for (u32 i = 0; i < notifyListNum; ++i) {
        cQuestManagerBase* pMgr = getQuestManager(notifyList[i]);
        if (pMgr == nullptr) {
            continue;
        }
        const u32 questNum = pMgr->getQuestNum();
        for (u32 j = 0; j < questNum; ++j) {
            cQuestTask* pTask = pMgr->getQuestTask(j);
            if (pTask == nullptr) {
                continue;
            }
            pTask->resetCanProgressLeader();
        }
    }
}

__attribute__((weak)) void sQuestManagerExt::sendLeaderWaitOrderQuestList() {
    DDON_STUB("sQuestManagerExt::sendLeaderWaitOrderQuestList")
    /* stub */
}

void sQuestManagerExt::callbackCycleContentsPlayStart() {
    mIsContentsTimerTimeup = false;
}

bool sQuestManagerExt::hasCycleContentsPlayEndNotice() const {
    return mHasCycleContentsPlayEndNotice;
}

void sQuestManagerExt::reqCycleContentsPlayEnd() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        return;
    }
    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqCycleContentsPlayEnd::DTI);
    if (pReq == nullptr) {
        return;
    }
    pReq->setFromClass(static_cast<MtObject*>(this));
}

void sQuestManagerExt::resetHasCycleContentsPlayEndNotice() {
    mHasCycleContentsPlayEndNotice = false;
}

bool sQuestManagerExt::isEnableOrderMainQuest() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowPartyReq()) {
        return false;
    } else {
        nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyInviteJoinMemberPacket();
        return t0->m_MemberMinimum.mLength == 0;
    }
}

bool sQuestManagerExt::isEnableProgressSoloQuest() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowPartyReq()) {
        return false;
    } else {
        nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyInviteJoinMemberPacket();
        return t0->m_MemberMinimum.mLength == 0;
    }
}

void sQuestManagerExt::resetLoginInfo() {
    unsigned int i0_8 = 0;
    unsigned int i1_2;
    unsigned int i2_3;
    for (;;) {
        u32 v1_0 = sQuestManagerExt::getInstance()->mManagerInfo.mLength;
        if (v1_0 != 0) {
            MtObject* * v1_1 = sQuestManagerExt::getInstance()->mManagerInfo.mpArray;
            i1_2 = 0;
            for (;;) {
                if (v1_1[i1_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1[i1_2]) + 8)) == i0_8) {
                        cQuestManagerBase* v2_11 = static_cast<sQuestManagerExt::cManagerInfo*>(v1_1[i1_2])->getQuestManager();
                        if (v2_11 != nullptr) {
                            u32 v2_10 = v2_11->getQuestNum();
                            if (v2_10 != 0) {
                                i2_3 = 0;
                                for (;;) {
                                    cQuestTask* t0 = v2_11->getQuestTask(i2_3);
                                    if (t0 != nullptr) {
                                        t0->resetLoginInfo();
                                    }
                                    if (v2_10 != (i2_3 + 1u)) {
                                        i2_3 += 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
                if ((i1_2 + 1u) < v1_0) {
                    i1_2 = i1_2 + 1u;
                } else {
                    break;
                }
            }
        }
        if ((i0_8 + 1u) != 12) {
            i0_8 += 1u;
        } else {
            break;
        }
    }
}

bool sQuestManagerExt::isForceInBattleState() {
    if (!sFlag::getInstance()->chkFlag_SystemFix(2)) {
        return false;
    }
    if (sEventManager::getInstance()->mRno0 == 0) {
        return true;
    }
    return false;
}

void sQuestManagerExt::resetEndContentsInfo() {
    mEndContentsInfo.mQuestId.mQuestId = nQuest::INVALID_QUEST_ID.mQuestId;
    mEndContentsInfo.mIsClear = false;
    mEndContentsInfo.mPlayTimeMillSec = 0;
}

void sQuestManagerExt::callbackQuestProgress(void* pPacket) {
    nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE*>(pPacket);
    if (pNoticePacket != nullptr) {
        cQuestTask* pTask = this->getQuestTask(nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId()));
        if (pTask != nullptr) {
            const u32 processNum = pNoticePacket->QuestProcessStateList().length();
            for (s32 i = 0; i < processNum; i++) {
                pTask->addProcessState(static_cast<CDataQuestProcessState*>(pNoticePacket->QuestProcessStateList()[i]));
            }
        }
    }
}

void sQuestManagerExt::callbackGetSetQuestList(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE*>(pPacket);
    static_cast<cSetQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_SET))->registTask(pNoticePacket->DistributeId(), pNoticePacket->SetQuestList());
    static_cast<cSetQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_SET))->callbackGetSetQuestList(pNoticePacket->SelectCharacterId(), pNoticePacket->DistributeId());
}

void sQuestManagerExt::callbackQuestTimer(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE*>(pPacket);
    cQuestTask* pTask = getQuestTask(nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId()));
    if (pTask == nullptr) {
        return;
    }
    pTask->notifyQuestTimer(pNoticePacket->m_ucTimerNo);
}

__attribute__((weak)) void sQuestManagerExt::callbackQuestComplete(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackQuestComplete")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackQuestProgressWorkSave(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackQuestProgressWorkSave")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackCycleContentsPlayEnd(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackCycleContentsPlayEnd")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackPlayStartTimer(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackPlayStartTimer")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackPlayAddTimer(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackPlayAddTimer")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackPlayTimeup(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackPlayTimeup")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackEndDistributionQuestCancel(u32 errorCode) {
    DDON_STUB("sQuestManagerExt::callbackEndDistributionQuestCancel")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackLoadResourceListEndDistributionQuests(u32 arg, const nQuest::QuestIdArray& ids) {
    DDON_STUB("sQuestManagerExt::callbackLoadResourceListEndDistributionQuests")
    /* stub */
}

void sQuestManagerExt::callbackLeaderQuestProgress(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE*>(pPacket);
    cQuestTask* pTask = getQuestTask(nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId()));
    if (pTask == nullptr) {
        return;
    }
    if (!pTask->canProgress()) {
        return;
    }
    if (!nQuest::isPartyQuest(pTask->getQuestType())) {
        return;
    }
    pTask->leaderQuestProgress(pNoticePacket->m_usProcessNo, pNoticePacket->m_usBlockNo, pNoticePacket->RequestCharacterId());
}

void sQuestManagerExt::callbackGetMainQuestList(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE*>(pPacket);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        return;
    }
    const u32 questNum = pNoticePacket->m_MainQuestList.length();
    for (u32 i = 0; i < questNum; i++) {
        CMainQuestList* pNode = pNoticePacket->m_MainQuestList[i];
        if (pNode == nullptr) {
            continue;
        }
        cQuestTask* pTask = getQuestTask(nQuest::QUEST_ID(pNode->m_Param.m_unQuestId));
        if (pTask == nullptr) {
            pTask = addHelperTask(pNode);
            if (pTask == nullptr) {
                continue;
            }
        } else {
            if (!pTask->isHelper()) {
                pTask->setHelper(true);
            }
            pTask->setTaskParamForParty(pNode->m_Param, pNode->m_Param.m_QuestProcessStateList);
        }
        pTask->setLeaderQuest(true);
        pTask->updateState();
    }
}

void sQuestManagerExt::callbackStopTimer(void* pPacket) {
    if (pPacket != nullptr) {
        mpCycleContentsTimer->stopTimer();
    }
}

void sQuestManagerExt::callbackRestartTimer(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE*>(pPacket);
    mpCycleContentsTimer->restartTimer(pNoticePacket->PlayEndDateTime());
}

__attribute__((weak)) void sQuestManagerExt::callbackEndContentsPlayEnd(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackEndContentsPlayEnd")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackRepairMyQuestInfo(u32 errorCode) {
    DDON_STUB("sQuestManagerExt::callbackRepairMyQuestInfo")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackQuestCancel(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackQuestCancel")
    /* stub */
}

void sQuestManagerExt::callbackQuestOrder(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE*>(pPacket);
    getQuestPartyMgr()->addLeaderOrderedQuest(nQuest::QUEST_ID(pNoticePacket->QuestId()), nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId()), true);
}

void sQuestManagerExt::callbackQuestEnable(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE*>(pPacket);
    cQuestTask* pTask = getQuestTask(nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId()));
    if (pTask == nullptr) {
        return;
    }
    pTask->setIsDistEnable(pNoticePacket->m_bIsEnable);
}

__attribute__((weak)) void sQuestManagerExt::callbackCycleContentsEnable(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackCycleContentsEnable")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackJoinLobbyQuestInfo(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackJoinLobbyQuestInfo")
    /* stub */
}

void sQuestManagerExt::callbackRemainingTime30Sec() {
    sChat* t0 = sChat::getInstance();
    t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 166u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
}

void sQuestManagerExt::callbackRemainingTime60Sec() {
    sChat* t0 = sChat::getInstance();
    t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 165u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
}

void sQuestManagerExt::callbackEntryParty(cQuestEventArg* pArg) {
    u32 t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId();
    if (t0 == static_cast<cQuestEventArgEntryParty*>(pArg)->getCharacterId()) {
        return;
    }
    if (!static_cast<cQuestEventArgEntryParty*>(pArg)->isPawn()) {
        sendLeaderQuestOrderConditionInfo();
        sendLeaderWaitOrderQuestList();
    }
}

__attribute__((weak)) void sQuestManagerExt::callbackLeaveParty(cQuestEventArg* pArg) {
    DDON_STUB("sQuestManagerExt::callbackLeaveParty")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackSendLeaderQuestOrderConditionInfo(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackSendLeaderQuestOrderConditionInfo")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackSendLeaderWaitOrderQuestList(void* pPacket) {
    DDON_STUB("sQuestManagerExt::callbackSendLeaderWaitOrderQuestList")
    /* stub */
}

void sQuestManagerExt::callbackGetAreaBonusList(u32 errorCode) {
    if (errorCode != 0) {
        return;
    }
    for (u32 i = 0; i < 17; i++) {
        mAreaBonusList[i].mMaxRate = 100;
    }
    const u32 num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaBonusListPacket()->m_AreaBonusList.length();
    for (u32 i = 0; i < num; i++) {
        CDataAreaBonus* pAreaBonus = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaBonusListPacket()->m_AreaBonusList[i];
        if (pAreaBonus != nullptr) {
            for (u32 j = 0; j < 17; j++) {
                if (mAreaBonusList[j].mAreaId == pAreaBonus->m_unAreaId) {
                    u16 rate = pAreaBonus->m_usGoldRatio;
                    rate = pAreaBonus->m_usExpRatio >= rate ? pAreaBonus->m_usExpRatio : rate;
                    rate = rate < pAreaBonus->m_usRimRatio ? pAreaBonus->m_usRimRatio : rate;
                    rate = rate < pAreaBonus->m_usAreaPointRatio ? pAreaBonus->m_usAreaPointRatio : rate;
                    mAreaBonusList[j].mMaxRate = rate;
                }
            }
        }
    }
}

void sQuestManagerExt::callbackSetQuestUnreleasedArea(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE*>(pPacket);
    mWQUnreleasedAreaList.deleteAll(true);
    const u32 areaNum = pNoticePacket->m_AreaIdList.length();
    for (u32 i = 0; i < areaNum; i++) {
        const u32 areaId = pNoticePacket->m_AreaIdList[i]->m_unvalue;
        mWQUnreleasedAreaList.add(new (16) cUnreleasedArea(areaId));
    }
    pNoticePacket->m_AreaIdList.deleteAll(true);
}

void sQuestManagerExt::callbackReleaseSetQuestArea(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE*>(pPacket);
    const u32 areaNum = pNoticePacket->m_AreaIdList.length();
    for (u32 i = 0; i < areaNum; i++) {
        const u32 areaId = pNoticePacket->m_AreaIdList[i]->m_unvalue;
        const u32 cacheNum = mWQUnreleasedAreaList.length();
        for (u32 j = 0; j < cacheNum; j++) {
            cUnreleasedArea* pUnreleasedArea = mWQUnreleasedAreaList[j];
            const u32 cacheAreaId = pUnreleasedArea->mAreaId;
            if (cacheAreaId != areaId) {
                continue;
            }
            mWQUnreleasedAreaList.erase(pUnreleasedArea);
            delete pUnreleasedArea;
            break;
        }
    }
}

__attribute__((weak)) void sQuestManagerExt::setNewspaperQuestInfo(nQuest::cGUINewspaperSetQuestInfo* pInfo, CSetQuestInfoList* pSvInfo) {
    DDON_STUB("sQuestManagerExt::setNewspaperQuestInfo")
    /* stub */
}

bool sQuestManagerExt::isOrderUIDecide(nQuest::SCHEDULE_ID ScheduleId) const {
    if (mOrderUIScheduleId != ScheduleId) {
        return false;
    }
    return mIsOrderUIDecide;
}

bool sQuestManagerExt::setOrderUI(nQuest::SCHEDULE_ID scheduleId, u32 npcId) {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(scheduleId);
    if (pTask == nullptr) {
        return false;
    }
    if (pTask->progresses()) {
        return false;
    }
    nQuest::cTalkData* pTalkData = pTask->getTalkData(npcId);
    if (pTalkData == nullptr) {
        return false;
    }
    if (!pTalkData->mIsDispOrderUI) {
        return false;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->createQuestInfo(sGUIExt::NPC_QUEST_INFO_POS, &scheduleId);
    mIsOrderUIDecide = false;
    mOrderUIScheduleId = scheduleId;
    return true;
}

sQuestManagerExt::QUEST_UI_RESULT sQuestManagerExt::moveOrderUI() {
    u32 result = static_cast<sGUIExt*>(sGUI::getInstance())->getQuestInfoResult();
    if (result != 0) {
        if (result == 2) {
            static_cast<sGUIExt*>(sGUI::getInstance())->deleteQuestInfo();
            return RESULT_NO;
        } else {
            if (result == 1) {
                mIsOrderUIDecide = true;
                static_cast<sGUIExt*>(sGUI::getInstance())->deleteQuestInfo();
                return RESULT_YES;
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->deleteQuestInfo();
                return RESULT_NONE;
            }
        }
    } else {
        return RESULT_NONE;
    }
}

__attribute__((weak)) bool sQuestManagerExt::setDeliverUI(nQuest::SCHEDULE_ID scheduleId, uControl* pCtrl) {
    DDON_STUB("sQuestManagerExt::setDeliverUI")
    return {};
}

__attribute__((weak)) void sQuestManagerExt::callbackGetSetQuestInfoList() {
    DDON_STUB("sQuestManagerExt::callbackGetSetQuestInfoList")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackGetRecommendedQuestInfoList() {
    DDON_STUB("sQuestManagerExt::callbackGetRecommendedQuestInfoList")
    /* stub */
}

void sQuestManagerExt::callbackGetSetQuestOpenDateList() {
    mSetQuestOpenDateInfoList.deleteAll(true);
    const u32 openDateNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetSetQuestOpenDateListPacket()->m_SetQuestOpenDateList.length();
    for (u32 i = 0; i < openDateNum; i++) {
        CDataSetQuestOpenDate* pOpenDate = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetSetQuestOpenDateListPacket()->m_SetQuestOpenDateList[i];
        nQuest::cGUINewspaperSetQuestOpenDateInfo* pInfo = new (16u) nQuest::cGUINewspaperSetQuestOpenDateInfo;
        if (pInfo != nullptr) {
            mSetQuestOpenDateInfoList.add(pInfo);
            pInfo->mScheduleId = nQuest::SCHEDULE_ID(pOpenDate->m_SetQuestInfo.m_unQuestScheduleId);
            pInfo->mQuestId = nQuest::QUEST_ID(pOpenDate->m_SetQuestInfo.m_unQuestId);
            pInfo->mAreaId = pOpenDate->m_unAreaId;
            pInfo->mEndDistributionDate = pOpenDate->m_SetQuestInfo.m_ullEndDistributionDate;
            pInfo->mEndDistributionDate.getDay();
            pInfo->mBaseLevel = pOpenDate->m_SetQuestInfo.m_unBaseLevel;
            pInfo->mQuestThumbnailResourceId = pOpenDate->m_SetQuestInfo.m_unImageId != 0 ? pOpenDate->m_SetQuestInfo.m_unImageId : pInfo->mQuestId % 12 + 1;
            pInfo->mDiscoverBonusItemId = pOpenDate->m_SetQuestInfo.m_unDiscoverRewardItemId;
            pInfo->mDiscoverBonusGold = pOpenDate->m_SetQuestInfo.m_unDiscoverRewardBonusGold;
            pInfo->mDiscoverBonusRim = pOpenDate->m_SetQuestInfo.m_unDiscoverRewardBonusRim;
            pInfo->mDiscoverBonusExp = pOpenDate->m_SetQuestInfo.m_unDiscoverRewardBonusExp;
            pInfo->mOpenDate = pOpenDate->m_ullOpenDate;
            pInfo->mOpenDate.getDay();
            loadQuestResource(pInfo->mQuestId);
            pInfo->mSelectReward[1] = 8929;
            pInfo->mFixReward[0] = 8929;
            pInfo->mRandomRewardNum = 2;
        }
    }
}

__attribute__((weak)) void sQuestManagerExt::callbackGetCycleContentsNewsList() {
    DDON_STUB("sQuestManagerExt::callbackGetCycleContentsNewsList")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackGetRankingDataRank() {
    DDON_STUB("sQuestManagerExt::callbackGetRankingDataRank")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackGetCycleContentsRankingRewardList() {
    DDON_STUB("sQuestManagerExt::callbackGetCycleContentsRankingRewardList")
    /* stub */
}

__attribute__((weak)) void sQuestManagerExt::callbackGetCycleContentsBorderRewardList() {
    DDON_STUB("sQuestManagerExt::callbackGetCycleContentsBorderRewardList")
    /* stub */
}

void sQuestManagerExt::callbackGetQuestPartyBonusList() {
    mPartyBonusInfoList.deleteAll(true);
    mPartyBonusNextReloadTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestPartyBonusListPacket()->NextReloadTime();
    mPartyBonusNextReloadTime.getDay();
    MtTypedArray<CDataQuestPartyBonusInfo>& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestPartyBonusListPacket()->m_QuestPartyBonusInfoList;
    const u32 num = list.length();
    for (u32 i = 0; i < num; i++) {
        CDataQuestPartyBonusInfo* pInfo = list[i];
        if (pInfo != nullptr) {
            nQuest::cPartyBonusInfo* pGUIInfo = new (16u) nQuest::cPartyBonusInfo(nQuest::QUEST_ID(pInfo->m_unQuestId), nQuest::SCHEDULE_ID(pInfo->m_unQuestScheduleId), pInfo->m_usGoldRatio, pInfo->m_usExpRatio, pInfo->m_usRimRatio, pInfo->m_usAreaPointRatio, pInfo->m_unDorb, pInfo->m_bIsReceived);
            if (pGUIInfo != nullptr) {
                mPartyBonusInfoList.add(pGUIInfo);
            }
        }
    }
    mHasUpdatedPartyBonus = true;
}

void sQuestManagerExt::callbackGetRankingBoardListByScheduleId() {
    mCycleContentsRankingList.deleteAll(true);
    const MtTypedArray<CDataRankingData>& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingDataRankByQuestScheduleIdPacket()->m_RankingData;
    const u32 nodeNum = list.length();
    for (u32 i = 0; i < nodeNum; i++) {
        CDataRankingData* pRankingData = list[i];
        nQuest::cCycleContentsRankingInfo* pInfo = nQuest::cCycleContentsRankingInfo::newInstance(pRankingData->m_unRank, pRankingData->m_llScore,
            pRankingData->m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrFirstName,
            pRankingData->m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrLastName,
            pRankingData->m_CommunityCharacterBaseInfo.m_wstrClanName);
        if (pInfo != nullptr) {
            mCycleContentsRankingList.add(pInfo);
        }
    }
}

__attribute__((weak)) bool sQuestManagerExt::canRequestOrderWaitOrderQuest(const nQuest::SCHEDULE_ID& scheduleId) {
    DDON_STUB("sQuestManagerExt::canRequestOrderWaitOrderQuest")
    return {};
}

bool sQuestManagerExt::requestOrderWaitOrderQuest(const nQuest::SCHEDULE_ID& scheduleId) {
    if (!canRequestOrderWaitOrderQuest(scheduleId)) {
        return false;
    }
    cQuestTask* pTask = getQuestTask(scheduleId);
    if (pTask == nullptr) {
        return false;
    }
    pTask->orderWaitOrder();
    mReqOrderWaitOrderScheduleId = scheduleId;
    return true;
}

bool sQuestManagerExt::isWaitOrderQuest(const nQuest::SCHEDULE_ID& scheduleId) {
    for (u32 i = 0; i < 5; i++) {
        if (mWaitOrderScheduleId[i] != scheduleId) {
            continue;
        }
        return true;
    }
    return false;
}

bool sQuestManagerExt::isFinishedOrderWaitOrder() const {
    cQuestTask* pTask = this->getQuestTask(mReqOrderWaitOrderScheduleId);
    return pTask != nullptr ? pTask->isOrder() || pTask->isFinishedOrderWaitOrder() : false;
}

__attribute__((weak)) void sQuestManagerExt::addWaitOrder(nQuest::SCHEDULE_ID scheduleId) {
    DDON_STUB("sQuestManagerExt::addWaitOrder")
    /* stub */
}

void sQuestManagerExt::removeWaitOrder(nQuest::SCHEDULE_ID scheduleId) {
    u32 targetIdx = 5;
    for (u32 i = 0; i < 5; i++) {
        if (mWaitOrderScheduleId[i] != scheduleId) {
            continue;
        }
        targetIdx = i;
        break;
    }
    if (targetIdx == 5) {
        return;
    }
    for (u32 i = targetIdx; i < 4; i++) {
        mWaitOrderScheduleId[i] = mWaitOrderScheduleId[i + 1];
    }
    mWaitOrderScheduleId[4] = nQuest::INVALID_SCHEDULE_ID;
}

u32 sQuestManagerExt::getAreaReleaseByRankUp(u32 index) const {
    u32 v0_3 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_3;
    if (v0_3 == 0) {
        v3_3 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 9) {
                    v3_3 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    return static_cast<cAreaReleaseManager*>(v3_3)->getAreaReleaseByRankUp(index);
                }
            }
            if ((i0_2 + 1u) < v0_3) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_3 = nullptr;
    }
    return static_cast<cAreaReleaseManager*>(v3_3)->getAreaReleaseByRankUp(index);
}

void sQuestManagerExt::setAreaReleaseByRankUp(u32 data) {
    this->getAreaReleaseMgr()->setAreaReleaseByRankUp(static_cast<u16>(data));
}

u32 sQuestManagerExt::getAreaReleaseNumByRankUp() const {
    MtObject* * p0_0 = mFunctionInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 9) {
                break;
            }
        }
        p0_0 += 1;
    }
    return static_cast<cAreaReleaseManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(v1_1)->getFunctionManager())->getAreaReleaseNumByRankUp();
}

void sQuestManagerExt::setAreaRelease(u16 id) {
    this->getAreaReleaseMgr()->setAreaRelease(id);
}

void sQuestManagerExt::setAreaId(u32 areaId) {
    MtObject* * p0_0 = mFunctionInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 9) {
                break;
            }
        }
        p0_0 += 1;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(static_cast<sQuestManagerExt::cFunctionInfo*>(v1_1)->getFunctionManager()) + 8) = areaId;
}

u32 sQuestManagerExt::getAreaId() const {
    MtObject* * p0_0 = mFunctionInfo.mpArray;
    MtObject* v1_1;
    for (;;) {
        v1_1 = *p0_0;
        if (v1_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 8)) == 9) {
                break;
            }
        }
        p0_0 += 1;
    }
    return static_cast<cAreaReleaseManager*>(static_cast<sQuestManagerExt::cFunctionInfo*>(v1_1)->getFunctionManager())->getAreaId();
}

bool sQuestManagerExt::isAreaRelease(u16 id) {
    return this->getAreaReleaseMgr()->isAreaRelease(id);
}

u32 sQuestManagerExt::getAreaMasterRank(u32 areaNo) const {
    if ((areaNo - 1u) <= 16u) {
        return mAreaMasterRank[areaNo - 1u];
    } else {
        return 1;
    }
}

void sQuestManagerExt::setAreaMasterRank(u32 areaNo, u32 rank) {
    if ((areaNo - 1u) <= 16u) {
        mAreaMasterRank[areaNo - 1u] = static_cast<unsigned char>(rank);
    }
}

bool sQuestManagerExt::reqGetAreaReleaseInfo() {
    return this->getAreaReleaseMgr()->reqGetAreaReleaseInfo();
}

bool sQuestManagerExt::getAreaReleaseInfo() {
    return this->getAreaReleaseMgr()->getAreaReleaseInfo();
}

void sQuestManagerExt::resetAreaRelease() {
    this->getAreaReleaseMgr()->resetAreaRelease();
}

void sQuestManagerExt::resetAreaReleaseByRankUp() {
    this->getAreaReleaseMgr()->resetAreaReleaseByRankUp();
}

void sQuestManagerExt::resetReleaseInfoRequest() {
    this->getAreaReleaseMgr()->resetReleaseInfoRequest();
}

void sQuestManagerExt::disableReleaseInfoRequest() {
    this->getAreaReleaseMgr()->disableReleaseInfoRequest();
}

bool sQuestManagerExt::isEnableReleaseInfoSendMsg() {
    return this->getAreaReleaseMgr()->isEnableSendMsg();
}

void sQuestManagerExt::csLock() {
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sQuestManagerExt::csUnlock() {
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sQuestManagerExt::isLeaderReturn() const {
    // Approximate from the ELF
    bool t0 = cContextInterface::isSessionLost(sContextManager::getInstance()->getContextPartyLeader());
    return mIsLeaderLost && (mIsLeaderLost != t0);
}

void sQuestManagerExt::addLeaderOrderedQuest(nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, bool hasOrdered) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        if (nQuest::isPartyQuest(getQuestType(questId))) {
            getQuestPartyMgr()->addLeaderOrderedQuest(questId, scheduleId, hasOrdered);
        }
    }
}

bool sQuestManagerExt::isPartyBonusOrb() const {
    return getPartyBonusOrbNum() != 0;
}

const nQuest::cPartyBonusInfo* sQuestManagerExt::getQuestPartyBonusInfo(nQuest::SCHEDULE_ID scheduleId) const {
    u32 num = mPartyBonusInfoList.length();
    for (u32 i = 0; i < num; i++) {
        const nQuest::cPartyBonusInfo* pInfo = mPartyBonusInfoList[i];
        if (pInfo != nullptr && !(pInfo->getScheduleId() != scheduleId)) {
            return pInfo;
        }
    }
    return nullptr;
}

void sQuestManagerExt::recievePartyBonus(nQuest::SCHEDULE_ID scheduleId) {
    const u32 num = mPartyBonusInfoList.length();
    for (u32 i = 0; i < num; i++) {
        nQuest::cPartyBonusInfo* pInfo = mPartyBonusInfoList[i];
        if (pInfo == nullptr) {
            continue;
        }
        if (pInfo->getScheduleId() != scheduleId) {
            continue;
        }
        pInfo->receive();
        break;
    }
}

bool sQuestManagerExt::isFavoriteWarpPoint(u32 warpPointId) const {
    const u32 num = mFavoriteWarpPointList.mLength;
    if (num != 0) {
        MtObject* * v0_4 = mFavoriteWarpPointList.mpArray;
        for (u32 i = 0;;) {
            CDataFavoriteWarpPoint* pFav = static_cast<CDataFavoriteWarpPoint*>(v0_4[i]);
            if (pFav != nullptr) {
                if (pFav->m_ulWarpPointID == warpPointId) {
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

void sQuestManagerExt::callbackGetFavoriteWarpPointList(const MtTypedArray<CDataFavoriteWarpPoint>& list) {
    mFavoriteWarpPointList.deleteAll(true);
    const u32 num = list.length();
    for (u32 i = 0; i < num; ++i) {
        const CDataFavoriteWarpPoint* pSrc = list[i];
        if (pSrc != nullptr) {
            CDataFavoriteWarpPoint* pDest = new (16u) CDataFavoriteWarpPoint(pSrc->m_ulSlotNo, pSrc->m_ulWarpPointID, 0u);
            if (pDest != nullptr) {
                mFavoriteWarpPointList.add(pDest);
            }
        }
    }
}

void sQuestManagerExt::callbackRegisterFavoriteWarp(u32 slotNo, u32 warpPointId) {
    const u32 num = mFavoriteWarpPointList.length();
    for (u32 i = 0; i < num; i++) {
        CDataFavoriteWarpPoint* pFav = mFavoriteWarpPointList[i];
        if (pFav != nullptr && pFav->m_ulSlotNo == slotNo) {
            pFav->m_ulWarpPointID = warpPointId;
            return;
        }
    }
    CDataFavoriteWarpPoint* pFav = new (16) CDataFavoriteWarpPoint(slotNo, warpPointId, 0);
    if (pFav != nullptr) {
        mFavoriteWarpPointList.add(pFav);
    }
}

bool sQuestManagerExt::isJoinLeader() const {
    u32 v0_6 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId;
    bool b3_0;
    if (v0_6 == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        b3_0 = true;
    } else {
        sContextManager* v0_3 = sContextManager::getInstance();
        unsigned int v2_3;
        if (v0_6 == 0) {
            v2_3 = 0xFFFFFFFF;
        } else {
            u32 v0_5 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.size();
            if (v0_5 == 0) {
                v2_3 = 0xFFFFFFFF;
            } else {
                MtObject* * v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.getBuffer();
                for (unsigned int i0_2 = 0;;) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[static_cast<int>(i0_2)]) + 24)) == v0_6) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_4[static_cast<int>(i0_2)]) + 120)) <= 3) {
                            if (((12ul >> static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_4[static_cast<int>(i0_2)]) + 120)) & 15)) & 1ul) == 0) {
                                v2_3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[static_cast<int>(i0_2)]) + 116);
                                break;
                            }
                        } else {
                            v2_3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[static_cast<int>(i0_2)]) + 116);
                            break;
                        }
                    }
                    if ((i0_2 + 1u) < v0_5) {
                        i0_2 += 1u;
                    } else {
                        v2_3 = 0xFFFFFFFF;
                        break;
                    }
                }
            }
        }
        cContextInstHm* t0 = v0_3->getContextPartyPlayerFromMemberIndex(static_cast<s32>(v2_3));
        if (t0 != nullptr) {
            return (t0->mIsValid & 11) == 11;
        } else {
            b3_0 = false;
        }
    }
    return b3_0;
}

bool sQuestManagerExt::addSystemLog(MT_CTSTR message, nQuest::QUEST_ID quest_id, MT_CTSTR analizeMsg0, MT_CTSTR analizeMsg1, bool withAnnounce, u32 filter, bool isWarning) {
    if (getQuestType(quest_id) == nQuest::QUEST_TYPE_WORLD_SETTING) {
        return false;
    }
    if (!nQuest::isContents(getQuestType(quest_id))) {
        if (sGame::getInstance()->isParty()) {
            cSystemLogNode* pLog = new (16u) cSystemLogNode(message, quest_id, analizeMsg0, analizeMsg1, withAnnounce, filter, isWarning);
            if (pLog != nullptr) {
                mSystemLogQueue.add(pLog);
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) void sQuestManagerExt::dispHelperSystemLog() {
    DDON_STUB("sQuestManagerExt::dispHelperSystemLog")
    /* stub */
}

bool sQuestManagerExt::isAreaBonus(u32 areaId) const {
    for (u32 i = 0; i <= 16u; i = i + 1u) {
        if (mAreaBonusList[i].mAreaId == areaId) {
            if (mAreaBonusList[i].mMaxRate != 100) {
                return true;
            }
        }
    }
    return false;
}

u32 sQuestManagerExt::getAreaBonusRate(u32 areaId) const {
    u32 i = 0;
    do {
        if (mAreaBonusList[i].mAreaId == areaId) {
            return mAreaBonusList[i].mMaxRate;
        }
        i += 1u;
    } while (i <= 16u);
    return 100;
}

__attribute__((weak)) void sQuestManagerExt::setBarricade(nQuest::SCHEDULE_ID scheduleId, s32 stageNo, s32 startPos, s32 sceHitNo, s32 inSceHitNo) {
    DDON_STUB("sQuestManagerExt::setBarricade")
    /* stub */
}

void sQuestManagerExt::resetBarricade(nQuest::SCHEDULE_ID scheduleId) {
    if (scheduleId != mBarricadeScheduleId) {
        return;
    }
    mBarricadeScheduleId = nQuest::INVALID_SCHEDULE_ID;
    mBarricadeStageNo = -1;
    mBarricadeStartPos = -1;
    mBarricadeSceHitNo = -1;
    mBarricadeInSceHitNo = -1;
    sFlag::getInstance()->setFlagOff_SystemFix(2);
}

__attribute__((weak)) void sQuestManagerExt::updateBarricade() {
    DDON_STUB("sQuestManagerExt::updateBarricade")
    /* stub */
}

bool sQuestManagerExt::isEnableStageJump() {
    if (!sFlag::getInstance()->chkFlag_SystemFix(2)) {
        return true;
    }
    if (isCycleContentsPlayNow() || static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow()) {
        return true;
    }
    return false;
}

cJobMasterCtrl* sQuestManagerExt::getJobMasterCtrlData(u32 JobId) const {
    return this->getQuestResourceMgr()->getJobMasterCtrlData(JobId);
}

bool sQuestManagerExt::isEnableContents(u32 chkContents) const {
    return this->mReleaseContents.check(chkContents);
}

bool sQuestManagerExt::isJoinPartyPawn_Create() {
    if (!isOrderQuest(nQuest::QUEST_ID(26))) {
        return false;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength == 0) {
        return false;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPawnMemberNum(true) > 0) {
        return false;
    }
    return sGame::getInstance()->getStageNo() == 201;
}

void sQuestManagerExt::addFuncChkData(u32 FunctionId, nQuest::SCHEDULE_ID ScheduleId, s32 Param) {
    cQstFunctionCheck* pData = new cQstFunctionCheck(FunctionId, ScheduleId, Param);
    if (pData != nullptr) {
        mFuncChkArray.add(pData);
    }
}

void sQuestManagerExt::deleteFuncChkData(nQuest::SCHEDULE_ID ScheduleId) {
    for (u32 i = 0; i < mFuncChkArray.length(); i++) {
        if (mFuncChkArray[i]->mScheduleId == ScheduleId) {
            mFuncChkArray.erase(i);
            break;
        }
    }
}

u32 sQuestManagerExt::getFuncChkScheduleId(u32 FunctionId) {
    for (u32 i = 0; i < mFuncChkArray.length(); ++i) {
        if (mFuncChkArray[i]->mFunctionId == FunctionId) {
            if (FunctionId == 21 && mFuncChkArray[i]->mParam != 0) {
                if (sGame::getInstance()->getArea(nullptr) != mFuncChkArray[i]->mParam) {
                    return 0;
                }
            }
            return mFuncChkArray[i]->mScheduleId;
        }
    }
    return 0;
}

bool sQuestManagerExt::isWQUnreleasedArea(u32 areaId) const {
    if (mWQUnreleasedAreaList.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mWQUnreleasedAreaList.mpArray[i]) + 8)) == areaId) {
                return true;
            }
            i += 1u;
        } while (i < mWQUnreleasedAreaList.mLength);
    }
    return false;
}

bool sQuestManagerExt::isWaitDivide() const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 12) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    return cQuestPhaseState::isDivideProcess(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    return cQuestPhaseState::isDivideProcess(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
}

bool sQuestManagerExt::isDivideSetup() const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 12) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    return cQuestPhaseState::isDivideSetup(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    return cQuestPhaseState::isDivideSetup(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
}

bool sQuestManagerExt::isFinishDivide() const {
    return mIsFinishDivide;
}

bool sQuestManagerExt::isSucceededDevide() const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 12) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    return cQuestPhaseState::isDivideSuccess(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    return cQuestPhaseState::isDivideSuccess(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
}

bool sQuestManagerExt::isWarpCharacter(u32 characterId) const {
    u32 v0_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 12) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_1[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    if (cQuestPhaseState::isWarpPlayer(static_cast<cQuestPhaseManager*>(v2_4)->getQuestPhaseState())) {
        u32 v3_0 = mFunctionInfo.mLength;
        cQuestFunctionManagerBase* v5_4;
        if (v3_0 == 0) {
            v5_4 = nullptr;
        } else {
            MtObject* * v3_1 = mFunctionInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 12) {
                        v5_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v3_1[i3_2])->getFunctionManager();
                        break;
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    v5_4 = nullptr;
                    break;
                }
            }
        }
        if (cQuestPhaseState::isDividePlayer(static_cast<cQuestPhaseManager*>(v5_4)->getQuestPhaseState(), characterId)) {
            return true;
        }
    }
    return isReturnCharacter(characterId);
}

bool sQuestManagerExt::isReturnCharacter(u32 characterId) const {
    u32 v0_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 12) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_1[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    if (cQuestPhaseState::isReturnPlayer(static_cast<cQuestPhaseManager*>(v2_4)->getQuestPhaseState())) {
        u32 v3_0 = mFunctionInfo.mLength;
        cQuestFunctionManagerBase* v5_4;
        if (v3_0 == 0) {
            v5_4 = nullptr;
        } else {
            MtObject* * v3_1 = mFunctionInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 12) {
                        v5_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v3_1[i3_2])->getFunctionManager();
                        break;
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    v5_4 = nullptr;
                    break;
                }
            }
        }
        if (cQuestPhaseState::isReturnPlayer(static_cast<cQuestPhaseManager*>(v5_4)->getQuestPhaseState(), characterId)) {
            return true;
        }
    }
    return false;
}

void sQuestManagerExt::getWarpPlayerStageNoStartPos(u32& stageNo, u32& startPos) const {
    stageNo = 0;
    startPos = 0;
    u32 v0_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v2_4;
    if (v0_0 == 0) {
        v2_4 = nullptr;
    } else {
        MtObject* * v0_1 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 12) {
                    v2_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_1[i0_2])->getFunctionManager();
                    break;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                v2_4 = nullptr;
                break;
            }
        }
    }
    if (cQuestPhaseState::isWarpPlayer(static_cast<cQuestPhaseManager*>(v2_4)->getQuestPhaseState())) {
        u32 v3_0 = mFunctionInfo.mLength;
        cQuestFunctionManagerBase* v5_4;
        if (v3_0 == 0) {
            v5_4 = nullptr;
        } else {
            MtObject* * v3_1 = mFunctionInfo.mpArray;
            for (unsigned int i3_2 = 0;;) {
                if (v3_1[i3_2] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_1[i3_2]) + 8)) == 12) {
                        v5_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v3_1[i3_2])->getFunctionManager();
                        break;
                    }
                }
                if ((i3_2 + 1u) < v3_0) {
                    i3_2 = i3_2 + 1u;
                } else {
                    v5_4 = nullptr;
                    break;
                }
            }
        }
        cQuestPhaseState::getWarpPlayerStageNoStartPos(static_cast<cQuestPhaseManager*>(v5_4)->getQuestPhaseState(), stageNo, startPos);
    }
    u32 v7_0 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v9_4;
    if (v7_0 == 0) {
        v9_4 = nullptr;
    } else {
        MtObject* * v7_1 = mFunctionInfo.mpArray;
        for (unsigned int i7_2 = 0;;) {
            if (v7_1[i7_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v7_1[i7_2]) + 8)) == 12) {
                    v9_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v7_1[i7_2])->getFunctionManager();
                    break;
                }
            }
            if ((i7_2 + 1u) < v7_0) {
                i7_2 = i7_2 + 1u;
            } else {
                v9_4 = nullptr;
                break;
            }
        }
    }
    if (cQuestPhaseState::isReturnPlayer(static_cast<cQuestPhaseManager*>(v9_4)->getQuestPhaseState())) {
        stageNo = static_cast<u32>(mBarricadeStageNo);
        startPos = static_cast<u32>(mBarricadeStartPos);
    }
}

bool sQuestManagerExt::hasRequestedWarpPlayer(u32 characterId) const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 12) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    return cQuestPhaseState::hasRequestedWarpPlayer(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState(), characterId);
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    return cQuestPhaseState::hasRequestedWarpPlayer(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState(), characterId);
}

void sQuestManagerExt::requestWarpPlayer(u32 characterId) {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 12) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    cQuestPhaseState::requestWarpPlayer(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState(), characterId);
                    return;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    cQuestPhaseState::requestWarpPlayer(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState(), characterId);
}

bool sQuestManagerExt::isExistDividePlayer() const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 12) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    return cQuestPhaseState::isExistDividePlayer(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    return cQuestPhaseState::isExistDividePlayer(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
}

bool sQuestManagerExt::isFinishedEnemyDivideAction() const {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 12) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    return cQuestPhaseState::isFinishedEnemyDivideAction(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    return cQuestPhaseState::isFinishedEnemyDivideAction(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
}

void sQuestManagerExt::finishEnemyDivideAction() {
    u32 v0_1 = mFunctionInfo.mLength;
    cQuestFunctionManagerBase* v3_4;
    if (v0_1 == 0) {
        v3_4 = nullptr;
    } else {
        MtObject* * v0_0 = mFunctionInfo.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_0[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0[i0_2]) + 8)) == 12) {
                    v3_4 = static_cast<sQuestManagerExt::cFunctionInfo*>(v0_0[i0_2])->getFunctionManager();
                    cQuestPhaseState::finishEnemyDivideAction(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
                    return;
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_4 = nullptr;
    }
    cQuestPhaseState::finishEnemyDivideAction(static_cast<cQuestPhaseManager*>(v3_4)->getQuestPhaseState());
}

__attribute__((noinline)) sQuestManagerExt::~sQuestManagerExt() {
    DDON_STUB("sQuestManagerExt::~sQuestManagerExt")
    /* stub */
}

sQuestManagerExt* sQuestManagerExt::mpInstance;

MtObject* sQuestManagerExt::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt;
}

const MtDTI& sQuestManagerExt::cKilledEnemy::getDTI() const {
    return sQuestManagerExt::cKilledEnemy::DTI;
}

sQuestManagerExt::cKilledEnemy::~cKilledEnemy() {
}

MtObject* sQuestManagerExt::cKilledEnemy::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt::cKilledEnemy;
}

const MtDTI& sQuestManagerExt::cManagerInfo::getDTI() const {
    return sQuestManagerExt::cManagerInfo::DTI;
}

sQuestManagerExt::cManagerInfo::~cManagerInfo() {
    if (mpMgr == nullptr) {
        return;
    }
    delete mpMgr;
    mpMgr = nullptr;
}

void sQuestManagerExt::cManagerInfo::createProperty(MtPropertyList& s) {
}

MtObject* sQuestManagerExt::cManagerInfo::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt::cManagerInfo;
}

const MtDTI& sQuestManagerExt::cTouchOmInfo::getDTI() const {
    return sQuestManagerExt::cTouchOmInfo::DTI;
}

void* sQuestManagerExt::cTouchOmInfo::operator new(size_t sz, u32 align) {
    return sQuestManagerExt::cTouchOmInfo::getAllocator()->memAlloc(sz, align, sQuestManagerExt::cTouchOmInfo::DTI.getID());
}

const nLayout::stLayoutID& sQuestManagerExt::cTouchOmInfo::getLayoutId() const {
    return mLayoutId;
}

u32 sQuestManagerExt::cTouchOmInfo::getSetNo() const {
    return mSetNo;
}

u32 sQuestManagerExt::cTouchOmInfo::getQuestSequence() const {
    return mQuestSeq;
}

u32 sQuestManagerExt::cTouchOmInfo::getUniqueId() const {
    if (mQuestSeq != 0) {
        return nLayout::createUniqueIDQuestSetSeq(mQuestSeq, static_cast<s32>(mLayoutId.mLayoutID & 1023u), mLayoutId.mLayoutID >> 10, mSetNo);
    } else {
        return nLayout::createUniqueID(nLayout::U_OM, mLayoutId.mLayoutID >> 10, mSetNo, static_cast<s32>(mLayoutId.mLayoutID & 1023u));
    }
}

sQuestManagerExt::cTouchOmInfo::~cTouchOmInfo() {
}

MtObject* sQuestManagerExt::cTouchOmInfo::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt::cTouchOmInfo;
}

const MtDTI& sQuestManagerExt::cFunctionInfo::getDTI() const {
    return sQuestManagerExt::cFunctionInfo::DTI;
}

sQuestManagerExt::cFunctionInfo::~cFunctionInfo() {
    if (mpFuncMgr == nullptr) {
        return;
    }
    delete mpFuncMgr;
    mpFuncMgr = nullptr;
}

void sQuestManagerExt::cFunctionInfo::createProperty(MtPropertyList& s) {
}

MtObject* sQuestManagerExt::cFunctionInfo::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt::cFunctionInfo;
}

const MtDTI& sQuestManagerExt::cSystemLogNode::getDTI() const {
    return sQuestManagerExt::cSystemLogNode::DTI;
}

__attribute__((weak)) void sQuestManagerExt::cSystemLogNode::update() {
    DDON_STUB("sQuestManagerExt::cSystemLogNode::update")
    /* stub */
}

sQuestManagerExt::cSystemLogNode::cSystemLogNode(MT_CTSTR message, nQuest::QUEST_ID questId, MT_CTSTR analizeMsg0, MT_CTSTR analizeMsg1, bool withAnnounce, u32 filter, bool isWarning) : mMessage(message), mAnalizeMsg0(analizeMsg0), mAnalizeMsg1(analizeMsg1), mQuestId(questId), mFilter(filter), mIsDelete(false), mWithAnnounce(withAnnounce), mIsWarning(isWarning) {
}

sQuestManagerExt::cSystemLogNode::~cSystemLogNode() {
}

MtObject* sQuestManagerExt::cSystemLogNode::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt::cSystemLogNode;
}

const MtDTI& sQuestManagerExt::cClearedQuestInfo::getDTI() const {
    return sQuestManagerExt::cClearedQuestInfo::DTI;
}

void sQuestManagerExt::cClearedQuestInfo::callbackFinish() {
    cQuestSvReqQuestCompleteFlagClear* pReq = static_cast<cQuestSvReqQuestCompleteFlagClear*>(cQuestSvRequestManager::pushRequest(cQuestSvReqQuestCompleteFlagClear::DTI));
    if (pReq != nullptr) {
        pReq->setFromClass(this);
        pReq->setScheduleId(mScheduleId);
    }
}

sQuestManagerExt::cClearedQuestInfo::~cClearedQuestInfo() {
    mTimer.finish();
}

void sQuestManagerExt::cClearedQuestInfo::createProperty(MtPropertyList& s) {
}

MtObject* sQuestManagerExt::cClearedQuestInfo::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt::cClearedQuestInfo;
}

const MtDTI& sQuestManagerExt::cTimer::getDTI() const {
    return sQuestManagerExt::cTimer::DTI;
}

__attribute__((weak)) void sQuestManagerExt::cTimer::update() {
    DDON_STUB("sQuestManagerExt::cTimer::update")
    /* stub */
}

void sQuestManagerExt::cTimer::addCallbackElapsedTime(u32 time, MtObject* pClass, void(MtObject::*pCallback)()) {
    cCallbackElapsedTime* pCallbackElapsedTime = new cCallbackElapsedTime(time, pClass, pCallback);
    if (pCallbackElapsedTime != nullptr) {
        mElapsedTimeArray.add(pCallbackElapsedTime);
    }
}

sQuestManagerExt::cTimer::~cTimer() {
    if (mElapsedTimeArray.mLength != 0) {
        u32 v0_0 = mElapsedTimeArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mElapsedTimeArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mElapsedTimeArray.mpArray[i0_3];
                v1_0 = mElapsedTimeArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mElapsedTimeArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mElapsedTimeArray.mpArray));
    }
    mElapsedTimeArray.mpArray = nullptr;
    mElapsedTimeArray.mBufsiz = 0;
    mElapsedTimeArray.mLength = 0;
}

void sQuestManagerExt::cTimer::createProperty(MtPropertyList& s) {
}

MtObject* sQuestManagerExt::cTimer::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt::cTimer;
}

const MtDTI& sQuestManagerExt::cCallQuestAnnounce::getDTI() const {
    return sQuestManagerExt::cCallQuestAnnounce::DTI;
}

void sQuestManagerExt::cCallQuestAnnounce::setParam(const cQuestTask* pTask, s32 announceType, s32 purposeNo, bool isDiscovered, s32 num) {
    if (pTask == nullptr) {
        return;
    }
    mQuestId = pTask->getQuestId();
    mPurposeNo = purposeNo;
    static const u32 ANNOUNCE_STATE[] = {
        0,
        2,
        3,
        4,
        5,
        11,
        8,
        9,
        10,
        20,
        21,
        1,
    };
    u32 announceState = ANNOUNCE_STATE[announceType];
    const bool isAcceptAnnounce = announceType == 0;
    const bool isSetQueset = pTask->getQuestType() == nQuest::QUEST_TYPE_SET;
    const bool hasCleared = pTask->getClearNum() != 0;
    if (isAcceptAnnounce && isSetQueset && !isDiscovered && !hasCleared) {
        announceState = 5;
    }
    const bool isHelper = pTask->isHelper();
    const bool isClearAnnounce = announceType == 1;
    if (isHelper && isClearAnnounce) {
        announceState = 6;
    }
    mInfo.mScheduleId = pTask->getScheduleIdU32();
    mInfo.mType = nQuest::getGUIQuestAnnounceTYPE(pTask->getQuestType());
    mInfo.mState = announceState;
    mInfo.mNumber = num;
    nQuest::cQuestDeliverRequestInfo* pInfo = pTask->getDeliverRequestInfo();
    if (pInfo != nullptr) {
        mInfo.mDeliverItemId = pInfo->mItemList[0]->mItemId;
        mInfo.mDeliverItemNum = pInfo->mItemList[0]->mNeedItemNum;
    }
    if (isClearAnnounce) {
        mInfo.mRandRewardNum = pTask->getRandomRewardNum();
        mInfo.mChargeRewardNum = pTask->getChargeRewardNum();
        mInfo.mRandRewardNum += pTask->getProgressBonusNum();
        if (!hasCleared && !isHelper) {
            u32 itemIdList[13] = {};
            for (u32 i = 0; i < 8; ++i) {
                itemIdList[i] = pTask->getFixReward(i)->getItemId();
            }
            for (u32 i = 0; i < 1; ++i) {
                for (u32 j = 0; j < 5; ++j) {
                    u32 idx = 8 + i * 5 + j;
                    itemIdList[idx] = pTask->getSelectReward(i)->getItemId(j);
                }
            }
            u32 rewardNum = 0;
            u32 ref = 0;
            const u32 listNum = sizeof(itemIdList) / sizeof(itemIdList[0]);
            while (rewardNum < 5 && ref < listNum) {
                if (itemIdList[ref] == 0) {
                    ++ref;
                    continue;
                }
                mInfo.mRewardItem[rewardNum].mItemNo = itemIdList[ref];
                ++ref;
                ++rewardNum;
            }
        }
    }
}

__attribute__((weak)) void sQuestManagerExt::cCallQuestAnnounce::update() {
    DDON_STUB("sQuestManagerExt::cCallQuestAnnounce::update")
    /* stub */
}

sQuestManagerExt::cCallQuestAnnounce::~cCallQuestAnnounce() {
}

void sQuestManagerExt::cCallQuestAnnounce::createProperty(MtPropertyList& s) {
}

MtObject* sQuestManagerExt::cCallQuestAnnounce::MyDTI::newInstance() const {
    return new (16u) cCallQuestAnnounce;
}

const MtDTI& sQuestManagerExt::cUnreleasedArea::getDTI() const {
    return sQuestManagerExt::cUnreleasedArea::DTI;
}

sQuestManagerExt::cUnreleasedArea::~cUnreleasedArea() {
}

void sQuestManagerExt::cUnreleasedArea::createProperty(MtPropertyList& s) {
}

MtObject* sQuestManagerExt::cUnreleasedArea::MyDTI::newInstance() const {
    return new (16u) sQuestManagerExt::cUnreleasedArea;
}

const MtDTI& sQuestManagerExt::cSayInfo::getDTI() const {
    return sQuestManagerExt::cSayInfo::DTI;
}

sQuestManagerExt::cSayInfo::~cSayInfo() {
}

MtObject* sQuestManagerExt::cSayInfo::MyDTI::newInstance() const {
    return new (16u) cSayInfo;
}

inline sQuestManagerExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::MyDTI sQuestManagerExt::DTI("sQuestManagerExt", &::cSystem::DTI, 1952ul, 0u, 0u);

inline sQuestManagerExt::cSayInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cSayInfo::MyDTI sQuestManagerExt::cSayInfo::DTI("sQuestManagerExt::cSayInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline sQuestManagerExt::cKilledEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cKilledEnemy::MyDTI sQuestManagerExt::cKilledEnemy::DTI("sQuestManagerExt::cKilledEnemy", &::MtObject::DTI, 24ul, 0u, 0u);

inline sQuestManagerExt::cTouchOmInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cTouchOmInfo::MyDTI sQuestManagerExt::cTouchOmInfo::DTI("sQuestManagerExt::cTouchOmInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline sQuestManagerExt::cManagerInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cManagerInfo::MyDTI sQuestManagerExt::cManagerInfo::DTI("sQuestManagerExt::cManagerInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline sQuestManagerExt::cFunctionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cFunctionInfo::MyDTI sQuestManagerExt::cFunctionInfo::DTI("sQuestManagerExt::cFunctionInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline sQuestManagerExt::cTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cTimer::MyDTI sQuestManagerExt::cTimer::DTI("sQuestManagerExt::cTimer", &::MtObject::DTI, 104ul, 0u, 0u);

inline sQuestManagerExt::cSystemLogNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cSystemLogNode::MyDTI sQuestManagerExt::cSystemLogNode::DTI("sQuestManagerExt::cSystemLogNode", &::MtObject::DTI, 56ul, 0u, 0u);

inline sQuestManagerExt::cClearedQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cClearedQuestInfo::MyDTI sQuestManagerExt::cClearedQuestInfo::DTI("sQuestManagerExt::cClearedQuestInfo", &::MtObject::DTI, 128ul, 0u, 0u);

inline sQuestManagerExt::cCallQuestAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cCallQuestAnnounce::MyDTI sQuestManagerExt::cCallQuestAnnounce::DTI("sQuestManagerExt::cCallQuestAnnounce", &::MtObject::DTI, 144ul, 0u, 0u);

inline sQuestManagerExt::cUnreleasedArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sQuestManagerExt::cUnreleasedArea::MyDTI sQuestManagerExt::cUnreleasedArea::DTI("sQuestManagerExt::cUnreleasedArea", &::MtObject::DTI, 16ul, 0u, 0u);

template MtTypedArray<nQuest::cCycleContentsBorderRewardInfo>::~MtTypedArray();

template MtTypedArray<nQuest::cCycleContentsInfo>::~MtTypedArray();

template MtTypedArray<nQuest::cCycleContentsRankingInfo>::~MtTypedArray();

template MtTypedArray<nQuest::cCycleContentsRankingRewardInfo>::~MtTypedArray();

template MtTypedArray<nQuest::cGUINewspaperRecommededQuestInfo>::~MtTypedArray();

template MtTypedArray<nQuest::cGUINewspaperSetQuestOpenDateInfo>::~MtTypedArray();

template MtTypedArray<nQuest::cPartyBonusInfo>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cCallQuestAnnounce>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cClearedQuestInfo>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cFunctionInfo>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cKilledEnemy>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cManagerInfo>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cQstFunctionCheck>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cSayInfo>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cSystemLogNode>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cTimer::cCallbackElapsedTime>::~MtTypedArray();

template MtTypedArray<sQuestManagerExt::cUnreleasedArea>::~MtTypedArray();

