// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIExHint.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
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

const MtDTI& uGUIExHint::getDTI() const {
    return uGUIExHint::DTI;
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

void uGUIExHint::updateInit() {
    // Approximate from the ELF
    if (!mInputGuideMonitor.checkUpdate()) {
        if (mRequestMsgId != mMsgId) {
            if (mRequestMsgId <= 3u) {
                cGUIObjMessage* t0 = mpOBJ_msg_hint_m_hint;
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], mRequestMsgId);
                if (t0 != nullptr) {
                    if (t1 != nullptr) {
                        t0->setMessage(t1, static_cast<unsigned int>(strlen(t1)));
                        mMsgId = mRequestMsgId;
                        cGUIInstAnimation* t2 = mpINST_msg_hint;
                        if (t2 != nullptr) {
                            t2->setSequenceId(1u);
                            t2->setSequenceId(2u);
                        }
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                    } else {
                        t0->clearMessage();
                        mMsgId = mRequestMsgId;
                        cGUIInstAnimation* t2 = mpINST_msg_hint;
                        if (t2 != nullptr) {
                            t2->setSequenceId(1u);
                            t2->setSequenceId(2u);
                        }
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                    }
                } else {
                    mMsgId = mRequestMsgId;
                    cGUIInstAnimation* t2 = mpINST_msg_hint;
                    if (t2 != nullptr) {
                        t2->setSequenceId(1u);
                        t2->setSequenceId(2u);
                    }
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                }
            } else {
                mMsgId = mRequestMsgId;
                cGUIInstAnimation* t2 = mpINST_msg_hint;
                if (t2 != nullptr) {
                    t2->setSequenceId(1u);
                    t2->setSequenceId(2u);
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
            }
        } else {
            cGUIInstAnimation* t2 = mpINST_msg_hint;
            if (t2 != nullptr) {
                t2->setSequenceId(1u);
                t2->setSequenceId(2u);
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
        }
    } else {
        if (mRequestMsgId <= 3u) {
            cGUIObjMessage* t0 = mpOBJ_msg_hint_m_hint;
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], mRequestMsgId);
            if (t0 != nullptr) {
                if (t1 != nullptr) {
                    t0->setMessage(t1, static_cast<unsigned int>(strlen(t1)));
                    mMsgId = mRequestMsgId;
                    cGUIInstAnimation* t2 = mpINST_msg_hint;
                    if (t2 != nullptr) {
                        t2->setSequenceId(1u);
                        t2->setSequenceId(2u);
                    }
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                } else {
                    t0->clearMessage();
                    mMsgId = mRequestMsgId;
                    cGUIInstAnimation* t2 = mpINST_msg_hint;
                    if (t2 != nullptr) {
                        t2->setSequenceId(1u);
                        t2->setSequenceId(2u);
                    }
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                }
            } else {
                mMsgId = mRequestMsgId;
                cGUIInstAnimation* t2 = mpINST_msg_hint;
                if (t2 != nullptr) {
                    t2->setSequenceId(1u);
                    t2->setSequenceId(2u);
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
            }
        } else {
            mMsgId = mRequestMsgId;
            cGUIInstAnimation* t2 = mpINST_msg_hint;
            if (t2 != nullptr) {
                t2->setSequenceId(1u);
                t2->setSequenceId(2u);
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
        }
    }
}

void uGUIExHint::updateMain() {
    // Approximate from the ELF
    if (!mInputGuideMonitor.checkUpdate()) {
        if (mRequestMsgId == mMsgId) {
            if (mpINST_msg_hint != nullptr) {
                const u32 seq_id = mpINST_msg_hint->getSequenceId();
                if (seq_id != 1) {
                    if (seq_id == 3) {
                        cGUIInstAnimation* t2 = mpINST_msg_hint;
                        if (mRequestMsgId != 4) {
                            if (t2 != nullptr) {
                                t2->setSequenceId(1u);
                                t2->setSequenceId(1u);
                            }
                        } else {
                            if (t2 != nullptr) {
                                if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                }
                            }
                        }
                    } else {
                        if (seq_id == 2) {
                            if (mpINST_msg_hint != nullptr) {
                                if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                    cGUIInstAnimation* t4 = mpINST_msg_hint;
                                    if (t4 != nullptr) {
                                        t4->setSequenceId(1u);
                                        t4->setSequenceId(1u);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (mRequestMsgId == 4) {
                        cGUIInstAnimation* t3 = mpINST_msg_hint;
                        if (t3 != nullptr) {
                            t3->setSequenceId(1u);
                            t3->setSequenceId(3u);
                        }
                    }
                }
            }
        } else {
            if (mRequestMsgId > 3u) {
                mMsgId = mRequestMsgId;
                if (mpINST_msg_hint != nullptr) {
                    const u32 seq_id = mpINST_msg_hint->getSequenceId();
                    if (seq_id != 1) {
                        if (seq_id == 3) {
                            cGUIInstAnimation* t2 = mpINST_msg_hint;
                            if (mRequestMsgId != 4) {
                                if (t2 != nullptr) {
                                    t2->setSequenceId(1u);
                                    t2->setSequenceId(1u);
                                }
                            } else {
                                if (t2 != nullptr) {
                                    if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                    }
                                }
                            }
                        } else {
                            if (seq_id == 2) {
                                if (mpINST_msg_hint != nullptr) {
                                    if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                        cGUIInstAnimation* t4 = mpINST_msg_hint;
                                        if (t4 != nullptr) {
                                            t4->setSequenceId(1u);
                                            t4->setSequenceId(1u);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (mRequestMsgId == 4) {
                            cGUIInstAnimation* t3 = mpINST_msg_hint;
                            if (t3 != nullptr) {
                                t3->setSequenceId(1u);
                                t3->setSequenceId(3u);
                            }
                        }
                    }
                }
            } else {
                cGUIObjMessage* t0 = mpOBJ_msg_hint_m_hint;
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], mRequestMsgId);
                if (t0 == nullptr) {
                    mMsgId = mRequestMsgId;
                    if (mpINST_msg_hint != nullptr) {
                        const u32 seq_id = mpINST_msg_hint->getSequenceId();
                        if (seq_id != 1) {
                            if (seq_id == 3) {
                                cGUIInstAnimation* t2 = mpINST_msg_hint;
                                if (mRequestMsgId != 4) {
                                    if (t2 != nullptr) {
                                        t2->setSequenceId(1u);
                                        t2->setSequenceId(1u);
                                    }
                                } else {
                                    if (t2 != nullptr) {
                                        if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                        }
                                    }
                                }
                            } else {
                                if (seq_id == 2) {
                                    if (mpINST_msg_hint != nullptr) {
                                        if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                            cGUIInstAnimation* t4 = mpINST_msg_hint;
                                            if (t4 != nullptr) {
                                                t4->setSequenceId(1u);
                                                t4->setSequenceId(1u);
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (mRequestMsgId == 4) {
                                cGUIInstAnimation* t3 = mpINST_msg_hint;
                                if (t3 != nullptr) {
                                    t3->setSequenceId(1u);
                                    t3->setSequenceId(3u);
                                }
                            }
                        }
                    }
                } else {
                    if (t1 != nullptr) {
                        t0->setMessage(t1, static_cast<unsigned int>(strlen(t1)));
                        mMsgId = mRequestMsgId;
                        if (mpINST_msg_hint != nullptr) {
                            const u32 seq_id = mpINST_msg_hint->getSequenceId();
                            if (seq_id != 1) {
                                if (seq_id == 3) {
                                    cGUIInstAnimation* t2 = mpINST_msg_hint;
                                    if (mRequestMsgId != 4) {
                                        if (t2 != nullptr) {
                                            t2->setSequenceId(1u);
                                            t2->setSequenceId(1u);
                                        }
                                    } else {
                                        if (t2 != nullptr) {
                                            if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                            }
                                        }
                                    }
                                } else {
                                    if (seq_id == 2) {
                                        if (mpINST_msg_hint != nullptr) {
                                            if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                                cGUIInstAnimation* t4 = mpINST_msg_hint;
                                                if (t4 != nullptr) {
                                                    t4->setSequenceId(1u);
                                                    t4->setSequenceId(1u);
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (mRequestMsgId == 4) {
                                    cGUIInstAnimation* t3 = mpINST_msg_hint;
                                    if (t3 != nullptr) {
                                        t3->setSequenceId(1u);
                                        t3->setSequenceId(3u);
                                    }
                                }
                            }
                        }
                    } else {
                        t0->clearMessage();
                        mMsgId = mRequestMsgId;
                        if (mpINST_msg_hint != nullptr) {
                            const u32 seq_id = mpINST_msg_hint->getSequenceId();
                            if (seq_id != 1) {
                                if (seq_id != 3) {
                                    if (seq_id == 2) {
                                        if (mpINST_msg_hint != nullptr) {
                                            if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                                cGUIInstAnimation* t4 = mpINST_msg_hint;
                                                if (t4 != nullptr) {
                                                    t4->setSequenceId(1u);
                                                    t4->setSequenceId(1u);
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    cGUIInstAnimation* t2 = mpINST_msg_hint;
                                    if (mRequestMsgId != 4) {
                                        if (t2 != nullptr) {
                                            t2->setSequenceId(1u);
                                            t2->setSequenceId(1u);
                                        }
                                    } else {
                                        if (t2 != nullptr) {
                                            if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (mRequestMsgId == 4) {
                                    cGUIInstAnimation* t3 = mpINST_msg_hint;
                                    if (t3 != nullptr) {
                                        t3->setSequenceId(1u);
                                        t3->setSequenceId(3u);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mRequestMsgId > 3u) {
            mMsgId = mRequestMsgId;
            if (mpINST_msg_hint != nullptr) {
                const u32 seq_id = mpINST_msg_hint->getSequenceId();
                if (seq_id != 1) {
                    if (seq_id == 3) {
                        cGUIInstAnimation* t2 = mpINST_msg_hint;
                        if (mRequestMsgId != 4) {
                            if (t2 != nullptr) {
                                t2->setSequenceId(1u);
                                t2->setSequenceId(1u);
                            }
                        } else {
                            if (t2 != nullptr) {
                                if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                }
                            }
                        }
                    } else {
                        if (seq_id == 2) {
                            if (mpINST_msg_hint != nullptr) {
                                if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                    cGUIInstAnimation* t4 = mpINST_msg_hint;
                                    if (t4 != nullptr) {
                                        t4->setSequenceId(1u);
                                        t4->setSequenceId(1u);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (mRequestMsgId == 4) {
                        cGUIInstAnimation* t3 = mpINST_msg_hint;
                        if (t3 != nullptr) {
                            t3->setSequenceId(1u);
                            t3->setSequenceId(3u);
                        }
                    }
                }
            }
        } else {
            cGUIObjMessage* t0 = mpOBJ_msg_hint_m_hint;
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], mRequestMsgId);
            if (t0 == nullptr) {
                mMsgId = mRequestMsgId;
                if (mpINST_msg_hint != nullptr) {
                    const u32 seq_id = mpINST_msg_hint->getSequenceId();
                    if (seq_id != 1) {
                        if (seq_id == 3) {
                            cGUIInstAnimation* t2 = mpINST_msg_hint;
                            if (mRequestMsgId != 4) {
                                if (t2 != nullptr) {
                                    t2->setSequenceId(1u);
                                    t2->setSequenceId(1u);
                                }
                            } else {
                                if (t2 != nullptr) {
                                    if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                    }
                                }
                            }
                        } else {
                            if (seq_id == 2) {
                                if (mpINST_msg_hint != nullptr) {
                                    if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                        cGUIInstAnimation* t4 = mpINST_msg_hint;
                                        if (t4 != nullptr) {
                                            t4->setSequenceId(1u);
                                            t4->setSequenceId(1u);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (mRequestMsgId == 4) {
                            cGUIInstAnimation* t3 = mpINST_msg_hint;
                            if (t3 != nullptr) {
                                t3->setSequenceId(1u);
                                t3->setSequenceId(3u);
                            }
                        }
                    }
                }
            } else {
                if (t1 != nullptr) {
                    t0->setMessage(t1, static_cast<unsigned int>(strlen(t1)));
                    mMsgId = mRequestMsgId;
                    if (mpINST_msg_hint != nullptr) {
                        const u32 seq_id = mpINST_msg_hint->getSequenceId();
                        if (seq_id != 1) {
                            if (seq_id == 3) {
                                cGUIInstAnimation* t2 = mpINST_msg_hint;
                                if (mRequestMsgId != 4) {
                                    if (t2 != nullptr) {
                                        t2->setSequenceId(1u);
                                        t2->setSequenceId(1u);
                                    }
                                } else {
                                    if (t2 != nullptr) {
                                        if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                        }
                                    }
                                }
                            } else {
                                if (seq_id == 2) {
                                    if (mpINST_msg_hint != nullptr) {
                                        if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                            cGUIInstAnimation* t4 = mpINST_msg_hint;
                                            if (t4 != nullptr) {
                                                t4->setSequenceId(1u);
                                                t4->setSequenceId(1u);
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (mRequestMsgId == 4) {
                                cGUIInstAnimation* t3 = mpINST_msg_hint;
                                if (t3 != nullptr) {
                                    t3->setSequenceId(1u);
                                    t3->setSequenceId(3u);
                                }
                            }
                        }
                    }
                } else {
                    t0->clearMessage();
                    mMsgId = mRequestMsgId;
                    if (mpINST_msg_hint != nullptr) {
                        const u32 seq_id = mpINST_msg_hint->getSequenceId();
                        if (seq_id != 1) {
                            if (seq_id != 3) {
                                if (seq_id == 2) {
                                    if (mpINST_msg_hint != nullptr) {
                                        if (isAnimationEnd(static_cast<const cGUIInstance*>(mpINST_msg_hint))) {
                                            cGUIInstAnimation* t4 = mpINST_msg_hint;
                                            if (t4 != nullptr) {
                                                t4->setSequenceId(1u);
                                                t4->setSequenceId(1u);
                                            }
                                        }
                                    }
                                }
                            } else {
                                cGUIInstAnimation* t2 = mpINST_msg_hint;
                                if (mRequestMsgId != 4) {
                                    if (t2 != nullptr) {
                                        t2->setSequenceId(1u);
                                        t2->setSequenceId(1u);
                                    }
                                } else {
                                    if (t2 != nullptr) {
                                        if (isAnimationEnd(static_cast<const cGUIInstance*>(t2))) {
                                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateExit);
                                        }
                                    }
                                }
                            }
                        } else {
                            if (mRequestMsgId == 4) {
                                cGUIInstAnimation* t3 = mpINST_msg_hint;
                                if (t3 != nullptr) {
                                    t3->setSequenceId(1u);
                                    t3->setSequenceId(3u);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

inline uGUIExHint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIExHint::MyDTI uGUIExHint::DTI("uGUIExHint", &::uGUIBase::DTI, 2288ul, 0u, 0u);

uGUIExHint* uGUIExHint::mpInstance;

MtObject* uGUIExHint::MyDTI::newInstance() const {
    return new (16u) uGUIExHint;
}

