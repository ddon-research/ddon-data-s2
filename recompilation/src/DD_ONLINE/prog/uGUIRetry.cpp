// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIRetry.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIAnnounce.h"
#include "uGUIBase.h"
#include "uGUIRetrySelect.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIRetry::getDTI() const {
    return uGUIRetry::DTI;
}

void* uGUIRetry::operator new(size_t sz, u32 align) {
    return uGUIRetry::getAllocator()->memAlloc(sz, align, uGUIRetry::DTI.getID());
}

uGUIRetry::uGUIRetry() : uGUIBase(1u, false), mpInstAnimWindowFrame(static_cast<cGUIInstAnimation*>(nullptr)), mpInstAnimWindow(static_cast<cGUIInstAnimation*>(nullptr)), mpInstNullCount(static_cast<cGUIInstNull*>(nullptr)), mpInstNullList(static_cast<cGUIInstNull*>(nullptr)), mpInstNull(static_cast<cGUIInstNull*>(nullptr)), mpGMDRes(static_cast<rGUIMessage*>(nullptr)), mpGUIRes(static_cast<rGUI*>(nullptr)) {
    mpGUISelect = nullptr;
    mpGUISystemMsg = nullptr;
    mpGUIAnnounce = nullptr;
    mTimerIndex = 0;
    mTimer = 0;
    mListBasePos = 0.0f;
    mType = 0;
    mpListCtrl = nullptr;
    mDialogResult = 2;
    mIsDecide = false;
    mIsCancel = false;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIRetry"), 0u, true);
}

uGUIRetry::~uGUIRetry() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIRetry::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_RETRY_GUI"), 129u, 1413870035l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIRetry::setup() {
    DDON_STUB("uGUIRetry::setup")
    /* stub */
}

void uGUIRetry::kill() {
    if (mpGUIAnnounce != nullptr) {
        mpGUIAnnounce->kill();
        mpGUIAnnounce = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
        this->uGUIBase::kill();
        uGUIRetrySelect* t0 = mpGUISelect;
        if (t0 != nullptr) {
            if (t0->mpListCtrl != nullptr) {
                t0->mpListCtrl->setCurrentPos(2, false);
            }
            t0->setFlowId(3u);
        }
    } else {
        this->uGUIBase::kill();
        uGUIRetrySelect* t0 = mpGUISelect;
        if (t0 != nullptr) {
            if (t0->mpListCtrl != nullptr) {
                t0->mpListCtrl->setCurrentPos(2, false);
            }
            t0->setFlowId(3u);
        }
    }
}

void uGUIRetry::move() {
    this->uGUIBase::move();
}

void uGUIRetry::updatePtr() {
    if (mpGUIAnnounce != nullptr) {
        if (!mpGUIAnnounce->isEnable()) {
            mpGUIAnnounce = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUISelect == nullptr) {
        return;
    }
    if (mpGUISelect->isEnable()) {
        return;
    }
    mpGUISelect = nullptr;
}

__attribute__((weak)) void uGUIRetry::initDown() {
    DDON_STUB("uGUIRetry::initDown")
    /* stub */
}

void uGUIRetry::initDownDialog() {
    initDialog("救援要請せずに復活方法を選択します\nよろしいですか？\n<COL FF0000FF>戦闘不能状態になり、救助ができなくなります</COL>", static_cast<MT_CTSTR>(nullptr));
    mIsDecide = false;
    mIsCancel = false;
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullList), false);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
    if ((t0 & 18439u) == 18434) {
        if (((t0 | 2048u) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetry::updateConfirm);
}

void uGUIRetry::restartDown() {
    mIsDecide = false;
    mIsCancel = false;
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstNullList), true);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
    if ((t0 & 18439u) == 18434) {
        if (((t0 | 2048u) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetry::updateCountDown);
}

void uGUIRetry::initDialog(MT_CTSTR text, MT_CTSTR analyze) {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            if (analyze != nullptr) {
                t0->mMsgAnalyzeAutoClear = false;
                t0->setMsgAnalyzerWork(0u, analyze);
                mpGUISystemMsg->mMode = 2;
                mpGUISystemMsg->setText(text, -1);
                uGUISystemMsg* t1 = mpGUISystemMsg;
                t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t2 = mpGUISystemMsg;
                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(0, -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                mpGUISystemMsg->mIsMoveAsMenu = true;
                sUnit* t3 = sUnit::getInstance();
                t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mDialogResult = 2;
                mCharge.deleteData();
            } else {
                t0->mMode = 2;
                t0->setText(text, -1);
                uGUISystemMsg* t1 = mpGUISystemMsg;
                t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t2 = mpGUISystemMsg;
                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(0, -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                mpGUISystemMsg->mIsMoveAsMenu = true;
                sUnit* t3 = sUnit::getInstance();
                t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mDialogResult = 2;
                mCharge.deleteData();
            }
        } else {
            mDialogResult = 2;
            mCharge.deleteData();
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            if (analyze != nullptr) {
                t0->mMsgAnalyzeAutoClear = false;
                t0->setMsgAnalyzerWork(0u, analyze);
                mpGUISystemMsg->mMode = 2;
                mpGUISystemMsg->setText(text, -1);
                uGUISystemMsg* t1 = mpGUISystemMsg;
                t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t2 = mpGUISystemMsg;
                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(0, -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                mpGUISystemMsg->mIsMoveAsMenu = true;
                sUnit* t3 = sUnit::getInstance();
                t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mDialogResult = 2;
                mCharge.deleteData();
            } else {
                t0->mMode = 2;
                t0->setText(text, -1);
                uGUISystemMsg* t1 = mpGUISystemMsg;
                t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t2 = mpGUISystemMsg;
                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(0, -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                mpGUISystemMsg->mIsMoveAsMenu = true;
                sUnit* t3 = sUnit::getInstance();
                t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mDialogResult = 2;
                mCharge.deleteData();
            }
        } else {
            mDialogResult = 2;
            mCharge.deleteData();
        }
    }
}

__attribute__((weak)) void uGUIRetry::initRevive(u32 type) {
    DDON_STUB("uGUIRetry::initRevive")
    /* stub */
}

__attribute__((weak)) void uGUIRetry::initReviveDialog() {
    DDON_STUB("uGUIRetry::initReviveDialog")
    /* stub */
}

void uGUIRetry::restartRevive() {
    resetDecideFlag();
    if (mpGUISelect != nullptr) {
        mpGUISelect->restart();
    } else {
        adjustCursor();
        setInstanceVisible(mpInstNullList, true);
        setDraw(true);
        setWindowActive(true);
    }
    setNextFunc(&uGUIRetry::updateList);
}

void uGUIRetry::hideRevive() {
    uGUIRetrySelect* t0 = mpGUISelect;
    if (t0 != nullptr) {
        t0->setFlowId(1u);
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16) = t1 & 0xFFFFF7FFu;
        if ((t1 & 18439u) == 18434) {
            t0->callbackChangeVisibleTrueToFalse();
            unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t2 & 0xFFFFF7FFu;
            if ((t2 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetry::updateHide);
        } else {
            unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t2 & 0xFFFFF7FFu;
            if ((t2 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetry::updateHide);
        }
    } else {
        unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t2 & 0xFFFFF7FFu;
        if ((t2 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetry::updateHide);
    }
}

void uGUIRetry::setTimer(s32 timer) {
    // Approximate from the ELF
    if (mpInstNullCount != nullptr) {
        if ((mpInstNullCount->mAttr & 1u) != 0) {
            if (mTimer != timer) {
                u32 t0 = mTimerIndex;
                mTimerIndex = (~t0) & 1u;
                u32 v0_0;
                if (mCount[t0].mpInstAnim == nullptr) {
                    v0_0 = (~t0) & 1u;
                } else {
                    mCount[t0].mpInstAnim->setPriority(0u);
                    v0_0 = mTimerIndex;
                }
                MtStringEx<16> str;
                str.format("%d", timer);
                setObjectMessage(static_cast<cGUIObject*>(mCount[v0_0].mpObjMsg), &str.mStr[0], 0u, false);
                setInstanceVisible(static_cast<cGUIInstance*>(mCount[v0_0].mpInstAnim), true);
                cGUIInstAnimation* v1_11;
                if (mCount[v0_0].mpInstAnim == nullptr) {
                    v1_11 = nullptr;
                } else {
                    mCount[v0_0].mpInstAnim->setPriority(1u);
                    v1_11 = mCount[v0_0].mpInstAnim;
                }
                setSequenceId(v1_11, 1u, true);
                mTimer = timer;
            }
        }
    }
}

void uGUIRetry::setNum(u32 index, u64 num) {
    if (index < SELECT_MAX) {
        stItem& item = mItem[index];
        MT_CHAR temp_text[32];
        snprintf(temp_text, sizeof(temp_text), "%llu", num);
        setObjectMessage(item.mpObjMsgNum, temp_text, 0u, false);
        const f32 num_length = item.mpObjMsgNum != nullptr ? item.mpObjMsgNum->getMessageWidth() : 0.0f;
        cGUIUtility::setPosX(item.mpInstAnimIcon, cGUIUtility::getPosX(item.mpInstAnimNum) - num_length);
    }
}

void uGUIRetry::setEnable(u32 index, bool isEnable) {
    // Approximate from the ELF
    if (index <= 4u) {
        mItem[index].isEnable = isEnable;
        cVerticalList* t0 = mpListCtrl;
        if (t0 != nullptr) {
            s32 t1 = t0->getCurrentPos();
            if (isEnable) {
                cGUIInstAnimation* t2 = mItem[index].mpInstAnimText;
                setSequenceId(t2, static_cast<u32>((t1 == static_cast<int>(index)) ? 4 : 1), false);
            } else {
                cGUIInstAnimation* t2 = mItem[index].mpInstAnimText;
                setSequenceId(t2, 7u, false);
            }
        } else {
            if (isEnable) {
                cGUIInstAnimation* t2 = mItem[index].mpInstAnimText;
                setSequenceId(t2, static_cast<u32>((index == 0) ? 4 : 1), false);
            } else {
                cGUIInstAnimation* t2 = mItem[index].mpInstAnimText;
                setSequenceId(t2, 7u, false);
            }
        }
    }
}

void uGUIRetry::reqDecideAnim() {
    if (mpGUISelect == nullptr) {
        return;
    }
    mpGUISelect->setFlowId(3u);
    mpGUISelect = nullptr;
}

void uGUIRetry::updateInit() {
}

void uGUIRetry::updateList() {
    // Approximate from the ELF
    sGUI* t0 = sGUI::getInstance();
    u8 t1 = static_cast<sGUIExt*>(t0)->mSCM.mRno0;
    if (t1 == 2) {
        u32 t2 = static_cast<sGUIExt*>(t0)->mSCM.mMode;
        if (t2 == 2) {
            cGUIInstAnimation* t3 = mpInstAnimWindow;
            setInstanceVisible(static_cast<cGUIInstance*>(t3), false);
        } else {
            sMenu* t4 = sMenu::getInstance();
            if (t4->mPawnRevive.isUpdateCursor()) {
                u32 t6 = mType;
                if (t6 == 2) {
                    uGUIRetrySelect* t7 = mpGUISelect;
                    if (t7 != nullptr) {
                        cHorizontalList* t8 = t7->mpListCtrl;
                        if (t8 != nullptr) {
                            s32 t9 = t8->getCurrentPos();
                            cVerticalList* t10 = mpListCtrl;
                            if (t10 != nullptr) {
                                t10->setCurrentPos(t9, false);
                                uGUIRetrySelect* t12 = mpGUISelect;
                                bool t13 = mpGUISelect->isDecide();
                                mIsDecide = t13;
                                cGUIInstAnimation* t21 = mpInstAnimWindow;
                                setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                            } else {
                                bool t13 = mpGUISelect->isDecide();
                                mIsDecide = t13;
                                cGUIInstAnimation* t21 = mpInstAnimWindow;
                                setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                            }
                        } else {
                            cVerticalList* t10 = mpListCtrl;
                            if (t10 != nullptr) {
                                t10->setCurrentPos(0, false);
                                uGUIRetrySelect* t12 = mpGUISelect;
                                bool t13 = mpGUISelect->isDecide();
                                mIsDecide = t13;
                                cGUIInstAnimation* t21 = mpInstAnimWindow;
                                setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                            } else {
                                bool t13 = mpGUISelect->isDecide();
                                mIsDecide = t13;
                                cGUIInstAnimation* t21 = mpInstAnimWindow;
                                setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                            }
                        }
                    } else {
                        cVerticalList* t19 = mpListCtrl;
                        if (t19 != nullptr) {
                            t19->setCurrentPos(2, false);
                            mIsDecide = true;
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        } else {
                            mIsDecide = true;
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        }
                    }
                } else {
                    bool t14 = mIsDecide;
                    if (!t14) {
                        bool t15 = mIsCancel;
                        if (!t15) {
                            cVerticalList* t16 = mpListCtrl;
                            if (t16 != nullptr) {
                                t16->execute();
                                mCursor.uGUIBase::cReferenceUIVlCursor::update();
                                cGUIInstAnimation* t21 = mpInstAnimWindow;
                                setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                            } else {
                                mCursor.uGUIBase::cReferenceUIVlCursor::update();
                                cGUIInstAnimation* t21 = mpInstAnimWindow;
                                setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                            }
                        } else {
                            mCursor.uGUIBase::cReferenceUIVlCursor::update();
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        }
                    } else {
                        mCursor.uGUIBase::cReferenceUIVlCursor::update();
                        cGUIInstAnimation* t21 = mpInstAnimWindow;
                        setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                    }
                }
            } else {
                cGUIInstAnimation* t21 = mpInstAnimWindow;
                setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
            }
        }
    } else {
        sMenu* t4 = sMenu::getInstance();
        if (t4->mPawnRevive.isUpdateCursor()) {
            u32 t6 = mType;
            if (t6 == 2) {
                uGUIRetrySelect* t7 = mpGUISelect;
                if (t7 != nullptr) {
                    cHorizontalList* t8 = t7->mpListCtrl;
                    if (t8 != nullptr) {
                        s32 t9 = t8->getCurrentPos();
                        cVerticalList* t10 = mpListCtrl;
                        if (t10 != nullptr) {
                            t10->setCurrentPos(t9, false);
                            uGUIRetrySelect* t12 = mpGUISelect;
                            bool t13 = mpGUISelect->isDecide();
                            mIsDecide = t13;
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        } else {
                            bool t13 = mpGUISelect->isDecide();
                            mIsDecide = t13;
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        }
                    } else {
                        cVerticalList* t10 = mpListCtrl;
                        if (t10 != nullptr) {
                            t10->setCurrentPos(0, false);
                            uGUIRetrySelect* t12 = mpGUISelect;
                            bool t13 = mpGUISelect->isDecide();
                            mIsDecide = t13;
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        } else {
                            bool t13 = mpGUISelect->isDecide();
                            mIsDecide = t13;
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        }
                    }
                } else {
                    cVerticalList* t19 = mpListCtrl;
                    if (t19 != nullptr) {
                        t19->setCurrentPos(2, false);
                        mIsDecide = true;
                        cGUIInstAnimation* t21 = mpInstAnimWindow;
                        setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                    } else {
                        mIsDecide = true;
                        cGUIInstAnimation* t21 = mpInstAnimWindow;
                        setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                    }
                }
            } else {
                bool t14 = mIsDecide;
                if (!t14) {
                    bool t15 = mIsCancel;
                    if (!t15) {
                        cVerticalList* t16 = mpListCtrl;
                        if (t16 != nullptr) {
                            t16->execute();
                            mCursor.uGUIBase::cReferenceUIVlCursor::update();
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        } else {
                            mCursor.uGUIBase::cReferenceUIVlCursor::update();
                            cGUIInstAnimation* t21 = mpInstAnimWindow;
                            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                        }
                    } else {
                        mCursor.uGUIBase::cReferenceUIVlCursor::update();
                        cGUIInstAnimation* t21 = mpInstAnimWindow;
                        setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                    }
                } else {
                    mCursor.uGUIBase::cReferenceUIVlCursor::update();
                    cGUIInstAnimation* t21 = mpInstAnimWindow;
                    setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
                }
            }
        } else {
            cGUIInstAnimation* t21 = mpInstAnimWindow;
            setInstanceVisible(static_cast<cGUIInstance*>(t21), true);
        }
    }
}

void uGUIRetry::updateConfirm() {
    updateDialog();
    switch (mDialogResult) {
    case DIALOG_DECIDE:
        mIsDecide = true;
        setDraw(false);
        break;
    case DIALOG_CANCEL:
        mIsCancel = true;
        break;
    }
    mCursor.update();
}

void uGUIRetry::updateCountDown() {
    mCharge.uGUIBase::cReferenceUIChargesInfo::update();
}

void uGUIRetry::updateHide() {
    mCursor.uGUIBase::cReferenceUIVlCursor::update();
}

u32 uGUIRetry::evCtrlListDecide(cControl::Message* msg) {
    mIsDecide = true;
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
    return 1;
}

u32 uGUIRetry::evCtrlListCancel(cControl::Message* msg) {
    mIsCancel = true;
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    return 1;
}

u32 uGUIRetry::evCtrlListMove(cControl::Message* msg) {
    adjustCursor();
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
    return 0;
}

u32 uGUIRetry::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr && msg->pSender != nullptr && msg->pSender->getCurrentPos() != msg->pSender->getOldPos()) {
        adjustCursor();
    }
    return evCtrlListDecide(msg);
}

void uGUIRetry::clearItem() {
    // Approximate from the ELF
    for (unsigned int i0_3 = 0; i0_3 != 320; i0_3 = i0_3 + 64u) {
        setInstanceVisible(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 2304)), false);
        setInstanceVisible(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 2312)), false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 2344)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 2336)), "", 0u, false);
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 2360) = 0;
    }
    setInstanceVisible(static_cast<cGUIInstance*>(mCount[0].mpInstAnim), false);
    setObjectMessage(static_cast<cGUIObject*>(mCount[0].mpObjMsg), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mCount[1].mpInstAnim), false);
    setObjectMessage(static_cast<cGUIObject*>(mCount[1].mpObjMsg), "", 0u, false);
}

inline uGUIRetry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRetry::MyDTI uGUIRetry::DTI("uGUIRetry", &::uGUIBase::DTI, 3248ul, 0u, 0u);

MtObject* uGUIRetry::MyDTI::newInstance() const {
    return new (16u) uGUIRetry;
}

