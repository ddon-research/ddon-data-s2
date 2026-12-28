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

using f32 = float;
bool calcTargetPosAimScr(MtVector3* pDstPos, const MtVector3& basePos, f32 upLen, f32 dnLen);
using s32 = int;
extern s32 elf_keep_stage_list_1bea7a0[48] __asm__("_ZZN6aStage7isHouseEiE15keep_stage_list") __attribute__((visibility("hidden")));

inline aStage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aStage::MyDTI aStage::DTI("aStage", &::cArea::DTI, 976ul, 0u, 0u);

MtObject* aStage::MyDTI::newInstance() const {
    return new (16u) aStage;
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

const MtDTI& aStage::getParentType() {
    return aGame::DTI;
}

MT_CTSTR aStage::getShaderSegment() {
    if (mTrueStageNo > 59) {
        return "root";
    } else {
        return this->cArea::getShaderSegment();
    }
}

__attribute__((weak)) bool aStage::load() {
    DDON_STUB("aStage::load")
    return {};
}

void aStage::setRno(u8 r0, u8 r1) {
    this->cArea::mRno = static_cast<u32>(r0 | (r1 * 256));
}

void aStage::setTutorialEquip() {
    resetTutorialEquip();
    if (sGame::getInstance()->getReqStageNo() == 101) {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        if (pContext != nullptr) {
            u8 job = cContextInterface::getJob(pContext);
            if (job > 10) {
                job = 0;
            }
            u32 JobIndex = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job));
            const u32* pTutoEquip = mTutorialEquip[JobIndex];
            u32 max = cEquipData::getEquipCategoryNum();
            for (u32 i = 0; i < max; i++) {
                rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pTutoEquip[i]);
                if (pParam != nullptr) {
                    cItemParam itemParam;
                    itemParam.setItemNo(pParam->getItemId());
                    cContextInterface::getContextEquip(pContext).setEquip(pParam->getEquipCategory(), 0, &itemParam);
                }
            }
        }
    }
}

void aStage::dummyCallBack(void* param) {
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

void aStage::initStageArchive(s32 stgNo) {
    MT_CHAR path[64];
    snprintf(path, 64, "scr\\st%04d\\etc\\st%04d", stgNo, stgNo);
    mpStageInfo = static_cast<rStageInfo*>(sArchiveManager::getInstance()->createRes(rStageInfo::DTI, path, 1, false));
    if (mpStageInfo == nullptr) {
        move_to_title();
        return;
    }
    MT_CHAR fname[32];
    mLotArcTicket = sArchiveManager::getInstance()->IssueTicket();
    snprintf(fname, 32, "st%04d_00m00n", stgNo);
    sArchiveManager::getInstance()->addTagEx(mLotArcTicket, rArchiveListArray::convTagId(fname));
    if (mpStageInfo->isCraftStage()) {
        sArchiveManager::getInstance()->addTagEx(mLotArcTicket, rArchiveListArray::convTagId("craft_common"));
    }
    sArchiveManager::getInstance()->attestationTicket(mLotArcTicket);
    if (mpStageInfo->isJoint()) {
        mpStageJointCtrl = new (16u) uStageJointCtrl();
        if (mpStageJointCtrl != nullptr) {
            mpStageJointCtrl->setResource(stgNo);
        }
    } else if (mpStageInfo->isCustom()) {
        mpStagePartsCtrl = new (16u) uStagePartsCtrl();
        if (mpStagePartsCtrl != nullptr) {
            mpStagePartsCtrl->setResource(stgNo);
        }
        u32 mode = 129;
        mpStageConnect = static_cast<rStageConnect*>(sArchiveManager::getInstance()->createRes(rStageConnect::DTI, path, mode, false));
    } else if (mpStageInfo->isWrdOfs()) {
        mpStageFieldCtrl = new (16u) uStageFieldCtrl();
        if (mpStageFieldCtrl != nullptr) {
            mpStageFieldCtrl->initSplitData(stgNo);
        }
    }
    sNpcManager::getInstance()->loadCoMotionArc();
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

bool aStage::isSoloStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag)) >> 7);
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

void aStage::init() {
    sFlag::getInstance()->setFlagOn_Status(8);
    sFlag::getInstance()->setFlagOn_Status(9);
    sGame::getInstance()->fadeOut(0.0f, sGame::getInstance()->getFadeType());
    setRno(0, 0);
    if (mTrueStageNo == 160) {
        sLightExt::getInstance()->stageInit(9);
    } else {
        sLightExt::getInstance()->stageInit(8);
    }
    static_cast<sAIExt*>(sAI::getInstance())->createSvNav();
    sScenario::getInstance()->init();
    sWorldOffset::getInstance()->clear();
    sMain::getInstance()->applyWorldOffset(MtVector3::Zero, MtVector3::Zero);
    static_cast<sCameraExt*>(sCamera::getInstance())->setGameCamera(0);
    static_cast<sCameraExt*>(sCamera::getInstance())->createParamList();
    static_cast<sCameraExt*>(sCamera::getInstance())->createQuakeList();
    sCamera::getInstance()->setBGColor(MtColor::Black);
    static_cast<sSoundExt*>(sSound::getInstance())->initMasterVolumeParam();
    sSoundManager::getInstance()->initStage();
    sGame::getInstance()->setGameTimePause(false);
    if (isCraftStage()) {
        sCraftManager::getInstance()->init();
        sCraftManager::getInstance()->initCraftRecipeAll();
        sCraftManager::getInstance()->loadCraftResource();
        sCraftManager::getInstance()->reqCraftColorRegulateItemList();
    }
    createGUIUnit();
    mpFSMTaskCtrl = new (16u) cFSMTaskCtrl;
    mpFSMTaskCtrl->setStage(this);
    loadStageFixFsm();
    if (mTrueStageNo >= 0) {
        loadStageResource(mTrueStageNo);
        mStageMsgId = static_cast<sAreaExt*>(sArea::getInstance())->getStageMsgId(mTrueStageNo);
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        if (mpStageInfo != nullptr) {
            MtVector3 pos;
            MtVector3 ang;
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isReturnPrepare()) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsReturnPrepare(false);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqEndReturnPrepare();
                sContextManager::getInstance()->setReturnPrepareStatus(pContext);
                u32 cur = 0;
                cContextInstHm* p_pw_context = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 0);
                while (p_pw_context != nullptr) {
                    if (p_pw_context->isSync(true)) {
                        sContextManager::getInstance()->setReturnPrepareStatus(p_pw_context);
                    } else {
                        cContextInterface::setIsReturnPrepare(p_pw_context, true);
                    }
                    p_pw_context = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 0);
                }
            } else {
                u32 index = 0;
                if (mIsEntryBoardJoin || (isPartyLargeStage() && static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true))) {
                    index = cContextInterface::getMemberIndex(pContext);
                }
                getStartPosAng(sGame::getInstance()->getStartPosNo(), pos, ang, index);
                cContextInterface::setNetPos(pContext, nullptr, pos);
                cContextInterface::setNetDir(pContext, nullptr, ang.y);
                u32 idx = 1;
                u32 cur = 0;
                cContextInstHm* p_pw_context = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 0);
                while (p_pw_context != nullptr) {
                    if (!p_pw_context->isSync(true)) {
                        cContextInterface::setIsAreaChangePrepare(p_pw_context, true);
                    }
                    getStartPosAng(sGame::getInstance()->getStartPosNo(), pos, ang, idx);
                    ::calcTargetPosAimScr(&pos, pos, 200.0f, 100.0f);
                    cContextInterface::setNetPos(p_pw_context, nullptr, pos);
                    cContextInterface::setNetDir(p_pw_context, nullptr, ang.y);
                    p_pw_context = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 0);
                    idx++;
                }
            }
            if (mpStageInfo->isWrdOfs()) {
                sWorldOffset::getInstance()->Init(pos);
            }
        }
        if (!isDisableCreateCharacter() && (mpStageInfo == nullptr || !mpStageInfo->isJoint())) {
            static_cast<sGUIExt*>(sGUI::getInstance())->dispStageName(mTrueStageNo);
        }
    }
    sSetManager::getInstance()->setSetPersistentEvenIfNoSbc(false);
    if (isFindamStage()) {
        sSetManager::getInstance()->setSetPersistentEvenIfNoSbc(true);
    }
    sSetManager::getInstance()->createSet(mTrueStageNo);
    if (mpFSMEventMsgData != nullptr) {
        delete mpFSMEventMsgData;
        mpFSMEventMsgData = nullptr;
    }
    loadWaypoint();
    sNpcManager::getInstance()->initStage();
    sQuestManagerExt::getInstance()->initStage();
    sSetManager::getInstance()->initQuestList();
    sAIPawnTalkMgr::getInstance()->initStage();
    sAIPawnNotice::getInstance()->initGame();
    static_cast<sAreaExt*>(sArea::getInstance())->clearReadyBit();
    sMarker::getInstance()->initStage();
    mpLargeCamera = new (16u) uLargeEnemyCamera;
    if (mpLargeCamera != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_POSTPROCESS), mpLargeCamera, sUnitExt::GPT_POSTPROCESS);
    }
    sUnit::getInstance()->setUnitGroupMove(sUnitExt::UG_PAUSE, false);
    if (mLoadNgFlag) {
        move_to_title();
    }
    if (getStageNo() == 160 || getStageNo() == 201) {
        sRender::getInstance()->setRenderDetailControl(false);
    }
    sGame::getInstance()->onEnteredLand(0);
}

bool aStage::isCraftStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned char>(mpStageInfo->mFlag >> 8) & 1);
    } else {
        return false;
    }
}

void aStage::createGUIUnit() {
    if (getDTI() == aCharacterEditGame::DTI) {
        return;
    }
    if (mTrueStageNo == 151) {
        if (mpGUICredit) {
            mpGUICredit->kill();
            mpGUICredit = nullptr;
        }
        mpGUICredit = new (16u) uGUICredit;
        if (mpGUICredit) {
            mpGUICredit->setCreditType(1);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUICredit, sUnitExt::GPT_UI_SUB);
        }
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.setSCMEditDataDefault();
    static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.setSCCEditDataDefault();
    static_cast<sGUIExt*>(sGUI::getInstance())->createQuestActive();
    static_cast<sGUIExt*>(sGUI::getInstance())->createGauge();
    static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeExp();
    static_cast<sGUIExt*>(sGUI::getInstance())->createActionPalette();
    static_cast<sGUIExt*>(sGUI::getInstance())->createFKeyPalette();
    static_cast<sGUIExt*>(sGUI::getInstance())->createDamage();
    static_cast<sGUIExt*>(sGUI::getInstance())->createGainInfo();
    static_cast<sGUIExt*>(sGUI::getInstance())->createChargesHUD();
    static_cast<sGUIExt*>(sGUI::getInstance())->setActionPaletteVisible(true);
    static_cast<sGUIExt*>(sGUI::getInstance())->createTouchTargetSelector();
    static_cast<sGUIExt*>(sGUI::getInstance())->createShakeStick();
    static_cast<sGUIExt*>(sGUI::getInstance())->createTextHud();
    static_cast<sGUIExt*>(sGUI::getInstance())->createHudCustomSkillPallet();
    if (sArea::getInstance() && static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->createEngageInfo();
        static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeSkill();
        static_cast<sGUIExt*>(sGUI::getInstance())->createShakeEnemy();
        static_cast<sGUIExt*>(sGUI::getInstance())->createAimUnit();
        u32 job_id = 255;
        cContextInstHm* const context_my_player = sContextManager::getInstance()->getContextMyPlayer();
        if (context_my_player && context_my_player->isSync(false)) {
            job_id = cContextInterface::getJob(context_my_player);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->createJobHud(job_id);
    }
    if (mpGUIMapMini) {
        mpGUIMapMini->kill();
        mpGUIMapMini = nullptr;
    }
    mpGUIMapMini = new (16u) uGUIMapMini;
    if (mpGUIMapMini) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIMapMini, sUnitExt::GPT_UI_SUB);
        static_cast<sGUIExt*>(sGUI::getInstance())->setFocusMap(mpGUIMapMini);
    }
    if (mpGUIClock) {
        mpGUIClock->kill();
        mpGUIClock = nullptr;
    }
    mpGUIClock = new (16u) uGUIClock;
    if (mpGUIClock) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIClock, sUnitExt::GPT_UI_SUB);
    }
    if (mpGUIQuickParty) {
        mpGUIQuickParty->kill();
        mpGUIQuickParty = nullptr;
    }
    mpGUIQuickParty = new (16u) uGUIQuickParty;
    if (mpGUIQuickParty) {
        mpGUIQuickParty->setVisible(false);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIQuickParty, sUnitExt::GPT_UI_SUB);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->createPlaceName();
    static_cast<sGUIExt*>(sGUI::getInstance())->createNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->createMapGrid(0);
}

void aStage::loadStageFixFsm() {
    MtString path;
    u32 idx = 1;
    bool isSucceeded = false;
    do {
        path.format("scr\\st%04d\\fsm\\fix_%04d", getStageNo(), idx);
        isSucceeded = addFSMOrderFromName(path, 1000);
        idx++;
    } while (isSucceeded);
}

void aStage::loadStageResource(s32 stgNo) {
    if (mpStageInfo == nullptr) {
        return;
    }
    if (mpStageInfo->getScrScheduler()) {
        mpScrSchdl = new (16u) uScheduler;
        if (mpScrSchdl) {
            mpScrSchdl->setData(mpStageInfo->getScrScheduler());
            sUnit::getInstance()->addBottom(LINE_1, mpScrSchdl, sUnitExt::GPT_SCHEDULER);
            mpScrSchdl->setPause(true);
            mpScrSchdl->setPauseToFullStop(true);
        }
    }
    if (mpStageInfo->getFltScheduler()) {
        mpFltrSchdl = new (16u) uScheduler;
        if (mpFltrSchdl) {
            mpFltrSchdl->setData(mpStageInfo->getFltScheduler());
            sUnit::getInstance()->addBottom(LINE_1, mpFltrSchdl, sUnitExt::GPT_SCHEDULER);
            mpFltrSchdl->setPause(true);
            mpFltrSchdl->setPauseToFullStop(true);
        }
    }
    sCollision::getInstance()->lockSystem();
    for (u32 i = 0; i < 3; ++i) {
        if (mpStageInfo->getScrSbc(i)) {
            mScrSbcHandle[i] = sCollision::getInstance()->registResource(mpStageInfo->getScrSbc(i), 1, 0, true, false);
        }
        if (mpStageInfo->getEffSbc(i)) {
            mEffSbcHandle[i] = sCollision::getInstance()->registResource(mpStageInfo->getEffSbc(i), 2, 0, true, false);
        }
    }
    sCollision::getInstance()->unlockSystem();
    static_cast<sAIExt*>(sAI::getInstance())->offNaviMeshMatrix();
    if (mpStageInfo->getNaviMesh()) {
        static_cast<sAIExt*>(sAI::getInstance())->setNavigationMesh(this, mpStageInfo->getNaviMesh(), MtVector3::Zero);
    }
    if (mpStageJointCtrl) {
        sUnit::getInstance()->addBottom(LINE_2, mpStageJointCtrl, sUnitExt::GPT_SCHEDULER);
        mStageType = 2;
    }
    if (mpStageFieldCtrl) {
        sUnit::getInstance()->addBottom(LINE_2, mpStageFieldCtrl, sUnitExt::GPT_SCHEDULER);
        mStageType = 2;
    } else if (mpStagePartsCtrl) {
        sUnit::getInstance()->addBottom(LINE_2, mpStagePartsCtrl, sUnitExt::GPT_SCHEDULER);
    }
    if (mpStageInfo->getOCC()) {
        mprOCC = mpStageInfo->getOCC();
        mprOCC->addRef();
        static_cast<sOccluderEx*>(sOccluder::getInstance())->stageInit();
    }
    if (mpStageInfo->getStartPos()) {
        mprStartPos = mpStageInfo->getStartPos();
        mprStartPos->addRef();
    }
    if (mpStageInfo->getSceLoadFlag()) {
        if (!isJointStage()) {
            loadScenarioResource(stgNo, mpStageInfo->getSceLoadFlag());
        }
        if (mpStageInfo->getSceLoadFlag() & 4) {
            loadTreeResource(stgNo);
        }
    }
    loadResStageEffect();
    loadResStageWeather();
    loadResUnitCtrl();
    releaseResZoneStatus();
    rStageInfo* p_st_info = mpStageInfo;
    if (p_st_info && sZoneStatus::getInstance()) {
        sZoneStatus::getInstance()->addZoneStatus(p_st_info->getZoneStatus(), MtVector3::Zero);
    }
    loadResStageSound(stgNo);
    mpStageMsgData = new (16u) cTalkMsgData;
    if (mpStageMsgData) {
        MT_CHAR path[64];
        snprintf(path, 64, "ui\\00_message\\examine_message\\stage\\stage_examine_st%04d", getStageNo());
        rGUIMessage* pMsgData = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(rGUIMessage::DTI, path, 1, false));
        mpStageMsgData->setMsgData(pMsgData);
        rMsgSet* pMsgSetData = static_cast<rMsgSet*>(sArchiveManager::getInstance()->createRes(rMsgSet::DTI, path, 1, false));
        mpStageMsgData->setMsgSetData(pMsgSetData);
        if (pMsgData) {
            pMsgData->release();
        }
        if (pMsgSetData) {
            pMsgSetData->release();
        }
    }
}

bool aStage::isPartyLargeStage() {
    if (mpStageInfo != nullptr) {
        return mpStageInfo->isLargeParty();
    }
    return false;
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

bool aStage::isJointStage() {
    if (mpStageInfo != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpStageInfo->mFlag) & 2) >> 1);
    } else {
        return false;
    }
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

__attribute__((weak)) void aStage::move() {
    DDON_STUB("aStage::move")
    /* stub */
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

void aStage::move_init() {
    sFlag::getInstance()->setFlagOn_Status(0);
    sFlag::getInstance()->setFlagOn_Status(8);
    sFlag::getInstance()->setFlagOn_Status(9);
    enum { R1_SCR_SETUP_WAIT, R1_PAWN_JOIN_WAIT, R1_END };
    enum { R2_PAWN_PT_JOIN_INIT, R2_PAWN_PT_JOIN_WAIT_0, R2_PAWN_PT_JOIN_WAIT_1 };
    switch (mRno1) {
    case R1_SCR_SETUP_WAIT:
        if (isStageSetup()) {
            if (sQuestManagerExt::getInstance()->isJoinPartyPawn_Create()) {
                setRno1(R1_PAWN_JOIN_WAIT, 0);
            } else {
                setRno1(R1_END, 0);
            }
        }
        break;
    case R1_PAWN_JOIN_WAIT:
        if (!sQuestManagerExt::getInstance()->isJoinPartyPawn_Create()) {
            setRno1(R1_END, 0);
            break;
        }
        {
            bool isEndPawnJoin = false;
            switch (mRno2) {
            case R2_PAWN_PT_JOIN_INIT:
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->joinPartyMyPawn(1);
                mPawnJoinTimer = 0.0f;
                setRno23(R2_PAWN_PT_JOIN_WAIT_0, 0);
                break;
            case R2_PAWN_PT_JOIN_WAIT_0:
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(73) == sNetworkExt::NET_STAT_REQ) {
                    break;
                }
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(73) == sNetworkExt::NET_STAT_ERROR) {
                    mRno2 = 0;
                } else {
                    setRno23(R2_PAWN_PT_JOIN_WAIT_1, 0);
                    isEndPawnJoin = true;
                }
                break;
            case R2_PAWN_PT_JOIN_WAIT_1:
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyOnPawnMemberNum() != 0) {
                    mRno2++;
                    isEndPawnJoin = true;
                }
                break;
            }
            mPawnJoinTimer += sMain::getInstance()->getDeltaTime();
            if (mPawnJoinTimer > sMain::getInstance()->getFps() * 30.0f) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqSpecialError(nError::ERROR_CODE_CLIENT_REQ_TIMEOUT, 13, true, false, false);
            } else if (isEndPawnJoin) {
                setRno1(R1_END, 0);
            }
        }
        break;
    case R1_END:
        if (isDisableFadeIn()) {
            mbInitFade = true;
        }
        if (mTrueStageNo == 150 && sGame::getInstance()->isNewGame()) {
            sEventManager::getInstance()->requestEvent(101, 0, 101, 0);
            sGame::getInstance()->setIsNewGame(false);
        }
        if (!isDisableCreateCharacter()) {
            sOmManager::getInstance()->startStageInit();
        }
        setRno(1, 0);
        break;
    }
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

void aStage::move_fade() {
    switch (mRno1) {
    case 0:
        if (mGuardData.mJmpStatus == 1) {
            if (!sGame::getInstance()->isFadeOut()) {
                sGame::getInstance()->fadeOut(15.0f, sGame::getInstance()->getFadeType());
            }
            if (isJointStage()) {
                sResource::getInstance()->setForceBackGround(false);
            }
            setJmpStatus(2);
            sUnit::getInstance()->setUnitGroupMove(57, false);
            static_cast<sSoundExt*>(sSound::getInstance())->stopAllStreamToFade();
            static_cast<sSoundExt*>(sSound::getInstance())->setMasterVolumeParam(2, 15.0f, 0.0f);
            initEventLoading();
            if (mpJmpDTI != nullptr && getJmpStageNo() < 0) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->reqSaveCharInfo(sGame::getInstance()->getCharData(), true);
                static_cast<sGUIExt*>(sGUI::getInstance())->reqSaveShortcut();
                static_cast<sGUIExt*>(sGUI::getInstance())->finishGameUI();
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->finalAllSessionRequest();
                mRno1 = 1;
            } else {
                mRno1 = 2;
            }
        }
        break;
    case 1:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getNetStorageCharInfo()->isSaveComplete()) {
            sNetworkExt::NET_STAT state = static_cast<sNetworkExt*>(sNetwork::getInstance())->getNetStorageCharInfo()->getStatus(0);
            if (state != sNetworkExt::NET_STAT_REQ) {
                mRno1 = 2;
            }
        }
        break;
    case 2:
        if (sGame::getInstance()->isFadeEnd()) {
            sFlag::getInstance()->setFlagOn_Status(0);
            if (!sResource::getInstance()->isLoading()) {
                sPlayerManager::getInstance()->callbackPawnChangeArea(static_cast<sAreaExt*>(sArea::getInstance())->isLobby(getJmpStageNo()));
                if (mpJmpDTI != nullptr) {
                    if (getJmpStageNo() >= 0) {
                        static_cast<sAreaExt*>(sArea::getInstance())->jumpStage(*mpJmpDTI, getJmpStageNo(), getJmpPosNo());
                    } else {
                        sArea::getInstance()->jump(*mpJmpDTI);
                    }
                    ++mRno1;
                }
                sFlag::getInstance()->setFlagOn_Status(8);
                keepArcStage();
            }
        }
        break;
    default:
        sFlag::getInstance()->setFlagOn_Status(0);
        break;
    }
    reqEventLoading(sMain::getInstance()->getFps());
}

__attribute__((weak)) void aStage::move_event() {
    DDON_STUB("aStage::move_event")
    /* stub */
}

__attribute__((weak)) void aStage::move_event_fsm() {
    DDON_STUB("aStage::move_event_fsm")
    /* stub */
}

void aStage::move_warp() {
    switch (mRno1) {
    case 0:
        if (mWarpStartPosNo < 0) {
            setRno(1, 0);
            break;
        }
        sGame::getInstance()->onDisableActionPlayer();
        mWarpWaitTimer = 0.0f;
        if (!sGame::getInstance()->isFadeOut()) {
            sGame::getInstance()->fadeOut(15.0f, 0);
            if (mWarpType == 2 || mWarpType == 3) {
                mWarpWaitTimer = sMain::getInstance()->getFps();
            }
        }
        sFlag::getInstance()->setFlagOn_SystemFix(9);
        setRno1(1, 0);
        break;
    case 1:
        if (sGame::getInstance()->isFadeEnd()) {
            warpPlPos(mWarpStartPosNo);
            setRno1(2, 0);
        }
        break;
    case 2:
        if (isStageSetup()) {
            if (mWarpType != 2) {
                sOmManager::getInstance()->startStageInit();
            }
            setRno1(3, 0);
        }
        break;
    case 3: {
        sFlag::getInstance()->setFlagOn_Status(9);
        mWarpWaitTimer -= sMain::getInstance()->mDeltaTime;
        bool wait_om = false;
        if (mWarpType != 2) {
            wait_om = !sOmManager::getInstance()->isStageInitOK();
        }
        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
        if (pPl != nullptr && pPl->isEnable() && mWarpType == 3) {
            MtVector3 pl_pos = sWorldOffset::getInstance()->getOffsetPos(mWarpStartPos);
            pPl->resetPos(pl_pos);
            if (!isSplitSbc(pl_pos)) {
                break;
            }
        }
        if (!(wait_om | (mWarpWaitTimer > 0.0f))) {
            setRno1(4, 0);
        }
        break;
    }
    case 4:
        sGame::getInstance()->fadeIn(15.0f, 0);
        mIsExecuteMenuJump = false;
        if (!static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
            sGame::getInstance()->offDisableActionPlayer();
        }
        mWarpStartPosNo = -1;
        mWarpType = 0;
        mWarpWaitTimer = 0.0f;
        sFlag::getInstance()->setFlagOff_SystemFix(9);
        mbOmFadeInFlagEnd = false;
        setRno(1, 0);
        break;
    }
}

void aStage::move_menu_warp() {
    switch (mRno1) {
    case 0: {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isLobbyWarpRequest()) {
            setRno1(100, 0);
        } else {
            uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
            if (pPlayer != nullptr) {
                pPlayer->getActionRequestPtr()->requestAction(nHuman::ACT_PLAYER_WARP);
            }
            setRno1(1, 0);
        }
    } break;
    case 1: {
        uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
        if (pPlayer == nullptr || pPlayer->getActMgrPtr() == nullptr) {
            setRno1(100, 0);
        } else {
            const bool isOmTiming = pPlayer->getIsOmTiming();
            const bool isEndAction = pPlayer->getActMgrPtr()->isEndAction() || pPlayer->getActMgrPtr()->getActionNo() != nHuman::ACT_PLAYER_WARP;
            if (isOmTiming || isEndAction) {
                setRno1(100, 0);
            }
        }
    } break;
    case 100: {
        uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
        if (pPlayer != nullptr) {
            MtString plname;
            plname.format("%s %s", pPlayer->getContextInterface().getFirstName(), pPlayer->getContextInterface().getLastName());
            sChat::getInstance()->addMessage(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 112),
                sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
                nullptr,
                true,
                plname.ptr(),
                nullptr,
                0,
                0,
                0,
                0,
                nullptr,
                nullptr,
                nullptr,
                0);
        }
        setJmpStatus(0);
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isLobbyWarpRequest()) {
            requestWarp(static_cast<sGUIExt*>(sGUI::getInstance())->getMenuJumpPosNo(), 0);
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setLoadingAreaNo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMenuJumpStageNo(),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMenuJumpPosNo(),
                false);
            requestStageJump(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMenuJumpStageNo(),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMenuJumpPosNo(),
                0,
                false);
            sFlag::getInstance()->setFlagOn_SystemFix(1);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setAreaChangeJumpType(1);
        }
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->warpEndNotice();
        setRno(1, 0);
    } break;
    }
}

void aStage::updateMoveUnit() {
    cUnit* pUnit;
    for (u32 i = 0; i < mMoveOff.length(); i++) {
        pUnit = static_cast<cUnit*>(mMoveOff[i]->cast(cUnit::DTI));
        if (pUnit != nullptr && !pUnit->isEnable()) {
            mMoveOff.erase(pUnit);
            i--;
        }
    }
    for (u32 i = 0; i < mDrawOff.length(); i++) {
        pUnit = static_cast<cUnit*>(mDrawOff[i]->cast(cUnit::DTI));
        if (pUnit != nullptr && !pUnit->isEnable()) {
            mDrawOff.erase(pUnit);
            i--;
        }
    }
}

void aStage::setRno1(u8 r1, u8 r2) {
    this->cArea::mRno = (this->cArea::mRno0 | (r1 * 256)) | (r2 * 65536);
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

void aStage::callNormalStageBGM() {
    mbInitSound = true;
}

void aStage::moveLocation() {
    if (!mpStageInfo) {
        return;
    }
    if (!mbInitFade) {
        return;
    }
    rLocationData* pLcd = mpStageInfo->getLocation();
    if (!pLcd) {
        return;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (!pPl) {
        return;
    }
    MtVector3 plPos = pPl->getWorldPos();
    f32 plAngY = pPl->getAngle().y;
    u32 max = pLcd->getDataNum();
    u32 top = mLocationTop;
    u32 num = (max + 1) / 2;
    u32 no = top;
    for (u32 i = 0; i < num; i++) {
        no = top + i;
        if (no >= max) {
            no -= max;
        }
        rLocationData::Data* data = pLcd->getData(no);
        if (data) {
            if (mLocationFlag.check(no)) {
                if (data->mType == rLocationData::TYPE_TRIGGER) {
                    if (!data->hitcheck(plPos)) {
                        mLocationFlag.off(no);
                    }
                }
            } else if (data->hitcheck(plPos, plAngY)) {
                mLocationFlag.set(no);
                if (data->mMessageNo) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->dispSpotName(data->mMessageNo);
                }
                if (data->mWarpPointId) {
                    sGame::getInstance()->updateLastBase(data->mWarpPointId);
                }
                break;
            }
        }
    }
    mLocationTop = no + 1;
    if (mLocationTop >= max) {
        mLocationTop = 0;
    }
    u32 warp_no = 0;
    for (u32 i = 0; i < max; i++) {
        rLocationData::Data* data = pLcd->getData(i);
        if (data && data->mWarpPointId && data->hitcheck(plPos)) {
            warp_no = data->mWarpPointId;
            break;
        }
    }
    if (mNowBaseId != warp_no) {
        mLastBaseId = mNowBaseId;
        mNowBaseId = warp_no;
    }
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

void aStage::reqLoadEvArc(u8 fsm) {
    mEvArcTicket = sArchiveManager::INVALID_TICKET;
    mTelopArcTicket = sArchiveManager::INVALID_TICKET;
    MT_CHAR path[64];
    if (fsm) {
        mEvArcTicket = sArchiveManager::getInstance()->IssueTicket();
        sArchiveManager::getInstance()->addTagEx(mEvArcTicket, rArchiveListArray::convTagId("effect_event"));
        for (u32 i = 0; i < sEventManager::getInstance()->mFsmNpcList.length(); i++) {
            snprintf(path, 64, "n%04d", sEventManager::getInstance()->mFsmNpcList.at(i)->mNpcId);
            if (sArchiveManager::getInstance()->isEnableArcTag(rArchiveListArray::convTagId(path))) {
                if (mEvArcTicket == sArchiveManager::INVALID_TICKET) {
                    mEvArcTicket = sArchiveManager::getInstance()->IssueTicket();
                }
                sArchiveManager::getInstance()->addTagEx(mEvArcTicket, rArchiveListArray::convTagId(path));
            }
        }
    }
    s32 stage;
    s32 no;
    sEventManager::getInstance()->getEventStage(getExecEventId(), stage, no);
    if (stage == 900 && no <= 79) {
        snprintf(path, 64, "st%04dev%02d", stage, no);
    } else {
        snprintf(path, 64, "st%04dev%03d", stage, no);
    }
    if (sArchiveManager::getInstance()->isEnableArcTag(rArchiveListArray::convTagId(path))) {
        if (mEvArcTicket == sArchiveManager::INVALID_TICKET) {
            mEvArcTicket = sArchiveManager::getInstance()->IssueTicket();
        }
        sArchiveManager::getInstance()->addTagEx(mEvArcTicket, rArchiveListArray::convTagId(path));
    }
    if (mEvArcTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->attestationTicket(mEvArcTicket);
    }
    mTelopArcTicket = sArchiveManager::getInstance()->IssueTicket();
    if (mTelopArcTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->addTagEx(mTelopArcTicket, rArchiveListArray::convTagId("uGUITelop"));
        sArchiveManager::getInstance()->attestationTicket(mTelopArcTicket);
    }
    if (fsm) {
        sNpcManager::getInstance()->loadFsmMotionArc();
        sNpcManager::getInstance()->startExMotArcLoad();
    }
}

__attribute__((weak)) void aStage::stopMoveUnit(bool sleep) {
    DDON_STUB("aStage::stopMoveUnit")
    /* stub */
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

__attribute__((weak)) void aStage::stopMoveUnitFsm(bool sleep) {
    DDON_STUB("aStage::stopMoveUnitFsm")
    /* stub */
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

void aStage::warpPlPos(u32 startPosNo) {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return;
    }
    MtVector3 pos = MtVector3::Zero;
    MtVector3 ang = MtVector3::Zero;
    if (!getStartPosAng(startPosNo, pos, ang, 0)) {
        return;
    }
    pPl->resetPos(sWorldOffset::getInstance()->getOffsetPos(pos));
    pPl->setAngle(ang);
    mWarpStartPos = pos;
    pPl->getActionRequestPtr()->requestAction(1);
    for (u32 i = 0; i < 8; i++) {
        cContextInstHm* p_inst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (p_inst == nullptr) {
            continue;
        }
        if (!p_inst->isValid()) {
            continue;
        }
        if (!cContextInterface::isPawnOwner(p_inst)) {
            continue;
        }
        uHuman* p_hm = sPlayerManager::getInstance()->getPlayerParty(cContextInterface::getMemberIndex(p_inst));
        if (p_hm == nullptr) {
            continue;
        }
        MtVector3 pwn_pos;
        MtVector3 pwn_ang;
        getStartPosAng(startPosNo, pwn_pos, pwn_ang, i);
        p_hm->resetPos(sWorldOffset::getInstance()->getOffsetPos(pwn_pos));
        p_hm->setAngle(pwn_ang);
        p_hm->getActionRequestPtr()->requestAction(1);
    }
    warpCommon();
}

void aStage::requestWarp(s32 startPosNo, u32 type) {
    mWarpStartPosNo = startPosNo;
    mWarpType = static_cast<s32>(type);
    sFlag::getInstance()->setFlag(4u, 9u, true, true, false);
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

bool aStage::requestMenuJump() {
    if (mGuardData.mJmpStatus != 0) {
        return false;
    } else {
        mIsExecuteMenuJump = true;
        mGuardData.mJmpStatus = 3;
        return true;
    }
}

void aStage::execDbgGameMenu() {
}

bool aStage::addFSMOrderFromName(MT_CTSTR filePath, u32 starter) {
    if (mpFSMTaskCtrl != nullptr) {
        lock();
        bool isSuccess = mpFSMTaskCtrl->addFSMTaskOrderFromName(filePath, starter);
        unlock();
        return isSuccess;
    }
    return false;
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

__attribute__((weak)) void aStage::final() {
    DDON_STUB("aStage::final")
    /* stub */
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

void aStage::createProperty(MtPropertyList& s) {
    this->cArea::createProperty(s);
}

bool aStage::isRequestJump() {
    return mGuardData.mJmpStatus != 0;
}

bool aStage::isEnableJointArea(s32 areaNo) {
    return mJointAreaNoPl == areaNo;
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
    releaseStageWeather();
    rStageInfo* p_st_info = mpStageInfo;
    if (p_st_info == nullptr) {
        return;
    }
    rSoundAreaInfo* p_snd_info = p_st_info->getSoundAreaInfo();
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    sWeatherManager::getInstance()->setWeatherParamInfoTbl(p_st_info->getWeatherParamInfoTbl());
    sWeatherManager::getInstance()->setWeatherStageInfo(p_st_info->getWeatherStageInfo());
    sWeatherManager::getInstance()->setWeatherParamEfcInfo(p_st_info->getWeatherParamEfcInfo());
    sWeatherManager::getInstance()->setWeatherEffectParam(p_st_info->getWep());
    sWeatherManager::getInstance()->setGrassWindOff(p_st_info->isWindOff());
    rSoundAreaInfo* p_sai = p_st_info->getSoundAreaInfo();
    if (p_sai != nullptr) {
        sWeatherManager::getInstance()->setSoundAmbientRes(p_sai->getSndAmbientRes());
    }
    sWeatherManager::getInstance()->setLightZoneRes(p_st_info->getZone(nStage::STG_ZONE_LIGHT));
    sWeatherManager::getInstance()->setDayNightLightChgFrame(p_st_info->getDayNightLightChgFrame());
    sWeatherManager::getInstance()->setDayNightFogChgFrame(p_st_info->getDayNightFogChgFrame());
    sWeatherManager::getInstance()->setSkyInfiniteLightGroupType(p_st_info->getSkyInfiniteLightGroupType());
    sWeatherManager::getInstance()->setEnvMapSkyForce(p_st_info->isEnvMapSky());
    sWeatherManager::getInstance()->setupWeatherStageUnit();
    sWeatherManager::getInstance()->setGrassFadeDistanceStage(p_st_info->getGrassFadeBeginDistance(), p_st_info->getGrassFadeEndDistance());
    rZone* p_zone_com = nullptr;
    rZone* p_zone_scr = p_st_info->getZoneIndoorScr();
    rZone* p_zone_efc = p_st_info->getZoneIndoorEfc();
    if (p_snd_info != nullptr) {
        p_zone_com = p_snd_info->getSndZoneTrigger();
    }
    sWeatherManager::getInstance()->addZoneIndoorRes(p_zone_com, p_zone_scr, p_zone_efc, MtVector3::Zero);
    mpLightSchdl = createStageWeatherScheduler(p_st_info->getStageLightSchdl());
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

void aStage::loadResStageSound(s32 stgNo) {
    bool isSplit = false;
    rSoundAreaInfo* pSndInfo = nullptr;
    if (mpStageInfo) {
        pSndInfo = mpStageInfo->getSoundAreaInfo();
    }
    if (pSndInfo) {
        MtVector3 pos(MtVector3::Zero);
        rZone* pZone = pSndInfo->getSndZoneTrigger();
        if (pZone) {
            mpSoundTrigger = new (16u) uSoundTrigger;
            if (mpSoundTrigger) {
                mpSoundTrigger->setupFromResource(pZone, pos);
                sUnit::getInstance()->addBottom(LINE_15, mpSoundTrigger, sUnitExt::GPT_SOUND);
            }
        }
        pZone = pSndInfo->getSndZoneOcclusion();
        if (pZone) {
            mpSoundOcclusion = new (16u) uSoundOcclusion;
            if (mpSoundOcclusion) {
                mpSoundOcclusion->setupFromResource(pZone, pos);
                sUnit::getInstance()->addBottom(LINE_15, mpSoundOcclusion, sUnitExt::GPT_SOUND);
            }
        }
        pZone = pSndInfo->getSndZoneGenerator();
        if (pZone) {
            mpSoundGenerator = new (16u) uSoundGenerator;
            if (mpSoundGenerator) {
                mpSoundGenerator->setupFromResource(pZone, pos);
                sUnit::getInstance()->addBottom(LINE_15, mpSoundGenerator, sUnitExt::GPT_SOUND);
            }
        }
        for (u32 i = 0; i < 4; ++i) {
            static_cast<sSoundExt*>(sSound::getInstance())->setEQDistToArea(i, pSndInfo->getSoundEqLengthNo(i));
        }
        isSplit = static_cast<sAreaExt*>(sArea::getInstance())->isLestaniaStage();
        static_cast<sSoundExt*>(sSound::getInstance())->loadBgmResource(isLobby(), isSplit, pSndInfo);
    }
    rSoundAttributeSe* pSoundAttribute = static_cast<sSoundExt*>(sSound::getInstance())->loadAttributeSeResource();
    if (pSoundAttribute) {
        mprSoundAttribute = pSoundAttribute;
        pSoundAttribute->addRef();
        pSoundAttribute->release();
    }
    if (!isLobby()) {
        static_cast<sSoundExt*>(sSound::getInstance())->loadBattleCommon();
    }
}

void aStage::initPlantTree(rPlantTree* pRes) {
    releasePlantTree();
    if (pRes == nullptr) {
        return;
    }
    for (u32 i = 0; i < pRes->getTreeNum(); i++) {
        rPlantTree::Tree* pTree = pRes->getTree(i);
        if (pTree == nullptr || pTree->mOmId == 0 || pTree->getPointListNum() == 0) {
            continue;
        }
        s32 omNumber = pTree->getOmId();
        u32 num = pTree->getPointListNum();
        for (u32 j = 0; j < num; j++) {
            rPlantTree::Tree::Point* pPnt = pTree->getPointList(j);
            if (pPnt == nullptr) {
                continue;
            }
            cOmTreeControl* pctrl = sOmManager::getInstance()->createTreeInsCtrl(omNumber);
            if (pctrl == nullptr) {
                continue;
            }
            MtQuaternion quat;
            MtMatrix mat;
            mat.setRotateZXY(pPnt->mAngle);
            quat.setRotationMatrix(mat);
            if (quat.w < 0.0f) {
                quat *= -1.0f;
            }
            pctrl->mOmID = omNumber;
            pctrl->mPos = pPnt->mPosition;
            pctrl->mQuat = quat;
            mOmTreeCtrl.add(pctrl);
        }
    }
}

bool aStage::isEnableStageJump(bool isPermitLargeParty) const {
    if (mGuardData.mJmpStatus != 0) {
        return false;
    }
    if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isPartyLargeStage() && !isPermitLargeParty && static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        return false;
    }
    return sQuestManagerExt::getInstance()->isEnableStageJump();
}

bool aStage::isEnableStageJumpSce(s32 stageNo) const {
    if (mGuardData.mJmpStatus != 0) {
        return false;
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby() && sGame::getInstance()->getStageNo() == stageNo) {
        return true;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby() && static_cast<sAreaExt*>(sArea::getInstance())->isLobby(stageNo)) {
            return true;
        }
        if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isPartyLargeStage()) {
            return false;
        }
        if (sGame::getInstance()->getStageNo() == stageNo) {
            return true;
        }
    }
    return sQuestManagerExt::getInstance()->isEnableStageJump();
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

void aStage::updateCraftPawn() {
    if (getCraftPawnCtrl() == nullptr) {
        return;
    }
    getCraftPawnCtrl()->requestUpdatePawn();
}

bool aStage::isEndCreditGUI() {
    return (mpGUICredit != nullptr) && (mpGUICredit->mResult == uGUIBase::RESULT_EXIT);
}

bool aStage::isLargeCamera() {
    if (mpLargeCamera != nullptr) {
        return mpLargeCamera->isLargeCamera();
    } else {
        return false;
    }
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

u32 aStage::getStageFeatureNum() {
    return static_cast<unsigned char>(((((mStageFeature[0] != 0) + (mStageFeature[1] != 0)) + (mStageFeature[2] != 0)) + (mStageFeature[3] != 0)) + (mStageFeature[4] != 0));
}

u32 aStage::getStageFeature(u32 idx) {
    if (idx <= 4u) {
        return mStageFeature[idx];
    } else {
        return 0;
    }
}

const MtDTI& aStage::getDTI() const {
    return aStage::DTI;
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

template MtTypedArray<cOmTreeControl>::~MtTypedArray();

template const char* MtStringEx<64>::format(const char*, ...);

template sItemManager::stRequest* sItemManager::cItemBag::changeJobReq<aStage>(sItemManager::cChangeJob*, void(aStage::*)(void*), void*);

