// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "../../generated/shared/nHuman.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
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
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sPlayerManager::getDTI() const {
    return sPlayerManager::DTI;
}

void* sPlayerManager::operator new(size_t sz, u32 align) {
    return sPlayerManager::getAllocator()->memAlloc(sz, align, sPlayerManager::DTI.getID());
}

sPlayerManager::sPlayerManager() {
    DDON_STUB("sPlayerManager::sPlayerManager")
    /* stub */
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

__attribute__((weak)) void sPlayerManager::move() {
    DDON_STUB("sPlayerManager::move")
    /* stub */
}

void sPlayerManager::clear() {
    this->sUnitManager::clear();
    mpMyPlayer = nullptr;
}

void sPlayerManager::reset() {
    this->sUnitManager::reset();
}

__attribute__((weak)) void sPlayerManager::initGame() {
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

__attribute__((weak)) estUnitType<uDDOModel, void> sPlayerManager::createUnit(u32 unique_id, u32 unit_id, bool isPawn) {
    DDON_STUB("sPlayerManager::createUnit")
    __builtin_unreachable();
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

__attribute__((weak)) void sPlayerManager::playerSyncLoad() {
    DDON_STUB("sPlayerManager::playerSyncLoad")
    /* stub */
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

void sPlayerManager::registerMyPlayer(uPlayer* pPl) {
    mpMyPlayer = pPl;
}

__attribute__((weak)) void sPlayerManager::updateCalcStatus() {
    DDON_STUB("sPlayerManager::updateCalcStatus")
    /* stub */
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

__attribute__((weak)) void sPlayerManager::onOnsenFlag(uHuman* pHm, nHuman::ONSEN_TYPE onsenType) {
    DDON_STUB("sPlayerManager::onOnsenFlag")
    /* stub */
}

__attribute__((weak)) bool sPlayerManager::isOnsenTime(nHuman::ONSEN_TYPE onsenType, uHuman* pHm) const {
    DDON_STUB("sPlayerManager::isOnsenTime")
    return {};
}

__attribute__((weak)) bool sPlayerManager::isOnsenTimeMyPlayer(nHuman::ONSEN_TYPE onsenType) const {
    DDON_STUB("sPlayerManager::isOnsenTimeMyPlayer")
    return {};
}

void sPlayerManager::resetOnsenFlag() {
    // Approximate from the ELF
    mIsOnsenTime[1][2] = 0;
    mIsOnsenTime[1][3] = 0;
    mIsOnsenTime[1][0] = 0;
    mIsOnsenTime[1][1] = 0;
    mIsOnsenTime[0][2] = 0;
    mIsOnsenTime[0][3] = 0;
    mIsOnsenTime[0][0] = 0;
    mIsOnsenTime[0][1] = 0;
}

__attribute__((weak)) const nHumanBow::cBowActParam* sPlayerManager::getBowActParam(nHumanBow::BOW_ACT_KIND kind, u32 index) const {
    DDON_STUB("sPlayerManager::getBowActParam")
    return nullptr;
}

__attribute__((weak)) void sPlayerManager::createBowActParamList(nHumanBow::BOW_ACT_KIND kind) {
    DDON_STUB("sPlayerManager::createBowActParamList")
    /* stub */
}

__attribute__((weak)) uHuman* sPlayerManager::getMyPawn(u32& cur, u32 pawnType) {
    DDON_STUB("sPlayerManager::getMyPawn")
    return nullptr;
}

__attribute__((weak)) void sPlayerManager::updatePawnFarLost() {
    DDON_STUB("sPlayerManager::updatePawnFarLost")
    /* stub */
}

void sPlayerManager::updatePawnLobbyHeal() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sPlayerManager::callbackPawnChangeArea(bool isLobby) {
    DDON_STUB("sPlayerManager::callbackPawnChangeArea")
    /* stub */
}

u32 sPlayerManager::checkPawnChangeAreaState(const cContextInstHm* pInst, bool isLobby) {
    // Approximate from the ELF
    if (pInst != nullptr) {
        if (cContextInterface::isPawnOwner(pInst)) {
            sContextManager* t1 = sContextManager::getInstance();
            const cContextInstHm* p_my_context = t1->getContextMyPlayer();
            if (p_my_context != nullptr) {
                u32 live_state = cContextInterface::getStateLive(static_cast<const cContextInstance*>(pInst), static_cast<const cContextCharacter*>(nullptr));
                if ((live_state - 514u) > 1u) {
                    if (live_state == 513) {
                        MtVector3 frame104(cContextInterface::getNetPos(static_cast<const cContextInstance*>(p_my_context), static_cast<const cContextCharacter*>(nullptr)));
                        MtVector3 frame120(cContextInterface::getNetPos(static_cast<const cContextInstance*>(pInst), static_cast<const cContextCharacter*>(nullptr)));
                        float t5 = 3000.0f;
                        float t6 = -1.0f;
                        if (nDDOMath::isInSide(frame104, frame120, t5, t6)) {
                            return isLobby;
                        } else {
                            return 2;
                        }
                    } else {
                        if (live_state == 512) {
                            if (cContextInterface::isDead(static_cast<const cContextInstance*>(pInst), static_cast<const cContextCharacter*>(nullptr), 0u)) {
                                MtVector3 frame72(cContextInterface::getNetPos(static_cast<const cContextInstance*>(p_my_context), static_cast<const cContextCharacter*>(nullptr)));
                                MtVector3 frame88(cContextInterface::getNetPos(static_cast<const cContextInstance*>(pInst), static_cast<const cContextCharacter*>(nullptr)));
                                float t10 = 3000.0f;
                                float t11 = -1.0f;
                                if (nDDOMath::isInSide(frame72, frame88, t10, t11)) {
                                    return isLobby;
                                } else {
                                    return 2;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    }
                } else {
                    return 2;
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
}

__attribute__((weak)) void sPlayerManager::applyPrologueStatus() {
    DDON_STUB("sPlayerManager::applyPrologueStatus")
    /* stub */
}

void sPlayerManager::recoveryPrologueStatus() {
    // Approximate from the ELF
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

__attribute__((weak)) void sPlayerManager::callBackItemThrowCheck(void* param) {
    DDON_STUB("sPlayerManager::callBackItemThrowCheck")
    /* stub */
}

__attribute__((weak)) void sPlayerManager::callBackItemThrowUseReq(void* param) {
}

__attribute__((weak)) u32 sPlayerManager::getAbility227Hp() const {
    DDON_STUB("sPlayerManager::getAbility227Hp")
    return {};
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

bool sPlayerManager::isEnableNewBattleFlow() const {
    return mprNewBattleFlow != nullptr;
}

const cOcdStatusParamRes* sPlayerManager::getOcdStatusParamRes(u32 OcdUID) const {
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (pHuman != nullptr) {
        return pHuman->isAbnormalConditionActive(4127u);
    } else {
        return false;
    }
}

bool sPlayerManager::isItemSealMyPlayer() const {
    // Approximate from the ELF
    if (getMyPlayer() != nullptr) {
        return getMyPlayer()->isAbnormalConditionActive(4127u);
    } else {
        return false;
    }
}

__attribute__((weak)) void sPlayerManager::callbackDeadEnemy() {
    DDON_STUB("sPlayerManager::callbackDeadEnemy")
    /* stub */
}

void sPlayerManager::registCSLoadWait(const u32 char_id) {
    // Approximate from the ELF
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

__attribute__((weak)) void sPlayerManager::updateCSLoadWait() {
    DDON_STUB("sPlayerManager::updateCSLoadWait")
    /* stub */
}

sPlayerManager* sPlayerManager::mpInstance;

inline sPlayerManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sPlayerManager::MyDTI sPlayerManager::DTI("sPlayerManager", &::sUnitManager::DTI, 432ul, 0u, 0u);

__attribute__((weak)) MtObject* sPlayerManager::MyDTI::newInstance() const {
    DDON_STUB("sPlayerManager::MyDTI::newInstance")
    return nullptr;
}

