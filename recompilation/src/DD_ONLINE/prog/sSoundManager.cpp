// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sSoundManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpNpc.h"
#include "../../generated/shared/nAbility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rSoundAreaInfo.h"
#include "rSoundBossBgm.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "sEnemyManager.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sUnitManager.h"
#include "sWeatherManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uPlayer.h"
#include "uSoundTrigger.h"
#include "uStageJoint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void sSoundManager::updateEvent() {
    if ((sPlayerManager::mpInstance)->mpMyPlayer == nullptr) {
        return;
    }
    if (!static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->isSplitSbc((sPlayerManager::mpInstance)->mpMyPlayer->::uCoord::mPos)) {
        return;
    }
    if (mEventState[0] == 0) {
        return;
    }
    mEventState[3] = mEventState[2];
    mEventState[2] = mEventState[1];
    mEventState[1] = mEventState[0];
    mEventState[0] = 0;
}

alignas(4) unsigned char sSoundManager_mBattleBgmChangeAbility_bytes[60] __asm__("_ZN13sSoundManager23mBattleBgmChangeAbilityE") = {0x23, 0x01, 0x00, 0x00, 0x24, 0x01, 0x00, 0x00, 0x25, 0x01, 0x00, 0x00, 0x26, 0x01, 0x00, 0x00, 0x27, 0x01, 0x00, 0x00, 0xcd, 0x01, 0x00, 0x00, 0xce, 0x01, 0x00, 0x00, 0xcf, 0x01, 0x00, 0x00, 0xd0, 0x01, 0x00, 0x00, 0xd1, 0x01, 0x00, 0x00, 0xd2, 0x01, 0x00, 0x00, 0xd3, 0x01, 0x00, 0x00, 0xd4, 0x01, 0x00, 0x00, 0xd5, 0x01, 0x00, 0x00, 0xd6, 0x01, 0x00, 0x00};

sSoundManager* sSoundManager::mpInstance;

void sSoundManager::clear_222() {
    mIsStage_222 = false;
    mIsEm_222 = false;
    mIsFsm_222 = false;
    mIsQuest_222 = false;
    mIsEvent_222 = false;
    mJukeBoxAbilityNo = 0;
    mBtlStateSndDying = 0;
    mprBtl = nullptr;
    mBtlStateSnd[2] = 0;
    mBtlStateSnd[3] = 0;
    mBtlStateSnd[0] = 0;
    mBtlStateSnd[1] = 0;
    mIsBtl_222 = false;
    mpr20Lobby = nullptr;
    mpr20System = nullptr;
    mprLobby = nullptr;
    mprSystem = nullptr;
    mBtlReqNo = 0xFFFFFFFF;
    mBtlWinReqNo = 0xFFFFFFFF;
    mBtlBGMType = 0;
    mprBtlTemp = nullptr;
    mBtlReqNoTemp = 0xFFFFFFFF;
    mBtlWinReqNoTemp = 0xFFFFFFFF;
    mprBtlWin = nullptr;
    mbWin = false;
    mBtlBGMTypeTemp = 0;
    mbDeath = false;
    mbRebirth = false;
    mbHelp = false;
    mbAdv = false;
    mBtlReqNoWin = 0xFFFFFFFF;
    mBtlStgPausePos = 0;
    mprBtlPause = nullptr;
    mWinTimer = 0;
    mWinRno = 0;
    mBtlReqNoPause = 0xFFFFFFFF;
    mBtlPausePos = 0;
    mbBtlPause = false;
    mbBtlPauseNoBgm = false;
    mbEmAdv = false;
    mEmState[2] = 0;
    mEmState[3] = 0;
    mEmState[0] = 0;
    mEmState[1] = 0;
    if (mEmSetState.mLength != 0) {
        u32 v0_0 = mEmSetState.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mEmSetState.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mEmSetState.mpArray[i0_3];
                v1_0 = mEmSetState.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mEmSetState.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEmSetState.mpArray));
    }
    mEmSetState.mpArray = nullptr;
    mEmSetState.mBufsiz = 0;
    mEmSetState.mLength = 0;
    mprStg = nullptr;
    mStgState[2] = 0;
    mStgState[3] = 0;
    mStgState[0] = 0;
    mStgState[1] = 0;
    mStgReqNo = 0xFFFFFFFF;
    mStgBGMType = 0;
    mprStgTemp = nullptr;
    mStgReqNoTemp = 0xFFFFFFFF;
    mStgBGMTypeTemp = 0;
    mIsNPC_222 = false;
    mIsSecond = false;
    mIsBar_222 = false;
    mIsBase_222 = false;
    mIsJukeBox_222 = false;
    mIsJukeBoxChg = false;
    mprBar = nullptr;
    mBarPos.x = MtVector3::Zero.x;
    mBarPos.y = MtVector3::Zero.y;
    mBarPos.z = MtVector3::Zero.z;
    mBarPos.pad_ = 0.0f;
    mprBase = nullptr;
    mBaseReqNo = 0xFFFFFFFF;
    mprStgPause = nullptr;
    mStgReqNoPause = 0xFFFFFFFF;
    mbStgPause = false;
    mbStgPauseNoBgm = false;
    mStgPausePos = 0;
    mprCyclePause = nullptr;
    mCycleReqNoPause = 0xFFFFFFFF;
    mbCyclePause = false;
    mbCyclePauseNoBgm = false;
    mCyclePausePos = 0;
    mbFade = false;
    mprStgFade = nullptr;
    mStgReqNoFade = 0xFFFFFFFF;
    mbReq = false;
    mReqTimer = 0;
    mprStgArea = nullptr;
    mStgReqNoArea = 0xFFFFFFFF;
    mbAreaChg = false;
    mFsmState[2] = 0;
    mFsmState[3] = 0;
    mFsmState[0] = 0;
    mFsmState[1] = 0;
    mprFsm = nullptr;
    mFsmReqNo = 0xFFFFFFFF;
    mprFsmTemp = nullptr;
    mFsmReqNoTemp = 0xFFFFFFFF;
    mFsmBgmType = 0;
    mQuestState[2] = 0;
    mQuestState[3] = 0;
    mQuestState[0] = 0;
    mQuestState[1] = 0;
    mprQuest = nullptr;
    mQuestReqNo = 0xFFFFFFFF;
    mQuestReqNoTemp = 0xFFFFFFFF;
    mQuestResourceType = 2;
    mQuestBgmType = 0;
    mbAdvQuest = false;
    mprQuestPause = nullptr;
    mQuestReqNoPause = 0xFFFFFFFF;
    mQuestPausePos = 0;
    mbQuestPause = false;
    mbQuestPauseNoBgm = false;
    mEventState[2] = 0;
    mEventState[3] = 0;
    mEventState[0] = 0;
    mEventState[1] = 0;
    mBattleState = 0;
    mbBtlWin = false;
    mbBtlEscape = false;
    mBattleWinKeepTimer = 0.0f;
    mBattleEscapeKeepTimer = 0.0f;
    mBattleWinTimer = 0.0f;
    mBattleEscapeTimer = 0.0f;
    if (mEmSetStateBtl.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEmSetStateBtl.mpArray));
    }
    mEmSetStateBtl.mpArray = nullptr;
    mEmSetStateBtl.mLength = 0;
    mEmSetStateBtl.mBufsiz = 0;
}

void sSoundManager::releaseStg() {
    if (mprStg != nullptr) {
        mprStg->release();
        mprStg = nullptr;
    }
    if (mprStgPause != nullptr) {
        mprStgPause->release();
        mprStgPause = nullptr;
    }
    if (mprCyclePause != nullptr) {
        mprCyclePause->release();
        mprCyclePause = nullptr;
    }
    if (mprStgFade != nullptr) {
        mprStgFade->release();
        mprStgFade = nullptr;
    }
    if (mprStgArea != nullptr) {
        mprStgArea->release();
        mprStgArea = nullptr;
    }
    if (mprBar != nullptr) {
        mprBar->release();
        mprBar = nullptr;
    }
    if (mprBase != nullptr) {
        mprBase->release();
        mprBase = nullptr;
    }
    mprStg = nullptr;
    mStgState[2] = 0;
    mStgState[3] = 0;
    mStgState[0] = 0;
    mStgState[1] = 0;
    mStgReqNo = 0xFFFFFFFF;
    mStgBGMType = 0;
    mprStgTemp = nullptr;
    mStgReqNoTemp = 0xFFFFFFFF;
    mStgBGMTypeTemp = 0;
    mIsNPC_222 = false;
    mIsSecond = false;
    mIsBar_222 = false;
    mIsBase_222 = false;
    mIsJukeBox_222 = false;
    mIsJukeBoxChg = false;
    mprBar = nullptr;
    mBarPos.x = MtVector3::Zero.x;
    mBarPos.y = MtVector3::Zero.y;
    mBarPos.z = MtVector3::Zero.z;
    mBarPos.pad_ = 0.0f;
    mprBase = nullptr;
    mBaseReqNo = 0xFFFFFFFF;
    mprStgPause = nullptr;
    mStgReqNoPause = 0xFFFFFFFF;
    mbStgPause = false;
    mbStgPauseNoBgm = false;
    mStgPausePos = 0;
    mprCyclePause = nullptr;
    mCycleReqNoPause = 0xFFFFFFFF;
    mbCyclePause = false;
    mbCyclePauseNoBgm = false;
    mCyclePausePos = 0;
    mbFade = false;
    mprStgFade = nullptr;
    mStgReqNoFade = 0xFFFFFFFF;
    mbReq = false;
    mReqTimer = 0;
    mprStgArea = nullptr;
    mStgReqNoArea = 0xFFFFFFFF;
    mbAreaChg = false;
}

void sSoundManager::final() {
    if (mprBtl != nullptr) {
        mprBtl->release();
        mprBtl = nullptr;
    }
    if (mprBtlWin != nullptr) {
        mprBtlWin->release();
        mprBtlWin = nullptr;
    }
    mBtlStateSndDying = 0;
    mprBtl = nullptr;
    mBtlStateSnd[2] = 0;
    mBtlStateSnd[3] = 0;
    mBtlStateSnd[0] = 0;
    mBtlStateSnd[1] = 0;
    mBtlReqNo = 0xFFFFFFFF;
    mBtlWinReqNo = 0xFFFFFFFF;
    mBtlBGMType = 0;
    mprBtlTemp = nullptr;
    mBtlReqNoTemp = 0xFFFFFFFF;
    mBtlWinReqNoTemp = 0xFFFFFFFF;
    mprBtlWin = nullptr;
    mbWin = false;
    mBtlBGMTypeTemp = 0;
    mbDeath = false;
    mbRebirth = false;
    mbHelp = false;
    mbAdv = false;
    mBtlReqNoWin = 0xFFFFFFFF;
    mBtlStgPausePos = 0;
    mprBtlPause = nullptr;
    mWinTimer = 0;
    mWinRno = 0;
    mBtlReqNoPause = 0xFFFFFFFF;
    mBtlPausePos = 0;
    mbBtlPause = false;
    mbBtlPauseNoBgm = false;
    mbEmAdv = false;
    mEmState[2] = 0;
    mEmState[3] = 0;
    mEmState[0] = 0;
    mEmState[1] = 0;
    if (mEmSetState.mLength != 0) {
        u32 v2_0 = mEmSetState.mLength;
        unsigned int i2_3 = 0;
        u32 v3_0;
        for (;;) {
            if (mEmSetState.mpArray[i2_3] == nullptr) {
                v3_0 = v2_0;
            } else {
                delete mEmSetState.mpArray[i2_3];
                v3_0 = mEmSetState.mLength;
            }
            if ((i2_3 + 1u) < v3_0) {
                v2_0 = v3_0;
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mEmSetState.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEmSetState.mpArray));
    }
    mEmSetState.mpArray = nullptr;
    mEmSetState.mBufsiz = 0;
    mEmSetState.mLength = 0;
    releaseStg();
    if (mprFsm != nullptr) {
        mprFsm->release();
        mprFsm = nullptr;
    }
    if (mprFsmTemp != nullptr) {
        mprFsmTemp->release();
        mprFsmTemp = nullptr;
    }
    mFsmState[2] = 0;
    mFsmState[3] = 0;
    mFsmState[0] = 0;
    mFsmState[1] = 0;
    mprFsm = nullptr;
    mFsmReqNo = 0xFFFFFFFF;
    mprFsmTemp = nullptr;
    mFsmReqNoTemp = 0xFFFFFFFF;
    mFsmBgmType = 0;
    if (mprQuest != nullptr) {
        mprQuest->release();
        mprQuest = nullptr;
    }
    mQuestState[2] = 0;
    mQuestState[3] = 0;
    mQuestState[0] = 0;
    mQuestState[1] = 0;
    mprQuest = nullptr;
    mQuestReqNo = 0xFFFFFFFF;
    mQuestReqNoTemp = 0xFFFFFFFF;
    mQuestResourceType = 2;
    mQuestBgmType = 0;
    mbAdvQuest = false;
    mprQuestPause = nullptr;
    mQuestReqNoPause = 0xFFFFFFFF;
    mEventState[2] = 0;
    mEventState[3] = 0;
    mEventState[0] = 0;
    mEventState[1] = 0;
    mIsStage_222 = false;
    mIsBtl_222 = false;
    mIsEm_222 = false;
    mIsFsm_222 = false;
    mIsQuest_222 = false;
    mIsEvent_222 = false;
    mbQuestPause = false;
    mbQuestPauseNoBgm = false;
    mQuestPausePos = 0;
    if (mprBattle != nullptr) {
        mprBattle->release();
        mprBattle = nullptr;
    }
    if (mprSystem != nullptr) {
        mprSystem->release();
        mprSystem = nullptr;
    }
    if (mprLobby != nullptr) {
        mprLobby->release();
        mprLobby = nullptr;
    }
    if (mpr20System != nullptr) {
        mpr20System->release();
        mpr20System = nullptr;
    }
    if (mpr20Lobby != nullptr) {
        mpr20Lobby->release();
        mpr20Lobby = nullptr;
    }
}

void sSoundManager::initStage() {
    mIsStage_222 = false;
    mIsBtl_222 = false;
    mIsEm_222 = true;
    mIsFsm_222 = false;
    mIsEvent_222 = false;
    mbCycleZone = false;
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("sound_game_common");
    mprBattle = static_cast<rSoundStreamRequest*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_SND_BTL2"), 1u, false));
    sArchiveManager* t2 = sArchiveManager::getInstance();
    ARC_TAGID t3 = rArchiveListArray::convTagId("sound_common");
    mprSystem = static_cast<rSoundStreamRequest*>(t2->createRes(t3, rArchiveListArray::convSearchId("RES_ID_SND_SYSTEM"), 1u, false));
    sArchiveManager* t4 = sArchiveManager::getInstance();
    ARC_TAGID t5 = rArchiveListArray::convTagId("sound_common");
    mprLobby = static_cast<rSoundStreamRequest*>(t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_SND_LOBBY"), 1u, false));
    sArchiveManager* t6 = sArchiveManager::getInstance();
    ARC_TAGID t7 = rArchiveListArray::convTagId("sound_common");
    mpr20System = static_cast<rSoundStreamRequest*>(t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_SND_20SYSTEM"), 1u, false));
    sArchiveManager* t8 = sArchiveManager::getInstance();
    ARC_TAGID t9 = rArchiveListArray::convTagId("sound_common");
    mpr20Lobby = static_cast<rSoundStreamRequest*>(t8->createRes(t9, rArchiveListArray::convSearchId("RES_ID_SND_20LOBBY"), 1u, false));
    mBtlStateSndDying = 0;
    mprBtl = nullptr;
    mBtlStateSnd[2] = 0;
    mBtlStateSnd[3] = 0;
    mBtlStateSnd[0] = 0;
    mBtlStateSnd[1] = 0;
    mBtlReqNo = 0xFFFFFFFF;
    mBtlWinReqNo = 0xFFFFFFFF;
    mBtlBGMType = 0;
    mprBtlTemp = nullptr;
    mBtlReqNoTemp = 0xFFFFFFFF;
    mBtlWinReqNoTemp = 0xFFFFFFFF;
    mprBtlWin = nullptr;
    mbWin = false;
    mBtlBGMTypeTemp = 0;
    mbDeath = false;
    mbRebirth = false;
    mbHelp = false;
    mbAdv = false;
    mBtlReqNoWin = 0xFFFFFFFF;
    mBtlStgPausePos = 0;
    mprBtlPause = nullptr;
    mWinTimer = 0;
    mWinRno = 0;
    mBtlReqNoPause = 0xFFFFFFFF;
    mBtlPausePos = 0;
    mbBtlPause = false;
    mbBtlPauseNoBgm = false;
    mbEmAdv = false;
    mEmState[2] = 0;
    mEmState[3] = 0;
    mEmState[0] = 0;
    mEmState[1] = 0;
    if (mEmSetState.mLength != 0) {
        u32 v0_0 = mEmSetState.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mEmSetState.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mEmSetState.mpArray[i0_3];
                v1_0 = mEmSetState.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mEmSetState.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEmSetState.mpArray));
    }
    mEmSetState.mpArray = nullptr;
    mEmSetState.mBufsiz = 0;
    mEmSetState.mLength = 0;
    mprStg = nullptr;
    mStgState[2] = 0;
    mStgState[3] = 0;
    mStgState[0] = 0;
    mStgState[1] = 0;
    mStgReqNo = 0xFFFFFFFF;
    mStgBGMType = 0;
    mprStgTemp = nullptr;
    mStgReqNoTemp = 0xFFFFFFFF;
    mStgBGMTypeTemp = 0;
    mIsNPC_222 = false;
    mIsSecond = false;
    mIsBar_222 = false;
    mIsBase_222 = false;
    mIsJukeBox_222 = false;
    mIsJukeBoxChg = false;
    mprBar = nullptr;
    mBarPos.x = MtVector3::Zero.x;
    mBarPos.y = MtVector3::Zero.y;
    mBarPos.z = MtVector3::Zero.z;
    mBarPos.pad_ = 0.0f;
    mprBase = nullptr;
    mBaseReqNo = 0xFFFFFFFF;
    mprStgPause = nullptr;
    mStgReqNoPause = 0xFFFFFFFF;
    mbStgPause = false;
    mbStgPauseNoBgm = false;
    mStgPausePos = 0;
    mprCyclePause = nullptr;
    mCycleReqNoPause = 0xFFFFFFFF;
    mbCyclePause = false;
    mbCyclePauseNoBgm = false;
    mCyclePausePos = 0;
    mbFade = false;
    mprStgFade = nullptr;
    mStgReqNoFade = 0xFFFFFFFF;
    mbReq = false;
    mReqTimer = 0;
    mprStgArea = nullptr;
    mStgReqNoArea = 0xFFFFFFFF;
    mbAreaChg = false;
    mFsmState[2] = 0;
    mFsmState[3] = 0;
    mFsmState[0] = 0;
    mFsmState[1] = 0;
    mprFsm = nullptr;
    mFsmReqNo = 0xFFFFFFFF;
    mprFsmTemp = nullptr;
    mFsmReqNoTemp = 0xFFFFFFFF;
    mFsmBgmType = 0;
    mEventState[2] = 0;
    mEventState[3] = 0;
    mEventState[0] = 0;
    mEventState[1] = 0;
    mBattleState = 0;
    mbBtlWin = false;
    mbBtlEscape = false;
    mBattleWinKeepTimer = 0.0f;
    mBattleEscapeKeepTimer = 0.0f;
    mBattleWinTimer = 0.0f;
    mBattleEscapeTimer = 0.0f;
    if (mEmSetStateBtl.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEmSetStateBtl.mpArray));
    }
    mEmSetStateBtl.mpArray = nullptr;
    mEmSetStateBtl.mLength = 0;
    mEmSetStateBtl.mBufsiz = 0;
    if (mIsQuest_222) {
        mQuestState[0] = 5;
    } else {
        mIsStage_222 = false;
        mIsBtl_222 = false;
    }
}

void sSoundManager::startStage() {
    if (mIsFsm_222) {
        return;
    }
    if (mIsEvent_222) {
        return;
    }
    if (mIsQuest_222) {
        return;
    }
    mIsStage_222 = true;
    mIsBtl_222 = true;
}

void sSoundManager::finalStage() {
    mIsStage_222 = false;
    mIsBtl_222 = false;
    mIsEm_222 = false;
    mIsFsm_222 = false;
    mIsEvent_222 = false;
    if (mprBtl != nullptr) {
        mprBtl->release();
        mprBtl = nullptr;
    }
    if (mprBtlWin != nullptr) {
        mprBtlWin->release();
        mprBtlWin = nullptr;
    }
    mBtlStateSndDying = 0;
    mprBtl = nullptr;
    mBtlStateSnd[2] = 0;
    mBtlStateSnd[3] = 0;
    mBtlStateSnd[0] = 0;
    mBtlStateSnd[1] = 0;
    mBtlReqNo = 0xFFFFFFFF;
    mBtlWinReqNo = 0xFFFFFFFF;
    mBtlBGMType = 0;
    mprBtlTemp = nullptr;
    mBtlReqNoTemp = 0xFFFFFFFF;
    mBtlWinReqNoTemp = 0xFFFFFFFF;
    mprBtlWin = nullptr;
    mbWin = false;
    mBtlBGMTypeTemp = 0;
    mbDeath = false;
    mbRebirth = false;
    mbHelp = false;
    mbAdv = false;
    mBtlReqNoWin = 0xFFFFFFFF;
    mBtlStgPausePos = 0;
    mprBtlPause = nullptr;
    mWinTimer = 0;
    mWinRno = 0;
    mBtlReqNoPause = 0xFFFFFFFF;
    mBtlPausePos = 0;
    mbBtlPause = false;
    mbBtlPauseNoBgm = false;
    mbEmAdv = false;
    mEmState[2] = 0;
    mEmState[3] = 0;
    mEmState[0] = 0;
    mEmState[1] = 0;
    if (mEmSetState.mLength != 0) {
        u32 v2_0 = mEmSetState.mLength;
        unsigned int i2_3 = 0;
        u32 v3_0;
        for (;;) {
            if (mEmSetState.mpArray[i2_3] == nullptr) {
                v3_0 = v2_0;
            } else {
                delete mEmSetState.mpArray[i2_3];
                v3_0 = mEmSetState.mLength;
            }
            if ((i2_3 + 1u) < v3_0) {
                v2_0 = v3_0;
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mEmSetState.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEmSetState.mpArray));
    }
    mEmSetState.mpArray = nullptr;
    mEmSetState.mBufsiz = 0;
    mEmSetState.mLength = 0;
    releaseStg();
    if (mprFsm != nullptr) {
        mprFsm->release();
        mprFsm = nullptr;
    }
    if (mprFsmTemp != nullptr) {
        mprFsmTemp->release();
        mprFsmTemp = nullptr;
    }
    mFsmState[2] = 0;
    mFsmState[3] = 0;
    mFsmState[0] = 0;
    mFsmState[1] = 0;
    mprFsm = nullptr;
    mFsmReqNo = 0xFFFFFFFF;
    mprFsmTemp = nullptr;
    mFsmReqNoTemp = 0xFFFFFFFF;
    mFsmBgmType = 0;
    mEventState[2] = 0;
    mEventState[3] = 0;
    mEventState[0] = 0;
    mEventState[1] = 0;
    if (mprBattle != nullptr) {
        mprBattle->release();
        mprBattle = nullptr;
    }
    if (mprSystem != nullptr) {
        mprSystem->release();
        mprSystem = nullptr;
    }
    if (mprLobby != nullptr) {
        mprLobby->release();
        mprLobby = nullptr;
    }
    if (mpr20System != nullptr) {
        mpr20System->release();
        mpr20System = nullptr;
    }
    if (mpr20Lobby != nullptr) {
        mpr20Lobby->release();
        mpr20Lobby = nullptr;
    }
}

void sSoundManager::move_222() {
    if (mIsEm_222) {
        updateEm();
    }
    updateBtlState();
    if (mIsBtl_222) {
        updateBtl();
    }
    if (mIsStage_222) {
        updateStg();
    }
    if (mIsFsm_222) {
        updateFsm();
    }
    if (mIsQuest_222) {
        updateQuest();
    }
    if (mIsEvent_222) {
        updateEvent();
    }
    if (mpMusicNpc != nullptr && !mpMusicNpc->isEnable()) {
        mpMusicNpc = nullptr;
    }
    u32 num = mEmSetState.length();
    for (u32 cnt = 0; cnt < num; cnt++) {
        cEmSetState* pem = mEmSetState[cnt];
        if (pem != nullptr) {
            nDDOUtility::updateUnitPtr(&pem->mpuChr);
        }
    }
}

void sSoundManager::updateBtlState() {
    mEmSetStateBtl.clear(true);
    u32 num = mEmSetState.length();
    for (u32 cnt = 0; cnt < num; cnt++) {
        cEmSetState* pem = mEmSetState[cnt];
        if (pem == nullptr) {
            continue;
        }
        if (pem->mbDead) {
            continue;
        }
        if (pem->mbEscape) {
            continue;
        }
        mEmSetStateBtl.add(pem);
    }
    
    if (sQuestManagerExt::getInstance()->isForceInBattleState()) {
        mBattleState = sBattleState::SYS_STATE_BATTLE;
        return;
    }
    
    u32 emState = mEmState[0];
    
    switch (mBattleState) {
    case sBattleState::SYS_STATE_NORMAL:
        if (emState == EM_STATE_BTL) {
            mBattleState = sBattleState::SYS_STATE_BATTLE;
        }
        break;
    case sBattleState::SYS_STATE_BATTLE:
        switch (emState) {
        case EM_STATE_WIN:
            mbBtlWin = true;
            break;
        case EM_STATE_ESCAPE:
            mbBtlEscape = true;
            break;
        case EM_STATE_BTL:
            mbBtlWin = false;
            mbBtlEscape = false;
            mBattleWinTimer = 0.0f;
            mBattleEscapeTimer = 0.0f;
            break;
        case EM_STATE_NONE:
            if (!mbBtlWin && !mbBtlEscape) {
                mbBtlWin = false;
                mbBtlEscape = false;
                mBattleWinTimer = 0.0f;
                mBattleEscapeTimer = 0.0f;
                mBattleState = sBattleState::SYS_STATE_NORMAL;
                return;
            }
            break;
        }
        if (mbBtlWin) {
            mBattleWinTimer += sMain::getInstance()->getDeltaTime();
        }
        if (mbBtlEscape) {
            mBattleEscapeTimer += sMain::getInstance()->getDeltaTime();
        }
        if (mBattleWinTimer >= 15.0f) {
            mBattleState = sBattleState::SYS_STATE_WIN;
        } else if (mBattleEscapeTimer >= 90.0f) {
            mBattleState = sBattleState::SYS_STATE_ESCAPE;
        }
        break;
    case sBattleState::SYS_STATE_WIN:
        mBattleWinKeepTimer += sMain::getInstance()->getDeltaTime();
        if (mBattleWinKeepTimer > 300.0f) {
            mBattleWinKeepTimer = 0.0f;
            mBattleState = sBattleState::SYS_STATE_NORMAL;
        }
        break;
    case sBattleState::SYS_STATE_ESCAPE:
        mBattleEscapeKeepTimer += sMain::getInstance()->getDeltaTime();
        if (mBattleEscapeKeepTimer > 150.0f) {
            mBattleEscapeKeepTimer = 0.0f;
            mBattleState = sBattleState::SYS_STATE_NORMAL;
        }
        break;
    }
}

__attribute__((weak)) void sSoundManager::updateBtl() {
    DDON_STUB("sSoundManager::updateBtl")
    /* stub */
}

__attribute__((weak)) void sSoundManager::updateStg() {
    DDON_STUB("sSoundManager::updateStg")
    /* stub */
}

void sSoundManager::updateFsm() {
    if (!isStageOK()) {
        return;
    }
    u32 fsmState = getFsmState();
    if (mFsmState[0] == fsmState) {
        return;
    }
    rSoundStreamRequest* prFsm = static_cast<sSoundExt*>(sSound::getInstance())->getFsmEvBgmResource();
    u32 reqNo = mFsmReqNoTemp;
    switch (fsmState) {
    case FSM_STATE_NO_BTL:
        startStg();
        stopBtl();
        break;
    case FSM_STATE_EVENT:
        stopStg();
        stopBtl();
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprFsm, mFsmReqNo, reinterpret_cast<uintptr>(this), STREAM_STOP_FADE_TIME, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
        static_cast<sSoundExt*>(sSound::getInstance())->requestStream(prFsm, reqNo, reinterpret_cast<uintptr>(this), nullptr, nullptr);
        setFsmStqr(prFsm);
        mFsmReqNo = reqNo;
        break;
    case FSM_STATE_RES:
        stopStg();
        stopBtl();
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprFsm, mFsmReqNo, reinterpret_cast<uintptr>(this), STREAM_STOP_FADE_TIME, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
        static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mprFsmTemp, reqNo, reinterpret_cast<uintptr>(this), nullptr, nullptr);
        setFsmStqr(mprFsmTemp);
        if (mprFsmTemp != nullptr) {
            mprFsmTemp->release();
            mprFsmTemp = nullptr;
        }
        mFsmReqNo = reqNo;
        break;
    case FSM_STATE_STOP:
        stopStg();
        stopBtl();
        break;
    default:
        break;
    }
    mFsmState[3] = mFsmState[2];
    mFsmState[2] = mFsmState[1];
    mFsmState[1] = mFsmState[0];
    mFsmState[0] = fsmState;
}

void sSoundManager::updateQuest() {
    if (!isStageOK()) {
        return;
    }
    u32 questState = getQuestState(false);
    if (mQuestState[0] == QST_STATE_BTL_LOSE) {
        u32 questStateDying = getQuestState(true);
        if (questStateDying == QST_STATE_BTL_LOSE) {
            flushQuest();
        }
    }
    if (mQuestState[0] == questState) {
        return;
    }
    if (mbWin) {
        mWinTimer++;
        if (mWinTimer > 240) {
            mWinRno = 2;
        }
        if (mQuestReqNo == 0xFFFFFFFF) {
            mWinRno = 2;
        }
        switch (mWinRno) {
        case 0:
            if (mprQuest == nullptr) {
                mWinRno = 2;
                break;
            }
            if (static_cast<sSoundExt*>(sSound::getInstance())->checkStreamVoice(mprQuest, mQuestReqNo)) {
                mWinRno = 1;
            }
            return;
        case 1:
            if (mprBtlWin != nullptr) {
                if (!static_cast<sSoundExt*>(sSound::getInstance())->checkStreamVoice(mprQuest, mQuestReqNo)) {
                    mWinRno = 2;
                }
            }
            return;
        case 2:
            static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprQuest, mQuestReqNo, reinterpret_cast<uintptr>(this), 2000, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
            setQuestStqr(nullptr);
            mWinTimer = 0;
            mWinRno = 0;
            mbWin = false;
            break;
        }
    }
    updateBtlBGMTemp();
    rSoundStreamRequest* prBtl = mprBtlTemp;
    u32 reqNo = mQuestReqNoTemp;
    switch (questState) {
    case QST_STATE_BTL:
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprQuest, mQuestReqNo, reinterpret_cast<uintptr>(this), 2000, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
        static_cast<sSoundExt*>(sSound::getInstance())->requestStreamEx(prBtl, reqNo, reinterpret_cast<uintptr>(this), nullptr, nullptr);
        setQuestStqr(prBtl);
        mQuestReqNo = reqNo;
        break;
    case QST_STATE_ADV:
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprQuest, mQuestReqNo, reinterpret_cast<uintptr>(this), 2000, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
        static_cast<sSoundExt*>(sSound::getInstance())->requestStream(prBtl, 50, reinterpret_cast<uintptr>(this), nullptr, nullptr);
        setQuestStqr(prBtl);
        mQuestReqNo = 50;
        mbAdvQuest = true;
        break;
    case QST_STATE_WIN:
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprQuest, mQuestReqNo, reinterpret_cast<uintptr>(this), 2000, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
        setQuestStqr(nullptr);
        break;
    case QST_STATE_BTL_LOSE:
        pauseQuest();
        static_cast<sSoundExt*>(sSound::getInstance())->stopStream(mprQuest, mQuestReqNo, reinterpret_cast<uintptr>(this), sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
        static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mprQuest, 30, reinterpret_cast<uintptr>(this), nullptr, nullptr);
        break;
    case QST_STATE_BTL_REBORN:
        resumeBtl(prBtl, reqNo);
        static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mprQuest, 31, reinterpret_cast<uintptr>(this), nullptr, nullptr);
        break;
    case QST_STATE_BTL_REBORN_TO_PL:
        resumeBtl(prBtl, reqNo);
        break;
    }
    mQuestState[3] = mQuestState[2];
    mQuestState[2] = mQuestState[1];
    mQuestState[1] = mQuestState[0];
    mQuestState[0] = questState;
}

void sSoundManager::updateBtlBGMTemp() {
    mprBtlTemp = getBattleBgmResource();
    mBtlReqNoTemp = getNormalBattleBgmReqNo();
    mBtlWinReqNoTemp = getNoramlBattleOutroBgmReqNo();
    mBtlBGMTypeTemp = BTL_BGM_NONE;
    if (mIsQuest_222) {
        mBtlReqNoTemp = mQuestReqNoTemp;
    } else if (mIsEm_222) {
        mBtlBGMTypeTemp = BTL_BGM_ZAKO;
        u32 snum = mEmSetState.length();
        for (u32 scnt = 0; scnt < snum; scnt++) {
            cEmSetState* pem = mEmSetState[scnt];
            if (pem != nullptr && pem->mbBGMTarget) {
                mBtlReqNoTemp = pem->mEmReqNo;
                mBtlWinReqNoTemp = pem->mEmWinReqNo;
                if (pem->mprEm != nullptr) {
                    mprBtlTemp = pem->mprEm;
                }
                bool isOK = false;
                switch (pem->mEmRank) {
                case EM_RANK_ZAKO: mBtlBGMTypeTemp = BTL_BGM_ZAKO; isOK = true; break;
                case EM_RANK_ORG_ZAKO: mBtlBGMTypeTemp = BTL_BGM_ORG_ZAKO; break;
                case EM_RANK_ERO: mBtlBGMTypeTemp = BTL_BGM_ERO; isOK = true; break;
                case EM_RANK_ERO_BOSS: mBtlBGMTypeTemp = BTL_BGM_ERO; break;
                case EM_RANK_CMN_BOSS: mBtlBGMTypeTemp = BTL_BGM_CMN_BOSS; break;
                case EM_RANK_SBB_BOSS: mBtlBGMTypeTemp = BTL_BGM_SBB_BOSS; break;
                case EM_RANK_ORG_BOSS: mBtlBGMTypeTemp = BTL_BGM_ORG_BOSS; break;
                case EM_RANK_RARE:
                case EM_RANK_RARE_BOSS: mBtlBGMTypeTemp = BTL_BGM_RARE; break;
                case EM_RANK_SQRARE:
                case EM_RANK_SQRARE_BOSS: mBtlBGMTypeTemp = BTL_BGM_SQRARE; break;
                default: break;
                }
                if (!isOK) {
                    break;
                }
                if (isStageBgmUseBattle()) {
                    mBtlBGMTypeTemp = BTL_BGM_STG;
                    break;
                }
                u32 abilityBgm = getAbilityBgmReqNo();
                if (abilityBgm != 0xffffffff) {
                    mBtlBGMTypeTemp = BTL_BGM_ABILITY;
                    mBtlReqNoTemp = abilityBgm;
                    mBtlWinReqNoTemp = getNoramlBattleOutroBgmReqNo();
                    break;
                }
            }
        }
    }
}

u32 sSoundManager::getAbilityBgmReqNo() {
    // workaround
    const auto sSoundManager__getAbilityBgmReqNoCore = [](cContextInstHm* pContext) -> u32 {
        if (pContext != nullptr) {
            cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pContext);
            s32 val = -1;
            for (nAbility::ABILITY_SLOT slot = nAbility::ABILITY_SLOT_01; slot < nAbility::ABILITY_SLOT_END; slot = static_cast<nAbility::ABILITY_SLOT>(slot + 1)) {
                nAbility::ABILITY_ID id = nAbility::ABILITY_ID_NONE;
                s32 lv = 0;
                if (pInfo->getAbility(slot, id, lv)) {
                    for (u32 i = 0; i < 15; i++) {
                        if (id == sSoundManager::mBattleBgmChangeAbility[i]) {
                            if (pInfo->checkAbility(id, lv, val, 0)) {
                                return val;
                            }
                        }
                    }
                }
            }
        }
        return 0xFFFFFFFF;
    };
    cContextInstHm* pcontext = sContextManager::getInstance()->getContextMyPlayer();
    u32 reqNo = sSoundManager__getAbilityBgmReqNoCore(pcontext);
    if (reqNo == 0xFFFFFFFF) {
        if (sGame::getInstance()->mCharData.mCharData.mOption.mIsPartyBattleBGM) {
            pcontext = const_cast<cContextInstHm*>(sContextManager::getInstance()->getContextPartyLeader());
            reqNo = sSoundManager__getAbilityBgmReqNoCore(pcontext);
        }
    }
    return reqNo;
}

u32 sSoundManager::getStageBgmReqNo() {
    rSoundAreaInfo* prsar = getSAR();
    if (prsar != nullptr) {
        if (sQuestManagerExt::getInstance()->isChangeBgmIsland()) {
            mIsSecond = true;
            if (prsar->mIsSecond) {
                if (prsar->mIsAmb2) {
                    if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                        return prsar->mNightBgmNo2;
                    } else {
                        return prsar->mDayBgmNo2;
                    }
                } else {
                    return prsar->mBgmNo2;
                }
            } else {
                if (prsar->mIsAmb) {
                    if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                        return prsar->getNightBgmNo();
                    } else {
                        return prsar->getDayBgmNo();
                    }
                } else {
                    return prsar->getNormalBgmNo();
                }
            }
        } else {
            if (mIsSecond) {
                if (prsar->mIsSecond) {
                    if (prsar->mIsAmb2) {
                        if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                            return prsar->mNightBgmNo2;
                        } else {
                            return prsar->mDayBgmNo2;
                        }
                    } else {
                        return prsar->mBgmNo2;
                    }
                } else {
                    if (prsar->mIsAmb) {
                        if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                            return prsar->getNightBgmNo();
                        } else {
                            return prsar->getDayBgmNo();
                        }
                    } else {
                        return prsar->getNormalBgmNo();
                    }
                }
            } else {
                if (prsar->mIsAmb) {
                    if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                        return prsar->getNightBgmNo();
                    } else {
                        return prsar->getDayBgmNo();
                    }
                } else {
                    return prsar->getNormalBgmNo();
                }
            }
        }
    } else {
        return 0xFFFFFFFF;
    }
}

void sSoundManager::resumeBtl(rSoundStreamRequest* prBtl, u32 reqNo) {
    if (prBtl == nullptr || reqNo == 0xFFFFFFFFu) {
        flushBtl();
        return;
    }
    if (mprBtlPause == nullptr || mBtlReqNoPause == 0xFFFFFFFFu) {
        return;
    }
    if (mbBtlPauseNoBgm) {
        mbBtlPause = false;
        mbBtlPauseNoBgm = false;
    } else {
        if (prBtl != mprBtlPause || reqNo != mBtlReqNoPause) {
            flushBtl();
            return;
        }
        rSoundStreamRequest::Element* pelem = prBtl->getElement(reqNo);
        if (pelem == nullptr) {
            flushBtl();
            return;
        }
        const rSoundStreamRequest::SoundSource* psrc = pelem->mpSource;
        if (psrc == nullptr) {
            flushBtl();
            return;
        }
        s32 lend = psrc->getLoopEnd();
        if (lend < 0 || mBtlPausePos >= 0x36EE801u) {
            flushBtl();
            return;
        }
        if (mBtlPausePos + 0x17700u <= static_cast<u32>(lend)) {
            static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(mprBtlPause, mBtlReqNoPause, reinterpret_cast<const uintptr>(this), 2000u);
            if (mBtlPausePos != 0) {
                static_cast<sSoundExt*>(sSound::getInstance())->setPlayPos(mprBtlPause, mBtlReqNoPause, reinterpret_cast<const uintptr>(this), mBtlPausePos);
                mBtlPausePos = 0;
            }
            mbBtlPause = false;
        } else {
            flushBtl();
            return;
        }
    }
    if (mprBtlPause != nullptr) {
        mprBtlPause->release();
        mprBtlPause = nullptr;
    }
    mBtlReqNoPause = 0xFFFFFFFFu;
}

__attribute__((weak)) u32 sSoundManager::getEmState() {
    DDON_STUB("sSoundManager::getEmState")
    return {};
}

bool sSoundManager::cEmSetState::sort(const sSoundManager::cEmSetState* _a, const sSoundManager::cEmSetState* _b, u32 param) {
    if (_a == nullptr || _b == nullptr) {
        return false;
    }
    u32 rank_a = _a->mEmRank;
    u32 rank_b = _b->mEmRank;
    if (_a->mbDead) {
        rank_a = 1;
    } else if (_a->mbEscape) {
        rank_a = 2;
    }
    if (_b->mbDead) {
        rank_b = 1;
    } else if (_b->mbEscape) {
        rank_b = 2;
    }
    return rank_a <= rank_b;
}

u32 sSoundManager::getBattleInfoNum() const {
    return mEmSetState.mLength;
}

const uDDOModel* sSoundManager::getBattleInfoUnit(u32 index) const {
    if (index < mEmSetStateBtl.mLength) {
        if (mEmSetStateBtl.mpArray[index] != nullptr) {
            return mEmSetStateBtl[index]->mpuChr;
        }
    }
    return nullptr;
}

bool sSoundManager::isExistBattleStateEnemyId(u32 emID) {
    u32 num = mEmSetStateBtl.mLength;
    u32 v3_0;
    if (num == 0) {
        v3_0 = 0;
    } else {
        for (unsigned int i0_3 = 0;;) {
            MtObject* * t0 = mEmSetStateBtl.getBuffer();
            MtObject* t1 = t0[static_cast<int>(i0_3)];
            if (t1 != nullptr) {
                cEmSetState* pem = static_cast<cEmSetState*>(t1);
                uCharacter* t2 = pem->mpuChr;
                if (t2 != nullptr) {
                    u32 t3 = t2->getEnemyID();
                    if (emID == t3) {
                        v3_0 = (t3 & 0xFFFFFF00u) | 1u;
                        return static_cast<bool>(static_cast<unsigned char>(v3_0));
                    }
                }
            }
            if ((i0_3 + 1u) < num) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v3_0 = 0;
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_0));
}

u32 sSoundManager::getBattleStateAreaBossType() const {
    if (mEmSetStateBtl.mLength != 0) {
        u32 cnt = 0;
        do {
            cEmSetState* pem = static_cast<cEmSetState*>(mEmSetStateBtl.mpArray[cnt]);
            if (pem != nullptr) {
                if (pem->mpuChr != nullptr) {
                    if (pem->mpuChr->isAreaBoss()) {
                        return pem->mpuChr->getTargetType();
                    }
                }
            }
            cnt += 1u;
        } while (cnt < mEmSetStateBtl.mLength);
    }
    return 0;
}

sBattleState::SYS_BATTLE_STATE sSoundManager::getBattleState() const {
    return static_cast<sBattleState::SYS_BATTLE_STATE>(mBattleState);
}

MtObject* sSoundManager::cEmSetState::MyDTI::newInstance() const {
    return new (16u) sSoundManager::cEmSetState;
}

sSoundManager::cEmSetState::~cEmSetState() {
    if (mprEm == nullptr) {
        return;
    }
    mprEm->release();
    mprEm = nullptr;
}

void sSoundManager::cEmSetState::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mbBGMTarget", &mbBGMTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbDead", &mbDead, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbEscape", &mbEscape, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmRank", &mEmRank, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpuChr", reinterpret_cast<MtObject* *>(&mpuChr), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmReqNo", &mEmReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmWinReqNo", &mEmWinReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbWin", &mbWin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbAdv", &mbAdv, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbUseAdv", &mbUseAdv, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mprEm", "resource", static_cast<void*>(&mprEm), 0u, 0u);
}

void sSoundManager::stopBtl() {
    if (!mIsBtl_222) {
        return;
    }
    mIsBtl_222 = false;
    static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprBtl, mBtlReqNo, reinterpret_cast<uintptr>(this), 2000, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
    if (isStageBgmUseBattle()) {
        rSoundStreamRequest* prBtl = getStageBgmResource();
        u32 reqNo = getStageBgmReqNo();
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(prBtl, reqNo, reinterpret_cast<uintptr>(this), 2000, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
    }
    releaseBtl();
}

void sSoundManager::startFsmReq(u32 bgmType, u32 reqNo) {
    if (bgmType <= 4u) {
        if (((21u >> (bgmType & 31u)) & 1u) != 0) {
            if (mIsFsm_222) {
                mFsmState[0] = 4;
            }
            mIsFsm_222 = true;
            if (mprFsm != nullptr) {
                mprFsm->release();
                mprFsm = nullptr;
            }
            mFsmBgmType = bgmType;
            mFsmReqNoTemp = reqNo;
            if (mIsStage_222) {
                mIsStage_222 = false;
                static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
                releaseStg();
            }
            stopBtl();
        }
    }
}

void sSoundManager::startFsmReq(rSoundStreamRequest* pr, u32 reqNo) {
    if (pr == nullptr) {
        return;
    }
    if (mIsFsm_222) {
        mFsmState[0] = 4;
    }
    mIsFsm_222 = true;
    if (mprFsm != nullptr) {
        mprFsm->release();
        mprFsm = nullptr;
    }
    mFsmBgmType = 6;
    mprFsmTemp = pr;
    pr->addRef();
    mFsmReqNoTemp = reqNo;
    if (mIsStage_222) {
        mIsStage_222 = false;
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
        releaseStg();
    }
    stopBtl();
}

void sSoundManager::endFsmReq(bool isNotNormal) {
    mIsFsm_222 = false;
    static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprFsm, mFsmReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
    mFsmState[2] = 0;
    mFsmState[3] = 0;
    mFsmState[0] = 0;
    mFsmState[1] = 0;
    if (!isNotNormal) {
        if (!mIsStage_222) {
            mIsStage_222 = true;
            mprStg = nullptr;
            mStgState[2] = 0;
            mStgState[3] = 0;
            mStgState[0] = 0;
            mStgState[1] = 0;
            mStgReqNo = 0xFFFFFFFF;
            mStgBGMType = 0;
            mprStgTemp = nullptr;
            mStgReqNoTemp = 0xFFFFFFFF;
            mStgBGMTypeTemp = 0;
            mIsNPC_222 = false;
            mIsSecond = false;
            mIsBar_222 = false;
            mIsBase_222 = false;
            mIsJukeBox_222 = false;
            mIsJukeBoxChg = false;
            mprBar = nullptr;
            mBarPos.x = MtVector3::Zero.x;
            mBarPos.y = MtVector3::Zero.y;
            mBarPos.z = MtVector3::Zero.z;
            mBarPos.pad_ = 0.0f;
            mprBase = nullptr;
            mBaseReqNo = 0xFFFFFFFF;
            mprStgPause = nullptr;
            mStgReqNoPause = 0xFFFFFFFF;
            mbStgPause = false;
            mbStgPauseNoBgm = false;
            mStgPausePos = 0;
            mprCyclePause = nullptr;
            mCycleReqNoPause = 0xFFFFFFFF;
            mbCyclePause = false;
            mbCyclePauseNoBgm = false;
            mCyclePausePos = 0;
            mbFade = false;
            mprStgFade = nullptr;
            mStgReqNoFade = 0xFFFFFFFF;
            mbReq = false;
            mReqTimer = 0;
            mprStgArea = nullptr;
            mStgReqNoArea = 0xFFFFFFFF;
            mbAreaChg = false;
            if (sArea::getInstance()->mpArea[2] != nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getSoundTrigger() != nullptr) {
                    static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getSoundTrigger()->clearZoneHit();
                }
            }
        }
        if (!mIsBtl_222) {
            mIsBtl_222 = true;
            mBtlStateSndDying = 0;
            mprBtl = nullptr;
            mBtlStateSnd[2] = 0;
            mBtlStateSnd[3] = 0;
            mBtlStateSnd[0] = 0;
            mBtlStateSnd[1] = 0;
            mBtlReqNo = 0xFFFFFFFF;
            mBtlWinReqNo = 0xFFFFFFFF;
            mBtlBGMType = 0;
            mprBtlTemp = nullptr;
            mBtlReqNoTemp = 0xFFFFFFFF;
            mBtlWinReqNoTemp = 0xFFFFFFFF;
            mprBtlWin = nullptr;
            mbWin = false;
            mBtlBGMTypeTemp = 0;
            mbDeath = false;
            mbRebirth = false;
            mbHelp = false;
            mbAdv = false;
            mBtlReqNoWin = 0xFFFFFFFF;
            mBtlStgPausePos = 0;
            mprBtlPause = nullptr;
            mWinTimer = 0;
            mWinRno = 0;
            mBtlReqNoPause = 0xFFFFFFFF;
            mBtlPausePos = 0;
            mbBtlPause = false;
            mbBtlPauseNoBgm = false;
        }
    }
    if (mprFsm != nullptr) {
        mprFsm->release();
        mprFsm = nullptr;
    }
    if (mprFsmTemp != nullptr) {
        mprFsmTemp->release();
        mprFsmTemp = nullptr;
    }
    mFsmState[2] = 0;
    mFsmState[3] = 0;
    mFsmState[0] = 0;
    mFsmState[1] = 0;
    mprFsm = nullptr;
    mFsmReqNo = 0xFFFFFFFF;
    mprFsmTemp = nullptr;
    mFsmReqNoTemp = 0xFFFFFFFF;
    mFsmBgmType = 0;
}

void sSoundManager::startQuestReq(s32 reqNo, u32 resourceType, u32 bgmType) {
    if (resourceType <= 3u) {
        if (resourceType == 2) {
            if (mIsQuest_222) {
                mQuestState[0] = 4;
            }
            mIsQuest_222 = true;
            if (mIsStage_222) {
                mIsStage_222 = false;
                static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
                releaseStg();
            }
            stopBtl();
            if (mprQuest != nullptr) {
                mprQuest->release();
                mprQuest = nullptr;
            }
            mQuestBgmType = bgmType;
            mQuestReqNoTemp = static_cast<u32>(reqNo);
            mQuestResourceType = resourceType;
        }
    } else {
        if (mIsQuest_222) {
            mQuestState[0] = 4;
        }
        mIsQuest_222 = true;
        if (mIsStage_222) {
            mIsStage_222 = false;
            static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
            releaseStg();
        }
        stopBtl();
        if (mprQuest != nullptr) {
            mprQuest->release();
            mprQuest = nullptr;
        }
        mQuestBgmType = bgmType;
        mQuestReqNoTemp = static_cast<u32>(reqNo);
        mQuestResourceType = resourceType;
    }
}

void sSoundManager::endQuestReq(bool isNotNormal) {
    static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprQuest, mQuestReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
    mIsQuest_222 = false;
    if (mprQuest != nullptr) {
        mprQuest->release();
        mprQuest = nullptr;
    }
    mQuestState[2] = 0;
    mQuestState[3] = 0;
    mQuestState[0] = 0;
    mQuestState[1] = 0;
    mprQuest = nullptr;
    mQuestReqNo = 0xFFFFFFFF;
    mQuestReqNoTemp = 0xFFFFFFFF;
    mQuestResourceType = 2;
    mQuestBgmType = 0;
    mbAdvQuest = false;
    mprQuestPause = nullptr;
    mQuestReqNoPause = 0xFFFFFFFF;
    mQuestPausePos = 0;
    mbQuestPause = false;
    mbQuestPauseNoBgm = false;
    if (mIsEvent_222) {
        return;
    }
    if (isNotNormal) {
        return;
    }
    if (!mIsStage_222) {
        mIsStage_222 = true;
        mprStg = nullptr;
        mStgState[2] = 0;
        mStgState[3] = 0;
        mStgState[0] = 0;
        mStgState[1] = 0;
        mStgReqNo = 0xFFFFFFFF;
        mStgBGMType = 0;
        mprStgTemp = nullptr;
        mStgReqNoTemp = 0xFFFFFFFF;
        mStgBGMTypeTemp = 0;
        mIsNPC_222 = false;
        mIsSecond = false;
        mIsBar_222 = false;
        mIsBase_222 = false;
        mIsJukeBox_222 = false;
        mIsJukeBoxChg = false;
        mprBar = nullptr;
        mBarPos.x = MtVector3::Zero.x;
        mBarPos.y = MtVector3::Zero.y;
        mBarPos.z = MtVector3::Zero.z;
        mBarPos.pad_ = 0.0f;
        mprBase = nullptr;
        mBaseReqNo = 0xFFFFFFFF;
        mprStgPause = nullptr;
        mStgReqNoPause = 0xFFFFFFFF;
        mbStgPause = false;
        mbStgPauseNoBgm = false;
        mStgPausePos = 0;
        mprCyclePause = nullptr;
        mCycleReqNoPause = 0xFFFFFFFF;
        mbCyclePause = false;
        mbCyclePauseNoBgm = false;
        mCyclePausePos = 0;
        mbFade = false;
        mprStgFade = nullptr;
        mStgReqNoFade = 0xFFFFFFFF;
        mbReq = false;
        mReqTimer = 0;
        mprStgArea = nullptr;
        mStgReqNoArea = 0xFFFFFFFF;
        mbAreaChg = false;
        if (sArea::getInstance()->mpArea[2] != nullptr) {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getSoundTrigger() != nullptr) {
                static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getSoundTrigger()->clearZoneHit();
            }
        }
    }
    if (mIsBtl_222) {
        return;
    }
    mIsBtl_222 = true;
    mBtlStateSndDying = 0;
    mprBtl = nullptr;
    mBtlStateSnd[2] = 0;
    mBtlStateSnd[3] = 0;
    mBtlStateSnd[0] = 0;
    mBtlStateSnd[1] = 0;
    mBtlReqNo = 0xFFFFFFFF;
    mBtlWinReqNo = 0xFFFFFFFF;
    mBtlBGMType = 0;
    mprBtlTemp = nullptr;
    mBtlReqNoTemp = 0xFFFFFFFF;
    mBtlWinReqNoTemp = 0xFFFFFFFF;
    mprBtlWin = nullptr;
    mbWin = false;
    mBtlBGMTypeTemp = 0;
    mbDeath = false;
    mbRebirth = false;
    mbHelp = false;
    mbAdv = false;
    mBtlReqNoWin = 0xFFFFFFFF;
    mBtlStgPausePos = 0;
    mprBtlPause = nullptr;
    mWinTimer = 0;
    mWinRno = 0;
    mBtlReqNoPause = 0xFFFFFFFF;
    mBtlPausePos = 0;
    mbBtlPause = false;
    mbBtlPauseNoBgm = false;
}

void sSoundManager::startEventReq(bool on_stg, bool on_btl) {
    mIsEvent_222 = true;
    if (!on_stg) {
        if (mIsStage_222) {
            mIsStage_222 = false;
            static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
            releaseStg();
        }
    }
    if (!on_btl) {
        stopBtl();
    }
}

void sSoundManager::endEventReq(bool isNotNormal) {
    if (!mIsEvent_222) {
        return;
    }
    mIsEvent_222 = false;
    if (!mIsQuest_222) {
        if (!isNotNormal) {
            if (!mIsStage_222) {
                mIsStage_222 = true;
                mprStg = nullptr;
                mStgState[2] = 0;
                mStgState[3] = 0;
                mStgState[0] = 0;
                mStgState[1] = 0;
                mStgReqNo = 0xFFFFFFFF;
                mStgBGMType = 0;
                mprStgTemp = nullptr;
                mStgReqNoTemp = 0xFFFFFFFF;
                mStgBGMTypeTemp = 0;
                mIsNPC_222 = false;
                mIsSecond = false;
                mIsBar_222 = false;
                mIsBase_222 = false;
                mIsJukeBox_222 = false;
                mIsJukeBoxChg = false;
                mprBar = nullptr;
                mBarPos.x = MtVector3::Zero.x;
                mBarPos.y = MtVector3::Zero.y;
                mBarPos.z = MtVector3::Zero.z;
                mBarPos.pad_ = 0.0f;
                mprBase = nullptr;
                mBaseReqNo = 0xFFFFFFFF;
                mprStgPause = nullptr;
                mStgReqNoPause = 0xFFFFFFFF;
                mbStgPause = false;
                mbStgPauseNoBgm = false;
                mStgPausePos = 0;
                mprCyclePause = nullptr;
                mCycleReqNoPause = 0xFFFFFFFF;
                mbCyclePause = false;
                mbCyclePauseNoBgm = false;
                mCyclePausePos = 0;
                mbFade = false;
                mprStgFade = nullptr;
                mStgReqNoFade = 0xFFFFFFFF;
                mbReq = false;
                mReqTimer = 0;
                mprStgArea = nullptr;
                mStgReqNoArea = 0xFFFFFFFF;
                mbAreaChg = false;
                if (sArea::getInstance()->mpArea[2] != nullptr) {
                    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getSoundTrigger() != nullptr) {
                        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getSoundTrigger()->clearZoneHit();
                    }
                }
            }
            if (!mIsBtl_222) {
                mIsBtl_222 = true;
                mBtlStateSndDying = 0;
                mprBtl = nullptr;
                mBtlStateSnd[2] = 0;
                mBtlStateSnd[3] = 0;
                mBtlStateSnd[0] = 0;
                mBtlStateSnd[1] = 0;
                mBtlReqNo = 0xFFFFFFFF;
                mBtlWinReqNo = 0xFFFFFFFF;
                mBtlBGMType = 0;
                mprBtlTemp = nullptr;
                mBtlReqNoTemp = 0xFFFFFFFF;
                mBtlWinReqNoTemp = 0xFFFFFFFF;
                mprBtlWin = nullptr;
                mbWin = false;
                mBtlBGMTypeTemp = 0;
                mbDeath = false;
                mbRebirth = false;
                mbHelp = false;
                mbAdv = false;
                mBtlReqNoWin = 0xFFFFFFFF;
                mBtlStgPausePos = 0;
                mprBtlPause = nullptr;
                mWinTimer = 0;
                mWinRno = 0;
                mBtlReqNoPause = 0xFFFFFFFF;
                mBtlPausePos = 0;
                mbBtlPause = false;
                mbBtlPauseNoBgm = false;
            }
        }
    }
    mEventState[2] = 0;
    mEventState[3] = 0;
    mEventState[0] = 0;
    mEventState[1] = 0;
}

void sSoundManager::startBarReq(rSoundStreamRequest* pRequest, u32 thisId, const MtVector3& pos) {
    mIsBar_222 = true;
    if (pRequest != mprBar) {
        if (mprBar != nullptr) {
            mprBar->release();
            mprBar = nullptr;
        }
        if (pRequest != nullptr) {
            pRequest->addRef();
        }
        mprBar = pRequest;
    }
    mBarPos.x = pos.x;
    mBarPos.y = pos.y;
    mBarPos.z = pos.z;
    mBarPos.pad_ = 0.0f;
}

void sSoundManager::endBarReq() {
    if (mprBar != nullptr) {
        mprBar->release();
        mprBar = nullptr;
    }
    mIsBar_222 = false;
}

void sSoundManager::startBaseReq(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    mIsBase_222 = true;
    if (pRequest != mprBase) {
        if (mprBase != nullptr) {
            mprBase->release();
            mprBase = nullptr;
        }
        if (pRequest != nullptr) {
            pRequest->addRef();
        }
        mprBase = pRequest;
    }
    mBaseReqNo = reqNo;
}

void sSoundManager::endBaseReq(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    if (mprBase != nullptr) {
        mprBase->release();
        mprBase = nullptr;
    }
    mIsBase_222 = false;
}

void sSoundManager::startJukeBox(u32 ability, u32 thisId, const MtVector3& pos) {
    if (mIsJukeBox_222) {
        if (mJukeBoxAbilityNo != ability) {
            mIsJukeBoxChg = true;
        }
    } else {
        mIsJukeBox_222 = true;
        mIsJukeBoxChg = false;
    }
    mJukeBoxAbilityNo = ability;
    mJukeBoxPos.x = pos.x;
    mJukeBoxPos.y = pos.y;
    mJukeBoxPos.z = pos.z;
    mJukeBoxPos.pad_ = 0.0f;
}

void sSoundManager::endJukeBox() {
    mIsJukeBox_222 = false;
    mIsJukeBoxChg = false;
}

void sSoundManager::reqAreaChg() {
    mbAreaChg = true;
}

u32 sSoundManager::getStgState() {
    if (mBtlStateSnd[0] == 0) {
        if (!mIsEvent_222) {
            if (mIsBar_222) {
                return static_cast<u32>(!static_cast<sSoundExt*>(sSound::getInstance())->checkStreamVoice(mprStg, mStgReqNo) ? 11 : 3);
            } else {
                rSoundAreaInfo* t0 = getSAR();
                if (t0 != nullptr) {
                    if (t0->isCycleStage()) {
                        if (mbCycleZone && sQuestManagerExt::getInstance()->isCycleContentsHolding()) {
                            return 9;
                        }
                    }
                }
                if (!mIsBase_222) {
                    if (mIsJukeBox_222) {
                        if (mIsJukeBoxChg) {
                            return 5;
                        } else {
                            return 4;
                        }
                    } else {
                        if (mIsNPC_222) {
                            return 6;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    return 2;
                }
            }
        } else {
            return 7;
        }
    } else {
        return 10;
    }
}

void sSoundManager::updateStgBGMTemp() {
    mprStgTemp = getStageBgmResource();
    mStgReqNoTemp = getStageBgmReqNo();
    mStgBGMTypeTemp = STG_BGM_NORMAL;
    if (mIsBar_222) {
        static const u32 reqTbl[5] = {50, 51, 52, 53, 54};
        u32 index = 0;
        for (u32 i = 0; i < 5; i++) {
            if (mBarReqNoIndex == reqTbl[i]) {
                index = i;
            }
        }
        mprStgTemp = mprBar;
                index += MtRandom::instance.randomU32() % 3 + 1;
        mStgReqNoTemp = reqTbl[index % 5];
        mStgBGMTypeTemp = STG_BGM_BAR;
    } else if (isCycle()) {
        mprStgTemp = static_cast<sSoundExt*>(sSound::getInstance())->getEventBgmResource();
        rSoundAreaInfo* prsar = getSAR();
        if (prsar != nullptr) {
            mStgReqNoTemp = prsar->getCycleBgmNo();
        }
        mStgBGMTypeTemp = STG_BGM_CYCLE;
    } else if (mIsBase_222) {
        mprStgTemp = mprBase;
        mStgReqNoTemp = mBaseReqNo;
        mStgBGMTypeTemp = STG_BGM_BASE;
    } else if (mIsJukeBox_222) {
        mprStgTemp = mprBattle;
        mStgReqNoTemp = getAbilityBgmReqNo(mJukeBoxAbilityNo);
        mStgBGMTypeTemp = STG_BGM_JUKEBOX;
    }
}

void sSoundManager::resumeCycle(rSoundStreamRequest* prStg, u32 reqNo) {
    if (prStg != nullptr) {
        if (reqNo != 0xFFFFFFFFu) {
            if (mbCyclePauseNoBgm) {
                mbCyclePause = false;
                mbCyclePauseNoBgm = false;
                if (mprCyclePause != nullptr) {
                    mprCyclePause->release();
                    mprCyclePause = nullptr;
                }
                mCycleReqNoPause = 0xFFFFFFFF;
            } else {
                if (prStg == mprCyclePause) {
                    if (mCycleReqNoPause == reqNo) {
                        static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                        if (mCyclePausePos != 0) {
                            static_cast<sSoundExt*>(sSound::getInstance())->setPlayPos(mprCyclePause, mCycleReqNoPause, reinterpret_cast<const uintptr>(this), mCyclePausePos);
                            mCyclePausePos = 0;
                        }
                        mbCyclePause = false;
                        if (mprCyclePause != nullptr) {
                            mprCyclePause->release();
                            mprCyclePause = nullptr;
                        }
                        mCycleReqNoPause = 0xFFFFFFFF;
                    } else {
                        if (mprStgPause != nullptr) {
                            if (mStgReqNoPause != 0xFFFFFFFFu) {
                                mbStgPause = false;
                                mbStgPauseNoBgm = false;
                                mprStgPause->release();
                                mprStgPause = nullptr;
                                mStgReqNoPause = 0xFFFFFFFF;
                                mStgPausePos = 0;
                            }
                        }
                        static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                    }
                } else {
                    if (mprStgPause != nullptr) {
                        if (mStgReqNoPause != 0xFFFFFFFFu) {
                            mbStgPause = false;
                            mbStgPauseNoBgm = false;
                            mprStgPause->release();
                            mprStgPause = nullptr;
                            mStgReqNoPause = 0xFFFFFFFF;
                            mStgPausePos = 0;
                        }
                    }
                    static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                }
            }
        } else {
            if (mprCyclePause != nullptr) {
                if (mCycleReqNoPause != 0xFFFFFFFFu) {
                    mbCyclePause = false;
                    mbCyclePauseNoBgm = false;
                    mprCyclePause->release();
                    mprCyclePause = nullptr;
                    mCycleReqNoPause = 0xFFFFFFFF;
                    mCyclePausePos = 0;
                }
            }
        }
    } else {
        if (mprCyclePause != nullptr) {
            if (mCycleReqNoPause != 0xFFFFFFFFu) {
                mbCyclePause = false;
                mbCyclePauseNoBgm = false;
                mprCyclePause->release();
                mprCyclePause = nullptr;
                mCycleReqNoPause = 0xFFFFFFFF;
                mCyclePausePos = 0;
            }
        }
    }
}

void sSoundManager::resumeStg(rSoundStreamRequest* prStg, u32 reqNo) {
    if (prStg == nullptr || reqNo == 0xFFFFFFFFu) {
        flushStg();
    } else if (mbStgPauseNoBgm) {
        mbStgPause = false;
        mbStgPauseNoBgm = false;
        if (mprStgPause != nullptr) {
            mprStgPause->release();
            mprStgPause = nullptr;
        }
        mStgReqNoPause = 0xFFFFFFFFu;
    } else if (prStg != mprStgPause || mStgReqNoPause != reqNo) {
        flushStg();
        static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
    } else {
        static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
        if (mStgPausePos != 0) {
            static_cast<sSoundExt*>(sSound::getInstance())->setPlayPos(mprStgPause, mStgReqNoPause, reinterpret_cast<const uintptr>(this), mStgPausePos);
            mStgPausePos = 0;
        }
        mbStgPause = false;
        if (mprStgPause != nullptr) {
            mprStgPause->release();
            mprStgPause = nullptr;
        }
        mStgReqNoPause = 0xFFFFFFFFu;
    }
}

rSoundAreaInfo* sSoundManager::getSAR() {
    if (sArea::getInstance()->getArea(2) == nullptr) {
        return nullptr;
    }
    MtVector3 pos(MtVector3::Zero);
    if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isLestaniaStage()) {
        return static_cast<sSoundExt*>(sSound::getInstance())->getSAR(pos);
    }
    uStageJointCtrl* pStageJointCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->mpStageJointCtrl;
    if (pStageJointCtrl == nullptr) {
        return static_cast<sSoundExt*>(sSound::getInstance())->getSAR(pos);
    }
    uHuman* pupl = sPlayerManager::getInstance()->getMyPlayer();
    if (pupl != nullptr) {
        pos = pupl->getWorldPos();
        return static_cast<sSoundExt*>(sSound::getInstance())->getSAR(pos);
    }
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    MtVector3 ang;
    static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStartPosAng(cContextInterface::getStartPosNo(pContext), pos, ang, 0);
    return static_cast<sSoundExt*>(sSound::getInstance())->getSAR(pos);
}

void sSoundManager::setCycleZone(bool v) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mbCycleZone = v;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

MtObject* sSoundManager::MyDTI::newInstance() const {
    return new (16u) sSoundManager;
}

void* sSoundManager::operator new(size_t sz, u32 align) {
    return sSoundManager::getAllocator()->memAlloc(sz, align, sSoundManager::DTI.getID());
}

sSoundManager::sSoundManager() {
    mpInstance = this;
    mb_222Mode = true;
    mprBattle = nullptr;
    init();
    mBarReqNoIndex = 0;
    mbCycleZone = false;
}

void sSoundManager::init() {
    mAmbType = sWeatherManager::WEATHER_PHASE_DAY;
    mFadeOutSpd = 2000;
    mpMusicNpc = nullptr;
    clear_222();
}

sSoundManager::~sSoundManager() {
}

void sSoundManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sSoundManager::reset() {
}

void sSoundManager::move() {
    move_222();
}

const MtDTI& sSoundManager::cEmSetState::getDTI() const {
    return sSoundManager::cEmSetState::DTI;
}

const MtDTI& sSoundManager::getDTI() const {
    return sSoundManager::DTI;
}

inline sSoundManager::cEmSetState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundManager::cEmSetState::MyDTI sSoundManager::cEmSetState::DTI("sSoundManager::cEmSetState", &::MtObject::DTI, 56ul, 0u, 0u);

inline sSoundManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundManager::MyDTI sSoundManager::DTI("sSoundManager", &::cSystem::DTI, 704ul, 0u, 0u);

template MtTypedArray<sSoundManager::cEmSetState>::~MtTypedArray();

