// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "sPlayerManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cNetGameServer.h"
#include "cOcdParamRes.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpBakeJoint.h"
#include "nCastUtility.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAdjustParam.h"
#include "rBowActParamList.h"
#include "rOcdParam.h"
#include "rPrologueHmStatus.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sMyRoom.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPawn.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sPlayerManager* sPlayerManager::mpInstance;

inline sPlayerManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sPlayerManager::MyDTI sPlayerManager::DTI("sPlayerManager", &::sUnitManager::DTI, 432ul, 0u, 0u);

MtObject* sPlayerManager::MyDTI::newInstance() const {
    return new (16u) sPlayerManager;
}

void* sPlayerManager::operator new(size_t sz, u32 align) {
    return sPlayerManager::getAllocator()->memAlloc(sz, align, sPlayerManager::DTI.getID());
}

sPlayerManager::sPlayerManager() {
    sPlayerManager::mpInstance = this;
    sUnitManager::init();
    mpMyPlayer = nullptr;
    mprActBowParamList.elems[1] = nullptr;
    mprActBowParamList.elems[0] = nullptr;
    mIsLobbyJoin = false;
    mWarpCheatCntEm = 0;
    mSendInterval = 0.0f;
    mIsOnsenTime[1][3] = 0;
    mWarpCheatCntHm = 0;
    mIsOnsenTime[1][1] = 0;
    mIsOnsenTime[1][2] = 0;
    mIsOnsenTime[0][3] = 0;
    mIsOnsenTime[1][0] = 0;
    mIsOnsenTime[0][1] = 0;
    mIsOnsenTime[0][2] = 0;
    mWeakeningTimer = 0.0f;
    mIsOnsenTime[0][0] = 0;
    mprNewBattleFlow = nullptr;
    mprHumanStatusParam = nullptr;
    mprHumanAdjustParam = nullptr;
    mprPrologueHmStatus = nullptr;
    mPrologueBackUpCustomSkill[0] = 0;
    mPrologueBackUpCustomSkill[1] = 0;
    mPlWarpLength = 70;
    mEmWarpLength = 90;
    mIsCheckHpMaxOver = false;
    for (u32 i = 0; i < 8; ++i) {
        mLoadWaitCharId[i] = 0xffffffff;
    }
}

sPlayerManager::~sPlayerManager() {
    if (mprActBowParamList.elems[0] != nullptr) {
        mprActBowParamList.elems[0]->cResource::release();
        mprActBowParamList.elems[0] = nullptr;
    }
    if (mprActBowParamList.elems[1] != nullptr) {
        mprActBowParamList.elems[1]->cResource::release();
        mprActBowParamList.elems[1] = nullptr;
    }
    if (mprPrologueHmStatus != nullptr) {
        mprPrologueHmStatus->release();
        mprPrologueHmStatus = nullptr;
    }
    if (mprHumanAdjustParam != nullptr) {
        mprHumanAdjustParam->release();
        mprHumanAdjustParam = nullptr;
    }
    if (mprHumanStatusParam != nullptr) {
        mprHumanStatusParam->release();
        mprHumanStatusParam = nullptr;
    }
    if (mprNewBattleFlow != nullptr) {
        mprNewBattleFlow->release();
        mprNewBattleFlow = nullptr;
    }
    sPlayerManager::mpInstance = nullptr;
}

void sPlayerManager::createProperty(MtPropertyList& s) {
    this->sUnitManager::createProperty(s);
}

MtUI* sPlayerManager::createUI(MtProperty& prop) {
    return this->sUnitManager::createUI(prop);
}

void sPlayerManager::initGame() {
}

void sPlayerManager::move() {
    MtProfiler::Profile __profile("sPlayerManager::move", 0, false);
    nDDOUtility::updateUnitPtr(&mpMyPlayer);
    sUnitManager::move();
    playerSyncLoad();
    updateWeakeningTimer();
    updateCalcStatus();
    updatePawn();
    for (u32 k = 0; k < 2; k++) {
        for (u32 i = 0; i < 4; i++) {
            if (mIsOnsenTime[k][i] != 0) {
                bool isCheck = false;
                if (i == 0) {
                    isCheck = true;
                } else {
                    isCheck = sContextManager::getInstance()->isExistPartyPawn(0, mIsOnsenTime[k][i], false);
                }
                if (isCheck) {
                    cContextInstHm* pInst = nullptr;
                    if (i == 0) {
                        pInst = sContextManager::getInstance()->getContextPartyPlayer(mIsOnsenTime[k][i], 0);
                    } else {
                        pInst = sContextManager::getInstance()->getContextPartyPawn(0, mIsOnsenTime[k][i], false);
                    }
                    if (pInst != nullptr) {
                        cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pInst);
                        if (pInfo != nullptr) {
                            if (k == 0) {
                                if (!pInfo->isOcdActive(18)) {
                                    mIsOnsenTime[k][i] = 0;
                                }
                            } else if (k == 1) {
                                if (!pInfo->isOcdActive(19)) {
                                    mIsOnsenTime[k][i] = 0;
                                }
                            }
                        }
                    }
                } else {
                    mIsOnsenTime[k][i] = 0;
                }
            }
        }
    }
    if (mSendInterval > 450.0f) {
        if (mWarpCheatCntHm >= 10) {
            setWarpCheatCntHm(0);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(5, sGame::getInstance()->getStageNo());
        }
        if (mWarpCheatCntEm >= 10) {
            setWarpCheatCntEm(0);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(6, sGame::getInstance()->getStageNo());
        }
        mSendInterval = 0.0f;
    }
    mSendInterval += sMain::getInstance()->getDeltaTime();
    updateCSLoadWait();
}

__attribute__((weak)) void sPlayerManager::playerSyncLoad() {
    DDON_STUB("sPlayerManager::playerSyncLoad")
    /* stub */
}

void sPlayerManager::updateCalcStatus() {
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* pInstHm = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pInstHm != nullptr) {
            bool isFind = false;
            u32 uniqeId = cContextInterface::getUniqueId(pInstHm, nullptr);
            for (u32 k = 0; k < mRefArray.length(); k++) {
                uHuman* pHm = getUnit<uHuman>(k);
                if (pHm != nullptr && pHm->getUnitParam() == uniqeId) {
                    isFind = true;
                    break;
                }
            }
            if (!isFind) {
                cContextInstHm* pInstHmConstNone = const_cast<cContextInstHm*>(pInstHm);
                cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pInstHmConstNone);
                if (pPlInfo != nullptr) {
                    pPlInfo->calcStatus(0xff);
                }
            }
        }
    }
}

void sPlayerManager::updateCSLoadWait() {
    cContextInstHm* pContextMyPlayer = sContextManager::getInstance()->getContextMyPlayer();
    if (pContextMyPlayer == nullptr) {
        return;
    }
    for (u32 i = 0; i < 8; i++) {
        if (mLoadWaitCharId[i] == 0xFFFFFFFF) {
            continue;
        }
        MtArray result;
        cContextInstHm* pTmpContext = sContextManager::getInstance()->searchContextFromCharId(mLoadWaitCharId[i], 0, &result);
        if (pTmpContext != nullptr) {
            bool same_stage = cContextInterface::getStageNo(pContextMyPlayer, nullptr) == cContextInterface::getStageNo(pTmpContext, nullptr);
            if (same_stage) {
                uHuman* pHuman = getPlayer(pTmpContext);
                if (pHuman == nullptr) {
                    continue;
                }
                pHuman->requestLoadCSSlave();
            }
        }
        mLoadWaitCharId[i] = 0xFFFFFFFF;
    }
}

void sPlayerManager::reset() {
    this->sUnitManager::reset();
}

void sPlayerManager::clear() {
    this->sUnitManager::clear();
    mpMyPlayer = nullptr;
}

void sPlayerManager::releaseUnit(uBaseModel* p) {
    if (p == mpMyPlayer) {
        mpMyPlayer = nullptr;
    }
    this->sUnitManager::releaseUnit(p);
}

void sPlayerManager::releaseUnit(u32 uniqId) {
    uBaseModel* p = getLayoutUnit(uniqId);
    if (mpMyPlayer == p) {
        mpMyPlayer = nullptr;
    }
    this->sUnitManager::releaseUnit(uniqId);
}

void sPlayerManager::playerSyncLoadCoreSub(cContextInstHm* pContext) {
    if (pContext == nullptr) {
        return;
    }
    if ((pContext->mIsValid & 3) != 3) {
        return;
    }
    cPlayerLoadManager& load_mgr = cContextInterface::getPlayerLoadMgr(pContext);
    if (load_mgr.getLoadStatus() != 1) {
        if (load_mgr.getLoadStatus() == 0) {
            load_mgr.mPlayerLoadStatus = 1;
            load_mgr.condisionInit(static_cast<cContextInstance*>(pContext));
            load_mgr.loadRequest(static_cast<cContextInstance*>(pContext), static_cast<rCharacterEdit*>(nullptr), 1u);
            load_mgr.mPlayerLoadStatus = 3;
            load_mgr.condisionReset(static_cast<cContextInstance*>(pContext));
        }
    } else {
        load_mgr.condisionInit(static_cast<cContextInstance*>(pContext));
        load_mgr.loadRequest(static_cast<cContextInstance*>(pContext), static_cast<rCharacterEdit*>(nullptr), 1u);
        load_mgr.mPlayerLoadStatus = 3;
        load_mgr.condisionReset(static_cast<cContextInstance*>(pContext));
    }
}

void sPlayerManager::returnTicket(u32 uniqId) {
    cContextInstHm* pContext = sContextManager::getInstance()->searchContext(uniqId);
    if (pContext == nullptr) {
        return;
    }
    cContextInterface::getPlayerLoadMgr(pContext).returnTicket();
    cContextInterface::getPlayerLoadMgr(pContext).mPlayerLoadStatus = 0;
}

estUnitType<uDDOModel, void> sPlayerManager::createUnit(u32 unique_id, u32 unit_id, bool isPawn) {
    uHuman* pPl;
    u32 line = sUnitExt::ML_PLAYER;
    if (!isPawn) {
        // workaround
        pPl = static_cast<uHuman*>(sUnitManager::createUnit(uPlayer::DTI, unique_id, line, sUnitExt::GPT_PLAYER, ADD_TYPE_BOTTOM, nullptr).mpUnit);
    } else {
        pPl = static_cast<uHuman*>(sUnitManager::createUnit(uPawn::DTI, unique_id, line, sUnitExt::GPT_PLAYER, ADD_TYPE_BOTTOM, nullptr).mpUnit);
    }
    return estUnitType<uDDOModel, void>(pPl);
}

void sPlayerManager::registerMyPlayer(uPlayer* pPl) {
    mpMyPlayer = pPl;
}

uHuman* sPlayerManager::getPlayerParty(s32 memberIndex) {
    if (memberIndex > -1) {
        cContextInstHm* pCtx = sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(memberIndex);
        if (pCtx != nullptr) {
            if ((pCtx->mIsValid & 11) == 11) {
                uHuman* pPl = static_cast<uHuman*>(getLayoutUnit(cContextInterface::getUniqueId(static_cast<const cContextInstance*>(pCtx), static_cast<const cContextCharacter*>(nullptr))));
                return pPl;
            }
        }
        return nullptr;
    } else {
        return getMyPlayer();
    }
}

uHuman* sPlayerManager::getPlayer(const cContextInstHm* pCtx) {
    if (pCtx != nullptr) {
        if ((pCtx->mIsValid & 3) == 3) {
            return static_cast<uHuman*>(getLayoutUnit(cContextInterface::getUniqueId(static_cast<const cContextInstance*>(pCtx), static_cast<const cContextCharacter*>(nullptr))));
        }
    }
    return nullptr;
}

uHuman* sPlayerManager::getPlayerCharacterId(u32 characterId, u32 pawnId) {
    if (characterId != 0) {
        const cContextInstHm* pCtx = sContextManager::getInstance()->getContextPlayer(characterId, pawnId);
        if (pCtx != nullptr) {
            if ((pCtx->mIsValid & 3) == 3) {
                uHuman* pPl = static_cast<uHuman*>(getLayoutUnit(cContextInterface::getUniqueId(static_cast<const cContextInstance*>(pCtx), static_cast<const cContextCharacter*>(nullptr))));
                return pPl;
            }
        }
        return nullptr;
    } else {
        return getMyPlayer();
    }
}

void sPlayerManager::onOnsenFlag(uHuman* pHm, nHuman::ONSEN_TYPE onsenType) {
    if (!pHm->isMaster()) {
        return;
    }
    if (!pHm->isPlayer() && !pHm->isPawn()) {
        return;
    }
    if (isOnsenTime(onsenType, pHm)) {
        return;
    }
    if (pHm->isMyPlayer()) {
        mIsOnsenTime[onsenType][0] = pHm->getContextInterface().getPlCharacterId();
    } else if (pHm->isMyPawn()) {
        for (u32 i = 1; i < 4; i++) {
            if (mIsOnsenTime[onsenType][i] == 0) {
                mIsOnsenTime[onsenType][i] = pHm->getContextInterface().getPawnId();
                break;
            }
        }
    }
}

bool sPlayerManager::isOnsenTime(nHuman::ONSEN_TYPE onsenType, uHuman* pHm) const {
    if (pHm == nullptr) {
        return false;
    }
    if (!pHm->isMaster()) {
        return false;
    }
    if (pHm->isMyPlayer()) {
        return isOnsenTimeMyPlayer(onsenType);
    }
    for (u32 i = 1; i < 4; i++) {
        if (mIsOnsenTime[onsenType][i] == pHm->getContextInterface().getPawnId()) {
            return true;
        }
    }
    return false;
}

void sPlayerManager::resetOnsenFlag() {
    mIsOnsenTime[1][2] = 0;
    mIsOnsenTime[1][3] = 0;
    mIsOnsenTime[1][0] = 0;
    mIsOnsenTime[1][1] = 0;
    mIsOnsenTime[0][2] = 0;
    mIsOnsenTime[0][3] = 0;
    mIsOnsenTime[0][0] = 0;
    mIsOnsenTime[0][1] = 0;
}

bool sPlayerManager::isOnsenTimeMyPlayer(nHuman::ONSEN_TYPE onsenType) const {
    return mIsOnsenTime[onsenType][0] != 0;
}

uHuman* sPlayerManager::getMyPawn(u32& cur, u32 pawnType) {
    for (; cur < 8; cur++) {
        const cContextInstHm* p_context = sContextManager::getInstance()->getContextPartyPlayerIndex(cur, true);
        if (!cContextInterface::isPawnOwner(p_context)) {
            continue;
        }
        if (pawnType != 0 && cContextInterface::getPawnType(p_context) != pawnType) {
            continue;
        }
        uHuman* p_pawn = getPlayer(p_context);
        if (p_pawn == nullptr) {
            continue;
        }
        if (p_pawn->isPawn()) {
            cur++;
            return p_pawn;
        }
    }
    return nullptr;
}

void sPlayerManager::updatePawnFarLost() {
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* p_pw_context = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        bool is_lost = isPawnFarLost(p_pw_context);
        if (is_lost) {
            sGame::getInstance()->lostPawn(const_cast<cContextInstHm*>(p_pw_context));
        }
    }
}

void sPlayerManager::updatePawnLobbyHeal() {
    unsigned int i0_3;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        i0_3 = 0;
    } else {
        if (sGame::getInstance()->mStageNo == 211) {
            i0_3 = 0;
        } else {
            return;
        }
    }
    for (;;) {
        cContextInstHm* t0 = sContextManager::getInstance()->getContextPartyPlayerIndex(i0_3, true);
        if (t0 != nullptr) {
            if (cContextInterface::getHumanType(t0) == 1) {
                if (cContextInterface::isPawnOwner(t0)) {
                    cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(t0);
                    if (t1 != nullptr) {
                        t1->recoverHP();
                        t1->recoverBadStatusInLobby();
                    }
                }
            }
        }
        if ((i0_3 + 1u) != 8) {
            i0_3 += 1u;
        } else {
            break;
        }
    }
}

bool sPlayerManager::isPawnFarLost(const cContextInstHm* pInst) {
    if (pInst != nullptr) {
        if (cContextInterface::isPawnOwner(pInst)) {
            sContextManager* t1 = sContextManager::getInstance();
            const cContextInstHm* p_my_context = t1->getContextMyPlayer();
            if (p_my_context != nullptr) {
                u32 live_state = cContextInterface::getStateLive(static_cast<const cContextInstance*>(pInst), static_cast<const cContextCharacter*>(nullptr));
                if ((live_state - 513u) <= 1u) {
                    MtVector3 frame72(cContextInterface::getNetPos(static_cast<const cContextInstance*>(p_my_context), static_cast<const cContextCharacter*>(nullptr)));
                    MtVector3 frame88(cContextInterface::getNetPos(static_cast<const cContextInstance*>(pInst), static_cast<const cContextCharacter*>(nullptr)));
                    float t5 = 10000.0f;
                    float t6 = -1.0f;
                    bool t7 = nDDOMath::isInSide(frame72, frame88, t5, t6);
                    return !t7;
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void sPlayerManager::callbackPawnChangeArea(bool isLobby) {
    // workaround
    extern void recoverAIPawnNoFollowOcd(uDDOModel& target);
    extern void recoverAIPawnNoFollowOcd(const cContextInstance& context);
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* p_pw_context = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (p_pw_context != nullptr && cContextInterface::isPawnOwner(p_pw_context)) {
            recoverAIPawnNoFollowOcd(*p_pw_context);
            uHuman* p_pawn = getPlayer(p_pw_context);
            if (p_pawn != nullptr) {
                recoverAIPawnNoFollowOcd(*p_pawn);
            }
        }
    }
    for (u32 i = 0; i < 8; i++) {
        cContextInstHm* p_pw_context = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        u32 chk_st = checkPawnChangeAreaState(p_pw_context, isLobby);
        switch (chk_st) {
            case 0:
                break;
            case 1:
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendPawnDownCancelNotice(cContextInterface::getPawnId(p_pw_context));
                break;
            default:
                sGame::getInstance()->lostPawn(p_pw_context);
                break;
        }
    }
}

u32 sPlayerManager::checkPawnChangeAreaState(const cContextInstHm* pInst, bool isLobby) {
    if (pInst == nullptr) {
        return 0;
    }
    if (!cContextInterface::isPawnOwner(pInst)) {
        return 0;
    }
    const cContextInstHm* p_my_context = sContextManager::getInstance()->getContextMyPlayer();
    if (p_my_context == nullptr) {
        return 0;
    }
    u32 live_state = cContextInterface::getStateLive(pInst, nullptr);
    switch (live_state) {
        case 512:
            if (!cContextInterface::isDead(pInst, nullptr, 0)) {
                return 0;
            }
            if (nDDOMath::isInSide(cContextInterface::getNetPos(p_my_context, nullptr), cContextInterface::getNetPos(pInst, nullptr), 3000.0f, -1.0f)) {
                            return isLobby;
        }
        break;
    case 513:
            if (nDDOMath::isInSide(cContextInterface::getNetPos(p_my_context, nullptr), cContextInterface::getNetPos(pInst, nullptr), 3000.0f, -1.0f)) {
                            return isLobby;
        }
        break;
    case 514:
    case 515:
        break;
    default:
        return 0;
    }
    return 2;
}

const nHumanBow::cBowActParam* sPlayerManager::getBowActParam(nHumanBow::BOW_ACT_KIND kind, u32 index) const {
    return this->mprActBowParamList[kind]->getParam(index);
}

void sPlayerManager::createBowActParamList(nHumanBow::BOW_ACT_KIND kind) {
    static const MT_CTSTR path[2] = {
        "RES_ID_JOB03_BOW_PARAM_BAP",
        "RES_ID_JOB08_BOW_PARAM_BAP",
    };
    if (mprActBowParamList.elems[(static_cast<unsigned int>(kind) <= 1) ? kind : nHumanBow::BOW_ACT_NORMAL] != nullptr) {
        mprActBowParamList.elems[(static_cast<unsigned int>(kind) <= 1) ? kind : nHumanBow::BOW_ACT_NORMAL]->cResource::release();
        mprActBowParamList.elems[(static_cast<unsigned int>(kind) <= 1) ? kind : nHumanBow::BOW_ACT_NORMAL] = nullptr;
    }
    mprActBowParamList.elems[(static_cast<unsigned int>(kind) <= 1) ? kind : nHumanBow::BOW_ACT_NORMAL] = static_cast<rBowActParamList*>(sArchiveManager::getInstance()->createRes("game_common", path[kind], 1u, false));
}

__attribute__((weak)) void sPlayerManager::applyPrologueStatus() {
    DDON_STUB("sPlayerManager::applyPrologueStatus")
    /* stub */
}

void sPlayerManager::recoveryPrologueStatus() {
    cContextInstHm* pInstHm = sContextManager::getInstance()->getContextMyPlayer();
    if (pInstHm == nullptr) {
        return;
    }
    cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pInstHm);
    if (pInfo == nullptr) {
        return;
    }
    pInfo->resetCustomSkillPallet();
    pInfo->resetCustomSkillLv(static_cast<nHuman::JOB_ENUM>(pInfo->mCurrentJob_pri));
    pInfo->setCustomSkillPalletR(static_cast<const nHuman::CUSTOM_SKILL_ENUM>(mPrologueBackUpCustomSkill[0]), nHuman::CUSTOM_SKILL_PALLET_1, nHuman::CSUTOM_SKILL_GROUP_CURRENT);
    pInfo->setCustomSkillLv(static_cast<const nHuman::CUSTOM_SKILL_ENUM>(mPrologueBackUpCustomSkill[0]), static_cast<nHuman::HM_SKILL_LV>(mPrologueBackUpCustomSkill[1]));
    pInfo->resetNormalSkillLv(static_cast<const nHuman::JOB_ENUM>(pInfo->mCurrentJob_pri));
    u8 t0 = pInfo->mCurrentJob_pri;
    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t0));
    memcpy(static_cast<void*>(&pInfo->mJobInfoList.elems[(t1 <= 9u) ? t1 : 0u].mLv_pri), static_cast<const void*>(&mPrologueBackUpJobInfo.mLv_pri), 101ul);
    pInfo->calcStatus(t0);
}

void sPlayerManager::createPrologueHmStatus() {
    if (mprPrologueHmStatus != nullptr) {
        mprPrologueHmStatus->release();
        mprPrologueHmStatus = nullptr;
    }
    mprPrologueHmStatus = static_cast<rPrologueHmStatus*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_PROLOGUE_STATUS_PHS", 1u, false));
}

void sPlayerManager::releasePrologueHmStatus() {
    if (mprPrologueHmStatus == nullptr) {
        return;
    }
    mprPrologueHmStatus->release();
    mprPrologueHmStatus = nullptr;
}

void sPlayerManager::loadResource() {
    if (mprHumanAdjustParam != nullptr) {
        mprHumanAdjustParam->release();
        mprHumanAdjustParam = nullptr;
    }
    if (mprHumanStatusParam != nullptr) {
        mprHumanStatusParam->release();
        mprHumanStatusParam = nullptr;
    }
    if (mprNewBattleFlow != nullptr) {
        mprNewBattleFlow->release();
        mprNewBattleFlow = nullptr;
    }
    mprHumanAdjustParam = static_cast<rAdjustParam*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_HM_COM_AJP", 1u, false));
    mprHumanStatusParam = static_cast<rOcdStatusParamRes*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_STATUS_OSP", 1u, false));
    mprNewBattleFlow = static_cast<rAdjustParam*>(sArchiveManager::getInstance()->createRes("base", "RES_ID_NEW_BATTLE_ON_AJP", 129u, false));
}

void sPlayerManager::releaseResource() {
    if (mprHumanAdjustParam != nullptr) {
        mprHumanAdjustParam->release();
        mprHumanAdjustParam = nullptr;
    }
    if (mprHumanStatusParam != nullptr) {
        mprHumanStatusParam->release();
        mprHumanStatusParam = nullptr;
    }
    if (mprNewBattleFlow == nullptr) {
        return;
    }
    mprNewBattleFlow->release();
    mprNewBattleFlow = nullptr;
}

u32 sPlayerManager::getAbility227Hp() const {
    cContextInstHm* pInstHm = sContextManager::getInstance()->getContextMyPlayer();
    if (pInstHm == nullptr) {
        return 0;
    }
    cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pInstHm);
    if (pInfo == nullptr) {
        return 0;
    }
    bool isUseAbility = false;
    u32 useParam = 0;
    s32 level = 0, value = 0;
    if (pInfo->checkAbility(nAbility::ABILITY_0227, level, value, 0)) {
        isUseAbility = true;
        useParam = value;
    }
    s32 level2 = 0, value2 = 0;
    if (pInfo->checkAbility(nAbility::ABILITY_0458, level2, value2, 0)) {
        if (level < level2) {
            isUseAbility = true;
            useParam = value2;
        }
    }
    if (!isUseAbility) {
        return 0;
    }
    return useParam;
}

f32 sPlayerManager::getHpAbilityHighBorder() const {
    if (mprHumanAdjustParam != nullptr) {
        cAdjustParam* t0 = mprHumanAdjustParam->getData(108u);
        if (t0 != nullptr) {
            return t0->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

f32 sPlayerManager::getHumanAdjustParam(u32 index) const {
    if (mprHumanAdjustParam != nullptr) {
        cAdjustParam* pParam = mprHumanAdjustParam->getData(index);
        if (pParam != nullptr) {
            return pParam->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

f32 sPlayerManager::getStaminaAbilityHighBorder() const {
    if (mprHumanAdjustParam != nullptr) {
        cAdjustParam* t0 = mprHumanAdjustParam->getData(109u);
        if (t0 != nullptr) {
            return t0->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

f32 sPlayerManager::getWeightMax() const {
    if (mprHumanAdjustParam != nullptr) {
        cAdjustParam* t0 = mprHumanAdjustParam->getData(23u);
        if (t0 != nullptr) {
            return t0->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

bool sPlayerManager::isEnableNewBattleFlow() const {
    return mprNewBattleFlow != nullptr;
}

const cOcdStatusParamRes* sPlayerManager::getOcdStatusParamRes(u32 OcdUID) const {
    cOcdStatusParamRes* v2_0;
    if (mprHumanStatusParam == nullptr) {
        v2_0 = nullptr;
    } else {
        if (mprHumanStatusParam->getDataNum() == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cOcdStatusParamRes* t0 = mprHumanStatusParam->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mOcdUID == OcdUID) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < mprHumanStatusParam->getDataNum()) {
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

bool sPlayerManager::isItemSeal(const uHuman* pHuman) const {
    if (pHuman != nullptr) {
        return pHuman->isAbnormalConditionActive(4127u);
    } else {
        return false;
    }
}

bool sPlayerManager::isItemSealMyPlayer() const {
    if (getMyPlayer() != nullptr) {
        return getMyPlayer()->isAbnormalConditionActive(4127u);
    } else {
        return false;
    }
}

__attribute__((weak)) void sPlayerManager::callBackItemThrowCheck(void* param) {
    DDON_STUB("sPlayerManager::callBackItemThrowCheck")
    /* stub */
}

void sPlayerManager::callbackDeadEnemy() {
    cContextInstHm* pInstHm = sContextManager::getInstance()->getContextMyPlayer();
    if (pInstHm == nullptr) {
        return;
    }
    cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pInstHm);
    if (pInfo == nullptr) {
        return;
    }
    s32 level;
    s32 val;
    if (!pInfo->checkAbility(nAbility::ABILITY_0448, level, val, 0)) {
        return;
    }
    u32 cur = 0;
        for (uHuman* p_pawn = getMyPawn(cur, 0); p_pawn != nullptr; p_pawn = getMyPawn(cur, 0)) {
        cContextPlayerInfo* pPlInfo = p_pawn->getContextPlayerInfo();
        if (pPlInfo != nullptr) {
            HP_DATATYPE nowWhiteHealth = pPlInfo->getContextWhiteHP();
            nowWhiteHealth += val;
            if (nowWhiteHealth > pPlInfo->getFinalMaxHP()) {
                nowWhiteHealth = pPlInfo->getFinalMaxHP();
            }
                        pPlInfo->setContextWhiteHP(nowWhiteHealth);
        }
    }
}

void sPlayerManager::registCSLoadWait(const u32 char_id) {
    if (sContextManager::getInstance()->getContextPartyPlayer(char_id, 0u) != nullptr) {
        unsigned int i0_3 = 0;
        for (unsigned int* p0_10 = &mLoadWaitCharId[0]; i0_3 <= 7u; i0_3 += 1u, p0_10 += 1) {
            if ((*p0_10) == 0xFFFFFFFFu) {
                *p0_10 = char_id;
                return;
            }
        }
    }
}

const MtDTI& sPlayerManager::getDTI() const {
    return sPlayerManager::DTI;
}

void sPlayerManager::callBackItemThrowUseReq(void* param) {
}

