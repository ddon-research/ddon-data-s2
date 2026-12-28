// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "cPlDeadFlow.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cState.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpOcdCtrl.h"
#include "cpStateManager.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sSoundManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPawn.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cPlDeadFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlDeadFlow::MyDTI cPlDeadFlow::DTI("cPlDeadFlow", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* cPlDeadFlow::MyDTI::newInstance() const {
    return new (16u) cPlDeadFlow;
}

cPlDeadFlow::cPlDeadFlow() {
    mRno = 0;
    mState = STATE_ALIVE;
    mpTouchPawn = nullptr;
    mItemResult = 1;
    mReviveMenuWait = false;
}

cPlDeadFlow::~cPlDeadFlow() {
}

bool cPlDeadFlow::move() {
    if (mpTouchPawn != nullptr) {
        if (!mpTouchPawn->isEnable()) {
            mpTouchPawn = nullptr;
        }
    }
    switch (mState) {
        case STATE_ALIVE:
        {
            moveAlive();
            return true;
        }
        case STATE_INJURED:
        {
            moveInjured();
            return true;
        }
        case STATE_LOST:
        {
            moveLost();
            return true;
        }
        case STATE_GAMEOVER:
        {
            return false;
        }
        default:
        {
            return true;
        }
    }
}

void cPlDeadFlow::moveAlive() {
    uHuman* pHm = sPlayerManager::getInstance()->getMyPlayer();
    switch (mRno) {
    case 0:
        if (checkPlInjured()) {
            if (sGame::getInstance()->isPlayPrologue()) {
                mReviveType = 1;
                sSoundManager::getInstance()->requestRebirth();
                pHm->callbackRespawn(false);
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(false) == 1 ||
                    (pHm->getStateLivePtr() && pHm->getStateLivePtr()->getStateNo() == cState::STATE_LOST)) {
                    mState = STATE_LOST;
                    mRno = 0;
                    pHm->getContextInterface().setLostTimer(0.0f);
                } else {
                    if (pHm->getActMgrPtr()->getActionNo() == nHuman::ACT_STONE_LOST || pHm->getActMgrPtr()->getActionNo() == nHuman::ACT_GOLD_LOST ||
                        pHm->getActMgrPtr()->getActionNo() == nHuman::ACT_STONE_LOST_WARP || pHm->getActMgrPtr()->getActionNo() == nHuman::ACT_GOLD_LOST_WARP) {
                        pHm->getContextInterface().setLostTimer(0.0f);
                    }
                    if (pHm->getActMgrPtr()->getActionNo() == nHuman::ACT_EROSION_LOST || pHm->getActMgrPtr()->getActionNo() == nHuman::ACT_EROSION_LOST_WARP) {
                        pHm->getContextInterface().setLostTimer(0.0f);
                    }
                    mState = STATE_INJURED;
                    mRno = 0;
                }
                sSoundManager::getInstance()->requestPlDeath();
            }
        } else if (mpTouchPawn && mpTouchPawn->isPawn() && mpTouchPawn->getTouchType() == nDDOModel::TOUCH_REVIVE) {
            sMenu::getInstance()->getMenuPawnRevive()->initPawnRevive(0);
            mRno = 1;
        }
        break;
    case 1: {
        uPawn* pPawn = mpTouchPawn && mpTouchPawn->isPawn() ? static_cast<uPawn*>(mpTouchPawn) : nullptr;
        switch (sMenu::getInstance()->getMenuPawnRevive()->movePawnRevive(pPawn, mReviveType)) {
        case nMenu::MENU_RET_SUCCESS: {
            uPawn* pPawn = static_cast<uPawn*>(mpTouchPawn);
            if (pPawn && pPawn->isEnable()) {
                pPawn->callbackRespawn(false);
                if (mReviveType == 1) {
                    cpOcdCtrl* pOcdCtrl = pPawn->getOcdCtrl();
                    if (pOcdCtrl) {
                        pOcdCtrl->reqOcdApplyForce(nObjCondition::OCD_HUMAN_GOLD_STONE_BUFF, nObjCondition::OCD_REASON_NONE, -1.0f);
                    }
                    pPawn->getContextInterface().setIsGutsDisable(false);
                }
                pPawn->getContextInterface().setReviveType(0);
            }
            resetTouchPawn();
            mRno = 0;
            break;
        }
        case nMenu::MENU_RET_EXIT:
            mRno = 0;
            resetTouchPawn();
            break;
        default:
            if (!sMenu::getInstance()->getMenuPawnRevive()->isBusy()) {
                if (!mpTouchPawn || !pHm) {
                    mRno = 0;
                } else if (checkPlInjured()) {
                    mRno = 0;
                } else if (mpTouchPawn->getStateLivePtr()) {
                    if (mpTouchPawn->getStateLivePtr()->getStateNo() != cState::STATE_LOST) {
                        mRno = 0;
                    } else if (nDDOMath::getLengthXZ(mpTouchPawn->getWorldPos(), pHm->getWorldPos()) > 400.0f) {
                        mRno = 0;
                    }
                } else {
                    mRno = 0;
                }
                if (mRno == 0) {
                    resetTouchPawn();
                }
            }
            break;
        }
        break;
    }
    }
}

void cPlDeadFlow::moveInjured() {
    if (mRno == 1) {
        uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
        if (t0 != nullptr) {
            if (t0->isEnable()) {
                if (t0->mGuardComponent.mpStateLive != nullptr) {
                    if (cContextInterface::isRescue(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter)) {
                        mState = STATE_ALIVE;
                        mRno = 0;
                        sSoundManager::getInstance()->mbHelp = true;
                    } else {
                        if (sMenu::getInstance()->mPlDeadMenu.movePlDeadMenu() != nMenu::MENU_RET_EXIT) {
                            if (t0->getStateLivePtr()->getStateNo() == 514) {
                                mState = STATE_LOST;
                                mRno = 0;
                                cContextInterface::setLostTimer(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, 0.0f);
                            } else {
                                if (t0->getStateLivePtr()->getStateNo() != 513) {
                                    mState = STATE_ALIVE;
                                    mRno = 0;
                                }
                            }
                        } else {
                            mState = STATE_LOST;
                            mRno = 0;
                            cContextInterface::setLostTimer(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, 0.0f);
                        }
                    }
                } else {
                    mRno = 0;
                }
            } else {
                mRno = 0;
            }
        } else {
            mRno = 0;
        }
    } else {
        if (mRno == 0) {
            mRno = 1;
            (sMenu::mpInstance)->mPlDeadMenu.cMenuPlDeadMenu::initPlDeadMenu();
        }
    }
}

void cPlDeadFlow::moveLost() {
    enum {
        MOVE_LOST_RNO_STATE_WAIT = 0, MOVE_LOST_RNO_INIT = 1,
        MOVE_LOST_RNO_MENU = 2, MOVE_LOST_RNO_REVIVE_WAIT = 3,
        MOVE_LOST_RNO_REVIVE = 4, MOVE_LOST_RNO_LOST_END = 5,
        MOVE_LOST_RNO_GAMEOVER = 6
    };
    switch (mRno) {
    case MOVE_LOST_RNO_STATE_WAIT:
        if (mReviveMenuWait) {
            mReviveMenuWait = false;
            break;
        }
        mRno = MOVE_LOST_RNO_INIT;
    case MOVE_LOST_RNO_INIT:
        mRno = MOVE_LOST_RNO_MENU;
        sMenu::getInstance()->getMenuPawnRevive()->initPawnRevive(1);
        break;
    case MOVE_LOST_RNO_MENU: {
        uHuman* pHm = sPlayerManager::getInstance()->getMyPlayer();
        if (pHm && pHm->isEnable() && pHm->mpItemBag) {
            if (sMenu::getInstance()->getMenuPawnRevive()->movePawnRevive(pHm, mReviveType) == nMenu::MENU_RET_SUCCESS) {
                if (mReviveType == 0) {
                    pHm->callbackLostEnd(false);
                    mRno = MOVE_LOST_RNO_LOST_END;
                } else {
                    mRno = MOVE_LOST_RNO_REVIVE;
                }
            } else if (pHm->getStateLivePtr()) {
                const cState* pState = pHm->getStateLivePtr()->getCurrentState();
                if (pState && pState->getDTI() == cStateLiveLost::DTI) {
                    if (!sMenu::getInstance()->getMenuPawnRevive()->isBusy()) {
                        const cStateLiveLost* pStateLiveLost = static_cast<const cStateLiveLost*>(pState);
                        if (pStateLiveLost->mTimer <= 0.0f) {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqCharacterPenaltyRevive(0);
                            pHm->callbackLostEnd(false);
                            mRno = MOVE_LOST_RNO_LOST_END;
                        }
                    }
                } else {
                    mRno = MOVE_LOST_RNO_GAMEOVER;
                }
            }
        } else {
            mRno = MOVE_LOST_RNO_GAMEOVER;
        }
        break;
    }
    case MOVE_LOST_RNO_REVIVE:
        mState = STATE_ALIVE;
        mRno = 0;
        sSoundManager::getInstance()->requestRebirth();
        {
            uHuman* pHm = sPlayerManager::getInstance()->getMyPlayer();
            if (pHm && pHm->isEnable()) {
                pHm->callbackRespawn(false);
                if (mReviveType == 1) {
                    cpOcdCtrl* pOcdCtrl = pHm->getOcdCtrl();
                    if (pOcdCtrl) {
                        pOcdCtrl->reqOcdApplyForce(nObjCondition::OCD_HUMAN_GOLD_STONE_BUFF, nObjCondition::OCD_REASON_NONE, -1.0f);
                    }
                    pHm->getContextInterface().setIsGutsDisable(false);
                }
                cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
                if (pContext) {
                    cContextInterface::setReviveType(pContext, 0);
                }
            }
        }
        if (mReviveType == 2) {
            MT_CHAR tmpMsg[10];
            snprintf(tmpMsg, 10, "%d", sGame::getInstance()->getReviveStock());
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x43), 0, tmpMsg, nullptr, 0, 0, true);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestAward(5);
        }
        break;
    case MOVE_LOST_RNO_LOST_END: {
        uHuman* pHm = sPlayerManager::getInstance()->getMyPlayer();
        if (pHm && pHm->isEnable() && pHm->getActMgrPtr() && pHm->getActMgrPtr()->isEndAction()) {
            mRno = MOVE_LOST_RNO_GAMEOVER;
        }
        break;
    }
    case MOVE_LOST_RNO_GAMEOVER: {
        uHuman* pHm = sPlayerManager::getInstance()->getMyPlayer();
        if (pHm && pHm->isEnable()) {
            cpOcdCtrl* pOcdCtrl = pHm->getOcdCtrl();
            if (pOcdCtrl) {
                if (pOcdCtrl->isOcdActive(nObjCondition::OCD_BAD_STONE)) { pOcdCtrl->reqOcdCure(nObjCondition::OCD_BAD_STONE); }
                if (pOcdCtrl->isOcdActive(nObjCondition::OCD_BAD_GOLD)) { pOcdCtrl->reqOcdCure(nObjCondition::OCD_BAD_GOLD); }
                if (pOcdCtrl->isOcdActive(nObjCondition::OCD_BAD_EROSION_LVMAX)) { pOcdCtrl->reqOcdCure(nObjCondition::OCD_BAD_EROSION_LVMAX); }
            }
        }
        mState = STATE_GAMEOVER;
        mRno = 0;
        break;
    }
    }
}

void cPlDeadFlow::moveWait() {
    if (mpTouchPawn != nullptr) {
        if (!mpTouchPawn->isEnable()) {
            mpTouchPawn = nullptr;
        }
    }
    if (mState != STATE_LOST) {
        if (mState == STATE_INJURED) {
            if (mRno == 1) {
                sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mPlDeadMenu));
            }
        } else {
            if (mState == STATE_ALIVE) {
                if (mRno == 1) {
                    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mPawnRevive));
                }
            }
        }
    } else {
        if (mRno == 2) {
            sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mPawnRevive));
        }
    }
}

bool cPlDeadFlow::isMovePwanReviveMenu() {
    return (mState == STATE_ALIVE) && (mRno == 1);
}

bool cPlDeadFlow::isMovePlDeadFlow() {
    return mState != STATE_ALIVE;
}

const MtDTI& cPlDeadFlow::getDTI() const {
    return cPlDeadFlow::DTI;
}

