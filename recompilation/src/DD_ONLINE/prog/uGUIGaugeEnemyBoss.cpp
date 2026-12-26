// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGaugeEnemyBoss.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cBlowShrinkInfo.h"
#include "cCharacterData.h"
#include "cContextInterface.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpOcdCtrl.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rScheduler.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sOmManager.h"
#include "../../XFramework/sUnit.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGaugeEnemy.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIGaugeEnemyBoss::getDTI() const {
    return uGUIGaugeEnemyBoss::DTI;
}

void* uGUIGaugeEnemyBoss::operator new(size_t sz, u32 align) {
    return uGUIGaugeEnemyBoss::getAllocator()->memAlloc(sz, align, uGUIGaugeEnemyBoss::DTI.getID());
}

uGUIGaugeEnemyBoss::uGUIGaugeEnemyBoss() : uGUIBase(0u, false) {
    memset(&mData, 0, sizeof(mData));
    mpGUIRes = nullptr;
    mpSdlRes = nullptr;
    mpScheduler = nullptr;
    for (u32 i = 0; i < 27; i++) {
        OcdInfo& ocd_info = mGoodOcdInfos[i];
        ocd_info.mFrame = 0.0f;
        ocd_info.mIconAnim = nGUIExt::OCD_ICON_ANIM_NONE;
    }
    for (u32 i = 0; i < 31; i++) {
        OcdInfo& ocd_info = mBadOcdInfos[i];
        ocd_info.mFrame = 0.0f;
        ocd_info.mIconAnim = nGUIExt::OCD_ICON_ANIM_NONE;
    }
    mpCharacter = nullptr;
    memset(&mGaugeInfo, 0, sizeof(mGaugeInfo));
    mDelayWaitTime = 15.0f;
    mDelayDecreaseTime = 30.0f;
    mSpacingLvAndLvNum = 0.0f;
    mSpacingLvNumAndName = 0.0f;
    mOmCtrledType = -1;
    mForceUpdate = false;
    mIsInitDisp = false;
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIGaugeEnemyBoss"), 0u, false);
}

uGUIGaugeEnemyBoss::~uGUIGaugeEnemyBoss() {
    if (mpSdlRes != nullptr) {
        mpSdlRes->release();
        mpSdlRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeEnemyBoss::loadResource() {
    if (mpGUIRes == nullptr) {
        u32 t0 = getArcTag(0u);
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(t0, rArchiveListArray::convSearchId("RES_ID_GAUGE_ENEMY00_GUI"), 129u, 1474016572l))) != nullptr) {
            if (mpSdlRes == nullptr) {
                u32 t1 = getArcTag(0u);
                if ((mpSdlRes = static_cast<rScheduler*>(uiCreateResource(t1, rArchiveListArray::convSearchId("RES_ID_ANGER_BREAK_SDL"), 129u, 0l))) != nullptr) {
                    uScheduler* t2 = new (16u) uScheduler;
                    if ((mpScheduler = t2) != nullptr) {
                        t2->setData(mpSdlRes);
                        mpScheduler->setPause(true);
                        mpScheduler->mLoop = false;
                        sUnit::getInstance()->addBottom(LINE_25, static_cast<cUnit*>(mpScheduler), u64(0));
                    }
                    return true;
                } else {
                    return false;
                }
            } else {
                return true;
            }
        } else {
            return false;
        }
    } else {
        if (mpSdlRes == nullptr) {
            u32 t1 = getArcTag(0u);
            if ((mpSdlRes = static_cast<rScheduler*>(uiCreateResource(t1, rArchiveListArray::convSearchId("RES_ID_ANGER_BREAK_SDL"), 129u, 0l))) != nullptr) {
                uScheduler* t2 = new (16u) uScheduler;
                if ((mpScheduler = t2) != nullptr) {
                    t2->setData(mpSdlRes);
                    mpScheduler->setPause(true);
                    mpScheduler->mLoop = false;
                    sUnit::getInstance()->addBottom(LINE_25, static_cast<cUnit*>(mpScheduler), u64(0));
                }
                return true;
            } else {
                return false;
            }
        } else {
            return true;
        }
    }
}

__attribute__((weak)) void uGUIGaugeEnemyBoss::setup() {
    DDON_STUB("uGUIGaugeEnemyBoss::setup")
    /* stub */
}

void uGUIGaugeEnemyBoss::kill() {
    this->uGUIBase::kill();
    if (mpSdlRes != nullptr) {
        mpSdlRes->release();
        mpSdlRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGaugeEnemyBoss::move() {
    this->uGUIBase::move();
}

void uGUIGaugeEnemyBoss::draw(cDraw* pDraw) {
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
            this->uGUIBase::draw(pDraw);
        }
    } else {
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIGaugeEnemyBoss::updatePtr() {
    if (mpCharacter == nullptr) {
        return;
    }
    if (mpCharacter->isEnable()) {
        return;
    }
    mpCharacter = nullptr;
}

void uGUIGaugeEnemyBoss::setCharacter(uCharacter* pCharacter) {
    if (pCharacter != nullptr) {
        if (!pCharacter->isEnemy() && !pCharacter->isHumanEnemy()) {
            return;
        }
        mOmCtrledType = sOmManager::getInstance()->isCtrledEM(pCharacter);
        if (mpCharacter != pCharacter) {
            for (u32 i = 0; i < 27; i++) {
                mGoodOcdInfos[i].mFrame = 0.0f;
                mGoodOcdInfos[i].mIconAnim = nGUIExt::OCD_ICON_ANIM_NONE;
            }
            for (u32 i = 0; i < 31; i++) {
                mBadOcdInfos[i].mFrame = 0.0f;
                mBadOcdInfos[i].mIconAnim = nGUIExt::OCD_ICON_ANIM_NONE;
            }
            memset(&mGaugeInfo, 0, sizeof(mGaugeInfo));
            mData.mHateIcon.resetEvaluationPoint();
            mData.mHateIcon.updateEvaluationPoint(pCharacter);
            mIsInitDisp = true;
        }
    }
    mpCharacter = pCharacter;
}

void uGUIGaugeEnemyBoss::changeFlow(u32 flowId) {
    setFlowAndInit(flowId, false);
    if (flowId != 7) {
        if (flowId == 8) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateDead);
        } else {
            if (flowId == 15) {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateDamage);
            } else {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateWait);
            }
        }
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateDamage);
    }
}

void uGUIGaugeEnemyBoss::updateExit() {
    end();
}

void uGUIGaugeEnemyBoss::updateWait() {
    if (mpCharacter == nullptr || !mpCharacter->isEnable() || mpCharacter->getHp(0u) == 0) {
        changeFlow(8u);
    } else if (!mIsInitDisp) {
        if (static_cast<u32>(reinterpret_cast<const uGUIGaugeEnemy::RageShrinkIcon::STATE&>(mRageShrinkIcon)) <= uGUIGaugeEnemy::RageShrinkIcon::STATE_RAGE &&
            (static_cast<u32>(mRageShrinkIcon.checkState(mpCharacter, false)) & ~1u) == uGUIGaugeEnemy::RageShrinkIcon::STATE_CHANCE) {
            changeFlow(15u);
        } else if (mpCharacter != nullptr && mpCharacter->isEnable() &&
                   static_cast<f32>(mpCharacter->getHp(0u)) < mGaugeInfo.mHpLast) {
            changeFlow(7u);
        }
    }
    updateDisp();
    if (mpInstNullDesign != nullptr) {
        mpInstNullDesign->setVisible(!mIsInitDisp);
    }
}

void uGUIGaugeEnemyBoss::updateDamage() {
    bool t0 = mIsInitDisp;
    if (!t0) {
        uCharacter* t1 = mpCharacter;
        if (t1 != nullptr) {
            unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 16);
            if (t1->isEnable()) {
                if (t1->getHp(0u) != 0) {
                    if (isEndFlowAnimation(false)) {
                        unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                        unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
                        changeFlow(3u);
                        updateDisp();
                        cGUIInstNull* t11 = getInstNullDesign();
                        if (t11 != nullptr) {
                            bool t12 = mIsInitDisp;
                            t11->setVisible(!t12);
                        }
                    } else {
                        updateDisp();
                        cGUIInstNull* t11 = getInstNullDesign();
                        if (t11 != nullptr) {
                            bool t12 = mIsInitDisp;
                            t11->setVisible(!t12);
                        }
                    }
                } else {
                    unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                    unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
                    changeFlow(8u);
                    updateDisp();
                    cGUIInstNull* t11 = getInstNullDesign();
                    if (t11 != nullptr) {
                        bool t12 = mIsInitDisp;
                        t11->setVisible(!t12);
                    }
                }
            } else {
                unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
                changeFlow(8u);
                updateDisp();
                cGUIInstNull* t11 = getInstNullDesign();
                if (t11 != nullptr) {
                    bool t12 = mIsInitDisp;
                    t11->setVisible(!t12);
                }
            }
        } else {
            unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
            unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
            changeFlow(8u);
            updateDisp();
            cGUIInstNull* t11 = getInstNullDesign();
            if (t11 != nullptr) {
                bool t12 = mIsInitDisp;
                t11->setVisible(!t12);
            }
        }
    } else {
        unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
        unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
        changeFlow(3u);
        updateDisp();
        cGUIInstNull* t11 = getInstNullDesign();
        if (t11 != nullptr) {
            bool t12 = mIsInitDisp;
            t11->setVisible(!t12);
        }
    }
}

void uGUIGaugeEnemyBoss::updateDead() {
    if (mIsInitDisp) {
        changeFlow(3u);
        updateDisp();
        if (getInstNullDesign() != nullptr) {
            getInstNullDesign()->setVisible(!mIsInitDisp);
        }
    } else {
        if (isEndFlowAnimation(false)) {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateExit);
            updateDisp();
            if (getInstNullDesign() != nullptr) {
                getInstNullDesign()->setVisible(!mIsInitDisp);
            }
        } else {
            updateDisp();
            if (getInstNullDesign() != nullptr) {
                getInstNullDesign()->setVisible(!mIsInitDisp);
            }
        }
    }
}

__attribute__((weak)) void uGUIGaugeEnemyBoss::updateDisp() {
    DDON_STUB("uGUIGaugeEnemyBoss::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeEnemyBoss::updateIconStatus() {
    DDON_STUB("uGUIGaugeEnemyBoss::updateIconStatus")
    /* stub */
}

inline uGUIGaugeEnemyBoss::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeEnemyBoss::MyDTI uGUIGaugeEnemyBoss::DTI("uGUIGaugeEnemyBoss", &::uGUIBase::DTI, 8304ul, 0u, 0u);

MtObject* uGUIGaugeEnemyBoss::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeEnemyBoss;
}

