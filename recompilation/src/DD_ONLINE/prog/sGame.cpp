// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#include "cGUIUtility.h"
#include "cGameTime.h"
#include "cNetBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "cQuestEventArg.h"
#include "cQuestEventManager.h"
#include "../../XFramework/cResource.h"
#include "cStageCtrl.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nAbility.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nObjCondition.h"
#include "nQuest.h"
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
#include "sAIPawnTalkMgr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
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

const MtDTI& cChargeEffectUID::getDTI() const {
    return cChargeEffectUID::DTI;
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

__attribute__((weak)) void cChargeEffectUID::createProperty(MtPropertyList& s) {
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

void cChargeEffectUID::clearRefChargeEffect() {
    if (mpRefChargeEffectUID != nullptr) {
        MtMemoryAllocator::getAllocator(cChargeEffectUID::DTI)->memFree(static_cast<void*>(mpRefChargeEffectUID));
        mpRefChargeEffectUID = nullptr;
    }
    mNum = 0;
}

__attribute__((weak)) void cChargeEffectUID::setUIDNum(u32 num) {
    DDON_STUB("cChargeEffectUID::setUIDNum")
    /* stub */
}

void cChargeEffectUID::resetChargeCount() {
    // Approximate from the ELF
    for (unsigned int i0_0 = 0;;) {
        if (mpRefChargeEffectUID != nullptr) {
            if (i0_0 >= mNum) {
                break;
            } else {
                mpRefChargeEffectUID[i0_0] = 0;
                i0_0 += 1u;
            }
        } else {
            break;
        }
    }
}

__attribute__((weak)) bool cChargeEffectUID::isChargeEffect(s32 chargeId) const {
    DDON_STUB("cChargeEffectUID::isChargeEffect")
    return {};
}

__attribute__((weak)) u32 cChargeEffectUID::getChargeEffectParam0(s32 chargeId) const {
    DDON_STUB("cChargeEffectUID::getChargeEffectParam0")
    return {};
}

__attribute__((weak)) u32 cChargeEffectUID::getChargeEffectParam1(s32 chargeId) const {
    DDON_STUB("cChargeEffectUID::getChargeEffectParam1")
    return {};
}

__attribute__((weak)) void cChargeEffectUID::setChargeEffectUID(u32 chargeUID, bool flag) {
    DDON_STUB("cChargeEffectUID::setChargeEffectUID")
    /* stub */
}

inline cChargeEffectUID::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cChargeEffectUID::MyDTI cChargeEffectUID::DTI("cChargeEffectUID", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cChargeEffectUID::MyDTI::newInstance() const {
    return new (16u) cChargeEffectUID;
}

const MtDTI& sGame::getDTI() const {
    return sGame::DTI;
}

void* sGame::operator new(size_t sz, u32 align) {
    return sGame::getAllocator()->memAlloc(sz, align, sGame::DTI.getID());
}

__attribute__((noinline)) sGame::~sGame() {
    DDON_STUB("sGame::~sGame")
    /* stub */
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

MtUI* sGame::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) void sGame::reset() {
    DDON_STUB("sGame::reset")
    /* stub */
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

__attribute__((weak)) void sGame::initJoinLobby() {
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

__attribute__((weak)) void sGame::createPlayerInstance_Lobby() {
    DDON_STUB("sGame::createPlayerInstance_Lobby")
    /* stub */
}

__attribute__((weak)) void sGame::createPlayerInstance_Party() {
    DDON_STUB("sGame::createPlayerInstance_Party")
    /* stub */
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

__attribute__((weak)) void sGame::startFortDefense(u32 cycleContentsScheduleId, u32 StartPos) {
    DDON_STUB("sGame::startFortDefense")
    /* stub */
}

__attribute__((weak)) void sGame::startRaidBoss(u32 cycleContentsScheduleId, u32 StartPos) {
    DDON_STUB("sGame::startRaidBoss")
    /* stub */
}

__attribute__((weak)) void sGame::startEndContents(u32 questId) {
    static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->setPlayStartQuestId(nQuest::QUEST_ID(questId));
    static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->reqPlayStartDemoAfterJump();
}

__attribute__((weak)) bool sGame::isPlayPrologue() {
    return sQuestManagerExt::getInstance()->isPlayMainQuest(nQuest::QUEST_ID(1));
}

__attribute__((weak)) uHuman* sGame::createPlayerUnit_Lobby(uControl* pCtrl) {
    DDON_STUB("sGame::createPlayerUnit_Lobby")
    return nullptr;
}

__attribute__((weak)) uHuman* sGame::createPlayerUnit(uControl* pCtrl) {
    DDON_STUB("sGame::createPlayerUnit")
    return nullptr;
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

s32 sGame::getReqStageNoPrivate() const {
    return mGuardData.mReqStageNo;
}

void sGame::setReqStageNoPrivate(s32 NewValue) {
    mGuardData.mReqStageNo = NewValue;
}

s32 sGame::getReqStartPosNoPrivate() const {
    return mGuardData.mReqStartPosNo;
}

void sGame::setReqStartPosNoPrivate(s32 NewValue) {
    mGuardData.mReqStartPosNo = NewValue;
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
    // Approximate from the ELF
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

__attribute__((weak)) void sGame::setContextStage() {
    DDON_STUB("sGame::setContextStage")
    /* stub */
}

__attribute__((weak)) void sGame::onEnteredLand(u32 StageNo) {
    DDON_STUB("sGame::onEnteredLand")
    /* stub */
}

bool sGame::isEnteredLand(u32 LandId) {
    // Approximate from the ELF
    if (mpLandInfo != nullptr) {
        if (mpLandInfo->mLandInfo.mLength < LandId) {
            return false;
        }
    } else {
        if (LandId > 0u) {
            return false;
        }
    }
    return ((static_cast<unsigned long>(mCharData.mCharData.mEnteredLandInfo.mEnteredLand[LandId >> 5]) >> static_cast<unsigned long>(LandId & 31u)) & 1ul) != 0;
}

__attribute__((weak)) void sGame::dispLimitJobPointLog(u32 jp, MT_CTSTR pawn_name) {
    DDON_STUB("sGame::dispLimitJobPointLog")
    /* stub */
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

void sGame::resetChargeFlagAll() {
    // Approximate from the ELF
    if (mChargeCourseParam.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            setChargeCourse(static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(i0_3)])->mCourseId, false, 0ul, false, false, 0u);
            if ((i0_3 + 1u) < mChargeCourseParam.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    for (unsigned int i2_0 = 0;;) {
        if (mChargeEffectUID.mpRefChargeEffectUID != nullptr) {
            if (i2_0 >= mChargeEffectUID.mNum) {
                break;
            } else {
                mChargeEffectUID.mpRefChargeEffectUID[i2_0] = 0;
                i2_0 += 1u;
            }
        } else {
            break;
        }
    }
}

void sGame::clearChargeCourse() {
    // Approximate from the ELF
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

__attribute__((weak)) void sGame::initChargeCourse() {
    DDON_STUB("sGame::initChargeCourse")
    /* stub */
}

__attribute__((weak)) void sGame::setChargeCourse(u32 courseId, bool flag, u64 endTime, bool isAnnounce, bool isExtend, u32 characterId) {
    DDON_STUB("sGame::setChargeCourse")
    /* stub */
}

sGame::chargeCourseParam* sGame::getChargeCourse(u32 courseId) {
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (index < mChargeCourseParam.mLength) {
        return static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(index)]);
    } else {
        return nullptr;
    }
}

u64 sGame::getChargeCourseEndTime(u32 courseId) {
    // Approximate from the ELF
    if (mChargeCourseParam.mLength != 0) {
        unsigned int i1 = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mChargeCourseParam.getBuffer()[static_cast<int>(i1)]) + 8)) == courseId) {
                if (mChargeCourseParam.getBuffer()[static_cast<int>(i1)] != nullptr) {
                    return static_cast<u64>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mChargeCourseParam.getBuffer()[static_cast<int>(i1)]) + 24));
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (index < mChargeCourseParam.mLength) {
        if (mChargeCourseParam.getBuffer()[static_cast<int>(index)] != nullptr) {
            return static_cast<chargeCourseParam*>(mChargeCourseParam.getBuffer()[static_cast<int>(index)])->mIsEnable;
        }
    }
    return false;
}

void sGame::setChargeCourseEndRserve() {
    // Approximate from the ELF
    u32 v0_0 = getChargeCourseNum();
    if (v0_0 != 0) {
        MtObject* * v0_1 = mChargeCourseParam.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[static_cast<int>(i0_2)] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 12)) != 0) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 13) = 1;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
}

void sGame::setChargeCourseEnd() {
    // Approximate from the ELF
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

const GPCourseInfoVec& sGame::getGPCourseInfoVec() const {
    return mPacketGPCourseInfo.m_CourseInfo;
}

const GPCourseEffectParamVec& sGame::getGPCourseEffectParamVec() const {
    return mPacketGPCourseInfo.m_Effects;
}

__attribute__((weak)) void sGame::setChargeEffectFromCourse(u32 courseId, bool flag, u32 characterId) {
    DDON_STUB("sGame::setChargeEffectFromCourse")
    /* stub */
}

__attribute__((weak)) sGame::ANNOUNCE_TIME sGame::checkChargeAnnounceTime(u64 endTime) {
    DDON_STUB("sGame::checkChargeAnnounceTime")
    return {};
}

bool sGame::isChargeEffect(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    return mChargeEffectUID.isChargeEffect(static_cast<s32>(chargeId));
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

__attribute__((weak)) u32 sGame::getChargeEffectParam0(nGpCourse::E_GP_COURSE_EFFECT chargeId) const {
    DDON_STUB("sGame::getChargeEffectParam0")
    return {};
}

const CGPCourseInfo* sGame::getChargeInfo(u32 CourseId) {
    // Approximate from the ELF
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

void sGame::setChargeEffectFlagContext(u32 charId, u32 chargeUID, bool flag) {
    // Approximate from the ELF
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

__attribute__((weak)) const CGPCourseEffectParam* sGame::getChargeEffectUID(u32 chargeUID) const {
    DDON_STUB("sGame::getChargeEffectUID")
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

__attribute__((weak)) void sGame::reqGameTime(u32 msec) {
}

void sGame::setGameTimePause(bool b) {
    mGameTime.setGameTimePause(b);
}

u32 sGame::getGameTime() const {
    return static_cast<const cGameTime&>(mGameTime).getGameTimeMSec();
}

u32 sGame::getGameHour() const {
    // Approximate from the ELF
    u32 t0 = mGameTime.getGameTimeMSec();
    return static_cast<u32>((static_cast<unsigned long>(static_cast<unsigned int>((((((static_cast<unsigned long>(t0) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0x1517FFFFEAE80ul) + ((static_cast<unsigned long>(t0) * 0x10624DD3) >> 38))) * 0x91A2B3C5ul) >> 43);
}

u32 sGame::getGameMinute() const {
    // Approximate from the ELF
    u32 t0 = mGameTime.getGameTimeMSec();
    return static_cast<u32>((static_cast<unsigned long>(static_cast<unsigned int>(((((((static_cast<unsigned long>(t0) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0xFFFEAE80ul) + ((static_cast<unsigned long>(t0) * 0x10624DD3) >> 38)) + (((static_cast<unsigned long>(static_cast<unsigned int>((((((static_cast<unsigned long>(t0) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0x1517FFFFEAE80ul) + ((static_cast<unsigned long>(t0) * 0x10624DD3) >> 38))) * 0x91A2B3C5ul) >> 43) * 0xE0FFFFFF1F0ul))) * 0x88888889ul) >> 37);
}

u32 sGame::getWeatherID() const {
    return static_cast<const cGameWeather&>(mGameWeather).getWeatherID();
}

__attribute__((weak)) void sGame::reqWeatherID(u32 id) {
}

s32 sGame::getMoonAge() const {
    return static_cast<const cGameMoonAge&>(mGameMoonAge).getMoonAge();
}

__attribute__((weak)) void sGame::reqMoonAge(s32 age) {
}

__attribute__((weak)) void sGame::fadeOut(f32 frame, u32 type) {
    if (mpFade) {
        mpFade->kill();
        mpFade = nullptr;
    }
    u32 fade_type = (type == 1) ? uFade::TYPE_WHITE_OUT : uFade::TYPE_FADE_OUT;
    mpFade = new (16u) uFade(fade_type, frame);
    sUnit::getInstance()->addBottom(LINE_24, mpFade, u64(0));
}

__attribute__((weak)) void sGame::fadeIn(f32 frame, u32 type) {
    if (mpFade) {
        mpFade->kill();
        mpFade = nullptr;
    }
    u32 fade_type = (type == 1) ? uFade::TYPE_WHITE_IN : uFade::TYPE_FADE_IN;
    mpFade = new (16u) uFade(fade_type, frame);
    sUnit::getInstance()->addBottom(LINE_24, mpFade, u64(0));
}

bool sGame::isFadeEnd() {
    return (mpFade == nullptr) || mpFade->isEnd();
}

bool sGame::isFadeOut() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool sGame::isFadeTypeBlack() {
    DDON_STUB("sGame::isFadeTypeBlack")
    return {};
}

__attribute__((weak)) void sGame::setContextPawn(const cCharacterData::stPawnData& src, cContextInstHm& dst, u8 pawnType, u32 ownerId, u32 pawnId, bool resetFlag) {
    DDON_STUB("sGame::setContextPawn")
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

void sGame::lostPawn(uDDOModel* pLostPawn) {
    if (pLostPawn == nullptr) {
        return;
    }
    if ((pLostPawn->mUnitId & 64u) == 0) {
        return;
    }
    lostPawn(pLostPawn->getContextInst());
}

__attribute__((weak)) void sGame::lostPawn(cContextInstance* pLostPawn) {
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (pLostPawn == nullptr) {
        return;
    }
    if ((pLostPawn->mUnitId & 64u) == 0) {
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

__attribute__((weak)) void sGame::sendPawnOrder() {
    DDON_STUB("sGame::sendPawnOrder")
    /* stub */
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

void sGame::createHumanParam() {
    // Approximate from the ELF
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

void sGame::deleteHumanParam() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sGame::createWepResIndex() {
    DDON_STUB("sGame::createWepResIndex")
    /* stub */
}

cWeaponResTable* sGame::getWepResData(u32 tagId, u32 sex) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sGame::createAreaInfoResource() {
    DDON_STUB("sGame::createAreaInfoResource")
    /* stub */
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

__attribute__((weak)) u32 sGame::getArea(s32 stageNo, MtVector3* pPos) {
    DDON_STUB("sGame::getArea")
    return {};
}

u32 sGame::getAreaIdFromIdx(u32 index) {
    // Approximate from the ELF
    if (mpAreaInfo != nullptr) {
        if (index < mpAreaInfo->mAreaInfo.mLength) {
            return static_cast<rAreaInfo::cAreaInfo*>(mpAreaInfo->mAreaInfo.getBuffer()[static_cast<int>(index)])->mAreaId;
        }
    }
    return 0;
}

u32 sGame::getAreaIndexFromId(u32 AreaId) {
    // Approximate from the ELF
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

__attribute__((weak)) MtVector2 sGame::getNewsMapPoint(u32 areaId) {
    DDON_STUB("sGame::getNewsMapPoint")
    __builtin_unreachable();
}

u32 sGame::getLandNum() const {
    if (mpLandInfo != nullptr) {
        return mpLandInfo->mLandInfo.mLength;
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 sGame::getLandId() {
    DDON_STUB("sGame::getLandId")
    return {};
}

__attribute__((weak)) u32 sGame::getLandId(u32 areaId) {
    DDON_STUB("sGame::getLandId")
    return {};
}

__attribute__((weak)) u32 sGame::getEnableAreaNumInLand(u32 landId) {
    DDON_STUB("sGame::getEnableAreaNumInLand")
    return {};
}

u32 sGame::getLandIdFromIdx(u32 index) {
    // Approximate from the ELF
    if (mpLandInfo != nullptr) {
        if (index < mpLandInfo->mLandInfo.mLength) {
            return static_cast<rLandInfo::cLandInfo*>(mpLandInfo->mLandInfo.getBuffer()[static_cast<int>(index)])->mLandId;
        }
    }
    return 0;
}

__attribute__((weak)) u32 sGame::getLandIdFromStage(s32 stageNo) {
    DDON_STUB("sGame::getLandIdFromStage")
    return {};
}

void sGame::loadCommonData() {
    // Approximate from the ELF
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

cStageToSpot* sGame::getStageToSpot(u32 stageNo) {
    // Approximate from the ELF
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

void sGame::setOpeningMovieLook(bool isLook, bool isSave) {
    // Approximate from the ELF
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

__attribute__((weak)) void sGame::setPartyWarpInfo(u32 id, u32 sec) {
    DDON_STUB("sGame::setPartyWarpInfo")
    /* stub */
}

__attribute__((weak)) u32 sGame::getPartyWarpLimit() {
    DDON_STUB("sGame::getPartyWarpLimit")
    return {};
}

u32 sGame::getClanPoint() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unMoneyClanPoint;
}

void sGame::setClanPoint(u32 cp) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setMyMoneyClanPoint(cp);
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

__attribute__((weak)) void sGame::setEnableLobbyLanternShadow(bool flag) {
    DDON_STUB("sGame::setEnableLobbyLanternShadow")
    /* stub */
}

__attribute__((weak)) bool sGame::keepArc(rArchive* arc_ptr) {
    DDON_STUB("sGame::keepArc")
    return {};
}

bool sGame::releaseKeepArc(rArchive* arc_ptr) {
    // Approximate from the ELF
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

__attribute__((weak)) void sGame::keepArcGUI() {
    DDON_STUB("sGame::keepArcGUI")
    /* stub */
}

void sGame::releaseKeepGUI() {
    // Approximate from the ELF
    for (u32 i = 0; i != 16; i = i + 1u) {
        if (mKeepGUI[i] != nullptr) {
            mKeepGUI[i]->cResource::release();
            mKeepGUI[i] = nullptr;
        }
    }
}

__attribute__((weak)) void sGame::keepArcTex() {
    DDON_STUB("sGame::keepArcTex")
    /* stub */
}

void sGame::releaseKeepTex() {
    // Approximate from the ELF
    for (u32 i = 0; i != 32; i = i + 1u) {
        if (mKeepTex[i] != nullptr) {
            mKeepTex[i]->cResource::release();
            mKeepTex[i] = nullptr;
        }
    }
}

void sGame::keepArcOm() {
    // Approximate from the ELF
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
                    if (static_cast<sOmManager::cOmArcLoader*>(t0)->mLoadLength > 10000.0f) {
                    } else {
                        if (static_cast<sOmManager::cOmArcLoader*>(t0)->isEnableArc()) {
                            if (static_cast<sOmManager::cOmArcLoader*>(t0)->mArc.mNum != 0) {
                                rArchive* t1 = static_cast<sOmManager::cOmArcLoader*>(t0)->mArc.getArcPtr(0u);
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

__attribute__((weak)) void sGame::releaseKeepOm() {
    // Approximate from the ELF
    if (mKeepOm.mLength == 0) {
        if (mKeepOm.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mKeepOm.mpArray));
        }
        mKeepOm.mpArray = nullptr;
        mKeepOm.mBufsiz = 0;
        mKeepOm.mLength = 0;
        return;
    } else {
        u32 v0_0 = mKeepOm.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mKeepOm.getBuffer()[static_cast<int>(i0_3)] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<cResource*>(mKeepOm.getBuffer()[static_cast<int>(i0_3)])->release();
                mKeepOm.getBuffer()[static_cast<int>(i0_3)] = nullptr;
                v1_0 = mKeepOm.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (v1_0 == 0) {
            if (mKeepOm.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mKeepOm.mpArray));
            }
            mKeepOm.mpArray = nullptr;
            mKeepOm.mBufsiz = 0;
            mKeepOm.mLength = 0;
            return;
        } else {
            u32 v3_0 = v1_0;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (mKeepOm.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete mKeepOm.mpArray[i3_3];
                    v4_0 = mKeepOm.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
            if (mKeepOm.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mKeepOm.mpArray));
            }
            mKeepOm.mpArray = nullptr;
            mKeepOm.mBufsiz = 0;
            mKeepOm.mLength = 0;
            return;
        }
    }
}

sGame* sGame::mpInstance;

inline sGame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGame::MyDTI sGame::DTI("sGame", &::cSystem::DTI, 14312ul, 0u, 0u);

MtObject* sGame::MyDTI::newInstance() const {
    return new (16u) sGame;
}

template MtTypedArray<rArchive>::~MtTypedArray();

template MtTypedArray<sGame::chargeCourseParam>::~MtTypedArray();

