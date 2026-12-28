// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sGame.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/GP.h"
#include "../../generated/shared/GpCourse.h"
#include "../../generated/shared/GpCourseEffect.h"
#include "Protocol/LoginSession/L2C.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "aStage.h"
#include "../../XFramework/cAISvUserProcess.h"
#include "cArcLoader.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCycleQuestManagerBase.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cEditParam.h"
#include "cEndContentsManager.h"
#include "cFSMBase.h"
#include "cFSMCamEv.h"
#include "cFSMCore.h"
#include "cFSMEvent.h"
#include "cFSMOrder.h"
#include "cFSMUnit.h"
#include "cGUIUtility.h"
#include "cGameTime.h"
#include "cNetBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "cPlayPointInfo.h"
#include "cQuestEventArg.h"
#include "cQuestEventManager.h"
#include "../../XFramework/cRemoteProcedure.h"
#include "../../XFramework/cResource.h"
#include "cStageCtrl.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nAbility.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nObjCondition.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAbilityList.h"
#include "rAdjustParam.h"
#include "../../XFramework/rArchive.h"
#include "rArchiveListArray.h"
#include "rAreaInfo.h"
#include "rAreaInfoJointArea.h"
#include "rAreaInfoStage.h"
#include "rCharacterEdit.h"
#include "../../XFramework/rGUIMessage.h"
#include "rJobLevelUpTbl.h"
#include "rLandInfo.h"
#include "rMsgSet.h"
#include "rPlayerExpTable.h"
#include "rStageToSpot.h"
#include "../../XFramework/rTexture.h"
#include "rWeaponResTable.h"
#include "rWepCateResTbl.h"
#include "../../XFramework/sAI.h"
#include "sAIPawnTalkMgr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRemoteProcedure.h"
#include "sRemoteProcedureExt.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "sSetManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uFade.h"
#include "uHuman.h"
#include "uLantern.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 RoleAllocation[10] = {
    1,
    1,
    1,
    2,
    3,
    1,
    1,
    2,
    3,
    2,
};

static const u32 RoleDps[5] = {
    1,
    2,
    3,
    6,
    7,
};

static const u32 RoleHealer[3] = {
    4,
    8,
    10,
};

static const u32 RoleTank[2] = {
    5,
    9,
};

sGame* sGame::mpInstance;

MtObject* sGame::MyDTI::newInstance() const {
    return new (16u) sGame;
}

void* sGame::operator new(size_t sz, u32 align) {
    return sGame::getAllocator()->memAlloc(sz, align, sGame::DTI.getID());
}

MtObject* cChargeEffectUID::MyDTI::newInstance() const {
    return new (16u) cChargeEffectUID;
}

sGame::sGame() : mStageNo(-1), mStageNoOld(-1), mStartPosNo(-1), mIsReqJumpStageFromLobby(false), mIsReqChangeServer(false), mIsNewGame(false), mIsViaPrologue(false), mIsPlayerEditNow(false), mIsReqSyncAreaJump(false), mpBaseParam(nullptr), mpJobBaseParam(nullptr), mpAblityList(nullptr), mpExpTable(nullptr), mpWepResIndexTbl(nullptr), mpWepResTable(nullptr), mpWepCateResTbl(nullptr), mpPlayPointInfo(nullptr), mIsLobbyIn(false), mpFade(nullptr), mFadeType(FADE_BLACK), mEventTreeHIGH(false), mPartnerPawnId(0), mPartnerPawnPersonality(1), mLikability(0), mPawnPresentItemID(0), mPawnPresentItemNum(0), mCanReviveStock(false), mIsGameOverLobby(false), mpAreaInfo(nullptr), mpAreaInfoJointArea(nullptr), mpAreaInfoStage(nullptr), mpLandInfo(nullptr), mpCommonMsgData(nullptr), mpStageToSpot(nullptr), mIsOpeningMovieLook(false), mLastBaseId(0), mPartyWarpLimit(0), mPartyWarpId(0), mPartyWarpSecOrigin(0) {
    setReqStageNoPrivate(-1);
    setReqStartPosNoPrivate(-1);
    sGame::mpInstance = this;
    mpNetRpc = nNetBase::cNetBase::createNetRpc(49u);
    if (mpNetRpc != nullptr) {
        mpNetRpc->setup(sRemoteProcedureExt::USER_RPC_ID_GAME);
    }
    for (u32 i = 0; i < 8; i++) {
        mIsParty[i] = false;
    }
    clearPawnValue();
    mDisableActionPlayer = false;
    mIsBossBattle = false;
    MtDTI* pDTITable[7] = {
        &cFSMCore::DTI,
        &cFSMBase::DTI,
        &cFSMOrder::DTI,
        &cFSMEvent::DTI,
        &cFSMUnit::DTI,
        &cFSMCamEv::DTI,
        nullptr,
    };
    MT_CTSTR DTIName[7] = {
        "使用禁止",
        "使用禁止",
        "汎用命令群FSM",
        "イベント用FSM",
        "ユニット制御用FSM",
        "カメラデモ用FSM",
        nullptr,
    };
    for (u32 i = 0; pDTITable[i] != nullptr; i++) {
        cAISvUserProcess::getInstance(nullptr)->entryUserObject(pDTITable[i], DTIName[i]);
        MtObject* pobj = pDTITable[i]->newInstance();
        if (pobj != nullptr) {
            delete pobj;
        }
    }
    mpJobLevelUpTbl2.fill(nullptr);
    mLimitJobLevel = 50;
    mLimitJobPoint = 200000;
    mLimitCraftLevel = 10;
    mLimitCraftSkillLevel = 10;
    mReturnStageNo = -1;
    mReturnStartPosNo = -1;
    mUseItemSlotLimitByStorage = 0;
    mMaterialItemSlotLimitByStorage = 0;
    mArmItemSlotLimitByStorage = 0;
    mJobItemSlotLimitByStorage = 0;
    mAllItemSlotLimitByStorage = 0;
    mUseItemSlotLimitByStorageEx = 0;
    mMaterialItemSlotLimitByStorageEx = 0;
    mArmItemSlotLimitByStorageEx = 0;
    mJobItemSlotLimitByStorageEx = 0;
    mAllItemSlotLimitByStorageEx = 0;
    mUseItemSlotLimitByMyBag = 0;
    mMaterialItemSlotLimitByMyBag = 0;
    mArmItemSlotLimitByMyBag = 0;
    mJobItemSlotLimitByMyBag = 0;
    mKeyItemSlotLimitByMyBag = 0;
    mChargeCourseParam.setAutoDelete(true);
    mChargeCourseVersion = 0;
    for (u32 i = 0; i < 48; i++) {
        if (mChargeEffectDefault[i].mID < nGpCourse::GP_COURSE_EFFECT_MAX) {
            mChargeEffectParam[mChargeEffectDefault[i].mID] = mChargeEffectDefault[i].mParam;
        }
    }
    resetChargeFlagAll();
    initKeepArc();
    mpPlayPointInfo = new (16u) cPlayPointInfo();
}

void sGame::setReqStageNoPrivate(s32 NewValue) {
    mGuardData.mReqStageNo = NewValue;
}

void sGame::setReqStartPosNoPrivate(s32 NewValue) {
    mGuardData.mReqStartPosNo = NewValue;
}

void sGame::resetChargeFlagAll() {
    for (u32 i = 0; i < mChargeCourseParam.length(); i++) {
        setChargeCourse(mChargeCourseParam[i]->mCourseId, false, 0, false, false, 0);
    }
    mChargeEffectUID.resetChargeCount();
}

sGame::~sGame() {
    if (mpNetRpc != nullptr) {
        delete mpNetRpc;
        mpNetRpc = nullptr;
    }
    mpInstance = nullptr;
    mChargeEffectUID.clearRefChargeEffect();
    if (mpBaseParam != nullptr) {
        mpBaseParam->release();
        mpBaseParam = nullptr;
    }
    if (mpJobBaseParam != nullptr) {
        mpJobBaseParam->release();
        mpJobBaseParam = nullptr;
    }
    for (u32 i = 0; i < 10; i++) {
        if (mpJobLevelUpTbl2[i] != nullptr) {
            mpJobLevelUpTbl2[i]->release();
            mpJobLevelUpTbl2[i] = nullptr;
        }
    }
    if (mpAblityList != nullptr) {
        mpAblityList->release();
        mpAblityList = nullptr;
    }
    if (mpExpTable != nullptr) {
        mpExpTable->release();
        mpExpTable = nullptr;
    }
    if (mpPlayPointInfo != nullptr) {
        delete mpPlayPointInfo;
        mpPlayPointInfo = nullptr;
    }
    if (mpAreaInfo != nullptr) {
        mpAreaInfo->release();
        mpAreaInfo = nullptr;
    }
    if (mpAreaInfoJointArea != nullptr) {
        mpAreaInfoJointArea->release();
        mpAreaInfoJointArea = nullptr;
    }
    if (mpAreaInfoStage != nullptr) {
        mpAreaInfoStage->release();
        mpAreaInfoStage = nullptr;
    }
    if (mpLandInfo != nullptr) {
        mpLandInfo->release();
        mpLandInfo = nullptr;
    }
    if (mpCommonMsgData != nullptr) {
        delete mpCommonMsgData;
        mpCommonMsgData = nullptr;
    }
    releaseKeepAll();
}

void cChargeEffectUID::clearRefChargeEffect() {
    if (mpRefChargeEffectUID != nullptr) {
        MtMemoryAllocator::getAllocator(cChargeEffectUID::DTI)->memFree(static_cast<void*>(mpRefChargeEffectUID));
        mpRefChargeEffectUID = nullptr;
    }
    mNum = 0;
}

void sGame::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpNetRpc", reinterpret_cast<MtObject* *>(&mpNetRpc), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mReqStageNo", reinterpret_cast<MT_MFUNC>(&::sGame::getReqStageNoPrivate), reinterpret_cast<MT_MFUNC>(&::sGame::setReqStageNoPrivate), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mReqStartPosNo", reinterpret_cast<MT_MFUNC>(&::sGame::getReqStartPosNoPrivate), reinterpret_cast<MT_MFUNC>(&::sGame::setReqStartPosNoPrivate), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNoOld", &mStageNoOld, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartPosNo", &mStartPosNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeType", &mFadeType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReqJumpStageFromLobby", &mIsReqJumpStageFromLobby, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReqChangeServer", &mIsReqChangeServer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageCtrl", static_cast<MtObject*>(&mStageCtrl), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "NextStage", reinterpret_cast<MT_MFUNC>(&::sGame::getNextStage), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "プレイヤーを動けなくする", &mDisableActionPlayer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsParty", &mIsParty[0], 32u, 8u);
}

s32 sGame::getReqStageNoPrivate() const {
    return mGuardData.mReqStageNo;
}

s32 sGame::getReqStartPosNoPrivate() const {
    return mGuardData.mReqStartPosNo;
}

s32 sGame::getNextStage() {
    if (sArea::getInstance() != nullptr) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getNextStage();
        } else {
            return sGame::getInstance()->getReqStageNo();
        }
    } else {
        return -1;
    }
}

void cChargeEffectUID::createProperty(MtPropertyList& s) {
}

MtUI* sGame::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sGame::reset() {
    mDisableActionPlayer = false;
    mStageCtrl.clear();
    clearPawnValue();
    mLastBaseId = 0;
    mStageNo = -1;
    mStageNoOld = -1;
    mStartPosNo = -1;
    mIsReqSyncAreaJump = false;
    releaseKeepAll();
}

void sGame::move() {
    if (mpFade != nullptr) {
        if (mpFade->isEnable()) {
            if (mpFade->isEnd()) {
                if (mpFade->mFadeType <= 1) {
                    mpFade->kill();
                    mpFade = nullptr;
                    mFadeType = 0;
                    t64 ServerTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->mWorldServerTime.getTime();
                    u32 game_time = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->calcGameTimeMSec(ServerTime, static_cast<sNetworkExt*>(sNetwork::getInstance())->mTotalDeltaTime);
                    mGameTime.reqGameTime(game_time);
                    mGameWeather.reqWeatherID(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcWeather(ServerTime));
                    mGameMoonAge.reqMoonAge(static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcMoonAge(ServerTime)));
                    mGameTime.updateGameTime();
                    mGameWeather.updateGameWeather();
                    mGameMoonAge.updateGameMoonAge();
                } else {
                    t64 ServerTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->mWorldServerTime.getTime();
                    u32 game_time = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->calcGameTimeMSec(ServerTime, static_cast<sNetworkExt*>(sNetwork::getInstance())->mTotalDeltaTime);
                    mGameTime.reqGameTime(game_time);
                    mGameWeather.reqWeatherID(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcWeather(ServerTime));
                    mGameMoonAge.reqMoonAge(static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcMoonAge(ServerTime)));
                    mGameTime.updateGameTime();
                    mGameWeather.updateGameWeather();
                    mGameMoonAge.updateGameMoonAge();
                }
            } else {
                t64 ServerTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->mWorldServerTime.getTime();
                u32 game_time = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->calcGameTimeMSec(ServerTime, static_cast<sNetworkExt*>(sNetwork::getInstance())->mTotalDeltaTime);
                mGameTime.reqGameTime(game_time);
                mGameWeather.reqWeatherID(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcWeather(ServerTime));
                mGameMoonAge.reqMoonAge(static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcMoonAge(ServerTime)));
                mGameTime.updateGameTime();
                mGameWeather.updateGameWeather();
                mGameMoonAge.updateGameMoonAge();
            }
        } else {
            mpFade = nullptr;
            t64 ServerTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->mWorldServerTime.getTime();
            u32 game_time = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->calcGameTimeMSec(ServerTime, static_cast<sNetworkExt*>(sNetwork::getInstance())->mTotalDeltaTime);
            mGameTime.reqGameTime(game_time);
            mGameWeather.reqWeatherID(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcWeather(ServerTime));
            mGameMoonAge.reqMoonAge(static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcMoonAge(ServerTime)));
            mGameTime.updateGameTime();
            mGameWeather.updateGameWeather();
            mGameMoonAge.updateGameMoonAge();
        }
    } else {
        t64 ServerTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->mWorldServerTime.getTime();
        u32 game_time = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->calcGameTimeMSec(ServerTime, static_cast<sNetworkExt*>(sNetwork::getInstance())->mTotalDeltaTime);
        mGameTime.reqGameTime(game_time);
        mGameWeather.reqWeatherID(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcWeather(ServerTime));
        mGameMoonAge.reqMoonAge(static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCalcMoonAge(ServerTime)));
        mGameTime.updateGameTime();
        mGameWeather.updateGameWeather();
        mGameMoonAge.updateGameMoonAge();
    }
}

bool sGame::isFadeEnd() {
    return (mpFade == nullptr) || mpFade->isEnd();
}

void sGame::initDecideCharacter() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->clearAllEntryBoardInfo();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->clearMyClanInfo();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->clearFriendInfo();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->mReserveJob = -1;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->mPartyMatchType = sNetworkExt::MATCH_TYPE_UNKNOWN;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsCycleContentsPlayStart = false;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mDeathPenaltyWait = false;
    static_cast<sGUIExt*>(sGUI::getInstance())->setServerOption();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateClanSetting(sGame::getInstance()->mCharData.mCharData.mOption.mIsClanNtc);
    static_cast<sGUIExt*>(sGUI::getInstance())->mDispGuideNo = 0;
    sItemManager::getInstance()->releseRequestCommand();
    mIsGameOverLobby = false;
}

void sGame::initJoinLobby() {
}

void sGame::reflectContextMyPlayer(cCharacterData* pData) {
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    if (pContext == nullptr) {
        return;
    }
    if (pData == nullptr) {
        return;
    }
    sContextManager::getInstance()->setContextCharacter(*pData, *pContext, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), true);
}

void sGame::reqJumpStageFromLobby(s32 stageNo, s32 posNo) {
    mIsReqJumpStageFromLobby = true;
    mGuardData.mReqStageNo = stageNo;
    mGuardData.mReqStartPosNo = posNo;
    static_cast<sGUIExt*>(sGUI::getInstance())->setLoadingAreaNo(stageNo, posNo, false);
}

void sGame::reqJumpStageFromStage(s32 stageNo, s32 posNo) {
    if (sArea::getInstance()->mpArea[2] == nullptr) {
        return;
    }
    static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(stageNo, static_cast<u32>(posNo), 0u, false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setLoadingAreaNo(stageNo, posNo, true);
}

void sGame::startFortDefense(u32 cycleContentsScheduleId, u32 StartPos) {
    cCycleQuestSubCategoryManager* pMgr = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->getSubCategoryMgr(nQuest::SCHEDULE_ID(cycleContentsScheduleId));
    if (pMgr == nullptr) {
        [this, cycleContentsScheduleId]() {
            requestNextStage(static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->getMainStageNo(nQuest::SCHEDULE_ID(cycleContentsScheduleId)), 0);
            setIsReqJumpStageFromLobby(true);
            static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->reqPlayStart();
        }();
    } else {
        static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->setJumpStartPos(StartPos);
        switch (pMgr->getSubCategoryType()) {
        case nQuest::CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_NEST:
            static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->reqPlayStartDemo();
            break;
        case nQuest::CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_NORMAL:
            static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->reqPlayStartDemoAfterJump();
            break;
        case nQuest::CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_BORD:
            static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->reqPlayStartDemoAfterJump();
            break;
        case nQuest::CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_SHRINE:
            static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->reqPlayStartDemoAfterJump();
            break;
        default:
            break;
        }
    }
}

__attribute__((weak)) void sGame::startRaidBoss(u32 cycleContentsScheduleId, u32 StartPos) {
    DDON_STUB("sGame::startRaidBoss")
    /* stub */
}

void sGame::startEndContents(u32 questId) {
    static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->setPlayStartQuestId(nQuest::QUEST_ID(questId));
    static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->reqPlayStartDemoAfterJump();
}

__attribute__((weak)) void sGame::setContextStage() {
    DDON_STUB("sGame::setContextStage")
    /* stub */
}

void sGame::dispLimitJobPointLog(u32 jp, MT_CTSTR pawn_name) {
    if (jp >= mLimitJobPoint) {
        if (pawn_name != nullptr) {
            sChat::getInstance()->addMessage(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 0xe4),
                sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, pawn_name, nullptr,
                0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        } else {
            sChat::getInstance()->addMessage(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 0xe2),
                sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr,
                0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        }
    } else if (jp >= mLimitJobPoint * 85 / 100) {
        MtStringEx<32> point;
        point.format("%d", jp);
        MtStringEx<32> limit;
        limit.format("%d", mLimitJobPoint);
        if (pawn_name != nullptr) {
            sChat::getInstance()->addMessage(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 0xe3),
                sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, pawn_name, point,
                0, 0, 0, 0, nullptr, nullptr, limit, 0);
        } else {
            sChat::getInstance()->addMessage(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 0xe1),
                sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, point, limit,
                0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        }
    }
}

u8 sGame::getReviveStock() {
    return cContextInterface::getReviveStock(sContextManager::getInstance()->getContextMyPlayer());
}

void sGame::setReviveStock(u8 stock) {
    cContextInterface::setReviveStock(sContextManager::getInstance()->getContextMyPlayer(), stock);
    mCharData.mCharData.mReviveStock = stock;
}

void sGame::sendContextFreeMarker() {
    if (mpNetRpc == nullptr) {
        return;
    }
    mpNetRpc->sendNetGame(nNetMsgData::nGame::NET_MSG_ID_GAME_FREEMARKER, nNetMsg::MSG_PRIO_MAX, nNetMsg::MSG_ADR_ALL, 0u);
}

f32 sGame::getBaseParam(u32 index) const {
    if (mpBaseParam != nullptr) {
        cAdjustParam* pPar = mpBaseParam->getData(index);
        if (pPar != nullptr) {
            return pPar->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

const cAbilityData* sGame::getAbilityData(nAbility::ABILITY_ID id) const {
    if (mpAblityList != nullptr) {
        return mpAblityList->getData(static_cast<s32>(id));
    } else {
        return nullptr;
    }
}

cPlayerExpTable* sGame::getPlayerExpTable(u32 level) const {
    if (mpExpTable != nullptr) {
        return mpExpTable->getData(level);
    } else {
        return nullptr;
    }
}

u32 sGame::getPlayerLvMax() const {
    if (mpExpTable != nullptr) {
        return mpExpTable->getDataNum();
    } else {
        return 0;
    }
}

bool sGame::isMySelfPartyMemberIndex(s32 memberIndex) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getSessionManager()->isSessionOnline(0)) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isGameSessionMySelf(memberIndex);
    } else {
        return memberIndex == 0;
    }
}

bool sGame::isMySelfCharacterId(u32 characterId) {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId == characterId;
}

bool sGame::isPawn(s32 memberIndex) {
    u32 v0_0;
    MtObject* * v0_1;
    int i0_2;
    if (memberIndex > -1) {
        v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.mLength;
        if (static_cast<int>(v0_0) <= 0) {
            return false;
        } else {
            v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.mpArray;
            i0_2 = 0;
        }
    } else {
        return false;
    }
    for (;;) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 116)) == static_cast<unsigned char>(memberIndex)) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[i0_2]) + 120)) <= 3) {
                    return static_cast<bool>((12ul >> static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[i0_2]) + 120)) & 15)) & 1ul);
                }
            }
            return false;
        } else {
            if ((i0_2 + 1) < static_cast<int>(v0_0)) {
                i0_2 = i0_2 + 1;
            } else {
                break;
            }
        }
    }
    return false;
}

s32 sGame::getSelfMemberIndex() {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getSessionManager()->isSessionOnline(0)) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getSelfIndex(0) > -1) {
            return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getSelfIndex(0);
        }
    }
    return 0;
}

s32 sGame::getMemberNum(bool isBeforeJoinMember) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getSessionManager()->isSessionOnline(0)) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(isBeforeJoinMember);
    } else {
        return 1;
    }
}

s32 sGame::getPlayerMemberNum(bool isBeforeJoinMember) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getSessionManager()->isSessionOnline(0)) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(isBeforeJoinMember);
    } else {
        return 1;
    }
}

void sGame::callbackEntryLobby(u32 characterId, u32 pawnId) {
    sContextManager::getInstance()->entryContextPlayer(characterId, pawnId);
}

void sGame::callbackLeaveLobby(u32 characterId, u32 pawnId) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId == characterId) {
        if (pawnId == 0) {
            sContextManager::getInstance()->removeAllContextPlayer();
        } else {
            sContextManager::getInstance()->removeContextPlayer(characterId, pawnId);
        }
    } else {
        sContextManager::getInstance()->removeContextPlayer(characterId, pawnId);
    }
}

__attribute__((weak)) void sGame::callbackEntryParty(s32 memberIndex) {
    DDON_STUB("sGame::callbackEntryParty")
    /* stub */
}

__attribute__((weak)) void sGame::callbackLeaveParty(s32 memberIndex) {
    DDON_STUB("sGame::callbackLeaveParty")
    /* stub */
}

void sGame::leavePawn(u32 pawnMemIndex) {
    if (sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(static_cast<s32>(pawnMemIndex)) == nullptr) {
        return;
    }
    sAIPawnTalkMgr::getInstance()->releasePawnTalkInfo(static_cast<s32>(pawnMemIndex));
    sContextManager::getInstance()->removeContextPartyPlayer(static_cast<s32>(pawnMemIndex), true);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->removeUserListPartyMemberIndex(pawnMemIndex);
}

s32 sGame::getPlayerMemberIndex(uHuman* pPl) {
    if (pPl != nullptr) {
        return cContextInterface::getMemberIndex(static_cast<const cContextInstHm*>(pPl->getContextInst()));
    } else {
        return -1;
    }
}

void sGame::createPlayerInstance() {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        createPlayerInstance_Lobby();
    } else {
        createPlayerInstance_Party();
    }
}

void sGame::createPlayerInstance_Lobby() {
    s32 memberNum = 0;
    for (u32 i = 0; i < 100; i++) {
        cContextInstHm* pInst = sContextManager::getInstance()->getContextPlayerIndex(i, true);
        if (pInst != nullptr) {
            memberNum++;
        }
    }
    for (u32 i = 0; i < 100; i++) {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextPlayerIndex(i, true);
        if (pContext == nullptr || !pContext->isSync(false)) {
            continue;
        }
        bool isExistInstance = sControlManager::getInstance()->getUnit(pContext) != nullptr;
        if (cContextInterface::getStageNo(pContext, nullptr) != mStageNo) {
            if (isExistInstance) {
                u32 uniqId = cContextInterface::getUniqueId(pContext, nullptr);
                sControlManager::getInstance()->releaseUnit(sControlManager::getInstance()->getUnitFromUniqueId(uniqId));
            }
        } else {
            if (!isExistInstance) {
                u32 setType = 0;
                if (cContextInterface::getHumanType(pContext) == 1) {
                    setType = 8;
                }
                sControlManager::getInstance()->createControl(setType, 0, cContextInterface::getUniqueId(pContext, nullptr), 0, pContext);
            }
        }
    }
    uControl* pPawnCtrl[8];
    uControl* pPtPawnCtrl[8];
    memset(pPawnCtrl, 0, sizeof(pPawnCtrl));
    memset(pPtPawnCtrl, 0, sizeof(pPtPawnCtrl));
    for (u32 i = 0; i < sControlManager::getInstance()->getUnitNum(); i++) {
        uControl* pCtrl = sControlManager::getInstance()->getUnitDirect(i);
        if (pCtrl != nullptr && pCtrl->isPawn()) {
            for (u32 j = 0; j < 8; j++) {
                if (pPawnCtrl[j] == nullptr) {
                    pPawnCtrl[j] = pCtrl;
                    break;
                }
            }
        }
    }
}

void sGame::createPlayerInstance_Party() {
    for (u32 i = 0; i < 8; i++) {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pContext != nullptr && pContext->isSync(true)) {
            s32 memberIndex = cContextInterface::getMemberIndex(pContext);
            bool isExistInstance = sControlManager::getInstance()->getUnit(pContext) != nullptr;
            if (cContextInterface::getStageNo(pContext, nullptr) == mStageNo) {
                if (!isExistInstance) {
                    u32 setType = 0;
                    if (cContextInterface::getHumanType(pContext) == 1) {
                        setType = 8;
                    }
                    sControlManager::getInstance()->createControl(setType, 0, cContextInterface::getUniqueId(pContext, nullptr), 0, pContext);
                }
            } else {
                if (isExistInstance) {
                    const u32 uniqId = cContextInterface::getUniqueId(pContext, nullptr);
                    sControlManager::getInstance()->releaseUnit(sControlManager::getInstance()->getUnitFromUniqueId(uniqId));
                }
            }
        }
    }
}

uHuman* sGame::createPlayerUnit(uControl* pCtrl) {
    uHuman* v3_3;
    uHuman* v5_0;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        v3_3 = createPlayerUnit_Lobby(pCtrl);
    } else {
        if (pCtrl == nullptr) {
            v5_0 = nullptr;
            return v5_0;
        } else {
            cContextInstance* v1_8 = pCtrl->getContextInst();
            if (v1_8 == nullptr) {
                v5_0 = nullptr;
                return v5_0;
            }
            uDDOModel* v2_2 = sSetManager::getInstance()->createCharacterInstance(pCtrl);
            if (v2_2 == nullptr) {
                v5_0 = nullptr;
                return v5_0;
            }
            u32 t0 = cContextInterface::getRawCharacterId(static_cast<const cContextInstHm*>(v1_8));
            v2_2->setMaster(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId == t0);
            v3_3 = static_cast<uHuman*>(v2_2);
        }
    }
    if (v3_3 == nullptr) {
        v5_0 = nullptr;
        return v5_0;
    } else {
        if (v3_3->isMaster()) {
            if (v3_3->uDDOModel::mIsPlayer) {
                sPlayerManager::getInstance()->registerMyPlayer(static_cast<uPlayer*>(v3_3));
            }
        }
    }
    v5_0 = v3_3;
    return v5_0;
}

uHuman* sGame::createPlayerUnit_Lobby(uControl* pCtrl) {
    if (pCtrl == nullptr) {
        return nullptr;
    }
    cContextInstHm* pContext = static_cast<cContextInstHm*>(pCtrl->getContextInst());
    if (pContext == nullptr) {
        return nullptr;
    }
    uHuman* pPl = static_cast<uHuman*>(sSetManager::getInstance()->createCharacterInstance(pCtrl));
    if (pPl == nullptr) {
        return nullptr;
    }
    s32 characterId = cContextInterface::getPlCharacterId(pContext);
    bool isMaster = isMySelfCharacterId(characterId);
    if (pCtrl->isPawn()) {
        const cContextInstHm* pOwner = sContextManager::getInstance()->getContextPartyPlayer(pCtrl->getContextInterface().getPawnOwnerCharacterId(), 0);
        if (pOwner != nullptr) {
            uControl* pOwnerCtrl = sControlManager::getInstance()->getUnit(pOwner);
            if (pOwnerCtrl != nullptr && pOwnerCtrl->isMaster()) {
                isMaster = true;
            }
        }
    }
    pPl->setMaster(isMaster);
    MtVector3 pos = pCtrl->getContextInterface().getNetPos();
    MtVector3 dir(0.0f, 0.0f, 0.0f);
    dir.y = pCtrl->getContextInterface().getNetDir();
    initPlayerUnit(pPl, pContext, pos, dir);
    pPl->setTransparency(1.0f);
    return pPl;
}

void sGame::initPlayerUnit(uHuman* pPl, const cContextInstHm* pContext, MtVector3& Pos, MtVector3& Angle) {
    if (pPl == nullptr) {
        return;
    }
    pPl->mPos.x = Pos.x;
    pPl->mPos.y = Pos.y;
    pPl->mPos.z = Pos.z;
    pPl->mPos.pad_ = 0.0f;
    pPl->setAngle(Angle);
    pPl->setFinalAngleY(Angle.y, -1.0f);
    pPl->updateLocalMatrix();
    pPl->updateWorldMatrix();
    if (pContext == nullptr) {
        return;
    }
    pPl->mSex = cContextInterface::getSex(pContext);
}

void sGame::clearChargeCourse() {
    if (mPacketGPCourseInfo.m_CourseInfo.mLength != 0) {
        u32 v0_0 = mPacketGPCourseInfo.m_CourseInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mPacketGPCourseInfo.m_CourseInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mPacketGPCourseInfo.m_CourseInfo.mpArray[i0_3];
                v1_0 = mPacketGPCourseInfo.m_CourseInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPacketGPCourseInfo.m_CourseInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPacketGPCourseInfo.m_CourseInfo.mpArray));
    }
    mPacketGPCourseInfo.m_CourseInfo.mpArray = nullptr;
    mPacketGPCourseInfo.m_CourseInfo.mBufsiz = 0;
    mPacketGPCourseInfo.m_CourseInfo.mLength = 0;
    if (mPacketGPCourseInfo.m_Effects.mLength != 0) {
        u32 v3_0 = mPacketGPCourseInfo.m_Effects.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mPacketGPCourseInfo.m_Effects.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mPacketGPCourseInfo.m_Effects.mpArray[i3_3];
                v4_0 = mPacketGPCourseInfo.m_Effects.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPacketGPCourseInfo.m_Effects.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPacketGPCourseInfo.m_Effects.mpArray));
    }
    mPacketGPCourseInfo.m_Effects.mpArray = nullptr;
    mPacketGPCourseInfo.m_Effects.mBufsiz = 0;
    mPacketGPCourseInfo.m_Effects.mLength = 0;
}

void sGame::initChargeCourse() {
    const GPCourseInfoVec& courseInfo = mPacketGPCourseInfo.CourseInfo();
    const GPCourseEffectParamVec& effects = mPacketGPCourseInfo.Effects();
    u32 version = mPacketGPCourseInfo.Version();
    mChargeCourseParam.deleteAll(true);
    for (u32 i = 0; i < courseInfo.length(); i++) {
        chargeCourseParam* pParam = new chargeCourseParam();
        CGPCourseInfo* p_info = courseInfo[i];
        if (pParam) {
            pParam->mCourseId = p_info->m_unCourseID;
            pParam->mPrioGroup = p_info->m_ucPrioGroup;
            pParam->mPrioSameTime = p_info->m_ucPrioSameTime;
            pParam->mAnnounce = ANNOUNCE_NONE;
            pParam->mAnnounceType = static_cast<ANNOUNCE_TYPE>(p_info->m_ucAnnounceType);
            mChargeCourseParam.add(pParam);
        }
    }
    mChargeCourseVersion = version;
    mChargeEffectUID.setUIDNum(getChargeEffectUIDNum());
    sContextManager::getInstance()->initChargeInfoAllContext();
}

void cChargeEffectUID::setUIDNum(u32 num) {
    clearRefChargeEffect();
    mpRefChargeEffectUID = static_cast<u8*>(getAllocator()->memAlloc(num, 16));
    if (mpRefChargeEffectUID == nullptr) {
        return;
    }
    mNum = num;
    for (u32 i = 0; i < getUIDNum(); i++) {
        setRefChargeEffectUID(0, i);
    }
}

sGame::chargeCourseParam* sGame::getChargeCourse(u32 courseId) {
    if (mChargeCourseParam.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mChargeCourseParam.getBuffer()[static_cast<int>(i)]) + 8)) == courseId) {
                return static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(i)]);
            }
            i += 1u;
        } while (i < mChargeCourseParam.mLength);
    }
    return nullptr;
}

sGame::chargeCourseParam* sGame::getChargeCourseIndex(u32 index) {
    if (index < mChargeCourseParam.mLength) {
        return static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(index)]);
    } else {
        return nullptr;
    }
}

u64 sGame::getChargeCourseEndTime(u32 courseId) {
    if (mChargeCourseParam.mLength != 0) {
        unsigned int i1 = 0;
        do {
            chargeCourseParam* pParam = static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(i1)]);
            if (pParam->mCourseId == courseId) {
                if (pParam != nullptr) {
                    return pParam->mEndTime;
                } else {
                    return 0;
                }
            }
            i1 += 1u;
        } while (i1 < mChargeCourseParam.mLength);
    }
    return 0;
}

bool sGame::isChargeCourseEnable(u32 courseId) {
    if (mChargeCourseParam.mLength != 0) {
        unsigned int i0 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mChargeCourseParam.getBuffer()[static_cast<int>(i0)]) + 8)) == courseId) {
                if (mChargeCourseParam.getBuffer()[static_cast<int>(i0)] != nullptr) {
                    return (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mChargeCourseParam.getBuffer()[static_cast<int>(i0)]) + 12)) != 0;
                } else {
                    return false;
                }
            }
            i0 += 1u;
        } while (i0 < mChargeCourseParam.mLength);
    }
    return false;
}

bool sGame::isChargeCourseEnableIndex(u32 index) {
    if (index < mChargeCourseParam.mLength) {
        if (mChargeCourseParam.getBuffer()[static_cast<int>(index)] != nullptr) {
            return static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(index)])->mIsEnable;
        }
    }
    return false;
}

__attribute__((weak)) void sGame::setChargeCourse(u32 courseId, bool flag, u64 endTime, bool isAnnounce, bool isExtend, u32 characterId) {
    DDON_STUB("sGame::setChargeCourse")
    /* stub */
}

sGame::ANNOUNCE_TIME sGame::checkChargeAnnounceTime(u64 endTime) {
    MtTime currentTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime();
    if (currentTime.getTime() >= static_cast<t64>(endTime)) {
        return ANNOUNCE_NONE;
    }
    t64 left = static_cast<t64>(endTime) - currentTime.getTime();
    if (left <= 3600) {
        return ANNOUNCE_LAST_1H;
    }
    if (left <= 86400) {
        return ANNOUNCE_LAST_24H;
    }
    return ANNOUNCE_NONE;
}

void sGame::setChargeEffectFromCourse(u32 courseId, bool flag, u32 characterId) {
    const MtTypedArray<CDataGPCourseInfo>& courseInfoList = mPacketGPCourseInfo.m_CourseInfo;
    for (u32 i = 0; i < courseInfoList.size(); i++) {
        if (courseInfoList[i]->m_unCourseID == courseId) {
            const MtTypedArray<CDataCommonU32>& effectList = courseInfoList[i]->m_EffectUIDList;
            for (u32 j = 0; j < effectList.size(); j++) {
                u32 EffectID = effectList[j]->m_unvalue;
                if (isMySelfCharacterId(characterId)) {
                    setChargeEffectUID(EffectID, flag);
                }
                setChargeEffectFlagContext(characterId, EffectID, flag);
            }
            break;
        }
    }
}

const GPCourseInfoVec& sGame::getGPCourseInfoVec() const {
    return mPacketGPCourseInfo.m_CourseInfo;
}

void sGame::setChargeEffectFlagContext(u32 charId, u32 chargeUID, bool flag) {
    cContextInstHm* v1_10;
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId == charId) {
        v1_10 = sContextManager::getInstance()->getContextMyPlayer();
    } else {
        for (unsigned int i0_3 = 0;;) {
            cContextInstHm* t0 = sContextManager::getInstance()->getContextPartyPlayerIndex(i0_3, true);
            if (cContextInterface::getHumanType(t0) == 0) {
                if (charId == cContextInterface::getPlCharacterId(t0)) {
                    v1_10 = t0;
                    break;
                }
            }
            if ((i0_3 + 1u) <= 7u) {
                i0_3 += 1u;
            } else {
                return;
            }
        }
    }
    if (v1_10 != nullptr) {
        cContextInterface::getContextPlayerInfo(v1_10)->setChargeEffectUID(chargeUID, flag);
        for (unsigned int i2_3 = 0; i2_3 != 8; i2_3 += 1u) {
            cContextInstHm* t1 = sContextManager::getInstance()->getContextPartyPlayerIndex(i2_3, true);
            if (cContextInterface::isPawn(t1)) {
                u32 t2 = cContextInterface::getPawnOwnerCharacterId(t1);
                if (t2 == cContextInterface::getPlCharacterId(v1_10)) {
                    cContextPlayerInfo* t3 = cContextInterface::getContextPlayerInfo(t1);
                    if (t3 != nullptr) {
                        t3->setChargeEffectUID(chargeUID, flag);
                    }
                }
            }
        }
    }
}

void sGame::setChargeCourseEndRserve() {
    for (u32 i = 0; i < getChargeCourseNum(); i++) {
        chargeCourseParam* pParam = getChargeCourseIndex(i);
        if (pParam != nullptr && pParam->mIsEnable) {
            pParam->mEndReserve = true;
        }
    }
}

void sGame::setChargeCourseEnd() {
    if (getChargeCourseNum() != 0) {
        u32 v0_0 = getChargeCourseNum();
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mChargeCourseParam.getBuffer()[static_cast<int>(i0_3)] == nullptr) {
                v1_0 = v0_0;
            } else {
                if (!static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(i0_3)])->mIsEnable) {
                    v1_0 = v0_0;
                } else {
                    if (!static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(i0_3)])->mEndReserve) {
                        v1_0 = v0_0;
                    } else {
                        setChargeCourse(static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(i0_3)])->mCourseId, false, 0ul, true, false, 0u);
                        v1_0 = getChargeCourseNum();
                    }
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

const GPCourseEffectParamVec& sGame::getGPCourseEffectParamVec() const {
    return mPacketGPCourseInfo.m_Effects;
}

void cChargeEffectUID::setChargeEffectUID(u32 chargeUID, bool flag) {
    if (mpRefChargeEffectUID != nullptr) {
        s32 idx = sGame::getInstance()->getChargeEffectUIDIdx(chargeUID);
        if (idx >= 0) {
            if (flag) {
                u8 value = getRefChargeEffectUID(idx);
                value++;
                setRefChargeEffectUID(value, idx);
            } else {
                u8 value = getRefChargeEffectUID(idx);
                if (value != 0) {
                    value--;
                    setRefChargeEffectUID(value, idx);
                }
            }
        }
    }
}

bool sGame::isChargeEffect(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.isChargeEffect(static_cast<s32>(chargeId));
}

bool cChargeEffectUID::isChargeEffect(s32 chargeId) const {
    if (mpRefChargeEffectUID == nullptr) {
        return false;
    }
    const nGpCourse::E_GP_COURSE_EFFECT id = static_cast<nGpCourse::E_GP_COURSE_EFFECT>(chargeId);
    const u32 attr = sGame::getInstance()->getChargeEffectAttr(id);
    if ((attr & sGame::CH_EFT_ATTR_IGNORE_GM) != 0) {
        if (sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
            return false;
        }
    }
    if ((attr & sGame::CH_EFT_ATTR_IGNORE_EXM) != 0) {
        if (sQuestManagerExt::getInstance()->isEndContentsPlayNow()) {
            return false;
        }
    }
    s32 index = sGame::getInstance()->getChargeEffectIdx(id, 0);
    while (index >= 0) {
        if (isChargeEffectIndex(index)) {
            return true;
        }
        index = sGame::getInstance()->getChargeEffectIdx(id, index + 1);
    }
    return false;
}

bool sGame::isChargeEffectAttr(nGpCourse::E_GP_COURSE_EFFECT chargeId, u32 attr) const {
    if ((sGame::mChargeEffectParam[chargeId].mAttr & 0x4000000u) != 0) {
        if (sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
            return false;
        }
    }
    if ((sGame::mChargeEffectParam[chargeId].mAttr & 0x8000000u) != 0) {
        if (sQuestManagerExt::getInstance()->isEndContentsPlayNow()) {
            return false;
        }
    }
    return (attr & sGame::mChargeEffectParam[chargeId].mAttr) != 0;
}

u32 sGame::getChargeEffectParam0(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.getChargeEffectParam0(chargeId);
}

u32 cChargeEffectUID::getChargeEffectParam0(s32 chargeId) const {
    if (mpRefChargeEffectUID == nullptr) {
        return 0;
    }
    const nGpCourse::E_GP_COURSE_EFFECT id = static_cast<nGpCourse::E_GP_COURSE_EFFECT>(chargeId);
    const MtTypedArray<CDataGPCourseEffectParam>& effects = sGame::getInstance()->mPacketGPCourseInfo.m_Effects;
    s32 index = sGame::getInstance()->getChargeEffectIdx(id, 0);
    u32 param = 0;
    while (index >= 0) {
        if (isChargeEffectIndex(index)) {
            if (param < effects[index]->m_unParam0) {
                param = effects[index]->m_unParam0;
            }
        }
        index = sGame::getInstance()->getChargeEffectIdx(id, index + 1);
    }
    return param;
}

u32 cChargeEffectUID::getChargeEffectParam1(s32 chargeId) const {
    if (mpRefChargeEffectUID == nullptr) {
        return 0;
    }
    const nGpCourse::E_GP_COURSE_EFFECT id = static_cast<nGpCourse::E_GP_COURSE_EFFECT>(chargeId);
    const MtTypedArray<CDataGPCourseEffectParam>& effects = sGame::getInstance()->mPacketGPCourseInfo.m_Effects;
    s32 index = sGame::getInstance()->getChargeEffectIdx(id, 0);
    u32 param = 0;
    while (index >= 0) {
        if (isChargeEffectIndex(index)) {
            if (param < effects[index]->m_unParam1) {
                param = effects[index]->m_unParam1;
            }
        }
        index = sGame::getInstance()->getChargeEffectIdx(id, index + 1);
    }
    return param;
}

const CGPCourseInfo* sGame::getChargeInfo(u32 CourseId) {
    if (mPacketGPCourseInfo.m_CourseInfo.mLength != 0) {
        u32 idx = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mPacketGPCourseInfo.m_CourseInfo.mpArray[idx]) + 8)) == CourseId) {
                return static_cast<const CGPCourseInfo*>(mPacketGPCourseInfo.m_CourseInfo.mpArray[idx]);
            }
            idx += 1u;
        } while (idx < mPacketGPCourseInfo.m_CourseInfo.mLength);
    }
    return nullptr;
}

void cChargeEffectUID::resetChargeCount() {
    for (u32 i = 0; i < getUIDNum(); i++) {
        setRefChargeEffectUID(0, i);
    }
}

const CGPCourseEffectParam* sGame::getChargeEffectUID(u32 chargeUID) const {
    if (mPacketGPCourseInfo.m_Effects.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mPacketGPCourseInfo.m_Effects.mpArray[i]) + 8)) == chargeUID) {
                return static_cast<const CGPCourseEffectParam*>(mPacketGPCourseInfo.m_Effects.mpArray[i]);
            }
            i += 1u;
        } while (i < mPacketGPCourseInfo.m_Effects.mLength);
    }
    return nullptr;
}

bool sGame::isChargeAnnounce(nGpCourse::E_GP_COURSE_ANNOUNCE_TYPE type, bool isParty) {
    if (type != nGpCourse::GP_COURSE_ANNOUNCE_TYPE_ENABLE) {
        if ((type == nGpCourse::GP_COURSE_ANNOUNCE_TYPE_ENABLE_LOGIN) && !isParty) {
            return mIsLobbyIn;
        }
        return false;
    } else {
        return true;
    }
}

void sGame::reqGameTime(u32 msec) {
}

void sGame::setGameTimePause(bool b) {
    mGameTime.setGameTimePause(b);
}

u32 sGame::getGameTime() const {
    return static_cast<const cGameTime&>(mGameTime).getGameTimeMSec();
}

u32 sGame::getGameHour() const {
    return ((mGameTime.getGameTimeMSec() / 1000u) % 0x15180u) / 3600u;
}

u32 sGame::getGameMinute() const {
    u32 t0 = mGameTime.getGameTimeMSec();
    return (((((t0 / 1000u) % 0x15180u) / 3600u) * 0xFFFFF1F0u) + ((t0 / 1000u) % 0x15180u)) / 60u;
}

void sGame::reqWeatherID(u32 id) {
}

u32 sGame::getWeatherID() const {
    return static_cast<const cGameWeather&>(mGameWeather).getWeatherID();
}

s32 sGame::getMoonAge() const {
    return static_cast<const cGameMoonAge&>(mGameMoonAge).getMoonAge();
}

void sGame::reqMoonAge(s32 age) {
}

void sGame::fadeOut(f32 frame, u32 type) {
    if (mpFade) {
        mpFade->kill();
        mpFade = nullptr;
    }
    u32 fade_type = (type == 1) ? uFade::TYPE_WHITE_OUT : uFade::TYPE_FADE_OUT;
    mpFade = new (16u) uFade(fade_type, frame);
    sUnit::getInstance()->addBottom(LINE_24, mpFade, u64(0));
}

void sGame::fadeIn(f32 frame, u32 type) {
    if (mpFade) {
        mpFade->kill();
        mpFade = nullptr;
    }
    u32 fade_type = (type == 1) ? uFade::TYPE_WHITE_IN : uFade::TYPE_FADE_IN;
    mpFade = new (16u) uFade(fade_type, frame);
    sUnit::getInstance()->addBottom(LINE_24, mpFade, u64(0));
}

bool sGame::isFadeOut() {
    if (mpFade != nullptr) {
        if (mpFade->isEnd() && mpFade->isFadeOut()) {
            return true;
        }
    }
    return false;
}

void sGame::eraseFade() {
    if (mpFade == nullptr) {
        return;
    }
    mpFade->kill();
    mpFade = nullptr;
}

bool sGame::isFadeBlack() {
    if (mpFade != nullptr) {
        if (mpFade->isEnd() && mpFade->isFadeOut()) {
            return true;
        }
    }
    return false;
}

bool sGame::isFadeIn() {
    if (mpFade != nullptr) {
        return mpFade->isFadeIn();
    } else {
        return false;
    }
}

bool sGame::isFadeOutBusy() {
    if (mpFade != nullptr) {
        return mpFade->isFadeOut();
    } else {
        return false;
    }
}

bool sGame::isFadeTypeBlack() {
    if (mpFade != nullptr) {
        return (mpFade->mFadeType & -3) != 1;
    } else {
        return true;
    }
}

void sGame::sendPawnOrder() {
    if (mpNetRpc != nullptr) {
        s32 v0_9;
        if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->getSessionManager()->isSessionOnline(0)) {
            v0_9 = 0;
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getSelfIndex(0) <= -1) {
                v0_9 = 0;
            } else {
                v0_9 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getSelfIndex(0);
            }
        }
        if (mIsParty[v0_9]) {
            mpNetRpc->sendNetGame(nNetMsgData::nGame::NET_MSG_ID_GAME_PAWN_ORDER, nNetMsg::MSG_PRIO_MAX, nNetMsg::MSG_ADR_OTHER, 0u);
            return;
        }
    }
}

u32 sGame::getPartnerPawnPersonality() const {
    cContextInstHm* pContext = sContextManager::getInstance()->getMyPawnContext(mPartnerPawnId, 0u);
    if (pContext != nullptr) {
        return cContextInterface::getPawnPersonality(pContext);
    } else {
        return mPartnerPawnPersonality;
    }
}

void sGame::setPartnerPawnPersonality(u32 personality) {
    mPartnerPawnPersonality = personality;
}

void sGame::setContextPawn(const cCharacterData::stPawnData& src, cContextInstHm& dst, u8 pawnType, u32 ownerId, u32 pawnId, bool resetFlag) {
    if (resetFlag) {
        dst.reset();
    }
    
    cContextInterface::setHumanType(&dst, 1);
    cContextInterface::setPawnType(&dst, pawnType);
    cContextInterface::setCharacterId(&dst, ownerId);
    cContextInterface::setPawnId(&dst, pawnId);
    
    cContextInterface::setName(&dst, src.getName());
    cContextInterface::setSex(&dst, src.mCharacterEdit.mSex);
    cContextInterface::setVoice(&dst, src.mCharacterEdit.mVoice);
    cContextInterface::setVoicePitch(&dst, src.mCharacterEdit.mVoicePitch);
    
    cContextInterface::setJob(&dst, src.mCurrentJob);
    cContextInterface::setLv(&dst, nullptr, src.mLv);
    cContextInterface::setEquipFromCharData(&dst, src.mEquipData);
    
    rCharacterEdit* p_chr_edit = cContextInterface::getCharacterEdit(&dst);
    if (p_chr_edit != nullptr) {
        cEditParam* p_edt = p_chr_edit->mpEditParam;
        if (p_edt != nullptr) {
            p_edt->copyFromCharacterData(&src.mCharacterEdit);
            p_edt->isEditValid();
        }
    }
    
    for (u32 i = 0; i < 10; i++) {
        cContextInterface::setPawnAutoMotion(&dst, i, src.mAutoMotion[i]);
    }
    
    cContextPlayerInfo* p_pl_info = cContextInterface::getContextPlayerInfo(&dst);
    for (u32 i = nHuman::JOB_ID_TOP; i < nHuman::JOB_ID_END; i++) {
        p_pl_info->setJobInfo(i, src.mJobInfo[nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(i))]);
    }
    
    p_pl_info->resetCustomSkillPallet();
    p_pl_info->resetCustomSkillLv();
    p_pl_info->resetNormalSkillLv();
    p_pl_info->resetAbility();
    
    for (u32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
        p_pl_info->setCustomSkillPalletL(src.mCustomSkillPalletL[i], static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT);
    }
    for (u32 i = 0; i < nHuman::CUSTOM_SKILL_PALLET_NUM; i++) {
        p_pl_info->setCustomSkillPalletR(src.mCustomSkillPalletR[i], static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT);
    }
    
    for (u32 i = 0; i < nHuman::JOB_ID_NUM; i++) {
        const cCharacterData::stPawnData::cSkillLvCustom& custom_list = src.mCustomSkillLv[i];
        nHuman::JOB_ENUM src_job = static_cast<nHuman::JOB_ENUM>(i + nHuman::JOB_ID_TOP);
        for (u32 j = 0; j < nHuman::CUSTOM_SKILL_ID_NUM; j++) {
            nHuman::HM_SKILL_LV src_lv = custom_list[j];
            nHuman::CUSTOM_SKILL_ENUM skill_id = static_cast<nHuman::CUSTOM_SKILL_ENUM>(j + nHuman::CUSTOM_SKILL_ID_TOP);
            p_pl_info->setCustomSkillLvJob(src_job, skill_id, src_lv);
        }
    }
    
    for (u32 i = 0; i < nHuman::JOB_ID_NUM; i++) {
        const cCharacterData::stPawnData::cSkillLvNormal& normal_list = src.mNormalSkillLv[i];
        nHuman::JOB_ENUM src_job = static_cast<nHuman::JOB_ENUM>(i + nHuman::JOB_ID_TOP);
        for (u32 j = 0; j < nHuman::GROW_NORMAL_SKILL_ID_NUM; j++) {
            nHuman::HM_SKILL_LV src_lv = normal_list[j];
            nHuman::GROW_NORMAL_SKILL_ENUM skill_id = static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(j + nHuman::GROW_NORMAL_SKILL_ID_TOP);
            p_pl_info->setNormalSkillLvJob(src_job, skill_id, src_lv);
        }
    }
    
    for (u32 i = 0; i < nAbility::ABILITY_SLOT_NUM; i++) {
        const cCharacterData::stPawnData::Ability& src_ability = src.mAbilityInfoList[i];
        p_pl_info->setAbility(src_ability.mAbilityId, src_ability.mLevel, static_cast<nAbility::ABILITY_SLOT>(i + nAbility::ABILITY_SLOT_01));
    }
    
    p_pl_info->setBaseInfo(src.mBaseInfo);
    p_pl_info->recoverAll();
    dst.onValid();
    dst.onSync();
}

void sGame::lostPawn(uDDOModel* pLostPawn) {
    if (pLostPawn == nullptr) {
        return;
    }
    if (!pLostPawn->mIsPawn) {
        return;
    }
    lostPawn(pLostPawn->getContextInst());
}

void sGame::lostPawn(cContextInstance* pLostPawn) {
    u8 t0 = cContextInterface::getPawnType(pLostPawn);
    cNetGameServer* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    u32 t2 = cContextInterface::getPawnId(pLostPawn);
    if (t0 == 1) {
        t1->pawnLost(t2);
        sQuestManagerExt::getInstance()->notifyLostMainPawn();
        s32 memberIndex = cContextInterface::getMemberIndex(pLostPawn);
        if (cContextInterface::isPawnOwner(pLostPawn)) {
            if (!cContextInterface::getPawnTalkSituationFlag(pLostPawn, 12u)) {
                cContextInterface::setPawnTalkSituationFlag(pLostPawn, 12u, true);
                s32 t3 = cContextInterface::getMemberIndex(pLostPawn);
                sAIPawnTalkMgr::getInstance()->reqPawnTalk(t3, 25u);
                if (sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(memberIndex) != nullptr) {
                    sAIPawnTalkMgr::getInstance()->releasePawnTalkInfo(memberIndex);
                    sContextManager::getInstance()->removeContextPartyPlayer(memberIndex, true);
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->removeUserListPartyMemberIndex(static_cast<u32>(memberIndex));
                }
            } else {
                if (sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(memberIndex) != nullptr) {
                    sAIPawnTalkMgr::getInstance()->releasePawnTalkInfo(memberIndex);
                    sContextManager::getInstance()->removeContextPartyPlayer(memberIndex, true);
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->removeUserListPartyMemberIndex(static_cast<u32>(memberIndex));
                }
            }
        } else {
            if (sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(memberIndex) != nullptr) {
                sAIPawnTalkMgr::getInstance()->releasePawnTalkInfo(memberIndex);
                sContextManager::getInstance()->removeContextPartyPlayer(memberIndex, true);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->removeUserListPartyMemberIndex(static_cast<u32>(memberIndex));
            }
        }
    } else {
        t1->rentalPawnLost(t2);
        s32 memberIndex = cContextInterface::getMemberIndex(pLostPawn);
        if (cContextInterface::isPawnOwner(pLostPawn)) {
            if (!cContextInterface::getPawnTalkSituationFlag(pLostPawn, 12u)) {
                cContextInterface::setPawnTalkSituationFlag(pLostPawn, 12u, true);
                s32 t3 = cContextInterface::getMemberIndex(pLostPawn);
                sAIPawnTalkMgr::getInstance()->reqPawnTalk(t3, 25u);
                if (sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(memberIndex) != nullptr) {
                    sAIPawnTalkMgr::getInstance()->releasePawnTalkInfo(memberIndex);
                    sContextManager::getInstance()->removeContextPartyPlayer(memberIndex, true);
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->removeUserListPartyMemberIndex(static_cast<u32>(memberIndex));
                }
            } else {
                if (sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(memberIndex) != nullptr) {
                    sAIPawnTalkMgr::getInstance()->releasePawnTalkInfo(memberIndex);
                    sContextManager::getInstance()->removeContextPartyPlayer(memberIndex, true);
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->removeUserListPartyMemberIndex(static_cast<u32>(memberIndex));
                }
            }
        } else {
            if (sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(memberIndex) != nullptr) {
                sAIPawnTalkMgr::getInstance()->releasePawnTalkInfo(memberIndex);
                sContextManager::getInstance()->removeContextPartyPlayer(memberIndex, true);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->removeUserListPartyMemberIndex(static_cast<u32>(memberIndex));
            }
        }
    }
}

void sGame::reqPawnTalkLost(uDDOModel* pLostPawn) {
    if (pLostPawn == nullptr) {
        return;
    }
    if (!pLostPawn->mIsPawn) {
        return;
    }
    cContextInstance* t0 = pLostPawn->getContextInst();
    if (!cContextInterface::isPawnOwner(t0)) {
        return;
    }
    if (!cContextInterface::getPawnTalkSituationFlag(t0, 12u)) {
        cContextInterface::setPawnTalkSituationFlag(t0, 12u, true);
        s32 t1 = cContextInterface::getMemberIndex(t0);
        sAIPawnTalkMgr::getInstance()->reqPawnTalk(t1, 25u);
    }
}

void sGame::jumpCharEdit(u32 type, u32 retStage, u32 retPos, u32 slotNo) {
    mCharEditType = type;
    mpCharEditReturnArea = nullptr;
    mCharEditStageNo = retStage;
    mCharEditRetPosNo = retPos;
    mCharEditSlotNo = slotNo;
    static_cast<sAreaExt*>(sArea::getInstance())->jumpStage(160);
}

void sGame::returnCharEdit() {
    if (mpCharEditReturnArea != nullptr) {
        sArea::getInstance()->jump(*mpCharEditReturnArea);
    } else {
        static_cast<sAreaExt*>(sArea::getInstance())->jumpStage(static_cast<s32>(mCharEditStageNo), static_cast<s32>(mCharEditRetPosNo));
    }
}

void sGame::createHumanParam() {
    if (mpBaseParam == nullptr) {
        sArchiveManager* t0 = sArchiveManager::getInstance();
        ARC_TAGID t1 = rArchiveListArray::convTagId("base");
        cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_BASESTATUS_AJP"), 1u, false);
        if (t2 != nullptr) {
            if (t2->isUsage()) {
                mpBaseParam = static_cast<rAdjustParam*>(t2);
                t2->addRef();
            }
            t2->release();
        }
    }
    if (mpJobBaseParam == nullptr) {
        sArchiveManager* t3 = sArchiveManager::getInstance();
        ARC_TAGID t4 = rArchiveListArray::convTagId("base");
        cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_BASE_JOBBASE"), 1u, false);
        if (t5 != nullptr) {
            if (t5->isUsage()) {
                mpJobBaseParam = static_cast<rJobBaseParam*>(t5);
                t5->addRef();
            }
            t5->release();
        }
    }
    if (mpAblityList == nullptr) {
        sArchiveManager* t6 = sArchiveManager::getInstance();
        ARC_TAGID t7 = rArchiveListArray::convTagId("base");
        cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_ABILITYINFO_ABL"), 1u, false);
        if (t8 != nullptr) {
            if (t8->isUsage()) {
                mpAblityList = static_cast<rAbilityList*>(t8);
                t8->addRef();
            }
            t8->release();
        }
    }
    for (unsigned int i0_3 = 1; i0_3 != 11; i0_3 += 1u) {
        u32 t9 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(i0_3));
        if (mpJobLevelUpTbl2.elems[(t9 <= 9u) ? t9 : 0u] == nullptr) {
            MT_CHAR jltId[64];
            snprintf(jltId, 64ul, "RES_ID_JOB%02d_JLT2", static_cast<int>(i0_3));
            sArchiveManager* t11 = sArchiveManager::getInstance();
            ARC_TAGID t12 = rArchiveListArray::convTagId("base");
            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId(jltId), 1u, false);
            if (t13 != nullptr) {
                if (t13->isUsage()) {
                    mpJobLevelUpTbl2.elems[(t9 <= 9u) ? t9 : 0u] = static_cast<rJobLevelUpTbl2*>(t13);
                    t13->addRef();
                }
                t13->release();
            }
        }
    }
}

void sGame::LoadPlayerExpTable() {
    if (mpExpTable != nullptr) {
        return;
    }
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("game_common");
    cResource* pRes = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_PLAYEREXPTABLE_EXP"), 1u, false);
    if (pRes == nullptr) {
        return;
    }
    if (pRes->isUsage()) {
        mpExpTable = static_cast<rPlayerExpTable*>(pRes);
        pRes->addRef();
    }
    pRes->release();
}

void sGame::ReleasePlayerExpTable() {
    if (mpExpTable == nullptr) {
        return;
    }
    mpExpTable->release();
    mpExpTable = nullptr;
}

void sGame::deleteHumanParam() {
    if (mpBaseParam != nullptr) {
        mpBaseParam->release();
        mpBaseParam = nullptr;
    }
    if (mpJobBaseParam != nullptr) {
        mpJobBaseParam->release();
        mpJobBaseParam = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[0] != nullptr) {
        mpJobLevelUpTbl2.elems[0]->cResource::release();
        mpJobLevelUpTbl2.elems[0] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[1] != nullptr) {
        mpJobLevelUpTbl2.elems[1]->cResource::release();
        mpJobLevelUpTbl2.elems[1] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[2] != nullptr) {
        mpJobLevelUpTbl2.elems[2]->cResource::release();
        mpJobLevelUpTbl2.elems[2] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[3] != nullptr) {
        mpJobLevelUpTbl2.elems[3]->cResource::release();
        mpJobLevelUpTbl2.elems[3] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[4] != nullptr) {
        mpJobLevelUpTbl2.elems[4]->cResource::release();
        mpJobLevelUpTbl2.elems[4] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[5] != nullptr) {
        mpJobLevelUpTbl2.elems[5]->cResource::release();
        mpJobLevelUpTbl2.elems[5] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[6] != nullptr) {
        mpJobLevelUpTbl2.elems[6]->cResource::release();
        mpJobLevelUpTbl2.elems[6] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[7] != nullptr) {
        mpJobLevelUpTbl2.elems[7]->cResource::release();
        mpJobLevelUpTbl2.elems[7] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[8] != nullptr) {
        mpJobLevelUpTbl2.elems[8]->cResource::release();
        mpJobLevelUpTbl2.elems[8] = nullptr;
    }
    if (mpJobLevelUpTbl2.elems[9] != nullptr) {
        mpJobLevelUpTbl2.elems[9]->cResource::release();
        mpJobLevelUpTbl2.elems[9] = nullptr;
    }
    if (mpAblityList != nullptr) {
        mpAblityList->release();
        mpAblityList = nullptr;
    }
    if (mpExpTable != nullptr) {
        mpExpTable->release();
        mpExpTable = nullptr;
    }
}

rWeaponResTable* sGame::getWepResTable() {
    if (mpWepResTable != nullptr) {
        mpWepResTable->addRef();
        return mpWepResTable;
    } else {
        return nullptr;
    }
}

void sGame::createWepArcParam() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("wep_res_table");
    cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_PARAM"), 1u, false);
    if (t2 != nullptr) {
        mpWepResTable = static_cast<rWeaponResTable*>(t2);
        t2->addRef();
        createWepResIndex();
        t2->release();
        sArchiveManager* t3 = sArchiveManager::getInstance();
        ARC_TAGID t4 = rArchiveListArray::convTagId("wep_res_table");
        cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_CATEGORY"), 1u, false);
        if (t5 != nullptr) {
            mpWepCateResTbl = static_cast<rWepCateResTbl*>(t5);
            t5->addRef();
            t5->release();
        }
    } else {
        sArchiveManager* t3 = sArchiveManager::getInstance();
        ARC_TAGID t4 = rArchiveListArray::convTagId("wep_res_table");
        cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_CATEGORY"), 1u, false);
        if (t5 != nullptr) {
            mpWepCateResTbl = static_cast<rWepCateResTbl*>(t5);
            t5->addRef();
            t5->release();
        }
    }
}

void sGame::createWepResIndex() {
    u32 TagId = 0;
    u32 Num = 0;
    if (mpWepResIndexTbl != nullptr) {
        return;
    }
    if (mpWepResTable != nullptr) {
        Num = mpWepResTable->getDataNum();
        for (u32 i = 0; i < Num; i++) {
            cWeaponResTable* pData = mpWepResTable->getData(i);
            if (pData != nullptr) {
                if (TagId < pData->mMTag) {
                    TagId = pData->mMTag;
                }
            }
        }
    }
    mpWepResIndexTbl = static_cast<u32*>(getAllocator()->memAlloc(sizeof(u32) * (TagId + 1) * 3, 16));
    memset(mpWepResIndexTbl, 0, sizeof(u32) * (TagId + 1) * 3);
    for (u32 i = 0; i < Num; i++) {
        cWeaponResTable* pData = mpWepResTable->getData(i);
        if (pData != nullptr) {
            u32 index = pData->mMTag * 3;
            u32 index2 = index + pData->mSex;
            mpWepResIndexTbl[index2] = i;
        }
    }
}

void sGame::deleteWepArcParam() {
    if (mpWepResIndexTbl != nullptr) {
        MtMemoryAllocator::getAllocator(sGame::DTI)->memFree(static_cast<void*>(mpWepResIndexTbl));
        mpWepResIndexTbl = nullptr;
    }
    if (mpWepResTable != nullptr) {
        mpWepResTable->release();
        mpWepResTable = nullptr;
    }
    if (mpWepCateResTbl == nullptr) {
        return;
    }
    mpWepCateResTbl->release();
    mpWepCateResTbl = nullptr;
}

cWeaponResTable* sGame::getWepResData(u32 tagId, u32 sex) {
    if (mpWepResIndexTbl != nullptr) {
        if (mpWepResTable != nullptr) {
            u32 t0 = mpWepResIndexTbl[tagId * 3u];
            if (t0 == 0) {
                u32 t1 = mpWepResIndexTbl[((tagId * 3u) + sex) + 1u];
                if (t1 < mpWepResTable->getDataNum()) {
                    return mpWepResTable->getData(t1);
                } else {
                    return nullptr;
                }
            } else {
                if (t0 < mpWepResTable->getDataNum()) {
                    return mpWepResTable->getData(t0);
                } else {
                    return nullptr;
                }
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

cWeaponResTable* sGame::getWepResData(rWeaponResTable* pWepResTable, u32 tagId, u32 sex) {
    if (pWepResTable != nullptr) {
        if (tagId != 0) {
            sGame* t0 = sGame::getInstance();
            if (t0->getWepResIndexTbl() != nullptr) {
                if (t0->mpWepResTable != nullptr) {
                    u32 t1 = t0->getWepResIndexTbl()[tagId * 3u];
                    if (t1 == 0) {
                        u32 t2 = t0->getWepResIndexTbl()[((tagId * 3u) + sex) + 1u];
                        if (t2 < t0->mpWepResTable->getDataNum()) {
                            return t0->mpWepResTable->getData(t2);
                        } else {
                            return nullptr;
                        }
                    } else {
                        if (t1 < t0->mpWepResTable->getDataNum()) {
                            return t0->mpWepResTable->getData(t1);
                        } else {
                            return nullptr;
                        }
                    }
                } else {
                    return nullptr;
                }
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

cWepCateResTbl* sGame::getWepCateResData(u32 category) {
    cWepCateResTbl* v2_0;
    if (mpWepCateResTbl == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 v0_10 = mpWepCateResTbl->getDataNum();
        if (v0_10 == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cWepCateResTbl* v1_0 = mpWepCateResTbl->getData(i0_3);
                if (v1_0 != nullptr) {
                    if (v1_0->mCategory == category) {
                        v2_0 = v1_0;
                        break;
                    }
                }
                if ((i0_3 + 1u) < v0_10) {
                    i0_3 += 1u;
                } else {
                    v2_0 = v1_0;
                    break;
                }
            }
        }
    }
    return v2_0;
}

void sGame::createAreaInfoResource() {
    if (mpAreaInfo != nullptr) {
        if (mpLandInfo != nullptr) {
            if (mpAreaInfoJointArea != nullptr) {
                if (mpAreaInfoStage == nullptr) {
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("game_common");
                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_AREA_STAGE_DATA"), 1u, false);
                    if (t11 != nullptr) {
                        if (t11->isUsage()) {
                            mpAreaInfoStage = static_cast<rAreaInfoStage*>(t11);
                            t11->addRef();
                        }
                        t11->release();
                    }
                }
            } else {
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("game_common");
                cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_AREA_JA_DATA"), 1u, false);
                if (t8 != nullptr) {
                    if (t8->isUsage()) {
                        mpAreaInfoJointArea = static_cast<rAreaInfoJointArea*>(t8);
                        t8->addRef();
                    }
                    t8->release();
                }
                if (mpAreaInfoStage == nullptr) {
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("game_common");
                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_AREA_STAGE_DATA"), 1u, false);
                    if (t11 != nullptr) {
                        if (t11->isUsage()) {
                            mpAreaInfoStage = static_cast<rAreaInfoStage*>(t11);
                            t11->addRef();
                        }
                        t11->release();
                    }
                }
            }
        } else {
            sArchiveManager* t3 = sArchiveManager::getInstance();
            ARC_TAGID t4 = rArchiveListArray::convTagId("game_common");
            cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_LAND_LIST"), 1u, false);
            if (t5 != nullptr) {
                if (t5->isUsage()) {
                    mpLandInfo = static_cast<rLandInfo*>(t5);
                    t5->addRef();
                }
                t5->release();
            }
            if (mpAreaInfoJointArea != nullptr) {
                if (mpAreaInfoStage == nullptr) {
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("game_common");
                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_AREA_STAGE_DATA"), 1u, false);
                    if (t11 != nullptr) {
                        if (t11->isUsage()) {
                            mpAreaInfoStage = static_cast<rAreaInfoStage*>(t11);
                            t11->addRef();
                        }
                        t11->release();
                    }
                }
            } else {
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("game_common");
                cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_AREA_JA_DATA"), 1u, false);
                if (t8 != nullptr) {
                    if (t8->isUsage()) {
                        mpAreaInfoJointArea = static_cast<rAreaInfoJointArea*>(t8);
                        t8->addRef();
                    }
                    t8->release();
                }
                if (mpAreaInfoStage == nullptr) {
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("game_common");
                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_AREA_STAGE_DATA"), 1u, false);
                    if (t11 != nullptr) {
                        if (t11->isUsage()) {
                            mpAreaInfoStage = static_cast<rAreaInfoStage*>(t11);
                            t11->addRef();
                        }
                        t11->release();
                    }
                }
            }
        }
    } else {
        sArchiveManager* t0 = sArchiveManager::getInstance();
        ARC_TAGID t1 = rArchiveListArray::convTagId("game_common");
        cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_AREA_LIST"), 1u, false);
        if (t2 != nullptr) {
            if (t2->isUsage()) {
                mpAreaInfo = static_cast<rAreaInfo*>(t2);
                t2->addRef();
            }
            t2->release();
        }
        if (mpLandInfo != nullptr) {
            if (mpAreaInfoJointArea != nullptr) {
                if (mpAreaInfoStage == nullptr) {
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("game_common");
                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_AREA_STAGE_DATA"), 1u, false);
                    if (t11 != nullptr) {
                        if (t11->isUsage()) {
                            mpAreaInfoStage = static_cast<rAreaInfoStage*>(t11);
                            t11->addRef();
                        }
                        t11->release();
                    }
                }
            } else {
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("game_common");
                cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_AREA_JA_DATA"), 1u, false);
                if (t8 != nullptr) {
                    if (t8->isUsage()) {
                        mpAreaInfoJointArea = static_cast<rAreaInfoJointArea*>(t8);
                        t8->addRef();
                    }
                    t8->release();
                }
                if (mpAreaInfoStage == nullptr) {
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("game_common");
                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_AREA_STAGE_DATA"), 1u, false);
                    if (t11 != nullptr) {
                        if (t11->isUsage()) {
                            mpAreaInfoStage = static_cast<rAreaInfoStage*>(t11);
                            t11->addRef();
                        }
                        t11->release();
                    }
                }
            }
        } else {
            sArchiveManager* t3 = sArchiveManager::getInstance();
            ARC_TAGID t4 = rArchiveListArray::convTagId("game_common");
            cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_LAND_LIST"), 1u, false);
            if (t5 != nullptr) {
                if (t5->isUsage()) {
                    mpLandInfo = static_cast<rLandInfo*>(t5);
                    t5->addRef();
                }
                t5->release();
            }
            if (mpAreaInfoJointArea != nullptr) {
                if (mpAreaInfoStage == nullptr) {
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("game_common");
                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_AREA_STAGE_DATA"), 1u, false);
                    if (t11 != nullptr) {
                        if (t11->isUsage()) {
                            mpAreaInfoStage = static_cast<rAreaInfoStage*>(t11);
                            t11->addRef();
                        }
                        t11->release();
                    }
                }
            } else {
                sArchiveManager* t6 = sArchiveManager::getInstance();
                ARC_TAGID t7 = rArchiveListArray::convTagId("game_common");
                cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_AREA_JA_DATA"), 1u, false);
                if (t8 != nullptr) {
                    if (t8->isUsage()) {
                        mpAreaInfoJointArea = static_cast<rAreaInfoJointArea*>(t8);
                        t8->addRef();
                    }
                    t8->release();
                }
                if (mpAreaInfoStage == nullptr) {
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("game_common");
                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_AREA_STAGE_DATA"), 1u, false);
                    if (t11 != nullptr) {
                        if (t11->isUsage()) {
                            mpAreaInfoStage = static_cast<rAreaInfoStage*>(t11);
                            t11->addRef();
                        }
                        t11->release();
                    }
                }
            }
        }
    }
}

void sGame::releaseAreaInfoResrouce() {
    if (mpAreaInfo != nullptr) {
        mpAreaInfo->release();
        mpAreaInfo = nullptr;
    }
    if (mpAreaInfoJointArea != nullptr) {
        mpAreaInfoJointArea->release();
        mpAreaInfoJointArea = nullptr;
    }
    if (mpAreaInfoStage != nullptr) {
        mpAreaInfoStage->release();
        mpAreaInfoStage = nullptr;
    }
    if (mpLandInfo == nullptr) {
        return;
    }
    mpLandInfo->release();
    mpLandInfo = nullptr;
}

u32 sGame::getAreaNum() const {
    if (mpAreaInfo != nullptr) {
        return mpAreaInfo->mAreaInfo.mLength;
    } else {
        return 0;
    }
}

u32 sGame::getArea(MtVector3* pPos) {
    return getArea(mStageNo, pPos);
}

u32 sGame::getArea(s32 stageNo, MtVector3* pPos) {
    if (mpAreaInfo == nullptr || mpAreaInfoJointArea == nullptr || mpAreaInfoStage == nullptr) {
        return 0;
    }
    bool isJointStage = static_cast<sAreaExt*>(sArea::getInstance())->isLestaniaStage(stageNo);
    if (isJointStage) {
        for (u32 i = 0; i < mpAreaInfoJointArea->mAreaInfoJointArea.length(); i++) {
            MtVector3 pos(0.0f, 0.0f, 0.0f);
            if (pPos == nullptr) {
                uPlayer* pMyPl = sPlayerManager::getInstance()->getMyPlayer();
                if (pMyPl == nullptr) {
                    return 0;
                }
                pos = pMyPl->mPos;
            } else {
                pos = *pPos;
            }
            if (mpAreaInfoJointArea->mAreaInfoJointArea[i]->mMAJAId == static_cast<sAreaExt*>(sArea::getInstance())->getStageAreaNo(pos)) {
                return mpAreaInfoJointArea->mAreaInfoJointArea[i]->mAreaId;
            }
        }
    } else {
        for (u32 i = 0; i < mpAreaInfoStage->mAreaInfoStage.length(); i++) {
            if (mpAreaInfoStage->mAreaInfoStage[i]->mStageNo == stageNo) {
                return mpAreaInfoStage->mAreaInfoStage[i]->mAreaId;
            }
        }
    }
    return 0;
}

u32 sGame::getAreaIdFromIdx(u32 index) {
    if (mpAreaInfo != nullptr) {
        if (index < mpAreaInfo->mAreaInfo.mLength) {
            return static_cast<rAreaInfo::cAreaInfo*>(mpAreaInfo->mAreaInfo.getBuffer()[static_cast<int>(index)])->mAreaId;
        }
    }
    return 0;
}

u32 sGame::getAreaIndexFromId(u32 AreaId) {
    u32 v2_0;
    if (mpAreaInfo == nullptr) {
        v2_0 = 0;
    } else {
        const u32 area_num = mpAreaInfo->mAreaInfo.mLength;
        if (area_num == 0) {
            v2_0 = 0;
        } else {
            MtObject* * v0_2 = mpAreaInfo->mAreaInfo.getBuffer();
            for (unsigned int i0_0 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_0)]) + 8)) == AreaId) {
                    v2_0 = i0_0;
                    return v2_0;
                } else {
                    if ((i0_0 + 1u) < area_num) {
                        i0_0 += 1u;
                    } else {
                        break;
                    }
                }
            }
            v2_0 = area_num;
        }
    }
    return v2_0;
}

MtVector2 sGame::getNewsMapPoint(u32 areaId) {
    u32 index = getAreaIndexFromId(areaId);
    if (index < getAreaNum()) {
        MtVector2 pos;
        pos.x = mpAreaInfo->mAreaInfo[index]->mPosX;
        pos.y = mpAreaInfo->mAreaInfo[index]->mPosY;
        return pos;
    }
    return MtVector2::Zero;
}

u32 sGame::getLandNum() const {
    if (mpLandInfo != nullptr) {
        return mpLandInfo->mLandInfo.mLength;
    } else {
        return 0;
    }
}

u32 sGame::getLandId() {
    return getLandId(getArea(nullptr));
}

u32 sGame::getLandId(u32 areaId) {
    if (mpLandInfo != nullptr) {
        for (u32 idx_land = 0; idx_land < mpLandInfo->mLandInfo.length(); idx_land++) {
            rLandInfo::cLandInfo* landInfo = mpLandInfo->mLandInfo[idx_land];
            if (landInfo != nullptr) {
                for (u32 idx_area = 0; idx_area < landInfo->mAreaArray.length(); idx_area++) {
                    if (landInfo->mAreaArray[idx_area]->mAreaId == areaId) {
                        return landInfo->mLandId;
                    }
                }
            }
        }
    }
    switch (areaId) {
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        return 3;
    default:
        return 0;
    }
}

u32 sGame::getEnableAreaNumInLand(u32 landId) {
    u32 enableAreaNum = 0;
    if (mpLandInfo != nullptr) {
        for (u32 idx_land = 0; idx_land < mpLandInfo->mLandInfo.length(); idx_land++) {
            rLandInfo::cLandInfo* landInfo = mpLandInfo->mLandInfo[idx_land];
            if (landInfo != nullptr) {
                if (landInfo->mLandId == landId) {
                    for (u32 idx_area = 0; idx_area < landInfo->mAreaArray.length(); idx_area++) {
                        rLandInfo::cLandInfo::cLandAreaInfo* areaInfo = landInfo->mAreaArray[idx_area];
                        if (areaInfo != nullptr) {
                            if (!sQuestManagerExt::getInstance()->isWQUnreleasedArea(areaInfo->mAreaId)) {
                                enableAreaNum++;
                            }
                        }
                    }
                }
            }
        }
    }
    return enableAreaNum;
}

u32 sGame::getLandIdFromIdx(u32 index) {
    if (mpLandInfo != nullptr) {
        if (index < mpLandInfo->mLandInfo.mLength) {
            return static_cast<rLandInfo::cLandInfo*>(mpLandInfo->mLandInfo.getBuffer()[static_cast<int>(index)])->mLandId;
        }
    }
    return 0;
}

u32 sGame::getLandIdFromStage(s32 stageNo) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLestaniaStage(stageNo)) {
        return 1;
    }
    u32 areaId = getArea(stageNo, nullptr);
    return getLandId(areaId);
}

void sGame::loadCommonData() {
    cTalkMsgData* t0 = mpCommonMsgData;
    if (t0 != nullptr) {
        delete t0;
        mpCommonMsgData = nullptr;
        rStageToSpot* t2 = mpStageToSpot;
        if (t2 != nullptr) {
            t2->release();
            mpStageToSpot = nullptr;
        }
        if ((mpCommonMsgData = new (16u) cTalkMsgData) != nullptr) {
            sArchiveManager* t7 = sArchiveManager::getInstance();
            rGUIMessage* pMsgData = static_cast<rGUIMessage*>(t7->createRes(rGUIMessage::DTI, "ui\\00_message\\examine_message\\common\\common_examine", 1u, false));
            cTalkMsgData* t9 = mpCommonMsgData;
            t9->setMsgData(pMsgData);
            sArchiveManager* t11 = sArchiveManager::getInstance();
            rMsgSet* pMsgSetData = static_cast<rMsgSet*>(t11->createRes(rMsgSet::DTI, "ui\\00_message\\examine_message\\common\\common_examine", 1u, false));
            cTalkMsgData* t13 = mpCommonMsgData;
            t13->setMsgSetData(pMsgSetData);
            if (pMsgData != nullptr) {
                pMsgData->release();
            }
            if (pMsgSetData != nullptr) {
                pMsgSetData->release();
                sArchiveManager* t17 = sArchiveManager::getInstance();
                cResource* t18 = t17->createRes(rStageToSpot::DTI, "param\\stage_to_spot", 1u, false);
                mpStageToSpot = static_cast<rStageToSpot*>(t18);
            } else {
                sArchiveManager* t17 = sArchiveManager::getInstance();
                cResource* t18 = t17->createRes(rStageToSpot::DTI, "param\\stage_to_spot", 1u, false);
                mpStageToSpot = static_cast<rStageToSpot*>(t18);
            }
        } else {
            sArchiveManager* t17 = sArchiveManager::getInstance();
            cResource* t18 = t17->createRes(rStageToSpot::DTI, "param\\stage_to_spot", 1u, false);
            mpStageToSpot = static_cast<rStageToSpot*>(t18);
        }
    } else {
        rStageToSpot* t2 = mpStageToSpot;
        if (t2 != nullptr) {
            t2->release();
            mpStageToSpot = nullptr;
        }
        if ((mpCommonMsgData = new (16u) cTalkMsgData) != nullptr) {
            sArchiveManager* t7 = sArchiveManager::getInstance();
            rGUIMessage* pMsgData = static_cast<rGUIMessage*>(t7->createRes(rGUIMessage::DTI, "ui\\00_message\\examine_message\\common\\common_examine", 1u, false));
            cTalkMsgData* t9 = mpCommonMsgData;
            t9->setMsgData(pMsgData);
            sArchiveManager* t11 = sArchiveManager::getInstance();
            rMsgSet* pMsgSetData = static_cast<rMsgSet*>(t11->createRes(rMsgSet::DTI, "ui\\00_message\\examine_message\\common\\common_examine", 1u, false));
            cTalkMsgData* t13 = mpCommonMsgData;
            t13->setMsgSetData(pMsgSetData);
            if (pMsgData != nullptr) {
                pMsgData->release();
            }
            if (pMsgSetData != nullptr) {
                pMsgSetData->release();
                sArchiveManager* t17 = sArchiveManager::getInstance();
                cResource* t18 = t17->createRes(rStageToSpot::DTI, "param\\stage_to_spot", 1u, false);
                mpStageToSpot = static_cast<rStageToSpot*>(t18);
            } else {
                sArchiveManager* t17 = sArchiveManager::getInstance();
                cResource* t18 = t17->createRes(rStageToSpot::DTI, "param\\stage_to_spot", 1u, false);
                mpStageToSpot = static_cast<rStageToSpot*>(t18);
            }
        } else {
            sArchiveManager* t17 = sArchiveManager::getInstance();
            cResource* t18 = t17->createRes(rStageToSpot::DTI, "param\\stage_to_spot", 1u, false);
            mpStageToSpot = static_cast<rStageToSpot*>(t18);
        }
    }
}

void sGame::releaseCommonData() {
    if (mpCommonMsgData != nullptr) {
        delete mpCommonMsgData;
        mpCommonMsgData = nullptr;
    }
    if (mpStageToSpot == nullptr) {
        return;
    }
    mpStageToSpot->release();
    mpStageToSpot = nullptr;
}

void sGame::setOpeningMovieLook(bool isLook, bool isSave) {
    mIsOpeningMovieLook = isLook;
    if (isLook) {
        if (isSave) {
            cStorageData& t0 = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData();
            if (t0.mTitle.mLookOpMovie == 0) {
                t0.mTitle.mLookOpMovie = 1;
                static_cast<sSavedataExt*>(sSavedata::getInstance())->saveData(SAVEDATA_TYPE_MAIN);
            }
        }
    }
}

void sGame::updateLastBase(u32 baseId) {
    if (mLastBaseId == baseId) {
        return;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateLastBase(baseId);
    mLastBaseId = baseId;
}

void sGame::setPartyWarpInfo(u32 id, u32 sec) {
    if (id == 53 || id == 66) {
        mPartyWarpId = 1;
    } else {
        mPartyWarpId = id;
    }
    if (sec == 0) {
        mPartyWarpLimit = 0;
    } else {
        const t64 now = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime().getTime();
        mPartyWarpSecOrigin = sec;
        mPartyWarpLimit = now + sec + 1;
    }
}

u32 sGame::getPartyWarpLimit() {
    const t64 now = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime().getTime();
    if (this->mPartyWarpLimit <= now) {
        return 0;
    }
    return static_cast<u32>(this->mPartyWarpLimit - now);
}

u32 sGame::getClanPoint() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unMoneyClanPoint;
}

void sGame::setClanPoint(u32 cp) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setMyMoneyClanPoint(cp);
}

bool sGame::isPlayPrologue() {
    return sQuestManagerExt::getInstance()->isPlayMainQuest(nQuest::QUEST_ID(1));
}

u32 sGame::getFromJobToRole(nHuman::JOB_ENUM jobId) {
    return RoleAllocation[nHuman::getJobArrayIndex(jobId)];
}

const u32* sGame::getFromRoleToJob(nHuman::ROLE_ENUM roleId, u32* num) {
    if (roleId != nHuman::ROLE_ID_03) {
        if (roleId == nHuman::ROLE_ID_02) {
            *num = 3;
            return RoleHealer;
        } else {
            if (roleId == nHuman::ROLE_ID_TOP) {
                *num = 5;
                return RoleDps;
            } else {
                *num = 0;
                return nullptr;
            }
        }
    } else {
        *num = 2;
        return RoleTank;
    }
}

bool sGame::isEnableLobbyLanternShadow() const {
    return mIsEnableLobbyLanternShadow;
}

void sGame::setEnableLobbyLanternShadow(bool flag) {
    if (mIsEnableLobbyLanternShadow != flag) {
        mIsEnableLobbyLanternShadow = flag;
        if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            if (sUnit::getInstance()->mMoveLine[13].mpTop != nullptr) {
                cUnit* v0_3 = sUnit::getInstance()->mMoveLine[13].mpTop;
                const MtDTI* v1_0;
                for (;;) {
                    if (v0_3->isEnable()) {
                        const MtDTI& t0 = v0_3->getDTI();
                        MT_CTSTR v1_1 = uLantern::DTI.mName;
                        v1_0 = &t0;
                        for (;;) {
                            if (v1_1 != v1_0->mName) {
                                if (v1_0->mpParent != nullptr) {
                                    v1_0 = v1_0->mpParent;
                                } else {
                                    break;
                                }
                            } else {
                                static_cast<uLantern*>(v0_3)->setEnablePointShadow(flag);
                                break;
                            }
                        }
                    }
                    if (v0_3->mpNextUnit != nullptr) {
                        v0_3 = v0_3->mpNextUnit;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

cStageToSpot* sGame::getStageToSpot(u32 stageNo) {
    cStageToSpot* v2_0;
    if (mpStageToSpot == nullptr) {
        v2_0 = nullptr;
    } else {
        if (mpStageToSpot->getDataNum() == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cStageToSpot* t0 = mpStageToSpot->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mStageNo == stageNo) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < mpStageToSpot->getDataNum()) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

void sGame::releaseKeepArc() {
    if (mKeepArc[0] != nullptr) {
        mKeepArc[0]->cResource::release();
        mKeepArc[0] = nullptr;
    }
    if (mKeepArc[1] != nullptr) {
        mKeepArc[1]->cResource::release();
        mKeepArc[1] = nullptr;
    }
    if (mKeepArc[2] != nullptr) {
        mKeepArc[2]->cResource::release();
        mKeepArc[2] = nullptr;
    }
    if (mKeepArc[3] != nullptr) {
        mKeepArc[3]->cResource::release();
        mKeepArc[3] = nullptr;
    }
    if (mKeepArc[4] != nullptr) {
        mKeepArc[4]->cResource::release();
        mKeepArc[4] = nullptr;
    }
    if (mKeepArc[5] != nullptr) {
        mKeepArc[5]->cResource::release();
        mKeepArc[5] = nullptr;
    }
    if (mKeepArc[6] != nullptr) {
        mKeepArc[6]->cResource::release();
        mKeepArc[6] = nullptr;
    }
    if (mKeepArc[7] != nullptr) {
        mKeepArc[7]->cResource::release();
        mKeepArc[7] = nullptr;
    }
}

void sGame::releaseKeepGUI() {
    for (u32 i = 0; i != 16; i = i + 1u) {
        if (mKeepGUI[i] != nullptr) {
            mKeepGUI[i]->cResource::release();
            mKeepGUI[i] = nullptr;
        }
    }
}

void sGame::releaseKeepTex() {
    for (u32 i = 0; i != 32; i = i + 1u) {
        if (mKeepTex[i] != nullptr) {
            mKeepTex[i]->cResource::release();
            mKeepTex[i] = nullptr;
        }
    }
}

void sGame::releaseKeepOm() {
    for (u32 i = 0; i < mKeepOm.length(); i++) {
        if (mKeepOm[i] != nullptr) {
            mKeepOm[i]->release();
            mKeepOm[i] = nullptr;
        }
    }
    mKeepOm.deleteAll(true);
}

bool sGame::keepArc(rArchive* arc_ptr) {
    if (arc_ptr == nullptr) {
        return false;
    }
    if ((arc_ptr->mState & 1) == 0) {
        return false;
    }
    lock();
    for (u32 i = 0; i < 8; i++) {
        if (mKeepArc[i] == arc_ptr) {
            unlock();
            return true;
        }
    }
    bool ret = false;
    for (u32 i = 0; i < 8; i++) {
        if (mKeepArc[i] == nullptr) {
            mKeepArc[i] = arc_ptr;
            arc_ptr->addRef();
            ret = true;
            break;
        }
    }
    unlock();
    return ret;
}

bool sGame::releaseKeepArc(rArchive* arc_ptr) {
    if (arc_ptr == nullptr) {
        return false;
    }
    if (!arc_ptr->isUsage()) {
        return false;
    }
    u32 i = 0;
    rArchive* * p1 = &mKeepArc[0];
    do {
        if (arc_ptr == (*p1)) {
            arc_ptr->release();
            *p1 = nullptr;
            return true;
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 7u);
    return false;
}

void sGame::keepArcGUI() {
    static const MT_CTSTR keep_arc_tbl[14] = {
        "ps4_rom\\ui\\GUIStage",
        "ps4_rom\\ui\\GUIField",
        "ps4_rom\\ui\\uGUIGaugeSorcery",
        "ps4_rom\\ui\\uGUIQuestActive",
        "ps4_rom\\ui\\uGUIGaugeExp",
        "ps4_rom\\ui\\uGUIGainInfo",
        "ps4_rom\\ui\\uGUIChargesHUD",
        "ps4_rom\\ui\\uGUIEngageInfo",
        "ps4_rom\\ui\\uGUIGaugeSkill",
        "ps4_rom\\ui\\uGUIGaugeArts",
        "ps4_rom\\ui\\uGUIGaugeArtsV01_03",
        "ps4_rom\\ui\\uGUIMapMini",
        "ps4_rom\\ui\\uGUIClock",
        "ps4_rom\\ui\\uGUIQuickParty",
    };
    releaseKeepGUI();
    lock();
    for (u32 i = 0; i < 14; i++) {
        mKeepGUI[i] = static_cast<rArchive*>(sResource::getInstance()->create(rArchive::DTI, keep_arc_tbl[i], 2));
    }
    unlock();
}

void sGame::keepArcTex() {
    if (sGUI::getInstance() == nullptr) {
        return;
    }
    releaseKeepTex();
    lock();
    for (u32 i = 0; i < static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mMapGrid.length(); i++) {
        rTexture* tex_ptr = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getGridTexture(i);
        if (tex_ptr != nullptr && tex_ptr->isUsage()) {
            for (u32 j = 0; j < 32; j++) {
                if (mKeepTex[j] == nullptr) {
                    mKeepTex[j] = tex_ptr;
                    tex_ptr->addRef();
                    break;
                }
            }
        }
    }
    unlock();
}

void sGame::keepArcOm() {
    if ((sOmManager::mpInstance) != nullptr) {
        releaseKeepOm();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        if (sOmManager::getInstance()->mArcLoader.mLength != 0) {
            sOmManager* v0_0 = sOmManager::getInstance();
            for (unsigned int i0_10 = 0;;) {
                MtObject* t0 = v0_0->mArcLoader.getBuffer()[static_cast<int>(i0_10)];
                if (t0 != nullptr) {
                    sOmManager::cOmArcLoader* pload = static_cast<sOmManager::cOmArcLoader*>(t0);
                    if (pload->mLoadLength > 10000.0f) {
                    } else {
                        if (pload->isEnableArc()) {
                            if (pload->mArc.mNum != 0) {
                                rArchive* t1 = pload->mArc.getArcPtr(0u);
                                if (t1 != nullptr) {
                                    if (t1->isUsage()) {
                                        u32 t2 = mKeepOm.mLength;
                                        u32 t3 = mKeepOm.mBufsiz;
                                        if (t2 < t3) {
                                            mKeepOm.mLength = t2 + 1u;
                                            mKeepOm.mpArray[t2] = static_cast<MtObject*>(t1);
                                        } else {
                                            void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                                            memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
                                            memcpy(t4, static_cast<const void*>(mKeepOm.mpArray), static_cast<size_t>(mKeepOm.mLength) * 8);
                                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mKeepOm.mpArray));
                                            mKeepOm.mpArray = static_cast<MtObject* *>(t4);
                                            mKeepOm.mBufsiz = t3 + 32u;
                                            u32 t5 = mKeepOm.mLength;
                                            mKeepOm.mLength = t5 + 1u;
                                            mKeepOm.mpArray[t5] = static_cast<MtObject*>(t1);
                                        }
                                        t1->addRef();
                                    }
                                }
                            }
                        }
                    }
                }
                if ((i0_10 + 1u) < sOmManager::getInstance()->mArcLoader.mLength) {
                    v0_0 = sOmManager::getInstance();
                    i0_10 += 1u;
                } else {
                    break;
                }
            }
        }
    } else {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

cChargeEffectUID::cChargeEffectUID() {
    mpRefChargeEffectUID = nullptr;
    mNum = 0;
}

cChargeEffectUID::~cChargeEffectUID() {
    if (mpRefChargeEffectUID != nullptr) {
        MtMemoryAllocator::getAllocator(cChargeEffectUID::DTI)->memFree(static_cast<void*>(mpRefChargeEffectUID));
        mpRefChargeEffectUID = nullptr;
    }
    mNum = 0;
}

MtUI* cChargeEffectUID::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

u32 cChargeEffectUID::getUIDNum() const {
    if (mpRefChargeEffectUID != nullptr) {
        return mNum;
    } else {
        return 0;
    }
}

bool sGame::isEnteredLand(u32 LandId) {
    if (getLandNum() < LandId) {
        return false;
    }
    return mCharData.mCharData.mEnteredLandInfo.isEnteredLand(LandId);
}

void sGame::onEnteredLand(u32 StageNo) {
    u32 chkStageNo = mStageNo;
    if (StageNo != 0) {
        chkStageNo = StageNo;
    }
    mCharData.mCharData.mEnteredLandInfo.enterLand(getLandIdFromStage(chkStageNo));
}

const MtDTI& cChargeEffectUID::getDTI() const {
    return cChargeEffectUID::DTI;
}

const MtDTI& sGame::getDTI() const {
    return sGame::DTI;
}

inline sGame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGame::MyDTI sGame::DTI("sGame", &::cSystem::DTI, 14312ul, 0u, 0u);

inline cChargeEffectUID::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cChargeEffectUID::MyDTI cChargeEffectUID::DTI("cChargeEffectUID", &::MtObject::DTI, 24ul, 0u, 0u);

template MtTypedArray<rArchive>::~MtTypedArray();

template MtTypedArray<sGame::chargeCourseParam>::~MtTypedArray();

