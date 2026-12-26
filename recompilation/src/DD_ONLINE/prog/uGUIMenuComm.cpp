// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUIMenuComm.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpActionRequest.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rTblMenuComm.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sPlayerManager.h"
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIMenuComm::getDTI() const {
    return uGUIMenuComm::DTI;
}

void* uGUIMenuComm::operator new(size_t sz, u32 align) {
    return uGUIMenuComm::getAllocator()->memAlloc(sz, align, uGUIMenuComm::DTI.getID());
}

__attribute__((noinline)) uGUIMenuComm::~uGUIMenuComm() {
    DDON_STUB("uGUIMenuComm::~uGUIMenuComm")
    /* stub */
}

void uGUIMenuComm::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIMenuComm::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_COMMUNICATION_GUI"), 129u, 1425607449l))) == nullptr)) {
        return false;
    }
    if ((mpGUIMsgGuide == nullptr) && ((mpGUIMsgGuide = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SIMPLE_COMMUNICATION_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIMenuComm::setup() {
    DDON_STUB("uGUIMenuComm::setup")
    /* stub */
}

void uGUIMenuComm::kill() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsgGuide != nullptr) {
        mpGUIMsgGuide->release();
        mpGUIMsgGuide = nullptr;
    }
    this->uGUIBase::kill();
    if (!mIsChangeMessageSet) {
        return;
    }
    (sGame::mpInstance)->mCharData.cCharacterData::setServerMessageSet();
}

void uGUIMenuComm::move() {
    this->uGUIBase::move();
}

void uGUIMenuComm::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuComm::updateWait);
}

void uGUIMenuComm::updateWait() {
    // Approximate from the ELF
    if (this->cUnit::mRno0 == 1) {
        if (mFlowSubOld != 1) {
            sGUI* t0 = sGUI::getInstance();
            if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&t0->mCS.mCSection) != 0) {
                    abort();
                }
            }
            static_cast<sGUIExt*>(t0)->mSCM.mModeEdit = 2;
            if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&t0->mCS.mCSection) != 0) {
                    abort();
                }
            }
            static_cast<sGUIExt*>(t0)->setActionPaletteSCMEditMode(2u, true);
            mFlowSubOld = this->cUnit::mRno0;
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2) {
                mIsSCCEditOld = true;
            } else {
                if (mIsSCCEditOld) {
                    mScrollList.resetListItem();
                    updateDisp();
                    mIsSCCEditOld = false;
                }
                mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                mCloseBtnCtgrWndw.uGUIBase::cReferenceUICloseBtn::update();
                mCloseBtnMsgWndw.uGUIBase::cReferenceUICloseBtn::update();
                mPullDownEmotCtgr.uGUIBase::cReferenceUIPullDown::update();
                mPullDownEmot.uGUIBase::cReferenceUIPullDown::update();
                mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
                if (mVarFlow == 1) {
                    updateWaitTmpPhrase();
                } else {
                    if (mVarFlow == 2) {
                        updateWaitEmotion();
                    } else {
                        updateWaitMyPhrase();
                    }
                }
            }
        } else {
            mFlowSubOld = this->cUnit::mRno0;
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2) {
                mIsSCCEditOld = true;
            } else {
                if (mIsSCCEditOld) {
                    mScrollList.resetListItem();
                    updateDisp();
                    mIsSCCEditOld = false;
                }
                mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                mCloseBtnCtgrWndw.uGUIBase::cReferenceUICloseBtn::update();
                mCloseBtnMsgWndw.uGUIBase::cReferenceUICloseBtn::update();
                mPullDownEmotCtgr.uGUIBase::cReferenceUIPullDown::update();
                mPullDownEmot.uGUIBase::cReferenceUIPullDown::update();
                mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
                if (mVarFlow == 1) {
                    updateWaitTmpPhrase();
                } else {
                    if (mVarFlow == 2) {
                        updateWaitEmotion();
                    } else {
                        updateWaitMyPhrase();
                    }
                }
            }
        }
    } else {
        if (mFlowSubOld == 1) {
            sGUI* t1 = sGUI::getInstance();
            if (t1->mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&t1->mCS.mCSection) != 0) {
                    abort();
                }
            }
            static_cast<sGUIExt*>(t1)->mSCM.mModeEdit = 0;
            if (t1->mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&t1->mCS.mCSection) != 0) {
                    abort();
                }
            }
            static_cast<sGUIExt*>(t1)->setActionPaletteSCMEditMode(0u, true);
            mFlowSubOld = this->cUnit::mRno0;
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2) {
                mIsSCCEditOld = true;
            } else {
                if (mIsSCCEditOld) {
                    mScrollList.resetListItem();
                    updateDisp();
                    mIsSCCEditOld = false;
                }
                mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                mCloseBtnCtgrWndw.uGUIBase::cReferenceUICloseBtn::update();
                mCloseBtnMsgWndw.uGUIBase::cReferenceUICloseBtn::update();
                mPullDownEmotCtgr.uGUIBase::cReferenceUIPullDown::update();
                mPullDownEmot.uGUIBase::cReferenceUIPullDown::update();
                mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
                if (mVarFlow == 1) {
                    updateWaitTmpPhrase();
                } else {
                    if (mVarFlow == 2) {
                        updateWaitEmotion();
                    } else {
                        updateWaitMyPhrase();
                    }
                }
            }
        } else {
            mFlowSubOld = this->cUnit::mRno0;
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2) {
                mIsSCCEditOld = true;
            } else {
                if (mIsSCCEditOld) {
                    mScrollList.resetListItem();
                    updateDisp();
                    mIsSCCEditOld = false;
                }
                mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                mCloseBtnCtgrWndw.uGUIBase::cReferenceUICloseBtn::update();
                mCloseBtnMsgWndw.uGUIBase::cReferenceUICloseBtn::update();
                mPullDownEmotCtgr.uGUIBase::cReferenceUIPullDown::update();
                mPullDownEmot.uGUIBase::cReferenceUIPullDown::update();
                mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
                if (mVarFlow == 1) {
                    updateWaitTmpPhrase();
                } else {
                    if (mVarFlow == 2) {
                        updateWaitEmotion();
                    } else {
                        updateWaitMyPhrase();
                    }
                }
            }
        }
    }
}

void uGUIMenuComm::updateExit() {
    end();
}

void uGUIMenuComm::updateWaitMyPhrase() {
    switch (this->cUnit::mRno0) {
    case FLOWSUB_CTGR:
        mCsrCtgr.update();
        break;
    case FLOWSUB_MSG:
        if (mpCtrlVLCtgr != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setSCMCurrentSCCEditData(3, mpCtrlVLCtgr->getCurrentPos(), mScrollList.getCurrentPos());
        }
        break;
    case FLOWSUB_CTGR_EDIT:
        mTextBoxEditCtgr.update();
        mBtnEditCtgr00.update();
        mBtnEditCtgr01.update();
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
        break;
    case FLOWSUB_CTGR_EDIT_INPUT:
        mTextBoxEditCtgr.update();
        if (mTextBoxEditCtgr.isEndKeyboard()) {
            memcpy(mEditCtgr.mMsg, mTextBoxEditCtgr.getMessage(), sizeof(mEditCtgr.mMsg));
            this->cUnit::mRno0 = FLOWSUB_CTGR_EDIT;
            updateDisp();
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
        break;
    case FLOWSUB_MSG_EDIT:
        mTextBoxEditMsg.update();
        mBtnEditMsg00.update();
        mBtnEditMsg01.update();
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
        break;
    case FLOWSUB_MSG_EDIT_INPUT:
        mTextBoxEditMsg.update();
        if (mTextBoxEditMsg.isEndKeyboard()) {
            memcpy(mEditMsg.mMsg, mTextBoxEditMsg.getMessage(), sizeof(mEditMsg.mMsg));
            this->cUnit::mRno0 = FLOWSUB_MSG_EDIT;
            updateDisp();
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
        break;
    case FLOWSUB_MSG_EDIT_PD00:
        if (mPullDownEmotCtgr.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            if (mEditMsg.mPosCtgr != mPullDownEmotCtgr.getIdx()) {
                mEditMsg.mPosMsg = 0;
            }
            mEditMsg.mPosCtgr = mPullDownEmotCtgr.getIdx();
            mPullDownEmotCtgr.setIdx(mEditMsg.mPosCtgr);
            mPullDownEmot.deleteMsgList();
            for (u32 i = 0; i < static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(mPullDownEmotCtgr.getIdx()); ++i) {
                mPullDownEmot.addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEmotionMessageFromIndex(mPullDownEmotCtgr.getIdx(), i), true);
            }
            u32 visibleSize = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(mPullDownEmotCtgr.getIdx());
            if (visibleSize > 6) {
                visibleSize = 6;
            }
            mPullDownEmot.setVisibleSize(visibleSize);
            mPullDownEmot.setIdx(mEditMsg.mPosMsg);
            this->cUnit::mRno0 = FLOWSUB_MSG_EDIT;
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
        break;
    case FLOWSUB_MSG_EDIT_PD01:
        if (mPullDownEmot.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            mEditMsg.mPosMsg = mPullDownEmot.getIdx();
            this->cUnit::mRno0 = FLOWSUB_MSG_EDIT;
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
        break;
    }
}

void uGUIMenuComm::updateWaitTmpPhrase() {
    if (this->cUnit::mRno0 == 1) {
        if (mpCtrlVLCtgr != nullptr) {
            sGUI* t0 = sGUI::getInstance();
            unsigned char t1 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpCtrlVLCtgr) + 3096);
            if (mScrollList.mpVCtrl != nullptr) {
                s32 t2 = mScrollList.mpVCtrl->getCurrentPos();
                if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexLock(&t0->mCS.mCSection) != 0) {
                        abort();
                    }
                }
                static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mType = 4;
                static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mCtgr = t1;
                static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mId = static_cast<u32>(t2);
                if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&t0->mCS.mCSection) != 0) {
                        abort();
                    }
                }
            } else {
                if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexLock(&t0->mCS.mCSection) != 0) {
                        abort();
                    }
                }
                static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mType = 4;
                static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mCtgr = t1;
                static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mId = 0;
                if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&t0->mCS.mCSection) != 0) {
                        abort();
                    }
                }
            }
        }
    } else {
        if (this->cUnit::mRno0 == 0) {
            mCsrCtgr.uGUIBase::cReferenceUIVlCursor::update();
        }
    }
}

void uGUIMenuComm::updateWaitEmotion() {
    if (this->cUnit::mRno0 == 1) {
        if (mpCtrlVLCtgr != nullptr) {
            if (mScrollList.mpVCtrl != nullptr) {
                u32 uEmotionIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionIdx(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos()), static_cast<u32>(mScrollList.mpVCtrl->getCurrentPos()));
                if (uEmotionIdx != 0xFFFFFFFFu) {
                    sGUI* t0 = sGUI::getInstance();
                    unsigned char t1 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpCtrlVLCtgr) + 3096);
                    if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexLock(&t0->mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mType = 5;
                    static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mCtgr = t1;
                    static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mId = uEmotionIdx;
                    if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&t0->mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
            } else {
                u32 uEmotionIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionIdx(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos()), 0u);
                if (uEmotionIdx != 0xFFFFFFFFu) {
                    sGUI* t0 = sGUI::getInstance();
                    unsigned char t1 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpCtrlVLCtgr) + 3096);
                    if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexLock(&t0->mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mType = 5;
                    static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mCtgr = t1;
                    static_cast<sGUIExt*>(t0)->mSCM.mCurrentSCCEditData.mId = uEmotionIdx;
                    if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&t0->mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
            }
        }
    } else {
        if (this->cUnit::mRno0 == 0) {
            mCsrCtgr.uGUIBase::cReferenceUIVlCursor::update();
        }
    }
}

__attribute__((weak)) void uGUIMenuComm::moveInput() {
    DDON_STUB("uGUIMenuComm::moveInput")
    /* stub */
}

void uGUIMenuComm::moveEvent() {
    // Approximate from the ELF
    if (mScrollList.moveEvent()) {
        setScrollPos();
        if (getInputEvent() == 13) {
            if (this->cUnit::mRno0 == 0) {
                evCtgrDecide();
            }
        } else {
            if (getInputEvent() == 14) {
                if (this->cUnit::mRno0 != 1) {
                    if (this->cUnit::mRno0 == 0) {
                        evCtgrDecide();
                        evMsgDecide();
                    }
                } else {
                    evMsgDecide();
                }
            }
        }
    } else {
        if (!mPullDownEmotCtgr.moveEvent()) {
            if (!mPullDownEmot.moveEvent()) {
                switch (getInputEvent() - 66u) {
                    case 0:
                    {
                        if (mpCtrlHLTab != nullptr) {
                            s32 t0 = mpCtrlHLTab->getCurrentPos();
                            mVarFlow = static_cast<u32>(t0);
                            changeFlow(2u, static_cast<u32>(t0), 1u);
                            this->cUnit::mRno0 = 0;
                            updateCtgrList();
                            if (mpCtrlVLCtgr != nullptr) {
                                mpCtrlVLCtgr->mCtrlF = mpCtrlVLCtgr->mCtrlF & 0xFFFFFFF7u;
                            }
                            mScrollList.setEnableKey(false);
                            mScrollList.clearCursorFocus();
                            updateDisp();
                        } else {
                            mVarFlow = 0;
                            changeFlow(2u, 0u, 1u);
                            this->cUnit::mRno0 = 0;
                            updateCtgrList();
                            if (mpCtrlVLCtgr != nullptr) {
                                mpCtrlVLCtgr->mCtrlF = mpCtrlVLCtgr->mCtrlF & 0xFFFFFFF7u;
                            }
                            mScrollList.setEnableKey(false);
                            mScrollList.clearCursorFocus();
                            updateDisp();
                        }
                        break;
                    }
                    case 1:
                    {
                        evEnd();
                        break;
                    }
                    case 2:
                    {
                        evCtgrDecide();
                        break;
                    }
                    case 3:
                    {
                        evCtgrSubMenu();
                        break;
                    }
                    case 4:
                    {
                        if (mpCtrlVLCtgr != nullptr) {
                            if (mVarFlow == 2) {
                                updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                updateDisp();
                            } else {
                                if (mVarFlow == 1) {
                                    updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                    updateDisp();
                                } else {
                                    updateScrollList(10u);
                                    updateDisp();
                                }
                            }
                        } else {
                            updateDisp();
                        }
                        break;
                    }
                    case 5:
                    {
                        this->cUnit::mRno0 = 0;
                        if (mpCtrlVLEdit != nullptr) {
                            mpCtrlVLEdit->mVisibleSize = 2;
                            mpCtrlVLEdit->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
                            if (mpCtrlVLCtgr != nullptr) {
                                mpCtrlVLCtgr->mCtrlF = mpCtrlVLCtgr->mCtrlF & 0xFFFFFFF7u;
                                mScrollList.setEnableKey(false);
                                mScrollList.clearCursorFocus();
                                updateDisp();
                                if (mpCtrlVLCtgr != nullptr) {
                                    if (mVarFlow == 2) {
                                        updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                        updateDisp();
                                    } else {
                                        if (mVarFlow == 1) {
                                            updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                            updateDisp();
                                        } else {
                                            updateScrollList(10u);
                                            updateDisp();
                                        }
                                    }
                                } else {
                                    updateDisp();
                                }
                            } else {
                                mScrollList.setEnableKey(false);
                                mScrollList.clearCursorFocus();
                                updateDisp();
                                if (mpCtrlVLCtgr != nullptr) {
                                    if (mVarFlow == 2) {
                                        updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                        updateDisp();
                                    } else {
                                        if (mVarFlow == 1) {
                                            updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                            updateDisp();
                                        } else {
                                            updateScrollList(10u);
                                            updateDisp();
                                        }
                                    }
                                } else {
                                    updateDisp();
                                }
                            }
                        } else {
                            if (mpCtrlVLCtgr != nullptr) {
                                mpCtrlVLCtgr->mCtrlF = mpCtrlVLCtgr->mCtrlF & 0xFFFFFFF7u;
                                mScrollList.setEnableKey(false);
                                mScrollList.clearCursorFocus();
                                updateDisp();
                                if (mpCtrlVLCtgr != nullptr) {
                                    if (mVarFlow == 2) {
                                        updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                        updateDisp();
                                    } else {
                                        if (mVarFlow == 1) {
                                            updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                            updateDisp();
                                        } else {
                                            updateScrollList(10u);
                                            updateDisp();
                                        }
                                    }
                                } else {
                                    updateDisp();
                                }
                            } else {
                                mScrollList.setEnableKey(false);
                                mScrollList.clearCursorFocus();
                                updateDisp();
                                if (mpCtrlVLCtgr != nullptr) {
                                    if (mVarFlow == 2) {
                                        updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                        updateDisp();
                                    } else {
                                        if (mVarFlow == 1) {
                                            updateScrollList(static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageCtgrMsgNum(static_cast<u32>(mpCtrlVLCtgr->getCurrentPos())));
                                            updateDisp();
                                        } else {
                                            updateScrollList(10u);
                                            updateDisp();
                                        }
                                    }
                                } else {
                                    updateDisp();
                                }
                            }
                        }
                        break;
                    }
                    case 6:
                    {
                        this->cUnit::mRno0 = 0;
                        if (mpCtrlVLEdit != nullptr) {
                            mpCtrlVLEdit->mVisibleSize = 2;
                            mpCtrlVLEdit->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
                            if (mpCtrlVLCtgr != nullptr) {
                                mpCtrlVLCtgr->mCtrlF = mpCtrlVLCtgr->mCtrlF & 0xFFFFFFF7u;
                            }
                            mScrollList.setEnableKey(false);
                            mScrollList.clearCursorFocus();
                            updateDisp();
                        } else {
                            if (mpCtrlVLCtgr != nullptr) {
                                mpCtrlVLCtgr->mCtrlF = mpCtrlVLCtgr->mCtrlF & 0xFFFFFFF7u;
                            }
                            mScrollList.setEnableKey(false);
                            mScrollList.clearCursorFocus();
                            updateDisp();
                        }
                        break;
                    }
                    case 7:
                    {
                        evMsgDecide();
                        break;
                    }
                    case 8:
                    {
                        evMsgSubMenu();
                        break;
                    }
                    case 10:
                    {
                        evEditCancel();
                        break;
                    }
                    case 11:
                    {
                        evEditDecide();
                        break;
                    }
                    case 12:
                    {
                        updateDisp();
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            }
        }
    }
}

void uGUIMenuComm::evEnd() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuComm::updateExit);
}

void uGUIMenuComm::evCtgrDecide() {
    if (mpCtrlVLCtgr != nullptr && mpCtrlVLCtgr->getCurrentPos() != mpCtrlVLCtgr->mOldPos) {
        updateMsgList();
    }
    mRno0 = FLOWSUB_MSG;
    if (mpCtrlVLEdit != nullptr) {
        mpCtrlVLEdit->setVisibleSize(MSG_EDIT_MAX);
        mpCtrlVLEdit->resetItemNum(MSG_EDIT_MAX, nullptr, 0);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(2);
    mScrollList.setEnableKey(true);
    if (mpCtrlVLCtgr != nullptr) {
        mpCtrlVLCtgr->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    updateDisp();
}

void uGUIMenuComm::evCtgrSubMenu() {
    sGame* t0 = sGame::getInstance();
    if (mpCtrlVLCtgr != nullptr) {
        s32 t1 = mpCtrlVLCtgr->mCurrentPos;
        memset(static_cast<void*>(&mEditCtgr.mMsg[0]), 0, 268ul);
        snprintf(&mEditCtgr.mMsg[0], 256ul, "%s", &t0->mCharData.mCharData.mMessageSet[t1]);
        this->cUnit::mRno0 = 2;
        mpCtrlVLEdit->clearMouseTouchList();
        cVerticalList* t2 = mpCtrlVLEdit;
        if (t2 != nullptr) {
            cGUIInstAnimation* t3 = mTextBoxEditCtgr.mpInstance;
            t2->addMouseTouchListLight(static_cast<cGUIInstance*>(t3), static_cast<cGUIObject*>((&mTextBoxEditCtgr)->getMouseOverObject()), 0, 0);
            mBtnEditCtgr00.addMouseTouchList(static_cast<cControl*>(mpCtrlVLEdit), 1, 0, false);
            mBtnEditCtgr01.addMouseTouchList(static_cast<cControl*>(mpCtrlVLEdit), 1, 1, false);
            updateDisp();
        } else {
            mBtnEditCtgr00.addMouseTouchList(static_cast<cControl*>(nullptr), 1, 0, false);
            mBtnEditCtgr01.addMouseTouchList(static_cast<cControl*>(mpCtrlVLEdit), 1, 1, false);
            updateDisp();
        }
    } else {
        memset(static_cast<void*>(&mEditCtgr.mMsg[0]), 0, 268ul);
        snprintf(&mEditCtgr.mMsg[0], 256ul, "%s", &t0->mCharData.mCharData.mMessageSet[0].setName[0]);
        this->cUnit::mRno0 = 2;
        mpCtrlVLEdit->clearMouseTouchList();
        cVerticalList* t2 = mpCtrlVLEdit;
        if (t2 != nullptr) {
            cGUIInstAnimation* t3 = mTextBoxEditCtgr.mpInstance;
            t2->addMouseTouchListLight(static_cast<cGUIInstance*>(t3), static_cast<cGUIObject*>((&mTextBoxEditCtgr)->getMouseOverObject()), 0, 0);
            mBtnEditCtgr00.addMouseTouchList(static_cast<cControl*>(mpCtrlVLEdit), 1, 0, false);
            mBtnEditCtgr01.addMouseTouchList(static_cast<cControl*>(mpCtrlVLEdit), 1, 1, false);
            updateDisp();
        } else {
            mBtnEditCtgr00.addMouseTouchList(static_cast<cControl*>(nullptr), 1, 0, false);
            mBtnEditCtgr01.addMouseTouchList(static_cast<cControl*>(mpCtrlVLEdit), 1, 1, false);
            updateDisp();
        }
    }
}

__attribute__((weak)) void uGUIMenuComm::evMsgDecide() {
    DDON_STUB("uGUIMenuComm::evMsgDecide")
    /* stub */
}

__attribute__((weak)) void uGUIMenuComm::evMsgSubMenu() {
    DDON_STUB("uGUIMenuComm::evMsgSubMenu")
    /* stub */
}

void uGUIMenuComm::evEditCancel() {
    if (static_cast<unsigned char>(this->cUnit::mRno) == 4) {
        mScrollList.setEnableKey(true);
        this->cUnit::mRno0 = 1;
    } else {
        this->cUnit::mRno = this->cUnit::mRno & 0xFFFFFF00u;
        mScrollList.setEnableKey(false);
    }
    mPullDownEmotCtgr.uGUIBase::cReferenceUIPullDown::setFocus(false);
    mPullDownEmot.uGUIBase::cReferenceUIPullDown::setFocus(false);
    if (mpCtrlVLEdit != nullptr) {
        mpCtrlVLEdit->setCurrentPos(0, false);
    }
    if (mpCtrlHLEdit != nullptr) {
        mpCtrlHLEdit->setCurrentPos(0, false);
    }
    updateDisp();
}

__attribute__((weak)) void uGUIMenuComm::evEditDecide() {
    DDON_STUB("uGUIMenuComm::evEditDecide")
    /* stub */
}

void uGUIMenuComm::evEditBtnDecide() {
    if (mpCtrlHLEdit == nullptr || mpCtrlHLEdit->mCurrentPos == 0) {
        cCharacterData* pData = sGame::getInstance()->getCharData();
        s32 sPosCtgr = mpCtrlVLCtgr != nullptr ? mpCtrlVLCtgr->getCurrentPos() : 0;
        s32 sPosMsg = mScrollList.getCurrentPos();
        if (sPosCtgr < 0 || sPosCtgr >= 6u) {
            return;
        }
        if (sPosMsg < 0 || sPosMsg >= 10u) {
            return;
        }
        nCharacterData::stMessageSet& msgSet = pData->getMessageSet(sPosCtgr);
        if (mRno0 == FLOWSUB_MSG_EDIT) {
            snprintf(msgSet.message[sPosMsg], sizeof(msgSet.message[sPosMsg]), "%s", mEditMsg.mMsg);
            msgSet.mEmotion[sPosMsg] = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionIdx(mEditMsg.mPosCtgr, mEditMsg.mPosMsg);
            msgSet.mEmotToChat[sPosMsg] = mEditMsg.mCheck;
            memset(mEditMsg.mMsg, 0, sizeof(mEditMsg.mMsg));
        } else {
            snprintf(msgSet.setName, sizeof(msgSet.setName), "%s", mEditCtgr.mMsg);
            memset(&mEditCtgr, 0, sizeof(mEditCtgr));
        }
        mIsChangeMessageSet = true;
        mScrollList.resetListItem();
    }
    if (mRno0 == FLOWSUB_CTGR_EDIT) {
        mRno0 = FLOWSUB_CTGR;
        mScrollList.setEnableKey(false);
    } else {
        mRno0 = FLOWSUB_MSG;
        mScrollList.setEnableKey(true);
    }
    mPullDownEmotCtgr.setFocus(false);
    mPullDownEmot.setFocus(false);
    if (mpCtrlVLEdit != nullptr) {
        mpCtrlVLEdit->setCurrentPos(0, false);
    }
    if (mpCtrlHLEdit != nullptr) {
        mpCtrlHLEdit->setCurrentPos(0, false);
    }
}

u32 uGUIMenuComm::evCtrlEnd(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIMenuComm::evCtrlHLTabMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLCtgrMove(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLCtgrDecide(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLCtgrMouseDecide(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLCtgrMouseSelect(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLCtgrSubMenu(cControl::Message* msg) {
    if (mVarFlow == 0) {
        s32 sPosCtgr = (mpCtrlVLCtgr != nullptr) ? mpCtrlVLCtgr->getCurrentPos() : 0;
        if (sPosCtgr >= 0 && sPosCtgr < 6u) {
            setInputEvent(INPUTEVENT_CTGR_SUBMENU);
        }
    }
    return 0;
}

u32 uGUIMenuComm::evCtrlMsgCancel(cControl::Message* msg) {
    setInputEvent(72u);
    return 0;
}

u32 uGUIMenuComm::evCtrlMsgDecide(cControl::Message* msg) {
    setInputEvent(73u);
    return 0;
}

u32 uGUIMenuComm::evCtrlMsgSubMenu(cControl::Message* msg) {
    if (mVarFlow != 0) {
        return 0;
    }
    const s32 sPosCtgr = mpCtrlVLCtgr != nullptr ? mpCtrlVLCtgr->getCurrentPos() : 0;
    const s32 sPosMsg = mScrollList.mpVCtrl != nullptr ? mScrollList.mpVCtrl->getCurrentPos() : 0;
    if (sPosCtgr >= 0 && static_cast<u32>(sPosCtgr) <= 5 && sPosMsg >= 0 && static_cast<u32>(sPosMsg) <= 9) {
        setInputEvent(74);
    }
    return 0;
}

u32 uGUIMenuComm::evCtrlVLEditMove(cControl::Message* msg) {
    setInputEvent(78u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLEditCancel(cControl::Message* msg) {
    setInputEvent(76u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLEditDecide(cControl::Message* msg) {
    if (this->cUnit::mRno0 != 2) {
        if (this->cUnit::mRno0 == 4) {
            if (mPullDownEmotCtgr.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                if (mPullDownEmot.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                    setInputEvent(77u);
                }
            }
        }
    } else {
        setInputEvent(77u);
    }
    return 0;
}

u32 uGUIMenuComm::evCtrlVLEditLClick(cControl::Message* msg) {
    if (this->cUnit::mRno0 != 4) {
        if (this->cUnit::mRno0 == 2) {
            setInputEvent(77u);
        }
    } else {
        setInputEvent(77u);
    }
    return 0;
}

u32 uGUIMenuComm::evCtrlHLEditMove(cControl::Message* msg) {
    setInputEvent(78u);
    return 0;
}

void uGUIMenuComm::updateCtgrList() {
    if (mpCtrlVLCtgr != nullptr) {
        mpCtrlVLCtgr->setVisibleSize(12);
        u32 uCtgrNum = 6;
        switch (mVarFlow) {
        case FLOW_TMPPHRASE:
            uCtgrNum = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageCtgrNum();
            break;
        case FLOW_EMOTION:
            uCtgrNum = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrNum();
            break;
        }
        mpCtrlVLCtgr->resetItemNum(uCtgrNum, nullptr, 0);
        updateMsgList();
    }
}

__attribute__((weak)) void uGUIMenuComm::updateDisp() {
    DDON_STUB("uGUIMenuComm::updateDisp")
    /* stub */
}

void uGUIMenuComm::initScrollList() {
    mScrollList.clearInfo();
    cGUIInstance* pInstScrollBar = getInstance(0x1e, false);
    cGUIInstance* pInstNullScroll = getInstance(0x1d, false);
    cGUIObject* pObjWheelArea = getObjectFromId(0x1c, 3);
    mScrollList.mpOwner = this;
    mScrollList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUIMenuComm::updateScrollListDisp);
    mScrollList.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUIMenuComm::updateScrollListHide);
    mScrollList.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (u32 idx = 0; idx < MSGLISTVISIBLE_NUM; ++idx) {
        mScrollDispList[idx].mpInstBase = static_cast<cGUIInstNull*>(mpInstListMsg[idx]);
        mScrollDispList[idx].mpInstMouseCollision = mpInstListMsgAnm[idx];
        mScrollDispList[idx].mpObjMouseCollision = getObjectFromId(mpInstListMsgAnm[idx], 4);
        mScrollDispList[idx].setFocusInstance(static_cast<cGUIInstAnimation*>(mpInstListMsgAnm[idx]), 1000001, 1000002, 5, 7);
        mScrollList.addItem(&mScrollDispList[idx]);
    }
    mScrollList.setAutoDispPointer(true);
    const f32 fCsrMsgW = getVariableInitParamS32FromId(8);
    const f32 fCsrMsgH = getVariableInitParamS32FromId(7);
    const f32 fDistCursorMsg = getVariableInitParamS32FromId(4);
    const MtFloat2 Rect(fCsrMsgW, fCsrMsgH);
    mScrollList.setupCursor(getInstance(0x82, false), Rect, fDistCursorMsg);
    mScrollList.setAutoDispPointer(true);
}

__attribute__((weak)) void uGUIMenuComm::updateScrollList(u32 listNum) {
    DDON_STUB("uGUIMenuComm::updateScrollList")
    /* stub */
}

__attribute__((weak)) void uGUIMenuComm::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIMenuComm::updateScrollListDisp")
    /* stub */
}

void uGUIMenuComm::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

void uGUIMenuComm::setScrollPos() {
    for (u32 i = 0; i < 15; i++) {
        if (mScrollDispList[i].mIsVisible && mScrollDispList[i].getUseIndex() == mScrollList.getCurrentPos()) {
            switch (mVarFlow) {
            default:
                if (mRno0 == 1) {
                    mMsgMaskScr.setup(mpObjMsgListMsg00[i], mMsgListMaskW, 60.0f, 60.0f, -2.0f, true);
                }
                break;
            case 1:
                mMsgMaskScr.setup(mpObjMsgListMsg02[i], mMsgListMaskW, 60.0f, 60.0f, -2.0f, true);
                break;
            case 2:
                mMsgMaskScr.setup(mpObjMsgListMsg00[i], mMsgListMaskW, 60.0f, 60.0f, -2.0f, true);
                break;
            }
        }
    }
}

inline uGUIMenuComm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuComm::MyDTI uGUIMenuComm::DTI("uGUIMenuComm", &::uGUIBase::DTI, 16336ul, 0u, 0u);

MtObject* uGUIMenuComm::MyDTI::newInstance() const {
    return new (16u) uGUIMenuComm;
}

