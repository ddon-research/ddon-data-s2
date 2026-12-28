// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "cState.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpReturnTerritory.h"
#include "cpScrCollision.h"
#include "cpStateManager.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cStateInfo::MyDTI::newInstance() const {
    return new (16u) cStateInfo;
}

void* cStateInfo::operator new(size_t sz, u32 align) {
    return cStateInfo::getAllocator()->memAlloc(sz, align, cStateInfo::DTI.getID());
}

MtObject* cState::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* cStateAction::MyDTI::newInstance() const {
    return new (16u) cStateAction;
}

MtObject* cStateActClutch::MyDTI::newInstance() const {
    return new (16u) cStateActClutch;
}

MtObject* cStateActCatch::MyDTI::newInstance() const {
    return new (16u) cStateActCatch;
}

MtObject* cStateActClutched::MyDTI::newInstance() const {
    return new (16u) cStateActClutched;
}

MtObject* cStateActCaught::MyDTI::newInstance() const {
    return new (16u) cStateActCaught;
}

MtObject* cStateLive::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* cStateLiveAlive::MyDTI::newInstance() const {
    return new (16u) cStateLiveAlive;
}

MtObject* cStateLiveInjured::MyDTI::newInstance() const {
    return new (16u) cStateLiveInjured;
}

MtObject* cStateLiveLost::MyDTI::newInstance() const {
    return new (16u) cStateLiveLost;
}

MtObject* cStateLiveLostEnd::MyDTI::newInstance() const {
    return new (16u) cStateLiveLostEnd;
}

MtObject* cStateLiveRespawn::MyDTI::newInstance() const {
    return new (16u) cStateLiveRespawn;
}

MtObject* cStateLiveReturnTerritory::MyDTI::newInstance() const {
    return new (16u) cStateLiveReturnTerritory;
}

MtObject* cStateDamage::MyDTI::newInstance() const {
    return new (16u) cStateDamage;
}

MtObject* cStateCondition::MyDTI::newInstance() const {
    return new (16u) cStateCondition;
}

cState::cState() {
    mpModel = nullptr;
    mStateNo = -1;
    mNextState = -1;
}

cState::~cState() {
}

void cState::init() {
}

void cState::move() {
}

void cState::final() {
}

void cState::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStateNo", &mStateNo, 0u, 0u);
}

MtUI* cState::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

cStateAction::cStateAction() {
    mDefaultShrinkAction = 0xFFFFFFFF;
    mDefaultFallAction = 0xFFFFFFFF;
    mDefaultBlowAction = 0xFFFFFFFF;
    mDefaultEndAction = 0xFFFFFFFF;
    mDefaultLandAction = 0xFFFFFFFF;
}

void cStateAction::createProperty(MtPropertyList& s) {
    cState::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultEndAction", &mDefaultEndAction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultLandAction", &mDefaultLandAction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultFallAction", &mDefaultFallAction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultBlowAction", &mDefaultBlowAction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultShrinkAction", &mDefaultShrinkAction, 0u, 0u);
}

void cStateActClutch::init() {
}

void cStateActClutch::move() {
    uDDOModel* pTgt = mpModel->getTarget();
    if (mpModel->isMaster()) {
        if (pTgt != nullptr) {
            if (pTgt->isEnable()) {
                if (pTgt->getCatchCtrlPtr() != nullptr) {
                    u8 t0 = pTgt->getCatchCtrlPtr()->mCatchType;
                    if (pTgt->getCatchCtrlPtr()->checkCatch(t0, mpModel->getUnitParam())) {
                        mpModel->getCatchCtrlPtr()->setCatch(t0, pTgt->getUnitParam());
                    }
                }
            }
        }
    }
}

void cStateActClutch::final() {
    if (mpModel->isMaster()) {
        if (getNextState() != STATE_CATCH && getNextState() != STATE_BRING_OBJECT && getNextState() != STATE_JOB05_CS_08) {
            if (mpModel->getCatchCtrlPtr() != nullptr) {
                mpModel->getCatchCtrlPtr()->setFailed();
            }
        }
    }
}

void cStateActCatch::init() {
    mCaughtUid = 0;
    if (mpModel->getTarget() == nullptr) {
        return;
    }
    cpObjCollisionBase* t0 = mpModel->mGuardComponent.mpObjCollision;
    t0->mGripAttackOnly.add(mpModel->getTarget());
    mCaughtUid = mpModel->getTarget()->getUnitParam();
}

void cStateActCatch::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 0x800000ul;
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    if (!mpModel->getCatchCtrlPtr()->checkCancel()) {
        return;
    }
    mpModel->getCatchCtrlPtr()->setCancel();
}

void cStateActCatch::final() {
    uDDOModel* pCatch = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(mCaughtUid));
    if (pCatch != nullptr) {
        if (mpModel->getObjCollisionPtr() != nullptr) {
            mpModel->getObjCollisionPtr()->mGripAttackOnly.remove(pCatch);
        }
    }
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getCatchCtrlPtr()->forceCancel();
}

void cStateActClutched::init() {
}

void cStateActClutched::move() {
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    if (mpModel->getCatchCtrlPtr()->checkCaught()) {
        mpModel->getCatchCtrlPtr()->setCaught();
    } else {
        if (mpModel->getCatchCtrlPtr()->checkEscape()) {
            mpModel->getCatchCtrlPtr()->setEscape();
        }
    }
}

void cStateActClutched::final() {
    if (mNextState == 265) {
        return;
    }
    if (mpModel->isMaster()) {
        if (mpModel->getCatchCtrlPtr()->checkEscape()) {
            mpModel->getCatchCtrlPtr()->setEscape();
        } else {
            if (mpModel->getCatchCtrlPtr() != nullptr) {
                mpModel->getCatchCtrlPtr()->forceEscape();
            }
        }
    } else {
        if (mpModel->getCatchCtrlPtr() != nullptr) {
            mpModel->getCatchCtrlPtr()->forceEscape();
        }
    }
}

void cStateActCaught::init() {
    setConstrain();
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getCatchCtrlPtr()->setBeardownEffectiveTimer();
    mpModel->getCatchCtrlPtr()->setLeverGachaPoint();
    mpModel->getCatchCtrlPtr()->setDispCheck();
}

void cStateActCaught::setConstrain() {
    mpModel->getCatchCtrlPtr()->setConstrain();
    mCaughtUid = 0;
    uDDOModel* pCatch = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(mpModel->getCatchCtrlPtr()->mCaughtInfo.getCatchUid()));
    if (pCatch != nullptr) {
        if (pCatch->isEnable()) {
            if (mpModel->getObjCollisionPtr() != nullptr) {
                if (!mpModel->getObjCollisionPtr()->mIgnorePush.find(pCatch)) {
                    mpModel->mGuardComponent.mpObjCollision->mIgnorePush.add(pCatch);
                }
                if (!mpModel->mGuardComponent.mpObjCollision->mGripAttackOnly.find(pCatch)) {
                    mpModel->mGuardComponent.mpObjCollision->mGripAttackOnly.add(pCatch);
                }
                mCaughtUid = mpModel->getCatchCtrlPtr()->mCaughtInfo.getCatchUid();
            }
        }
    }
    mpModel->getScrCollisionPtr()->mIsSleep = true;
}

void cStateActCaught::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 0x800000ul;
    setConstrain();
    if (mpModel->getCatchCtrlPtr() != nullptr) {
        mpModel->getCatchCtrlPtr()->updateBeardownEffectiveTimer();
        mpModel->getCatchCtrlPtr()->updateLeverGacha();
    }
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    if (!mpModel->getCatchCtrlPtr()->checkEscape()) {
        return;
    }
    mpModel->getCatchCtrlPtr()->setEscape();
}

void cStateActCaught::final() {
    if (mpModel->getCatchCtrlPtr() != nullptr) {
        mpModel->getCatchCtrlPtr()->forceEscape();
    }
    releaseConstrain();
    cContextInterface& pInterface = mpModel->getContextInterface();
    if (mpModel->isMaster()) {
        pInterface.setNetPos(mpModel->getWorldPos());
        pInterface.setNetDir(mpModel->getAngle().y);
    } else {
        mpModel->setPos(pInterface.getNetPos());
        mpModel->setAngle(pInterface.getNetDir());
    }
    mpModel->setFinalAngleY(pInterface.getNetDir(), 3.141593f);
}

void cStateLiveInjured::init() {
    mRno = 0;
    mActionSwitch = false;
    mNeedRespawnTimer = 0.0f;
    mMaxRespawnTimer = 0.0f;
    mTimerRate = 1.0f;
    if (mpModel->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpModel);
        if (!pHuman->isHumanEnemy()) {
            if (mpModel->getOcdCtrlPtr() != nullptr) {
                if (!mpModel->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_STONE) &&
                    !mpModel->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LVMAX) &&
                    !mpModel->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_GOLD)) {
                    if (!mpModel->mIsNpc) {
                        mpModel->setTouchType(nDDOModel::TOUCH_RESCUE);
                    }
                }
            }
        }
        if (mpModel->isMaster()) {
            cContextInterface& pInterface = pHuman->getContextInterface();
            pInterface.setIsInjured(true);
            cContextPlayerInfo* pInfo = pHuman->getContextPlayerInfo();
            if (pInfo != nullptr) {
                if (!mpModel->isHumanEnemy()) {
                    pInterface.setLostTimer(static_cast<f32>(pInfo->getLostPower()) * 30.0f);
                    s32 msgNo = -1;
                    MtString charName;
                    cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pInterface.getFirstName(), pInterface.getLastName(), nullptr);
                    if (mpModel->isMyPlayer()) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendCharacterDownNotice();
                        msgNo = 0x19;
                    } else if (mpModel->isPawn()) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendPawnDownNotice(pInterface.getPawnId());
                        msgNo = 0x1b;
                    }
                    if (msgNo >= 0) {
                        sChat::getInstance()->addMessage(
                            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), msgNo),
                            sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
                            nullptr,
                            true,
                            charName.ptr(),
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
                } else {
                    pInterface.setLostTimer(static_cast<f32>(pInfo->getLostPower()) * 0.0f);
                }
            }
        }
        for (s8 i = 0; i < MAX_PLAYER; ++i) {
            mUniqueId[i] = 0;
        }
        if (mpModel->isMaster()) {
            cContextPlayerInfo* pInfo = pHuman->getContextPlayerInfo();
            if (pInfo != nullptr) {
                mNeedRespawnTimer = MAX_GAGE;
                mMaxRespawnTimer = MAX_GAGE;
            }
        } else {
            mNeedRespawnTimer = MAX_GAGE;
            mMaxRespawnTimer = MAX_GAGE;
        }
        mIsRescuing = false;
        pHuman->offCanShlConst();
    }
}

__attribute__((weak)) void cStateLiveInjured::move() {
    DDON_STUB("cStateLiveInjured::move")
    /* stub */
}

void cStateLiveInjured::checkAbility() {
    for (unsigned int i0_9 = 0; i0_9 != 8; i0_9 = i0_9 + 1u) {
        if (mUniqueId.elems[i0_9] != 0) {
            uBaseModel* pUnit = sSetManager::getInstance()->getLayoutUnit(mUniqueId.elems[i0_9]);
            if (pUnit != nullptr) {
                if (pUnit->isEnable()) {
                    if (static_cast<uDDOModel*>(pUnit)->isHuman()) {
                        if (static_cast<uHuman*>(pUnit)->getContextPlayerInfo() != nullptr) {
                            s32 frame60;
                            s32 frame64;
                            if (static_cast<uHuman*>(pUnit)->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0055, frame60, frame64, 0u)) {
                                mpModel->catchAbnormalCondition(1u, static_cast<float>(frame64), nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                            }
                            s32 frame68;
                            s32 frame72;
                            if (static_cast<uHuman*>(pUnit)->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0056, frame68, frame72, 0u)) {
                                mpModel->catchAbnormalCondition(3u, static_cast<float>(frame72), nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                            }
                            s32 frame76;
                            s32 frame80;
                            if (static_cast<uHuman*>(pUnit)->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0057, frame76, frame80, 0u)) {
                                mpModel->catchAbnormalCondition(2u, static_cast<float>(frame80), nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                            }
                            s32 frame84;
                            s32 frame88;
                            if (static_cast<uHuman*>(pUnit)->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0058, frame84, frame88, 0u)) {
                                mpModel->catchAbnormalCondition(4u, static_cast<float>(frame88), nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                            }
                            s32 frame92;
                            s32 frame96;
                            if (static_cast<uHuman*>(pUnit)->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0059, frame92, frame96, 0u)) {
                                mpModel->catchAbnormalCondition(18u, static_cast<float>(frame96), nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                            }
                            s32 frame100;
                            s32 frame104;
                            if (static_cast<uHuman*>(pUnit)->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0424, frame100, frame104, 0u)) {
                                mpModel->catchAbnormalCondition(19u, static_cast<float>(frame104), nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
                            }
                        }
                    }
                }
            }
        }
    }
}

f32 cStateLiveInjured::checkIsInjured() {
    mIsRescuing = false;
    s8 count = 0;
    for (s8 i = 0; i < MAX_PLAYER; i++) {
        if (mUniqueId[i] != 0) {
            uHuman* pTgt = static_cast<uHuman*>(sSetManager::getInstance()->getLayoutUnit(mUniqueId[i]));
            if (pTgt != nullptr) {
                u32 actno = pTgt->getActMgrPtr()->getActionNo();
                if (pTgt->isRescuing()) {
                    count++;
                    mIsRescuing = true;
                } else {
                    mUniqueId[i] = 0;
                }
            }
        }
    }
    uHuman* pHu = static_cast<uHuman*>(mpModel);
    if (pHu != nullptr && pHu->getActMgrPtr() != nullptr) {
        u32 myActNo = pHu->getActMgrPtr()->getActionNo();
        if (count > 0 && !mActionSwitch) {
            if (myActNo == nHuman::ACT_INJURED_START || myActNo == nHuman::ACT_INJURED_LOOP) {
                mActionSwitch = true;
                pHu->getActionRequestPtr()->setEndAction(nHuman::ACT_INJURED_LOOP_NEXT);
                pHu->getActionRequestPtr()->reqEndAction();
            }
        } else if (count == 0 && mActionSwitch && myActNo == nHuman::ACT_INJURED_LOOP_NEXT) {
            mActionSwitch = false;
            pHu->getActionRequestPtr()->setEndAction(nHuman::ACT_INJURED_LOOP);
            pHu->getActionRequestPtr()->reqEndAction();
        }
    }
    f32 result = 0.0f;
    if (pHu != nullptr) {
        switch (count) {
        case 0:
            break;
        case 1:
            result = pHu->getComAdjustParam(61);
            break;
        case 2:
            result = pHu->getComAdjustParam(62);
            break;
        default:
            result = pHu->getComAdjustParam(63);
            break;
        }
    }
    return result / 30.0f * sMain::getInstance()->getDeltaTime() * mTimerRate;
}

void cStateLiveInjured::final() {
    mpModel->clearTouchType(nDDOModel::TOUCH_NONE);
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    if (!pHuman->uDDOModel::mIsHuman) {
        return;
    }
    pHuman->mIsCanShlConst = true;
}

void cStateLiveInjured::addInjurePlayer(u32 newId) {
    for (s8 i = 0; i < MAX_PLAYER; i++) {
        if (mUniqueId[i] == newId) {
            return;
        }
    }
    for (s8 i = 0; i < MAX_PLAYER; i++) {
        if (mUniqueId[i] == 0) {
            uHuman* pTgt = static_cast<uHuman*>(sSetManager::getInstance()->getLayoutUnit(newId));
            if (pTgt != nullptr) {
                pTgt->setIsRescuing(true);
            }
            mUniqueId[i] = newId;
            break;
        }
    }
}

__attribute__((weak)) void cStateLiveLost::init() {
    DDON_STUB("cStateLiveLost::init")
    /* stub */
}

void cStateLiveLost::move() {
    if (mTimer >= 0.0f) {
        f32 subTime = sMain::getInstance()->getDeltaTime();
        f32 oldTimer = mTimer;
        mTimer -= subTime;
        if (mTimer < 0.0f) {
            mTimer = 0.0f;
            if (mpModel->isMaster()) {
                if (mpModel->isPawn() || mpModel->isHumanEnemy()) {
                    mpModel->callbackLostEnd(false);
                }
            }
        } else if (mpModel->isMyPlayer() && oldTimer > 900.0f && mTimer <= 900.0f) {
            if (!sGame::getInstance()->getReviveStock()) {
                MT_CHAR tmpMessage[10];
                snprintf(tmpMessage, 10, "%d", 30);
                sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 2), 20, nullptr, true, tmpMessage, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            }
        }
    }
}

void cStateLiveLost::final() {
    mpModel->clearTouchType(nDDOModel::TOUCH_NONE);
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    if (!pHuman->uDDOModel::mIsHuman) {
        return;
    }
    pHuman->mIsCanShlConst = true;
}

void cStateLiveLostEnd::init() {
    sGame::getInstance()->reqPawnTalkLost(mpModel);
}

void cStateLiveLostEnd::move() {
    if (!mpModel->mIsPawn) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    if (!mpModel->getActMgrPtr()->isEndAction()) {
        return;
    }
    sGame::getInstance()->lostPawn(mpModel);
}

void cStateLiveLostEnd::final() {
}

void cStateLiveRespawn::init() {
    if (mpModel->isMaster()) {
        cContextInterface& pInterface = mpModel->getContextInterface();
        bool is_skip_lost_num = false;
        if (mpModel->isPawn()) {
            is_skip_lost_num = pInterface.isIsInstantDead();
        }
        pInterface.setIsDead(false, 0);
        pInterface.setIsInjured(false);
        pInterface.setIsLost(false);
        pInterface.setIsRescue(false);
        pInterface.setIsInstantDead(false);
        if (mpModel->isHuman() && !is_skip_lost_num) {
            uHuman* pHuman = static_cast<uHuman*>(mpModel);
            cContextPlayerInfo* pInfo = pHuman->getContextPlayerInfo();
            if (pInfo != nullptr) {
                pInfo->subLostNum();
            }
        }
        s32 msgNo;
        if (mpModel->isMyPlayer()) {
            msgNo = 31;
        } else if (mpModel->isPawn()) {
            msgNo = 33;
        } else {
            return;
        }
        MtString charName;
        cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pInterface.getFirstName(), pInterface.getLastName(), nullptr);
        sChat::getInstance()->addMessage(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), msgNo),
            20,
            nullptr,
            true,
            charName.ptr(),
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
}

void cStateLiveRespawn::move() {
}

void cStateLiveRespawn::final() {
    mpModel->clearTouchType(nDDOModel::TOUCH_NONE);
}

void cStateLiveReturnTerritory::init() {
    if (!mpModel->mIsCharacter) {
        return;
    }
    cpReturnTerritory* pRetTerri = reinterpret_cast<cpReturnTerritory*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 9440));
    if (pRetTerri == nullptr) {
        return;
    }
    pRetTerri->mIsIntoReturn = true;
    pRetTerri->mReturnTerritoryTimer = 0.0f;
    pRetTerri->mReturnTerritoryLimitTime = pRetTerri->referenceLimitTimer();
}

void cStateLiveReturnTerritory::move() {
    // workaround
    enum {
        ACT_RETURN_TERRITORY_WARP = 62,
    };
    mpModel->addInvType(nObjCollision::INV_TYPE_SUPER_ARMOR);
    mpModel->addInvType(nObjCollision::INV_TYPE_NO_DAMAGE);
    if (mStateRno == 0) {
        mStateRno = 1;
    } else if (mpModel->isCharacter()) {
        uCharacter* pChar = static_cast<uCharacter*>(mpModel);
        if (pChar != nullptr && pChar->mpReturnTerritory != nullptr) {
            if (pChar->isMaster()) {
                if (pChar->mpReturnTerritory->isArrivalHomePoint()) {
                    cContextInterface& pInterface = pChar->getContextInterface();
                    pInterface.setStateLive(cState::STATE_ALIVE);
                    pChar->getStateLivePtr()->setState(cState::STATE_ALIVE);
                } else if (pChar->mpReturnTerritory->isTimeLimit()) {
                    if (pChar->isEnemy()) {
                        pChar->getActionRequestPtr()->requestAction(ACT_RETURN_TERRITORY_WARP);
                    } else if (pChar->isHumanEnemy()) {
                        pChar->getActionRequestPtr()->requestAction(nHuman::ACT_HUMAN_RETURN_TERRITORY_WARP);
                    }
                }
            } else {
                cContextInterface& pInterface = pChar->getContextInterface();
                u32 state = pInterface.getStateLive();
                if (state == cState::STATE_ALIVE) {
                    pChar->getStateLivePtr()->setState(cState::STATE_ALIVE);
                }
            }
        }
    }
}

void cStateLiveReturnTerritory::final() {
}

void cStateLiveReturnTerritory::createProperty(MtPropertyList& s) {
    cState::createProperty(s);
}

const MtDTI& cState::getDTI() const {
    return cState::DTI;
}

const MtDTI& cStateAction::getDTI() const {
    return cStateAction::DTI;
}

const MtDTI& cStateActClutch::getDTI() const {
    return cStateActClutch::DTI;
}

const MtDTI& cStateActCatch::getDTI() const {
    return cStateActCatch::DTI;
}

const MtDTI& cStateActClutched::getDTI() const {
    return cStateActClutched::DTI;
}

const MtDTI& cStateActCaught::getDTI() const {
    return cStateActCaught::DTI;
}

const MtDTI& cStateLiveInjured::getDTI() const {
    return cStateLiveInjured::DTI;
}

const MtDTI& cStateLiveLost::getDTI() const {
    return cStateLiveLost::DTI;
}

const MtDTI& cStateLiveLostEnd::getDTI() const {
    return cStateLiveLostEnd::DTI;
}

const MtDTI& cStateLiveRespawn::getDTI() const {
    return cStateLiveRespawn::DTI;
}

const MtDTI& cStateLiveReturnTerritory::getDTI() const {
    return cStateLiveReturnTerritory::DTI;
}

const MtDTI& cStateCondition::getDTI() const {
    return cStateCondition::DTI;
}

const MtDTI& cStateDamage::getDTI() const {
    return cStateDamage::DTI;
}

const MtDTI& cStateLiveAlive::getDTI() const {
    return cStateLiveAlive::DTI;
}

const MtDTI& cStateInfo::getDTI() const {
    return cStateInfo::DTI;
}

inline cStateInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateInfo::MyDTI cStateInfo::DTI("cStateInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline cState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cState::MyDTI cState::DTI("cState", &::MtObject::DTI, 24ul, 0u, 1u);

inline cStateAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateAction::MyDTI cStateAction::DTI("cStateAction", &::cState::DTI, 48ul, 0u, 0u);

inline cStateActClutch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActClutch::MyDTI cStateActClutch::DTI("cStateActClutch", &::cStateAction::DTI, 48ul, 0u, 0u);

inline cStateActCatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActCatch::MyDTI cStateActCatch::DTI("cStateActCatch", &::cStateAction::DTI, 48ul, 0u, 0u);

inline cStateActClutched::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActClutched::MyDTI cStateActClutched::DTI("cStateActClutched", &::cStateAction::DTI, 48ul, 0u, 0u);

inline cStateActCaught::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActCaught::MyDTI cStateActCaught::DTI("cStateActCaught", &::cStateAction::DTI, 48ul, 0u, 0u);

inline cStateLive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateLive::MyDTI cStateLive::DTI("cStateLive", &::cState::DTI, 24ul, 0u, 1u);

inline cStateLiveAlive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateLiveAlive::MyDTI cStateLiveAlive::DTI("cStateLiveAlive", &::cStateLive::DTI, 24ul, 0u, 0u);

inline cStateLiveInjured::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateLiveInjured::MyDTI cStateLiveInjured::DTI("cStateLiveInjured", &::cStateLive::DTI, 80ul, 0u, 0u);

inline cStateLiveLost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateLiveLost::MyDTI cStateLiveLost::DTI("cStateLiveLost", &::cStateLive::DTI, 32ul, 0u, 0u);

inline cStateLiveLostEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateLiveLostEnd::MyDTI cStateLiveLostEnd::DTI("cStateLiveLostEnd", &::cStateLive::DTI, 24ul, 0u, 0u);

inline cStateLiveRespawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateLiveRespawn::MyDTI cStateLiveRespawn::DTI("cStateLiveRespawn", &::cStateLive::DTI, 24ul, 0u, 0u);

inline cStateLiveReturnTerritory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateLiveReturnTerritory::MyDTI cStateLiveReturnTerritory::DTI("cStateLiveReturnTerritory", &::cStateLive::DTI, 32ul, 0u, 0u);

inline cStateDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateDamage::MyDTI cStateDamage::DTI("cStateDamage", &::cState::DTI, 24ul, 0u, 0u);

inline cStateCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateCondition::MyDTI cStateCondition::DTI("cStateCondition", &::cState::DTI, 24ul, 0u, 0u);

