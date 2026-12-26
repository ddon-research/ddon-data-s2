// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "aStage.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aCharacterEdit.h"
#include "aGame.h"
#include "aLobby.h"
#include "aMenu.h"
#include "aTitle.h"
#include "cArcLoader.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cCaplinkContext.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCycleQuestManagerBase.h"
#include "cEndContentsManager.h"
#include "cEquipData.h"
#include "cItemParam.h"
#include "cMenuBase.h"
#include "cMenuBaseClan.h"
#include "cMenuEntryBoard.h"
#include "cNetBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cNetStorage.h"
#include "cOmControl.h"
#include "cPRTManager.h"
#include "cPlDeadFlow.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "cStageCtrl.h"
#include "cStageEpvCtrl.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "cZoneIndoorHandle.h"
#include "../../XFramework/cZoneLayout.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nLayout.h"
#include "nObjCondition.h"
#include "../../XFramework/nPhysicsSystem.h"
#include "../../generated/shared/nSound.constants.h"
#include "nStage.h"
#include "rArchiveListArray.h"
#include "rCameraParamList.h"
#include "../../XFramework/rCollision.h"
#include "rEventParam.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rLocationData.h"
#include "rMsgSet.h"
#include "../../XFramework/rNavigationMesh.h"
#include "rOccluderExt.h"
#include "rPlantTree.h"
#include "rScenario.h"
#include "../../XFramework/rScheduler.h"
#include "rSoundAreaInfo.h"
#include "rSoundAttributeSe.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "rStageConnect.h"
#include "rStageCustomPartsEx.h"
#include "rStageInfo.h"
#include "rStageList.h"
#include "rStartPos.h"
#include "rWaypoint.h"
#include "rWaypoint2.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "../../XFramework/sAI.h"
#include "sAIExt.h"
#include "sAIPawnNotice.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sCaplinkManager.h"
#include "sChat.h"
#include "sClanKyoten.h"
#include "../../XFramework/sCollision.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sCraftManager.h"
#include "sDDOMain.h"
#include "sDialogBase.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "sLightExt.h"
#include "../../XFramework/sMain.h"
#include "sMarker.h"
#include "sMenu.h"
#include "sMyRoom.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "../../XFramework/sOccluder.h"
#include "sOccluderExt.h"
#include "sOmManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sResource.h"
#include "sReward.h"
#include "sScenario.h"
#include "sScreenShot.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "sTutorialGuide.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "sZoneStatus.h"
#include "sZoneUnitCtrl.h"
#include "../../XFramework/uCamera.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uCustomSimSoftBody.h"
#include "uDDOModel.h"
#include "uFSMTask.h"
#include "../../XFramework/uFilter.h"
#include "uGUIBase.h"
#include "uGUIClock.h"
#include "uGUICredit.h"
#include "uGUIMapMini.h"
#include "uGUIQuickParty.h"
#include "uGUISystemMsg.h"
#include "uGUITutorialPop.h"
#include "uHuman.h"
#include "uLargeEnemyCamera.h"
#include "uPlayer.h"
#include "../../XFramework/uScheduler.h"
#include "uSkyFog.h"
#include "uSoundGenerator.h"
#include "uSoundOcclusion.h"
#include "uSoundTrigger.h"
#include "uStageCraftPawnCtrl.h"
#include "uStageField.h"
#include "uStageJoint.h"
#include "uStageMyRoom.h"
#include "uStageParts.h"
#include "uStageRevivalPawn.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using s32 = int;
extern s32 elf_keep_stage_list_1bea7a0[48] __asm__("_ZZN6aStage7isHouseEiE15keep_stage_list") __attribute__((visibility("hidden")));

const MtDTI& aStage::getDTI() const {
    return aStage::DTI;
}

aStage::aStage() : mStageType(0u), mPawnJoinTimer(0.0f), mTrueStageNo(-1), mpStageInfo(nullptr), mpScrSchdl(nullptr), mpFltrSchdl(nullptr), mprOCC(nullptr), mprStartPos(nullptr), mpStageConnect(nullptr), mJointAreaNoPl(-1), mStageMsgId(0u), mpStageMsgData(nullptr), mOldLoadPos(MtVector3::Zero), mIsEntryBoardJoin(false), mIsExecuteMenuJump(false), mEfcEpvZoneGene(cZoneLayout::INVALID_HANDLE), mpEffSchdl(nullptr), mpLanternSchdl(nullptr), mpSoundTrigger(nullptr), mpSoundGenerator(nullptr), mpSoundOcclusion(nullptr), mpFSMTaskCtrl(nullptr), mpWaypoint(nullptr), mpEventStream(nullptr), mpFSMEventMsgData(nullptr), mpLargeCamera(nullptr), mpStageJointCtrl(nullptr), mpStageFieldCtrl(nullptr), mpStagePartsCtrl(nullptr), mpStageRevivalPawn(nullptr), mpStageCraftPawnCtrl(nullptr), mpStageMyRoom(nullptr), mLocationTop(0u), mLoadingTimer(0.0f) {
    for (u32 i = 0; i < MOVE_PROFILE_NUM; i++) {
        mEffSbcHandle[i] = 0xffffffffu;
        mScrSbcHandle[i] = 0xffffffffu;
    }
    mArcTicket = sArchiveManager::INVALID_TICKET;
    mLotArcTicket = sArchiveManager::INVALID_TICKET;
    mEvArcTicket = sArchiveManager::INVALID_TICKET;
    mTelopArcTicket = sArchiveManager::INVALID_TICKET;
    mpGUIQuickParty = nullptr;
    mpGUIClock = nullptr;
    mpGUIMapMini = nullptr;
    mpGUICredit = nullptr;
    constructWeather();
    mpColorCorrectFilter = nullptr;
    constructSound();
    setJmpStatus(0);
    setJmpStageNo(-1);
    mbInitSound = false;
    mbInitFade = false;
    mbOmInitFlag = false;
    mbOmFadeInFlag = false;
    mbOmFadeInFlagEnd = false;
    mpJmpDTI = nullptr;
    mGuardData.mJmpPosNo = 0u;
    mJmpFadeType = 0u;
    mWarpStartPosNo = -1;
    mWarpType = WARP_TYPE_OUTPOST;
    mWarpWaitTimer = 0.0f;
    mWarpStartPos = MtVector3::Zero;
    mJumpToStageNo = -1;
    mJumpToPosNo = 0;
    mJumpSync = false;
    mEventBusy = false;
    mReqEventId = -1;
    mExecEventId = -1;
    mOldEventId = -1;
    mbFsmEvent = false;
    mbFsmEventPlay = false;
    mMoveOff.clear(true);
    mDrawOff.clear(true);
    memset(&mExecEventParam, 0, sizeof(mExecEventParam));
    mLoadNgFlag = false;
    mIsBase = false;
    mMsgLinkEditMax = 0;
    mMsgLinkEditValue = 0;
    mMsgLinkEditMin = 0;
    mMsgLinkSelectCursor = 0;
    mMsgLinkSettingCursor = 0;
    mOptionMenuCursor = 0;
    mMsgLinkRno = 0;
    mStatusDispRno = 0;
    mOptionRno = 0;
    mLastBaseId = 0u;
    mNowBaseId = 0u;
    mpReq = nullptr;
    mMemberListCursor = 0;
    mSaveNext = 0;
    mPauseRno = 0;
    mPauseMenuCursor = 0;
    mbFsmCancel = false;
    initGetAnnounce();
    clearStageFeature();
}

aStage::~aStage() {
    mMoveOff.deleteAll(true);
    mDrawOff.deleteAll(true);
    if (mpFSMEventMsgData != nullptr) {
        delete mpFSMEventMsgData;
        mpFSMEventMsgData = nullptr;
    }
    if (mpWaypoint != nullptr) {
        mpWaypoint->release();
        mpWaypoint = nullptr;
    }
    if (mpEventStream != nullptr) {
        mpEventStream->release();
        mpEventStream = nullptr;
    }
}

__attribute__((weak)) bool aStage::load() {
    DDON_STUB("aStage::load")
    return {};
}

__attribute__((weak)) void aStage::init() {
    DDON_STUB("aStage::init")
    /* stub */
}

__attribute__((weak)) void aStage::move() {
    DDON_STUB("aStage::move")
    /* stub */
}

MT_CTSTR aStage::getShaderSegment() {
    if (mTrueStageNo > 59) {
        return "root";
    } else {
        return this->cArea::getShaderSegment();
    }
}

bool aStage::isRnoMain() {
    return this->cArea::mRno0 == 1;
}

bool aStage::isRno0MainRno1Main() {
    if (static_cast<unsigned char>(this->cArea::mRno) == 1) {
        return (this->cArea::mRno & 0xFF00u) == 256;
    } else {
        return false;
    }
}

__attribute__((weak)) void aStage::move_init() {
    DDON_STUB("aStage::move_init")
    /* stub */
}

__attribute__((weak)) void aStage::move_main() {
    DDON_STUB("aStage::move_main")
    /* stub */
}

void aStage::move_to_lobby() {
    if (mGuardData.mJmpStatus == 0) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->convertStageIndex(200) > -1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(200u) != 0) {
                    mGuardData.mJmpStatus = 1;
                    mGuardData.mJmpStageNo = 200;
                    mGuardData.mJmpPosNo = 0;
                    mJmpFadeType = 0;
                    static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = false;
                    mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
                    if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                        if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(200)) {
                            mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                        }
                    }
                }
            } else {
                mGuardData.mJmpStatus = 1;
                mGuardData.mJmpStageNo = 200;
                mGuardData.mJmpPosNo = 0;
                mJmpFadeType = 0;
                static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = false;
                mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
                if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                    if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(200)) {
                        mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                    }
                }
            }
        }
    }
    this->cArea::mRno = 1;
}

void aStage::move_to_lobby_temple() {
    if (mGuardData.mJmpStatus == 0) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->convertStageIndex(201) > -1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(201u) != 0) {
                    mGuardData.mJmpStatus = 1;
                    mGuardData.mJmpStageNo = 201;
                    mGuardData.mJmpPosNo = 2;
                    mJmpFadeType = 0;
                    static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = false;
                    mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
                    if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                        if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(201)) {
                            mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                        }
                    }
                }
            } else {
                mGuardData.mJmpStatus = 1;
                mGuardData.mJmpStageNo = 201;
                mGuardData.mJmpPosNo = 2;
                mJmpFadeType = 0;
                static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = false;
                mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
                if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                    if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(201)) {
                        mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                    }
                }
            }
        }
    }
    this->cArea::mRno = 1;
}

void aStage::move_to_stage() {
    if (sDialogBase::getInstance()->isDialogExecute()) {
        return;
    }
    s32 t0 = mJumpToStageNo;
    if (t0 > -1) {
        if (mGuardData.mJmpStatus == 0) {
            s32 t1 = mJumpToPosNo;
            bool t2 = mJumpSync;
            if (static_cast<sAreaExt*>(sArea::getInstance())->convertStageIndex(t0) > -1) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(static_cast<u32>(t0)) != 0) {
                        mGuardData.mJmpStatus = 1;
                        mGuardData.mJmpStageNo = t0;
                        mGuardData.mJmpPosNo = static_cast<u32>(t1);
                        mJmpFadeType = 0;
                        static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = t2;
                        mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
                        if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                            if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(t0)) {
                                mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                            }
                        }
                    }
                } else {
                    mGuardData.mJmpStatus = 1;
                    mGuardData.mJmpStageNo = t0;
                    mGuardData.mJmpPosNo = static_cast<u32>(t1);
                    mJmpFadeType = 0;
                    static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = t2;
                    mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
                    if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                        if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(t0)) {
                            mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                        }
                    }
                }
            }
            this->cArea::mRno = 1;
        } else {
            this->cArea::mRno = 1;
        }
    }
}

__attribute__((weak)) void aStage::move_event() {
    DDON_STUB("aStage::move_event")
    /* stub */
}

__attribute__((weak)) void aStage::move_event_fsm() {
    DDON_STUB("aStage::move_event_fsm")
    /* stub */
}

__attribute__((weak)) void aStage::move_fade() {
    DDON_STUB("aStage::move_fade")
    /* stub */
}

void aStage::move_warp() {
    // Approximate from the ELF
    switch ((this->cArea::mRno >> 8) & 255u) {
        case 0:
        {
            if (mWarpStartPosNo > -1) {
                sGame::getInstance()->mDisableActionPlayer = true;
                mWarpWaitTimer = 0.0f;
                if (sGame::getInstance()->isFadeOut()) {
                    sFlag::getInstance()->setFlag(4u, 9u, true, true, false);
                } else {
                    sGame::getInstance()->fadeOut(15.0f, 0u);
                    if ((mWarpType & -2) != 2) {
                        sFlag::getInstance()->setFlag(4u, 9u, true, true, false);
                    } else {
                        mWarpWaitTimer = sMain::getInstance()->getFps();
                        sFlag::getInstance()->setFlag(4u, 9u, true, true, false);
                    }
                }
                this->cArea::mRno = this->cArea::mRno0 | 256u;
            } else {
                this->cArea::mRno = 1;
            }
            break;
        }
        case 1:
        {
            if (sGame::getInstance()->isFadeEnd()) {
                warpPlPos(static_cast<u32>(mWarpStartPosNo));
                this->cArea::mRno = this->cArea::mRno0 | 512u;
            }
            break;
        }
        case 2:
        {
            if (getStageJointCtrl() == nullptr) {
                if (getStageFieldCtrl() != nullptr) {
                    if (getStageFieldCtrl()->isSetup()) {
                        if (getStagePartsCtrl() != nullptr) {
                            if (getStagePartsCtrl()->isSetup()) {
                                if (mWarpType == 2) {
                                    this->cArea::mRno = this->cArea::mRno0 | 768u;
                                } else {
                                    sOmManager::getInstance()->startStageInit();
                                    this->cArea::mRno = this->cArea::mRno0 | 768u;
                                }
                            }
                        } else {
                            if (mWarpType == 2) {
                                this->cArea::mRno = this->cArea::mRno0 | 768u;
                            } else {
                                sOmManager::getInstance()->startStageInit();
                                this->cArea::mRno = this->cArea::mRno0 | 768u;
                            }
                        }
                    }
                } else {
                    if (getStagePartsCtrl() != nullptr) {
                        if (getStagePartsCtrl()->isSetup()) {
                            if (mWarpType == 2) {
                                this->cArea::mRno = this->cArea::mRno0 | 768u;
                            } else {
                                sOmManager::getInstance()->startStageInit();
                                this->cArea::mRno = this->cArea::mRno0 | 768u;
                            }
                        }
                    } else {
                        if (mWarpType == 2) {
                            this->cArea::mRno = this->cArea::mRno0 | 768u;
                        } else {
                            sOmManager::getInstance()->startStageInit();
                            this->cArea::mRno = this->cArea::mRno0 | 768u;
                        }
                    }
                }
            } else {
                if (getStageJointCtrl()->isSetup()) {
                    if (getStageFieldCtrl() != nullptr) {
                        if (getStageFieldCtrl()->isSetup()) {
                            if (getStagePartsCtrl() != nullptr) {
                                if (getStagePartsCtrl()->isSetup()) {
                                    if (mWarpType == 2) {
                                        this->cArea::mRno = this->cArea::mRno0 | 768u;
                                    } else {
                                        sOmManager::getInstance()->startStageInit();
                                        this->cArea::mRno = this->cArea::mRno0 | 768u;
                                    }
                                }
                            } else {
                                if (mWarpType == 2) {
                                    this->cArea::mRno = this->cArea::mRno0 | 768u;
                                } else {
                                    sOmManager::getInstance()->startStageInit();
                                    this->cArea::mRno = this->cArea::mRno0 | 768u;
                                }
                            }
                        }
                    } else {
                        if (getStagePartsCtrl() != nullptr) {
                            if (getStagePartsCtrl()->isSetup()) {
                                if (mWarpType == 2) {
                                    this->cArea::mRno = this->cArea::mRno0 | 768u;
                                } else {
                                    sOmManager::getInstance()->startStageInit();
                                    this->cArea::mRno = this->cArea::mRno0 | 768u;
                                }
                            }
                        } else {
                            if (mWarpType == 2) {
                                this->cArea::mRno = this->cArea::mRno0 | 768u;
                            } else {
                                sOmManager::getInstance()->startStageInit();
                                this->cArea::mRno = this->cArea::mRno0 | 768u;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 3:
        {
            sFlag::getInstance()->setFlag(6u, 9u, true, true, false);
            f32 t0 = mWarpWaitTimer;
            f32 t1 = sMain::getInstance()->mDeltaTime;
            mWarpWaitTimer = t0 - t1;
            if (mWarpType == 2) {
                uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
                if (pPl != nullptr) {
                    if (pPl->isEnable()) {
                        if (mWarpType == 3) {
                            MtVector3 frame72(sWorldOffset::getInstance()->getOffsetPos(mWarpStartPos));
                            pPl->resetPos(frame72);
                            if (isSplitSbc(frame72)) {
                                if (mWarpWaitTimer > 0.0f) {
                                } else {
                                    this->cArea::mRno = this->cArea::mRno0 | 1024u;
                                }
                            }
                        } else {
                            if (mWarpWaitTimer > 0.0f) {
                            } else {
                                this->cArea::mRno = this->cArea::mRno0 | 1024u;
                            }
                        }
                    } else {
                        if (mWarpWaitTimer > 0.0f) {
                        } else {
                            this->cArea::mRno = this->cArea::mRno0 | 1024u;
                        }
                    }
                } else {
                    if (mWarpWaitTimer > 0.0f) {
                    } else {
                        this->cArea::mRno = this->cArea::mRno0 | 1024u;
                    }
                }
            } else {
                bool t2 = sOmManager::getInstance()->isStageInitOK();
                uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
                if (pPl != nullptr) {
                    if (pPl->isEnable()) {
                        if (mWarpType == 3) {
                            MtVector3 frame72(sWorldOffset::getInstance()->getOffsetPos(mWarpStartPos));
                            pPl->resetPos(frame72);
                            if (isSplitSbc(frame72)) {
                                if (!(!t2 || (mWarpWaitTimer > 0.0f))) {
                                    this->cArea::mRno = this->cArea::mRno0 | 1024u;
                                }
                            }
                        } else {
                            if (!(!t2 || (mWarpWaitTimer > 0.0f))) {
                                this->cArea::mRno = this->cArea::mRno0 | 1024u;
                            }
                        }
                    } else {
                        if (!(!t2 || (mWarpWaitTimer > 0.0f))) {
                            this->cArea::mRno = this->cArea::mRno0 | 1024u;
                        }
                    }
                } else {
                    if (!(!t2 || (mWarpWaitTimer > 0.0f))) {
                        this->cArea::mRno = this->cArea::mRno0 | 1024u;
                    }
                }
            }
            break;
        }
        case 4:
        {
            sGame::getInstance()->fadeIn(15.0f, 0u);
            mIsExecuteMenuJump = false;
            if (static_cast<sCameraExt*>(sCamera::getInstance())->mPhotoMode) {
                mWarpStartPosNo = -1;
                mWarpType = 0;
                mWarpWaitTimer = 0.0f;
            } else {
                sGame::getInstance()->mDisableActionPlayer = false;
                mWarpStartPosNo = -1;
                mWarpType = 0;
                mWarpWaitTimer = 0.0f;
            }
            sFlag::getInstance()->setFlag(4u, 9u, false, true, false);
            mbOmFadeInFlagEnd = false;
            this->cArea::mRno = 1;
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void aStage::move_menu_warp() {
    DDON_STUB("aStage::move_menu_warp")
    /* stub */
}

void aStage::moveMain() {
    if (mRno1 < 3) {
        if (!static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->isPlayEnd() &&
            !static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->isPlayEnd() &&
            !static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayEnd()) {
            bool result = mPlDeadFlow.move();
            if (!result) {
                setRno1(4, 0);
            }
        }
    }
    switch (mRno1) {
    case 0:
        setRno1(1, 0);
    case 1:
        execGameMenuOpen();
        if (!execGameMenuMsg()) {
            execDbgGameMenu();
        }
        if (isJointStage()) {
            uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
            if (pPl != nullptr) {
                MtVector3 pos = sWorldOffset::getInstance()->getRealPos(pPl->getWorldPos());
                mJointAreaNoPl = getJointAreaNo(pos);
            }
        }
        break;
    case 2:
        movePause();
        break;
    case 4:
        moveGameover();
        break;
    }
}

void aStage::execGameMenuOpen() {
    if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_GAME_MENU, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_SC_MULTI, nKeyCustom::GET_ON, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
            sGUI* t0 = sGUI::getInstance();
            if (static_cast<sGUIExt*>(t0)->mSCM.mReqMenuIdSCM == 0xFFFFFFFFu) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 26620) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sGUI::getInstance()) + 26620)) & 254;
                return;
            }
            static_cast<sGUIExt*>(t0)->moveMenuUIF();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->moveMenuUIF();
        }
    } else {
        sGUI* t0 = sGUI::getInstance();
        if (static_cast<sGUIExt*>(t0)->mSCM.mReqMenuIdSCM == 0xFFFFFFFFu) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 26620) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sGUI::getInstance()) + 26620)) & 254;
            return;
        }
        static_cast<sGUIExt*>(t0)->moveMenuUIF();
    }
    sGUI* v2_0;
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuOpenEnable(true)) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getSCMReqMenuIdSCM() == 0xFFFFFFFFu) {
            sGUIExt::ANNOUNCE_TYPE t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getReqTutorialAnnounceType();
            switch (static_cast<unsigned int>(t1 - 1)) {
                case 0:
                {
                    static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUITutorialPop::DTI));
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu() == nullptr) {
                        v2_0 = sGUI::getInstance();
                    } else {
                        const MtDTI& t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu()->getDTI();
                        MT_CTSTR v0_1 = uGUITutorialPop::DTI.mName;
                        for (const MtDTI* v0_0 = &t2;;) {
                            if (v0_1 == v0_0->mName) {
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu()) + 2272) = sTutorialGuide::getInstance()->getDispGuideNo();
                                static_cast<sGUIExt*>(sGUI::getInstance())->mIsTutorialPopFromTA = true;
                                return;
                            } else {
                                if (v0_0->mpParent != nullptr) {
                                    v0_0 = v0_0->mpParent;
                                } else {
                                    break;
                                }
                            }
                        }
                        v2_0 = sGUI::getInstance();
                    }
                    break;
                }
                case 1:
                {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardReadyWaitAnnounce = false;
                    static_cast<sGUIExt*>(sGUI::getInstance())->setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE_ENTRY_BOARD, false);
                    static_cast<sGUIExt*>(sGUI::getInstance())->createGameMenu(0xFFFFFFFFu, 14, 0u);
                    return;
                }
                case 2:
                {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->mIsQuickMatchReadyWaitAnnounce = false;
                    static_cast<sGUIExt*>(sGUI::getInstance())->setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE_QUICK_PARTY, false);
                    static_cast<sGUIExt*>(sGUI::getInstance())->createGameMenu(0xFFFFFFFFu, 13, 0u);
                    return;
                }
                case 3:
                {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->mIsPartyInvitedAnnounce = false;
                    static_cast<sGUIExt*>(sGUI::getInstance())->setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE_INVITE, false);
                    static_cast<sGUIExt*>(sGUI::getInstance())->createGameMenu(0xFFFFFFFFu, 0, 0u);
                    return;
                }
                case 4:
                {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->mJoinPartyWaitAnnounce = false;
                    static_cast<sGUIExt*>(sGUI::getInstance())->setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE_INVITE_MEMBER, false);
                    static_cast<sGUIExt*>(sGUI::getInstance())->createGameMenu(0xFFFFFFFFu, 12, 0u);
                    return;
                }
                case 5:
                {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryInviteAnnounce = false;
                    static_cast<sGUIExt*>(sGUI::getInstance())->setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE_INVITE_ENTRY, false);
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getEntryInviteIdRecent() > -1) {
                        sGUI* t3 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t3)->createGameMenu(0xFFFFFFFFu, 39, static_cast<u32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getEntryInviteIdRecent()));
                        return;
                    } else {
                        return;
                    }
                    break;
                }
                default:
                {
                    static_cast<sGUIExt*>(sGUI::getInstance())->createGameMenu(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sGUI::getInstance()) + 24032), -1, 0u);
                    return;
                }
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->createGameMenu(static_cast<sGUIExt*>(sGUI::getInstance())->getSCMReqMenuIdSCM(), -1, 0u);
            return;
        }
    } else {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sGUI::getInstance()) + 26620) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sGUI::getInstance()) + 26620)) & 254;
        return;
    }
    static_cast<sGUIExt*>(v2_0)->mIsTutorialPopFromTA = true;
}

bool aStage::execGameMenuMsg() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getEndSelectGameMenu() != 0) {
        switch (static_cast<sGUIExt*>(sGUI::getInstance())->getEndSelectGameMenu() - 1u) {
            case 0:
            {
                this->cArea::mRno = 2;
                static_cast<sGUIExt*>(sGUI::getInstance())->initGameMenuEndSelect();
                return true;
            }
            case 2:
            {
                this->cArea::mRno = 5;
                static_cast<sGUIExt*>(sGUI::getInstance())->initGameMenuEndSelect();
                return true;
            }
            case 3:
            {
                this->cArea::mRno = 7;
                static_cast<sGUIExt*>(sGUI::getInstance())->initGameMenuEndSelect();
                return true;
            }
            case 4:
            {
                if (mGuardData.mJmpStatus == 0) {
                    mIsExecuteMenuJump = true;
                    mGuardData.mJmpStatus = 3;
                }
                static_cast<sGUIExt*>(sGUI::getInstance())->initGameMenuEndSelect();
                return true;
            }
            default:
            {
                static_cast<sGUIExt*>(sGUI::getInstance())->initGameMenuEndSelect();
                return true;
            }
        }
    } else {
        return false;
    }
}

void aStage::execDbgGameMenu() {
}

void aStage::moveGameover() {
    if (((this->cArea::mRno >> 16) & 255u) != 2) {
        if (((this->cArea::mRno >> 16) & 255u) == 1) {
            this->cArea::mRno = static_cast<u32>(static_cast<unsigned short>(this->cArea::mRno) | 131072);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReturnLocation();
        } else {
            if (((this->cArea::mRno >> 16) & 255u) == 0) {
                this->cArea::mRno = static_cast<u32>(static_cast<unsigned short>(this->cArea::mRno) | 65536);
            }
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[449] != sNetworkExt::NET_STAT_REQ) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[449] == sNetworkExt::NET_STAT_ERROR) {
                this->cArea::mRno = 3;
                sGame::getInstance()->mIsGameOverLobby = true;
            } else {
                if (mGuardData.mJmpStatus == 0) {
                    s32 t0 = sGame::getInstance()->getReturnStageNo();
                    s32 t1 = sGame::getInstance()->getReturnStartPosNo();
                    if (static_cast<sAreaExt*>(sArea::getInstance())->convertStageIndex(t0) > -1) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(static_cast<u32>(t0)) != 0) {
                                mGuardData.mJmpStatus = 1;
                                mGuardData.mJmpStageNo = t0;
                                mGuardData.mJmpPosNo = static_cast<u32>(t1);
                                mJmpFadeType = 0;
                                static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = false;
                                mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
                                if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                                    if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(t0)) {
                                        mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                                    }
                                }
                            }
                        } else {
                            mGuardData.mJmpStatus = 1;
                            mGuardData.mJmpStageNo = t0;
                            mGuardData.mJmpPosNo = static_cast<u32>(t1);
                            mJmpFadeType = 0;
                            static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = false;
                            mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
                            if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                                if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(t0)) {
                                    mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                                }
                            }
                        }
                    }
                    sGame::getInstance()->mIsGameOverLobby = true;
                    this->cArea::mRno2 = 3;
                    this->cArea::mRno3 = 0;
                } else {
                    sGame::getInstance()->mIsGameOverLobby = true;
                    this->cArea::mRno2 = 3;
                    this->cArea::mRno3 = 0;
                }
            }
        }
    }
}

__attribute__((weak)) void aStage::final() {
    DDON_STUB("aStage::final")
    /* stub */
}

const MtDTI& aStage::getParentType() {
    return aGame::DTI;
}

void aStage::createProperty(MtPropertyList& s) {
    this->cArea::createProperty(s);
}

__attribute__((weak)) void aStage::createGUIUnit() {
    DDON_STUB("aStage::createGUIUnit")
    /* stub */
}

s32 aStage::getNextStage() {
    if (static_cast<unsigned int>(getJmpStatus() - 1) <= 1) {
        return getJmpStageNo();
    } else {
        if (getJmpStatus() == 0) {
            if (isInit()) {
                return mTrueStageNo;
            } else {
                return sGame::getInstance()->getReqStageNo();
            }
        } else {
            return -1;
        }
    }
}

void aStage::setRno(u8 r0, u8 r1) {
    this->cArea::mRno = static_cast<u32>(r0 | (r1 * 256));
}

void aStage::setRno1(u8 r1, u8 r2) {
    this->cArea::mRno = (this->cArea::mRno0 | (r1 * 256)) | (r2 * 65536);
}

void aStage::updatePtr() {
    mStageEpvCtrl.updatePtr();
    uScheduler* v0_0;
    if (mpLightSchdl == nullptr) {
        v0_0 = nullptr;
    } else {
        if (mpLightSchdl->isEnable()) {
            v0_0 = mpLightSchdl;
        } else {
            mpLightSchdl = nullptr;
            v0_0 = nullptr;
        }
    }
    if (mpGUIQuickParty != nullptr) {
        if (!mpGUIQuickParty->isEnable()) {
            mpGUIQuickParty = nullptr;
        }
    }
    if (mpScrSchdl != nullptr) {
        if (!mpScrSchdl->isEnable()) {
            mpScrSchdl = nullptr;
        }
    }
    if (mpFltrSchdl != nullptr) {
        if (!mpFltrSchdl->isEnable()) {
            mpFltrSchdl = nullptr;
        }
    }
    if (mpEffSchdl != nullptr) {
        if (!mpEffSchdl->isEnable()) {
            mpEffSchdl = nullptr;
        }
    }
    if (mpLanternSchdl != nullptr) {
        if (!mpLanternSchdl->isEnable()) {
            mpLanternSchdl = nullptr;
        }
    }
    if (v0_0 != nullptr) {
        if (!v0_0->isEnable()) {
            mpLightSchdl = nullptr;
        }
    }
    if (mpStageJointCtrl != nullptr) {
        if (!mpStageJointCtrl->isEnable()) {
            mpStageJointCtrl = nullptr;
        }
    }
    if (mpStageFieldCtrl != nullptr) {
        if (!mpStageFieldCtrl->isEnable()) {
            mpStageFieldCtrl = nullptr;
        }
    }
    if (mpStagePartsCtrl != nullptr) {
        if (!mpStagePartsCtrl->isEnable()) {
            mpStagePartsCtrl = nullptr;
        }
    }
    if (mpStageRevivalPawn != nullptr) {
        if (!mpStageRevivalPawn->isEnable()) {
            mpStageRevivalPawn = nullptr;
        }
    }
    if (mpStageCraftPawnCtrl != nullptr) {
        if (!mpStageCraftPawnCtrl->isEnable()) {
            mpStageCraftPawnCtrl = nullptr;
        }
    }
    if (mpStageMyRoom != nullptr) {
        if (!mpStageMyRoom->isEnable()) {
            mpStageMyRoom = nullptr;
        }
    }
    if (mpSoundTrigger != nullptr) {
        if (!mpSoundTrigger->isEnable()) {
            mpSoundTrigger = nullptr;
        }
    }
    if (mpSoundOcclusion != nullptr) {
        if (!mpSoundOcclusion->isEnable()) {
            mpSoundOcclusion = nullptr;
        }
    }
    if (mpSoundGenerator != nullptr) {
        if (!mpSoundGenerator->isEnable()) {
            mpSoundGenerator = nullptr;
        }
    }
    if (mpColorCorrectFilter != nullptr) {
        if (!mpColorCorrectFilter->isEnable()) {
            mpColorCorrectFilter = nullptr;
        }
    }
    if (mpLargeCamera != nullptr) {
        if (!mpLargeCamera->isEnable()) {
            mpLargeCamera = nullptr;
        }
    }
}

__attribute__((weak)) void aStage::initStageArchive(s32 stgNo) {
    DDON_STUB("aStage::initStageArchive")
    /* stub */
}

bool aStage::isLoadStageArchive() {
    if (mpStageInfo != nullptr) {
        if ((mLotArcTicket != (sArchiveManager::INVALID_TICKET)) && !sArchiveManager::getInstance()->isTicketLoadFinish(mLotArcTicket)) {
            return false;
        }
        if ((mpStageJointCtrl != nullptr) && !mpStageJointCtrl->isBlockArcLoadOk()) {
            return false;
        }
        if (mpStageFieldCtrl != nullptr) {
            if (!mpStageFieldCtrl->isBlockArcLoadOk()) {
                return false;
            }
        } else {
            if ((mpStagePartsCtrl != nullptr) && !mpStagePartsCtrl->isBlockArcLoadOk()) {
                return false;
            }
        }
        sNpcManager::getInstance()->isFinishLoadCoMotionArc();
    }
    return true;
}

void aStage::setBlockArcLoad(s32 stgNo) {
    bool isSet = false;
    MtVector3 plPos(MtVector3::Zero);
    if (mpStageInfo != nullptr) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isReturnPrepare()) {
            cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
            if (pContext != nullptr) {
                plPos = cContextInterface::getNetPos(pContext, nullptr);
                isSet = true;
            }
        }
        if (!isSet) {
            rStartPos* sp = mpStageInfo->getStartPos();
            if (sp != nullptr) {
                cStartPos start;
                sp->getData(start, sGame::getInstance()->getStartPosNo());
                plPos = start.getPos(0);
            } else {
                plPos = mpStageInfo->getPos();
            }
        }
    }
    if (mpStageJointCtrl != nullptr) {
        mpStageJointCtrl->setBlockArcLoad(stgNo, plPos);
    }
    if (mpStageFieldCtrl != nullptr) {
        mpStageFieldCtrl->setBlockArcLoad(stgNo, plPos);
    } else if (mpStagePartsCtrl != nullptr) {
        mpStagePartsCtrl->setBlockArcLoad(stgNo, plPos);
    }
}

__attribute__((weak)) void aStage::loadStageResource(s32 stgNo) {
    DDON_STUB("aStage::loadStageResource")
    /* stub */
}

void aStage::loadScenarioResource(s32 stgNo, u32 load_flag) {
    MT_CHAR path[64];
    if ((load_flag & 1u) != 0) {
        snprintf(path, 64ul, "scr\\st%04d\\etc\\st%04d_door", stgNo, stgNo);
        cResource* t0 = sArchiveManager::getInstance()->createRes(rScenario::DTI, path, 129u, false);
        if (t0 != nullptr) {
            sScenario::getInstance()->addResource(static_cast<rScenario*>(t0));
            t0->release();
        }
    }
    if ((load_flag & 2u) == 0) {
        return;
    }
    snprintf(path, 64ul, "scr\\st%04d\\etc\\st%04d_fsm", stgNo, stgNo);
    cResource* t3 = sArchiveManager::getInstance()->createRes(rScenario::DTI, path, 129u, false);
    if (t3 == nullptr) {
        return;
    }
    sScenario::getInstance()->addResource(static_cast<rScenario*>(t3));
    t3->release();
}

void aStage::releaseStageResource() {
    if (mpStageInfo != nullptr) {
        mpStageInfo->release();
        mpStageInfo = nullptr;
    }
    if (mpFltrSchdl != nullptr) {
        mpFltrSchdl->kill();
        mpFltrSchdl = nullptr;
    }
    if (mpScrSchdl != nullptr) {
        mpScrSchdl->kill();
        mpScrSchdl = nullptr;
    }
    mEffSbcHandle[1] = 0xFFFFFFFF;
    mEffSbcHandle[2] = 0xFFFFFFFF;
    mScrSbcHandle[2] = 0xFFFFFFFF;
    mEffSbcHandle[0] = 0xFFFFFFFF;
    mScrSbcHandle[0] = 0xFFFFFFFF;
    mScrSbcHandle[1] = 0xFFFFFFFF;
    sCollision::getInstance()->unregistResourceAll();
    if (mprOCC != nullptr) {
        mprOCC->release();
        mprOCC = nullptr;
    }
    if (mprStartPos != nullptr) {
        mprStartPos->release();
        mprStartPos = nullptr;
    }
    mStageEpvCtrl.releaseEpvCtrl();
    static_cast<sEffectExt*>(sEffect::getInstance())->releaseEfcZoneAll();
    const u32 t0 = cZoneLayout::INVALID_HANDLE;
    if (t0 != mEfcEpvZoneGene) {
        static_cast<sEffectExt*>(sEffect::getInstance())->eraseZoneEffectProvider(mEfcEpvZoneGene);
        mEfcEpvZoneGene = t0;
    }
    if (mpEffSchdl != nullptr) {
        mpEffSchdl->kill();
        mpEffSchdl = nullptr;
    }
    if (mpLanternSchdl != nullptr) {
        mpLanternSchdl->kill();
        mpLanternSchdl = nullptr;
    }
    if (mpStageJointCtrl != nullptr) {
        mpStageJointCtrl->kill();
        mpStageJointCtrl = nullptr;
    }
    if (mpStageFieldCtrl != nullptr) {
        mpStageFieldCtrl->kill();
        mpStageFieldCtrl = nullptr;
    }
    if (mpStagePartsCtrl != nullptr) {
        mpStagePartsCtrl->kill();
        mpStagePartsCtrl = nullptr;
    }
    if (mpStageRevivalPawn != nullptr) {
        mpStageRevivalPawn->kill();
        mpStageRevivalPawn = nullptr;
    }
    if (mpStageCraftPawnCtrl != nullptr) {
        mpStageCraftPawnCtrl->kill();
        mpStageCraftPawnCtrl = nullptr;
    }
    if (mpStageMyRoom != nullptr) {
        mpStageMyRoom->kill();
        mpStageMyRoom = nullptr;
    }
    if (mpStageConnect != nullptr) {
        mpStageConnect->release();
        mpStageConnect = nullptr;
    }
    if (mpSoundTrigger != nullptr) {
        mpSoundTrigger->kill();
        mpSoundTrigger = nullptr;
    }
    if (mpSoundOcclusion != nullptr) {
        mpSoundOcclusion->kill();
        mpSoundOcclusion = nullptr;
    }
    if (mpSoundGenerator != nullptr) {
        mpSoundGenerator->kill();
        mpSoundGenerator = nullptr;
    }
    if (mprSoundAttribute != nullptr) {
        mprSoundAttribute->release();
        mprSoundAttribute = nullptr;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->releaseBgmResource();
    if (mStageType != 1) {
        static_cast<sSoundExt*>(sSound::getInstance())->releaseBattleCommon();
    }
    if (mpStageMsgData != nullptr) {
        delete mpStageMsgData;
        mpStageMsgData = nullptr;
    }
}

bool aStage::requestStageJump(s32 stageNo, u32 posNo, u32 fadeType, bool isSync) {
    if (mGuardData.mJmpStatus == 0) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->convertStageIndex(stageNo) > -1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin() && (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(static_cast<u32>(stageNo)) == 0)) {
                return false;
            }
            mGuardData.mJmpStatus = 1;
            mGuardData.mJmpStageNo = stageNo;
            mGuardData.mJmpPosNo = posNo;
            mJmpFadeType = fadeType;
            static_cast<sAreaExt*>(sArea::getInstance())->mIsAreaJumpSync = isSync;
            mpJmpDTI = static_cast<const MtDTI*>(&aStage::DTI);
            if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList() != nullptr) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->getStageList()->isLobby(stageNo)) {
                    mpJmpDTI = static_cast<const MtDTI*>(&aLobby::DTI);
                }
            }
            return true;
        }
    }
    return false;
}

bool aStage::requestMenuJump() {
    if (mGuardData.mJmpStatus != 0) {
        return false;
    } else {
        mIsExecuteMenuJump = true;
        mGuardData.mJmpStatus = 3;
        return true;
    }
}

bool aStage::isRequestJump() {
    return mGuardData.mJmpStatus != 0;
}

__attribute__((weak)) bool aStage::isEnableStageJump(bool isPermitLargeParty) const {
    DDON_STUB("aStage::isEnableStageJump")
    return {};
}

__attribute__((weak)) bool aStage::isEnableStageJumpSce(s32 stageNo) const {
    DDON_STUB("aStage::isEnableStageJumpSce")
    return {};
}

bool aStage::getStartPosAng(s32 posNo, MtVector3& pos, MtVector3& ang, u32 idx) {
    if (idx > 7) {
        idx &= 7;
    }
    if (mprStartPos == nullptr || posNo < 0) {
        if (mpStageInfo != nullptr) {
            pos = mpStageInfo->getPos();
            ang = mpStageInfo->getAng();
        } else {
            pos = MtVector3::Zero;
            ang = MtVector3::Zero;
        }
        return false;
    }
    if (static_cast<s32>(mprStartPos->getInfoNum()) <= posNo) {
        return false;
    }
    cStartPos start;
    mprStartPos->getData(start, posNo);
    pos = start.getPos(idx);
    ang = start.getAng(idx);
    return true;
}

bool aStage::getLoadPos(MtVector3& pos) {
    bool t0 = isInit();
    if (t0) {
        bool t1 = mbOmFadeInFlag;
        if (t1) {
            sCamera* t2 = sCamera::getInstance();
            if (t2 != nullptr) {
                uCamera* pCamera = static_cast<sCameraExt*>(t2)->getMainCamera();
                if (pCamera != nullptr) {
                    unsigned int t4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pCamera) + 16);
                    if ((t4 & 1031u) == 1026) {
                        unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pCamera) + 0);
                        MtMatrix frame104(pCamera->getViewMat());
                        f32 t7 = frame104.m[3].x;
                        f32 t8 = frame104.m[3].y;
                        f32 t9 = frame104.m[0].x;
                        f32 t10 = frame104.m[0].y;
                        f32 t11 = frame104.m[3].z;
                        f32 t12 = frame104.m[0].z;
                        float t13 = -0.0f;
                        f32 t14 = frame104.m[1].x;
                        f32 t15 = frame104.m[1].y;
                        f32 t16 = frame104.m[1].z;
                        f32 t17 = frame104.m[2].x;
                        f32 t18 = frame104.m[2].y;
                        f32 t19 = frame104.m[2].z;
                        pos.x = -(((t7 * t9) + (t8 * t10)) + (t11 * t12));
                        pos.y = -(((t7 * t14) + (t8 * t15)) + (t11 * t16));
                        pos.z = -(((t7 * t17) + (t8 * t18)) + (t11 * t19));
                        pos.pad_ = 0.0f;
                        mOldLoadPos.x = pos.x;
                        mOldLoadPos.y = -(((t7 * t14) + (t8 * t15)) + (t11 * t16));
                        mOldLoadPos.z = -(((t7 * t17) + (t8 * t18)) + (t11 * t19));
                        mOldLoadPos.pad_ = 0.0f;
                        return true;
                    } else {
                        f32 t26 = mOldLoadPos.x;
                        pos.x = t26;
                        f32 t27 = mOldLoadPos.y;
                        pos.y = t27;
                        f32 t28 = mOldLoadPos.z;
                        pos.z = t28;
                        pos.pad_ = 0.0f;
                        mOldLoadPos.x = pos.x;
                        mOldLoadPos.y = t27;
                        mOldLoadPos.z = t28;
                        mOldLoadPos.pad_ = 0.0f;
                        return true;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            sContextManager* t20 = sContextManager::getInstance();
            cContextInstHm* pContext = t20->getContextMyPlayer();
            if (pContext != nullptr) {
                MtVector3 frame120(cContextInterface::getNetPos(static_cast<const cContextInstance*>(pContext), static_cast<const cContextCharacter*>(nullptr)));
                f32 t23 = frame120.x;
                pos.x = t23;
                f32 t24 = frame120.y;
                pos.y = t24;
                f32 t25 = frame120.z;
                pos.z = t25;
                pos.pad_ = 0.0f;
                mOldLoadPos.x = pos.x;
                mOldLoadPos.y = t24;
                mOldLoadPos.z = t25;
                mOldLoadPos.pad_ = 0.0f;
                return true;
            } else {
                return false;
            }
        }
    } else {
        return false;
    }
}

bool aStage::isSplitSbc(const MtVector3& pos) {
    if (!isInit()) {
        return false;
    }
    if (sPlayerManager::getInstance()->mpMyPlayer == nullptr) {
        return false;
    }
    if (!mbOmInitFlag) {
        return false;
    }
    s32 outX = -1;
    s32 outZ = -1;
    if (mpStageJointCtrl != nullptr) {
        MtVector3 realPos = sWorldOffset::getInstance()->getRealPos(pos);
        if (mpStageJointCtrl->calcJointArea(realPos, outX, outZ)) {
            return mpStageJointCtrl->isSbc(outX, outZ);
        }
    } else if (mpStageFieldCtrl != nullptr) {
        return true;
    } else if (mpStagePartsCtrl != nullptr) {
        if (mpStagePartsCtrl->calcPartsArea(pos, outX, outZ)) {
            return mpStagePartsCtrl->isSbc(outX, outZ);
        }
    }
    return true;
}

void aStage::updateCraftPawn() {
    if (getCraftPawnCtrl() == nullptr) {
        return;
    }
    getCraftPawnCtrl()->requestUpdatePawn();
}

void aStage::requestCameraEvt(u32 no, const uDDOModel* pObj) {
    if (mpStageInfo == nullptr) {
        return;
    }
    rCameraParamList* pCpl = mpStageInfo->mprCmrPrmLstEvt;
    if (pCpl == nullptr) {
        return;
    }
    sCamera* t0 = sCamera::getInstance();
    const cCamExParam* t1 = pCpl->getParam(no);
    static_cast<sCameraExt*>(t0)->requestExGameCamera(t1, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pObj, false);
}

const cCamExParam* aStage::getCameraParamFld(u32 no) const {
    if (mpStageInfo->mprCmrPrmLstFld != nullptr) {
        return mpStageInfo->mprCmrPrmLstFld->getParam(no);
    } else {
        return nullptr;
    }
}

const cCamExParam* aStage::getCameraParamEvt(u32 no) const {
    if (mpStageInfo->mprCmrPrmLstEvt != nullptr) {
        return mpStageInfo->mprCmrPrmLstEvt->getParam(no);
    } else {
        return nullptr;
    }
}

bool aStage::isEnableJointArea(s32 areaNo) {
    return mJointAreaNoPl == areaNo;
}

s32 aStage::getJointAreaNo(MtVector3& pos) {
    if (mpStageInfo != nullptr) {
        if ((mpStageInfo->mFlag & 2u) != 0) {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl() != nullptr) {
                return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl()->getInsideAreaNo(pos);
            }
        }
    }
    return -1;
}

void aStage::callNormalStageBGM() {
    mbInitSound = true;
}

cDayNightColorFogParam aStage::getColorFogPD() {
    cDayNightColorFogParam Ret;
    Ret.mSupplementFrame = sWeatherManager::getInstance()->getLightFogZoneChgFrame();
    Ret.mKind = 3;
    uStagePartsCtrl* pPtsCtrl = getStagePartsCtrl();
    if (pPtsCtrl != nullptr && pPtsCtrl->isLightFogZone()) {
        rStageCustomPartsEx::ColorFog* pResFogData = pPtsCtrl->getColorFog();
        if (pResFogData != nullptr) {
            Ret.lerp(pResFogData->mBase, pResFogData->mNight, sWeatherManager::getInstance()->getDayNightBlendRate());
            Ret.mIsEnable = true;
            Ret.mId = static_cast<s32>(reinterpret_cast<uintptr>(pResFogData));
        }
    }
    return Ret;
}

rStageCustomPartsEx::HemiSphLight* aStage::getHemiSphLightPD() {
    if (getStagePartsCtrl() != nullptr) {
        if (getStagePartsCtrl()->isLightFogZone()) {
            return getStagePartsCtrl()->getHemiSphLight();
        }
    }
    return nullptr;
}

rStageCustomPartsEx::InfiLight* aStage::getInfiLightPD() {
    if (getStagePartsCtrl() != nullptr) {
        if (getStagePartsCtrl()->isLightFogZone()) {
            return getStagePartsCtrl()->getInfiLight();
        }
    }
    return nullptr;
}

void aStage::dummyCallBack(void* param) {
}

void aStage::loadResStageEffect() {
    mStageEpvCtrl.releaseEpvCtrl();
    static_cast<sEffectExt*>(sEffect::getInstance())->releaseEfcZoneAll();
    const u32 t0 = cZoneLayout::INVALID_HANDLE;
    if (t0 != mEfcEpvZoneGene) {
        static_cast<sEffectExt*>(sEffect::getInstance())->eraseZoneEffectProvider(mEfcEpvZoneGene);
        mEfcEpvZoneGene = t0;
    }
    if (mpEffSchdl != nullptr) {
        mpEffSchdl->kill();
        mpEffSchdl = nullptr;
    }
    if (mpLanternSchdl != nullptr) {
        mpLanternSchdl->kill();
        mpLanternSchdl = nullptr;
    }
    rStageInfo* p_st_info = mpStageInfo;
    if (p_st_info != nullptr) {
        rEffectProvider* p_epv = p_st_info->mprEpv.mpPtr;
        mStageEpvCtrl.setEffectProvider(p_epv);
        mStageEpvCtrl.setEffectProviderIndex(p_st_info->getEpvIndexAlways(), p_st_info->getEpvIndexDay(), p_st_info->getEpvIndexNight());
        mStageEpvCtrl.setOfsPos(MtVector3::Zero);
        rZone* t1 = p_st_info->getZone(nStage::STG_ZONE_COLOR);
        if (t1 != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->addEfcZone(t1, 0u, MtVector3::Zero);
        }
        rZone* t2 = p_st_info->getZone(nStage::STG_ZONE_WIND);
        if (t2 != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->addEfcZone(t2, 1u, MtVector3::Zero);
        }
        rZone* t3 = p_st_info->getZone(nStage::STG_ZONE_GENE);
        if (t3 != nullptr) {
            s32 t4 = static_cast<sEffectExt*>(sEffect::getInstance())->addEfcZone(t3, 2u, MtVector3::Zero);
            mEfcEpvZoneGene = static_cast<u32>(t4);
            static_cast<sEffectExt*>(sEffect::getInstance())->addZoneEffectProvider(p_epv, static_cast<u32>(t4));
        }
        if (mpStageInfo->mprEffectSchdl.mpPtr != nullptr) {
            uScheduler* t5 = new (16u) uScheduler;
            if ((mpEffSchdl = t5) != nullptr) {
                t5->setData(mpStageInfo->mprEffectSchdl.mpPtr);
                sUnit::getInstance()->addBottom(LINE_1, static_cast<cUnit*>(mpEffSchdl), sUnitExt::GPT_SCHEDULER);
                mpEffSchdl->setPause(true);
                mpEffSchdl->setPauseToFullStop(true);
            }
        }
        if (mpStageInfo->mprLanternSchdl.mpPtr != nullptr) {
            uScheduler* t6 = new (16u) uScheduler;
            if ((mpLanternSchdl = t6) != nullptr) {
                t6->setData(mpStageInfo->mprLanternSchdl.mpPtr);
                sUnit::getInstance()->addBottom(LINE_1, static_cast<cUnit*>(mpLanternSchdl), sUnitExt::GPT_SCHEDULER);
                mpLanternSchdl->setPause(true);
                mpLanternSchdl->setPauseToFullStop(true);
                return;
            }
        }
    }
}

void aStage::loadResStageWeather() {
    // Approximate from the ELF
    releaseStageWeather();
    rStageInfo* p_st_info = mpStageInfo;
    if (p_st_info == nullptr) {
        return;
    }
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    rSoundAreaInfo* p_snd_info = p_st_info->mprSoundInfo.mpPtr;
    sWeatherManager::getInstance()->setWeatherParamInfoTbl(p_st_info->mpWeatherParamInfoTbl.mpPtr);
    sWeatherManager::getInstance()->setWeatherStageInfo(p_st_info->mpWeatherStageInfo.mpPtr);
    sWeatherManager::getInstance()->setWeatherParamEfcInfo(p_st_info->mpWeatherParamEfcInfo.mpPtr);
    sWeatherManager::getInstance()->setWeatherEffectParam(p_st_info->mpWep.mpPtr);
    sWeatherManager::getInstance()->setGrassWindOff(static_cast<bool>((p_st_info->mFlag & 1024u) >> 10));
    rSoundAreaInfo* p_sai = p_st_info->mprSoundInfo.mpPtr;
    if (p_sai != nullptr) {
        sWeatherManager::getInstance()->setSoundAmbientRes(p_sai->mpAmbientRes.mpPtr);
        sWeatherManager* t0 = sWeatherManager::getInstance();
        t0->setLightZoneRes(p_st_info->getZone(nStage::STG_ZONE_LIGHT));
        sWeatherManager::getInstance()->mDayNightLightChgFrame = p_st_info->getDayNightLightChgFrame();
        sWeatherManager::getInstance()->mDayNightFogChgFrame = p_st_info->getDayNightFogChgFrame();
        sWeatherManager::getInstance()->mSkyInfiniteLightGroupType = p_st_info->getSkyInfiniteLightGroupType();
        sWeatherManager::getInstance()->setEnvMapSkyForce(static_cast<bool>((p_st_info->mFlag & 4096u) >> 12));
        sWeatherManager::getInstance()->setupWeatherStageUnit();
        sWeatherManager::getInstance()->setGrassFadeDistanceStage(p_st_info->getGrassFadeBeginDistance(), p_st_info->getGrassFadeEndDistance());
        rZone* p_zone_scr = p_st_info->mpZoneIndoorScr.mpPtr;
        rZone* p_zone_efc = p_st_info->mpZoneIndoorEfc.mpPtr;
        if (p_snd_info != nullptr) {
            cZoneIndoorHandle frame80(sWeatherManager::getInstance()->addZoneIndoorRes(p_snd_info->mpSndZoneRes[2].mpPtr, p_zone_scr, p_zone_efc, MtVector3::Zero));
            rScheduler* t2 = p_st_info->mpStageLightSchdl.mpPtr;
            if (t2 != nullptr) {
                uScheduler* t3 = new (16u) uScheduler;
                if (t3 != nullptr) {
                    t3->setData(t2);
                    t3->setPause(true);
                    sUnit::getInstance()->addBottom(LINE_1, static_cast<cUnit*>(t3), sUnitExt::GPT_SCHEDULER);
                    t3->setPauseToFullStop(true);
                    mpLightSchdl = t3;
                } else {
                    mpLightSchdl = nullptr;
                }
            } else {
                mpLightSchdl = nullptr;
            }
        } else {
            cZoneIndoorHandle frame80(sWeatherManager::getInstance()->addZoneIndoorRes(static_cast<rZone*>(nullptr), p_zone_scr, p_zone_efc, MtVector3::Zero));
            rScheduler* t2 = p_st_info->mpStageLightSchdl.mpPtr;
            if (t2 != nullptr) {
                uScheduler* t3 = new (16u) uScheduler;
                if (t3 != nullptr) {
                    t3->setData(t2);
                    t3->setPause(true);
                    sUnit::getInstance()->addBottom(LINE_1, static_cast<cUnit*>(t3), sUnitExt::GPT_SCHEDULER);
                    t3->setPauseToFullStop(true);
                    mpLightSchdl = t3;
                } else {
                    mpLightSchdl = nullptr;
                }
            } else {
                mpLightSchdl = nullptr;
            }
        }
    } else {
        sWeatherManager* t0 = sWeatherManager::getInstance();
        t0->setLightZoneRes(p_st_info->getZone(nStage::STG_ZONE_LIGHT));
        sWeatherManager::getInstance()->mDayNightLightChgFrame = p_st_info->getDayNightLightChgFrame();
        sWeatherManager::getInstance()->mDayNightFogChgFrame = p_st_info->getDayNightFogChgFrame();
        sWeatherManager::getInstance()->mSkyInfiniteLightGroupType = p_st_info->getSkyInfiniteLightGroupType();
        sWeatherManager::getInstance()->setEnvMapSkyForce(static_cast<bool>((p_st_info->mFlag & 4096u) >> 12));
        sWeatherManager::getInstance()->setupWeatherStageUnit();
        sWeatherManager::getInstance()->setGrassFadeDistanceStage(p_st_info->getGrassFadeBeginDistance(), p_st_info->getGrassFadeEndDistance());
        rZone* p_zone_scr = p_st_info->mpZoneIndoorScr.mpPtr;
        rZone* p_zone_efc = p_st_info->mpZoneIndoorEfc.mpPtr;
        if (p_snd_info != nullptr) {
            cZoneIndoorHandle frame80(sWeatherManager::getInstance()->addZoneIndoorRes(p_snd_info->mpSndZoneRes[2].mpPtr, p_zone_scr, p_zone_efc, MtVector3::Zero));
            rScheduler* t2 = p_st_info->mpStageLightSchdl.mpPtr;
            if (t2 != nullptr) {
                uScheduler* t3 = new (16u) uScheduler;
                if (t3 != nullptr) {
                    t3->setData(t2);
                    t3->setPause(true);
                    sUnit::getInstance()->addBottom(LINE_1, static_cast<cUnit*>(t3), sUnitExt::GPT_SCHEDULER);
                    t3->setPauseToFullStop(true);
                    mpLightSchdl = t3;
                } else {
                    mpLightSchdl = nullptr;
                }
            } else {
                mpLightSchdl = nullptr;
            }
        } else {
            cZoneIndoorHandle frame80(sWeatherManager::getInstance()->addZoneIndoorRes(static_cast<rZone*>(nullptr), p_zone_scr, p_zone_efc, MtVector3::Zero));
            rScheduler* t2 = p_st_info->mpStageLightSchdl.mpPtr;
            if (t2 != nullptr) {
                uScheduler* t3 = new (16u) uScheduler;
                if (t3 != nullptr) {
                    t3->setData(t2);
                    t3->setPause(true);
                    sUnit::getInstance()->addBottom(LINE_1, static_cast<cUnit*>(t3), sUnitExt::GPT_SCHEDULER);
                    t3->setPauseToFullStop(true);
                    mpLightSchdl = t3;
                } else {
                    mpLightSchdl = nullptr;
                }
            } else {
                mpLightSchdl = nullptr;
            }
        }
    }
}

void aStage::releaseStageWeather() {
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    sWeatherManager::getInstance()->clearWeatherStageUnit();
    sWeatherManager::getInstance()->setEnvMapSkyForce(false);
    sWeatherManager::getInstance()->releaseLightZoneRes();
    sWeatherManager::getInstance()->releaseSoundAmbientRes();
    sWeatherManager::getInstance()->releaseZoneIndoorRes();
    sWeatherManager::getInstance()->releaseWeatherEffectParam();
    sWeatherManager::getInstance()->releaseWeatherParamEfcInfo();
    sWeatherManager::getInstance()->releaseWeatherStageInfo();
    sWeatherManager::getInstance()->releaseWeatherParamInfoTbl();
    sWeatherManager::getInstance()->setGrassWindOff(false);
    sWeatherManager::getInstance()->resetGrassFadeDistanceStage();
    if (mpLightSchdl == nullptr) {
        return;
    }
    mpLightSchdl->kill();
    mpLightSchdl = nullptr;
}

__attribute__((weak)) void aStage::loadResStageSound(s32 stgNo) {
    DDON_STUB("aStage::loadResStageSound")
    /* stub */
}

bool aStage::isJointStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag) & 2) >> 1);
    } else {
        return false;
    }
}

bool aStage::isLestaniaStage() const {
    return static_cast<sAreaExt*>(sArea::getInstance())->isLestaniaStage();
}

bool aStage::isCustomStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag) & 8) >> 3);
    } else {
        return false;
    }
}

bool aStage::isRandStage() {
    return false;
}

bool aStage::isSoloStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag)) >> 7);
    } else {
        return false;
    }
}

bool aStage::isCraftStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned char>(mpStageInfo->mFlag >> 8) & 1);
    } else {
        return false;
    }
}

bool aStage::isPartyLargeStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag) & 16) >> 4);
    } else {
        return false;
    }
}

bool aStage::isRevivalPawnStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag) & 64) >> 6);
    } else {
        return false;
    }
}

bool aStage::isMyRoomStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag >> 8) & 64) >> 6);
    } else {
        return false;
    }
}

bool aStage::isTrainingRoomStage() const {
    return mTrueStageNo == 212;
}

bool aStage::isPartyOnlyStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag >> 8)) >> 7);
    } else {
        return false;
    }
}

bool aStage::isUnitGroupStop() {
    if (isInit()) {
        if (mbOmInitFlag) {
            return !sUnit::getInstance()->isGroupMove(57u);
        }
    }
    return true;
}

cSplitBgm* aStage::getJointStageBgmType() {
    if (mpStageInfo != nullptr) {
        if ((mpStageInfo->mFlag & 2u) != 0) {
            if (mpStageJointCtrl != nullptr) {
                return mpStageJointCtrl->getSplitBgmInfo();
            }
        }
    }
    return nullptr;
}

u32 aStage::getSoundAttributeRequestSeNo(u32 reqNo, u32 attrId) {
    rSoundAttributeSe* pAttrSe = getSoundAttributeSe();
    if (pAttrSe != nullptr) {
        u32 aserNo = static_cast<sSoundExt*>(sSound::getInstance())->getScrAttributeSeIdfromBase(attrId);
        return pAttrSe->getAttributeSeData_reqID(static_cast<s32>(reqNo), aserNo);
    } else {
        return 0xFFFFFFFF;
    }
}

rSoundRequest* aStage::getSoundAttributeRequest(u32 attrId, const MtVector3& pos) {
    if (mpStageInfo != nullptr) {
        rSoundAreaInfo* t0 = static_cast<sSoundExt*>(sSound::getInstance())->getSoundAreaInfo(pos);
        if (t0 != nullptr) {
            rSoundRequest* pRes = t0->getAttributeResToScrAttr(attrId);
            if (pRes == nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo() != nullptr) {
                    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo()->mprSoundInfo.mpPtr != nullptr) {
                        return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo()->mprSoundInfo.mpPtr->getAttributeResToScrAttr(attrId);
                    }
                }
                return nullptr;
            } else {
                return pRes;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

rSoundAreaInfo* aStage::getStageAreaInfo() {
    if (mpStageInfo != nullptr) {
        return mpStageInfo->mprSoundInfo.mpPtr;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void aStage::loadStageFixFsm() {
    DDON_STUB("aStage::loadStageFixFsm")
    /* stub */
}

bool aStage::addFSMOrderFromName(MT_CTSTR filePath, u32 starter) {
    if (mpFSMTaskCtrl != nullptr) {
        if (scePthreadMutexLock(&mCs.mCSection) != 0) {
            abort();
        }
        bool t0 = mpFSMTaskCtrl->addFSMTaskOrderFromName(filePath, starter);
        int t1 = scePthreadMutexUnlock(&mCs.mCSection);
        if (t1 != 0) {
            abort();
        }
        return t0;
    } else {
        return false;
    }
}

bool aStage::addFSMEventFromName(MT_CTSTR filePath) {
    if (mpFSMTaskCtrl != nullptr) {
        if (scePthreadMutexLock(&mCs.mCSection) != 0) {
            abort();
        }
        bool t0 = mpFSMTaskCtrl->addFSMTaskEventFromName(filePath);
        int t1 = scePthreadMutexUnlock(&mCs.mCSection);
        if (t1 != 0) {
            abort();
        }
        return t0;
    } else {
        return false;
    }
}

bool aStage::addFSMCamEvFromName(u32 stageNo, s32 eventNo) {
    if (eventNo < 0) {
        return false;
    }
    MtString filePath;
    filePath.format("scr\\st%04d\\fsm\\st%04dev%03d", stageNo, stageNo, eventNo);
    return addFSMCamEvFromName(filePath.ptr());
}

bool aStage::addFSMCamEvFromName(MT_CTSTR filePath) {
    if (mpFSMTaskCtrl != nullptr) {
        if ((sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) && !sGame::getInstance()->mIsGameOverLobby) {
            uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
            if ((t0 != nullptr) && t0->isEnable()) {
                if (t0->getActMgrPtr() != nullptr) {
                    if (t0->getActMgrPtr()->getActionNo() != 224) {
                        if (cContextInterface::getActNo(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, 0u) != 224) {
                            if (scePthreadMutexLock(&mCs.mCSection) != 0) {
                                abort();
                            }
                            bool t1 = mpFSMTaskCtrl->addFSMTaskCamEvFromName(filePath);
                            int t2 = scePthreadMutexUnlock(&mCs.mCSection);
                            if (t2 != 0) {
                                abort();
                            }
                            return t1;
                        }
                    }
                } else {
                    if (cContextInterface::getActNo(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, 0u) != 224) {
                        if (scePthreadMutexLock(&mCs.mCSection) != 0) {
                            abort();
                        }
                        bool t1 = mpFSMTaskCtrl->addFSMTaskCamEvFromName(filePath);
                        int t2 = scePthreadMutexUnlock(&mCs.mCSection);
                        if (t2 != 0) {
                            abort();
                        }
                        return t1;
                    }
                }
                return false;
            }
            if (scePthreadMutexLock(&mCs.mCSection) != 0) {
                abort();
            }
            bool t1 = mpFSMTaskCtrl->addFSMTaskCamEvFromName(filePath);
            int t2 = scePthreadMutexUnlock(&mCs.mCSection);
            if (t2 != 0) {
                abort();
            }
            return t1;
        }
    }
    return false;
}

bool aStage::loadWaypoint() {
    MtString filePath;
    filePath.format("scr\\st%04d\\etc\\st%04d_waypoint2", getStageNo(), getStageNo());
    mpWaypoint = static_cast<rWaypoint*>(sArchiveManager::getInstance()->createRes(rWaypoint2::DTI, filePath, 128, false));
    if (mpWaypoint == nullptr) {
        filePath.format("scr\\st%04d\\etc\\st%04d_waypoint", getStageNo(), getStageNo());
        mpWaypoint = static_cast<rWaypoint*>(sArchiveManager::getInstance()->createRes(rWaypoint::DTI, filePath, 128, false));
    }
    return mpWaypoint != nullptr;
}

bool aStage::isPlayEvent() {
    return true;
}

void aStage::requestEventPlay(nStage::stEventParam* param) {
    if (mEventBusy) {
        return;
    }
    mEventBusy = true;
    sFlag::getInstance()->setFlag(4u, 4u, false, true, false);
    mReqEventId = param->mEventId;
}

bool aStage::isEventMove() {
    if (static_cast<unsigned char>(this->cArea::mRno) == 10) {
        if ((((this->cArea::mRno >> 8) & 255u) - 2u) > 6u) {
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

bool aStage::isFsmEventMove() {
    if (static_cast<unsigned char>(this->cArea::mRno) == 11) {
        if ((((this->cArea::mRno >> 8) & 255u) - 2u) > 13u) {
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void aStage::setFsmEvent(bool sleep) {
    if (mbFsmEvent == sleep) {
        return;
    }
    if (scePthreadMutexLock(&mCs.mCSection) != 0) {
        abort();
    }
    if (sleep) {
        sScenario::getInstance()->evEventStart();
    } else {
        sScenario::getInstance()->evEventFinish();
    }
    mbFsmEvent = sleep;
    if (scePthreadMutexUnlock(&mCs.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void aStage::stopMoveUnit(bool sleep) {
    DDON_STUB("aStage::stopMoveUnit")
    /* stub */
}

void aStage::stopMoveUnitLight(bool sleep, s32 event_no) {
    cEventParam* t0 = sEventManager::getInstance()->getEventParam(event_no);
    if (t0 == nullptr) {
        return;
    } else {
        u32 t1 = sWeatherManager::getInstance()->getWeatherTimeHour();
        if (t0->getLightCtrl() == 0) {
            return;
        } else {
            if (t0->getLightCtrl() == 3) {
                if ((t1 - 4u) <= 15u) {
                    return;
                }
            } else {
                if (t0->getLightCtrl() == 2) {
                    if ((t1 - 4u) > 15u) {
                        return;
                    }
                }
            }
            uScheduler* pSchdl = mpLightSchdl;
            if (pSchdl != nullptr) {
                if (pSchdl->getUnitNum() != 0) {
                    for (unsigned int i0_3 = 0;;) {
                        cUnit* t2 = pSchdl->getUnit(i0_3);
                        if (t2 != nullptr) {
                            if (t2->isEnable()) {
                                if (sleep) {
                                    sUnit::getInstance()->setUnitGroup(t2, 55u);
                                } else {
                                    sUnit::getInstance()->removeUnitGroup(t2, 55u);
                                }
                            }
                        }
                        if ((i0_3 + 1u) < pSchdl->getUnitNum()) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    if (mpStageJointCtrl != nullptr) {
        mpStageJointCtrl->stopMoveUnitLight(sleep);
    } else {
        if (mpStagePartsCtrl != nullptr) {
            mpStagePartsCtrl->stopMoveUnitLight(sleep);
        }
    }
    return;
}

void aStage::stopMoveUnitOm(bool sleep, s32 event_no) {
    cEventParam* param = sEventManager::getInstance()->getEventParam(event_no);
    if (param == nullptr) {
        return;
    } else {
        if (param->mOmList.mLength != 0) {
            unsigned int i0_10 = 0;
            const MtDTI* v1_0;
            for (;;) {
                MtObject* v1_3 = param->mOmList.mpArray[i0_10];
                const MtDTI& t0 = v1_3->getDTI();
                MT_CTSTR v1_1 = cEventParam::cOmList::DTI.mName;
                v1_0 = &t0;
                for (;;) {
                    if (v1_1 != v1_0->mName) {
                        if (v1_0->mpParent != nullptr) {
                            v1_0 = v1_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        if (v1_3 != nullptr) {
                            cEventParam::cOmList* p = static_cast<cEventParam::cOmList*>(v1_3);
                            if (p->mCtrlType == 1) {
                                if (p->mLotType != 0) {
                                    if (p->mGroupNo > -1) {
                                        if (p->mSetId > -1) {
                                            u32 t2 = nLayout::createUniqueID(static_cast<nLayout::U_KIND>(p->mLotType), p->mGroupNo, p->mSetId, sGame::getInstance()->getStageNo());
                                            uBaseModel* t3 = sOmManager::getInstance()->getLayoutUnit(t2);
                                            if (t3 != nullptr) {
                                                sOmManager::getInstance()->setUnitGroup(sleep, t3, 55u);
                                            }
                                        } else {
                                            sOmManager::getInstance()->setUnitGroup(sleep, static_cast<s32>(p->mOmId), 55u);
                                        }
                                    } else {
                                        sOmManager::getInstance()->setUnitGroup(sleep, static_cast<s32>(p->mOmId), 55u);
                                    }
                                } else {
                                    sOmManager::getInstance()->setUnitGroup(sleep, static_cast<s32>(p->mOmId), 55u);
                                }
                            }
                        }
                        break;
                    }
                }
                if ((i0_10 + 1u) < param->mOmList.mLength) {
                    i0_10 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    sOmManager::getInstance()->setUnitGroup(sleep, 520170, 55u);
    sOmManager::getInstance()->setUnitGroup(sleep, 522450, 55u);
    sOmManager::getInstance()->setUnitGroup(sleep, 522452, 55u);
}

__attribute__((weak)) void aStage::stopMoveUnitFsm(bool sleep) {
    DDON_STUB("aStage::stopMoveUnitFsm")
    /* stub */
}

bool aStage::isPartyLoadFinish(s32 event_no) {
    if (isDisableCreateCharacter()) {
        return true;
    }
    const cEventParam* pParam = sEventManager::getInstance()->getEventParam(event_no);
    if (pParam == nullptr) {
        return false;
    }
    if ((pParam->mFlag & 8) == 0) {
        for (u32 i = 0; i < 8; i++) {
            cContextInstHm* p_inst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
            if (p_inst != nullptr) {
                if (cContextInterface::getStageNo(p_inst, nullptr) != static_cast<aStage*>(sArea::getInstance()->getArea(2))->mTrueStageNo) {
                    return false;
                }
                sPlayerManager::playerSyncLoadCoreSub(p_inst);
                if (!cContextInterface::getPlayerLoadMgr(p_inst).isLoadFinish()) {
                    return false;
                }
            }
        }
    }
    return true;
}

__attribute__((weak)) void aStage::updateMoveUnit() {
    DDON_STUB("aStage::updateMoveUnit")
    /* stub */
}

void aStage::finishEvent() {
    if (this->cArea::mRno0 == 10) {
        stopMoveUnit(false);
        if (mExecEventId > -1) {
            stopMoveUnitOm(false, mExecEventId);
            stopMoveUnitLight(false, mExecEventId);
        } else {
            if (mOldEventId > -1) {
                stopMoveUnitOm(false, mOldEventId);
                stopMoveUnitLight(false, mOldEventId);
            }
        }
        mReqEventId = -1;
        mExecEventId = -1;
        mOldEventId = -1;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->eventEndNotice();
    } else {
        if (this->cArea::mRno0 == 11) {
            if (mbFsmEvent) {
                if (scePthreadMutexLock(&mCs.mCSection) != 0) {
                    abort();
                }
                sScenario::getInstance()->evEventFinish();
                mbFsmEvent = false;
                if (scePthreadMutexUnlock(&mCs.mCSection) != 0) {
                    abort();
                }
            }
            stopMoveUnitFsm(false);
            static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuakeAll();
            mbFsmEvent = false;
            mbFsmEventPlay = false;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->eventEndNotice();
        }
    }
    mEventBusy = false;
    sFlag::getInstance()->setFlag(4u, 7u, false, true, false);
    sFlag::getInstance()->setFlag(4u, 8u, false, true, false);
    sFlag::getInstance()->setFlag(4u, 5u, false, true, false);
    sFlag::getInstance()->setFlag(4u, 6u, false, true, false);
    sScenario::getInstance()->evEventFinish();
    sGame::getInstance()->mDisableActionPlayer = false;
    sUnit::getInstance()->setUnitGroupMove(57u, true);
    static_cast<sCameraExt*>(sCamera::getInstance())->mRateFix = false;
    if (mpStageInfo == nullptr) {
        return;
    }
    if ((mpStageInfo->mFlag & 2u) == 0) {
        return;
    }
    sResource::getInstance()->mForceBackGround = false;
}

__attribute__((weak)) void aStage::reqLoadEvArc(u8 fsm) {
    DDON_STUB("aStage::reqLoadEvArc")
    /* stub */
}

bool aStage::isLargeCamera() {
    if (mpLargeCamera != nullptr) {
        return mpLargeCamera->isLargeCamera();
    } else {
        return false;
    }
}

bool aStage::isDisableCreateCharacter() const {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag >> 24) & 16) >> 4);
    } else {
        return false;
    }
}

__attribute__((weak)) void aStage::setTutorialEquip() {
    DDON_STUB("aStage::setTutorialEquip")
    /* stub */
}

void aStage::resetTutorialEquip() {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        return;
    }
    if (sGame::getInstance()->getStageNoOld() != 101) {
        if (sGame::getInstance()->getStageNoOld() == 423) {
            cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
            if (pContext != nullptr) {
                cContextInterface::getContextEquip(pContext).setEquipFromCharacterData((sGame::mpInstance)->mCharData.mCharData.mEquipData);
                sPlayerManager::getInstance()->recoveryPrologueStatus();
                cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(pContext);
                t0->recoverBadStatus();
                t0->recoverHP();
                t0->mBaseInfo.mStamina_pri = t0->getFinalMaxStamina();
                t0->mBaseInfo.mLostNum_pri = t0->getMaxLostNum();
            }
        }
    } else {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        if (pContext != nullptr) {
            cContextInterface::getContextEquip(pContext).setEquipFromCharacterData((sGame::mpInstance)->mCharData.mCharData.mEquipData);
            sPlayerManager::getInstance()->recoveryPrologueStatus();
            cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(pContext);
            t0->recoverBadStatus();
            t0->recoverHP();
            t0->mBaseInfo.mStamina_pri = t0->getFinalMaxStamina();
            t0->mBaseInfo.mLostNum_pri = t0->getMaxLostNum();
        }
    }
}

void aStage::requestWarp(s32 startPosNo, u32 type) {
    mWarpStartPosNo = startPosNo;
    mWarpType = static_cast<s32>(type);
    sFlag::getInstance()->setFlag(4u, 9u, true, true, false);
}

__attribute__((weak)) void aStage::warpPlPos(u32 startPosNo) {
    DDON_STUB("aStage::warpPlPos")
    /* stub */
}

void aStage::loadResUnitCtrl() {
    if ((sZoneUnitCtrl::mpInstance) == nullptr) {
        return;
    }
    (sZoneUnitCtrl::mpInstance)->sZoneUnitCtrl::releaseZoneUnitCtrlAll();
    rStageInfo* p_st_info = mpStageInfo;
    if (p_st_info == nullptr) {
        return;
    }
    sZoneUnitCtrl* t0 = sZoneUnitCtrl::mpInstance;
    if (t0 == nullptr) {
        return;
    }
    t0->addZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_OM, p_st_info->getZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_OM), MtVector3::Zero);
    sZoneUnitCtrl* t1 = sZoneUnitCtrl::getInstance();
    t1->addZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_LIGHT, p_st_info->getZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_LIGHT), MtVector3::Zero);
    sZoneUnitCtrl* t2 = sZoneUnitCtrl::getInstance();
    t2->addZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_SCRL, p_st_info->getZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_SCRL), MtVector3::Zero);
}

__attribute__((weak)) void aStage::moveLocation() {
    DDON_STUB("aStage::moveLocation")
    /* stub */
}

bool aStage::isEndCreditGUI() {
    return (mpGUICredit != nullptr) && (mpGUICredit->mResult == uGUIBase::RESULT_EXIT);
}

void aStage::setStageFeature(const CommonU32Vec& featureVec) {
    mStageFeature[4] = 0;
    mStageFeature[2] = 0;
    mStageFeature[3] = 0;
    mStageFeature[0] = 0;
    mStageFeature[1] = 0;
    if (featureVec.mLength != 0) {
        u32 i = 0;
        do {
            if (i <= 4u) {
                mStageFeature[i] = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(featureVec.mpArray[i]) + 8);
            }
            i += 1u;
        } while (i < featureVec.mLength);
    }
}

u32 aStage::getStageFeature(u32 idx) {
    if (idx <= 4u) {
        return mStageFeature[idx];
    } else {
        return 0;
    }
}

u32 aStage::getStageFeatureNum() {
    return static_cast<unsigned char>(((((mStageFeature[0] != 0) + (mStageFeature[1] != 0)) + (mStageFeature[2] != 0)) + (mStageFeature[3] != 0)) + (mStageFeature[4] != 0));
}

__attribute__((weak)) void aStage::initPlantTree(rPlantTree* pRes) {
    DDON_STUB("aStage::initPlantTree")
    /* stub */
}

bool aStage::isHouse(s32 stgNo) {
    static s32 keep_stage_list[48] = {
        300,
        301,
        302,
        303,
        304,
        305,
        306,
        307,
        308,
        310,
        311,
        312,
        313,
        314,
        315,
        320,
        321,
        322,
        330,
        331,
        360,
        361,
        362,
        363,
        364,
        365,
        370,
        371,
        372,
        373,
        380,
        381,
        600,
        601,
        602,
        610,
        620,
        622,
        625,
        905,
        910,
        911,
        912,
        913,
        914,
        920,
        921,
        930,
    };
    u32 i = 0;
    int* p2 = keep_stage_list;
    do {
        if ((*p2) == stgNo) {
            return true;
        }
        i += 1u;
        p2 += static_cast<int>(1);
    } while (i <= 47u);
    return false;
}

bool aStage::isKeepArchive() {
    if (mpStageInfo == nullptr) {
        return false;
    }
    if ((mpStageInfo->mFlag & 2u) == 0) {
        return false;
    }
    unsigned int i1 = 0;
    int* p3 = elf_keep_stage_list_1bea7a0;
    do {
        if ((*p3) == getJmpStageNo()) {
            return true;
        }
        i1 += 1u;
        p3 += static_cast<int>(1);
    } while (i1 <= 47u);
    return false;
}

void aStage::keepArcStage() {
    if (mpStageInfo == nullptr || (mpStageInfo->mFlag & 2) == 0 || !isHouse(mGuardData.mJmpStageNo)) {
        return;
    }
    if (mArcTicket != sArchiveManager::INVALID_TICKET) {
        for (u32 i = 0; i < mArcTicket->mNum; i++) {
            if (mArcTicket->getArcTag(i) == rArchiveListArray::convTagId("st0100")) {
                sGame::getInstance()->keepArc(mArcTicket->getArcPtr(i));
                break;
            }
        }
    }
    sGame::getInstance()->keepArcGUI();
    sGame::getInstance()->keepArcTex();
    sGame::getInstance()->keepArcOm();
}

void aStage::releaseKeepStage() {
    if (!isReleaseArchive()) {
        return;
    }
    if (mArcTicket != sArchiveManager::INVALID_TICKET) {
        for (u32 i = 0; i < mArcTicket->mNum; i++) {
            if (mArcTicket->getArcTag(i) == rArchiveListArray::convTagId("st0100")) {
                sGame::getInstance()->releaseKeepArc(mArcTicket->getArcPtr(i));
                break;
            }
        }
    }
    sGame::getInstance()->releaseKeepGUI();
    sGame::getInstance()->releaseKeepTex();
    sGame::getInstance()->releaseKeepOm();
}

inline aStage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aStage::MyDTI aStage::DTI("aStage", &::cArea::DTI, 976ul, 0u, 0u);

MtObject* aStage::MyDTI::newInstance() const {
    return new (16u) aStage;
}

template MtTypedArray<cOmTreeControl>::~MtTypedArray();

template const char* MtStringEx<64>::format(const char*, ...);

