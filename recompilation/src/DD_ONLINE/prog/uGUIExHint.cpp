// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIExHint.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpStateManager.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nFlag.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGaugeEnemy.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static bool IsEnemyShakeSign();
static bool IsEnemyResetSign();
static bool IsPlayerLeverGachaTiming();
static bool IsPlayerShakeTiming();

inline uGUIExHint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIExHint::MyDTI uGUIExHint::DTI("uGUIExHint", &::uGUIBase::DTI, 2288ul, 0u, 0u);

uGUIExHint* uGUIExHint::mpInstance;

MtObject* uGUIExHint::MyDTI::newInstance() const {
    return new (16u) uGUIExHint;
}

__attribute__((weak)) void uGUIExHint::Move() {
    DDON_STUB("uGUIExHint::Move")
    /* stub */
}

uGUIExHint::~uGUIExHint() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIExHint::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_EX_HINT_GUI"), 129u, 1430107465l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_EX_HINT_GMD", 0u);
}

void uGUIExHint::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    mpINST_msg_hint = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    mpOBJ_msg_hint_m_hint = static_cast<cGUIObjMessage*>(getObjectFromId(3u, 2u));
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateInit);
}

void uGUIExHint::updateInit() {
    updateMessage();
    cGUIUtility::setSequenceId(mpINST_msg_hint, 2, true);
    setNextFunc(&uGUIExHint::updateMain);
}

void uGUIExHint::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIExHint::updateExit() {
    end();
}

void uGUIExHint::updateMain() {
    updateMessage();
    const u32 seq_id = cGUIUtility::getSequenceId(mpINST_msg_hint);
    switch (seq_id) {
    case 2:
        if (mpINST_msg_hint != nullptr && isAnimationEnd(mpINST_msg_hint)) {
            cGUIUtility::setSequenceId(mpINST_msg_hint, 1, true);
        }
        break;
    case 1:
        if (mRequestMsgId == 4) {
            cGUIUtility::setSequenceId(mpINST_msg_hint, 3, true);
        }
        break;
    case 3:
        if (mRequestMsgId != 4) {
            cGUIUtility::setSequenceId(mpINST_msg_hint, 1, true);
        } else if (mpINST_msg_hint != nullptr && isAnimationEnd(mpINST_msg_hint)) {
            setNextFunc(&uGUIExHint::updateExit);
        }
        break;
    }
}

const MtDTI& uGUIExHint::getDTI() const {
    return uGUIExHint::DTI;
}

static __attribute__((used)) bool IsEnemyShakeSign() {
    uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
    if (t0 != nullptr) {
        if (t0->isEnable()) {
            if (t0->getStateActionPtr() != nullptr) {
                if (t0->getStateActionPtr()->getStateNo() == 260) {
                    uDDOModel* t1 = t0->getClimbEnemy();
                    if (t1 != nullptr) {
                        if (t1->isEnable()) {
                            if (t1->mIsEnemy) {
                                return static_cast<uEnemy*>(t1)->isShakeSign();
                            }
                        }
                    }
                    return false;
                }
            }
        }
    }
    return false;
}

static __attribute__((used)) bool IsEnemyResetSign() {
    uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
    if (t0 != nullptr) {
        if (t0->isEnable()) {
            if (t0->getStateActionPtr() != nullptr) {
                if (t0->getStateActionPtr()->getStateNo() == 260) {
                    uEnemy* const enemy = static_cast<uEnemy*>(t0->getClimbEnemy());
                    if (enemy != nullptr) {
                        if (enemy->isEnable()) {
                            if (enemy->uDDOModel::mIsEnemy) {
                                return enemy->isResetSign();
                            }
                        }
                    }
                    return false;
                }
            }
        }
    }
    return false;
}

static __attribute__((used)) bool IsPlayerLeverGachaTiming() {
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        if (sPlayerManager::getInstance()->getMyPlayer()->isEnable()) {
            if (sPlayerManager::getInstance()->getMyPlayer()->getActMgrPtr() != nullptr) {
                return sPlayerManager::getInstance()->getMyPlayer()->getActMgrPtr()->getActionNo() == 152;
            }
        }
    }
    return false;
}

static __attribute__((used)) bool IsPlayerShakeTiming() {
    uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
    if (t0 != nullptr) {
        if (t0->isEnable()) {
            if (t0->getStateActionPtr() != nullptr) {
                if (t0->getStateActionPtr()->getStateNo() == 260) {
                    uEnemy* const enemy = static_cast<uEnemy*>(t0->getClimbEnemy());
                    if (enemy != nullptr) {
                        if (enemy->isEnable()) {
                            if (enemy->uDDOModel::mIsEnemy) {
                                return uGUIGaugeEnemy::IsDispAngerGauge(enemy);
                            }
                        }
                    }
                    return false;
                }
            }
        }
    }
    return false;
}

