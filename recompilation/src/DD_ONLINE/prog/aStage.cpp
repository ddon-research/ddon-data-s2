// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#include "../../XFramework/cZoneLayout.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nLayout.h"
#include "nObjCondition.h"
#include "../../XFramework/nPhysicsSystem.h"
#include "nStage.h"
#include "rArchiveListArray.h"
#include "rCameraParamList.h"
#include "../../XFramework/rCollision.h"
#include "rEffectProvider.h"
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
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "rStageConnect.h"
#include "rStageCustomPartsEx.h"
#include "rStageInfo.h"
#include "rStageList.h"
#include "rStartPos.h"
#include "rWaypoint.h"
#include "rWaypoint2.h"
#include "rWeatherEffectParam.h"
#include "rWeatherInfo.h"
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
#include "../../XFramework/uBaseModel.h"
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

const MtDTI& aStage::getDTI() const {
    return aStage::DTI;
}

__attribute__((noinline)) aStage::~aStage() {
    DDON_STUB("aStage::~aStage")
    /* stub */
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
    // Approximate from the ELF
    return (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8)) == 1;
}

bool aStage::isRno0MainRno1Main() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void aStage::move_warp() {
    DDON_STUB("aStage::move_warp")
    /* stub */
}

__attribute__((weak)) void aStage::move_menu_warp() {
    DDON_STUB("aStage::move_menu_warp")
    /* stub */
}

__attribute__((weak)) void aStage::moveMain() {
    DDON_STUB("aStage::moveMain")
    /* stub */
}

void aStage::execGameMenuOpen() {
    // Approximate from the ELF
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

__attribute__((weak)) void aStage::execDbgGameMenu() {
}

__attribute__((weak)) void aStage::moveGameover() {
    DDON_STUB("aStage::moveGameover")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void aStage::setRno(u8 r0, u8 r1) {
    DDON_STUB("aStage::setRno")
    /* stub */
}

__attribute__((weak)) void aStage::setRno1(u8 r1, u8 r2) {
    DDON_STUB("aStage::setRno1")
    /* stub */
}

void aStage::updatePtr() {
    // Approximate from the ELF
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

__attribute__((weak)) void aStage::setBlockArcLoad(s32 stgNo) {
    DDON_STUB("aStage::setBlockArcLoad")
    /* stub */
}

__attribute__((weak)) void aStage::loadStageResource(s32 stgNo) {
    DDON_STUB("aStage::loadStageResource")
    /* stub */
}

__attribute__((weak)) void aStage::loadScenarioResource(s32 stgNo, u32 load_flag) {
    DDON_STUB("aStage::loadScenarioResource")
    /* stub */
}

void aStage::releaseStageResource() {
    // Approximate from the ELF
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

__attribute__((weak)) bool aStage::getStartPosAng(s32 posNo, MtVector3& pos, MtVector3& ang, u32 idx) {
    DDON_STUB("aStage::getStartPosAng")
    return {};
}

__attribute__((weak)) bool aStage::getLoadPos(MtVector3& pos) {
    DDON_STUB("aStage::getLoadPos")
    return {};
}

__attribute__((weak)) bool aStage::isSplitSbc(const MtVector3& pos) {
    DDON_STUB("aStage::isSplitSbc")
    return {};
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
    // Approximate from the ELF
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

__attribute__((weak)) cDayNightColorFogParam aStage::getColorFogPD() {
    DDON_STUB("aStage::getColorFogPD")
    __builtin_unreachable();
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

__attribute__((weak)) void aStage::dummyCallBack(void* param) {
}

__attribute__((weak)) void aStage::loadResStageEffect() {
    DDON_STUB("aStage::loadResStageEffect")
    /* stub */
}

__attribute__((weak)) void aStage::loadResStageWeather() {
    DDON_STUB("aStage::loadResStageWeather")
    /* stub */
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag)) >> 7);
    } else {
        return false;
    }
}

bool aStage::isCraftStage() {
    // Approximate from the ELF
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned char>(mpStageInfo->mFlag >> 8) & 1);
    } else {
        return false;
    }
}

bool aStage::isPartyLargeStage() {
    // Approximate from the ELF
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag) & 16) >> 4);
    } else {
        return false;
    }
}

bool aStage::isRevivalPawnStage() {
    // Approximate from the ELF
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag) & 64) >> 6);
    } else {
        return false;
    }
}

bool aStage::isMyRoomStage() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) rSoundRequest* aStage::getSoundAttributeRequest(u32 attrId, const MtVector3& pos) {
    DDON_STUB("aStage::getSoundAttributeRequest")
    return nullptr;
}

__attribute__((weak)) rSoundAreaInfo* aStage::getStageAreaInfo() {
    DDON_STUB("aStage::getStageAreaInfo")
    return nullptr;
}

__attribute__((weak)) void aStage::loadStageFixFsm() {
    DDON_STUB("aStage::loadStageFixFsm")
    /* stub */
}

bool aStage::addFSMOrderFromName(MT_CTSTR filePath, u32 starter) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool aStage::addFSMCamEvFromName(u32 stageNo, s32 eventNo) {
    DDON_STUB("aStage::addFSMCamEvFromName")
    return {};
}

bool aStage::addFSMCamEvFromName(MT_CTSTR filePath) {
    // Approximate from the ELF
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

__attribute__((weak)) bool aStage::loadWaypoint() {
    DDON_STUB("aStage::loadWaypoint")
    return {};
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void aStage::stopMoveUnitOm(bool sleep, s32 event_no) {
    DDON_STUB("aStage::stopMoveUnitOm")
    /* stub */
}

__attribute__((weak)) void aStage::stopMoveUnitFsm(bool sleep) {
    DDON_STUB("aStage::stopMoveUnitFsm")
    /* stub */
}

__attribute__((weak)) bool aStage::isPartyLoadFinish(s32 event_no) {
    DDON_STUB("aStage::isPartyLoadFinish")
    return {};
}

__attribute__((weak)) void aStage::updateMoveUnit() {
    DDON_STUB("aStage::updateMoveUnit")
    /* stub */
}

__attribute__((weak)) void aStage::finishEvent() {
    DDON_STUB("aStage::finishEvent")
    /* stub */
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool aStage::isKeepArchive() {
    DDON_STUB("aStage::isKeepArchive")
    return {};
}

__attribute__((weak)) void aStage::keepArcStage() {
    DDON_STUB("aStage::keepArcStage")
    /* stub */
}

__attribute__((weak)) void aStage::releaseKeepStage() {
    DDON_STUB("aStage::releaseKeepStage")
    /* stub */
}

inline aStage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aStage::MyDTI aStage::DTI("aStage", &::cArea::DTI, 976ul, 0u, 0u);

MtObject* aStage::MyDTI::newInstance() const {
    return new (16u) aStage;
}

template MtTypedArray<cOmTreeControl>::~MtTypedArray();

